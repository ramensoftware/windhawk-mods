// ==WindhawkMod==
// @id              animated-dynamic-cursor
// @name            Animated Dynamic Cursor
// @description     Replaces the static mouse cursor with a lively, physically simulated animated cursor that swings, wobbles, squashes, and bounces around its locked hotspot while moving, and plays idle antics when left alone (toggleable)
// @version         2.2.0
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
100% accurate for clicking, dragging and precision work whenever you're moving
the mouse.

* While using the mouse, the **tip (hotspot) of the cursor is locked 1:1 to the
  real cursor position** (outside screen-edge rebound). Only the body of the
  cursor swings, wobbles and deforms around that tip.
* With **Idle antics** enabled (on by default), leaving the mouse alone past the
  AFK delay lets the drawn cursor leave the real pointer to play for up to two
  minutes. Moving the mouse flies it right back; clicking without moving first
  lands at the real pointer position. Turn **Idle antics** off if you want the
  cursor to stay parked on the real pointer at all times.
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
* **V2.0.0 everyday micro-life & flourishes (on by default, each toggleable)** -
  * **Subtle idle micro-life** - one cozy breathing settle and tiny curious
    micro-tilt between `0.85s` and `3.85s` of stillness (stops before the AFK
    delay so low-power idle returns to 0% CPU).
  * **Double & triple-click flourishes** - playful wink-squash/pop on
    double-click and an extra pop on triple-click (emits hearts, stars, or party
    confetti only when **Sparkles on clicks** is also enabled).
  * **Triple-click spin** (off by default) - rotates the cursor in a joyful 360°
    whirl on triple-click when **Double & triple-click flourishes** is on.
  * **Skid sparks & edge-bonk wobble** - rubbery skid squash and whip on fast
    zigzag reversals plus cute jelly wobble on hard screen-edge bonks (emits
    skid sparks and bonk stars only when **Sparkles everywhere else** is also
    enabled).
  * **Hold-to-charge glowing ring** - smooth glowing progress ring and release
    shockwave around the cursor while **Hold to charge** is active.
  * **Enhanced cursor personalities** - distinct switch and click reactions for
    all 15 cursor kinds covering all 16 standard Windows pointers (`UpArrow`,
    `Help` head-tilt, `Pin` thumbtack thunk, `Person` friendly wave; `Wait` and
    `AppStarting` share `Wait`).
  * **Rare signature idle antics** - enables the 6 rarer showstopping antics
    with weighted shuffle-bag pacing when **Idle antics** is enabled.
* **Fun extras (each toggleable)** - playful toys, each with its own switch (Hold to charge and Sparkles on clicks are off by default):
  * **Idle breathing and nap** - after a few seconds of stillness the cursor
    breathes slowly, then settles into a sleepy tilt. Moving the mouse wakes it
    with a little pop. The render loop goes back to sleep once it has settled.
  * **Dizzy spin** - move the mouse in fast circles and the cursor winds up into a
    wobbling spin, then unwinds with a jelly wobble when you stop.
  * **Heavy drag** - while a button is held and you drag, the cursor leans and
    stretches as if it were carrying something heavy, then bounces back on release.
  * **Hold to charge** - press and hold without moving and the cursor slowly
    shrinks and tenses up like winding a spring (with a smooth glowing ring when
    **Hold-to-charge glowing ring** is on). On release it springs out with a pop,
    a shockwave ring, and a small sparkle burst; a longer hold gives a bigger release.
  * **Floating shadow** - a soft low-resolution blurred shadow under the cursor
    that gives it depth. It drifts away and softens while you move fast, as if
    the cursor is lifting off the screen, and tightens when you press down.
  * **Sparkles on clicks** - small, flat, solid confetti shapes (dots, rounded
    stars, dashes, rings, hearts, notes, teardrops and glowing orbs) pop out on
    clicks (plus double-click hearts/stars and triple-click party bursts when
    **Double & triple-click flourishes** is on).
  * **Sparkles everywhere else** - the same confetti for everything except clicks:
    hard screen-edge bonks, fast zigzag skids, the end of a dizzy spin, and
    decorative idle-antic bursts. Independent of the click sparkles, so you
    can have either one, both or neither.
  * **Idle antics** - when you leave the mouse alone the cursor starts playing
    through **30 playful acts** (17 polished classics plus 13 brand-new acts,
    including 6 rarer signature acts paced by a weighted shuffle bag so nothing
    repeats back-to-back). It floats, looks around, hops, twirls, plays
    peek-a-boo, dances, orbits, stretches, zooms, pokes, rockets in a figure of
    eight, chases its own tail, juggles glowing orbs, goes fishing with a splash,
    tiptoe-sneaks for a surprise BOO, bungee-drops on an elastic cord, takes a
    royal bow, triple-bounces on a trampoline, throws itself as a boomerang
    figure-8, launches a mini confetti firework, draws a sparkling heart or
    infinity symbol, bonks curiously off invisible glass, naps with little Zs and
    a nose bubble, sneezes, blows pastel bubbles, and interacts with **4 cute
    creatures** (bird, butterfly, golden bee, and glowing firefly), including
    chases and soft tip-perching. Touch the mouse and it flies back in a little
    hurry with a happy wake perk; clicking brings it back almost at once. It
    plays for about two minutes, then settles down until you use the mouse again.
    It animates every frame while playing, so it uses more power than the still pointer.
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

* **Auto-hide after inactivity** (off by default) - the animated pointer fades out after
  the chosen time without mouse input and comes back as soon as you move, click or
  scroll. It takes priority over idle animations, so with a delay shorter than the AFK
  time they never show.
* **Hide while typing** (off by default) - typing hides the pointer until the mouse is
  used again. While this is on, the mod reads key presses through Raw Input only to
  notice that you are typing; nothing is stored or logged. Shortcuts with Ctrl, Alt or
  the Windows key do not count. Typing into apps running as administrator may not be seen.
* **Hide from screen capture** (off by default, Windows 10 2004 and newer) - leaves the
  animated pointer out of screenshots, recordings and screen sharing while you still see
  it. When the system pointers are swapped (Windows 11 build 26300+, or Always swap),
  captures then show no pointer at all.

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

The shorter pointer-swap delay, the fullscreen pause fix and the ideas for auto-hide,
hide while typing and capture exclusion come from
[windhawk-mods issue #9452](https://github.com/ramensoftware/windhawk-mods/issues/9452).

The demo recording uses the [Windows 11 Tail Cursor Concept](https://www.deviantart.com/jepricreations/art/Windows-11-Tail-Cursor-Concept-Free-962242647)
by [jepriCreations](https://www.deviantart.com/jepricreations) (CC BY-NC-ND 3.0).
The cursor art is not bundled with the mod - the mod mirrors whatever cursor Windows
is currently showing, so it works with any cursor set.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- extras:
  - shakeToFind: false
    $name: Shake to find
    $description: Quickly wiggling the mouse back and forth temporarily enlarges the cursor so it is easy to spot. The hotspot never moves.
  - shakeToFindSize: 250
    $name: Shake to find size (%)
    $description: How large the cursor grows while shaking (150 to 400). Very large cursors are limited automatically to fit the overlay.
  - dizzySpin: true
    $name: Dizzy spin
    $description: Moving the mouse in fast circles winds the cursor up into a wobbling spin. When you stop it unwinds with a jelly wobble. Ignored while a mouse button is held.
  - heavyDrag: true
    $name: Heavy drag
    $description: While a mouse button is held and you drag, the cursor leans and stretches as if carrying something heavy, then bounces back on release.
  - sparklePop: false
    $name: Sparkles on clicks
    $description: Small flat confetti shapes (dots, rounded stars, dashes, rings, hearts, musical notes, teardrops and glowing orbs) pop out when you left-click or right-click, plus double-click hearts/stars and triple-click party bursts when "Double & triple-click flourishes" is on.
  - sparkleElsewhere: true
    $name: Sparkles everywhere else
    $description: The same confetti shapes for everything except clicks - hard screen-edge bonks, fast zigzag skids, the end of a dizzy spin, and decorative idle-antic bursts (twirls, landings, peek-a-boo, ta-da and so on). Works on its own, so you can have these without the click sparkles.
  - skidAndBonkJuice: true
    $name: Skid sparks & edge-bonk wobble
    $description: Rubbery skid squash and whip on fast zigzag reversals and cute jelly wobble on hard screen-edge bonks. Spawns skid sparks and bonk stars only when "Sparkles everywhere else" is also enabled.
  - floatingShadow: true
    $name: Floating shadow
    $description: Adds a soft shadow under the cursor that gives it depth. It drifts away and softens when moving fast, as if lifting off the screen, and tightens when you press down.
  $name: Fun extras
  $description: Playful effects you can switch on and off.
- idle:
  - idleAntics: true
    $name: Idle antics (playful)
    $description: When you leave the mouse alone the cursor plays through 30 acts close to the real pointer (17 polished classics plus 13 new acts including tail chase, orb juggling, fishing with a splash, tiptoe sneak + BOO, bungee drop, royal bow, trampoline triple bounce, boomerang figure-8, mini firework, heart/infinity trace, glass bonk, tip perch, and 4 cute creatures - bird, butterfly, golden bee, and glowing firefly; 6 rarer signature acts paced by a weighted shuffle bag). Touch the mouse and it flies back in a hurry; a click brings it back almost instantly. It plays for about two minutes, then rests until you use the mouse again. Animates every frame while playing.
  - afkDelay: 4
    $name: Time until AFK animations start (seconds)
    $description: How long the mouse must be left alone before the idle animations begin (the idle antics, and the idle breathing and nap).
  - anticsDistance: 70
    $name: Idle antics - how far it wanders (pixels)
    $description: How far from the real pointer the cursor goes while playing. Small values keep it close. (When it chases a bird or butterfly it needs more room and ranges about twice as far.)
  - rareAntics: true
    $name: Rare signature idle antics
    $description: Enables the 6 rarer showstopping antics (Juggling, Fishing, Trampoline, Firework, Heart/Infinity trace, Tip Perch) with weighted shuffle-bag pacing. Only runs when Idle antics is enabled.
  - idleNap: true
    $name: Idle breathing and nap
    $description: After the AFK time (see "Time until AFK animations start") the cursor breathes slowly, then settles into a sleepy tilt. Moving the mouse wakes it with a little pop.
  - idleMicroLife: true
    $name: Subtle idle micro-life
    $description: One cozy breathing settle and tiny curious micro-tilt between 0.85s and 3.85s of stillness (stops strictly before the AFK delay so low-power idle returns to 0% CPU).
  $name: When the mouse is idle
  $description: Animations that play while you leave the mouse alone.
- visibility:
  - autoHide: false
    $name: Auto-hide after inactivity
    $description: Fades out the pointer when the mouse has not been used for a while. Moving, clicking or scrolling brings it back immediately. Takes priority over idle animations.
  - autoHideAfterSeconds: 10
    $name: Auto-hide delay (seconds)
    $description: Used when "Auto-hide after inactivity" is on (1 to 3600).
  - hideWhileTyping: false
    $name: Hide while typing
    $description: Hides the pointer while you type, until the mouse is used again. When on, key presses are read only to detect typing; nothing is stored.
  - disableInFullscreen: true
    $name: Pause in fullscreen apps and games
    $description: Hide the overlay and show the native cursor while a fullscreen game, video or presentation is active.
  - excludeFromCapture: false
    $name: Hide animated pointer from screen capture
    $description: Leaves the animated pointer out of screenshots, recordings and screen sharing (Windows 10 2004 and newer). With swapped system pointers (Windows 11 build 26300 and newer, or "Always swap"), captures show no pointer at all.
  - pointerHiding: auto
    $name: Hiding the real pointer
    $description: How the real Windows pointer is hidden while the animated pointer is showing. Automatic uses the Magnification API and, on Windows builds where that API stops hiding the pointer (a second, native pointer appears next to the animated one - Windows 11 build 26300 and newer), also swaps the system pointers for an invisible one. "Always swap" does the swap on every Windows build and also hides the real pointer from screen sharing, streaming and recording tools, which otherwise draw it on top of the animated one. The swapped pointers are put back whenever the animated pointer stops, on unload, after a crash and if the mod's process is ended. Pointers that apps or games draw themselves are not swapped.
    $options:
    - auto: Automatic (recommended)
    - magnification: Magnification API only
    - swap: Always swap the system pointers
  $name: Hiding and privacy
  $description: When the pointer is hidden and who can see it.
- movement:
  - physicsStrength: 100
    $name: Physics strength (%)
    $description: How strongly mouse movement and acceleration swing the cursor body. 100 is the default, 0 disables swinging.
  - springStiffness: 150
    $name: Spring stiffness (%)
    $description: How fast the cursor snaps back upright.
  - damping: 55
    $name: Damping (%)
    $description: Damping ratio in percent. 10 is very bouncy, 100 is critically damped (smooth, no wobble).
  - inertia: 400
    $name: Inertia / mass (%)
    $description: Moment of inertia of the cursor body. Higher values feel heavier and lazier, lower values feel snappier.
  - maxAngleDegrees: 180
    $name: Maximum swing angle (degrees)
    $description: Clamps the swing angle. Use 180 or more to allow the cursor to spin freely.
  - squashStretchAmount: 100
    $name: Squash and stretch amount (%)
    $description: Velocity based stretching along the movement direction. 0 disables it.
  - stopJelly: 100
    $name: Jelly stop (%)
    $description: Elastic squash-and-wobble when you stop the cursor abruptly after a fast flick (0 to 300). 0 disables it.
  - edgeBounceIntensity: 50
    $name: Screen edge bounce intensity (%)
    $description: Strength of the rebound bump, squash and scrape effects at monitor edges. 0 disables them.
  - motionBlur: true
    $name: Motion blur
    $description: Adds smooth directional and rotational motion blur when the cursor moves or spins quickly.
  - motionBlurAmount: 100
    $name: Motion blur intensity (%)
    $description: Controls the length and strength of the motion blur trail (0 to 300). 100 is the default.
  $name: Movement and physics
  $description: How the pointer swings, stretches and bounces.
- clicks:
  - clickRecoilIntensity: 100
    $name: Click recoil intensity (%)
    $description: Strength of the squash and kick on mouse clicks. 0 disables it.
  - pressDepth: 100
    $name: Press depth (%)
    $description: How much the cursor sinks while a mouse button is held, springing back on release. 0 disables it.
  - scrollNudge: 150
    $name: Scroll wheel nudge (%)
    $description: Strength of the wobble when the mouse wheel is turned. 0 disables it.
  - multiClickFlourish: true
    $name: Double & triple-click flourishes
    $description: Playful wink-squash/pop on double-click and extra pop on triple-click. Spawns hearts, stars, or party confetti only when "Sparkles on clicks" is also enabled.
  - tripleClickRotate: false
    $name: Triple-click spin
    $description: Rotates the cursor in a joyful 360° whirl on triple-click when "Double & triple-click flourishes" is enabled. Off by default.
  - holdToCharge: false
    $name: Hold to charge
    $description: Press and hold a mouse button without moving and the cursor slowly shrinks and tenses up like winding a spring, with a glowing progress ring when "Hold-to-charge glowing ring" is on. Releasing springs it out with a pop, a shockwave ring, and a small sparkle burst; a longer hold gives a bigger release.
  - chargeAura: true
    $name: Hold-to-charge glowing ring
    $description: Smooth glowing progress ring around the cursor during Hold to charge, plus an expanding shockwave ring on release. Zero cost unless Hold to charge is active.
  $name: Clicks and scrolling
  $description: Reactions to mouse buttons and the wheel.
- shapes:
  - specialCursorEffects: true
    $name: Special cursor animations
    $description: Adds unique animations for resize arrows, hand pointers, crosshairs, forbidden cursors, and cursor switches.
  - cursorPersonalitiesV2: true
    $name: Enhanced cursor personalities
    $description: Distinct switch and click reactions for all 15 cursor kinds covering all 16 standard Windows pointers (UpArrow, Help head-tilt, Pin thumbtack thunk, Person friendly wave; Wait and AppStarting share Wait).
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
  - subtleModeForTextCursor: false
    $name: Subtle mode for text and resize cursors
    $description: Reduces physics and animations on I-beam and resize cursors so text selection and window resizing feel calm.
  - subtleModeReduction: 90
    $name: Subtle mode animation reduction (%)
    $description: How much to reduce animations on text and resize cursors when subtle mode is enabled (0 to 100). 90 reduces animation by 90%, 100 stops it completely.
  $name: Cursor shape changes
  $description: Effects for the hand, text, resize, busy and other pointers.
- performance:
  - targetFps: 0
    $name: Target FPS (0 = match display refresh)
    $description: 0 syncs to the display refresh rate through DWM. Otherwise a fixed rate from 30 to 360.
  - idleSaver: true
    $name: Low-power idle mode
    $description: While the cursor is perfectly still the render loop sleeps until mouse input arrives (with a slow timeout to catch shape changes). Any mouse movement, click or scroll wakes it instantly.
  - cursorStabilizer: true
    $name: Stabilize flickering cursors
    $description: Ignores cursor changes shorter than a couple of frames (apps like Paint swap cursors rapidly while drawing) and keeps the overlay steady through brief hidden, blank or covered moments instead of flashing the native cursor. Turn off to follow every change instantly.
  $name: Performance and stability
  $description: Usually fine to leave as they are.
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

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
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
constexpr ULONGLONG kAniFrameMs = 50;           // animated cursor frame time
constexpr int kMaxAniFrames = 48;
constexpr ULONGLONG kMaxAniCaptureMs = 15;      // cap capture time so cursor switches never hitch
constexpr int kImageMargin = 2;                 // transparent padding around cursor images
constexpr uint32_t kRingSize = 256;             // must be a power of two
constexpr int kMaxBlurTaps = 64;                // max adaptive importance-sampled blur taps per frame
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
constexpr int kMaxSparkles = 112;

// Hide the real pointer from screen capture
constexpr ULONGLONG kBlankDelayMs = 600;         // initial wait before swapping system pointers
constexpr ULONGLONG kBlankQuickDelayMs = 200;    // shorter wait once pictures are already cached
constexpr ULONGLONG kBlankRestoreCooldownMs = 2000;
constexpr ULONGLONG kBlankQuickCooldownMs = 800;
constexpr ULONGLONG kBlankRetryMs = 30000;       // after a failed attempt, leave the pointers alone this long

// Idle antics (17 polished classics + 13 brand-new V2.0.0 acts, 6 rare signature acts)
constexpr int kActCount = 30;
constexpr int kRareActCount = 6;
constexpr ULONGLONG kAnticsMaxMs = 120000;       // plays this long, then settles down until the mouse is used again
enum { AP_HOME = 0, AP_PLAY, AP_RETURN, AP_SETTLE };
constexpr uint8_t SPK_INSTANT = 1;
constexpr uint8_t SPK_NO_BLOOP = 2;
constexpr uint8_t SPK_SOFT_GLOW = 4;

#define OVERLAY_CLASS L"AnimatedDynamicCursorOverlay"
#define BAND_CLASS L"AnimatedDynamicCursorBand"
#define INPUT_CLASS L"AnimatedDynamicCursorInput"
#define WM_APP_WATCH (WM_APP + 2)  // to explorer's band window: wParam = tool process id to watch
#define WM_APP_KEYS (WM_APP + 3)   // to the input window: (un)register keyboard Raw Input
#define WM_APP_AFFINITY (WM_APP + 4)  // to explorer's band thread: the capture setting changed

constexpr ULONGLONG kAutoHideFadeMs = 400;
constexpr ULONGLONG kBrokenBuildBlankDelayMs = 50;     // where Magnification fails, every wait shows two pointers
constexpr ULONGLONG kBrokenBuildBlankCooldownMs = 250;
constexpr DWORD kCaptureExclusionMinBuild = 19041;     // older builds would show a black box instead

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
    UpArrow,
    Help,
    Pin,
    Person,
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
static inline uint32_t FastDiv255(uint32_t x) { return ((x + 128u) + ((x + 128u) >> 8)) >> 8; }
static inline int ClampI(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static inline void ExpandBox(int box[4], int x0, int y0, int x1, int y1) {
    if (x1 < x0 || y1 < y0) return;
    if (box[2] < box[0] || box[3] < box[1]) {
        box[0] = x0;
        box[1] = y0;
        box[2] = x1;
        box[3] = y1;
    } else {
        if (x0 < box[0]) box[0] = x0;
        if (y0 < box[1]) box[1] = y0;
        if (x1 > box[2]) box[2] = x1;
        if (y1 > box[3]) box[3] = y1;
    }
}
static inline void ClearRect32(uint32_t* buf, int stride, int box[4]) {
    if (!buf || stride <= 0 || box[2] < box[0] || box[3] < box[1]) {
        box[0] = box[1] = 0;
        box[2] = box[3] = -1;
        return;
    }
    const int x0 = ClampI(box[0], 0, stride - 1);
    const int x1 = ClampI(box[2], 0, stride - 1);
    const int y0 = ClampI(box[1], 0, stride - 1);
    const int y1 = ClampI(box[3], 0, stride - 1);
    if (x1 >= x0 && y1 >= y0) {
        const size_t bytes = (size_t)(x1 - x0 + 1) * 4u;
        for (int y = y0; y <= y1; ++y) {
            memset(buf + (size_t)y * (size_t)stride + (size_t)x0, 0, bytes);
        }
    }
    box[0] = box[1] = 0;
    box[2] = box[3] = -1;
}
static inline float ClampF(float v, float lo, float hi) {
    if (!std::isfinite(v)) return (lo <= 0.0f && hi >= 0.0f) ? 0.0f : lo;
    return v < lo ? lo : (v > hi ? hi : v);
}
static inline float WrapPi(float a) {
    if (!std::isfinite(a)) return 0.0f;
    a = fmodf(a + kPi, 2.0f * kPi);
    if (a < 0.0f) a += 2.0f * kPi;
    return a - kPi;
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
    if (!(x > 0.0f)) return 0.0f;
    if (x <= 0.0031308f) return 12.92f * x;
    if (x >= 1.0f) return 1.0f;
    const float f = x * 4096.0f;
    const int i = ClampI((int)f, 0, 4095);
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
    bool idleNap = true;
    bool dizzySpin = true;
    bool heavyDrag = true;
    bool holdToCharge = false;
    bool floatingShadow = true;
    bool sparklePop = false;        // sparkles on left / right clicks
    bool sparkleElsewhere = true;   // sparkles for everything else (dizzy spin end, idle antics)
    int pointerHiding = 0;  // 0 automatic, 1 Magnification API only, 2 always swap the system pointers
    bool idleAntics = true;
    float anticsDist = 70.0f;
    ULONGLONG afkDelayMs = 4000;
    bool idleMicroLife = true;
    bool multiClickFlourish = true;
    bool tripleClickRotate = false;
    bool skidAndBonkJuice = true;
    bool chargeAura = true;
    bool cursorPersonalitiesV2 = true;
    bool rareAntics = true;
    bool autoHide = false;
    ULONGLONG autoHideMs = 10000;
    bool hideWhileTyping = false;
    bool excludeFromCapture = false;
};

static int ReadInt(PCWSTR name, int lo, int hi) {
    int v = Wh_GetIntSetting(name);
    if (v < lo) v = lo;
    if (v > hi) v = hi;
    return v;
}

static void LoadSettings(Settings& s) {
    s.physicsStrength = ReadInt(L"movement.physicsStrength", 0, 500) / 100.0f;
    s.inertia = ReadInt(L"movement.inertia", 20, 600) / 100.0f;
    s.springStiffness = ReadInt(L"movement.springStiffness", 10, 600) / 100.0f;
    s.damping = ReadInt(L"movement.damping", 3, 200) / 100.0f;
    const int deg = ReadInt(L"movement.maxAngleDegrees", 5, 360);
    s.unlimitedAngle = deg >= 180;
    s.maxAngleRad = (float)deg * kPi / 180.0f;
    s.edgeBounce = ReadInt(L"movement.edgeBounceIntensity", 0, 400) / 100.0f;
    s.clickRecoil = ReadInt(L"clicks.clickRecoilIntensity", 0, 400) / 100.0f;
    s.squashStretch = ReadInt(L"movement.squashStretchAmount", 0, 300) / 100.0f;
    s.scrollNudge = ReadInt(L"clicks.scrollNudge", 0, 400) / 100.0f;
    s.motionBlur = Wh_GetIntSetting(L"movement.motionBlur") != 0;
    s.motionBlurAmount = ReadInt(L"movement.motionBlurAmount", 0, 300) / 100.0f;
    int fps = ReadInt(L"performance.targetFps", 0, 360);
    if (fps != 0 && fps < 30) fps = 30;
    s.targetFps = fps;
    s.disableInFullscreen = Wh_GetIntSetting(L"visibility.disableInFullscreen") != 0;
    s.specialCursorEffects = Wh_GetIntSetting(L"shapes.specialCursorEffects") != 0;
    s.busyCursorSpin = Wh_GetIntSetting(L"shapes.busyCursorSpin") != 0;
    s.cursorSwitchIntensity = ReadInt(L"shapes.cursorSwitchIntensity", 0, 300) / 100.0f;
    s.cursorSwitchFloat = ReadInt(L"shapes.cursorSwitchFloat", 0, 300) / 100.0f;
    s.cursorSwitchSpeed = ReadInt(L"shapes.cursorSwitchSpeed", 30, 250) / 100.0f;
    s.subtleText = Wh_GetIntSetting(L"shapes.subtleModeForTextCursor") != 0;
    s.subtleReduction = ReadInt(L"shapes.subtleModeReduction", 0, 100) / 100.0f;
    s.stabilizer = Wh_GetIntSetting(L"performance.cursorStabilizer") != 0;
    s.idleSaver = Wh_GetIntSetting(L"performance.idleSaver") != 0;
    s.shapeFade = Wh_GetIntSetting(L"shapes.shapeCrossfade") != 0;
    s.appearAnim = Wh_GetIntSetting(L"shapes.appearAnimation") != 0;
    s.pressDepth = ReadInt(L"clicks.pressDepth", 0, 200) / 100.0f;
    s.stopJelly = ReadInt(L"movement.stopJelly", 0, 300) / 100.0f;
    s.shakeToFind = Wh_GetIntSetting(L"extras.shakeToFind") != 0;
    s.shakeSize = ReadInt(L"extras.shakeToFindSize", 150, 400) / 100.0f;
    s.idleNap = Wh_GetIntSetting(L"idle.idleNap") != 0;
    s.dizzySpin = Wh_GetIntSetting(L"extras.dizzySpin") != 0;
    s.heavyDrag = Wh_GetIntSetting(L"extras.heavyDrag") != 0;
    s.holdToCharge = Wh_GetIntSetting(L"clicks.holdToCharge") != 0;
    s.floatingShadow = Wh_GetIntSetting(L"extras.floatingShadow") != 0;
    s.sparklePop = Wh_GetIntSetting(L"extras.sparklePop") != 0;
    s.sparkleElsewhere = Wh_GetIntSetting(L"extras.sparkleElsewhere") != 0;
    PCWSTR mode = Wh_GetStringSetting(L"visibility.pointerHiding");
    if (mode) {
        s.pointerHiding = !wcscmp(mode, L"swap") ? 2 : (!wcscmp(mode, L"magnification") ? 1 : 0);
        Wh_FreeStringSetting(mode);
    } else {
        s.pointerHiding = 0;
    }
    s.idleAntics = Wh_GetIntSetting(L"idle.idleAntics") != 0;
    s.anticsDist = (float)ReadInt(L"idle.anticsDistance", 30, 160);
    s.afkDelayMs = (ULONGLONG)ReadInt(L"idle.afkDelay", 1, 600) * 1000;
    s.idleMicroLife = Wh_GetIntSetting(L"idle.idleMicroLife") != 0;
    s.multiClickFlourish = Wh_GetIntSetting(L"clicks.multiClickFlourish") != 0;
    s.tripleClickRotate = Wh_GetIntSetting(L"clicks.tripleClickRotate") != 0;
    s.skidAndBonkJuice = Wh_GetIntSetting(L"extras.skidAndBonkJuice") != 0;
    s.chargeAura = Wh_GetIntSetting(L"clicks.chargeAura") != 0;
    s.cursorPersonalitiesV2 = Wh_GetIntSetting(L"shapes.cursorPersonalitiesV2") != 0;
    s.rareAntics = Wh_GetIntSetting(L"idle.rareAntics") != 0;
    s.autoHide = Wh_GetIntSetting(L"visibility.autoHide") != 0;
    s.autoHideMs = (ULONGLONG)ReadInt(L"visibility.autoHideAfterSeconds", 1, 3600) * 1000;
    s.hideWhileTyping = Wh_GetIntSetting(L"visibility.hideWhileTyping") != 0;
    s.excludeFromCapture = Wh_GetIntSetting(L"visibility.excludeFromCapture") != 0;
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

static std::atomic<bool> g_wantKeys{false};        // "Hide while typing" is on
static std::atomic<HWND> g_inputHwnd{nullptr};
static std::atomic<uint32_t> g_typeSeq{0};         // bumped on each typing key press
static std::atomic<uint32_t> g_clickSeq{0};        // bumped on each mouse button / wheel event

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
    g_clickSeq.fetch_add(1, std::memory_order_relaxed);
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

// Keyboard Raw Input is registered only while "Hide while typing" is on.
static bool g_keysRegistered = false;  // input thread only

static void SyncKeyboardRawInput(HWND hwnd, bool force) {
    const bool want = hwnd && g_wantKeys.load();
    if (want == g_keysRegistered && !(force && want)) return;
    RAWINPUTDEVICE rid = {};
    rid.usUsagePage = 0x01;  // HID_USAGE_PAGE_GENERIC
    rid.usUsage = 0x06;      // HID_USAGE_GENERIC_KEYBOARD
    rid.dwFlags = want ? RIDEV_INPUTSINK : RIDEV_REMOVE;
    rid.hwndTarget = want ? hwnd : nullptr;
    if (RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        g_keysRegistered = want;
    } else {
        Wh_Log(L"Keyboard Raw Input registration failed (%lu)", GetLastError());
    }
}

// Text-producing and text-editing keys only, and not as part of a Ctrl / Alt / Win shortcut.
static bool IsTypingKey(USHORT vk) {
    const bool typing = (vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9') || vk == VK_SPACE ||
                        vk == VK_BACK || vk == VK_RETURN || vk == VK_DELETE ||
                        (vk >= VK_NUMPAD0 && vk <= VK_DIVIDE) || (vk >= VK_OEM_1 && vk <= VK_OEM_3) ||
                        (vk >= VK_OEM_4 && vk <= VK_OEM_8) || vk == VK_OEM_102;
    if (!typing) return false;
    auto down = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
    if (down(VK_LWIN) || down(VK_RWIN)) return false;
    if (down(VK_RMENU)) return true;  // AltGr types characters (it also reports Ctrl as down)
    return !down(VK_CONTROL) && !down(VK_MENU);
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
                    if (ri->header.dwType == RIM_TYPEKEYBOARD) {
                        if (!(ri->data.keyboard.Flags & RI_KEY_BREAK) && IsTypingKey(ri->data.keyboard.VKey)) {
                            g_typeSeq.fetch_add(1, std::memory_order_relaxed);
                            WakeRender();
                        }
                    } else if (ri->header.dwType == RIM_TYPEMOUSE) {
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
            if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND) {
                RegisterRawMouseInput(hwnd);
                SyncKeyboardRawInput(hwnd, true);
            }
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_UNLOCK || wParam == WTS_CONSOLE_CONNECT) {
                RegisterRawMouseInput(hwnd);
                SyncKeyboardRawInput(hwnd, true);
            }
            return 0;
        case WM_APP_KEYS:
            SyncKeyboardRawInput(hwnd, false);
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
        if (GetObjectW(hbmMask, sizeof(mb), &mb) && mb.bmWidth > 0 && mb.bmWidth <= 512 &&
            mb.bmHeight >= ch && mb.bmHeight <= 1024) {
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
    std::vector<uint32_t> f1, f2;
    bool haveF1 = false, haveF2 = false;
    if (!usedDirect && surfOk && !img.blank) {
        if (RenderCursorFrame(surf, cur, 1, cw, ch, kImageMargin, f1)) {
            if (f1 != img.frames[0]) {
                animated = true;
                haveF1 = true;
            } else if (RenderCursorFrame(surf, cur, 2, cw, ch, kImageMargin, f2) && f2 != img.frames[0]) {
                animated = true;
                haveF1 = true;
                haveF2 = true;
            }
        }
    }
    if (animated) {
        int startStep = 1;
        bool stopCapture = false;
        if (haveF1) {
            if (CountVisible(f1) < 2) {
                stopCapture = true;
            } else {
                img.frames.push_back(std::move(f1));
                startStep = 2;
                if (haveF2) {
                    if (CountVisible(f2) < 2) stopCapture = true;
                    else {
                        img.frames.push_back(std::move(f2));
                        startStep = 3;
                    }
                }
            }
        }
        for (int step = startStep; !stopCapture && step < kMaxAniFrames; ++step) {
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

// SWAR 16-bit lane bilinear sample of premultiplied ARGB (valid for guaranteed u > -1, v > -1).
static inline uint32_t SampleBilinear(const uint32_t* p, int w, int h, float u, float v) {
    const int x0 = (int)(u + 1.0f) - 1;
    const int y0 = (int)(v + 1.0f) - 1;
    const float fx = u - (float)x0;
    const float fy = v - (float)y0;
    uint32_t c00, c10, c01, c11;
    if (x0 >= 0 && y0 >= 0 && x0 + 1 < w && y0 + 1 < h) {
        const uint32_t* r0 = p + (size_t)y0 * (size_t)w + (size_t)x0;
        const uint32_t* r1 = r0 + (size_t)w;
        c00 = r0[0];
        if (fx < 0.002f && fy < 0.002f) return c00;
        c10 = r0[1];
        c01 = r1[0];
        c11 = r1[1];
    } else {
        c00 = Fetch(p, w, h, x0, y0);
        if (fx < 0.002f && fy < 0.002f) return c00;
        c10 = Fetch(p, w, h, x0 + 1, y0);
        c01 = Fetch(p, w, h, x0, y0 + 1);
        c11 = Fetch(p, w, h, x0 + 1, y0 + 1);
    }
    if ((c00 | c10 | c01 | c11) == 0u) return 0u;
    const uint32_t ifx = (uint32_t)(fx * 256.0f + 0.5f);
    const uint32_t ify = (uint32_t)(fy * 256.0f + 0.5f);
    const uint32_t w11 = (ifx * ify + 128u) >> 8;
    const uint32_t w10 = ifx - w11;
    const uint32_t w01 = ify - w11;
    const uint32_t w00 = 256u - ifx - ify + w11;
    // Max lane value: 255 * 256 + 128 = 65408 < 65535 (zero overflow into adjacent 16-bit lane).
    const uint32_t rb = ((c00 & 0x00FF00FFu) * w00 + (c10 & 0x00FF00FFu) * w10 +
                         (c01 & 0x00FF00FFu) * w01 + (c11 & 0x00FF00FFu) * w11 + 0x00800080u) >> 8;
    const uint32_t ag = (((c00 >> 8) & 0x00FF00FFu) * w00 + ((c10 >> 8) & 0x00FF00FFu) * w10 +
                         ((c01 >> 8) & 0x00FF00FFu) * w01 + ((c11 >> 8) & 0x00FF00FFu) * w11 + 0x00800080u) >> 8;
    return (rb & 0x00FF00FFu) | ((ag & 0x00FF00FFu) << 8);
}

// Interior SWAR bilinear sample (caller ensures w >= 2, h >= 2; clamped against float step drift).
static inline uint32_t SampleBilinearFast(const uint32_t* p, int w, int h, float u, float v) {
    const int x0 = ClampI((int)u, 0, w - 2);
    const int y0 = ClampI((int)v, 0, h - 2);
    const uint32_t* r0 = p + (size_t)y0 * (size_t)w + (size_t)x0;
    const uint32_t* r1 = r0 + (size_t)w;
    const uint32_t c00 = r0[0];
    const float fx = ClampF(u - (float)x0, 0.0f, 1.0f);
    const float fy = ClampF(v - (float)y0, 0.0f, 1.0f);
    if (fx < 0.002f && fy < 0.002f) return c00;
    const uint32_t c10 = r0[1];
    const uint32_t c01 = r1[0];
    const uint32_t c11 = r1[1];
    if ((c00 | c10 | c01 | c11) == 0u) return 0u;
    const uint32_t ifx = (uint32_t)(fx * 256.0f + 0.5f);
    const uint32_t ify = (uint32_t)(fy * 256.0f + 0.5f);
    const uint32_t w11 = (ifx * ify + 128u) >> 8;
    const uint32_t w10 = ifx - w11;
    const uint32_t w01 = ify - w11;
    const uint32_t w00 = 256u - ifx - ify + w11;
    const uint32_t rb = ((c00 & 0x00FF00FFu) * w00 + (c10 & 0x00FF00FFu) * w10 +
                         (c01 & 0x00FF00FFu) * w01 + (c11 & 0x00FF00FFu) * w11 + 0x00800080u) >> 8;
    const uint32_t ag = (((c00 >> 8) & 0x00FF00FFu) * w00 + ((c10 >> 8) & 0x00FF00FFu) * w10 +
                         ((c01 >> 8) & 0x00FF00FFu) * w01 + ((c11 >> 8) & 0x00FF00FFu) * w11 + 0x00800080u) >> 8;
    return (rb & 0x00FF00FFu) | ((ag & 0x00FF00FFu) << 8);
}

// ---------------------------------------------------------------------------
// Magnification API (loaded on demand, and reloadable after a failure)
// ---------------------------------------------------------------------------

// True while the system pointers are swapped for the invisible one (read by the crash filter).
static std::atomic<bool> g_blankActive{false};
static std::atomic<ULONGLONG> g_lastSelfReloadMs{0};

static void ReloadCursors() {
    g_lastSelfReloadMs.store(GetTickCount64(), std::memory_order_relaxed);
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
}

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
        if (!init || !uninit || !show) {
            Unload();
            return false;
        }
        initialized = init() != FALSE;
        if (initialized) {
            // An instance that was killed while the pointer was hidden cannot show it again; do it now,
            // before this instance hides anything.
            show(TRUE);
            g_magShowFn.store(show);
        } else {
            Unload();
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

// Only the process that owns a window can set this, so explorer.exe calls it for the band window.
static void ApplyCaptureExclusion(HWND w, bool exclude) {
    if (!w || g_osBuild < kCaptureExclusionMinBuild) return;
    const DWORD want = exclude ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE;
    DWORD have = WDA_NONE;
    if (GetWindowDisplayAffinity(w, &have) && have == want) return;
    if (!SetWindowDisplayAffinity(w, want)) Wh_Log(L"SetWindowDisplayAffinity failed (%lu)", GetLastError());
}

// Resting on a taskbar thumbnail starts Aero Peek, which fades every window that has not opted out, the overlay
// included. Only the process that owns a window can set this.
static void ExcludeFromPeek(HWND w) {
    if (!w) return;
    const BOOL on = TRUE;
    const HRESULT hr = DwmSetWindowAttribute(w, DWMWA_EXCLUDED_FROM_PEEK, &on, sizeof(on));
    if (FAILED(hr)) Wh_Log(L"DWMWA_EXCLUDED_FROM_PEEK failed (0x%08X)", (unsigned)hr);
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
enum { CR_NONE = 0, CR_ARRIVE, CR_HOVER, CR_COME, CR_FLEE, CR_LEAVE, CR_PERCH };

// Fixed-cap analytical SDF canvas overlays (world pixel coords, zero heap allocations).
struct ExtraArc {
    float wx = 0.0f, wy = 0.0f;
    float r = 10.0f, thick = 1.6f, glowW = 0.0f;
    float a0 = 0.0f, sweep = 6.2831853f;
    float alpha = 1.0f;
    uint8_t cr = 255, cg = 255, cb = 255;
};
struct ExtraSeg {
    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
    float sag = 0.0f;
    float thick = 1.1f, alpha = 1.0f;
    uint8_t cr = 255, cg = 255, cb = 255;
    bool dashed = false;
    bool pinTip = false;  // snap (x0, y0) to exact post-spring cursor tip before drawing
};
struct ExtraOrb {
    float wx = 0.0f, wy = 0.0f;
    float r = 5.0f, glowR = 11.0f, alpha = 1.0f;
    uint8_t cr = 255, cg = 255, cb = 255;
    uint8_t hiR = 255, hiG = 255, hiB = 255;
    uint8_t style = 0;  // 0 glowing orb, 1 red/white fishing bobber
};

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
    bool UpdateUserHide(POINT pt, ULONGLONG nowMs);
    void ResetUserHide(POINT pt, ULONGLONG nowMs);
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

    void ApplyButtonEvent(bool down, uint8_t button, CursorKind kind, bool special, float live, float clickGain,
                          ULONGLONG nowMs, Vec2 pos);
    void Frame(float dt, ULONGLONG nowMs);
    void Deactivate();
    void SoftDeactivate();
    void ResetDynamics();
    void EnterCooldown(ULONGLONG nowMs, ULONGLONG durationMs, bool reloadMag, const wchar_t* reason);
    bool SetNativeHidden(bool hide);
    bool EnsureCanvas(int size);
    void DestroyCanvas();
    size_t RasterizeToRegion(uint32_t* dst, int dstW, int originX, int originY,
                             const CursorImage& img, const std::vector<uint32_t>& src,
                             const Mat2& Ain, Vec2 offset, int& regX0, int& regY0, int& regX1, int& regY1,
                             int& outX0, int& outY0, int& outX1, int& outY1, bool computeOnly);
    size_t RasterizeToBuffer(uint32_t* dst, int prevDirty[4], const CursorImage& img,
                             const std::vector<uint32_t>& src, const Mat2& Ain, Vec2 offset,
                             int& outX0, int& outY0, int& outX1, int& outY1);
    size_t Rasterize(const CursorImage& img, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                     Vec2 blurVec, float blurDTheta, float blurCurvAng, bool blurActive);
    void BlendFade(const CursorImage& old, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                   float t);
    void ApplyFloatingShadow();
    bool PresentOverlay(int ix, int iy, BYTE alpha);
    void FlushEvents();
    float Rand01();
    void SpawnSparkles(Vec2 origin, int count, float speed, bool ring, Vec2 dir = Vec2(), float spread = 0.0f);
    void SpawnSparklesPal(Vec2 origin, int count, float speed, bool ring, const uint8_t (*pal)[3], int palLen,
                          Vec2 dir = Vec2(), float spread = 0.0f, uint8_t flags = 0);
    struct Sparkle;
    Sparkle* NewParticle();
    void EmitParticle(Vec2 p, Vec2 v, int shape, float size, float life, uint8_t r, uint8_t g, uint8_t b, float spin,
                      float grav, float dragK, float sway, uint8_t flags = 0);
    void PushArc(const ExtraArc& a) {
        if (m_extraArcN < 4) m_extraArcs[m_extraArcN++] = a;
    }
    void PushSeg(const ExtraSeg& s) {
        if (m_extraSegN < 4) m_extraSegs[m_extraSegN++] = s;
    }
    void PushOrb(const ExtraOrb& o) {
        if (m_extraOrbN < 6) m_extraOrbs[m_extraOrbN++] = o;
    }
    void DrawExtraArcs(int vix, int viy);
    void DrawExtraSegs(int vix, int viy);
    void DrawExtraOrbs(int vix, int viy);
    void DrawCanvasExtras(int vix, int viy);
    // creatures (bird, butterfly, golden bee, glowing firefly)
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
    std::vector<int> m_linRowMin;      // per-row non-empty spans inside m_linSrcBuf
    std::vector<int> m_linRowMax;
    float m_shutterLut[256] = {};
    float m_cachedShutterE = -1.0f;
    int m_tempDirty[4] = {0, 0, -1, -1};
    int m_fadeDirty[4] = {0, 0, -1, -1};
    int m_dirtyBox[4] = {0, 0, -1, -1};       // live non-zero region in m_bits
    int m_prevPresentDirty[4] = {0, 0, -1, -1};
    int m_tempCanvasSize = 0;
    int m_fadeCanvasSize = 0;
    POINT m_lastPresentDst = {0, 0};
    int m_lastPresentSize = 0;
    BYTE m_lastPresentAlpha = 255;
    bool m_prevPresentValid = false;
    ULONGLONG m_lastBlurMs = 0, m_lastFadeMs = 0, m_lastShadowMs = 0;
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
    std::vector<RECT> m_monitorsTmp;
    RECT m_lastMonRect = {0, 0, 0, 0};
    bool m_lastMonRectValid = false;
    RECT m_cachedClip = {0, 0, 0, 0};
    bool m_cachedHaveClip = false;
    ULONGLONG m_tClip = 0;
    ULONGLONG m_tMon = 0, m_tSys = 0, m_tEnv = 0, m_tTop = 0, m_tOcc = 0, m_tDpi = 0, m_tMonDpi = 0;
    UINT m_lastDpi = 96;
    float m_dpiScale = 1.0f;
    int m_basePointerSize = 32;
    int m_lastPointerPx = 0;
    int m_lastStablePx = 0;
    bool m_paused = false;

    // --- auto-hide, hide while typing ---
    ULONGLONG m_userActiveMs = 0;  // last mouse movement / button / wheel
    POINT m_userPos = {0, 0};
    POINT m_typePos = {0, 0};
    uint32_t m_seenTypeSeq = 0, m_seenClickSeq = 0;
    bool m_typingHidden = false;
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

    // --- press depth / double & triple-click ---
    float m_press = 0.0f, m_pressV = 0.0f;
    ULONGLONG m_lastDownMs[4] = {0, 0, 0, 0};
    uint8_t m_clickStreak[4] = {0, 0, 0, 0};
    float m_triSpin = 0.0f, m_triSpinT = 0.0f, m_triSpinDir = 1.0f;
    bool m_dblHeartNext = true;

    // --- V2.0.0 everyday flourishes ---
    float m_microAmp = 0.0f, m_microAmpV = 0.0f, m_microTilt = 0.0f, m_microTiltV = 0.0f;
    bool m_microDone = false;
    float m_helpWob = 0.0f, m_helpWobT = 0.0f;
    float m_waveEnv = 0.0f, m_waveT = 0.0f;
    float m_bonkWob = 0.0f, m_bonkT = 0.0f;
    ULONGLONG m_lastSkidMs = 0, m_lastBonkMs = 0;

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
        uint8_t shape = 0;   // 0 dot, 1 star, 2 dash, 3 ring, 4 heart, 5 Z, 6 note, 7 teardrop, 8 glow orb
        uint8_t r = 255, g = 255, b = 255;
        uint8_t flags = 0;   // SPK_INSTANT | SPK_NO_BLOOP | SPK_SOFT_GLOW
    };
    Sparkle m_spark[kMaxSparkles];
    bool m_hadSparkles = false;
    uint32_t m_rng = 0x9E3779B9u;

    // --- analytical SDF canvas extras (fixed-cap, zero heap alloc) ---
    ExtraArc m_extraArcs[4];
    int m_extraArcN = 0;
    ExtraSeg m_extraSegs[4];
    int m_extraSegN = 0;
    ExtraOrb m_extraOrbs[6];
    int m_extraOrbN = 0;
    bool m_hadExtras = false;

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
    int m_bagLen = 0, m_bagPos = 0;
    int m_rareBag[kRareActCount] = {};
    int m_rarePos = kRareActCount;
    int m_actsUntilRare = 2;
    bool m_lastActWasCreature = false;
    int m_sessionActs = 0;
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
    float m_chargeMoteT = 0.0f;
    float m_chargeBurstT = 0.0f, m_chargeBurstLvl = 0.0f;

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
    int m_crKind = 0, m_crMode = CR_NONE, m_crVar = 0;  // kind: 0 bird, 1 butterfly, 2 bee, 3 firefly
    float m_crT = 0.0f, m_crHeading = 0.0f, m_crSpeed = 0.0f, m_crAlpha = 0.0f, m_crScale = 1.0f, m_crPhase = 0.0f;
    float m_crFace = 1.0f, m_crFaceS = 1.0f, m_crFaceSV = 0.0f;
    float m_crTilt = 0.0f, m_crTiltV = 0.0f, m_crAlert = 0.0f, m_crAlertPop = 0.0f, m_crAlertPopV = 0.0f;
    float m_crBlinkT = 2.4f, m_crBlink = 0.0f, m_crMoteT = 0.0f;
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
    uint8_t m_fxTail = 0;  // all 8 bits mapped to exact rendered tailWorld (see Frame())
    bool m_fxTip = false;  // Act 26 wand tip dust emitted from exact rendered cursor tip
    uint8_t m_fxTipKind = 0;
    int m_canvasHalf = 0;
    ULONGLONG m_canvasShrinkMs = 0;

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
    m_userActiveMs = GetTickCount64();
    m_typingHidden = false;
    m_seenTypeSeq = g_typeSeq.load();
    ApplyCaptureExclusion(m_hwnd, m_S.excludeFromCapture);
    ExcludeFromPeek(m_hwnd);
}

void Engine::RefreshMonitors() {
    m_monitorsTmp.clear();
    EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&m_monitorsTmp));
    if (!m_monitorsTmp.empty()) m_monitors.swap(m_monitorsTmp);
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
    if (h == m_hUpArrow) return CursorKind::UpArrow;
    if (h == m_hHelp) return CursorKind::Help;
    if (h == m_hPin) return CursorKind::Pin;
    if (h == m_hPerson) return CursorKind::Person;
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
    // Taskbar flyouts and other shell surfaces can look fullscreen; they are not games or videos.
    bool shellFg = false;
    if (HWND fg = GetForegroundWindow()) {
        DWORD fgPid = 0, shellPid = 0;
        GetWindowThreadProcessId(fg, &fgPid);
        if (HWND sh = GetShellWindow()) GetWindowThreadProcessId(sh, &shellPid);
        wchar_t cls[64] = {};
        GetClassNameW(fg, cls, 64);
        shellFg = (shellPid && fgPid == shellPid) || wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0;
    }
    if (m_S.disableInFullscreen && !shellFg) {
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

void Engine::ResetUserHide(POINT pt, ULONGLONG nowMs) {
    m_userPos = pt;
    m_userActiveMs = nowMs;
    m_typingHidden = false;
    m_seenTypeSeq = g_typeSeq.load(std::memory_order_relaxed);
    m_seenClickSeq = g_clickSeq.load(std::memory_order_relaxed);
}

// True while the pointer should stay hidden because of typing or inactivity.
bool Engine::UpdateUserHide(POINT pt, ULONGLONG nowMs) {
    const uint32_t clicks = g_clickSeq.load(std::memory_order_relaxed);
    const uint32_t typed = g_typeSeq.load(std::memory_order_relaxed);
    const bool clicked = clicks != m_seenClickSeq;
    if (clicked || pt.x != m_userPos.x || pt.y != m_userPos.y) {
        m_userPos = pt;
        m_userActiveMs = nowMs;
    }
    m_seenClickSeq = clicks;
    if (typed != m_seenTypeSeq) {
        m_seenTypeSeq = typed;
        if (m_S.hideWhileTyping) {
            m_typingHidden = true;
            m_typePos = pt;
        }
    }
    // A few pixels of slack, so desk vibration while typing does not bring the pointer back.
    const int slack = MaxI(2, (int)(3.0f * m_dpiScale));
    if (m_typingHidden && (!m_S.hideWhileTyping || clicked || abs((int)(pt.x - m_typePos.x)) > slack ||
                           abs((int)(pt.y - m_typePos.y)) > slack)) {
        m_typingHidden = false;
        m_userActiveMs = nowMs;
    }
    return m_typingHidden || (m_S.autoHide && nowMs - m_userActiveMs >= m_S.autoHideMs + kAutoHideFadeMs);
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
    if (g_spiSetCursors.exchange(false)) {
        const ULONGLONG selfMs = g_lastSelfReloadMs.load(std::memory_order_relaxed);
        const bool isSelf = (selfMs != 0 && nowMs >= selfMs && nowMs - selfMs < 250);
        if (!isSelf && m_blankActive) {
            // An external SPI_SETCURSORS (Settings / Mouse Properties) already restored the system pointers.
            // Drop our stale swap bookkeeping without a redundant reload so UpdateBlank re-swaps with fresh pictures.
            m_blankActive = false;
            g_blankActive.store(false);
            m_blanked.clear();
            m_lastRestoreMs = 0;
            Wh_SetIntValue(g_hiddenKey, 0);
            g_themeDirty.store(true);
        } else if (isSelf) {
            g_themeDirty.store(false);
        }
    }
    if (g_themeDirty.exchange(false)) {
        const ULONGLONG selfMs = g_lastSelfReloadMs.load(std::memory_order_relaxed);
        const bool isSelf = (selfMs != 0 && nowMs >= selfMs && nowMs - selfMs < 250);
        const int base = PointerBaseSize();
        if (!isSelf || base != m_basePointerSize) {
            RefreshSysCursors();
            m_basePointerSize = base;
            ClearCursorCache();
            RefreshMonitors();
            m_tMon = nowMs;
            m_lastMonRectValid = false;
        }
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
    // Hand back blur / cross-fade / shadow scratch buffers independently once disabled or idle.
    if (((!m_S.motionBlur && !m_wasBlurred) || (m_apPhase == AP_HOME && nowMs - m_lastBlurMs > 8000)) &&
        (m_tempBuf.capacity() || m_accumBuf.capacity() || m_linSrcBuf.capacity() ||
         m_linRowMin.capacity() || m_linRowMax.capacity())) {
        std::vector<uint32_t>().swap(m_tempBuf);
        std::vector<AccumPx>().swap(m_accumBuf);
        std::vector<AccumPx>().swap(m_linSrcBuf);
        std::vector<int>().swap(m_linRowMin);
        std::vector<int>().swap(m_linRowMax);
        m_tempDirty[0] = m_tempDirty[1] = 0;
        m_tempDirty[2] = m_tempDirty[3] = -1;
        m_tempCanvasSize = 0;
    }
    if (((!m_S.shapeFade && !m_fadeImg) || (m_apPhase == AP_HOME && nowMs - m_lastFadeMs > 8000)) &&
        m_fadeBuf.capacity()) {
        std::vector<uint32_t>().swap(m_fadeBuf);
        m_fadeDirty[0] = m_fadeDirty[1] = 0;
        m_fadeDirty[2] = m_fadeDirty[3] = -1;
        m_fadeCanvasSize = 0;
    }
    if ((!m_S.floatingShadow || (m_apPhase == AP_HOME && nowMs - m_lastShadowMs > 8000)) &&
        (m_shSrc.capacity() || m_shTmp.capacity() || m_shDst.capacity())) {
        std::vector<float>().swap(m_shSrc);
        std::vector<float>().swap(m_shTmp);
        std::vector<float>().swap(m_shDst);
    }
    if (g_displayDirty.exchange(false) || nowMs - m_tMon > 1500) {
        RefreshMonitors();
        m_tMon = nowMs;
        m_lastMonRectValid = false;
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
    // Windows redraws the pointer on the next mouse move only; without this a resting pointer stays invisible.
    POINT at;
    if (GetCursorPos(&at)) SetCursorPos(at.x, at.y);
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
        // Where Magnification cannot hide the pointer, both pointers show until the swap happens.
        const bool broken = g_osBuild >= kMagnificationBrokenBuild;
        const ULONGLONG delayMs = broken ? kBrokenBuildBlankDelayMs : (quick ? kBlankQuickDelayMs : kBlankDelayMs);
        const ULONGLONG coolMs =
            broken ? kBrokenBuildBlankCooldownMs : (quick ? kBlankQuickCooldownMs : kBlankRestoreCooldownMs);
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
    m_linRowMin.clear();
    m_linRowMax.clear();
    m_fadeBuf.clear();
    m_tempDirty[0] = m_tempDirty[1] = 0;
    m_tempDirty[2] = m_tempDirty[3] = -1;
    m_fadeDirty[0] = m_fadeDirty[1] = 0;
    m_fadeDirty[2] = m_fadeDirty[3] = -1;
    m_dirtyBox[0] = m_dirtyBox[1] = 0;
    m_dirtyBox[2] = m_dirtyBox[3] = -1;
    m_prevPresentDirty[0] = m_prevPresentDirty[1] = 0;
    m_prevPresentDirty[2] = m_prevPresentDirty[3] = -1;
    m_tempCanvasSize = 0;
    m_fadeCanvasSize = 0;
    m_prevPresentValid = false;
    m_canvasSize = 0;
    m_canvasHalf = 0;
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
    GdiFlush();  // new DIB is OS-zeroed; flush once after selection instead of every PresentOverlay
    m_dib = dib;
    m_bits = reinterpret_cast<uint32_t*>(bits);
    m_canvasSize = size;
    m_canvasHalf = size / 2;
    m_dirtyBox[0] = m_dirtyBox[1] = 0;
    m_dirtyBox[2] = m_dirtyBox[3] = -1;
    m_prevPresentDirty[0] = m_prevPresentDirty[1] = 0;
    m_prevPresentDirty[2] = m_prevPresentDirty[3] = -1;
    m_prevPresentValid = false;
    m_forceRaster = true;
    return true;
}

size_t Engine::RasterizeToRegion(uint32_t* dst, int dstW, int originX, int originY,
                                 const CursorImage& img, const std::vector<uint32_t>& src,
                                 const Mat2& Ain, Vec2 offset, int& regX0, int& regY0, int& regX1, int& regY1,
                                 int& outX0, int& outY0, int& outX1, int& outY1, bool computeOnly) {
    if (m_canvasSize <= 0 || img.w <= 0 || img.h <= 0 || src.size() < (size_t)img.w * (size_t)img.h) {
        regX0 = regY0 = 0; regX1 = regY1 = -1;
        outX0 = outY0 = 0; outX1 = outY1 = -1;
        return 0;
    }
    const int size = m_canvasSize;
    const int half = size / 2;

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
    const bool tailOn = fabsf(m_tailAmp) > 0.02f && m_tailLen >= 1.0f;
    const uint32_t* px = src.data();

    // Fast path: exact identity transform (row-memcpy directly, zero bilinear math).
    const bool isIdent = !tailOn && fabsf(A.a - 1.0f) < 1e-4f && fabsf(A.d - 1.0f) < 1e-4f &&
                         fabsf(A.b) < 1e-4f && fabsf(A.c) < 1e-4f &&
                         fabsf(offset.x) < 1e-3f && fabsf(offset.y) < 1e-3f &&
                         fabsf(img.hx - floorf(img.hx + 0.5f)) < 1e-3f &&
                         fabsf(img.hy - floorf(img.hy + 0.5f)) < 1e-3f;
    if (isIdent) {
        const int dstBaseX = half - (int)floorf(img.hx + 0.5f);
        const int dstBaseY = half - (int)floorf(img.hy + 0.5f);
        const int sx0 = MaxI(0, -dstBaseX);
        const int sy0 = MaxI(0, -dstBaseY);
        const int sx1 = MinI(img.w - 1, size - 1 - dstBaseX);
        const int sy1 = MinI(img.h - 1, size - 1 - dstBaseY);
        if (computeOnly) {
            if (sx1 >= sx0 && sy1 >= sy0) {
                regX0 = dstBaseX + sx0; regY0 = dstBaseY + sy0;
                regX1 = dstBaseX + sx1; regY1 = dstBaseY + sy1;
            } else {
                regX0 = regY0 = 0; regX1 = regY1 = -1;
            }
            return 0;
        }
        int tMinX = size, tMinY = size, tMaxX = -1, tMaxY = -1;
        size_t visiblePx = 0;
        if (dst && sx1 >= sx0 && sy1 >= sy0) {
            const size_t copyBytes = (size_t)(sx1 - sx0 + 1) * 4u;
            const int nCopy = sx1 - sx0;
            for (int sy = sy0; sy <= sy1; ++sy) {
                const uint32_t* sRow = px + (size_t)sy * (size_t)img.w + (size_t)sx0;
                const int dy = dstBaseY + sy;
                uint32_t* dRow = dst + (size_t)(dy - originY) * (size_t)dstW + (size_t)(dstBaseX + sx0 - originX);
                memcpy(dRow, sRow, copyBytes);
                int rMin = size, rMax = -1;
                for (int i = 0; i <= nCopy; ++i) {
                    const uint32_t sample = sRow[i];
                    if (!sample) continue;
                    const int dx = dstBaseX + sx0 + i;
                    if (dx < rMin) rMin = dx;
                    rMax = dx;
                    if ((sample >> 24) > 16u) ++visiblePx;
                }
                if (rMax >= rMin) {
                    if (rMin < tMinX) tMinX = rMin;
                    if (rMax > tMaxX) tMaxX = rMax;
                    if (dy < tMinY) tMinY = dy;
                    tMaxY = dy;
                }
            }
        }
        if (tMaxX >= tMinX && tMaxY >= tMinY) {
            outX0 = tMinX; outY0 = tMinY; outX1 = tMaxX; outY1 = tMaxY;
        } else {
            outX0 = outY0 = 0; outX1 = outY1 = -1;
        }
        return visiblePx;
    }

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
    // Correct tail pad: max bend reaches gg^2 * |m_tailAmp| = 1.96 * |m_tailAmp| perpendicular to m_tailDir.
    float tailPad = 0.0f;
    if (tailOn) {
        const Vec2 tPerp = {-m_tailDir.y, m_tailDir.x};
        const Vec2 aPerp = {A.a * tPerp.x + A.b * tPerp.y, A.c * tPerp.x + A.d * tPerp.y};
        tailPad = fabsf(m_tailAmp) * 1.96f * Len(aPerp) + 2.5f;
    }
    const int x0 = ClampI((int)floorf(cx + minX - tailPad) - 1, 0, size - 1);
    const int x1 = ClampI((int)ceilf(cx + 1.0f + maxX + tailPad) + 1, 0, size - 1);
    const int y0 = ClampI((int)floorf(cy + minY - tailPad) - 1, 0, size - 1);
    const int y1 = ClampI((int)ceilf(cy + 1.0f + maxY + tailPad) + 1, 0, size - 1);
    if (computeOnly) {
        regX0 = x0; regY0 = y0; regX1 = x1; regY1 = y1;
        return 0;
    }
    if (!dst || x1 < x0 || y1 < y0) {
        outX0 = outY0 = 0; outX1 = outY1 = -1;
        return 0;
    }

    int tMinX = size, tMinY = size, tMaxX = -1, tMaxY = -1;
    size_t visiblePx = 0;
    const float fw = (float)img.w;
    const float fh = (float)img.h;

    if (!tailOn) {
        const float dxStart = (float)(x0 - half) - offset.x;
        const float baseUx = Hx - 0.5f + Ai.a * dxStart;
        const float baseVx = Hy - 0.5f + Ai.c * dxStart;
        const bool canFast = (img.w >= 2 && img.h >= 2);
        const float uSafeHi = fw - 1.001f;
        const float vSafeHi = fh - 1.001f;
        auto clipAxis = [](float base, float step, float lo, float hi, float& f0, float& f1) -> bool {
            if (fabsf(step) > 1e-6f) {
                const float inv = 1.0f / step;
                float a = (lo - base) * inv;
                float b = (hi - base) * inv;
                if (a > b) { const float tmp = a; a = b; b = tmp; }
                if (a > f0) f0 = a;
                if (b < f1) f1 = b;
                return f0 <= f1;
            }
            return base > lo && base < hi;
        };

        for (int y = y0; y <= y1; ++y) {
            const float dy = (float)(y - half) - offset.y;
            const float uRow0 = baseUx + Ai.b * dy;
            const float vRow0 = baseVx + Ai.d * dy;
            float xf0 = 0.0f, xf1 = (float)(x1 - x0);
            if (!clipAxis(uRow0, Ai.a, -0.9999f, fw - 0.0001f, xf0, xf1)) continue;
            if (!clipAxis(vRow0, Ai.c, -0.9999f, fh - 0.0001f, xf0, xf1)) continue;
            if (xf0 > xf1) continue;
            const int rx0 = MaxI(x0, x0 + (int)floorf(xf0));
            const int rx1 = MinI(x1, x0 + (int)ceilf(xf1));
            if (rx1 < rx0) continue;

            int ix0 = rx1 + 1, ix1 = rx0 - 1;
            if (canFast) {
                float ixf0 = (float)(rx0 - x0), ixf1 = (float)(rx1 - x0);
                if (clipAxis(uRow0, Ai.a, 0.0f, uSafeHi, ixf0, ixf1) &&
                    clipAxis(vRow0, Ai.c, 0.0f, vSafeHi, ixf0, ixf1) &&
                    ixf0 <= ixf1) {
                    ix0 = MaxI(rx0, x0 + (int)ceilf(ixf0));
                    ix1 = MinI(rx1, x0 + (int)floorf(ixf1));
                }
            }

            uint32_t* row = dst + (size_t)(y - originY) * (size_t)dstW - (size_t)originX;
            int rMin = size, rMax = -1;
            const int leftEnd = (ix1 >= ix0) ? (ix0 - 1) : rx1;
            float u = uRow0 + Ai.a * (float)(rx0 - x0);
            float v = vRow0 + Ai.c * (float)(rx0 - x0);
            for (int x = rx0; x <= leftEnd; ++x, u += Ai.a, v += Ai.c) {
                if (u <= -1.0f || v <= -1.0f || u >= fw || v >= fh) continue;
                const uint32_t sample = SampleBilinear(px, img.w, img.h, u, v);
                if (!sample) continue;
                row[x] = sample;
                if (x < rMin) rMin = x;
                rMax = x;
                if ((sample >> 24) > 16u) ++visiblePx;
            }
            if (ix1 >= ix0) {
                u = uRow0 + Ai.a * (float)(ix0 - x0);
                v = vRow0 + Ai.c * (float)(ix0 - x0);
                for (int x = ix0; x <= ix1; ++x, u += Ai.a, v += Ai.c) {
                    const uint32_t sample = SampleBilinearFast(px, img.w, img.h, u, v);
                    if (!sample) continue;
                    row[x] = sample;
                    if (x < rMin) rMin = x;
                    rMax = x;
                    if ((sample >> 24) > 16u) ++visiblePx;
                }
                for (int x = ix1 + 1; x <= rx1; ++x, u += Ai.a, v += Ai.c) {
                    if (u <= -1.0f || v <= -1.0f || u >= fw || v >= fh) continue;
                    const uint32_t sample = SampleBilinear(px, img.w, img.h, u, v);
                    if (!sample) continue;
                    row[x] = sample;
                    if (x < rMin) rMin = x;
                    rMax = x;
                    if ((sample >> 24) > 16u) ++visiblePx;
                }
            }
            if (rMax >= rMin) {
                if (rMin < tMinX) tMinX = rMin;
                if (rMax > tMaxX) tMaxX = rMax;
                if (y < tMinY) tMinY = y;
                tMaxY = y;
            }
        }
    } else {
        // 128-entry LUT for (cos(1.7 * gg), sin(1.7 * gg)) over gg in [0, 1.4].
        struct CS { float c, s; };
        static const auto kTailLut = []() {
            std::array<CS, 129> t = {};
            for (int i = 0; i <= 128; ++i) {
                const float ang = 1.7f * (1.4f * (float)i * (1.0f / 128.0f));
                t[i] = {cosf(ang), sinf(ang)};
            }
            return t;
        }();
        constexpr float kGgToIdx = 128.0f / 1.4f;
        const float tailStart = 0.25f * m_tailLen;
        const float invTailSpan = 1.0f / (0.75f * m_tailLen);
        const float tdx = m_tailDir.x;
        const float tdy = m_tailDir.y;
        const float amp = m_tailAmp;
        const float sinP = sinf(m_tailPhase);
        const float cosP = cosf(m_tailPhase);
        const float hxOff = Hx - 0.5f;
        const float hyOff = Hy - 0.5f;
        const float dAlongX = Ai.a * tdx + Ai.c * tdy;
        const float dgX = dAlongX * invTailSpan;
        const float dxStart = (float)(x0 - half) - offset.x;
        for (int y = y0; y <= y1; ++y) {
            const float dy = (float)(y - half) - offset.y;
            float sx0 = Ai.a * dxStart + Ai.b * dy;
            float sy0 = Ai.c * dxStart + Ai.d * dy;
            float g = ((sx0 * tdx + sy0 * tdy) - tailStart) * invTailSpan;
            uint32_t* row = dst + (size_t)(y - originY) * (size_t)dstW - (size_t)originX;
            int rMin = size, rMax = -1;
            for (int x = x0; x <= x1; ++x, sx0 += Ai.a, sy0 += Ai.c, g += dgX) {
                float sx = sx0;
                float sy = sy0;
                if (g > 0.0f) {
                    const float gg = fminf(g, 1.4f);
                    const float fIdx = gg * kGgToIdx;
                    const int iIdx = MinI((int)fIdx, 127);
                    const float frac = fIdx - (float)iIdx;
                    const CS& a0 = kTailLut[iIdx];
                    const CS& a1 = kTailLut[iIdx + 1];
                    const float cG = a0.c + (a1.c - a0.c) * frac;
                    const float sG = a0.s + (a1.s - a0.s) * frac;
                    const float bend = amp * gg * gg * (sinP * cG - cosP * sG);
                    sx += bend * tdy;
                    sy -= bend * tdx;
                }
                const float u = hxOff + sx;
                const float v = hyOff + sy;
                if (u <= -1.0f || v <= -1.0f || u >= fw || v >= fh) continue;
                const uint32_t sample = SampleBilinear(px, img.w, img.h, u, v);
                if (!sample) continue;
                row[x] = sample;
                if (x < rMin) rMin = x;
                rMax = x;
                if ((sample >> 24) > 16u) ++visiblePx;
            }
            if (rMax >= rMin) {
                if (rMin < tMinX) tMinX = rMin;
                if (rMax > tMaxX) tMaxX = rMax;
                if (y < tMinY) tMinY = y;
                tMaxY = y;
            }
        }
    }

    if (tMaxX >= tMinX && tMaxY >= tMinY) {
        outX0 = tMinX; outY0 = tMinY; outX1 = tMaxX; outY1 = tMaxY;
    } else {
        outX0 = outY0 = 0; outX1 = outY1 = -1;
    }
    return visiblePx;
}

size_t Engine::RasterizeToBuffer(uint32_t* dst, int prevDirty[4], const CursorImage& img,
                                 const std::vector<uint32_t>& src, const Mat2& Ain, Vec2 offset,
                                 int& outX0, int& outY0, int& outX1, int& outY1) {
    if (!dst || m_canvasSize <= 0) {
        outX0 = outY0 = 0; outX1 = outY1 = -1;
        return 0;
    }
    ClearRect32(dst, m_canvasSize, prevDirty);
    int rx0, ry0, rx1, ry1;
    const size_t vis = RasterizeToRegion(dst, m_canvasSize, 0, 0, img, src, Ain, offset,
                                         rx0, ry0, rx1, ry1, outX0, outY0, outX1, outY1, false);
    if (outX1 >= outX0 && outY1 >= outY0) {
        prevDirty[0] = outX0; prevDirty[1] = outY0; prevDirty[2] = outX1; prevDirty[3] = outY1;
    } else {
        prevDirty[0] = prevDirty[1] = 0; prevDirty[2] = prevDirty[3] = -1;
    }
    return vis;
}

size_t Engine::Rasterize(const CursorImage& img, const std::vector<uint32_t>& src, const Mat2& Ain, Vec2 offset,
                         Vec2 blurVec, float blurDTheta, float blurCurvAng, bool blurActive) {
    const float maxOff = ClampF(48.0f * m_dpiScale, 48.0f, 160.0f);
    offset.x = ClampF(offset.x, -maxOff, maxOff);
    offset.y = ClampF(offset.y, -maxOff, maxOff);

    int bx0 = 0, by0 = 0, bx1 = -1, by1 = -1;
    if (!blurActive) {
        const size_t vis = RasterizeToBuffer(m_bits, m_dirtyBox, img, src, Ain, offset, bx0, by0, bx1, by1);
        m_box[0] = bx0; m_box[1] = by0; m_box[2] = bx1; m_box[3] = by1;
        return vis;
    }

    const int size = m_canvasSize;
    int tx0 = 0, ty0 = 0, tx1 = -1, ty1 = -1;
    RasterizeToRegion(nullptr, 0, 0, 0, img, src, Ain, offset, tx0, ty0, tx1, ty1, bx0, by0, bx1, by1, true);
    if (tx1 < tx0 || ty1 < ty0) {
        ClearRect32(m_bits, size, m_dirtyBox);
        m_box[0] = m_box[1] = 0; m_box[2] = m_box[3] = -1;
        return 0;
    }
    const int tempW = tx1 - tx0 + 1;
    const int tempH = ty1 - ty0 + 1;
    const size_t tempPx = (size_t)tempW * (size_t)tempH;
    if (m_tempBuf.size() < tempPx) m_tempBuf.resize(tempPx + 1024);
    memset(m_tempBuf.data(), 0, tempPx * 4u);
    m_tempCanvasSize = size;

    const size_t baseVisible = RasterizeToRegion(m_tempBuf.data(), tempW, tx0, ty0, img, src, Ain, offset,
                                                 tx0, ty0, tx1, ty1, bx0, by0, bx1, by1, false);
    if (baseVisible < 2 || bx1 < bx0 || by1 < by0) {
        ClearRect32(m_bits, size, m_dirtyBox);
        m_box[0] = m_box[1] = 0; m_box[2] = m_box[3] = -1;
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

    auto copyTempTight = [&]() {
        ClearRect32(m_bits, size, m_dirtyBox);
        const size_t copyBytes = (size_t)(bx1 - bx0 + 1) * 4u;
        for (int y = by0; y <= by1; ++y) {
            memcpy(m_bits + (size_t)y * (size_t)size + (size_t)bx0,
                   m_tempBuf.data() + (size_t)(y - ty0) * (size_t)tempW + (size_t)(bx0 - tx0), copyBytes);
        }
        m_box[0] = m_dirtyBox[0] = bx0;
        m_box[1] = m_dirtyBox[1] = by0;
        m_box[2] = m_dirtyBox[2] = bx1;
        m_box[3] = m_dirtyBox[3] = by1;
    };

    if (!(maxDisp >= 0.75f)) {
        copyTempTight();
        return baseVisible;
    }

    // Build tight premultiplied linear-light source with 1px zero border + per-row non-empty spans.
    static const auto k255OverA = []() {
        std::array<float, 256> t = {};
        for (int a = 1; a < 256; ++a) t[a] = 255.0f / (float)a;
        return t;
    }();
    const int bw = bx1 - bx0 + 1;
    const int bh = by1 - by0 + 1;
    const int lw = bw + 2;
    const int lh = bh + 2;
    const size_t linTotal = (size_t)lw * (size_t)lh;
    if (m_linSrcBuf.size() < linTotal) m_linSrcBuf.resize(linTotal + 256);
    if ((int)m_linRowMin.size() < lh) {
        m_linRowMin.resize((size_t)lh + 32);
        m_linRowMax.resize((size_t)lh + 32);
    }
    // Zero only the 1px border (interior overwritten in single pass below).
    std::fill_n(m_linSrcBuf.data(), (size_t)lw, AccumPx{});
    std::fill_n(m_linSrcBuf.data() + (size_t)(lh - 1) * (size_t)lw, (size_t)lw, AccumPx{});
    m_linRowMin[0] = lw; m_linRowMax[0] = -1;
    m_linRowMin[lh - 1] = lw; m_linRowMax[lh - 1] = -1;

    const float* srgbLut = SrgbToLinLut();
    const uint32_t* temp = m_tempBuf.data();
    int spanArea = 0;
    int linFirstY = lh, linLastY = -1;
    int linAllMinX = lw, linAllMaxX = -1;
    for (int y = by0; y <= by1; ++y) {
        const uint32_t* srcRow = temp + (size_t)(y - ty0) * (size_t)tempW - (size_t)tx0;
        const int lvRow = y - by0 + 1;
        AccumPx* dstRow = m_linSrcBuf.data() + (size_t)lvRow * (size_t)lw;
        dstRow[0] = AccumPx{};
        dstRow[lw - 1] = AccumPx{};
        int rMin = lw, rMax = -1;
        for (int x = bx0; x <= bx1; ++x) {
            const uint32_t px = srcRow[x];
            const uint32_t a = px >> 24;
            const int lx = x - bx0 + 1;
            if (a == 0u) {
                dstRow[lx] = AccumPx{};
                continue;
            }
            if (a == 255u) {
                dstRow[lx] = {srgbLut[px & 255u], srgbLut[(px >> 8) & 255u], srgbLut[(px >> 16) & 255u], 1.0f};
            } else {
                const float af = (float)a * (1.0f / 255.0f);
                const float invA = k255OverA[a];
                const uint32_t rb = MinU32(px & 255u, a);
                const uint32_t rg = MinU32((px >> 8) & 255u, a);
                const uint32_t rr = MinU32((px >> 16) & 255u, a);
                dstRow[lx] = {
                    srgbLut[ClampI((int)((float)rb * invA + 0.5f), 0, 255)] * af,
                    srgbLut[ClampI((int)((float)rg * invA + 0.5f), 0, 255)] * af,
                    srgbLut[ClampI((int)((float)rr * invA + 0.5f), 0, 255)] * af,
                    af,
                };
            }
            if (lx < rMin) rMin = lx;
            rMax = lx;
        }
        m_linRowMin[lvRow] = rMin;
        m_linRowMax[lvRow] = rMax;
        if (rMax >= rMin) {
            spanArea += (rMax - rMin + 1);
            if (lvRow < linFirstY) linFirstY = lvRow;
            linLastY = lvRow;
            if (rMin < linAllMinX) linAllMinX = rMin;
            if (rMax > linAllMaxX) linAllMaxX = rMax;
        }
    }
    if (spanArea <= 0 || linLastY < linFirstY) {
        copyTempTight();
        return baseVisible;
    }

    // Adaptive Jacobian-weighted importance sampling bounded at ~240k active pixel-taps worst case.
    const int baseTaps = ClampI((int)ceilf(maxDisp * 0.85f), 8, kMaxBlurTaps);
    const int minBudget = maxDisp >= 20.0f ? 12 : 8;
    const int budgetTaps = ClampI(240000 / MaxI(spanArea, 1), minBudget, kMaxBlurTaps);
    const int tapCount = ClampI(MinI(baseTaps, budgetTaps), 8, kMaxBlurTaps);

    struct BlurTap {
        float c, s;
        float invC, invS;
        float bxT, byT;
        int tx0, ty0, tx1, ty1;
        int iBaseU, iBaseV;
        float wk, w00, w10, w01, w11;
    };
    BlurTap taps[kMaxBlurTaps];
    int keptTaps = 0;

    const bool pureTrans = fabsf(blurDTheta) < 0.002f;
    const bool curved = linLen > 0.5f && fabsf(blurCurvAng) >= 0.02f;
    const Vec2 uDir = curved ? (blurVec * (1.0f / linLen)) : Vec2{1.0f, 0.0f};
    const Vec2 pDir = {-uDir.y, uDir.x};
    const float invCurv = curved ? (linLen / blurCurvAng) : 0.0f;

    const float duCorners[4] = {(float)bx0 - cx, (float)bx1 - cx, (float)bx0 - cx, (float)bx1 - cx};
    const float dvCorners[4] = {(float)by0 - cy, (float)by0 - cy, (float)by1 - cy, (float)by1 - cy};

    int ux0 = bx0, uy0 = by0, ux1 = bx1, uy1 = by1;
    float sumW = 0.0f;

    for (int k = 0; k < tapCount; ++k) {
        const float u = ((float)k + 0.5f) / (float)tapCount;
        // 1.8x denser at leading edge t=0, 1.45x sparser in faded tail t=1; multiply by Jacobian dt/du.
        const float t = 0.55f * u + 0.45f * u * u;
        const float wkRaw = powf(1.0f - t, 1.55f) * (1.0f + 0.90f * expf(-5.0f * t));
        if (k > 2 && wkRaw < 0.015f * 1.90f) continue;  // tail culling (<1.5% peak energy)
        const float dtdu = 0.55f + 0.90f * u;
        const float wk = wkRaw * dtdu;

        const float ang = pureTrans ? 0.0f : (blurDTheta * t);
        const float c = pureTrans ? 1.0f : cosf(ang);
        const float s = pureTrans ? 0.0f : sinf(ang);
        float bxT, byT;
        if (curved) {
            const float phi = blurCurvAng * t;
            const float along = sinf(phi) * invCurv;
            const float perp = -(1.0f - cosf(phi)) * invCurv;
            bxT = uDir.x * along + pDir.x * perp;
            byT = uDir.y * along + pDir.y * perp;
        } else {
            bxT = blurVec.x * t;
            byT = blurVec.y * t;
        }

        float fMinX, fMinY, fMaxX, fMaxY;
        if (pureTrans) {
            fMinX = (float)bx0 - bxT;
            fMaxX = (float)bx1 - bxT;
            fMinY = (float)by0 - byT;
            fMaxY = (float)by1 - byT;
        } else {
            fMinX = 1e9f; fMinY = 1e9f; fMaxX = -1e9f; fMaxY = -1e9f;
            for (int ci = 0; ci < 4; ++ci) {
                const float px = cx + c * duCorners[ci] + s * dvCorners[ci] - bxT;
                const float py = cy - s * duCorners[ci] + c * dvCorners[ci] - byT;
                if (px < fMinX) fMinX = px;
                if (px > fMaxX) fMaxX = px;
                if (py < fMinY) fMinY = py;
                if (py > fMaxY) fMaxY = py;
            }
        }

        BlurTap& tap = taps[keptTaps++];
        tap.c = c; tap.s = s;
        tap.invC = (fabsf(c) > 1e-5f) ? (1.0f / c) : 0.0f;
        tap.invS = (fabsf(s) > 1e-5f) ? (1.0f / s) : 0.0f;
        tap.bxT = bxT; tap.byT = byT;
        tap.tx0 = ClampI((int)floorf(fMinX) - 1, 0, size - 1);
        tap.tx1 = ClampI((int)ceilf(fMaxX) + 1, 0, size - 1);
        tap.ty0 = ClampI((int)floorf(fMinY) - 1, 0, size - 1);
        tap.ty1 = ClampI((int)ceilf(fMaxY) + 1, 0, size - 1);
        tap.wk = wk;
        if (pureTrans) {
            const float baseLu = (1.0f - (float)bx0) + bxT;
            const float baseLv = (1.0f - (float)by0) + byT;
            const int iBaseU = (int)floorf(baseLu);
            const int iBaseV = (int)floorf(baseLv);
            const float fx = baseLu - (float)iBaseU;
            const float fy = baseLv - (float)iBaseV;
            const float fwk = fx * wk;
            const float owk = wk - fwk;
            tap.iBaseU = iBaseU;
            tap.iBaseV = iBaseV;
            tap.w11 = fwk * fy;
            tap.w10 = fwk - tap.w11;
            tap.w01 = owk * fy;
            tap.w00 = owk - tap.w01;
        }
        sumW += wk;

        ux0 = MinI(ux0, tap.tx0);
        uy0 = MinI(uy0, tap.ty0);
        ux1 = MaxI(ux1, tap.tx1);
        uy1 = MaxI(uy1, tap.ty1);
    }

    if (keptTaps == 0 || sumW <= 1e-6f) {
        copyTempTight();
        return baseVisible;
    }

    ClearRect32(m_bits, size, m_dirtyBox);
    m_box[0] = m_dirtyBox[0] = ux0;
    m_box[1] = m_dirtyBox[1] = uy0;
    m_box[2] = m_dirtyBox[2] = ux1;
    m_box[3] = m_dirtyBox[3] = uy1;

    // Filmic exponential shutter shoulder via cached 256-entry LUT (zero per-pixel expf).
    const float amtNorm = ClampF((m_S.motionBlurAmount - 0.5f) / 2.5f, 0.0f, 1.0f);
    const float targetHeadAlpha = LerpF(0.40f, 0.28f, amtNorm);
    const float headAlpha = LerpF(1.0f, targetHeadAlpha, Smooth01((maxDisp - 0.75f) / 14.0f));
    const float amtBoost = ClampF(m_S.motionBlurAmount, 0.5f, 2.5f);
    const float shutterE = LerpF(0.45f, 1.85f + 0.55f * (amtBoost - 1.0f), Smooth01((maxDisp - 1.5f) / 26.0f));
    if (fabsf(shutterE - m_cachedShutterE) > 0.02f) {
        const float expNorm = 1.0f / (1.0f - expf(-shutterE));
        for (int i = 0; i < 256; ++i) {
            const float ra = (float)i / 255.0f;
            m_shutterLut[i] = (i == 0) ? 0.0f : (1.0f - expf(-shutterE * ra)) * expNorm;
        }
        m_cachedShutterE = shutterE;
    }
    const float invSumW = 1.0f / sumW;

    // Adaptive strip-tiled accumulation: single pass when small (<=65536 px), 64-row L2-hot strips when huge.
    const int aw = ux1 - ux0 + 1;
    const int ah = uy1 - uy0 + 1;
    const int kStrip = (aw * ah <= 65536) ? ah : 64;
    const size_t stripMaxPx = (size_t)aw * (size_t)MinI(kStrip, ah);
    if (m_accumBuf.size() < stripMaxPx) m_accumBuf.resize(stripMaxPx + 512);

    const AccumPx* linSrc = m_linSrcBuf.data();
    const float linOriginX = cx - (float)bx0 + 1.0f;
    const float linOriginY = cy - (float)by0 + 1.0f;
    const int maxIu = lw - 2;
    const int maxIv = lh - 2;
    const float uLo = (float)(linAllMinX - 1);
    const float uHi = (float)(linAllMaxX + 1);
    const float vLo = (float)(linFirstY - 1);
    const float vHi = (float)(linLastY + 1);

    size_t visiblePx = 0;
    for (int yTile = uy0; yTile <= uy1; yTile += kStrip) {
        const int yEnd = MinI(yTile + kStrip - 1, uy1);
        const int stripH = yEnd - yTile + 1;
        std::fill_n(m_accumBuf.data(), (size_t)aw * (size_t)stripH, AccumPx{});

        if (pureTrans) {
            for (int k = 0; k < keptTaps; ++k) {
                const BlurTap& tap = taps[k];
                const int sy0 = MaxI(tap.ty0, yTile);
                const int sy1 = MinI(tap.ty1, yEnd);
                if (sy1 < sy0) continue;
                const int iBaseU = tap.iBaseU;
                const int iBaseV = tap.iBaseV;
                const float w00 = tap.w00, w10 = tap.w10, w01 = tap.w01, w11 = tap.w11;

                for (int y = sy0; y <= sy1; ++y) {
                    const int iv = iBaseV + y;
                    if (iv < 0 || iv > maxIv) continue;
                    const int sMin = MinI(m_linRowMin[iv], m_linRowMin[iv + 1]);
                    const int sMax = MaxI(m_linRowMax[iv], m_linRowMax[iv + 1]);
                    if (sMax < sMin) continue;
                    const int rx0 = MaxI(MaxI(tap.tx0, sMin - 1 - iBaseU), -iBaseU);
                    const int rx1 = MinI(MinI(tap.tx1, sMax - iBaseU), maxIu - iBaseU);
                    if (rx1 < rx0) continue;

                    const AccumPx* r0 = linSrc + (size_t)iv * (size_t)lw;
                    const AccumPx* r1 = r0 + (size_t)lw;
                    AccumPx* accRow = m_accumBuf.data() + (size_t)(y - yTile) * (size_t)aw - (size_t)ux0;
                    for (int x = rx0; x <= rx1; ++x) {
                        const int iu = iBaseU + x;
                        const AccumPx& p00 = r0[iu];
                        const AccumPx& p10 = r0[iu + 1];
                        const AccumPx& p01 = r1[iu];
                        const AccumPx& p11 = r1[iu + 1];
                        if (p00.a + p10.a + p01.a + p11.a == 0.0f) continue;
                        AccumPx& acc = accRow[x];
                        acc.b += p00.b * w00 + p10.b * w10 + p01.b * w01 + p11.b * w11;
                        acc.g += p00.g * w00 + p10.g * w10 + p01.g * w01 + p11.g * w11;
                        acc.r += p00.r * w00 + p10.r * w10 + p01.r * w01 + p11.r * w11;
                        acc.a += p00.a * w00 + p10.a * w10 + p01.a * w01 + p11.a * w11;
                    }
                }
            }
        } else {
            for (int k = 0; k < keptTaps; ++k) {
                const BlurTap& tap = taps[k];
                const int sy0 = MaxI(tap.ty0, yTile);
                const int sy1 = MinI(tap.ty1, yEnd);
                if (sy1 < sy0) continue;
                const float wk = tap.wk;
                const float tc = tap.c;
                const float ts = tap.s;
                const float invC = tap.invC;
                const float invS = tap.invS;
                const float dx0Ref = -cx + tap.bxT;
                const float dyStart = (float)sy0 - cy + tap.byT;
                float lu0 = linOriginX + tc * dx0Ref - ts * dyStart;
                float lv0 = linOriginY + ts * dx0Ref + tc * dyStart;

                for (int y = sy0; y <= sy1; ++y, lu0 -= ts, lv0 += tc) {
                    float xf0 = (float)tap.tx0;
                    float xf1 = (float)tap.tx1;
                    if (invC != 0.0f) {
                        float a = (uLo - lu0) * invC;
                        float b = (uHi - lu0) * invC;
                        if (a > b) { const float tmp = a; a = b; b = tmp; }
                        if (a > xf0) xf0 = a;
                        if (b < xf1) xf1 = b;
                    } else if (lu0 < uLo || lu0 > uHi) {
                        continue;
                    }
                    if (invS != 0.0f) {
                        float a = (vLo - lv0) * invS;
                        float b = (vHi - lv0) * invS;
                        if (a > b) { const float tmp = a; a = b; b = tmp; }
                        if (a > xf0) xf0 = a;
                        if (b < xf1) xf1 = b;
                    } else if (lv0 < vLo || lv0 > vHi) {
                        continue;
                    }
                    if (xf0 > xf1) continue;
                    const int rx0 = MaxI(tap.tx0, (int)floorf(xf0));
                    const int rx1 = MinI(tap.tx1, (int)ceilf(xf1));
                    if (rx1 < rx0) continue;

                    float lu = lu0 + tc * (float)rx0;
                    float lv = lv0 + ts * (float)rx0;
                    AccumPx* accRow = m_accumBuf.data() + (size_t)(y - yTile) * (size_t)aw - (size_t)ux0;
                    for (int x = rx0; x <= rx1; ++x, lu += tc, lv += ts) {
                        if (lu < 0.0f || lv < 0.0f) continue;
                        const int iu = (int)lu;
                        const int iv = (int)lv;
                        if (iu > maxIu || iv > maxIv) continue;
                        const AccumPx* r0 = linSrc + (size_t)iv * (size_t)lw + (size_t)iu;
                        const AccumPx* r1 = r0 + (size_t)lw;
                        const float a00 = r0[0].a, a10 = r0[1].a, a01 = r1[0].a, a11 = r1[1].a;
                        if (a00 + a10 + a01 + a11 == 0.0f) continue;

                        const float fx = lu - (float)iu;
                        const float fy = lv - (float)iv;
                        const float fwk = fx * wk;
                        const float owk = wk - fwk;
                        const float w11 = fwk * fy;
                        const float w10 = fwk - w11;
                        const float w01 = owk * fy;
                        const float w00 = owk - w01;

                        AccumPx& acc = accRow[x];
                        acc.b += r0[0].b * w00 + r0[1].b * w10 + r1[0].b * w01 + r1[1].b * w11;
                        acc.g += r0[0].g * w00 + r0[1].g * w10 + r1[0].g * w01 + r1[1].g * w11;
                        acc.r += r0[0].r * w00 + r0[1].r * w10 + r1[0].r * w01 + r1[1].r * w11;
                        acc.a += a00 * w00 + a10 * w10 + a01 * w01 + a11 * w11;
                    }
                }
            }
        }

        // Resolve hot strip straight into m_bits (tail-only vs head+tail split kills inner branches).
        auto resolveTailOnly = [&](int rx0, int rx1, const AccumPx* accRow, uint32_t* outRow) {
            for (int x = rx0; x <= rx1; ++x) {
                const AccumPx& acc = accRow[x - ux0];
                if (acc.a == 0.0f) continue;
                const float rawA = ClampF(acc.a * invSumW, 0.0f, 1.0f);
                if (rawA <= 1e-5f) continue;
                const float fIdx = rawA * 255.0f;
                const int iIdx = MinI((int)fIdx, 254);
                const float frac = fIdx - (float)iIdx;
                const float ta = m_shutterLut[iIdx] + (m_shutterLut[iIdx + 1] - m_shutterLut[iIdx]) * frac;
                const float outAf = ClampF(ta, 0.0f, 1.0f);
                const uint32_t outA = (uint32_t)ClampI((int)(outAf * 255.0f + 0.5f), 0, 255);
                if (outA == 0u) continue;
                const float scale = (ta / rawA) * invSumW / MaxF(outAf, 1e-5f);
                const float outAlphaScale = outAf * 255.0f;
                const uint32_t outR = (uint32_t)ClampI((int)(LinToSrgbFast(ClampF(acc.r * scale, 0.0f, 1.0f)) * outAlphaScale + 0.5f), 0, (int)outA);
                const uint32_t outG = (uint32_t)ClampI((int)(LinToSrgbFast(ClampF(acc.g * scale, 0.0f, 1.0f)) * outAlphaScale + 0.5f), 0, (int)outA);
                const uint32_t outB = (uint32_t)ClampI((int)(LinToSrgbFast(ClampF(acc.b * scale, 0.0f, 1.0f)) * outAlphaScale + 0.5f), 0, (int)outA);
                outRow[x] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
                if (outA > 16u) ++visiblePx;
            }
        };

        for (int y = yTile; y <= yEnd; ++y) {
            const AccumPx* accRow = m_accumBuf.data() + (size_t)(y - yTile) * (size_t)aw;
            uint32_t* outRow = m_bits + (size_t)y * (size_t)size;
            if (y < by0 || y > by1) {
                resolveTailOnly(ux0, ux1, accRow, outRow);
                continue;
            }
            const AccumPx* headLinRow = linSrc + (size_t)(y - by0 + 1) * (size_t)lw + 1;
            if (bx0 > ux0) resolveTailOnly(ux0, bx0 - 1, accRow, outRow);
            for (int x = bx0; x <= bx1; ++x) {
                const AccumPx& acc = accRow[x - ux0];
                const AccumPx& headLin = headLinRow[x - bx0];
                if (headLin.a == 0.0f && acc.a == 0.0f) continue;

                const float rawA = ClampF(acc.a * invSumW, 0.0f, 1.0f);
                float tb = 0.0f, tg = 0.0f, tr = 0.0f, ta = 0.0f;
                if (rawA > 1e-5f) {
                    const float fIdx = rawA * 255.0f;
                    const int iIdx = MinI((int)fIdx, 254);
                    const float frac = fIdx - (float)iIdx;
                    ta = m_shutterLut[iIdx] + (m_shutterLut[iIdx + 1] - m_shutterLut[iIdx]) * frac;
                    const float scale = (ta / rawA) * invSumW;
                    tb = acc.b * scale;
                    tg = acc.g * scale;
                    tr = acc.r * scale;
                }
                const float ha = headLin.a * headAlpha;
                const float invHa = 1.0f - ha;
                const float outAf = ClampF(ha + ta * invHa, 0.0f, 1.0f);
                const uint32_t outA = (uint32_t)ClampI((int)(outAf * 255.0f + 0.5f), 0, 255);
                if (outA == 0u) continue;
                const float invOutA = 1.0f / MaxF(outAf, 1e-5f);
                const float outAlphaScale = outAf * 255.0f;
                const uint32_t outR = (uint32_t)ClampI((int)(LinToSrgbFast(ClampF((headLin.r * headAlpha + tr * invHa) * invOutA, 0.0f, 1.0f)) * outAlphaScale + 0.5f), 0, (int)outA);
                const uint32_t outG = (uint32_t)ClampI((int)(LinToSrgbFast(ClampF((headLin.g * headAlpha + tg * invHa) * invOutA, 0.0f, 1.0f)) * outAlphaScale + 0.5f), 0, (int)outA);
                const uint32_t outB = (uint32_t)ClampI((int)(LinToSrgbFast(ClampF((headLin.b * headAlpha + tb * invHa) * invOutA, 0.0f, 1.0f)) * outAlphaScale + 0.5f), 0, (int)outA);
                outRow[x] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
                if (outA > 16u) ++visiblePx;
            }
            if (bx1 < ux1) resolveTailOnly(bx1 + 1, ux1, accRow, outRow);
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

    const bool canDirty = m_visible && m_prevPresentValid &&
                          dst.x == m_lastPresentDst.x && dst.y == m_lastPresentDst.y &&
                          m_canvasSize == m_lastPresentSize && alpha == m_lastPresentAlpha;
    BOOL ok = FALSE;
    if (canDirty) {
        int u[4] = {0, 0, -1, -1};
        ExpandBox(u, m_prevPresentDirty[0], m_prevPresentDirty[1], m_prevPresentDirty[2], m_prevPresentDirty[3]);
        ExpandBox(u, m_dirtyBox[0], m_dirtyBox[1], m_dirtyBox[2], m_dirtyBox[3]);
        if (u[2] >= u[0] && u[3] >= u[1]) {
            RECT dirtyRc = {
                ClampI(u[0], 0, m_canvasSize - 1),
                ClampI(u[1], 0, m_canvasSize - 1),
                ClampI(u[2] + 1, 1, m_canvasSize),
                ClampI(u[3] + 1, 1, m_canvasSize),
            };
            UPDATELAYEREDWINDOWINFO ulwi = {};
            ulwi.cbSize = sizeof(ulwi);
            ulwi.hdcDst = nullptr;
            ulwi.pptDst = &dst;
            ulwi.psize = &sz;
            ulwi.hdcSrc = m_memDc;
            ulwi.pptSrc = &srcPt;
            ulwi.crKey = 0;
            ulwi.pblend = &bf;
            ulwi.dwFlags = ULW_ALPHA;
            ulwi.prcDirty = &dirtyRc;
            ok = UpdateLayeredWindowIndirect(m_target, &ulwi);
        } else {
            ok = TRUE;
        }
    }
    if (!ok) {
        ok = UpdateLayeredWindow(m_target, nullptr, &dst, &sz, m_memDc, &srcPt, 0, &bf, ULW_ALPHA);
    }
    if (ok) {
        m_lastPresentDst = dst;
        m_lastPresentSize = m_canvasSize;
        m_lastPresentAlpha = alpha;
        m_prevPresentDirty[0] = m_dirtyBox[0];
        m_prevPresentDirty[1] = m_dirtyBox[1];
        m_prevPresentDirty[2] = m_dirtyBox[2];
        m_prevPresentDirty[3] = m_dirtyBox[3];
        m_prevPresentValid = true;
        return true;
    }
    m_prevPresentValid = false;
    return false;
}

// Blend the previous cursor picture (rasterized with the same transform, so the hotspot stays locked)
// under the freshly rasterized one. `t` is how far the new picture has come in (0 = all old, 1 = all new).
void Engine::BlendFade(const CursorImage& old, const std::vector<uint32_t>& src, const Mat2& A, Vec2 offset,
                       float t) {
    if (t >= 0.999f || m_canvasSize <= 0 || old.w <= 0 || old.h <= 0 ||
        src.size() < (size_t)old.w * (size_t)old.h) return;
    const int size = m_canvasSize;
    const float maxOff = ClampF(48.0f * m_dpiScale, 48.0f, 160.0f);
    offset.x = ClampF(offset.x, -maxOff, maxOff);
    offset.y = ClampF(offset.y, -maxOff, maxOff);

    int fx0 = 0, fy0 = 0, fx1 = -1, fy1 = -1;
    int x0 = 0, y0 = 0, x1 = -1, y1 = -1;
    RasterizeToRegion(nullptr, 0, 0, 0, old, src, A, offset, fx0, fy0, fx1, fy1, x0, y0, x1, y1, true);
    int fadeW = 0;
    if (fx1 >= fx0 && fy1 >= fy0) {
        fadeW = fx1 - fx0 + 1;
        const int fadeH = fy1 - fy0 + 1;
        const size_t fadePx = (size_t)fadeW * (size_t)fadeH;
        if (m_fadeBuf.size() < fadePx) m_fadeBuf.resize(fadePx + 1024);
        memset(m_fadeBuf.data(), 0, fadePx * 4u);
        m_fadeCanvasSize = size;
        RasterizeToRegion(m_fadeBuf.data(), fadeW, fx0, fy0, old, src, A, offset,
                          fx0, fy0, fx1, fy1, x0, y0, x1, y1, false);
    }

    if (m_box[2] >= m_box[0] && m_box[3] >= m_box[1]) {
        if (x1 < x0 || y1 < y0) {
            x0 = m_box[0]; y0 = m_box[1]; x1 = m_box[2]; y1 = m_box[3];
        } else {
            x0 = MinI(x0, m_box[0]);
            y0 = MinI(y0, m_box[1]);
            x1 = MaxI(x1, m_box[2]);
            y1 = MaxI(y1, m_box[3]);
        }
    }
    if (x1 < x0 || y1 < y0) return;
    x0 = ClampI(x0, 0, size - 1);
    y0 = ClampI(y0, 0, size - 1);
    x1 = ClampI(x1, 0, size - 1);
    y1 = ClampI(y1, 0, size - 1);
    ExpandBox(m_box, x0, y0, x1, y1);
    ExpandBox(m_dirtyBox, x0, y0, x1, y1);

    const uint32_t tn = (uint32_t)ClampI((int)(t * 256.0f + 0.5f), 0, 256);
    const uint32_t to = 256u - tn;

    // Exact premultiplied linear crossfade (eliminates mid-fade 25% opacity dip & FastDiv255).
    for (int y = y0; y <= y1; ++y) {
        uint32_t* row = m_bits + (size_t)y * (size_t)size;
        const bool inFadeY = (fadeW > 0 && y >= fy0 && y <= fy1);
        const uint32_t* orow = inFadeY ? (m_fadeBuf.data() + (size_t)(y - fy0) * (size_t)fadeW - (size_t)fx0) : nullptr;
        for (int x = x0; x <= x1; ++x) {
            const uint32_t n = row[x];
            const uint32_t o = (inFadeY && x >= fx0 && x <= fx1) ? orow[x] : 0u;
            if ((n | o) == 0u) continue;
            if (o == 0u) {
                const uint32_t rb = (((n & 0x00FF00FFu) * tn) + 0x00800080u) >> 8;
                const uint32_t ag = ((((n >> 8) & 0x00FF00FFu) * tn) + 0x00800080u) >> 8;
                row[x] = (rb & 0x00FF00FFu) | ((ag & 0x00FF00FFu) << 8);
            } else if (n == 0u) {
                const uint32_t rb = (((o & 0x00FF00FFu) * to) + 0x00800080u) >> 8;
                const uint32_t ag = ((((o >> 8) & 0x00FF00FFu) * to) + 0x00800080u) >> 8;
                row[x] = (rb & 0x00FF00FFu) | ((ag & 0x00FF00FFu) << 8);
            } else {
                const uint32_t rb = (((n & 0x00FF00FFu) * tn + (o & 0x00FF00FFu) * to) + 0x00800080u) >> 8;
                const uint32_t ag = ((((n >> 8) & 0x00FF00FFu) * tn + ((o >> 8) & 0x00FF00FFu) * to) + 0x00800080u) >> 8;
                row[x] = (rb & 0x00FF00FFu) | ((ag & 0x00FF00FFu) << 8);
            }
        }
    }
}

// Cheap soft drop shadow drawn behind the already-rasterized cursor silhouette.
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
    if (m_shSrc.size() < nCells) {
        m_shSrc.resize(nCells);
        m_shTmp.resize(nCells);
        m_shDst.resize(nCells);
    }
    memset(m_shSrc.data(), 0, nCells * sizeof(float));

    int minCx = lw, maxCx = -1, minCy = lh, maxCy = -1;
    const int dsArea = ds * ds;
    const float kAvgW = 0.75f / ((float)dsArea * 255.0f);
    const float kMaxW = 0.25f / 255.0f;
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
                const uint32_t* row = m_bits + (size_t)y * (size_t)size;
                for (int x = sx0; x <= sx1; ++x) {
                    const uint32_t a = row[x] >> 24;
                    sumA += a;
                    if (a > maxA) maxA = a;
                }
            }
            if (maxA > 0) {
                m_shSrc[(size_t)cy * (size_t)lw + (size_t)cx] = (float)sumA * kAvgW + (float)maxA * kMaxW;
                if (cx < minCx) minCx = cx;
                if (cx > maxCx) maxCx = cx;
                if (cy < minCy) minCy = cy;
                if (cy > maxCy) maxCy = cy;
            }
        }
    }
    if (maxCx < minCx || maxCy < minCy) return;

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

    for (int y = minCy; y <= maxCy; ++y) {
        const float* sRow = m_shSrc.data() + (size_t)y * (size_t)lw;
        float* tRow = m_shTmp.data() + (size_t)y * (size_t)lw;
        for (int x = hx0; x <= hx1; ++x) {
            float acc = 0.0f;
            const int k0 = MaxI(-kRad, minCx - x);
            const int k1 = MinI(kRad, maxCx - x);
            for (int k = k0; k <= k1; ++k) acc += sRow[x + k] * m_shKern[k + kRad];
            tRow[x] = acc;
        }
    }

    for (int y = vy0; y <= vy1; ++y) {
        float* dRow = m_shDst.data() + (size_t)y * (size_t)lw;
        const int k0 = MaxI(-kRad, minCy - y);
        const int k1 = MinI(kRad, maxCy - y);
        for (int x = hx0; x <= hx1; ++x) {
            float acc = 0.0f;
            for (int k = k0; k <= k1; ++k) acc += m_shTmp[(size_t)(y + k) * (size_t)lw + (size_t)x] * m_shKern[k + kRad];
            dRow[x] = acc;
        }
    }

    // Zero 1-cell border around [hx0..hx1, vy0..vy1] so cell-stepped upsample needs zero bounds checks.
    // Guaranteed safe: pad = kRad + 1 => hx0 >= 1, hx1 <= lw - 2, vy0 >= 1, vy1 <= lh - 2.
    memset(m_shDst.data() + (size_t)(vy0 - 1) * (size_t)lw + (size_t)(hx0 - 1), 0, (size_t)(hx1 - hx0 + 3) * sizeof(float));
    memset(m_shDst.data() + (size_t)(vy1 + 1) * (size_t)lw + (size_t)(hx0 - 1), 0, (size_t)(hx1 - hx0 + 3) * sizeof(float));
    for (int y = vy0; y <= vy1; ++y) {
        float* dRow = m_shDst.data() + (size_t)y * (size_t)lw;
        dRow[hx0 - 1] = 0.0f;
        dRow[hx1 + 1] = 0.0f;
    }

    // Tight upsample rect mapped directly from active blurred cell span [hx0..hx1, vy0..vy1].
    const int dx0 = ClampI((int)floorf((float)(gx0 + hx0) * (float)ds + m_shOff.x) - 1, 0, size - 1);
    const int dx1 = ClampI((int)ceilf(((float)(gx0 + hx1) + 1.0f) * (float)ds + m_shOff.x) + 1, 0, size - 1);
    const int dy0 = ClampI((int)floorf((float)(gy0 + vy0) * (float)ds + m_shOff.y) - 1, 0, size - 1);
    const int dy1 = ClampI((int)ceilf(((float)(gy0 + vy1) + 1.0f) * (float)ds + m_shOff.y) + 1, 0, size - 1);
    if (dx1 < dx0 || dy1 < dy0) return;

    const float invDs = 1.0f / (float)ds;
    const float shScale = m_shAlpha * 255.0f;
    const float uBase0 = ((float)dx0 + 0.5f - m_shOff.x) * invDs - 0.5f - (float)gx0;
    const float minU = (float)hx0 - 1.0f;
    const float maxU = (float)hx1 + 1.0f;
    const int xStart = MaxI(dx0, (int)ceilf((minU - uBase0) * (float)ds) + dx0);
    const int xEnd = MinI(dx1, (int)floorf((maxU - uBase0) * (float)ds) + dx0);
    if (xEnd < xStart) return;
    const float uStart = uBase0 + (float)(xStart - dx0) * invDs;

    int sMinX = size, sMinY = size, sMaxX = -1, sMaxY = -1;
    for (int y = dy0; y <= dy1; ++y) {
        const float v = ((float)y + 0.5f - m_shOff.y) * invDs - 0.5f - (float)gy0;
        const int y0 = (int)floorf(v);
        if (y0 < vy0 - 1 || y0 > vy1) continue;
        const float fy = v - (float)y0;
        const float* r0 = m_shDst.data() + (size_t)y0 * (size_t)lw;
        const float* r1 = r0 + (size_t)lw;
        uint32_t* outRow = m_bits + (size_t)y * (size_t)size;

        int rowMinX = size, rowMaxX = -1;
        int x = xStart;
        while (x <= xEnd) {
            const float u = uStart + (float)(x - xStart) * invDs;
            const int gx = (int)floorf(u);
            if (gx > hx1) break;
            int xCellEnd = MinI(xEnd, x + (int)floorf(((float)(gx + 1) - u) * (float)ds));
            while (xCellEnd < xEnd && uStart + (float)(xCellEnd + 1 - xStart) * invDs < (float)(gx + 1)) ++xCellEnd;
            while (xCellEnd > x && uStart + (float)(xCellEnd - xStart) * invDs >= (float)(gx + 1)) --xCellEnd;
            if (gx >= hx0 - 1) {
                const float top0 = r0[gx] + (r1[gx] - r0[gx]) * fy;
                const float top1 = r0[gx + 1] + (r1[gx + 1] - r0[gx + 1]) * fy;
                if (top0 > 0.002f || top1 > 0.002f) {
                    const float dcov = (top1 - top0) * invDs;
                    float cov = top0 + (top1 - top0) * (u - (float)gx);
                    for (int xc = x; xc <= xCellEnd; ++xc, cov += dcov) {
                        if (cov <= 0.002f) continue;
                        const uint32_t px = outRow[xc];
                        const uint32_t fa = px >> 24;
                        if (fa == 255u) continue;
                        const uint32_t sa = (uint32_t)ClampI((int)(cov * shScale + 0.5f), 0, 255);
                        if (sa == 0u) continue;
                        const uint32_t outA = fa + FastDiv255(sa * (255u - fa));
                        outRow[xc] = (MinU32(outA, 255u) << 24) | (px & 0x00FFFFFFu);
                        if (xc < rowMinX) rowMinX = xc;
                        rowMaxX = xc;
                    }
                }
            }
            x = xCellEnd + 1;
        }
        if (rowMaxX >= rowMinX) {
            if (rowMinX < sMinX) sMinX = rowMinX;
            if (rowMaxX > sMaxX) sMaxX = rowMaxX;
            if (y < sMinY) sMinY = y;
            sMaxY = y;
        }
    }
    if (sMaxX >= sMinX && sMaxY >= sMinY) ExpandBox(m_dirtyBox, sMinX, sMinY, sMaxX, sMaxY);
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
    for (int i = 0; i < 4; ++i) m_clickStreak[i] = 0;
    m_triSpin = m_triSpinT = 0.0f;
    m_dblHeartNext = true;
    m_microAmp = m_microAmpV = m_microTilt = m_microTiltV = 0.0f;
    m_microDone = false;
    m_helpWob = m_helpWobT = 0.0f;
    m_waveEnv = m_waveT = 0.0f;
    m_bonkWob = m_bonkT = 0.0f;
    m_lastSkidMs = m_lastBonkMs = 0;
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
    m_extraArcN = m_extraSegN = m_extraOrbN = 0;
    m_hadExtras = false;
    m_apPhase = AP_HOME;
    m_sessionActs = 0;
    m_lastActWasCreature = false;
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
    m_chargeMoteT = 0.0f;
    m_chargeBurstT = m_chargeBurstLvl = 0.0f;
    m_shLift = m_shLiftV = 0.0f;
    m_shLag = m_shLagV = {0.0f, 0.0f};
    m_shOff = {2.5f * m_dpiScale, 4.0f * m_dpiScale};
    m_shSigma = 2.4f * m_dpiScale;
    m_shAlpha = 0.34f;
    m_crFaceSV = m_crTiltV = m_crAlertPop = m_crAlertPopV = 0.0f;
    m_crBlinkT = 2.4f;
    m_crBlink = 0.0f;
    m_crMoteT = 0.0f;
    m_actId = -1;
    m_crOn = false;
    m_crMode = CR_NONE;
    m_fxTail = 0;
    m_fxTip = false;
    m_fxTipKind = 0;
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
        m_prevPresentValid = false;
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
        m_prevPresentValid = false;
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
                              float live, float clickGain, ULONGLONG nowMs, Vec2 pos) {
    if (clickGain <= 0.001f) return;
    const float kickSign = button == 1 ? -3.0f : (button == 0 ? 3.0f : 1.8f);
    const float swSpd = m_S.cursorSwitchSpeed;
    const bool pV2 = m_S.cursorPersonalitiesV2;
    if (down) {
        float cMult = 1.0f;
        // Double-click wink-pop & triple-click joyful mini-whirl (particles only when sparklePop is enabled).
        if (button < 4) {
            const ULONGLONG nowT = nowMs;
            const ULONGLONG gap = nowT - m_lastDownMs[button];
            if (m_lastDownMs[button] != 0 && gap > 40 && gap < 380) {
                const uint8_t st = (m_clickStreak[button] >= 3) ? 1 : (uint8_t)(m_clickStreak[button] + 1);
                m_clickStreak[button] = st;
                m_clickV += 4.0f * clickGain;
                m_omega -= kickSign * 0.5f * clickGain;
                if (!m_rapidSwitch && live > 0.01f) {
                    if (m_S.multiClickFlourish && st == 2) {
                        m_popV = ClampF(m_popV + 2.8f * clickGain * swSpd, -35.0f, 35.0f);
                        m_morphAxis = {0.15f, 0.99f};
                        m_morphV = ClampF(m_morphV - 3.2f * clickGain * swSpd, -35.0f, 35.0f);
                        m_omega -= kickSign * 2.2f * clickGain;
                        if (m_S.sparklePop && button < 2) {
                            const Vec2 org = pos;
                            if (m_dblHeartNext) {
                                EmitParticle(org + Vec2{0.0f, -4.0f * m_dpiScale},
                                             Vec2{(Rand01() - 0.5f) * 32.0f, -58.0f}, 4, 4.4f, 0.92f,
                                             255, 107, 140, 0.0f, -20.0f, 1.2f, 10.0f);
                            } else {
                                EmitParticle(org + Vec2{-5.0f * m_dpiScale, -3.0f * m_dpiScale},
                                             Vec2{-42.0f, -52.0f}, 1, 4.4f, 0.65f, 255, 214, 64, 6.0f, 110.0f, 1.5f, 0.0f);
                                EmitParticle(org + Vec2{5.0f * m_dpiScale, -3.0f * m_dpiScale},
                                             Vec2{42.0f, -52.0f}, 1, 4.0f, 0.65f, 255, 248, 215, -6.0f, 110.0f, 1.5f, 0.0f);
                                EmitParticle(org, Vec2{0.0f, -12.0f}, 3, 5.2f, 0.42f,
                                             120, 214, 255, 0.0f, 0.0f, 2.0f, 0.0f, SPK_NO_BLOOP);
                            }
                            m_dblHeartNext = !m_dblHeartNext;
                        }
                    } else if (m_S.multiClickFlourish && st == 3) {
                        m_popV = ClampF(m_popV + 4.6f * clickGain * swSpd, -35.0f, 35.0f);
                        if (m_S.tripleClickRotate && m_triSpin <= 0.0f) {
                            m_triSpin = 1.0f;
                            m_triSpinT = 0.0f;
                            m_triSpinDir = (button == 1) ? -1.0f : 1.0f;
                        }
                        if (m_S.sparklePop && button < 2) {
                            static const uint8_t kParty[6][3] = {{255, 214, 64}, {255, 96, 118}, {72, 226, 255},
                                                                 {255, 112, 232}, {152, 248, 96}, {255, 248, 220}};
                            const Vec2 org = pos;
                            SpawnSparklesPal(org, 8, 1.05f, true, kParty, 6, Vec2{0.0f, -1.0f}, 1.35f, SPK_NO_BLOOP);
                            EmitParticle(org + Vec2{0.0f, -4.0f * m_dpiScale},
                                         Vec2{(Rand01() - 0.5f) * 35.0f, -86.0f}, 6, 4.6f, 0.95f,
                                         255, 214, 64, 0.0f, 45.0f, 1.2f, 10.0f);
                        }
                    } else {
                        m_popV = ClampF(m_popV + 2.4f * clickGain * swSpd, -35.0f, 35.0f);
                    }
                }
            } else {
                m_clickStreak[button] = 1;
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
            if (pV2) m_omega += kickSign * 1.4f * clickGain;
        } else if (special && kind == CursorKind::No) {
            if (m_shakeAmp < 0.5f) m_shakePhase = 0.0f;
            m_shakeAmp = ClampF(m_shakeAmp + 7.5f * clickGain, 0.0f, 11.0f);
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
        } else if (special && pV2 && kind == CursorKind::UpArrow && live > 0.01f && !m_rapidSwitch) {
            m_popV = ClampF(m_popV + 3.0f * clickGain * swSpd, -35.0f, 35.0f);
            m_morphAxis = {0.0f, 1.0f};
            m_morphV = ClampF(m_morphV - 3.0f * clickGain * swSpd, -35.0f, 35.0f);
        } else if (special && pV2 && kind == CursorKind::Pin && live > 0.01f) {
            m_clickV += 12.0f * clickGain;  // crisp thumbtack thunk!
            cMult = 1.15f;
        } else if (special && pV2 && kind == CursorKind::Help && live > 0.01f) {
            if (m_helpWob <= 0.15f) m_helpWobT = 0.0f;
            m_helpWob = 1.0f;
        } else if (special && pV2 && kind == CursorKind::Person && live > 0.01f) {
            if (m_waveEnv <= 0.15f) m_waveT = 0.0f;
            m_waveEnv = 1.0f;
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

// Shared V2.0.0 color palettes.
static const uint8_t kPalConfetti[6][3] = {{255, 107, 129}, {255, 196, 46}, {46, 214, 166},
                                           {66, 170, 255}, {152, 118, 255}, {255, 150, 60}};
static const uint8_t kPalParty[6][3] = {{255, 214, 64}, {255, 96, 118}, {72, 226, 255},
                                        {255, 112, 232}, {152, 248, 96}, {255, 248, 220}};
static const uint8_t kPalPastel[5][3] = {{255, 158, 188}, {255, 228, 122}, {128, 236, 204},
                                         {142, 208, 255}, {196, 166, 255}};
static const uint8_t kPalWater[3][3] = {{105, 196, 255}, {168, 228, 255}, {235, 248, 255}};
static const uint8_t kPalWarmGlow[3][3] = {{255, 228, 108}, {255, 186, 58}, {214, 255, 120}};

// Source-over of one flat colour with coverage `a` (0..255) onto a premultiplied ARGB pixel.
static inline void BlendOver(uint32_t& d, uint32_t a, uint32_t r, uint32_t g, uint32_t b) {
    if (a == 0u) return;
    if (a >= 255u) {
        d = 0xFF000000u | (r << 16) | (g << 8) | b;
        return;
    }
    const uint32_t inv = 255u - a;
    const uint32_t oa = a + FastDiv255((d >> 24) * inv);
    const uint32_t orr = FastDiv255(r * a + ((d >> 16) & 255u) * inv);
    const uint32_t og = FastDiv255(g * a + ((d >> 8) & 255u) * inv);
    const uint32_t ob = FastDiv255(b * a + (d & 255u) * inv);
    d = (MinU32(oa, 255u) << 24) | (MinU32(orr, 255u) << 16) | (MinU32(og, 255u) << 8) | MinU32(ob, 255u);
}

// Gradient-normalized (Taubin) ellipse SDF distance (smooth ~1px AA, zero NaN).
static inline float SdEllipseTaubin(float lx, float ly, float a, float b, float ia2, float ib2) {
    const float nx = lx * ia2;
    const float ny = ly * ib2;
    const float f = lx * nx + ly * ny - 1.0f;
    const float g2 = nx * nx + ny * ny;
    return (g2 > 1e-12f) ? (0.5f * f / sqrtf(g2)) : -fminf(a, b);
}

// Exact distance squared from point (px, py) to segment (ax, ay)-(bx, by) using precomputed dx, dy, invLen2.
static inline float SegDist2(float px, float py, float ax, float ay, float vx, float vy, float invLen2) {
    const float t = ClampF(((px - ax) * vx + (py - ay) * vy) * invLen2, 0.0f, 1.0f);
    const float dx = px - (ax + vx * t);
    const float dy = py - (ay + vy * t);
    return dx * dx + dy * dy;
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
                          float spin, float grav, float dragK, float sway, uint8_t flags) {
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
    p->maxLife = p->life = MaxF(life, 0.05f);
    p->r = r;
    p->g = g;
    p->b = b;
    p->spin = spin;
    p->rot = (shape == 5 || shape == 6) ? (Rand01() - 0.5f) * 0.4f : Rand01() * 6.2831853f;
    p->grav = grav * ds;
    p->dragK = dragK;
    p->sway = sway * ds;
    p->flags = flags;
}

void Engine::SpawnSparklesPal(Vec2 origin, int count, float speed, bool ring, const uint8_t (*pal)[3], int palLen,
                              Vec2 dir, float spread, uint8_t flags) {
    static const uint8_t kShapes[8] = {1, 0, 2, 1, 8, 3, 2, 0};
    if (!pal || palLen <= 0 || count <= 0) return;
    const float ds = m_dpiScale;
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
            ang = ((float)i + Rand01() * 0.55f) * (2.0f * kPi / (float)count);
        } else {
            ang = Rand01() * 2.0f * kPi;
        }
        const float spd = (ring ? 150.0f + Rand01() * 90.0f : 110.0f + Rand01() * 190.0f) * speed * ds;
        p->shape = kShapes[(off + i) & 7];
        p->x = origin.x;
        p->y = origin.y;
        p->vx = cosf(ang) * spd;
        p->vy = sinf(ang) * spd - (directed ? 0.0f : 60.0f * ds);
        p->grav = 220.0f * ds;
        p->maxLife = p->life = 0.55f + Rand01() * 0.35f;
        switch (p->shape) {
            case 0: p->size = (1.7f + Rand01() * 1.3f) * ds; break;
            case 1: p->size = (3.4f + Rand01() * 2.0f) * ds; break;
            case 2: p->size = (2.6f + Rand01() * 1.8f) * ds; break;
            case 8: p->size = (3.2f + Rand01() * 1.8f) * ds; break;
            default: p->size = (2.4f + Rand01() * 1.4f) * ds; break;
        }
        p->thick = (1.0f + Rand01() * 0.35f) * ds;
        p->rot = Rand01() * 2.0f * kPi;
        p->spin = (Rand01() < 0.5f ? -1.0f : 1.0f) * (5.0f + Rand01() * 6.0f);
        p->flags = flags | ((p->shape == 8) ? SPK_SOFT_GLOW : 0u);
        const uint8_t* col = pal[ClampI((int)(Rand01() * (float)palLen), 0, palLen - 1)];
        p->r = col[0];
        p->g = col[1];
        p->b = col[2];
    }
}

void Engine::SpawnSparkles(Vec2 origin, int count, float speed, bool ring, Vec2 dir, float spread) {
    count = count * 2 / 3;
    if (count < 1) count = 1;
    SpawnSparklesPal(origin, count, speed, ring, kPalConfetti, 6, dir, spread, 0);
}

// Moves the particles; returns true while any is alive.
bool Engine::UpdateSparkles(float dt) {
    bool alive = false;
    const float spinDrag = expf(-1.25f * dt);
    for (int k = 0; k < kMaxSparkles; ++k) {
        Sparkle& p = m_spark[k];
        if (p.life <= 0.0f) continue;
        p.life -= dt;
        if (p.life <= 0.0f) {
            p.life = 0.0f;
            continue;
        }
        const float age = p.maxLife - p.life;
        p.x += p.vx * dt + (p.sway != 0.0f ? sinf(age * 4.5f + p.phase) * p.sway * dt : 0.0f);
        p.y += p.vy * dt;
        p.vy += p.grav * dt;
        if (p.dragK != 0.0f) {
            const float drag = expf(-p.dragK * dt);
            p.vx *= drag;
            p.vy *= drag;
        }
        p.rot += p.spin * dt;
        if (p.spin != 0.0f) p.spin *= spinDrag;
        alive = true;
    }
    return alive;
}

// Analytical SDF anti-aliased particles (1 sample/pixel, 256 AA levels). Only heart's narrow cusp band uses SS.
void Engine::DrawSparkles(int ix, int iy) {
    if (!m_bits || m_canvasSize <= 0) return;
    const int size = m_canvasSize;
    const int half = size / 2;
    for (int k = 0; k < kMaxSparkles; ++k) {
        const Sparkle& p = m_spark[k];
        if (p.life <= 0.0f) continue;
        const float age = p.maxLife - p.life;
        const float f = age / p.maxLife;
        const float outU = (f > 0.58f) ? (f - 0.58f) / 0.42f : 0.0f;
        const bool noBloop = (p.flags & SPK_NO_BLOOP) != 0;
        const float bloop = (!noBloop && f > 0.50f && f < 0.72f)
                                ? (1.0f + 0.11f * (0.5f - 0.5f * cosf(2.0f * kPi * (f - 0.50f) / 0.22f)))
                                : 1.0f;
        const float inSc = (p.flags & SPK_INSTANT)
                               ? (0.72f + 0.28f * EaseOutBackSoft(age / fmaxf(MinF(0.09f, p.maxLife * 0.25f), 0.01f), 1.8f))
                               : EaseOutBack(age / fmaxf(MinF(0.14f, p.maxLife * 0.30f), 0.01f));
        const float sc = inSc * bloop * (f > 0.58f ? 1.0f - Smooth01(outU) : 1.0f);
        if (sc < 0.04f) continue;

        float R = p.size * sc, hl = 0.0f, w = 0.0f, rot = p.rot;
        if (R < 0.15f) continue;
        if (p.shape == 1) R *= 1.0f + 0.14f * sinf(age * 13.0f + (float)k);
        if (p.shape == 3) R *= 0.78f + 0.58f * EaseOutCubic(f);
        if (p.shape == 4) {
            const float hb = sinf(age * 11.0f + p.phase);
            R *= 1.0f + 0.12f * hb * hb;
        }
        if (p.shape == 5) R *= 0.85f + 0.35f * EaseOutCubic(f);
        if (p.shape == 6) rot = 0.14f * sinf(4.0f * age + p.phase);
        if (p.shape == 8) R *= 1.0f + 0.10f * sinf(age * 15.0f + (float)k);
        float ca, sa;
        if (p.shape == 2 || p.shape == 7) {
            const float spd = sqrtf(p.vx * p.vx + p.vy * p.vy);
            if (spd >= 20.0f) {
                ca = p.vx / spd;
                sa = p.vy / spd;
            } else if (spd > 4.0f) {
                const float vAng = atan2f(p.vy, p.vx);
                rot = rot + WrapPi(vAng - rot) * Smooth01((spd - 4.0f) / 16.0f);
                ca = cosf(rot); sa = sinf(rot);
            } else {
                ca = cosf(rot); sa = sinf(rot);
            }
            if (p.shape == 2) {
                hl = p.size * (0.85f + 0.95f * Smooth01(spd / 320.0f)) * sc;
                w = fmaxf(p.thick * sc, 0.45f);
            }
        } else {
            ca = cosf(rot); sa = sinf(rot);
        }
        float hw = R, hh = R;
        if (p.shape == 2) {
            hw = fabsf(ca) * hl + w;
            hh = fabsf(sa) * hl + w;
        } else if (p.shape == 4) {
            hw = hh = R * 1.3f;
        } else if (p.shape == 5) {
            const float csa = fabsf(ca) + fabsf(sa);
            hw = hh = csa * R + 0.30f * R;
        } else if (p.shape == 6 || p.shape == 7) {
            hw = hh = R * 1.15f;
        }

        const float cx = p.x - (float)ix + (float)half;
        const float cy = p.y - (float)iy + (float)half;
        if (cx < -hw - 2.0f || cy < -hh - 2.0f || cx > (float)size + hw + 2.0f || cy > (float)size + hh + 2.0f) continue;
        const int x0 = ClampI((int)floorf(cx - hw - 1.0f), 0, size - 1);
        const int x1 = ClampI((int)ceilf(cx + hw + 1.0f), 0, size - 1);
        const int y0 = ClampI((int)floorf(cy - hh - 1.0f), 0, size - 1);
        const int y1 = ClampI((int)ceilf(cy + hh + 1.0f), 0, size - 1);
        ExpandBox(m_dirtyBox, x0, y0, x1, y1);
        const uint32_t solidPx = 0xFF000000u | ((uint32_t)p.r << 16) | ((uint32_t)p.g << 8) | (uint32_t)p.b;

        if (p.shape == 0) {
            const float rOut = R + 0.5f, rOut2 = rOut * rOut;
            const float rSolid = MaxF(0.0f, R - 0.5f), rSolid2 = rSolid * rSolid;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                const float dy2 = dy * dy;
                for (int x = x0; x <= x1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 >= rOut2) continue;
                    if (d2 <= rSolid2 && R > 0.5f) {
                        row[x] = solidPx;
                        continue;
                    }
                    const float cov = ClampF(rOut - sqrtf(d2), 0.0f, 1.0f);
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 3) {
            const float hole = 0.55f * R;
            const float rOut = R + 0.5f, rOut2 = rOut * rOut;
            const float rIn = MaxF(0.0f, hole - 0.5f), rIn2 = rIn * rIn;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                const float dy2 = dy * dy;
                for (int x = x0; x <= x1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 >= rOut2 || d2 <= rIn2) continue;
                    const float d = sqrtf(d2);
                    const float cov = fminf(ClampF(rOut - d, 0.0f, 1.0f), ClampF(d - hole + 0.5f, 0.0f, 1.0f));
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 1) {
            // Rounded 4-point star: union of two orthogonal Taubin ellipse SDFs with arm-strip cull.
            const float bS = fmaxf(0.34f * R, 0.2f);
            const float ia2 = 1.0f / (R * R), ib2 = 1.0f / (bS * bS);
            const float maxD2 = (R + 1.0f) * (R + 1.0f);
            const float armLim = bS + 0.5f;
            const float dx0 = (float)x0 + 0.5f - cx;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                const float dy2 = dy * dy;
                float lx = ca * dx0 + sa * dy;
                float ly = -sa * dx0 + ca * dy;
                for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                    const float dx = (float)x + 0.5f - cx;
                    if (dx * dx + dy2 > maxD2) continue;
                    if (fabsf(lx) > armLim && fabsf(ly) > armLim) continue;
                    const float d1 = SdEllipseTaubin(lx, ly, R, bS, ia2, ib2);
                    if (d1 <= -0.5f) {
                        row[x] = solidPx;
                        continue;
                    }
                    const float d2 = SdEllipseTaubin(ly, lx, R, bS, ia2, ib2);
                    const float cov = ClampF(0.5f - MinF(d1, d2), 0.0f, 1.0f);
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 2) {
            // Velocity-aligned rounded dash: exact capsule SDF.
            const float wOut = w + 0.5f, wOut2 = wOut * wOut;
            const float dx0 = (float)x0 + 0.5f - cx;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                float lx = ca * dx0 + sa * dy;
                float ly = -sa * dx0 + ca * dy;
                for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                    const float cdx = fmaxf(fabsf(lx) - hl, 0.0f);
                    const float d2 = cdx * cdx + ly * ly;
                    if (d2 >= wOut2) continue;
                    const float cov = ClampF(wOut - sqrtf(d2), 0.0f, 1.0f);
                    if (cov >= 0.998f) {
                        row[x] = solidPx;
                    } else {
                        const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                        if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                    }
                }
            }
        } else if (p.shape == 4) {
            // Heart: fast implicit sign skip for ~90% of pixels, stepped SS inside narrow silhouette band.
            const float hs = fmaxf(R / 1.25f, 0.1f);
            const float invHs = 1.0f / hs;
            const int ss = (R < 4.0f) ? 2 : 4;
            const float ssStep = 1.0f / (float)ss;
            const int ssMax = ss * ss;
            const float caStep = ca * ssStep * invHs;
            const float saStep = sa * ssStep * invHs;
            const float dxStart = (float)x0 + 0.5f - cx;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy0 = (float)y + 0.5f - cy;
                float lx0 = ca * dxStart + sa * dy0;
                float ly0 = -sa * dxStart + ca * dy0;
                for (int x = x0; x <= x1; ++x, lx0 += ca, ly0 -= sa) {
                    const float hx0 = lx0 * invHs, hy0 = -ly0 * invHs + 0.08f;
                    const float q0 = hx0 * hx0 + hy0 * hy0 - 1.0f;
                    const float f0 = q0 * q0 * q0 - hx0 * hx0 * hy0 * hy0 * hy0;
                    if (f0 < -0.22f) {
                        row[x] = solidPx;
                        continue;
                    }
                    if (f0 > 0.35f) continue;
                    const float hBaseX = hx0 - 0.5f * (float)(ss - 1) * caStep;
                    const float hBaseY = hy0 - 0.5f * (float)(ss - 1) * saStep;
                    int n = 0;
                    for (int sy = 0; sy < ss; ++sy) {
                        const float syOff = ((float)sy + 0.5f - 0.5f * (float)ss);
                        float hx = hBaseX + syOff * saStep;
                        float hy = hBaseY - syOff * caStep;
                        for (int sx = 0; sx < ss; ++sx, hx += caStep, hy += saStep) {
                            const float q = hx * hx + hy * hy - 1.0f;
                            if (q * q * q - hx * hx * hy * hy * hy < 0.0f) ++n;
                        }
                    }
                    if (n != 0) BlendOver(row[x], (uint32_t)(n * 255 / ssMax), p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 5) {
            // Letter Z: exact 3-segment capsule-union SDF with precomputed deltas, inlined horizontal bars.
            const float zw = 0.30f * R;
            const float zwOut = zw + 0.5f, zwOut2 = zwOut * zwOut;
            const float invD2 = 1.0f / fmaxf(8.0f * R * R, 1e-4f);
            const float dx0 = (float)x0 + 0.5f - cx;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                float lx = ca * dx0 + sa * dy;
                float ly = -sa * dx0 + ca * dy;
                for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                    const float hdx = fmaxf(fabsf(lx) - R, 0.0f);
                    const float ty0 = ly + R, ty2 = ly - R;
                    const float d0 = hdx * hdx + ty0 * ty0;
                    const float d1 = SegDist2(lx, ly, R, -R, -2.0f * R, 2.0f * R, invD2);
                    const float d2 = hdx * hdx + ty2 * ty2;
                    const float min2 = fminf(d0, fminf(d1, d2));
                    if (min2 >= zwOut2) continue;
                    const float cov = ClampF(zwOut - sqrtf(min2), 0.0f, 1.0f);
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 6) {
            // Musical note (♪): tilted oval head + stem capsule + flag capsule, analytical SDF.
            const float hcx = -0.26f * R, hcy = 0.34f * R;
            const float hrx = fmaxf(0.44f * R, 0.25f), hry = fmaxf(0.31f * R, 0.2f);
            const float ihx2 = 1.0f / (hrx * hrx), ihy2 = 1.0f / (hry * hry);
            constexpr float nc = 0.9393727f, ns = -0.3428978f;  // cos/sin(-0.35 rad)
            const float sx0 = 0.12f * R, sy0 = 0.28f * R, svy = -1.06f * R;
            const float invStem2 = 1.0f / fmaxf(svy * svy, 1e-4f);
            const float sr = 0.14f * R, srOut2 = (sr + 0.5f) * (sr + 0.5f);
            const float fx0 = 0.12f * R, fy0 = -0.78f * R, fvx = 0.56f * R, fvy = 0.44f * R;
            const float invFlag2 = 1.0f / fmaxf(fvx * fvx + fvy * fvy, 1e-4f);
            const float fr = 0.13f * R, frOut2 = (fr + 0.5f) * (fr + 0.5f);
            const float dx0 = (float)x0 + 0.5f - cx;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                float lx = ca * dx0 + sa * dy;
                float ly = -sa * dx0 + ca * dy;
                for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                    const float qx = lx - hcx, qy = ly - hcy;
                    const float ex = nc * qx + ns * qy, ey = -ns * qx + nc * qy;
                    const float dHead = SdEllipseTaubin(ex, ey, hrx, hry, ihx2, ihy2);
                    if (dHead <= -0.5f) {
                        row[x] = solidPx;
                        continue;
                    }
                    float dMin = dHead;
                    const float dStem2 = SegDist2(lx, ly, sx0, sy0, 0.0f, svy, invStem2);
                    if (dStem2 < srOut2) dMin = fminf(dMin, sqrtf(dStem2) - sr);
                    const float dFlag2 = SegDist2(lx, ly, fx0, fy0, fvx, fvy, invFlag2);
                    if (dFlag2 < frOut2) dMin = fminf(dMin, sqrtf(dFlag2) - fr);
                    if (dMin >= 0.5f) continue;
                    const float cov = ClampF(0.5f - dMin, 0.0f, 1.0f);
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 7) {
            // Teardrop / water splash: head circle + linearly tapered tail segment.
            const float ax = 0.25f * R, bx = -0.78f * R, vlen = bx - ax;
            const float invV2 = 1.0f / fmaxf(vlen * vlen, 1e-4f);
            const float rHead = 0.42f * R, rTail = 0.08f * R;
            const float yLim = rHead + 0.5f;
            const float dx0 = (float)x0 + 0.5f - cx;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                float lx = ca * dx0 + sa * dy;
                float ly = -sa * dx0 + ca * dy;
                for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                    if (fabsf(ly) > yLim) continue;
                    const float tt = ClampF((lx - ax) * vlen * invV2, 0.0f, 1.0f);
                    const float pxSeg = ax + vlen * tt;
                    const float rSeg = LerpF(rHead, rTail, tt) + 0.5f;
                    const float ddx = lx - pxSeg;
                    const float d2 = ddx * ddx + ly * ly;
                    if (d2 >= rSeg * rSeg) continue;
                    const float cov = ClampF(rSeg - sqrtf(d2), 0.0f, 1.0f);
                    const uint32_t a = (uint32_t)(cov * 255.0f + 0.5f);
                    if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                }
            }
        } else if (p.shape == 8) {
            // Soft glowing orb: bright warm-white core + smooth halo falloff (u*u replacing powf).
            const float coreR = 0.36f * R;
            const float invHalo = 1.0f / fmaxf(R - coreR, 0.25f);
            const float rOut = R + 0.5f, rOut2 = rOut * rOut;
            const uint32_t cr = (uint32_t)LerpF((float)p.r, 255.0f, 0.55f);
            const uint32_t cg = (uint32_t)LerpF((float)p.g, 255.0f, 0.55f);
            const uint32_t cb = (uint32_t)LerpF((float)p.b, 255.0f, 0.55f);
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                const float dy2 = dy * dy;
                for (int x = x0; x <= x1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 >= rOut2) continue;
                    const float d = sqrtf(d2);
                    if (d < coreR + 0.5f) {
                        if (d > coreR - 0.5f) {
                            const float hA = ClampF(1.0f - MaxF(d - coreR, 0.0f) * invHalo, 0.0f, 1.0f);
                            if (hA > 0.01f) BlendOver(row[x], (uint32_t)(hA * 255.0f * 0.7f + 0.5f), p.r, p.g, p.b);
                        }
                        const float cA = ClampF(coreR + 0.5f - d, 0.0f, 1.0f);
                        if (cA > 0.01f) BlendOver(row[x], (uint32_t)(cA * 255.0f + 0.5f), cr, cg, cb);
                    } else {
                        const float u = ClampF(1.0f - (d - coreR) * invHalo, 0.0f, 1.0f);
                        const uint32_t a = (uint32_t)(u * u * 0.78f * 255.0f + 0.5f);
                        if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.b);
                    }
                }
            }
        }
    }
}

// ---- analytical SDF canvas extras (rings, cords, orbs) --------------------------------------------------

void Engine::DrawExtraArcs(int vix, int viy) {
    if (!m_bits || m_canvasSize <= 0 || m_extraArcN <= 0) return;
    const int size = m_canvasSize;
    const int half = size / 2;
    for (int i = 0; i < m_extraArcN; ++i) {
        const ExtraArc& a = m_extraArcs[i];
        if (!(a.alpha > 0.004f) || !(a.r > 0.25f) || !(a.thick > 0.1f) ||
            !std::isfinite(a.wx) || !std::isfinite(a.wy)) continue;
        const float cx = a.wx - (float)vix + (float)half;
        const float cy = a.wy - (float)viy + (float)half;
        const float halfW = a.thick * 0.5f;
        const float outer = a.r + halfW + a.glowW + 1.5f;
        if (cx < -outer || cy < -outer || cx > (float)size + outer || cy > (float)size + outer) continue;
        const int x0 = ClampI((int)floorf(cx - outer), 0, size - 1);
        const int x1 = ClampI((int)ceilf(cx + outer), 0, size - 1);
        const int y0 = ClampI((int)floorf(cy - outer), 0, size - 1);
        const int y1 = ClampI((int)ceilf(cy + outer), 0, size - 1);

        const float halfSw = 0.5f * fabsf(a.sweep);
        const bool fullRing = halfSw >= (kPi - 0.002f);
        const float midAng = a.a0 + 0.5f * a.sweep;
        const float midC = cosf(midAng), midS = sinf(midAng);
        const float cosHalf = cosf(halfSw);
        const float sX = cx + cosf(a.a0) * a.r, sY = cy + sinf(a.a0) * a.r;
        const float eX = cx + cosf(a.a0 + a.sweep) * a.r, eY = cy + sinf(a.a0 + a.sweep) * a.r;
        const float innerCut = MaxF(0.0f, a.r - halfW - a.glowW - 1.5f);
        const float innerCut2 = innerCut * innerCut;
        const float outer2 = outer * outer;
        const float capLim = halfW + a.glowW + 0.8f;
        const float capLim2 = capLim * capLim;
        const bool hasGlow = a.glowW > 0.05f;
        const float invGlow = hasGlow ? (1.0f / a.glowW) : 0.0f;
        const float aScale = a.alpha * 255.0f;
        const float gScale = 0.42f * aScale;

        int dMinX = size, dMinY = size, dMaxX = -1, dMaxY = -1;
        auto drawSpan = [&](int y, int sx0, int sx1, float dy, float dy2, uint32_t* row) {
            if (sx1 < sx0) return;
            int rMin = size, rMax = -1;
            if (fullRing) {
                for (int x = sx0; x <= sx1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 > outer2 || d2 < innerCut2) continue;
                    const float edgeD = fabsf(sqrtf(d2) - a.r) - halfW;
                    if (edgeD >= capLim) continue;
                    bool drew = false;
                    if (hasGlow && edgeD > -0.5f) {
                        const float g = ClampF(1.0f - MaxF(edgeD, 0.0f) * invGlow, 0.0f, 1.0f);
                        const uint32_t ga = (uint32_t)(g * g * gScale + 0.5f);
                        if (ga != 0u) { BlendOver(row[x], ga, a.cr, a.cg, a.cb); drew = true; }
                    }
                    if (edgeD < 0.5f) {
                        const float cov = ClampF(0.5f - edgeD, 0.0f, 1.0f);
                        const uint32_t ca = (uint32_t)(cov * aScale + 0.5f);
                        if (ca != 0u) { BlendOver(row[x], ca, a.cr, a.cg, a.cb); drew = true; }
                    }
                    if (drew) { if (x < rMin) rMin = x; rMax = x; }
                }
            } else {
                for (int x = sx0; x <= sx1; ++x) {
                    const float px = (float)x + 0.5f;
                    const float dx = px - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 > outer2 || d2 < innerCut2) continue;
                    const float d = sqrtf(d2);
                    float ad;
                    if (d > 1e-4f && (dx * midC + dy * midS) >= d * cosHalf) {
                        ad = fabsf(d - a.r);
                    } else {
                        const float dsx = px - sX, dsy = (float)y + 0.5f - sY;
                        const float dex = px - eX, dey = (float)y + 0.5f - eY;
                        const float minCap2 = fminf(dsx * dsx + dsy * dsy, dex * dex + dey * dey);
                        if (minCap2 >= capLim2) continue;
                        ad = sqrtf(minCap2);
                    }
                    const float edgeD = ad - halfW;
                    if (edgeD >= capLim) continue;
                    bool drew = false;
                    if (hasGlow && edgeD > -0.5f) {
                        const float g = ClampF(1.0f - MaxF(edgeD, 0.0f) * invGlow, 0.0f, 1.0f);
                        const uint32_t ga = (uint32_t)(g * g * gScale + 0.5f);
                        if (ga != 0u) { BlendOver(row[x], ga, a.cr, a.cg, a.cb); drew = true; }
                    }
                    if (edgeD < 0.5f) {
                        const float cov = ClampF(0.5f - edgeD, 0.0f, 1.0f);
                        const uint32_t ca = (uint32_t)(cov * aScale + 0.5f);
                        if (ca != 0u) { BlendOver(row[x], ca, a.cr, a.cg, a.cb); drew = true; }
                    }
                    if (drew) { if (x < rMin) rMin = x; rMax = x; }
                }
            }
            if (rMax >= rMin) {
                if (rMin < dMinX) dMinX = rMin;
                if (rMax > dMaxX) dMaxX = rMax;
                if (y < dMinY) dMinY = y;
                dMaxY = y;
            }
        };

        for (int y = y0; y <= y1; ++y) {
            const float dy = (float)y + 0.5f - cy;
            const float dy2 = dy * dy;
            if (dy2 > outer2) continue;
            const float hOut = sqrtf(outer2 - dy2);
            const int rx0 = MaxI(x0, (int)ceilf(cx - hOut - 0.5f));
            const int rx1 = MinI(x1, (int)floorf(cx + hOut - 0.5f));
            if (rx1 < rx0) continue;
            uint32_t* row = m_bits + (size_t)y * (size_t)size;
            if (innerCut > 0.0f && dy2 < innerCut2) {
                const float hSkip = sqrtf(innerCut2 - dy2);
                const int leftEnd = MinI(rx1, (int)floorf(cx - hSkip - 0.5f));
                const int rightStart = MaxI(rx0, (int)ceilf(cx + hSkip - 0.5f));
                drawSpan(y, rx0, leftEnd, dy, dy2, row);
                drawSpan(y, rightStart, rx1, dy, dy2, row);
            } else {
                drawSpan(y, rx0, rx1, dy, dy2, row);
            }
        }
        if (dMaxX >= dMinX && dMaxY >= dMinY) ExpandBox(m_dirtyBox, dMinX, dMinY, dMaxX, dMaxY);
    }
}

void Engine::DrawExtraSegs(int vix, int viy) {
    if (!m_bits || m_canvasSize <= 0 || m_extraSegN <= 0) return;
    const int size = m_canvasSize;
    const int half = size / 2;
    for (int i = 0; i < m_extraSegN; ++i) {
        const ExtraSeg& sg = m_extraSegs[i];
        if (!(sg.alpha > 0.004f) || !(sg.thick > 0.1f)) continue;
        const float xA = sg.x0 - (float)vix + (float)half;
        const float yA = sg.y0 - (float)viy + (float)half;
        const float xB = sg.x1 - (float)vix + (float)half;
        const float yB = sg.y1 - (float)viy + (float)half;
        const float r = sg.thick * 0.5f;
        const int nSeg = (fabsf(sg.sag) > 0.25f) ? 6 : 1;
        const float dxTot = xB - xA, dyTot = yB - yA;
        const float lTot2 = dxTot * dxTot + dyTot * dyTot;
        if (lTot2 < 0.25f) continue;
        float cxMid = 0.5f * (xA + xB), cyMid = 0.5f * (yA + yB);
        if (nSeg > 1) {
            const float invLTot = 1.0f / sqrtf(lTot2);
            cxMid += (-dyTot * invLTot) * sg.sag;
            cyMid += (dxTot * invLTot) * sg.sag;
        }

        const float minX = fminf(fminf(xA, xB), cxMid) - r - 1.5f;
        const float maxX = fmaxf(fmaxf(xA, xB), cxMid) + r + 1.5f;
        const float minY = fminf(fminf(yA, yB), cyMid) - r - 1.5f;
        const float maxY = fmaxf(fmaxf(yA, yB), cyMid) + r + 1.5f;
        if (maxX < 0.0f || maxY < 0.0f || minX > (float)size || minY > (float)size) continue;
        const int x0 = ClampI((int)floorf(minX), 0, size - 1);
        const int x1 = ClampI((int)ceilf(maxX), 0, size - 1);
        const int y0 = ClampI((int)floorf(minY), 0, size - 1);
        const int y1 = ClampI((int)ceilf(maxY), 0, size - 1);

        struct SubS {
            float ax, ay, vx, vy, invL2;
            float minX, maxX, minY, maxY;
        };
        SubS subs[6];
        const float segPad = r + 1.5f;
        float px0 = xA, py0 = yA;
        for (int s = 0; s < nSeg; ++s) {
            const float u = (float)(s + 1) / (float)nSeg;
            const float omt = 1.0f - u;
            const float qx = omt * omt * xA + 2.0f * omt * u * cxMid + u * u * xB;
            const float qy = omt * omt * yA + 2.0f * omt * u * cyMid + u * u * yB;
            const float vx = qx - px0, vy = qy - py0;
            subs[s] = {
                px0, py0, vx, vy, 1.0f / fmaxf(vx * vx + vy * vy, 1e-4f),
                fminf(px0, qx) - segPad, fmaxf(px0, qx) + segPad,
                fminf(py0, qy) - segPad, fmaxf(py0, qy) + segPad,
            };
            px0 = qx; py0 = qy;
        }
        const float hitR2 = (r + 0.6f) * (r + 0.6f);
        int dMinX = size, dMinY = size, dMaxX = -1, dMaxY = -1;
        for (int y = y0; y <= y1; ++y) {
            const float py = (float)y + 0.5f;
            int hitIdx[6];
            int nHit = 0;
            float rfMinX = 1e9f, rfMaxX = -1e9f;
            for (int s = 0; s < nSeg; ++s) {
                if (sg.dashed && (s & 1)) continue;
                const SubS& ss = subs[s];
                if (py < ss.minY || py > ss.maxY) continue;
                hitIdx[nHit++] = s;
                if (ss.minX < rfMinX) rfMinX = ss.minX;
                if (ss.maxX > rfMaxX) rfMaxX = ss.maxX;
            }
            if (nHit == 0) continue;
            const int rx0 = MaxI(x0, (int)floorf(rfMinX));
            const int rx1 = MinI(x1, (int)ceilf(rfMaxX));
            if (rx1 < rx0) continue;
            uint32_t* row = m_bits + (size_t)y * (size_t)size;
            int rMin = size, rMax = -1;
            for (int x = rx0; x <= rx1; ++x) {
                const float px = (float)x + 0.5f;
                float best2 = hitR2;
                for (int hi = 0; hi < nHit; ++hi) {
                    const SubS& ss = subs[hitIdx[hi]];
                    if (px < ss.minX || px > ss.maxX) continue;
                    float tt = ((px - ss.ax) * ss.vx + (py - ss.ay) * ss.vy) * ss.invL2;
                    tt = tt < 0.0f ? 0.0f : (tt > 1.0f ? 1.0f : tt);
                    const float ddx = px - (ss.ax + ss.vx * tt);
                    const float ddy = py - (ss.ay + ss.vy * tt);
                    const float d2 = ddx * ddx + ddy * ddy;
                    if (d2 < best2) best2 = d2;
                }
                if (best2 >= hitR2) continue;
                const float cov = ClampF(0.5f + r - sqrtf(best2), 0.0f, 1.0f);
                const uint32_t ca = (uint32_t)(cov * sg.alpha * 255.0f + 0.5f);
                if (ca != 0u) {
                    BlendOver(row[x], ca, sg.cr, sg.cg, sg.cb);
                    if (x < rMin) rMin = x;
                    rMax = x;
                }
            }
            if (rMax >= rMin) {
                if (rMin < dMinX) dMinX = rMin;
                if (rMax > dMaxX) dMaxX = rMax;
                if (y < dMinY) dMinY = y;
                dMaxY = y;
            }
        }
        if (dMaxX >= dMinX && dMaxY >= dMinY) ExpandBox(m_dirtyBox, dMinX, dMinY, dMaxX, dMaxY);
    }
}

void Engine::DrawExtraOrbs(int vix, int viy) {
    if (!m_bits || m_canvasSize <= 0 || m_extraOrbN <= 0) return;
    const int size = m_canvasSize;
    const int half = size / 2;
    for (int i = 0; i < m_extraOrbN; ++i) {
        const ExtraOrb& o = m_extraOrbs[i];
        if (!(o.alpha > 0.004f) || !(o.r > 0.1f)) continue;
        const float cx = o.wx - (float)vix + (float)half;
        const float cy = o.wy - (float)viy + (float)half;
        const float bound = MaxF(o.r, o.glowR) + 1.5f;
        const float topBound = (o.style == 1) ? (o.r * 1.85f + 1.5f) : bound;
        if (cx < -bound || cy < -bound || cx > (float)size + bound || cy > (float)size + topBound) continue;
        const int x0 = ClampI((int)floorf(cx - bound), 0, size - 1);
        const int x1 = ClampI((int)ceilf(cx + bound), 0, size - 1);
        const int y0 = ClampI((int)floorf(cy - bound), 0, size - 1);
        const int y1 = ClampI((int)ceilf(cy + bound), 0, size - 1);
        ExpandBox(m_dirtyBox, x0, y0, x1, y1);

        const float bound2 = bound * bound;
        if (o.style == 1) {
            const float stemH = o.r * 0.85f;
            const float topY = cy - o.r - stemH;
            const float rOuter2 = (o.r + 0.6f) * (o.r + 0.6f);
            // Cute tiny antenna stem above the red/white fishing bobber.
            const float stemHalf = MaxF(0.65f, o.r * 0.14f);
            const int sx0 = ClampI((int)floorf(cx - stemHalf - 1.0f), 0, size - 1);
            const int sx1 = ClampI((int)ceilf(cx + stemHalf + 1.0f), 0, size - 1);
            const int sy0 = ClampI((int)floorf(topY - 1.0f), 0, size - 1);
            const int sy1 = ClampI((int)ceilf(cy - o.r + 1.0f), 0, size - 1);
            if (sx1 >= sx0 && sy1 >= sy0) ExpandBox(m_dirtyBox, sx0, sy0, sx1, sy1);
            for (int y = sy0; y <= sy1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f;
                const float yCov = ClampF(dy - topY + 0.5f, 0.0f, 1.0f) *
                                   ClampF((cy - o.r + 0.5f) - dy, 0.0f, 1.0f);
                if (yCov <= 0.0f) continue;
                for (int x = sx0; x <= sx1; ++x) {
                    const float dx = fabsf((float)x + 0.5f - cx);
                    const float cov = ClampF(stemHalf + 0.5f - dx, 0.0f, 1.0f) * yCov;
                    const uint32_t sa = (uint32_t)(cov * o.alpha * 255.0f + 0.5f);
                    if (sa != 0u) BlendOver(row[x], sa, o.cr, o.cg, o.cb);
                }
            }
            // Classic cute red-top / white-bottom fishing bobber with subtle dark rim + gloss dot!
            const float hxOff = 0.30f * o.r, hyOff = 0.32f * o.r;
            const float hiR = 0.28f * o.r + 0.4f, hiR2 = hiR * hiR;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                const float dy2 = dy * dy;
                const float ady = fabsf(dy);
                const float hy = dy + hyOff, hy2 = hy * hy;
                for (int x = x0; x <= x1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 > rOuter2) continue;
                    const float d = sqrtf(d2);
                    const float cov = ClampF(o.r + 0.5f - d, 0.0f, 1.0f);
                    const uint32_t a = (uint32_t)(cov * o.alpha * 255.0f + 0.5f);
                    if (a == 0u) continue;
                    if (dy < 0.0f) {
                        BlendOver(row[x], a, o.cr, o.cg, o.cb);
                    } else {
                        BlendOver(row[x], a, o.hiR, o.hiG, o.hiB);
                    }
                    // Tiny crisp equatorial band separating red top and white bottom.
                    if (ady < 0.65f) {
                        const uint32_t ba = (uint32_t)(ClampF(0.65f - ady, 0.0f, 1.0f) * o.alpha * 110.0f);
                        if (ba != 0u) BlendOver(row[x], ba, 65u, 45u, 55u);
                    }
                    // Tiny glossy highlight upper-left.
                    const float hx = dx + hxOff;
                    const float hd2 = hx * hx + hy2;
                    if (hd2 < hiR2) {
                        const uint32_t ha = (uint32_t)(ClampF(hiR - sqrtf(hd2), 0.0f, 1.0f) * o.alpha * 215.0f);
                        if (ha != 0u) BlendOver(row[x], ha, 255u, 255u, 255u);
                    }
                }
            }
        } else {
            const float invHalo = o.glowR > o.r + 0.1f ? (1.0f / (o.glowR - o.r)) : 0.0f;
            const float invR = 1.0f / MaxF(o.r, 0.5f);
            const float dr = ((float)o.hiR - (float)o.cr) * 0.85f;
            const float dg = ((float)o.hiG - (float)o.cg) * 0.85f;
            const float db = ((float)o.hiB - (float)o.cb) * 0.85f;
            for (int y = y0; y <= y1; ++y) {
                uint32_t* row = m_bits + (size_t)y * (size_t)size;
                const float dy = (float)y + 0.5f - cy;
                const float dy2 = dy * dy;
                for (int x = x0; x <= x1; ++x) {
                    const float dx = (float)x + 0.5f - cx;
                    const float d2 = dx * dx + dy2;
                    if (d2 >= bound2) continue;
                    const float d = sqrtf(d2);
                    if (invHalo > 0.0f && d > o.r - 0.5f) {
                        const float u = ClampF(1.0f - MaxF(d - o.r, 0.0f) * invHalo, 0.0f, 1.0f);
                        const uint32_t ga = (uint32_t)(u * u * 0.48f * o.alpha * 255.0f + 0.5f);
                        if (ga != 0u) BlendOver(row[x], ga, o.cr, o.cg, o.cb);
                    }
                    if (d < o.r + 0.5f) {
                        const float cov = ClampF(o.r + 0.5f - d, 0.0f, 1.0f);
                        const float core = ClampF(1.0f - d * invR, 0.0f, 1.0f);
                        const uint32_t cr = (uint32_t)((float)o.cr + dr * core);
                        const uint32_t cg = (uint32_t)((float)o.cg + dg * core);
                        const uint32_t cb = (uint32_t)((float)o.cb + db * core);
                        const uint32_t ca = (uint32_t)(cov * o.alpha * 255.0f + 0.5f);
                        if (ca != 0u) BlendOver(row[x], ca, cr, cg, cb);
                    }
                }
            }
        }
    }
}

void Engine::DrawCanvasExtras(int vix, int viy) {
    DrawExtraArcs(vix, viy);
    DrawExtraSegs(vix, viy);
    DrawExtraOrbs(vix, viy);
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
    m_crMoteT = 0.15f;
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
    const bool bee = m_crKind == 2;
    const bool firefly = m_crKind == 3;
    const bool flee = m_crMode == CR_FLEE;
    const float baseHz = bird ? 9.0f : (bee ? 16.0f : (firefly ? 12.0f : 5.5f));
    const float modeAdd = (flee || m_crMode == CR_LEAVE) ? (bee ? 6.0f : 3.0f)
                        : (m_crMode == CR_PERCH ? (bee ? -4.0f : -2.2f) : 0.0f);
    m_crPhase += dt * 2.0f * kPi * (baseHz + modeAdd);
    if (!std::isfinite(m_crPhase) || m_crPhase > 200.0f || m_crPhase < -200.0f) {
        m_crPhase = std::isfinite(m_crPhase) ? fmodf(m_crPhase, 2.0f * kPi) : 0.0f;
    }
    if (m_crAlert > 0.0f) m_crAlert -= dt;
    SpringStep(m_crAlertPop, m_crAlertPopV, m_crAlert > 0.0f ? 1.0f : 0.0f, 22.0f, m_crAlert > 0.0f ? 0.45f : 0.72f, dt);
    if (m_crAlert <= 0.0f && fabsf(m_crAlertPop) < 0.01f && fabsf(m_crAlertPopV) < 0.05f) {
        m_crAlertPop = 0.0f;
        m_crAlertPopV = 0.0f;
    }

    // Periodic ambient pollen / fairy motes for bee & firefly.
    if ((bee || firefly) && m_crMode != CR_LEAVE) {
        m_crMoteT -= dt;
        if (m_crMoteT <= 0.0f) {
            m_crMoteT = bee ? 0.24f : 0.28f;
            if (bee) {
                EmitParticle(m_crW + Vec2{(Rand01() - 0.5f) * 6.0f * m_dpiScale, 3.0f * m_dpiScale},
                             Vec2{(Rand01() - 0.5f) * 18.0f, -8.0f}, 8, 1.6f, 0.65f, 255, 232, 120,
                             0.0f, -12.0f, 1.4f, 6.0f, SPK_SOFT_GLOW | SPK_NO_BLOOP);
            } else {
                static const uint8_t kFf[3][3] = {{255, 232, 102}, {196, 255, 112}, {255, 172, 78}};
                const uint8_t* fc = kFf[ClampI(m_crVar, 0, 2)];
                EmitParticle(m_crW + Vec2{-m_crFace * 3.0f * m_dpiScale, 2.0f * m_dpiScale},
                             Vec2{(Rand01() - 0.5f) * 16.0f, -14.0f}, 8, 1.8f, 0.75f, fc[0], fc[1], fc[2],
                             0.0f, -18.0f, 1.2f, 10.0f, SPK_SOFT_GLOW | SPK_NO_BLOOP);
            }
        }
    }

    // Cute periodic eye blink (bird and bee, skipped while startled).
    if ((bird || bee) && m_crMode != CR_FLEE && m_crAlert <= 0.0f) {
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
            const float arc = sinf(kPi * ClampF(m_crT / 0.85f, 0.0f, 1.0f)) * 18.0f * m_dpiScale;
            spring(m_crHome + Vec2{0.0f, -arc * 0.65f}, 3.8f, 0.78f);
            m_crAlpha = Smooth01(m_crT / 0.50f);
            m_crScale = 0.30f + 0.70f * EaseOutBackSoft(m_crT / 0.85f, 1.65f);
            if (m_crT > 1.0f) m_crMode = CR_HOVER;
            break;
        }
        case CR_COME: {
            const float arc = sinf(kPi * ClampF(m_crT / 1.0f, 0.0f, 1.0f)) * 16.0f * m_dpiScale;
            spring(m_crHome + Vec2{0.0f, -arc * 0.75f}, 2.8f, 0.82f);
            m_crAlpha = Smooth01(m_crT / 0.70f);
            m_crScale = 0.30f + 0.70f * EaseOutBackSoft(m_crT / 1.15f, 1.35f);
            break;
        }
        case CR_PERCH: {
            const float arc = sinf(kPi * ClampF(m_crT / 0.90f, 0.0f, 1.0f)) * 18.0f * m_dpiScale;
            spring(m_crHome + Vec2{0.0f, -arc * 0.75f}, 3.6f, 0.86f);
            m_crAlpha = Smooth01(m_crT / 0.55f);
            m_crScale = (m_crT < 0.95f) ? (0.26f + 0.74f * EaseOutBackSoft(m_crT / 0.90f, 1.45f))
                                        : (1.0f + 0.025f * sinf(2.6f * m_crT));
            break;
        }
        case CR_HOVER: {
            Vec2 wob = bird ? Vec2{sinf(1.3f * m_crT) * 3.5f + sinf(2.7f * m_crT) * 1.2f,
                                   sinf(2.1f * m_crT) * 3.0f + cosf(3.4f * m_crT) * 0.9f}
                            : (bee ? Vec2{sinf(2.4f * m_crT) * 5.0f, sinf(3.7f * m_crT) * 3.2f}
                                   : Vec2{cosf(0.95f * m_crT) * 12.0f, sinf(1.9f * m_crT) * 6.5f + sinf(0.85f * m_crT) * 4.0f});
            spring(m_crHome + wob * m_dpiScale, 4.8f, 0.72f);
            m_crAlpha = MinF(1.0f, m_crAlpha + dt / 0.45f);
            m_crScale = LerpF(m_crScale, 1.0f + 0.03f * sinf(m_crT * 3.2f), 1.0f - expf(-dt / 0.22f));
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
            const Vec2 hd = DirOf(m_crHeading);
            m_crV = hd * m_crSpeed;
            if (!bird) m_crV = m_crV + Vec2{-hd.y, hd.x} * (sinf(m_crPhase * 0.5f) * 22.0f * m_dpiScale);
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
            const Vec2 hd = DirOf(m_crHeading);
            m_crV = hd * m_crSpeed + Vec2{-hd.y, hd.x} * flutter;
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

// Analytical SDF anti-aliased flat solid piece (1 sample/pixel, 256 AA levels, tight rotated AABB).
void Engine::FillPart(const CrPart& p, float alpha) {
    if (!m_bits || m_canvasSize <= 0 || !(alpha > 0.002f)) return;
    if (p.type != 2 && (p.a <= 1e-4f || p.b <= 1e-4f)) return;
    const int size = m_canvasSize;
    const float ca = cosf(p.rot), sa = sinf(p.rot);
    float bx0, bx1, by0, by1;
    if (p.type == 2) {
        bx0 = fminf(p.x[0], fminf(p.x[1], p.x[2]));
        bx1 = fmaxf(p.x[0], fmaxf(p.x[1], p.x[2]));
        by0 = fminf(p.y[0], fminf(p.y[1], p.y[2]));
        by1 = fmaxf(p.y[0], fmaxf(p.y[1], p.y[2]));
    } else if (p.type == 1) {
        const float hw = fabsf(ca) * p.a + p.b;
        const float hh = fabsf(sa) * p.a + p.b;
        bx0 = p.cx - hw; bx1 = p.cx + hw;
        by0 = p.cy - hh; by1 = p.cy + hh;
    } else {
        const float a2 = p.a * p.a, b2 = p.b * p.b;
        const float hw = sqrtf(ca * ca * a2 + sa * sa * b2);
        const float hh = sqrtf(sa * sa * a2 + ca * ca * b2);
        bx0 = p.cx - hw; bx1 = p.cx + hw;
        by0 = p.cy - hh; by1 = p.cy + hh;
    }
    if (bx1 < -1.0f || by1 < -1.0f || bx0 > (float)size + 1.0f || by0 > (float)size + 1.0f) return;
    const int x0 = ClampI((int)floorf(bx0 - 1.0f), 0, size - 1);
    const int x1 = ClampI((int)ceilf(bx1 + 1.0f), 0, size - 1);
    const int y0 = ClampI((int)floorf(by0 - 1.0f), 0, size - 1);
    const int y1 = ClampI((int)ceilf(by1 + 1.0f), 0, size - 1);
    ExpandBox(m_dirtyBox, x0, y0, x1, y1);

    const float aScale = alpha * 255.0f;
    const uint32_t fullA = (uint32_t)(aScale + 0.5f);
    if (p.type == 0) {
        const float ia2 = 1.0f / (p.a * p.a), ib2 = 1.0f / (p.b * p.b);
        const bool canFull = (p.a > 0.55f && p.b > 0.55f);
        const float px0 = (float)x0 + 0.5f - p.cx;
        for (int y = y0; y <= y1; ++y) {
            uint32_t* row = m_bits + (size_t)y * (size_t)size;
            const float py = (float)y + 0.5f - p.cy;
            float lx = ca * px0 + sa * py;
            float ly = -sa * px0 + ca * py;
            for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                const float nx = lx * ia2, ny = ly * ib2;
                const float f = lx * nx + ly * ny - 1.0f;
                const float g2 = nx * nx + ny * ny;
                if (f > 0.0f && f * f >= g2) continue;
                if (canFull && f < 0.0f && f * f >= g2) {
                    BlendOver(row[x], fullA, p.r, p.g, p.bl);
                    continue;
                }
                const float sd = (g2 > 1e-12f) ? (f * 0.5f / sqrtf(g2)) : -fminf(p.a, p.b);
                const float cov = ClampF(0.5f - sd, 0.0f, 1.0f);
                const uint32_t a = (uint32_t)(cov * aScale + 0.5f);
                if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.bl);
            }
        }
    } else if (p.type == 1) {
        const float bOut = p.b + 0.5f, bOut2 = bOut * bOut;
        const bool canFull = p.b > 0.5f;
        const float bIn = canFull ? (p.b - 0.5f) : 0.0f, bIn2 = bIn * bIn;
        const float px0 = (float)x0 + 0.5f - p.cx;
        for (int y = y0; y <= y1; ++y) {
            uint32_t* row = m_bits + (size_t)y * (size_t)size;
            const float py = (float)y + 0.5f - p.cy;
            float lx = ca * px0 + sa * py;
            float ly = -sa * px0 + ca * py;
            for (int x = x0; x <= x1; ++x, lx += ca, ly -= sa) {
                const float cdx = fmaxf(fabsf(lx) - p.a, 0.0f);
                const float d2 = cdx * cdx + ly * ly;
                if (d2 >= bOut2) continue;
                if (canFull && d2 <= bIn2) {
                    BlendOver(row[x], fullA, p.r, p.g, p.bl);
                    continue;
                }
                const float cov = ClampF(bOut - sqrtf(d2), 0.0f, 1.0f);
                const uint32_t a = (uint32_t)(cov * aScale + 0.5f);
                if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.bl);
            }
        }
    } else {
        // Triangle: exact signed edge-distance SDF (stepped cross-products + 0.25 pre-skip).
        const float e0x = p.x[1] - p.x[0], e0y = p.y[1] - p.y[0];
        const float e1x = p.x[2] - p.x[1], e1y = p.y[2] - p.y[1];
        const float e2x = p.x[0] - p.x[2], e2y = p.y[0] - p.y[2];
        const float area2 = e0x * (p.y[2] - p.y[0]) - e0y * (p.x[2] - p.x[0]);
        if (fabsf(area2) < 1e-4f) return;
        const float sgn = (area2 > 0.0f) ? 1.0f : -1.0f;
        const float se0y = e0y * sgn, se1y = e1y * sgn, se2y = e2y * sgn;
        const float inv0 = 1.0f / fmaxf(e0x * e0x + e0y * e0y, 1e-6f);
        const float inv1 = 1.0f / fmaxf(e1x * e1x + e1y * e1y, 1e-6f);
        const float inv2 = 1.0f / fmaxf(e2x * e2x + e2y * e2y, 1e-6f);
        const float qx0 = (float)x0 + 0.5f;
        for (int y = y0; y <= y1; ++y) {
            uint32_t* row = m_bits + (size_t)y * (size_t)size;
            const float qy = (float)y + 0.5f;
            float c0 = (e0x * (qy - p.y[0]) - e0y * (qx0 - p.x[0])) * sgn;
            float c1 = (e1x * (qy - p.y[1]) - e1y * (qx0 - p.x[1])) * sgn;
            float c2 = (e2x * (qy - p.y[2]) - e2y * (qx0 - p.x[2])) * sgn;
            float qx = qx0;
            for (int x = x0; x <= x1; ++x, qx += 1.0f, c0 -= se0y, c1 -= se1y, c2 -= se2y) {
                const bool inside = (c0 >= 0.0f && c1 >= 0.0f && c2 >= 0.0f);
                const float d0 = SegDist2(qx, qy, p.x[0], p.y[0], e0x, e0y, inv0);
                const float d1 = SegDist2(qx, qy, p.x[1], p.y[1], e1x, e1y, inv1);
                const float d2 = SegDist2(qx, qy, p.x[2], p.y[2], e2x, e2y, inv2);
                const float min2 = fminf(d0, fminf(d1, d2));
                if (min2 >= 0.25f) {
                    if (inside) BlendOver(row[x], fullA, p.r, p.g, p.bl);
                    continue;
                }
                const float d = sqrtf(min2);
                const float cov = ClampF(0.5f - (inside ? -d : d), 0.0f, 1.0f);
                const uint32_t a = (uint32_t)(cov * aScale + 0.5f);
                if (a != 0u) BlendOver(row[x], a, p.r, p.g, p.bl);
            }
        }
    }
}

void Engine::DrawCreature(int vix, int viy) {
    if (!m_crOn) return;
    const float alpha = ClampF(m_crAlpha, 0.0f, 1.0f);
    const bool bird = m_crKind == 0;
    const bool bee = m_crKind == 2;
    const bool firefly = m_crKind == 3;
    const float scMul = bee ? 1.15f : 1.2f;
    const float sc = m_crScale * scMul * m_dpiScale;
    if (alpha < 0.02f || sc < 0.05f) return;
    const int half = m_canvasSize / 2;
    const float bx = m_crW.x - (float)vix + (float)half;
    const float by = m_crW.y - (float)viy + (float)half;
    const float cullPad = 24.0f * sc;
    if (bx < -cullPad || by < -cullPad || bx > (float)m_canvasSize + cullPad || by > (float)m_canvasSize + cullPad) return;
    const float fx = m_crFaceS;
    const float fxN = ClampF(fx, -1.0f, 1.0f);
    const float tilt = m_crTilt * fxN;
    const float ct = cosf(tilt), st = sinf(tilt);
    const float flap = sinf(m_crPhase);
    const float cosFlap = cosf(m_crPhase);
    const float halfFlap = sinf(m_crPhase * 0.5f);
    float perchBlend = 0.0f;
    if (m_crMode == CR_PERCH) {
        const Vec2 pd = m_crW - m_crHome;
        const float pd2 = pd.x * pd.x + pd.y * pd.y;
        const float pMax = 15.0f * m_dpiScale;
        if (pd2 < pMax * pMax) {
            perchBlend = 1.0f - Smooth01((sqrtf(pd2) - 3.0f * m_dpiScale) / (12.0f * m_dpiScale));
        }
    }
    const float bob = bird ? -0.95f * (0.5f + 0.5f * flap)
                           : (bee ? LerpF(0.9f, 0.4f, perchBlend) * flap : 1.6f * halfFlap);
    auto at = [&](float lx, float ly, float& ox, float& oy) {
        const float mx = lx * fx * sc, my = (ly + bob) * sc;
        ox = bx + ct * mx - st * my;
        oy = by + st * mx + ct * my;
    };
    auto fillA = [&](int type, float lx, float ly, float rotL, float a, float b, const uint8_t* c, float partAlpha) {
        CrPart p;
        p.type = type;
        at(lx, ly, p.cx, p.cy);
        p.rot = tilt + rotL * fxN;
        p.a = fmaxf(a * sc, 0.2f);
        p.b = fmaxf(b * sc, 0.2f);
        p.r = c[0];
        p.g = c[1];
        p.bl = c[2];
        FillPart(p, partAlpha);
    };
    auto fill = [&](int type, float lx, float ly, float rotL, float a, float b, const uint8_t* c) {
        fillA(type, lx, ly, rotL, a, b, c, alpha);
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

    const int vi = ClampI(m_crVar, 0, 2);
    if (bird) {
        static const uint8_t kBody[3][3] = {{66, 170, 255}, {255, 208, 70}, {255, 120, 130}};
        static const uint8_t kWing[3][3] = {{34, 128, 235}, {255, 168, 40}, {232, 76, 100}};
        static const uint8_t kBeak[3] = {255, 140, 50}, kEye[3] = {40, 40, 56}, kWhite[3] = {255, 255, 255};
        static const uint8_t kBlush[3] = {255, 140, 150}, kAlert[3] = {255, 80, 90};
        const uint8_t* body = kBody[vi];
        const uint8_t* wing = kWing[vi];
        const float bSq = 1.0f + 0.06f * flap;
        const float tailWag = 0.8f * sinf(m_crPhase * 0.5f + 0.6f);
        tri(-5.0f, 0.0f, -10.4f, -2.6f + tailWag, -9.8f, 3.0f + tailWag, wing);
        fill(0, -1.0f, -5.8f - 0.3f * flap, -0.55f + 0.25f * flap, 2.0f, 1.15f, wing);
        fill(0, 0.2f, -6.2f - 0.25f * flap, -0.25f + 0.20f * flap, 1.5f, 0.95f, body);
        fill(0, 0.0f, 0.0f, 0.0f, 6.4f / sqrtf(bSq), 5.7f * bSq, body);
        fill(0, -1.2f, 0.9f + 1.0f * flap, -0.35f - 1.02f * flap, 4.4f, 2.6f, wing);
        tri(5.4f, -0.9f, 9.7f, 0.5f + 0.25f * flap, 5.4f, 2.0f, kBeak);
        fill(0, 1.3f, 2.1f, 0.0f, 1.5f, 1.2f, kBlush);
        const bool scared = m_crMode == CR_FLEE || m_crAlert > 0.0f;
        if (scared) {
            const float jit = 0.28f * sinf(m_crT * 42.0f);
            fill(0, 2.7f, -1.7f, 0.0f, 2.3f, 2.3f, kWhite);
            fill(0, 3.0f + jit, -1.6f + 0.2f * cosf(m_crT * 37.0f), 0.0f, 1.1f, 1.1f, kEye);
        } else {
            const float bk = Smooth01(m_crBlink);
            fill(0, 2.7f, -1.7f + 0.15f * bk, 0.0f, LerpF(1.25f, 1.32f, bk), LerpF(1.25f, 0.26f, bk), kEye);
            if (bk < 0.45f) {
                fillA(0, 3.15f, -2.15f, 0.0f, 0.48f, 0.48f, kWhite, alpha * (1.0f - bk / 0.45f));
            }
        }
        if (m_crAlertPop > 0.03f) {
            const float ap = MaxF(m_crAlertPop, 0.0f);
            const float jg = 0.14f * sinf(m_crT * 28.0f) * ap;
            fill(1, 0.0f, -14.2f - 2.0f * (ap - 1.0f), 1.5707963f + jg, 2.6f * ap, 1.15f * ap, kAlert);
            fill(0, 0.0f, -9.4f, 0.0f, 1.25f * ap, 1.25f * ap, kAlert);
        }
    } else if (bee) {
        static const uint8_t kBeeBody[3][3] = {{255, 212, 56}, {255, 178, 76}, {255, 232, 120}};
        static const uint8_t kBeeStripe[3][3] = {{52, 40, 34}, {60, 42, 38}, {58, 48, 66}};
        static const uint8_t kWingC[3] = {228, 244, 255}, kBlush[3] = {255, 142, 150};
        static const uint8_t kEye[3] = {40, 36, 48}, kWhite[3] = {255, 255, 255}, kAlert[3] = {255, 80, 90};
        const uint8_t* body = kBeeBody[vi];
        const uint8_t* stripe = kBeeStripe[vi];
        const float wAmp = LerpF(1.0f, 0.55f, perchBlend);
        const float bSq = 1.0f + 0.05f * flap * wAmp;
        tri(-6.0f, 0.2f, -9.6f, 0.6f, -6.0f, 1.5f, stripe);
        fillA(0, -0.8f, -3.8f, -0.65f + 0.48f * flap * wAmp, 4.1f, 2.2f, kWingC, alpha * 0.62f);
        fillA(0, -2.2f, -3.2f, -0.85f + 0.38f * flap * wAmp, 3.2f, 1.7f, kWingC, alpha * 0.52f);
        fill(0, 0.0f, 0.0f, 0.0f, 6.2f / sqrtf(bSq), 4.8f * bSq, body);
        fill(1, -2.4f, 0.0f, 1.5707963f, 3.6f, 0.85f, stripe);
        fill(1, 0.9f, 0.0f, 1.5707963f, 3.9f, 0.90f, stripe);
        fill(0, 2.3f, 1.5f, 0.0f, 1.3f, 1.0f, kBlush);
        {
            const float bk = Smooth01(m_crBlink);
            fill(0, 3.5f, -1.0f + 0.12f * bk, 0.0f, LerpF(1.15f, 1.22f, bk), LerpF(1.15f, 0.25f, bk), kEye);
            if (bk < 0.45f) {
                fillA(0, 3.9f, -1.4f, 0.0f, 0.44f, 0.44f, kWhite, alpha * (1.0f - bk / 0.45f));
            }
        }
        for (int side = -1; side <= 1; side += 2) {
            const float sd = (float)side;
            const float ab = 0.14f * sinf(m_crPhase * 0.5f + sd * 0.6f);
            fill(1, 4.2f + sd * 0.9f, -5.0f, -0.35f * sd + ab, 2.0f, 0.36f, stripe);
            fill(0, 4.5f + sd * 1.4f, -6.7f, 0.0f, 0.58f, 0.58f, stripe);
        }
        if (m_crAlertPop > 0.03f) {
            const float ap = MaxF(m_crAlertPop, 0.0f);
            const float jg = 0.14f * sinf(m_crT * 28.0f) * ap;
            fill(1, 0.0f, -13.2f - 2.0f * (ap - 1.0f), 1.5707963f + jg, 2.5f * ap, 1.1f * ap, kAlert);
            fill(0, 0.0f, -8.5f, 0.0f, 1.2f * ap, 1.2f * ap, kAlert);
        }
    } else if (firefly) {
        static const uint8_t kGlow[3][3] = {{255, 232, 102}, {196, 255, 112}, {255, 172, 78}};
        static const uint8_t kBodyC[3] = {66, 58, 88}, kWingC[3] = {255, 248, 200}, kWhite[3] = {255, 255, 255};
        const uint8_t* glow = kGlow[vi];
        const float breathS = sinf(3.6f * m_crT);
        const float pulse = 0.72f + 0.19f * breathS + 0.07f * sinf(1.9f * m_crT + 0.8f);
        float bulbX = 0.0f, bulbY = 0.0f;
        at(-2.8f, 0.7f, bulbX, bulbY);
        const float haloR = 3.2f * sc;
        const float haloGlowR = (10.5f + 3.8f * breathS) * sc;
        const float haloA = alpha * pulse * 0.85f;
        const float bound = haloGlowR + 1.5f;
        const int x0 = ClampI((int)floorf(bulbX - bound), 0, m_canvasSize - 1);
        const int x1 = ClampI((int)ceilf(bulbX + bound), 0, m_canvasSize - 1);
        const int y0 = ClampI((int)floorf(bulbY - bound), 0, m_canvasSize - 1);
        const int y1 = ClampI((int)ceilf(bulbY + bound), 0, m_canvasSize - 1);
        if (x1 >= x0 && y1 >= y0) {
            ExpandBox(m_dirtyBox, x0, y0, x1, y1);
            const float invH = 1.0f / fmaxf(haloGlowR - haloR, 0.5f);
            const float glowR2 = haloGlowR * haloGlowR;
            const float r2 = haloR * haloR;
            const float gScale = 0.42f * haloA * 255.0f;
            for (int y = y0; y <= y1; ++y) {
                const float dy = (float)y + 0.5f - bulbY;
                const float dy2 = dy * dy;
                if (dy2 >= glowR2) continue;
                const float hx = sqrtf(glowR2 - dy2);
                const int rx0 = MaxI(x0, (int)ceilf(bulbX - hx - 0.5f));
                const int rx1 = MinI(x1, (int)floorf(bulbX + hx - 0.5f));
                uint32_t* row = m_bits + (size_t)y * (size_t)m_canvasSize;
                for (int x = rx0; x <= rx1; ++x) {
                    const float dx = (float)x + 0.5f - bulbX;
                    const float d2 = dx * dx + dy2;
                    if (d2 >= glowR2) continue;
                    const float u = (d2 <= r2) ? 1.0f : ClampF(1.0f - (sqrtf(d2) - haloR) * invH, 0.0f, 1.0f);
                    const uint32_t ga = (uint32_t)(u * u * gScale + 0.5f);
                    if (ga != 0u) BlendOver(row[x], ga, glow[0], glow[1], glow[2]);
                }
            }
        }
        fillA(0, -0.4f, -2.9f, -0.7f + 0.45f * flap, 3.6f, 1.55f, kWingC, alpha * 0.50f);
        fill(1, 0.6f, 0.2f, 0.15f, 3.2f, 1.8f, kBodyC);
        fill(0, -2.8f, 0.7f, 0.0f, 2.0f, 1.6f, glow);
        fill(0, 3.4f, -0.4f, 0.0f, 1.2f, 1.2f, kBodyC);
        fill(0, 3.8f, -0.7f, 0.0f, 0.38f, 0.38f, kWhite);
        for (int side = -1; side <= 1; side += 2) {
            const float sd = (float)side;
            fill(1, 4.1f + sd * 0.7f, -2.4f, -0.4f * sd, 1.5f, 0.28f, kBodyC);
        }
    } else {
        static const uint8_t kUp[3][3] = {{255, 128, 170}, {66, 170, 255}, {152, 118, 255}};
        static const uint8_t kLow[3][3] = {{255, 196, 46}, {46, 214, 166}, {255, 150, 60}};
        static const uint8_t kBodyC[3] = {70, 60, 100}, kAlert[3] = {255, 80, 90};
        float flUp = 0.36f + 0.64f * (0.5f + 0.5f * cosFlap);
        float flLo = 0.40f + 0.60f * (0.5f + 0.5f * cosf(m_crPhase - 0.42f));
        if (perchBlend > 0.0f) {
            const float breath = 0.22f + 0.25f * (0.5f + 0.5f * sinf(1.8f * m_crT));
            flUp = LerpF(flUp, breath + 0.35f, perchBlend);
            flLo = LerpF(flLo, breath + 0.32f, perchBlend);
        }
        for (int side = -1; side <= 1; side += 2) {
            const float sd = (float)side;
            fill(0, sd * 3.5f * flLo, 2.8f, 0.45f * sd, 3.9f * flLo, 3.1f, kLow[vi]);
            fill(0, sd * 4.7f * flUp, -2.6f, -0.5f * sd, 5.5f * flUp, 4.1f, kUp[vi]);
        }
        fill(1, 0.0f, 0.6f, 1.5707963f, 3.6f, 1.25f, kBodyC);
        fill(0, 0.0f, -4.5f, 0.0f, 1.65f, 1.65f, kBodyC);
        for (int side = -1; side <= 1; side += 2) {
            const float sd = (float)side;
            const float antBob = 0.14f * sinf(m_crPhase + sd * 0.5f);
            fill(1, sd * 1.7f, -7.4f, -1.1f * sd + antBob, 2.2f, 0.42f, kBodyC);
            fill(0, sd * (2.75f + 0.25f * flap), -9.2f + 0.2f * flap, 0.0f, 0.72f, 0.72f, kBodyC);
        }
        if (m_crAlertPop > 0.03f) {
            const float ap = MaxF(m_crAlertPop, 0.0f);
            const float jg = 0.14f * sinf(m_crT * 28.0f) * ap;
            fill(1, 0.0f, -15.2f - 2.0f * (ap - 1.0f), 1.5707963f + jg, 2.6f * ap, 1.15f * ap, kAlert);
            fill(0, 0.0f, -10.4f, 0.0f, 1.25f * ap, 1.25f * ap, kAlert);
        }
    }
}

// ---- idle antics (30 acts: 17 polished classics + 13 V2.0.0 acts, 6 rare signature acts) ----------------
static const float kActDur[kActCount] = {
    4.2f, 3.8f, 2.6f, 2.2f, 4.0f, 2.8f, 4.0f, 3.4f, 3.2f, 3.6f, 3.2f,  // 0..10
    5.6f, 8.2f, 8.2f, 13.0f, 3.8f, 4.6f,                                // 11..16
    4.8f, 6.2f, 7.8f, 5.0f, 4.6f, 3.6f, 5.4f, 4.4f, 5.2f, 6.0f, 4.2f,  // 17..27
    7.8f, 6.6f                                                          // 28..29
};
static_assert(sizeof(kActDur) / sizeof(kActDur[0]) == kActCount, "kActDur mismatch");

static inline bool IsRareAct(int id) {
    return id == 18 || id == 19 || id == 23 || id == 25 || id == 26 || id == 28;
}
static inline bool IsCreatureAct(int id) {
    return id == 12 || id == 13 || id == 14 || id == 28 || id == 29;
}

// Smooth 0 -> 1 -> 0 window: rises over `ramp` seconds from `a`, falls over `ramp` seconds from `b`.
static inline float Window(float t, float a, float b, float ramp) {
    if (ramp <= 1e-6f) return (t >= a && t <= b) ? 1.0f : 0.0f;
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
    auto shuffle = [&](int* arr, int n) {
        for (int i = n - 1; i > 0; --i) {
            const int j = ClampI((int)(Rand01() * (float)(i + 1)), 0, i);
            const int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    };
    int next = 0;
    bool tryRare = m_S.rareAntics && m_sessionActs > 0 && m_actsUntilRare <= 0;
    if (tryRare) {
        if (m_rarePos >= kRareActCount) {
            static const int kRares[kRareActCount] = {18, 19, 23, 25, 26, 28};
            for (int i = 0; i < kRareActCount; ++i) m_rareBag[i] = kRares[i];
            shuffle(m_rareBag, kRareActCount);
            if (m_rareBag[0] == m_actId && kRareActCount > 1) {
                const int tmp = m_rareBag[0];
                m_rareBag[0] = m_rareBag[1];
                m_rareBag[1] = tmp;
            }
            m_rarePos = 0;
        }
        if (m_lastActWasCreature && IsCreatureAct(m_rareBag[m_rarePos])) {
            bool swapped = false;
            for (int k = m_rarePos + 1; k < kRareActCount; ++k) {
                if (!IsCreatureAct(m_rareBag[k])) {
                    const int tmp = m_rareBag[m_rarePos];
                    m_rareBag[m_rarePos] = m_rareBag[k];
                    m_rareBag[k] = tmp;
                    swapped = true;
                    break;
                }
            }
            if (!swapped) {
                // Only creature rare(s) left at tail of bag: defer rare to next turn so consecCreature stays 0.
                m_actsUntilRare = 1;
                tryRare = false;
            }
        }
        if (tryRare) {
            next = m_rareBag[m_rarePos++];
            m_actsUntilRare = 3 + ClampI((int)(Rand01() * 3.0f), 0, 2);
        }
    }
    if (!tryRare) {
        auto refillCommon = [&]() {
            m_bagLen = 0;
            for (int i = 0; i < kActCount; ++i) {
                if (!IsRareAct(i)) m_bag[m_bagLen++] = i;
            }
            shuffle(m_bag, m_bagLen);
            if (m_bagLen > 1 && m_bag[0] == m_actId) {
                const int tmp = m_bag[0];
                m_bag[0] = m_bag[1];
                m_bag[1] = tmp;
            }
            m_bagPos = 0;
        };
        if (m_bagPos >= m_bagLen || m_bagLen <= 0) refillCommon();
        // Keep session opening immediately lively (never start on 13s Sleep).
        if (m_sessionActs == 0 && m_bag[m_bagPos] == 14 && m_bagPos + 1 < m_bagLen) {
            const int tmp = m_bag[m_bagPos];
            m_bag[m_bagPos] = m_bag[m_bagPos + 1];
            m_bag[m_bagPos + 1] = tmp;
        }
        // Mathematically guarantee no consecutive creature acts (even when bag tail is all creatures).
        if (m_lastActWasCreature && IsCreatureAct(m_bag[m_bagPos])) {
            bool swapped = false;
            for (int k = m_bagPos + 1; k < m_bagLen; ++k) {
                if (!IsCreatureAct(m_bag[k])) {
                    const int tmp = m_bag[m_bagPos];
                    m_bag[m_bagPos] = m_bag[k];
                    m_bag[k] = tmp;
                    swapped = true;
                    break;
                }
            }
            if (!swapped) {
                refillCommon();
                if (IsCreatureAct(m_bag[0])) {
                    for (int k = 1; k < m_bagLen; ++k) {
                        if (!IsCreatureAct(m_bag[k]) && m_bag[k] != m_actId) {
                            const int tmp = m_bag[0];
                            m_bag[0] = m_bag[k];
                            m_bag[k] = tmp;
                            break;
                        }
                    }
                }
            }
        }
        next = m_bag[m_bagPos++];
        if (m_actsUntilRare > 0) --m_actsUntilRare;
    }
    m_actId = ClampI(next, 0, kActCount - 1);
    m_lastActWasCreature = IsCreatureAct(m_actId);
    ++m_sessionActs;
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
            const float perkWob = 0.09f * sinf(9.0f * (t - 0.15f)) * wA + 0.09f * sinf(9.0f * (t - 1.75f)) * wB;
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
                const float arc = (u > 0.14f && u < 0.88f) ? powf(fmaxf(0.0f, sinf(kPi * airU)), 0.78f) : 0.0f;
                const float hopH = ClampF(R * 0.34f, 14.0f * m_dpiScale, 38.0f * m_dpiScale) * hs[n];
                o.tgt = Vec2{hopSg * R * 0.14f * Smooth01(airU) * (1.0f - Smooth01((u - 0.86f) / 0.14f)) * (1.0f - 0.35f * (float)n),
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
            const float air = (t > 0.28f && t < 1.33f) ? powf(fmaxf(0.0f, sinf(kPi * airU)), 0.78f) : 0.0f;
            const float land = Window(t, 1.33f, 1.66f, 0.11f);
            o.tgt = Vec2{0.0f, -R * 0.34f * air + 5.0f * m_dpiScale * crouch + 4.0f * m_dpiScale * land};
            o.scl = 1.0f - 0.15f * crouch + 0.07f * air - 0.07f * land;
            o.str = -0.18f * crouch + 0.12f * air - 0.16f * land;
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
                o.tgt = DirOf(a3) * (R * 0.22f * (1.0f - Smooth01((t - 2.32f) / 0.80f)));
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
                const float pathHead = atan2f(-cosf(u), 1.1f * cosf(2.0f * u));
                heading = -0.5f * kPi + WrapPi(pathHead - (-0.5f * kPi)) * env;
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
            const Vec2 toC = m_crOn ? (m_crW - virt) : (real - virt);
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
                    if (spk) {
                        SpawnSparkles(virt, 5, 0.75f, false);
                        EmitParticle(virt + Vec2{0.0f, -6.0f * m_dpiScale}, Vec2{sg * 18.0f, -52.0f}, 6, 4.0f, 0.85f,
                                     255, 214, 64, 0.0f, 35.0f, 1.1f, 8.0f);
                    }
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
            o.wag = 0.52f * dream * fall + 0.22f * yawn;
            o.wagHz = (yawn > dream) ? 2.2f : 3.6f;
            for (int i = 0; i < 4; ++i) {  // Z z Z z, drifting up sleepily
                if (once(10 + i, t >= 2.8f + 1.5f * (float)i)) {
                    EmitParticle(virt + Vec2{12.0f * m_dpiScale, -10.0f * m_dpiScale}, Vec2{14.0f, -26.0f}, 5, 3.0f + 0.9f * (float)(i % 3), 2.3f, 120, 170, 255,
                                 0.4f, 0.0f, 0.5f, 12.0f);
                }
            }
            // Cute sleepy nose-bubble ring drifting softly up during deep nap.
            if (once(15, t >= 4.2f)) {
                EmitParticle(virt + Vec2{6.0f * m_dpiScale, -4.0f * m_dpiScale}, Vec2{6.0f, -14.0f}, 3, 4.0f, 1.6f,
                             165, 220, 255, 0.0f, -8.0f, 0.9f, 6.0f, SPK_NO_BLOOP);
            }
            if (once(16, t >= 6.8f)) {
                EmitParticle(virt + Vec2{6.0f * m_dpiScale, -4.0f * m_dpiScale}, Vec2{6.0f, -14.0f}, 3, 4.6f, 1.5f,
                             165, 220, 255, 0.0f, -8.0f, 0.9f, 6.0f, SPK_NO_BLOOP);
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
        case 16: {  // blows bubbles: cute cheek-puff inhale before every pastel bubble + final glint
            float puff = 0.0f;
            for (int i = 0; i < 5; ++i) {
                const float bt = 0.80f + 0.56f * (float)i;
                puff += Window(t, bt - 0.30f, bt, 0.14f);
            }
            const float env = Smooth01(t / 0.40f) * (1.0f - Smooth01((t - 4.10f) / 0.50f));
            o.scl = 1.0f + 0.09f * ClampF(puff, 0.0f, 1.0f);
            o.str = -0.06f * ClampF(puff, 0.0f, 1.0f);
            o.rot = (0.11f * sinf(2.3f * t) + 0.08f * ClampF(puff, 0.0f, 1.0f)) * env;
            o.wag = 0.25f * env;
            o.wagHz = 2.6f;
            o.rotStiff = 8.5f;
            o.faceMove = 0.6f;
            o.wrapRot = true;
            o.tgt = Vec2{sinf(1.2f * t), 0.45f * sinf(1.7f * t)} * (R * 0.13f * env);
            for (int i = 0; i < 5; ++i) {
                if (once(i, t >= 0.80f + 0.56f * (float)i)) {
                    Pop(0.08f, 1.8f);
                    Squash({1.0f, 0.0f}, -1.6f);
                    const uint8_t* c = kPalPastel[i % 5];
                    EmitParticle(virt + Vec2{9.0f * m_dpiScale, -6.0f * m_dpiScale},
                                 Vec2{20.0f + Rand01() * 22.0f, -34.0f - Rand01() * 24.0f}, 3,
                                 4.4f + Rand01() * 3.8f, 2.1f + Rand01() * 0.7f, c[0], c[1], c[2],
                                 0.0f, -10.0f, 0.65f, 14.0f);
                }
            }
            if (once(5, t >= 3.8f)) {
                EmitParticle(virt + Vec2{10.0f * m_dpiScale, -8.0f * m_dpiScale}, Vec2{18.0f, -40.0f}, 8, 3.0f, 0.75f,
                             255, 240, 180, 0.0f, -12.0f, 1.1f, 8.0f, SPK_SOFT_GLOW | SPK_NO_BLOOP);
            }
            break;
        }
        case 17: {  // chase its own tail: curiosity peek, crouch, frantic spin chase, dizzy tumble-stop
            const float ds = m_dpiScale;
            if (t < 0.65f) {
                const float k = Smooth01(t / 0.55f);
                o.rot = sg * 0.95f * k;
                o.wag = 0.65f * k;
                o.wagHz = 6.5f;
                o.wrapRot = true;
                if (once(0, t >= 0.45f)) { Pop(0.08f, 2.0f); Squash({0.0f, 1.0f}, -1.4f); }
            } else if (t < 1.05f) {
                const float k = Smooth01((t - 0.65f) / 0.25f);
                o.scl = 1.0f - 0.12f * k;
                o.str = -0.14f * k;
                o.rot = sg * 0.95f + 0.08f * k * sinf(24.0f * t);
                o.wag = 0.85f;
                o.wagHz = 8.0f;
            } else if (t < 3.45f) {
                const float u = ClampF((t - 1.05f) / 2.40f, 0.0f, 1.0f);
                const float spinIn = Smooth01((t - 1.05f) / 0.18f);
                const float rad = R * 0.24f * Window(t, 1.00f, 3.15f, 0.30f);
                const float ang = m_actAng + sg * (2.6f * u + 9.5f * u * u * (1.2f - 0.35f * u));
                o.tgt = DirOf(ang) * rad;
                o.scl = LerpF(0.88f, 1.0f, spinIn);
                o.str = LerpF(-0.14f, 0.0f, spinIn);
                o.rot = sg * (0.95f + (4.0f * kPi - 0.95f) * Smooth01(u)) +
                        0.25f * sinf(18.0f * t) * Window(t, 1.10f, 3.25f, 0.20f);
                o.wag = 1.0f;
                o.wagHz = 11.0f;
                o.stiff = 4.2f;
                o.rotStiff = 18.0f;
                o.wrapRot = false;
                if (t >= m_fxT[0]) {
                    m_fxT[0] = t + 0.065f;
                    m_fxTail |= 16;
                }
            } else {
                const float tt = t - 3.45f;
                const float wEnv = expf(-tt / 0.55f);
                o.jolt = 0.16f * sinf(2.0f * kPi * 3.6f * tt) * wEnv;
                o.wag = 0.85f * wEnv;
                o.wagHz = 4.0f;
                o.wrapRot = true;
                o.rotStiff = 10.0f;
                if (once(1, true)) {
                    Squash({1.0f, 0.0f}, 3.2f);
                    Pop(0.14f, 3.0f);
                    if (spk) {
                        for (int i = 0; i < 3; ++i) {
                            const float a = (float)i * (2.0f * kPi / 3.0f);
                            EmitParticle(virt + DirOf(a) * (12.0f * ds), DirOf(a) * 32.0f + Vec2{0.0f, -24.0f},
                                         1, 4.0f, 0.90f, 255, i == 1 ? 248 : 214, i == 1 ? 215 : 64,
                                         5.0f, 45.0f, 1.4f, 6.0f);
                        }
                    }
                }
                if (once(2, t >= 4.25f)) Pop(0.08f, 2.0f);
            }
            break;
        }
        case 18: {  // RARE: juggling 3 glowing pastel orbs in a cascade parabola
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            if (t < 0.60f) {
                o.tgt = Vec2{R * 0.14f * sinf(2.0f * kPi * t / 0.60f), -4.0f * ds * Window(t, 0.0f, 0.45f, 0.16f)};
                o.scl = 1.0f + 0.06f * Window(t, 0.10f, 0.45f, 0.15f);
                o.wag = 0.35f;
                if (once(0, t >= 0.15f)) Pop(0.08f, 2.2f);
            } else if (t < 4.75f) {
                static const uint8_t kOrbC[3][3] = {{255, 158, 188}, {255, 228, 122}, {128, 236, 204}};
                const float outA = 1.0f - Smooth01((t - 4.48f) / 0.27f);
                const float inRamp = Smooth01((t - 0.60f) / 0.16f);
                for (int i = 0; i < 3; ++i) {
                    const float spawnT = 0.60f + (float)i * 0.18f;
                    if (t < spawnT) continue;
                    const float popIn = EaseOutBackSoft((t - spawnT) / 0.16f, 1.8f) * (0.25f + 0.75f * outA);
                    const float phase = t - 0.60f + (float)i * 0.42f;
                    const float cycle = floorf(phase / 1.26f);
                    const float u = (phase - cycle * 1.26f) / 1.26f;
                    const float side = ((int)cycle & 1) ? 1.0f : -1.0f;
                    const float ox = LerpF(-side, side, Smooth01(u)) * 28.0f * ds;
                    const float oy = -18.0f * ds - 44.0f * ds * powf(fmaxf(0.0f, sinf(kPi * u)), 0.85f);
                    ExtraOrb ob;
                    ob.wx = LerpF(virt.x, real.x + ox, outA);
                    ob.wy = LerpF(virt.y, real.y + oy, outA);
                    ob.r = 4.6f * ds * popIn;
                    ob.glowR = 11.5f * ds * popIn;
                    ob.alpha = ClampF((t - spawnT) / 0.10f, 0.0f, 1.0f) * outA;
                    ob.cr = kOrbC[i][0]; ob.cg = kOrbC[i][1]; ob.cb = kOrbC[i][2];
                    ob.hiR = 255; ob.hiG = 255; ob.hiB = 240;
                    PushOrb(ob);
                    if (once(1 + i, true)) Pop(0.05f, 1.4f);
                }
                const float sway = sinf(2.0f * kPi * (t - 0.60f) / 0.84f);
                const float bounce = 0.5f - 0.5f * cosf(4.0f * kPi * (t - 0.60f) / 0.84f);
                o.tgt = Vec2{0.45f * sway * R * 0.30f, -3.5f * ds * bounce} * inRamp;
                o.rot = 0.20f * sway * inRamp;
                o.scl = 1.0f + 0.05f * sinf(2.0f * kPi * t / 0.42f) * inRamp;
                o.wag = 0.48f;
                o.wagHz = 4.2f;
                o.stiff = 2.2f;
                o.wrapRot = true;
                if (t >= m_fxT[0]) {
                    m_fxT[0] = t + 0.42f;
                    const uint8_t* c = kPalPastel[(int)(Rand01() * 5.0f) % 5];
                    EmitParticle(real + Vec2{(Rand01() - 0.5f) * 32.0f * ds, -42.0f * ds},
                                 Vec2{(Rand01() - 0.5f) * 24.0f, -20.0f}, 8, 2.4f, 0.65f, c[0], c[1], c[2],
                                 0.0f, 20.0f, 1.2f, 8.0f, SPK_SOFT_GLOW | SPK_NO_BLOOP);
                }
            } else {
                const float tada = Window(t, 4.80f, 5.40f, 0.16f);
                const float bow = Window(t, 5.30f, 6.00f, 0.20f);
                o.tgt = Vec2{0.0f, -14.0f * ds * tada + 5.0f * ds * bow};
                o.rot = sg * 0.32f * bow;
                o.scl = 1.0f + 0.12f * tada;
                o.wag = 0.65f * tada + 0.40f * bow;
                o.wrapRot = true;
                if (once(4, true)) {
                    Pop(0.14f, 3.2f);
                    for (int i = 0; i < 6; ++i) {
                        const uint8_t* c = kPalPastel[i % 5];
                        const float a = -0.5f * kPi + ((float)i - 2.5f) * 0.32f;
                        EmitParticle(real + Vec2{0.0f, -38.0f * ds}, DirOf(a) * (95.0f + Rand01() * 45.0f),
                                     8, 3.6f, 0.95f, c[0], c[1], c[2], 0.0f, 110.0f, 1.2f, 8.0f, SPK_SOFT_GLOW);
                    }
                    EmitParticle(virt + Vec2{8.0f * ds, -10.0f * ds}, Vec2{sg * 20.0f, -64.0f}, 6, 4.6f, 1.15f,
                                 255, 214, 64, 0.0f, 25.0f, 1.0f, 10.0f);
                }
            }
            break;
        }
        case 19: {  // RARE: dynamic fishing with coiled whip-cast, living water ripples, 2 nibbles, fighting bite, leaping catch & celebration!
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const Vec2 pudOff = ClampAntic((int)real.x, (int)real.y, Vec2{sg * R * 0.74f, R * 0.30f});
            const Vec2 puddle = real + pudOff;
            const float env = Smooth01(t / 0.42f) * (1.0f - Smooth01((t - 7.05f) / 0.70f));

            // Living water spot: calm outer ring + drifting surface glint orb.
            ExtraArc pud;
            pud.wx = puddle.x; pud.wy = puddle.y;
            pud.r = (16.5f + 1.4f * sinf(2.6f * t)) * ds;
            pud.thick = 1.4f * ds; pud.glowW = 2.4f * ds;
            pud.alpha = 0.40f * env;
            pud.cr = 115; pud.cg = 204; pud.cb = 255;
            PushArc(pud);

            auto pushRipple = [&](float cx, float cy, float ru, float r0, float r1, float thick, float aMax,
                                  uint8_t cr, uint8_t cg, uint8_t cb) {
                if (ru <= 0.0f || ru >= 1.0f) return;
                ExtraArc rip;
                rip.wx = cx; rip.wy = cy;
                rip.r = LerpF(r0, r1, EaseOutCubic(ru)) * ds;
                rip.thick = thick * ds;
                rip.glowW = 1.4f * ds * (1.0f - ru);
                rip.alpha = aMax * env * (1.0f - Smooth01(ru));
                rip.cr = cr; rip.cg = cg; rip.cb = cb;
                PushArc(rip);
            };

            // Gentle shimmering water glint floating near the puddle edge.
            if (env > 0.05f) {
                ExtraOrb glint;
                glint.wx = puddle.x + cosf(1.35f * t + 0.8f) * 8.5f * ds;
                glint.wy = puddle.y + sinf(1.9f * t) * 5.0f * ds;
                glint.r = 1.5f * ds;
                glint.glowR = 5.2f * ds;
                glint.alpha = env * (0.20f + 0.18f * (0.5f + 0.5f * sinf(4.2f * t)));
                glint.cr = 190; glint.cg = 240; glint.cb = 255;
                glint.hiR = 255; glint.hiG = 255; glint.hiB = 255;
                glint.style = 0;
                PushOrb(glint);
            }

            const Vec2 stance = Vec2{sg * R * 0.24f, -R * 0.12f};
            Vec2 bobPos = puddle;
            bool showBob = false;
            float bobAlpha = env;
            float lineAlpha = 0.0f;
            float lineSag = 9.0f * ds;
            o.wrapRot = true;

            if (t < 0.72f) {  // eager trot into angler stance
                const float k = Smooth01(t / 0.65f);
                const float hop = fmaxf(0.0f, sinf(kPi * ClampF(t / 0.65f, 0.0f, 1.0f)));
                o.tgt = stance * k + Vec2{0.0f, -5.0f * ds * hop};
                o.rot = sg * 0.22f * k;
                o.scl = 1.0f + 0.04f * hop;
                o.wag = 0.34f * k;
                o.wagHz = 3.6f;
                o.stiff = 2.0f;
                o.rotStiff = 12.0f;
            } else if (t < 1.18f) {  // coiled anticipation wind-up with tiny pause at peak coil
                const float w = Smooth01((t - 0.72f) / 0.34f);
                o.tgt = stance + Vec2{-sg * 13.0f * ds * w, -4.5f * ds * w};
                o.rot = LerpF(sg * 0.22f, -sg * 0.60f, w);
                o.scl = 1.0f - 0.08f * w;
                o.str = -0.11f * w;
                o.wag = 0.55f * w;
                o.wagHz = 5.0f;
                o.stiff = 2.8f;
                o.rotStiff = 15.0f;
                if (once(0, t >= 0.80f)) Pop(0.04f, 1.2f);
            } else if (t < 1.66f) {  // snappy whip-cast + ballistic arc with whip-bowed line
                const float u = ClampF((t - 1.18f) / 0.48f, 0.0f, 1.0f);
                const float whip = Smooth01(MinF(u / 0.38f, 1.0f));
                const float settle = Smooth01(ClampF((u - 0.38f) / 0.62f, 0.0f, 1.0f));
                const float ux = LerpF(Smooth01(u), EaseOutCubic(u), 0.55f);
                const float over = sinf(kPi * u) * 5.0f * ds;
                o.tgt = stance + Vec2{sg * (8.0f * ds * whip - 4.0f * ds * settle), -6.0f * ds * sinf(kPi * whip)};
                o.rot = LerpF(-sg * 0.60f, sg * 0.46f, whip) - sg * 0.26f * settle;
                o.str = 0.14f * sinf(kPi * whip);
                o.wag = 0.62f * (1.0f - 0.45f * settle);
                o.wagHz = 6.2f;
                o.stiff = 4.4f;
                o.rotStiff = 22.0f;

                const float arcH = 34.0f * ds * powf(fmaxf(0.0f, sinf(kPi * u)), 0.86f);
                bobPos = Vec2{LerpF(virt.x, puddle.x + sg * over * 0.35f, ux),
                              LerpF(virt.y, puddle.y, ux) - arcH};
                showBob = true;
                lineAlpha = 0.90f * Smooth01(u / 0.12f);
                // Line whips high mid-cast, then snaps nearly taut just before plop!
                lineSag = LerpF(-14.0f, 3.0f, Smooth01(u)) * ds;
                if (once(1, t >= 1.20f)) {
                    Squash({sg, 0.25f}, -3.0f);
                    Pop(0.07f, 2.0f);
                }
            } else if (t < 3.10f) {  // plop splash, damped physical spring-bob & cozy angler sway
                const float dtP = t - 1.66f;
                const float plopDip = 10.5f * ds * expf(-4.5f * dtP) * sinf(13.5f * dtP);
                const float plopFade = Smooth01(dtP / 0.16f);
                const float waveFade = Smooth01(dtP / 0.10f);
                const float bobDriftX = 3.2f * ds * expf(-2.6f * dtP) * sinf(8.5f * dtP) + 2.2f * ds * sinf(1.8f * t) * waveFade;
                const float bobWaveY = 2.1f * ds * sinf(2.6f * t) * waveFade;
                bobPos = puddle + Vec2{bobDriftX, bobWaveY + plopDip};
                showBob = true;
                lineAlpha = 0.86f;
                lineSag = (LerpF(3.0f, 10.5f, plopFade) + 2.0f * sinf(2.6f * t) * plopFade - 0.30f * plopDip / fmaxf(ds, 0.5f)) * ds;
                // Gentle living angler sway (never frozen on one spot).
                const float sway = sinf(2.2f * dtP);
                o.tgt = stance + Vec2{sg * 3.5f * ds * sway, -3.5f * ds * BreathWave(1.9f * dtP)};
                o.rot = sg * 0.20f + 0.08f * BreathWave(1.8f * dtP) + 0.05f * sway;
                o.scl = 1.0f + 0.03f * BreathWave(1.8f * dtP);
                o.wag = 0.30f + 0.14f * (0.5f + 0.5f * sinf(3.2f * dtP));
                o.wagHz = 3.0f;
                o.stiff = 1.5f;
                o.rotStiff = 10.0f;

                if (once(2, true)) {
                    for (int i = 0; i < 6; ++i) {
                        const uint8_t* c = kPalWater[i % 3];
                        const float ang = -0.5f * kPi + (Rand01() - 0.5f) * 1.25f;
                        const float spd = 65.0f + Rand01() * 55.0f;
                        EmitParticle(puddle, DirOf(ang) * spd, 7, 2.8f + Rand01() * 0.8f, 0.58f + Rand01() * 0.14f,
                                     c[0], c[1], c[2], 0.0f, 260.0f, 0.9f, 0.0f, SPK_NO_BLOOP);
                    }
                }
                pushRipple(puddle.x, puddle.y, dtP / 0.65f, 3.0f, 27.0f, 1.55f, 0.72f, 190, 236, 255);
                pushRipple(puddle.x, puddle.y, (dtP - 0.14f) / 0.62f, 2.0f, 20.0f, 1.15f, 0.50f, 150, 220, 255);
            } else if (t < 4.92f) {  // suspenseful 2 nibbles -> brief freeze -> dramatic underwater BIG BITE!
                const float nib1 = Window(t, 3.10f, 3.38f, 0.07f);
                const float nib2 = Window(t, 3.68f, 3.98f, 0.08f);
                const float bite = Window(t, 4.28f, 4.92f, 0.09f);
                const float fightX = bite * (8.5f * ds * sinf(15.0f * (t - 4.28f)) + sg * 5.0f * ds * sinf(5.5f * (t - 4.28f)));
                const float fightY = bite * (11.5f * ds + 3.0f * ds * sinf(23.0f * (t - 4.28f)));
                const float dip = (6.0f * nib1 + 9.0f * nib2) * ds + fightY;
                bobPos = puddle + Vec2{fightX + 2.5f * ds * sinf(2.2f * t) * (1.0f - bite),
                                       2.0f * ds * sinf(2.8f * t) * (1.0f - bite) + dip};
                showBob = true;
                // Bobber partially submerges during the big bite!
                bobAlpha = env * LerpF(1.0f, 0.34f, Smooth01(bite * 1.1f));
                const float taut = ClampF(0.60f * nib1 + 0.80f * nib2 + bite, 0.0f, 1.0f);
                lineAlpha = 0.88f + 0.12f * bite;
                // Vibrating taut line when fighting the fish!
                lineSag = (LerpF(10.5f, 0.6f, taut) + 1.4f * bite * sinf(40.0f * t)) * ds;

                const float tugToward = (nib1 * 0.25f + nib2 * 0.45f) * 8.0f * ds;
                const float fightPull = bite * (-sg * 10.0f * ds + 4.5f * ds * sinf(20.0f * t));
                o.tgt = stance + Vec2{sg * tugToward + fightPull, 3.0f * ds * bite - 2.0f * ds * nib1};
                o.rot = sg * 0.20f + sg * 0.12f * nib1 - sg * 0.18f * nib2 - sg * 0.28f * bite;
                o.jolt = 0.045f * bite * sinf(34.0f * t);
                o.scl = 1.0f + 0.05f * nib1 + 0.06f * nib2 - 0.06f * bite;
                o.wag = 0.32f + 0.35f * nib1 + 0.45f * nib2 + 0.65f * bite;
                o.wagHz = 3.5f + 4.8f * taut;
                o.stiff = 2.2f + 2.4f * bite;
                o.rotStiff = 12.0f + 8.0f * bite;

                pushRipple(puddle.x, puddle.y, (t - 3.12f) / 0.55f, 4.0f, 23.0f, 1.3f, 0.60f, 168, 228, 255);
                pushRipple(puddle.x, puddle.y, (t - 3.70f) / 0.55f, 4.0f, 26.0f, 1.4f, 0.66f, 180, 232, 255);
                if (t >= 4.28f) {
                    const float bu = fmodf(t - 4.28f, 0.34f) / 0.34f;
                    pushRipple(bobPos.x, puddle.y, bu, 4.0f, 29.0f, 1.6f, 0.78f, 200, 242, 255);
                }
                if (once(3, t >= 3.14f)) Pop(0.06f, 1.8f);
                if (once(4, t >= 3.72f)) {
                    Pop(0.08f, 2.2f);
                    for (int i = 0; i < 3; ++i) {
                        const uint8_t* c = kPalWater[i % 3];
                        EmitParticle(puddle, Vec2{(Rand01() - 0.5f) * 75.0f, -65.0f - Rand01() * 35.0f}, 7, 2.6f, 0.52f,
                                     c[0], c[1], c[2], 0.0f, 270.0f, 0.9f, 0.0f, SPK_NO_BLOOP);
                    }
                }
                if (once(5, t >= 4.30f)) {
                    Squash({sg, 0.2f}, 2.4f);
                    Pop(0.09f, 2.8f);
                    for (int i = 0; i < 6; ++i) {
                        const uint8_t* c = kPalWater[i % 3];
                        const float ang = -0.5f * kPi + (Rand01() - 0.5f) * 1.3f;
                        EmitParticle(puddle, DirOf(ang) * (85.0f + Rand01() * 65.0f), 7, 3.0f, 0.60f,
                                     c[0], c[1], c[2], 0.0f, 280.0f, 0.9f, 0.0f, SPK_NO_BLOOP);
                    }
                }
            } else if (t < 5.95f) {  // dramatic yank + high parabolic leaping bobber & sparkling catch!
                const float u = ClampF((t - 4.92f) / 1.03f, 0.0f, 1.0f);
                const float pullEnv = Window(t, 4.92f, 5.72f, 0.14f);
                const float biteCarry = 1.0f - Smooth01((t - 4.92f) / 0.12f);
                const Vec2 biteEnd = stance + Vec2{-sg * 10.0f * ds, 3.0f * ds};
                o.tgt = biteEnd * biteCarry + Vec2{-sg * R * 0.34f, -R * 0.26f} * pullEnv;
                o.rot = -sg * 0.68f * pullEnv;
                o.scl = 1.0f + 0.09f * pullEnv;
                o.str = 0.14f * Window(t, 4.92f, 5.28f, 0.10f);
                o.wag = 0.85f * pullEnv;
                o.wagHz = 7.4f;
                o.stiff = 4.8f;
                o.rotStiff = 20.0f;

                const float ux = Smooth01(MinF(u / 0.88f, 1.0f));
                const float catchArc = 40.0f * ds * powf(fmaxf(0.0f, sinf(kPi * ClampF(u / 0.90f, 0.0f, 1.0f))), 0.82f);
                bobPos = Vec2{LerpF(puddle.x, virt.x, ux), LerpF(puddle.y, virt.y - 10.0f * ds, ux) - catchArc};
                showBob = u < 0.88f;
                bobAlpha = env * (1.0f - Smooth01((u - 0.72f) / 0.16f));
                lineAlpha = 1.0f - Smooth01((u - 0.68f) / 0.22f);
                lineSag = 0.5f * ds * (1.0f - u) * sinf(30.0f * t);

                // Shiny leaping golden-aqua catch orb following right below the bobber!
                if (u > 0.04f && u < 0.88f) {
                    const float cu = ClampF((u - 0.04f) / 0.84f, 0.0f, 1.0f);
                    ExtraOrb catchOrb;
                    catchOrb.wx = LerpF(puddle.x, virt.x - sg * 6.0f * ds, Smooth01(cu));
                    catchOrb.wy = LerpF(puddle.y + 4.0f * ds, virt.y - 16.0f * ds, cu) -
                                  46.0f * ds * powf(fmaxf(0.0f, sinf(kPi * cu)), 0.85f);
                    catchOrb.r = 4.0f * ds * (1.0f - 0.25f * cu);
                    catchOrb.glowR = 11.5f * ds;
                    catchOrb.alpha = env * (1.0f - Smooth01((cu - 0.80f) / 0.20f));
                    catchOrb.cr = 86; catchOrb.cg = 214; catchOrb.cb = 255;
                    catchOrb.hiR = 255; catchOrb.hiG = 248; catchOrb.hiB = 186;
                    catchOrb.style = 0;
                    PushOrb(catchOrb);
                }

                if (t < 4.96f) {
                    pushRipple(puddle.x, puddle.y, (0.30f + (t - 4.92f)) / 0.34f, 4.0f, 29.0f, 1.6f, 0.78f, 200, 242, 255);
                }
                pushRipple(puddle.x, puddle.y, (t - 4.92f) / 0.70f, 5.0f, 34.0f, 1.8f, 0.82f, 200, 242, 255);
                pushRipple(puddle.x, puddle.y, (t - 5.06f) / 0.68f, 3.0f, 26.0f, 1.3f, 0.62f, 140, 224, 255);

                if (once(6, true)) {
                    Squash({sg, 0.0f}, -3.8f);
                    Pop(0.16f, 4.2f);
                    for (int i = 0; i < 11; ++i) {
                        const uint8_t* c = kPalWater[i % 3];
                        const float ang = -0.5f * kPi + (Rand01() - 0.5f) * 1.45f;
                        const float spd = 125.0f + Rand01() * 115.0f;
                        EmitParticle(puddle, DirOf(ang) * spd, 7, 3.2f + Rand01() * 1.3f, 0.72f + Rand01() * 0.22f,
                                     c[0], c[1], c[2], 0.0f, 295.0f, 0.88f, 0.0f, SPK_NO_BLOOP);
                    }
                    for (int i = 0; i < 2; ++i) {
                        EmitParticle(puddle, Vec2{0.0f, -10.0f}, 3, 5.2f + (float)i * 2.8f, 0.68f,
                                     190, 236, 255, 0.0f, 0.0f, 1.5f, 0.0f, SPK_NO_BLOOP);
                    }
                    if (spk) {
                        EmitParticle(puddle + Vec2{0.0f, -14.0f * ds}, Vec2{0.0f, -98.0f}, 1, 5.4f, 0.90f,
                                     255, 214, 64, 6.5f, 120.0f, 1.2f, 0.0f);
                    }
                }
                if (u > 0.12f && u < 0.78f && t >= m_fxT[0]) {  // water droplets trailing the soaring catch
                    m_fxT[0] = t + 0.055f;
                    const uint8_t* c = kPalWater[(int)(Rand01() * 3.0f) % 3];
                    EmitParticle(bobPos, Vec2{(Rand01() - 0.5f) * 35.0f, 20.0f + Rand01() * 30.0f}, 7, 2.3f, 0.48f,
                                 c[0], c[1], c[2], 0.0f, 260.0f, 0.9f, 0.0f, SPK_INSTANT | SPK_NO_BLOOP);
                }
            } else {  // joyful double-hop celebration, happy wag & musical note!
                const float ct = t - 5.95f;
                const float settle = Smooth01(ct / 1.55f);
                const float h1 = (ct < 0.44f) ? powf(fmaxf(0.0f, sinf(kPi * (ct / 0.44f))), 0.78f) : 0.0f;
                const float h2 = (ct >= 0.44f && ct < 0.88f) ? 0.62f * powf(fmaxf(0.0f, sinf(kPi * ((ct - 0.44f) / 0.44f))), 0.78f) : 0.0f;
                const float hop = h1 + h2;
                const float landDip = Window(ct, 0.40f, 0.50f, 0.04f) + 0.6f * Window(ct, 0.84f, 0.96f, 0.05f);
                o.tgt = Vec2{0.0f, -11.0f * ds * hop + 2.0f * ds * landDip};
                o.rot = 0.22f * sinf(9.0f * ct) * (1.0f - settle);
                o.scl = 1.0f + 0.07f * hop - 0.04f * landDip;
                o.str = 0.12f * hop - 0.09f * landDip;
                o.wag = 0.72f * (1.0f - settle);
                o.wagHz = 6.0f;
                o.stiff = 2.8f;
                o.rotStiff = 12.0f;
                if (once(7, ct >= 0.08f)) {
                    Pop(0.11f, 3.0f);
                    EmitParticle(virt + Vec2{6.0f * ds, -12.0f * ds}, Vec2{sg * 22.0f, -62.0f}, 6, 4.6f, 1.15f,
                                 255, 214, 64, 0.0f, 22.0f, 1.0f, 10.0f);
                    if (spk) SpawnSparkles(virt, 7, 0.9f, true);
                }
            }

            if (lineAlpha > 0.01f) {
                ExtraSeg ln;
                ln.x0 = virt.x; ln.y0 = virt.y; ln.x1 = bobPos.x; ln.y1 = bobPos.y;
                const float curGrav = ClampF((bobPos.x - virt.x) / (14.0f * ds), -1.0f, 1.0f);
                ln.sag = curGrav * lineSag;
                ln.thick = 1.15f * ds; ln.alpha = lineAlpha;
                ln.cr = 206; ln.cg = 230; ln.cb = 255;
                ln.pinTip = true;  // glued 100% to post-spring rendered cursor tip
                PushSeg(ln);
            }
            if (showBob && bobAlpha > 0.02f) {
                ExtraOrb bob;
                bob.wx = bobPos.x; bob.wy = bobPos.y;
                bob.r = 4.6f * ds; bob.glowR = 4.6f * ds; bob.alpha = bobAlpha;
                bob.cr = 255; bob.cg = 74; bob.cb = 88;
                bob.hiR = 252; bob.hiG = 252; bob.hiB = 255;
                bob.style = 1;
                PushOrb(bob);
            }
            break;
        }
        case 20: {  // tiptoe stealth sneak + surprise BOO!
            const float ds = m_dpiScale;
            if (t < 2.85f) {
                const float T = 0.68f;
                const int stepIdx = MinI((int)floorf(t / T), 3);
                const float stepU = ClampF((t - (float)stepIdx * T) / T, 0.0f, 1.0f);
                const float baseX = LerpF(-sg * R * 0.45f, sg * R * 0.45f, ((float)stepIdx + Smooth01(stepU)) / 4.0f);
                const float lookBack = Window(t, 1.35f, 1.85f, 0.14f);
                o.tgt = Vec2{baseX, -5.0f * ds * sinf(kPi * stepU)};
                o.scl = 0.84f;
                o.str = -0.10f;
                o.rot = LerpF(sg * ((stepIdx & 1) ? -0.22f : 0.28f), -sg * 0.55f, lookBack);
                o.wag = 0.22f;
                o.stiff = 2.2f;
                o.wrapRot = true;
                if (once(0, t >= 1.45f)) Pop(0.05f, 1.4f);
            } else if (t < 3.45f) {
                const float cr = Smooth01((t - 2.85f) / 0.18f);
                o.tgt = Vec2{sg * R * 0.45f, 4.0f * ds * cr};
                o.scl = LerpF(0.84f, 0.78f, cr);
                o.str = LerpF(-0.10f, -0.20f, cr);
                o.wag = LerpF(0.22f, 0.90f, cr);
                o.wagHz = 10.5f;
            } else if (t < 4.15f) {
                const float u = Window(t, 3.45f, 3.96f, 0.14f);
                const float cOut = 1.0f - Smooth01((t - 3.45f) / 0.18f);
                o.tgt = Vec2{sg * R * 0.45f * (1.0f - Smooth01((t - 3.45f) / 0.70f)), -R * 0.36f * u + 4.0f * ds * cOut};
                o.scl = LerpF(1.0f, 0.78f, cOut) + 0.24f * u;
                o.str = -0.20f * cOut + 0.16f * u;
                o.rot = sg * 0.35f * u;
                o.stiff = 5.2f;
                o.wag = 0.75f;
                o.wagHz = 7.0f;
                if (once(1, true)) {
                    Pop(0.20f, 4.8f);
                    Squash({0.0f, 1.0f}, -3.8f);
                    if (spk) SpawnSparklesPal(virt, 10, 1.15f, true, kPalParty, 6, Vec2(), 0.0f, SPK_NO_BLOOP);
                }
            } else {
                const float tt = t - 4.15f;
                const float e = 1.0f - Smooth01(tt / 0.85f);
                o.tgt = Vec2{0.0f, -6.0f * ds * (0.5f - 0.5f * cosf(2.0f * kPi * 2.8f * tt)) * e};
                o.wag = 0.60f * e;
                o.wagHz = 6.0f;
                o.wrapRot = true;
            }
            break;
        }
        case 21: {  // yo-yo / bungee drop on an elastic pink cord (pinTip locked!)
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const Vec2 anchor = real + ClampAntic((int)real.x, (int)real.y, Vec2{0.0f, -R * 0.25f});
            const float cordAlpha = Smooth01(t / 0.35f) * (1.0f - Smooth01((t - 3.85f) / 0.45f));
            if (cordAlpha > 0.01f) {
                ExtraSeg cord;
                cord.x0 = virt.x; cord.y0 = virt.y;
                cord.x1 = anchor.x; cord.y1 = anchor.y;
                const float slack = (1.0f - Smooth01((t - 0.48f) / 0.20f)) +
                                    0.55f * Smooth01((t - 3.45f) / 0.35f) * (1.0f - Smooth01((t - 4.05f) / 0.35f));
                cord.sag = sg * 6.5f * ds * slack;
                cord.thick = 1.35f * ds; cord.alpha = cordAlpha;
                cord.cr = 255; cord.cg = 150; cord.cb = 180;
                cord.pinTip = true;
                PushSeg(cord);

                ExtraOrb pin;
                pin.wx = anchor.x; pin.wy = anchor.y;
                pin.r = 2.6f * ds; pin.glowR = 6.0f * ds;
                pin.alpha = cordAlpha;
                pin.cr = 255; pin.cg = 150; pin.cb = 180;
                pin.hiR = 255; pin.hiG = 248; pin.hiB = 250;
                pin.style = 0;
                PushOrb(pin);
            }
            if (t < 0.65f) {
                o.tgt = anchor - real;
                o.rot = sg * 0.55f * Smooth01(t / 0.40f);
                o.scl = 0.95f;
                o.jolt = 0.04f * sinf(24.0f * t) * Window(t, 0.20f, 0.60f, 0.15f);
                o.wrapRot = true;
            } else if (t < 3.45f) {
                const float u = t - 0.65f;
                const float dropOut = 1.0f - Smooth01(u / 0.18f);
                const float drop = MaxF(0.0f, R * 1.15f * (1.0f - expf(-u * 1.15f) * cosf(2.0f * kPi * 1.18f * u))) *
                                   Window(t, 0.65f, 3.23f, 0.22f);
                o.tgt = (anchor - real) + Vec2{0.0f, drop};
                o.rot = sg * 0.55f * dropOut;
                o.scl = LerpF(1.0f, 0.95f, dropOut);
                o.str = 0.24f * (-cosf(4.0f * kPi * 1.18f * u)) * Smooth01(u / 0.12f) * expf(-u * 0.72f);
                o.stiff = 3.8f;
                o.wag = 0.42f * expf(-u * 0.5f);
                o.wagHz = 6.0f;
                const float nadirs[3] = {0.42f, 1.27f, 2.12f};
                for (int k = 0; k < 3; ++k) {
                    if (once(k, u >= nadirs[k])) {
                        Squash({0.0f, 1.0f}, 3.2f - 0.7f * (float)k);
                        m_fxTail |= 128;
                    }
                }
            } else {
                const float e = 1.0f - Smooth01((t - 3.45f) / 0.85f);
                o.tgt = (anchor - real) * e;
                o.wag = 0.65f * e;
                o.wagHz = 5.5f;
                o.wrapRot = true;
                if (once(3, t >= 3.55f)) Pop(0.12f, 2.6f);
            }
            break;
        }
        case 22: {  // proud royal bow with sweeping flourish
            const float puff = Window(t, 0.0f, 0.72f, 0.30f);
            const float bow  = Window(t, 0.65f, 2.20f, 0.40f);
            const float rise = Window(t, 2.22f, 3.05f, 0.25f);
            o.tgt = Vec2{-sg * R * 0.18f * bow, -R * 0.16f * puff + R * 0.14f * bow - 6.0f * m_dpiScale * rise};
            o.scl = 1.0f + 0.12f * puff + 0.04f * rise;
            o.str = 0.16f * puff - 0.10f * bow;
            o.rot = sg * 0.88f * bow;
            o.wag = 0.48f * bow + 0.35f * rise;
            o.wagHz = 3.0f;
            o.wrapRot = true;
            if (once(0, t >= 0.15f)) Pop(0.08f, 2.2f);
            if (once(1, t >= 1.25f)) m_fxTail |= 64;
            if (once(2, t >= 2.35f)) {
                Pop(0.12f, 2.8f);
                EmitParticle(virt + Vec2{6.0f * m_dpiScale, -10.0f * m_dpiScale}, Vec2{sg * 18.0f, -62.0f}, 6, 4.4f, 1.05f,
                             255, 214, 64, 0.0f, 25.0f, 1.0f, 10.0f);
                if (spk) SpawnSparklesPal(virt, 5, 0.90f, true, kPalPastel, 5);
            }
            break;
        }
        case 23: {  // RARE: trampoline triple bounce with single & double backflips!
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const Vec2 pad = real + ClampAntic((int)real.x, (int)real.y, Vec2{0.0f, R * 0.26f});
            const float padEnv = Smooth01(t / 0.25f) * (1.0f - Smooth01((t - 4.45f) / 0.65f));
            const float f1 = (t >= 1.25f && t < 1.65f) ? expf(-(t - 1.25f) * 8.0f) * sinf(24.0f * (t - 1.25f)) : 0.0f;
            const float f2 = (t >= 2.45f && t < 2.85f) ? expf(-(t - 2.45f) * 8.0f) * sinf(24.0f * (t - 2.45f)) : 0.0f;
            const float f3 = (t >= 4.15f && t < 4.70f) ? expf(-(t - 4.15f) * 6.5f) * sinf(22.0f * (t - 4.15f)) : 0.0f;
            const float flex = 0.7f * f1 + 1.0f * f2 + 1.25f * f3;
            ExtraArc ring;
            ring.wx = pad.x; ring.wy = pad.y + 4.5f * ds * flex;
            ring.r = (22.0f + 4.0f * flex) * ds; ring.thick = 2.0f * ds; ring.glowW = 3.0f * ds;
            ring.alpha = 0.62f * padEnv;
            ring.cr = 128; ring.cg = 236; ring.cb = 204;
            PushArc(ring);

            const Vec2 padRel = pad - real;
            if (t < 0.25f) {
                const float eu = ClampF(t / 0.25f, 0.0f, 1.0f);
                o.tgt = padRel * Smooth01(eu) + Vec2{0.0f, -6.0f * ds * sinf(kPi * eu)};
                o.stiff = 3.0f;
            } else if (t < 1.25f) {
                const float u = ClampF((t - 0.25f) / 1.00f, 0.0f, 1.0f);
                o.tgt = padRel + Vec2{0.0f, -R * 0.42f * powf(fmaxf(0.0f, sinf(kPi * u)), 0.78f)};
                o.str = 0.14f * sinf(kPi * u);
                o.stiff = 3.4f;
            } else if (t < 2.45f) {
                if (once(0, true)) Squash({0.0f, 1.0f}, 3.2f);
                const float u = ClampF((t - 1.25f) / 1.20f, 0.0f, 1.0f);
                o.tgt = padRel + Vec2{0.0f, -R * 0.76f * powf(fmaxf(0.0f, sinf(kPi * u)), 0.78f)};
                o.rot = sg * 2.0f * kPi * Smooth01(u);
                o.rotStiff = 16.0f;
                o.wrapRot = false;
                o.stiff = 3.8f;
                o.wag = 0.55f;
            } else if (t < 4.15f) {
                if (once(1, true)) { Squash({0.0f, 1.0f}, 3.6f); m_fxTail |= 64; }
                const float u = ClampF((t - 2.45f) / 1.70f, 0.0f, 1.0f);
                o.tgt = padRel + Vec2{0.0f, -R * 1.18f * powf(fmaxf(0.0f, sinf(kPi * u)), 0.78f)};
                o.rot = sg * (2.0f * kPi + 4.0f * kPi * Smooth01(u));
                o.rotStiff = 18.0f;
                o.wrapRot = false;
                o.stiff = 4.2f;
                o.wag = 0.75f;
                o.wagHz = 7.5f;
                if (once(2, t >= 3.10f)) {
                    EmitParticle(virt + Vec2{0.0f, -10.0f * ds}, Vec2{sg * 22.0f, -58.0f}, 6, 4.8f, 1.10f,
                                 255, 214, 64, 0.0f, 20.0f, 1.0f, 10.0f);
                    if (spk) SpawnSparklesPal(virt, 5, 0.90f, true, kPalParty, 6);
                }
            } else {
                const float e = 1.0f - Smooth01((t - 4.15f) / 1.05f);
                o.tgt = padRel * e;
                o.wag = 0.85f * e;
                o.wagHz = 7.5f;
                o.wrapRot = true;
                if (once(3, true)) {
                    Squash({0.0f, 1.0f}, 4.2f);
                    Pop(0.16f, 3.8f);
                    if (spk) {
                        EmitParticle(pad, Vec2{0.0f, 0.0f}, 3, 12.0f, 0.45f, 128, 236, 204, 0.0f, 0.0f, 1.0f, 0.0f, SPK_NO_BLOOP);
                        SpawnSparklesPal(virt, 8, 1.1f, true, kPalParty, 6);
                    }
                }
            }
            break;
        }
        case 24: {  // boomerang figure-8: wind-up, screaming spin loop, heavy self-catch
            if (t < 0.65f) {
                const float k = Smooth01(t / 0.55f);
                o.tgt = m_actP0 * (-R * 0.28f * k);
                o.rot = -sg * 0.65f * k;
                o.str = -0.14f * k;
                o.wag = 0.75f * k;
                o.wagHz = 9.0f;
                o.wrapRot = true;
            } else if (t < 3.25f) {
                const float u = Smooth01((t - 0.65f) / 2.60f);
                const float phi = 2.0f * kPi * u;
                const float lx = sinf(phi) * 1.15f * R * 0.92f;
                const float ly = -sinf(2.0f * phi) * 0.52f * R * 0.92f;
                const float ca = m_actP0.x, sa = m_actP0.y;
                const float carry = 1.0f - Smooth01(u * 6.0f);
                o.tgt = Vec2{ca * lx - sa * ly, sa * lx + ca * ly} + m_actP0 * (-R * 0.28f * carry);
                o.rot = -sg * 0.65f * (1.0f - Smooth01(u * 4.5f)) + sg * 6.0f * kPi * u;
                o.wrapRot = false;
                o.stiff = 4.6f;
                o.rotStiff = 20.0f;
                if (once(0, true)) { Squash(m_actP0, -3.5f); m_fxTail |= 128; }
                if (t >= m_fxT[0]) { m_fxT[0] = t + 0.045f; m_fxTail |= 8; }
                if (t >= m_fxT[1]) { m_fxT[1] = t + 0.11f; m_fxTail |= 128; }
            } else {
                const float tt = t - 3.25f;
                o.jolt = 0.18f * sinf(2.0f * kPi * 4.0f * tt) * expf(-tt / 0.45f);
                o.wag = 0.45f * expf(-tt / 0.6f);
                o.wrapRot = true;
                if (once(1, true)) {
                    Squash(m_actP0, 3.8f);
                    Pop(0.16f, 3.4f);
                    if (spk) SpawnSparklesPal(virt, 5, 0.95f, true, kPalWarmGlow, 3);
                }
            }
            break;
        }
        case 25: {  // RARE: mini confetti firework!
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const Vec2 burstPt = real + ClampAntic((int)real.x, (int)real.y, Vec2{sg * R * 0.18f, -R * 0.95f});
            if (t < 1.25f) {
                const float k = Smooth01(t / 1.0f);
                o.tgt = Vec2{-sg * R * 0.42f * k, R * 0.14f * k};
                o.rot = sg * 0.35f * k;
                o.wag = 0.55f * k;
                o.wagHz = 7.0f;
                o.wrapRot = true;
                if (t >= m_fxT[0]) {
                    m_fxT[0] = t + 0.06f;
                    m_fxTail |= 32;
                }
            } else if (t < 2.05f) {
                if (once(0, true)) {
                    m_actP1 = virt;
                    Pop(0.06f, 2.0f);
                    Squash({0.0f, 1.0f}, -1.8f);
                }
                const float u = ClampF((t - 1.25f) / 0.80f, 0.0f, 1.0f);
                const float eu = EaseOutCubic(u);
                const float apex = Smooth01((u - 0.85f) / 0.15f);
                const Vec2 shPos = Vec2{LerpF(m_actP1.x, burstPt.x, eu) + sg * 12.0f * ds * sinf(kPi * eu),
                                        LerpF(m_actP1.y, burstPt.y, eu)};
                ExtraOrb shell;
                shell.wx = shPos.x; shell.wy = shPos.y;
                shell.r = 4.2f * ds * LerpF(1.0f, 0.65f, apex);
                shell.glowR = 10.5f * ds * (1.0f + 0.25f * apex);
                shell.alpha = 1.0f;
                shell.cr = 255; shell.cg = 214; shell.cb = 110;
                shell.hiR = 255; shell.hiG = 252; shell.hiB = 232;
                PushOrb(shell);
                if (t >= m_fxT[1]) {
                    m_fxT[1] = t + 0.04f;
                    EmitParticle(shPos, Vec2{(Rand01() - 0.5f) * 26.0f, 32.0f}, 8, 2.4f, 0.36f,
                                 255, 224, 128, 0.0f, 80.0f, 2.0f, 0.0f, SPK_INSTANT | SPK_NO_BLOOP);
                }
                o.tgt = Vec2{-sg * R * 0.42f, R * 0.14f};
                o.rot = -sg * 0.25f * eu;
                o.wrapRot = true;
            } else {
                if (once(1, true)) {
                    Pop(0.18f, 4.2f);
                    for (int i = 0; i < 10; ++i) {
                        const uint8_t* c = kPalParty[i % 6];
                        const float a = (float)i * (2.0f * kPi / 10.0f) + (Rand01() - 0.5f) * 0.22f;
                        EmitParticle(burstPt, DirOf(a) * (150.0f + Rand01() * 30.0f), 8, 3.8f, 1.0f + Rand01() * 0.45f,
                                     c[0], c[1], c[2], 0.0f, 130.0f, 1.15f, 6.0f, SPK_INSTANT | SPK_SOFT_GLOW);
                    }
                    for (int i = 0; i < 8; ++i) {
                        const uint8_t* c = kPalParty[(i + 2) % 6];
                        const float a = (float)i * (2.0f * kPi / 8.0f) + 0.25f;
                        EmitParticle(burstPt, DirOf(a) * (225.0f + Rand01() * 38.0f), (i & 1) ? 1 : 2, 4.2f,
                                     1.1f + Rand01() * 0.45f, c[0], c[1], c[2], 6.0f, 165.0f, 1.25f, 8.0f, SPK_INSTANT);
                    }
                }
                if (t < 2.47f) {
                    const float ru = ClampF((t - 2.05f) / 0.42f, 0.0f, 1.0f);
                    ExtraArc flash;
                    flash.wx = burstPt.x; flash.wy = burstPt.y;
                    flash.r = LerpF(4.0f, 48.0f, EaseOutCubic(ru)) * ds;
                    flash.thick = 2.4f * ds; flash.glowW = 5.0f * ds;
                    flash.alpha = 1.0f - Smooth01(ru);
                    flash.cr = 255; flash.cg = 236; flash.cb = 160;
                    PushArc(flash);
                }
                const float awe = 1.0f - Smooth01((t - 2.35f) / 2.2f);
                const float aweHop = 0.5f - 0.5f * cosf(2.0f * kPi * 1.6f * (t - 2.05f));
                o.tgt = Vec2{-sg * R * 0.42f * awe, R * 0.14f * awe - 6.0f * ds * aweHop * awe};
                o.rot = -sg * 0.35f * awe;
                o.wag = 0.72f * awe;
                o.wagHz = 5.2f;
                o.wrapRot = true;
                if (once(2, t >= 2.75f)) {
                    EmitParticle(virt + Vec2{6.0f * ds, -10.0f * ds}, Vec2{sg * 20.0f, -58.0f}, 6, 4.4f, 1.1f,
                                 255, 214, 64, 0.0f, 22.0f, 1.0f, 10.0f);
                }
            }
            break;
        }
        case 26: {  // RARE: drawing a sparkling heart (sg>0) or infinity symbol (sg<0) with the exact cursor tip!
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const Vec2 centerOff = ClampAntic((int)real.x, (int)real.y, Vec2{0.0f, -R * 0.08f});
            const bool isHeart = (sg > 0.0f);
            auto evalPt = [&](float s) -> Vec2 {
                const float th = 2.0f * kPi * s;
                if (isHeart) {
                    const float st = sinf(th);
                    const float hx = 16.0f * st * st * st;
                    const float hy = -(13.0f * cosf(th) - 5.0f * cosf(2.0f * th) - 2.0f * cosf(3.0f * th) - cosf(4.0f * th));
                    return centerOff + Vec2{hx, hy} * (R * 0.048f);
                }
                return centerOff + Vec2{sinf(th), 0.46f * sinf(2.0f * th)} * (R * 0.92f);
            };
            if (t < 0.45f) {
                o.tgt = evalPt(0.0f) * Smooth01(t / 0.45f);
                o.wag = 0.40f;
                if (once(0, t >= 0.15f)) Pop(0.08f, 2.2f);
            } else if (t < 3.85f) {
                const float u = ClampF((t - 0.45f) / 3.40f, 0.0f, 1.0f);
                o.tgt = evalPt(Smooth01(u));
                o.faceMove = 0.95f;
                o.stiff = 4.0f;
                o.wag = 0.55f;
                o.wagHz = 5.0f;
                o.wrapRot = true;
                // Glowing wand tip orb right at cursor tip.
                const float tipEnv = Window(t, 0.45f, 3.67f, 0.18f);
                const float tipSc = 0.55f + 0.45f * Smooth01(tipEnv);
                ExtraOrb tip;
                tip.wx = virt.x; tip.wy = virt.y;
                tip.r = 3.0f * ds * tipSc; tip.glowR = 9.5f * ds * tipSc; tip.alpha = 0.92f * tipEnv;
                tip.cr = isHeart ? 255 : 128; tip.cg = isHeart ? 132 : 228; tip.cb = isHeart ? 178 : 255;
                tip.hiR = 255; tip.hiG = 252; tip.hiB = 240;
                PushOrb(tip);
                if (t >= m_fxT[0]) {
                    m_fxT[0] = t + 0.055f;
                    m_fxTip = true;
                    m_fxTipKind = isHeart ? 1 : 2;
                }
            } else {
                const Vec2 endPt = evalPt(1.0f);
                const Vec2 admire = Vec2{-sg * R * 0.30f, R * 0.18f};
                const float e = Smooth01((t - 3.85f) / 0.60f);
                const float ret = 1.0f - Smooth01((t - 5.30f) / 0.70f);
                o.tgt = Vec2{LerpF(endPt.x, admire.x, e), LerpF(endPt.y, admire.y, e)} * ret;
                o.rot = -sg * 0.24f * e * ret;
                o.wag = 0.35f * e * ret;
                o.wrapRot = true;
                if (once(1, t >= 4.30f)) {
                    Pop(0.10f, 2.4f);
                    if (isHeart) {
                        EmitParticle(real + centerOff, Vec2{0.0f, -26.0f}, 4, 4.6f, 1.45f,
                                     255, 118, 154, 0.0f, -10.0f, 0.9f, 8.0f);
                    } else {
                        EmitParticle(real + centerOff, Vec2{0.0f, -26.0f}, 1, 5.0f, 1.35f,
                                     128, 228, 255, 3.0f, -10.0f, 0.9f, 8.0f);
                    }
                }
            }
            break;
        }
        case 27: {  // curious glass bonk: drift, tentative tap, BONK pancake slide, peel off & rub nose
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const float wallX = sg * R * 0.58f;
            if (t < 1.05f) {
                o.tgt = Vec2{wallX * Smooth01(t / 0.90f), 0.0f};
                o.rot = sg * 0.18f * sinf(4.0f * t);
                o.wrapRot = true;
            } else if (t < 1.40f) {
                o.tgt = Vec2{wallX + sg * 5.0f * ds * Window(t, 1.05f, 1.35f, 0.10f), 0.0f};
                o.wrapRot = true;
                if (once(0, t >= 1.15f)) Squash({1.0f, 0.0f}, 1.4f);
            } else if (t < 2.45f) {
                const float pull = Window(t, 1.40f, 1.54f, 0.07f);
                const float slam = Smooth01((t - 1.54f) / 0.06f);
                const float slide = Smooth01((t - 1.60f) / 0.85f);
                o.tgt = Vec2{wallX - sg * 14.0f * ds * pull + 1.2f * ds * sinf(38.0f * t) * Window(t, 1.65f, 2.40f, 0.10f),
                             14.0f * ds * slide};
                o.str = 0.24f * slam;
                o.stiff = 5.0f;
                if (once(1, t >= 1.56f)) {
                    Squash({1.0f, 0.0f}, 4.8f);
                    Pop(0.15f, 3.0f);
                    if (spk) {
                        for (int i = 0; i < 3; ++i) {
                            EmitParticle(real + Vec2{wallX, 0.0f},
                                         Vec2{-sg * (55.0f + Rand01() * 35.0f), -45.0f + (float)i * 28.0f},
                                         1, 4.0f, 0.65f, 255, 214, 64, 6.0f, 95.0f, 1.3f, 0.0f);
                        }
                    }
                }
                if (t >= 1.56f && t < 1.98f) {
                    const float ru = (t - 1.56f) / 0.42f;
                    ExtraArc bonkR;
                    bonkR.wx = real.x + wallX; bonkR.wy = real.y;
                    bonkR.r = LerpF(4.0f, 24.0f, EaseOutCubic(ru)) * ds;
                    bonkR.thick = 1.8f * ds; bonkR.glowW = 2.2f * ds * (1.0f - ru);
                    bonkR.alpha = 1.0f - Smooth01(ru);
                    bonkR.cr = 255; bonkR.cg = 228; bonkR.cb = 132;
                    PushArc(bonkR);
                }
            } else {
                const float tt = t - 2.45f;
                const float e = 1.0f - Smooth01(tt / 1.4f);
                o.tgt = Vec2{wallX * e, 14.0f * ds * e};
                o.str = 0.24f * e;
                o.jolt = 0.16f * sinf(2.0f * kPi * 4.5f * tt) * expf(-tt / 0.45f);
                o.wrapRot = true;
                if (once(2, t >= 2.50f)) Pop(0.12f, 2.8f);
            }
            break;
        }
        case 28: {  // RARE: butterfly or golden bee lands softly on the cursor's tip!
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const int kind = (sg > 0.0f) ? 1 : 2;  // butterfly or golden bee
            const Vec2 perchOff = (kind == 1) ? Vec2{0.0f, -10.5f * ds} : Vec2{-1.0f * ds, -9.5f * ds};
            const float rc = ClampF(R * 1.1f, 60.0f * ds, 140.0f * ds);
            if (once(0, true)) {
                CrSpawn(kind, CR_PERCH, real + m_actP0 * (rc + 65.0f * ds), virt + perchOff, real, rc);
            }
            if (m_crOn && m_crMode == CR_PERCH) m_crHome = virt + perchOff;
            if (t < 2.20f) {
                if (m_crOn) {
                    const Vec2 toC = m_crW - virt;
                    if (Len(toC) > 2.0f) {
                        o.rot = ClampF(WrapPi(atan2f(toC.y, toC.x) - m_leverAngle), -0.45f, 0.45f) * 0.40f;
                    }
                }
                o.tgt = Vec2{0.0f, 2.5f * ds * Window(t, 1.35f, 1.85f, 0.20f)};
                o.wrapRot = true;
            } else if (t < 5.90f) {
                o.rot = 0.05f * sinf(1.4f * t);
                o.scl = 1.0f + 0.025f * BreathWave(2.0f * t);
                o.wag = 0.22f;
                o.wagHz = 2.0f;
                o.wrapRot = true;
                if (once(1, t >= 2.25f)) Pop(0.06f, 1.4f);
                if (once(2, t >= 3.0f)) EmitParticle(virt + perchOff + Vec2{0.0f, -8.0f * ds}, Vec2{12.0f, -34.0f}, 4, 3.6f, 1.35f, 255, 118, 152, 0.0f, -10.0f, 0.9f, 8.0f);
                if (once(3, t >= 4.4f)) EmitParticle(virt + perchOff + Vec2{-4.0f * ds, -8.0f * ds}, Vec2{-10.0f, -36.0f}, 4, 3.8f, 1.35f, 255, 150, 178, 0.0f, -10.0f, 0.9f, 8.0f);
                if (once(4, t >= 5.4f)) EmitParticle(virt + perchOff + Vec2{4.0f * ds, -8.0f * ds}, Vec2{14.0f, -38.0f}, 4, 3.4f, 1.25f, 255, 107, 140, 0.0f, -10.0f, 0.9f, 8.0f);
            } else {
                const float e = 1.0f - Smooth01((t - 5.90f) / 1.4f);
                o.tgt = Vec2{0.0f, -8.0f * ds * Window(t, 5.95f, 6.45f, 0.16f)};
                o.rot = 0.05f * sinf(1.4f * t) * e;
                o.wag = LerpF(0.22f, 0.65f, Smooth01((t - 5.90f) / 0.16f)) * e;
                o.wagHz = 5.5f;
                o.wrapRot = true;
                if (once(5, true)) {
                    CrLeave();
                    if (spk) SpawnSparklesPal(virt + perchOff, 3, 0.65f, false, kPalPastel, 5);
                }
            }
            break;
        }
        case 29: {  // playful firefly or golden bee orbit with happy boop-hops
            const float ds = m_dpiScale;
            const Vec2 real = virt - m_aOff;
            const float rc = ClampF(R * 1.1f, 60.0f * ds, 140.0f * ds);
            if (once(0, true)) {
                const int kind = (Rand01() < 0.55f) ? 3 : 2;
                CrSpawn(kind, CR_HOVER, real + m_actP0 * (rc + 50.0f * ds),
                        virt + Vec2{cosf(m_actAng), 0.68f * sinf(2.0f * m_actAng)} * (R * 0.72f), real, rc);
            }
            if (m_crOn && m_crMode == CR_HOVER) {
                m_crHome = virt + Vec2{cosf(1.85f * t + m_actAng), 0.68f * sinf(3.7f * t + m_actAng)} * (R * 0.72f);
                const Vec2 toC = m_crW - virt;
                const float dC = Len(toC);
                if (dC > 1.0f) {
                    o.rot = WrapPi(atan2f(toC.y, toC.x) - m_leverAngle) * (1.0f - Smooth01((t - 5.60f) / 0.85f));
                    const float boop = Window(t, 1.85f, 2.20f, 0.12f) + Window(t, 3.25f, 3.60f, 0.12f) +
                                       Window(t, 4.45f, 4.80f, 0.12f);
                    o.tgt = (toC * (1.0f / dC)) * (R * 0.22f * boop);
                    o.wag = 0.35f + 0.43f * boop;
                    o.wagHz = 5.5f;
                }
            }
            o.rotStiff = 12.0f;
            o.wrapRot = true;
            if (once(1, t >= 1.9f)) Pop(0.08f, 2.0f);
            if (once(2, t >= 3.3f)) {
                Pop(0.08f, 2.0f);
                EmitParticle(virt + Vec2{6.0f * ds, -10.0f * ds}, Vec2{sg * 16.0f, -54.0f}, 6, 4.2f, 1.0f,
                             255, 228, 108, 0.0f, 20.0f, 1.0f, 8.0f);
            }
            if (once(3, t >= 4.5f)) Pop(0.08f, 2.0f);
            if (once(4, t >= 5.4f)) CrLeave();
            break;
        }
        case 10:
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
    m_extraArcN = m_extraSegN = m_extraOrbN = 0;
    m_fxTail = 0;
    m_fxTip = false;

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
        POINT p = {};
        GetCursorPos(&p);
        ResetUserHide(p, nowMs);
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

    // ---- hidden by typing or inactivity ----
    // Only once the overlay owns the pointer, and with the native one kept suppressed.
    if (UpdateUserHide(pt, nowMs) && m_nativeHidden) {
        if (!m_hidSeen) {
            m_hidSeen = true;
            m_hidSinceMs = nowMs;
        }
        m_hidLastMs = nowMs;
        m_softX = ix;
        m_softY = iy;
        SoftDeactivate();
        FlushEvents();
        return;
    }

    // ---- live monitor DPI & Windows pointer size (cached monitor rect avoids redundant syscalls) ----
    const bool insideCachedMon = m_lastMonRectValid &&
                                 ix >= m_lastMonRect.left && ix < m_lastMonRect.right &&
                                 iy >= m_lastMonRect.top && iy < m_lastMonRect.bottom;
    if (!insideCachedMon || nowMs - m_tMonDpi > 500) {
        m_tMonDpi = nowMs;
        POINT mpt = {ix, iy};
        HMONITOR mon = MonitorFromPoint(mpt, MONITOR_DEFAULTTONEAREST);
        UINT curDpi = 96, dpiY = 96;
        if (!mon || FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &curDpi, &dpiY)) || curDpi == 0) {
            curDpi = 96;
        }
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        if (mon && GetMonitorInfoW(mon, &mi)) {
            m_lastMonRect = mi.rcMonitor;
            m_lastMonRectValid = true;
        } else {
            m_lastMonRectValid = false;
        }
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
    const bool pV2 = m_S.cursorPersonalitiesV2;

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
            m_morphAxis = {0.0f, 1.0f};
            m_morphV = ClampF(m_morphV - 2.6f, -35.0f, 35.0f);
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
    const CursorKind prevKind = (useHandle == m_curHandle) ? kind : ClassifyCursor(m_curHandle);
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
    if (handleSwitched || m_rapidSwitch) {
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
                if (pV2) {
                    if (m_shakeAmp < 0.5f) m_shakePhase = 0.0f;
                    m_shakeAmp = MaxF(m_shakeAmp, 3.6f * effSwInt * jitterScale);
                }
            } else if (kind == CursorKind::Cross) {
                axis = {0.0f, 1.0f};
                popStart = -0.20f;
                popBoost = 6.0f;
                morphStart = -0.12f;
                morphBoost = 4.5f;
                floatBoost = 0.9f;
                tiltKick = 3.0f;
            } else if (pV2 && kind == CursorKind::UpArrow) {
                axis = {0.0f, 1.0f};
                popStart = -0.22f;
                popBoost = 7.2f;
                morphStart = -0.22f;
                morphBoost = 7.4f;
                floatBoost = 1.25f;
                tiltKick = 3.0f;
            } else if (pV2 && kind == CursorKind::Help) {
                axis = {0.0f, 1.0f};
                popStart = -0.20f;
                popBoost = 6.4f;
                morphStart = -0.14f;
                morphBoost = 4.8f;
                floatBoost = 1.05f;
                tiltKick = 7.2f;
                if (m_helpWob <= 0.15f) m_helpWobT = 0.0f;
                m_helpWob = 1.0f;
            } else if (pV2 && kind == CursorKind::Pin) {
                axis = {0.0f, 1.0f};
                popStart = -0.26f;
                popBoost = 7.6f;
                morphStart = -0.18f;
                morphBoost = 5.4f;
                floatBoost = 0.9f;
                tiltKick = 2.2f;
            } else if (pV2 && kind == CursorKind::Person) {
                axis = {0.15f, 0.99f};
                popStart = -0.20f;
                popBoost = 6.8f;
                morphStart = -0.15f;
                morphBoost = 5.0f;
                floatBoost = 1.15f;
                tiltKick = 4.0f;
                if (m_waveEnv <= 0.15f) m_waveT = 0.0f;
                m_waveEnv = 1.0f;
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

    // ---- screen edge contact / physical rebound bump (skips GetClipCursor when disabled) ----
    const float dpiV = ClampF(m_dpiScale, 0.85f, 1.8f);
    if (edgeGain > 0.01f || m_S.sparkleElsewhere) {
        static const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        const bool anyContact = m_contact[0] || m_contact[1] || m_contact[2] || m_contact[3];
        if (firstSample || ix != m_lastIx || iy != m_lastIy || anyContact || m_tClip == 0 || nowMs - m_tClip >= 100) {
            m_cachedHaveClip = GetClipCursor(&m_cachedClip) != FALSE;
            m_tClip = nowMs;
        }
        const RECT& clip = m_cachedClip;
        const bool haveClip = m_cachedHaveClip;
        const float c = cosf(m_theta), s = sinf(m_theta);
        const Vec2 r = {r0.x * c - r0.y * s, r0.x * s + r0.y * c};
        Vec2 scrapeTarget = {0.0f, 0.0f};

        for (int i = 0; i < 4; ++i) {
            const Vec2 n = {(float)dirs[i][0], (float)dirs[i][1]};
            const bool contact = !InsideAll(ix + dirs[i][0], iy + dirs[i][1], haveClip ? &clip : nullptr);
            if (contact && !m_contact[i] && !firstSample) {
                const float vn = ClampF(MaxF(Dot(m_peakVel, n), MaxF(Dot(prevVelF, n), Dot(m_velF, n))),
                                        0.0f, 7000.0f);
                if (vn > 1300.0f * dpiV && m_S.sparkleElsewhere && live > 0.01f) {
                    SpawnSparkles(pos, 6 + (int)ClampF((vn - 1300.0f * dpiV) / (600.0f * dpiV), 0.0f, 6.0f),
                                  0.8f + ClampF(vn / (5000.0f * dpiV), 0.0f, 0.9f),
                                  false, n * -1.0f, 0.95f);
                }
                if (m_S.skidAndBonkJuice && vn > 900.0f * dpiV && edgeGain > 0.01f && nowMs - m_lastBonkMs > 260) {
                    if (m_bonkWob <= 0.15f) m_bonkT = 0.0f;
                    m_bonkWob = ClampF((vn - 700.0f * dpiV) / (2200.0f * dpiV), 0.35f, 1.0f) * edgeGain;
                    m_lastBonkMs = nowMs;
                    if (vn > 1150.0f * dpiV && m_S.sparkleElsewhere) {
                        const Vec2 away = n * -1.0f;
                        const float ba = atan2f(away.y, away.x);
                        for (int si = 0; si < 3; ++si) {
                            const float ang = ba + ((float)si - 1.0f) * 0.55f;
                            EmitParticle(pos + away * (4.0f * m_dpiScale), DirOf(ang) * (85.0f + Rand01() * 55.0f),
                                         1, 4.2f, 0.62f, 255, si == 1 ? 248 : 214, si == 1 ? 215 : 64,
                                         6.0f, 95.0f, 1.4f, 0.0f, SPK_NO_BLOOP);
                        }
                    }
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
    } else {
        for (int i = 0; i < 4; ++i) m_contact[i] = false;
        m_scrape = Vec2();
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
                    ApplyButtonEvent(true, ev.button, kind, special, live, clickGain, nowMs, pos);
                    if (m_S.sparklePop && ev.button < 2 && live > 0.01f) SpawnSparkles(pos, 7, 1.0f, false);
                    break;
                case EV_BTN_UP:
                    if (ev.button < 3) {
                        m_pollBtnDown[ev.button] = false;
                        m_lastBtnEventMs[ev.button] = nowMs;
                    }
                    ApplyButtonEvent(false, ev.button, kind, special, live, clickGain, nowMs, pos);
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

    // ---- polling fallback for clicks (covers elevated windows / UIPI gaps; polled once per frame!) ----
    if (!firstSample) {
        static const int kBtnVk[3] = {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON};
        for (int b = 0; b < 3; ++b) {
            const bool isDown = (GetAsyncKeyState(kBtnVk[b]) & 0x8000) != 0;
            if (isDown != m_pollBtnDown[b]) {
                m_pollBtnDown[b] = isDown;
                if (nowMs - m_lastBtnEventMs[b] > 45) {
                    ApplyButtonEvent(isDown, (uint8_t)b, kind, special, live, clickGain, nowMs, pos);
                    if (isDown && m_S.sparklePop && b < 2 && live > 0.01f) SpawnSparkles(pos, 7, 1.0f, false);
                }
            }
        }
    }
    // Smooth spring hold blend (reuses polled left-button state instead of querying twice).
    {
        const float holdTarget = m_pollBtnDown[0] ? 1.0f : 0.0f;
        SpringStep(m_holdBlend, m_holdBlendV, holdTarget, 18.0f, holdTarget > m_holdBlend ? 0.65f : 0.58f, dt);
        if (holdTarget == 0.0f && fabsf(m_holdBlend) < 0.002f && fabsf(m_holdBlendV) < 0.02f) {
            m_holdBlend = 0.0f;
            m_holdBlendV = 0.0f;
        } else if (holdTarget == 1.0f && fabsf(m_holdBlend - 1.0f) < 0.002f && fabsf(m_holdBlendV) < 0.02f) {
            m_holdBlend = 1.0f;
            m_holdBlendV = 0.0f;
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
            if (spd > 1500.0f * dpiV && spd > 0.8f * m_jellyPeak) {
                m_jellyArmed = true;
                m_jellyDir = m_velF * (1.0f / spd);
            }
            if (m_jellyArmed) {
                if (spd < 0.3f * m_jellyPeak) {
                    const bool atEdge = m_contact[0] || m_contact[1] || m_contact[2] || m_contact[3];
                    if (m_jellyPeak > 1100.0f * dpiV && !atEdge && !m_rapidSwitch && fabsf(m_morphX) < 0.05f &&
                        nowMs - m_lastJellyMs > 140) {
                        const float strength = ClampF((m_jellyPeak - 900.0f * dpiV) / (3400.0f * dpiV), 0.12f, 1.0f);
                        m_morphAxis = m_jellyDir;
                        m_morphV = ClampF(m_morphV - 4.0f * strength * jelly * swSpd, -35.0f, 35.0f);
                        m_lastJellyMs = nowMs;
                    }
                    m_jellyArmed = false;
                } else if (spd < 250.0f * dpiV) {
                    m_jellyArmed = false;
                }
            }
        } else {
            m_jellyArmed = false;
            m_jellyPeak = 0.0f;
        }
    }

    // ---- fast zigzag skid squash + sparks (strictly hotspot-locked!) ----
    if (m_S.skidAndBonkJuice && !firstSample && live > 0.01f && !m_shakeOn && !m_dizzyOn &&
        !(m_pollBtnDown[0] || m_pollBtnDown[1] || m_pollBtnDown[2]) && nowMs - m_lastSkidMs > 220) {
        const float prevSpd = Len(prevVelF);
        const float curSpd = Len(m_velF);
        if (prevSpd > 950.0f * dpiV && curSpd > 450.0f * dpiV &&
            Dot(prevVelF, m_velF) < -0.35f * prevSpd * curSpd) {
            const Vec2 revDir = prevVelF * (1.0f / prevSpd);
            Squash(revDir, 2.2f * live);
            m_omega = ClampF(m_omega + (revDir.x >= 0.0f ? -3.8f : 3.8f) * live, -55.0f, 55.0f);
            m_lastSkidMs = nowMs;
            if (m_S.sparkleElsewhere) {
                const float rAng = atan2f(revDir.y, revDir.x);
                for (int si = 0; si < 4; ++si) {
                    const float ang = rAng + (Rand01() - 0.5f) * 0.9f;
                    const float spd = 120.0f + Rand01() * 110.0f;
                    if (si < 2) {
                        EmitParticle(pos, DirOf(ang) * spd, 8, 2.5f, 0.36f, 255, 206, 84,
                                     0.0f, 120.0f, 2.2f, 0.0f, SPK_INSTANT | SPK_SOFT_GLOW | SPK_NO_BLOOP);
                    } else {
                        EmitParticle(pos, DirOf(ang) * spd, 2, 3.0f, 0.30f, 255, 232, 148,
                                     0.0f, 100.0f, 2.4f, 0.0f, SPK_INSTANT | SPK_NO_BLOOP);
                    }
                }
            }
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
        if (activity) {
            m_lastActivityMs = nowMs;
            m_microDone = false;
        }

        // Decay finite V2.0.0 rotational flourishes cleanly to exact zero (hotspot-locked!).
        if (m_triSpin > 0.0f) {
            if (!m_S.tripleClickRotate || !m_S.multiClickFlourish) {
                m_triSpin = 0.0f;
                m_triSpinT = 0.0f;
                m_forceRaster = true;
            } else {
                m_triSpinT += dt;
                if (m_triSpinT >= 0.46f) {
                    m_triSpin = 0.0f;
                    m_triSpinT = 0.0f;
                } else {
                    const float su = m_triSpinT / 0.46f;
                    funAngle += m_triSpinDir * 2.0f * kPi * Smooth01(su);
                    funScale *= 1.0f + 0.08f * sinf(kPi * su);
                    funAnimating = true;
                }
            }
        }
        if (m_helpWob > 0.0f) {
            m_helpWobT += dt;
            if (m_helpWobT >= 0.55f) {
                m_helpWob = 0.0f;
                m_helpWobT = 0.0f;
            } else {
                funAngle += 0.16f * sinf(2.0f * kPi * 2.9f * m_helpWobT) * (1.0f - Smooth01(m_helpWobT / 0.55f));
                funAnimating = true;
            }
        }
        if (m_waveEnv > 0.0f) {
            m_waveT += dt;
            if (m_waveT >= 0.65f) {
                m_waveEnv = 0.0f;
                m_waveT = 0.0f;
            } else {
                funAngle += 0.22f * sinf(2.0f * kPi * 3.3f * m_waveT) * (1.0f - Smooth01(m_waveT / 0.65f));
                funAnimating = true;
            }
        }
        if (m_bonkWob > 0.0f) {
            m_bonkT += dt;
            if (m_bonkT >= 0.48f) {
                m_bonkWob = 0.0f;
                m_bonkT = 0.0f;
            } else {
                funAngle += 0.14f * m_bonkWob * sinf(2.0f * kPi * 5.2f * m_bonkT) * (1.0f - Smooth01(m_bonkT / 0.48f));
                funAnimating = true;
            }
        }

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
                    const bool wasSleeping = (m_actId == 14 && m_actT > 2.0f && m_actT < 10.0f);
                    m_apPhase = AP_RETURN;
                    if (m_crOn && m_crMode != CR_LEAVE) CrLeave();
                    // Joyful wake-from-AFK perk + greeting tilt + wag.
                    m_napWakeSign = -m_napWakeSign;
                    Pop(wasSleeping ? 0.18f : 0.14f, wasSleeping ? 4.0f : 3.6f);
                    m_omega = ClampF(m_omega + m_napWakeSign * 3.8f * live, -55.0f, 55.0f);
                    m_aWagAmp = MaxF(m_aWagAmp, 0.52f);
                    if (wasSleeping && m_S.sparkleElsewhere) {
                        for (int si = 0; si < 2; ++si) {
                            EmitParticle(pos + m_aOff, Vec2{(si == 0 ? -38.0f : 38.0f), -62.0f}, 1, 4.0f, 0.65f,
                                         255, 224, 96, 5.0f, 95.0f, 1.3f, 0.0f, SPK_NO_BLOOP);
                        }
                    }
                    m_retDist = Len(m_aOff);
                    if (m_retDist > 8.0f * m_dpiScale) {
                        m_retDir = m_aOff * (-1.0f / m_retDist);
                        Squash(m_retDir, -2.4f * ClampF(m_retDist / R, 0.2f, 1.0f));
                        if (m_S.sparkleElsewhere) SpawnSparkles(pos + m_aOff, 3, 0.5f, false);
                    }
                }
                if (m_apPhase == AP_RETURN) m_retSnap = urgent;
            } else if (m_apPhase == AP_HOME && still >= m_S.afkDelayMs && still < m_S.afkDelayMs + kAnticsMaxMs) {
                m_apPhase = AP_PLAY;
                m_aTime = 0.0f;
                m_sessionActs = 0;
                m_actsUntilRare = 2 + ClampI((int)(Rand01() * 3.0f), 0, 2);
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
                if (!std::isfinite(m_aWagPhase) || m_aWagPhase > 200.0f || m_aWagPhase < -200.0f) {
                    m_aWagPhase = std::isfinite(m_aWagPhase) ? fmodf(m_aWagPhase, 2.0f * kPi) : 0.0f;
                }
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
                    m_sessionActs = 0;
                    m_lastActWasCreature = false;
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
            m_sessionActs = 0;
            m_lastActWasCreature = false;
            m_actId = -1;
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
                if (!std::isfinite(m_breathPhase) || m_breathPhase > 2.0f * kPi || m_breathPhase < 0.0f) {
                    m_breathPhase = std::isfinite(m_breathPhase) ? fmodf(m_breathPhase, 2.0f * kPi) : 0.0f;
                    if (m_breathPhase < 0.0f) m_breathPhase += 2.0f * kPi;
                }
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

        // -- subtle pre-AFK idle micro-life (single finite cozy breath + curious tilt, snaps to 0 for idleSaver) --
        if (m_S.idleMicroLife && live > 0.01f && !activity && !m_appearing && !anyDownNow &&
            m_apPhase == AP_HOME && !napAnimating && !m_microDone) {
            const ULONGLONG still = nowMs - m_lastActivityMs;
            const ULONGLONG endMs = (m_S.idleNap || m_S.idleAntics)
                                        ? (m_S.afkDelayMs > 300 ? (m_S.afkDelayMs - 200 < 3850ULL ? m_S.afkDelayMs - 200 : 3850ULL) : 0ULL)
                                        : 3850ULL;
            float scaleT = 0.0f, tiltT = 0.0f;
            if (endMs > 850 && still >= 850 && still < endMs) {
                const float s = (float)still * 0.001f;
                const float bw = Window(s, 0.85f, 2.35f, 0.45f);
                const float pw = Window(s, 2.45f, 3.35f, 0.25f);
                scaleT = 0.028f * BreathWave(2.0f * kPi * (s - 0.85f) / 1.5f) * bw + 0.020f * pw;
                tiltT = 0.026f * sinf(kPi * (s - 0.85f) / 1.5f) * bw - 0.048f * sinf(kPi * (s - 2.45f) / 0.9f) * pw;
            }
            SpringStep(m_microAmp, m_microAmpV, scaleT, 10.0f, 0.72f, dt);
            SpringStep(m_microTilt, m_microTiltV, tiltT, 10.0f, 0.72f, dt);
            if (still >= endMs && fabsf(m_microAmp) < 0.002f && fabsf(m_microTilt) < 0.002f &&
                fabsf(m_microAmpV) < 0.02f && fabsf(m_microTiltV) < 0.02f) {
                m_microAmp = m_microAmpV = m_microTilt = m_microTiltV = 0.0f;
                m_microDone = true;
            }
            if (m_microAmp != 0.0f || m_microTilt != 0.0f || (endMs > 850 && still >= 850 && still < endMs)) {
                funScale *= 1.0f + m_microAmp;
                funAngle += m_microTilt;
                napAnimating = true;  // slow 30fps tick is plenty for cozy breathing micro-life
            }
        } else if (m_microAmp != 0.0f || m_microTilt != 0.0f || m_microAmpV != 0.0f || m_microTiltV != 0.0f) {
            SpringStep(m_microAmp, m_microAmpV, 0.0f, 14.0f, 0.78f, dt);
            SpringStep(m_microTilt, m_microTiltV, 0.0f, 14.0f, 0.78f, dt);
            if (fabsf(m_microAmp) < 0.002f && fabsf(m_microTilt) < 0.002f &&
                fabsf(m_microAmpV) < 0.02f && fabsf(m_microTiltV) < 0.02f) {
                m_microAmp = m_microAmpV = m_microTilt = m_microTiltV = 0.0f;
                m_forceRaster = true;
            } else {
                funScale *= 1.0f + m_microAmp;
                funAngle += m_microTilt;
                funAnimating = true;
            }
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
                // NaN-safe spring back upright with a jelly wobble.
                static const float kDizzyW0 = sqrtf(90.0f);
                SpringStep(m_dizzyA, m_dizzyW, 0.0f, kDizzyW0, 0.35f, dt, 60.0f);
                if (fabsf(m_dizzyA) < 0.002f && fabsf(m_dizzyW) < 0.05f) m_dizzyA = m_dizzyW = 0.0f;
            }
            m_dizzyA = WrapPi(m_dizzyA);
            m_dizzyPhase += dt * 11.0f;
            if (!std::isfinite(m_dizzyPhase) || m_dizzyPhase > 2.0f * kPi || m_dizzyPhase < 0.0f) {
                m_dizzyPhase = std::isfinite(m_dizzyPhase) ? fmodf(m_dizzyPhase, 2.0f * kPi) : 0.0f;
                if (m_dizzyPhase < 0.0f) m_dizzyPhase += 2.0f * kPi;
            }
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
                    if (m_S.chargeAura) {
                        m_chargeBurstLvl = lvl;
                        m_chargeBurstT = 0.001f;
                    }
                    m_charge = m_chargeV = 0.0f;
                }
                m_chargeHeld = 0.0f;
                m_chargeMoteT = 0.0f;
                m_chargeCancelled = false;
            } else if (!btn && (m_charge > 0.0f || m_chargeV != 0.0f)) {
                SpringStep(m_charge, m_chargeV, 0.0f, 16.0f, 0.72f, dt);
                if (m_charge < 0.003f && fabsf(m_chargeV) < 0.03f) {
                    m_charge = m_chargeV = 0.0f;
                }
            }
            if (m_charge > 0.001f) {
                const float puff = Window(m_chargeHeld, 0.14f, 0.34f, 0.10f) * 0.045f;
                const float pulse = 0.018f * m_charge * sinf(m_chargePhase * 0.24f);
                const float tremor = Smooth01((m_charge - 0.10f) / 0.55f);
                const float shiv = (sinf(m_chargePhase) * 0.72f + cosf(m_chargePhase * 1.79f) * 0.28f) * tremor;
                funScale *= 1.0f + puff - 0.25f * m_charge + pulse + 0.022f * shiv;
                chargeSquash = 0.15f * m_charge + 0.025f * (sinf(m_chargePhase * 1.37f) * tremor);
                funAngle += (sinf(m_chargePhase * 0.83f) * 0.7f + cosf(m_chargePhase * 1.41f) * 0.3f) * 0.088f * tremor;
                funAnimating = true;

                // Smooth analytical glowing aura ring around cursor while charging (cyan -> gold -> coral).
                if (m_S.chargeAura && m_charge > 0.02f) {
                    const float ds = m_dpiScale;
                    const float baseR = ClampF(img->radius * 0.92f + 6.0f * ds, 18.0f * ds, 46.0f * ds);
                    ExtraArc guide;
                    guide.wx = pos.x; guide.wy = pos.y;
                    guide.r = baseR; guide.thick = 1.5f * ds;
                    guide.alpha = 0.20f * Smooth01(m_charge / 0.15f);
                    guide.cr = 220; guide.cg = 232; guide.cb = 255;
                    PushArc(guide);

                    const float cT = Smooth01(m_charge);
                    uint8_t ar, ag, ab;
                    if (cT < 0.5f) {
                        const float k = cT * 2.0f;
                        ar = (uint8_t)LerpF(92.0f, 255.0f, k);
                        ag = (uint8_t)LerpF(200.0f, 212.0f, k);
                        ab = (uint8_t)LerpF(255.0f, 64.0f, k);
                    } else {
                        const float k = (cT - 0.5f) * 2.0f;
                        ar = 255;
                        ag = (uint8_t)LerpF(212.0f, 118.0f, k);
                        ab = (uint8_t)LerpF(64.0f, 146.0f, k);
                    }
                    const float peakPulse = (m_charge > 0.85f) ? (1.0f + 0.12f * sinf(m_chargePhase * 0.45f)) : 1.0f;
                    ExtraArc prog;
                    prog.wx = pos.x; prog.wy = pos.y;
                    prog.r = baseR * peakPulse;
                    prog.a0 = -0.5f * kPi;
                    prog.sweep = 2.0f * kPi * cT;
                    prog.thick = (2.1f + 1.1f * m_charge) * ds;
                    prog.glowW = (3.4f + 2.8f * m_charge) * ds;
                    prog.alpha = 0.92f;
                    prog.cr = ar; prog.cg = ag; prog.cb = ab;
                    PushArc(prog);

                    if (m_charge > 0.18f) {
                        m_chargeMoteT += dt;
                        if (m_chargeMoteT >= 0.11f) {
                            m_chargeMoteT = 0.0f;
                            const float ma = Rand01() * 2.0f * kPi;
                            const Vec2 dir = DirOf(ma);
                            EmitParticle(pos + dir * (baseR * 1.45f), dir * (-78.0f), 8, 2.2f, 0.24f,
                                         ar, ag, ab, 0.0f, 0.0f, 1.0f, 0.0f, SPK_SOFT_GLOW | SPK_NO_BLOOP);
                        }
                    }
                }
            }
            if (m_chargeBurstT > 0.0f) {
                m_chargeBurstT += dt;
                if (m_chargeBurstT >= 0.34f) {
                    m_chargeBurstT = 0.0f;
                } else if (m_S.chargeAura) {
                    const float ds = m_dpiScale;
                    const float baseR = ClampF(img->radius * 0.92f + 6.0f * ds, 18.0f * ds, 46.0f * ds);
                    const float u = ClampF(m_chargeBurstT / 0.34f, 0.0f, 1.0f);
                    ExtraArc sw;
                    sw.wx = pos.x; sw.wy = pos.y;
                    sw.r = LerpF(0.95f, 2.20f, EaseOutCubic(u)) * baseR;
                    sw.thick = (2.4f + 1.2f * m_chargeBurstLvl) * ds * (1.0f - 0.5f * u);
                    sw.glowW = 4.2f * ds;
                    sw.alpha = (1.0f - Smooth01(u)) * 0.88f;
                    sw.cr = 255; sw.cg = 216; sw.cb = 128;
                    PushArc(sw);
                    funAnimating = true;
                }
            }
        } else if (m_chargePressed || m_charge > 0.0f || m_chargeV != 0.0f || m_chargeHeld > 0.0f || m_chargeBurstT > 0.0f) {
            m_chargePressed = false;
            m_chargeCancelled = false;
            m_charge = m_chargeV = 0.0f;
            m_chargeHeld = 0.0f;
            m_chargeMoteT = 0.0f;
            m_chargeBurstT = 0.0f;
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
        } else if (kind == CursorKind::Wait) {
            m_waitPhase += dt * (m_S.busyCursorSpin ? 5.2f : 2.2f);
            if (!std::isfinite(m_waitPhase) || m_waitPhase > 2.0f * kPi || m_waitPhase < 0.0f) {
                m_waitPhase = std::isfinite(m_waitPhase) ? fmodf(m_waitPhase, 2.0f * kPi) : 0.0f;
                if (m_waitPhase < 0.0f) m_waitPhase += 2.0f * kPi;
            }
            if (m_S.busyCursorSpin) {
                specUniformScale += 0.06f * sinf(m_waitPhase) * live;
            } else if (pV2) {
                specUniformScale += 0.035f * sinf(m_waitPhase) * live;
            }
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
    static const float bumpW0 = sqrtf(kBumpStiffness);
    static const float clickW0 = sqrtf(kClickStiffness);
    static const float wallW0 = sqrtf(kWallStiffness);
    static const float shakeW0 = sqrtf(kShakeStiffness);
    const float popK = kPopStiffness * swSpd * swSpd;
    const float morphK = kMorphStiffness * swSpd * swSpd;
    const float popW0 = sqrtf(popK);
    const float morphW0 = sqrtf(morphK);
    static const int kEdgeDirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    const float shakeTargetS = m_shakeOn ? (shakeMaxFit - 1.0f) : 0.0f;
    const float shakeCeil = shakeMaxFit - 1.0f + 0.35f;
    const float shakeZeta = m_shakeOn ? 0.42f : 0.70f;  // springy swell, calmer return

    const bool physIdle = (m_theta == 0.0f && m_omega == 0.0f && aTot.x == 0.0f && aTot.y == 0.0f &&
                           m_velF.x == 0.0f && m_velF.y == 0.0f && m_clickX == 0.0f && m_clickV == 0.0f &&
                           m_wallX == 0.0f && m_wallV == 0.0f && m_bumpPos.x == 0.0f && m_bumpPos.y == 0.0f &&
                           m_bumpVel.x == 0.0f && m_bumpVel.y == 0.0f && m_popX == 0.0f && m_popV == 0.0f &&
                           m_morphX == 0.0f && m_morphV == 0.0f && m_shakeS == 0.0f && m_shakeV == 0.0f && !m_shakeOn);
    if (physIdle) {
        m_accum = 0.0f;
    } else while (m_accum >= kFixedStep && steps < 64) {
        const float h = kFixedStep;
        const float c = cosf(m_theta), s = sinf(m_theta);
        const Vec2 r = {r0.x * c - r0.y * s, r0.x * s + r0.y * c};

        const float tqAccel = -(r.x * aTot.y - r.y * aTot.x) / L2;
        const float tqDrag = -(r.x * m_velF.y - r.y * m_velF.x) / L2;
        const float restoring = wrapAngle ? (-w0sq * s) : (-w0sq * m_theta);
        const float alpha = (torqueGain * tqAccel + dragGain * tqDrag) / I +
                            restoring - 2.0f * zeta * w0 * m_omega;

        m_omega = ClampF(m_omega + alpha * h, -60.0f, 60.0f);
        m_theta += m_omega * h;
        if (!std::isfinite(m_theta)) { m_theta = 0.0f; m_omega = 0.0f; }

        if (wrapAngle) {
            m_theta = WrapPi(m_theta);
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

        const float ca = -kClickStiffness * m_clickX - 2.0f * 0.22f * clickW0 * m_clickV;
        m_clickV = ClampF(m_clickV + ca * h, -30.0f, 30.0f);
        m_clickX = ClampF(m_clickX + m_clickV * h, -0.8f, 0.8f);

        const float wa = -kWallStiffness * m_wallX - 2.0f * 0.22f * wallW0 * m_wallV;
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
    const float sp = (sa == 1.0f) ? 1.0f : (1.0f / sqrtf(sa));
    const float cc = ClampF(m_clickX, -0.45f, 0.55f);
    const float wx = ClampF(m_wallX, -0.35f, 0.48f);
    const float pressScale = 1.0f - 0.07f * m_press * pressGain;
    const float uScale = ClampF(specUniformScale + m_popX, 0.50f, 1.95f) * pressScale * (1.0f + m_shakeS) * funScale;
    const float morphAlong = ClampF(1.0f + m_morphX, 0.50f, 2.15f);
    const float morphPerp = (morphAlong == 1.0f) ? 1.0f : (1.0f / powf(morphAlong, 0.58f));
    const float specAlong = ClampF(1.0f + m_specStretch, 0.75f, 1.65f);
    const float specPerp = (specAlong == 1.0f) ? 1.0f : (1.0f / sqrtf(specAlong));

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
        if (m_aOff.y < -4.0f * m_dpiScale) {
            liftT = MaxF(liftT, Smooth01((-m_aOff.y - 4.0f * m_dpiScale) / (40.0f * m_dpiScale)) * 0.90f);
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

    ULONGLONG autoIdleMs = 0;
    if (m_S.autoHide) {
        autoIdleMs = nowMs - m_userActiveMs;
        if (autoIdleMs > m_S.autoHideMs) {
            const float u = ClampF((float)(autoIdleMs - m_S.autoHideMs) / (float)kAutoHideFadeMs, 0.0f, 1.0f);
            alpha = (BYTE)ClampI((int)((float)alpha * (1.0f - u) + 0.5f), 0, 255);
        }
    }

    const bool waitSpinPulse = (special && m_S.busyCursorSpin && kind == CursorKind::Wait && live > 0.01f);
    const bool waitCalmPulse = (special && pV2 && !m_S.busyCursorSpin && kind == CursorKind::Wait && live > 0.01f);
    const bool extrasAlive = (m_extraArcN > 0 || m_extraSegN > 0 || m_extraOrbN > 0);
    const bool extrasNeedsUpdate = extrasAlive || m_hadExtras;
    m_hadExtras = extrasAlive;
    const bool blurNeedsUpdate = blurActive || m_wasBlurred;
    const bool sparkNeedsUpdate = sparkAlive || m_hadSparkles;
    m_hadSparkles = sparkAlive;
    const bool specScaleActive = (fabsf(specUniformScale - 1.0f) > 0.001f) && !waitCalmPulse;
    const bool movingOther = m_theta != 0.0f || m_omega != 0.0f || m_clickX != 0.0f || m_clickV != 0.0f ||
                        m_wallX != 0.0f || m_wallV != 0.0f || stretchE > 0.0005f ||
                        m_bumpPos.x != 0.0f || m_bumpPos.y != 0.0f || m_bumpVel.x != 0.0f ||
                        m_bumpVel.y != 0.0f || m_popX != 0.0f || m_popV != 0.0f ||
                        m_morphX != 0.0f || m_morphV != 0.0f ||
                        m_specStretch != 0.0f || m_specStretchV != 0.0f ||
                        (m_holdBlend != 0.0f && m_holdBlend != 1.0f) || m_holdBlendV != 0.0f ||
                        m_shakeAmp != 0.0f ||
                        specScaleActive || waitSpinPulse || blurNeedsUpdate ||
                        (m_press != 0.0f && m_press != 1.0f) || m_pressV != 0.0f ||
                        m_shakeOn || m_shakeS != 0.0f || m_shakeV != 0.0f || fadeActive || m_appearing ||
                        funAnimating || sparkNeedsUpdate || extrasNeedsUpdate || shSettling;
    const bool slowTickAnim = napAnimating || waitCalmPulse;
    const bool moving = movingOther || slowTickAnim;

    // ---- canvas size with 64px-bucket hysteresis (kills DIB thrash; DPI-scaled creature/sparkle/extra reach) ----
    const int shadowPad = m_S.floatingShadow
                              ? MaxI((int)ceilf(MaxF(fabsf(m_shOff.x), fabsf(m_shOff.y)) + m_shSigma * 2.5f + 4.0f),
                                     (int)ceilf(20.0f * m_dpiScale))
                              : 0;
    const bool bigEnv = m_shakeOn || fabsf(m_shakeS) > 0.01f || fabsf(m_shakeV) > 0.1f;
    const float envMul = bigEnv ? MaxF(2.2f, shakeMaxFit * 1.25f + 0.3f) : 2.2f;
    int needHalf = (int)ceilf(imgRadius * envMul) + (int)ceilf(38.0f * m_dpiScale) + blurPad + switchPad + shadowPad;
    {
        float reach = 0.0f;
        const float fvx = (float)vix, fvy = (float)viy;
        auto addReach = [&](float wx, float wy, float pad) {
            const float dx = wx - fvx, dy = wy - fvy;
            if (fabsf(dx) + fabsf(dy) + pad > reach) {
                reach = fmaxf(reach, sqrtf(dx * dx + dy * dy) + pad);
            }
        };
        if (m_crOn) addReach(m_crW.x, m_crW.y, 32.0f * m_dpiScale);
        for (int k = 0; k < kMaxSparkles; ++k) {
            if (m_spark[k].life > 0.0f) {
                addReach(m_spark[k].x, m_spark[k].y, m_spark[k].size * 1.8f + 4.0f * m_dpiScale);
            }
        }
        for (int i = 0; i < m_extraArcN; ++i) {
            const ExtraArc& a = m_extraArcs[i];
            addReach(a.wx, a.wy, a.r + a.thick + a.glowW + 4.0f);
        }
        for (int i = 0; i < m_extraSegN; ++i) {
            const ExtraSeg& sg = m_extraSegs[i];
            const float pad = fabsf(sg.sag) + sg.thick + 4.0f;
            addReach(sg.x0, sg.y0, pad);
            addReach(sg.x1, sg.y1, pad);
        }
        for (int i = 0; i < m_extraOrbN; ++i) {
            const ExtraOrb& o = m_extraOrbs[i];
            const float orbPad = (o.style == 1) ? (o.r * 1.9f) : MaxF(o.r, o.glowR);
            addReach(o.wx, o.wy, orbPad + 4.0f);
        }
        needHalf = MaxI(needHalf, (int)ceilf(reach));
    }
    const int bucketHalf = ClampI(((needHalf + 63) / 64) * 64, 128, 512);
    int half = bucketHalf;
    if (m_canvasHalf >= 128) {
        if (bucketHalf > m_canvasHalf) {
            half = bucketHalf;
            m_canvasShrinkMs = nowMs;
        } else if (bucketHalf <= m_canvasHalf - 64) {
            if (m_canvasShrinkMs == 0) m_canvasShrinkMs = nowMs;
            if (nowMs - m_canvasShrinkMs > 2500) {
                half = bucketHalf;
                m_canvasShrinkMs = nowMs;
            } else {
                half = m_canvasHalf;
            }
        } else {
            half = m_canvasHalf;
            m_canvasShrinkMs = nowMs;
        }
    } else {
        m_canvasShrinkMs = nowMs;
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
        const float antSy = 1.0f + m_aStr;
        const float antMy = 1.0f + m_aMotionStr;
        const Mat2 S_ant = Mul(AxisScale({0.0f, 1.0f}, antSy, antSy == 1.0f ? 1.0f : (1.0f / sqrtf(antSy))),
                               AxisScale(m_aDir, antMy, antMy == 1.0f ? 1.0f : (1.0f / sqrtf(antMy))));
        const Mat2 S_chg = AxisScale(d0, 1.0f - chargeSquash, 1.0f + 0.55f * chargeSquash);
        const Mat2 A = Mul(Ww, Mul(S_ant, Mul(Wv, Mul(R, Mul(C, Mul(S_spec, Mul(S_morph, Mul(S_pop, S_chg))))))));
        m_tailDir = d0;
        m_tailLen = MaxF(len0 * 1.8f, 16.0f);

        size_t visiblePx = Rasterize(*img, img->frames[frameIdx], A, visualOffset,
                                     blurVec, blurDTheta, blurCurvAng, blurActive);
        if (blurActive) m_lastBlurMs = nowMs;
        if (fadeActive && m_fadeImg && visiblePx >= 2) {
            const float tailKeep = m_tailAmp;
            m_tailAmp = 0.0f;
            BlendFade(*m_fadeImg, m_fadeImg->frames[m_fadeFrame], A, visualOffset, fadeT);
            m_tailAmp = tailKeep;
            m_lastFadeMs = nowMs;
        }
        if (visiblePx < 2) {
            ResetDynamics();
            blurActive = false;
            visiblePx = Rasterize(*img, img->frames[frameIdx], {1.0f, 0.0f, 0.0f, 1.0f}, Vec2(),
                                  Vec2(), 0.0f, 0.0f, false);
        }
        if (m_S.floatingShadow && visiblePx >= 2) {
            ApplyFloatingShadow();
            m_lastShadowMs = nowMs;
        }
        const float maxOff = ClampF(48.0f * m_dpiScale, 48.0f, 160.0f);
        const Vec2 effOffset = {ClampF(visualOffset.x, -maxOff, maxOff), ClampF(visualOffset.y, -maxOff, maxOff)};
        const Vec2 tipWorld = {(float)vix + effOffset.x, (float)viy + effOffset.y};
        for (int i = 0; i < m_extraSegN; ++i) {
            if (m_extraSegs[i].pinTip) {
                m_extraSegs[i].x0 = tipWorld.x;
                m_extraSegs[i].y0 = tipWorld.y;
            }
        }
        DrawCanvasExtras(vix, viy);
        bool emittedTrail = false;
        if (m_fxTip && visiblePx >= 2) {
            // Act 26 wand dust emitted from exact rendered cursor tip!
            const bool isHeart = (m_fxTipKind == 1);
            const uint8_t cr = isHeart ? 255 : 128;
            const uint8_t cg = isHeart ? 132 : 228;
            const uint8_t cb = isHeart ? 178 : 255;
            const float u = ClampF((m_actT - 0.45f) / 3.40f, 0.0f, 1.0f);
            const int shp = (Rand01() < 0.55f) ? 8 : 1;
            EmitParticle(tipWorld, Vec2{(Rand01() - 0.5f) * 14.0f, (Rand01() - 0.5f) * 14.0f}, shp,
                         shp == 8 ? 3.2f : 3.6f, 2.4f - 0.8f * u, cr, cg, cb,
                         shp == 1 ? 3.0f : 0.0f, -4.0f, 4.0f, 4.0f, SPK_INSTANT | (shp == 8 ? SPK_SOFT_GLOW : 0u));
            emittedTrail = true;
            m_hadSparkles = true;
        }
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
            if (m_fxTail & 1) {  // bit 0: rocket countdown sputter
                EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 3.0f * m_dpiScale),
                             tailDirScr * (45.0f + Rand01() * 30.0f) + tailPerp * ((Rand01() - 0.5f) * 26.0f), 0,
                             1.9f + Rand01() * 1.3f, 0.38f + Rand01() * 0.16f, 255, 224, 180, 0.0f, -20.0f, 2.6f, 8.0f,
                             SPK_INSTANT);
            }
            if (m_fxTail & 2) {  // bit 1: rocket flight exhaust flame
                const bool hot = Rand01() < 0.55f;
                EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 2.5f * m_dpiScale),
                             tailDirScr * (65.0f + Rand01() * 55.0f) + tailPerp * ((Rand01() - 0.5f) * 24.0f), 0,
                             2.0f + Rand01() * 1.5f, 0.26f + Rand01() * 0.12f, 255, hot ? 186 : 120, hot ? 64 : 60,
                             0.0f, -15.0f, 2.8f, 0.0f, SPK_INSTANT);
            }
            if (m_fxTail & 4) {  // bit 2: chase pounce dust burst
                for (int i = 0; i < 4; ++i) {
                    EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 5.0f * m_dpiScale),
                                 tailDirScr * (35.0f + Rand01() * 50.0f) + tailPerp * ((Rand01() - 0.5f) * 60.0f), 0,
                                 2.2f + Rand01() * 1.5f, 0.40f + Rand01() * 0.20f, 200, 206, 220, 0.0f, 18.0f, 3.0f,
                                 0.0f, SPK_INSTANT);
                }
            }
            if (m_fxTail & 8) {  // bit 3: chase / boomerang speed streaks
                EmitParticle(tailWorld + tailDirScr * (2.0f * m_dpiScale) +
                                 tailPerp * ((Rand01() - 0.5f) * 4.0f * m_dpiScale),
                             tailDirScr * (42.0f + Rand01() * 28.0f), 2, 3.2f, 0.20f + Rand01() * 0.08f, 120, 170, 255,
                             0.0f, 0.0f, 1.5f, 0.0f, SPK_INSTANT);
            }
            if (m_fxTail & 16) {  // bit 4: tail-chase dizzy puff (Act 17)
                EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 3.0f * m_dpiScale),
                             tailDirScr * (28.0f + Rand01() * 18.0f), 0, 2.0f, 0.36f, 220, 228, 245,
                             0.0f, -10.0f, 2.2f, 6.0f, SPK_INSTANT);
            }
            if (m_fxTail & 32) {  // bit 5: firework fuse sizzle (Act 25)
                for (int i = 0; i < 2; ++i) {
                    const uint8_t* wc = kPalWarmGlow[(int)(Rand01() * 3.0f) % 3];
                    EmitParticle(tailWorld + tailPerp * ((Rand01() - 0.5f) * 2.5f * m_dpiScale),
                                 tailDirScr * (55.0f + Rand01() * 35.0f) + tailPerp * ((Rand01() - 0.5f) * 40.0f),
                                 8, 2.8f, 0.28f, wc[0], wc[1], wc[2], 0.0f, 60.0f, 2.2f, 0.0f,
                                 SPK_INSTANT | SPK_NO_BLOOP | SPK_SOFT_GLOW);
                }
            }
            if (m_fxTail & 64) {  // bit 6: royal/proud tail glitter (Acts 22, 23)
                const uint8_t* pc = kPalPastel[(int)(Rand01() * 5.0f) % 5];
                const int shp = (Rand01() < 0.5f) ? 1 : 8;
                EmitParticle(tailWorld, tailDirScr * 26.0f + tailPerp * ((Rand01() - 0.5f) * 24.0f),
                             shp, 2.6f, 0.55f, pc[0], pc[1], pc[2], 4.0f, 18.0f, 1.8f, 6.0f,
                             SPK_INSTANT | (shp == 8 ? SPK_SOFT_GLOW : 0u));
            }
            if (m_fxTail & 128) {  // bit 7: bungee / boomerang whoosh ring (Acts 21, 24)
                EmitParticle(tailWorld, tailDirScr * 18.0f, 3, 2.4f, 0.28f, 180, 218, 255,
                             0.0f, 0.0f, 2.0f, 0.0f, SPK_INSTANT | SPK_NO_BLOOP);
            }
            emittedTrail = true;
            m_hadSparkles = true;
        }
        m_fxTail = 0;
        m_fxTip = false;
        DrawCreature(vix, viy);
        if (sparkAlive || emittedTrail) DrawSparkles(vix, viy);
        m_wasBlurred = blurActive;
        m_lastVisiblePx = visiblePx;
        m_forceRaster = false;
    }
    m_fxTail = 0;
    m_fxTip = false;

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

    // Low-power idle: nothing moving/animating/pending -> sleep until input wakes us (or idle poll).
    // Static animated .ani cursors sleep cleanly until their next 50ms frame instead of spinning DwmFlush().
    const bool idleBase = m_S.idleSaver && m_visible && !movingOther && !posChanged && !pending &&
                          !m_appearing && !fadeActive && alpha == 255 &&
                          !m_occluded && m_graceStartMs == 0 && m_cooldownUntilMs == 0 &&
                          nowMs - m_lastMoveMs >= kIdleAfterMs;
    if (idleBase && img->frames.size() > 1) {
        m_idleHint = true;
        const int elapsedInFrame = (int)((nowMs - m_aniStart) % kAniFrameMs);
        m_idleTimeoutMs = (DWORD)ClampI((int)kAniFrameMs - elapsedInFrame, 4, (int)kAniFrameMs);
    } else {
        m_idleHint = idleBase && !frameChanged && img->frames.size() <= 1;
        if (slowTickAnim) {
            m_idleTimeoutMs = kNapTickMs;
        } else if (m_idleHint && nowMs - m_lastMoveMs > kIdleLongAfterMs) {
            m_idleTimeoutMs = kIdleLongWaitMs;
        }
    }
    if (m_S.autoHide && autoIdleMs < m_S.autoHideMs) {
        const ULONGLONG left = m_S.autoHideMs - autoIdleMs;
        if (left < m_idleTimeoutMs) m_idleTimeoutMs = MaxI(4, (int)left);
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
    ClearSizedCursors();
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

    g_inputHwnd.store(inHwnd);
    SyncKeyboardRawInput(inHwnd, false);

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // creates this thread's message queue
    if (g_inputReady) SetEvent(g_inputReady);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_inputHwnd.store(nullptr);
    g_wantKeys.store(false);
    SyncKeyboardRawInput(inHwnd, false);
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
        g_wantKeys.store(s.hideWhileTyping);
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
    g_wantKeys.store(s.hideWhileTyping);
    if (HWND in = g_inputHwnd.load()) PostMessageW(in, WM_APP_KEYS, 0, 0);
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
    ApplyCaptureExclusion(w, Wh_GetIntSetting(L"visibility.excludeFromCapture") != 0);
    ExcludeFromPeek(w);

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
            } else if (m.message == WM_APP_AFFINITY && !m.hwnd) {
                ApplyCaptureExclusion(w, Wh_GetIntSetting(L"visibility.excludeFromCapture") != 0);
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
        g_osBuild = OsBuildNumber();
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
    if (g_isExplorer) {
        if (g_bandThread) PostThreadMessageW(g_bandThreadId, WM_APP_AFFINITY, 0, 0);
        return;
    }

    if (g_isToolModProcessLauncher) {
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
