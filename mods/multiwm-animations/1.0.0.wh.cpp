// ==WindhawkMod==
// @id              multiwm-animations
// @name            MultiWM Animations
// @description     Hyprland-style animations for opening, closing, minimizing and moving windows. MultiWM not required.
// @version         1.0.0
// @author          meteoni
// @github          https://github.com/Meteoni
// @include         *
// @exclude         ShellExperienceHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchHost.exe
// @exclude         SearchApp.exe
// @exclude         LockApp.exe
// @exclude         TextInputHost.exe
// @exclude         Widgets.exe
// @exclude         WidgetBoard.exe
// @exclude         SystemSettings.exe
// @exclude         PhoneExperienceHost.exe
// @exclude         GameBarPresenceWriter.exe
// @exclude         RuntimeBroker.exe
// @exclude         dllhost.exe
// @exclude         sihost.exe
// @exclude         taskhostw.exe
// @exclude         ctfmon.exe
// @exclude         CredentialUIBroker.exe
// @exclude         backgroundTaskHost.exe
// @exclude         SecurityHealthSystray.exe
// @exclude         msedgewebview2.exe
// @exclude         dwm.exe
// @compilerOptions -lcomctl32 -ldwmapi -luser32 -limm32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MultiWM Animations

Animates windows when they open, close, minimize, restore and move, in the style
of the Linux compositors Hyprland and niri.

![MultiWM without animations on the left, with them on the right](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/MultiWM/MultiWM-Animations.gif)

*Left: MultiWM and its companion. Right: with this mod added, in the Hyprland style.*

Works on its own. With [MultiWM](https://windhawk.net/mods/multiwm), tiles glide
together and new windows animate straight into their tile.

An animation that is interrupted continues from where it is: closing a window
that is still opening doesn't make it jump.

Windows 11 only.

## Styles

- **Hyprland**: windows grow and shrink slightly, with a springy motion.
- **niri**: windows grow from half their size, quickly and without a bounce.
- **Custom**: your own sizes, curves and durations.

## Tiling

When another app moves or resizes a window, it glides to its new place. This
works best with [MultiWM](https://windhawk.net/mods/multiwm): the tiles move
together, and a new window animates straight into its tile.

Other window animation mods focus on single windows opening, closing or
minimizing. This one is built for window managers, where several windows move at
once.

## Notes

- If another mod changes the corner radius of your windows, set **Window corner
  radius** to the same value.
- Turn off the open and close animations of other window animation mods.
- Windows have no shadow while they animate.
- Nothing animates over Remote Desktop, or while **Animation effects** is off in
  Windows' accessibility settings.
- Apps that Titlebar For Everyone runs in don't animate: it changes a window this
  mod needs. After turning it off there, restart those apps.
- Moves aren't animated when an app moves another app's window without waiting
  for it (`SWP_ASYNCWINDOWPOS`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preset: hyprland
  $name: Style
  $options:
  - hyprland: Hyprland
  - niri: niri
  - custom: Custom (set below)
- openAnimation: true
  $name: Animate opening
- closeAnimation: true
  $name: Animate closing
- minimizeRestore: true
  $name: Animate minimizing and restoring
  $description: Uses the close and open animations, which must be on too.
- minimizeStyle: inPlace
  $name: Minimize style
  $options:
  - inPlace: In place
  - taskbar: Into the taskbar
- windowMoves: true
  $name: Animate moves
  $description: When another app, such as a tiling window manager, moves or resizes a window.
- hideAsClose: true
  $name: Animate closing to the tray
  $description: Play the close animation when an app hides its window.
- animateDialogs: false
  $name: Animate dialogs
- maxWait: 5000
  $name: Longest wait for an app (ms)
  $description: >-
    A new window animates once the app has drawn it, or after this time, 8000
    at most. 0 animates right away.
- cornerRadius: 8
  $name: Window corner radius
  $description: The Windows 11 default is 8.
- custom:
  - openScale: 87
    $name: Open size (%)
    $description: The size a window opens from.
  - openCurve: spring
    $name: Open curve
    $options:
    - spring: Spring (Hyprland)
    - niriSpring: Spring without a bounce (niri)
    - easeOutQuint: Ease out (quint)
    - easeOutExpo: Ease out (expo)
    - easeOutCubic: Ease out (cubic)
    - easeOutQuad: Ease out (quad)
    - almostLinear: Almost linear
    - linear: Linear
  - openDuration: 410
    $name: Open duration (ms)
  - fadeInDuration: 173
    $name: Fade in (ms)
    $description: 0 fades with the motion.
  - closeScale: 87
    $name: Close size (%)
    $description: The size a window closes to.
  - closeCurve: linear
    $name: Close curve
    $options:
    - spring: Spring (Hyprland)
    - niriSpring: Spring without a bounce (niri)
    - easeOutQuint: Ease out (quint)
    - easeOutExpo: Ease out (expo)
    - easeOutCubic: Ease out (cubic)
    - easeOutQuad: Ease out (quad)
    - almostLinear: Almost linear
    - linear: Linear
  - closeDuration: 149
    $name: Close duration (ms)
  - fadeOutDuration: 146
    $name: Fade out (ms)
    $description: 0 fades with the motion.
  - moveCurve: spring
    $name: Move curve
    $options:
    - spring: Spring (Hyprland)
    - niriSpring: Spring without a bounce (niri)
    - easeOutQuint: Ease out (quint)
    - easeOutExpo: Ease out (expo)
    - easeOutCubic: Ease out (cubic)
    - easeOutQuad: Ease out (quad)
    - almostLinear: Almost linear
    - linear: Linear
  - moveDuration: 479
    $name: Move duration (ms)
  $name: Custom style
  $description: Used when Style is Custom. Springs ignore the durations.
*/
// ==/WindhawkModSettings==

// WHAM@5 begin 1: src/shared/animation_protocol.h
// How MultiWM and MultiWM Animations work together. Both mods compile this file.
#ifndef MULTIWM_SHARED_ANIMATION_PROTOCOL_H
#define MULTIWM_SHARED_ANIMATION_PROTOCOL_H

#include <windows.h>

namespace AnimationProtocol {

// On a window the animations cloak while it opens, restores or moves: for layout
// it is already shown, so MultiWM tiles it at once and the animation, which
// follows the window's frame, ends in its tile. The value is GetTickCount() when
// the mark was set, never 0. An older mark is ignored, in case it outlived its
// animation, so no animation may wait longer than this for an app.
inline constexpr wchar_t kCloakProperty[] = L"MultiWM.AnimationCloak";
inline constexpr DWORD kCloakMaxAgeMs = 10000;

// The animations' message-only window, one in each process they run in, and the
// message that asks it to get `wParam`, a window of that process, ready to move.
// Covering a window takes a frame or so; asked for a whole layout first, all
// apps do that at the same time. Only a hint: a window that then doesn't move is
// given back within a moment.
inline constexpr wchar_t kAnimatorClass[] = L"WhCompositorWindowAnimationsAnimator";
inline constexpr UINT kPrepareMoveMsg = WM_APP + 2;

}  // namespace AnimationProtocol

#endif  // MULTIWM_SHARED_ANIMATION_PROTOCOL_H
// WHAM@5 end 1

// WHAM@5 begin 2: src/animations/common.h
// WHAM@5 transform 4: guard-open
#ifndef WHAM_ONCE_CBAC54EBDA1336CE03DB5CC1
#define WHAM_ONCE_CBAC54EBDA1336CE03DB5CC1
// WHAM@5 end-transform 4
// WHAM@5 transform 3: pragma-once
// WHAM@5 end-transform 3

#include <windhawk_utils.h>
#include <windows.h>
#include <dwmapi.h>
#include <imm.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <utility>
#include <vector>

#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWM_CLOAKED_APP
#define DWM_CLOAKED_APP 0x1
#endif
#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

// One direction of the animation: the window grows from (or shrinks to)
// `scale` of its size around its centre while it fades in (or out).
struct Motion {
  double scale = 0.87;
  int curve = 0;    // see Curve
  int ms = 410;     // a curve's duration; for the spring, its settling time
  int fadeMs = 0;   // the fade's own duration; 0 fades with the motion (niri)
};

struct Settings {
  bool open = true;
  bool close = true;
  bool minimizeRestore = true;
  bool viaTaskbar = false;  // minimize into the taskbar and restore out of it
  bool hideAsClose = true;
  bool dialogs = false;
  bool moves = true;  // moves and resizes made from another process
  Motion in;   // open and restore
  Motion out;  // close, hide and minimize
  Motion move; // scale and fade unused
  int maxWaitMs = 5000;
  int cornerRadius = 8;
};

// How long a closing window's image takes to fade away completely.
static int FadeOutMs(const Settings& s) {
  return s.out.fadeMs > 0 ? s.out.fadeMs : s.out.ms;
}

static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static Settings g_settings;
// Read by the hooks on every call, so it is kept outside the lock.
static std::atomic<bool> g_anyEnabled{true};

static int ClampInt(int v, int lo, int hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

// Animation effects can be turned off in Windows' accessibility settings. A
// remote session would have to send every frame.
static bool WindowsWantsAnimations() {
  BOOL effects = TRUE;
  SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &effects, 0);
  return effects && !GetSystemMetrics(SM_REMOTESESSION);
}

static Settings GetSettings() {
  AcquireSRWLockShared(&g_settingsLock);
  Settings s = g_settings;
  ReleaseSRWLockShared(&g_settingsLock);
  if (!WindowsWantsAnimations()) s.open = s.close = s.moves = false;
  return s;
}

// ---------------------------------------------------------------------------
// Globals shared by the hooks and the animation thread
// ---------------------------------------------------------------------------

static HINSTANCE g_module = nullptr;
static std::atomic<bool> g_unloading{false};

// Set on the animation thread for its whole life, and around the calls a hook
// makes itself, so that those pass straight through.
static thread_local bool t_bypass = false;

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
static DwmSetWindowAttribute_t g_origDwmSetWindowAttribute = DwmSetWindowAttribute;

// The mod's own DWM calls always go to the original, never through its hook.
static bool SetCloak(HWND hwnd, bool cloak) {
  BOOL v = cloak ? TRUE : FALSE;
  return SUCCEEDED(g_origDwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &v, sizeof(v)));
}

static void SetTransitionsDisabled(HWND hwnd, bool disabled) {
  BOOL v = disabled ? TRUE : FALSE;
  g_origDwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &v, sizeof(v));
}

// Tells window managers that the cloak on an opening, restoring or moving
// window is only this animation's, so they lay the window out as shown rather than
// waiting for it to appear (AnimationProtocol::kCloakProperty).
static void MarkAnimationCloak(HWND hwnd) {
  const DWORD now = GetTickCount();
  SetPropW(hwnd, AnimationProtocol::kCloakProperty, (HANDLE)(ULONG_PTR)(now ? now : 1));
}

static void ClearAnimationCloak(HWND hwnd) {
  RemovePropW(hwnd, AnimationProtocol::kCloakProperty);
}

static DWORD GetCloakedFlags(HWND hwnd) {
  DWORD v = 0;
  if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &v, sizeof(v)))) return 0;
  return v;
}

// ---------------------------------------------------------------------------
// Time
// ---------------------------------------------------------------------------

static long long g_qpcFreq = 1;

static long long QpcNow() {
  LARGE_INTEGER li;
  QueryPerformanceCounter(&li);
  return li.QuadPart;
}

static double QpcToMs(long long ticks) {
  return (double)ticks * 1000.0 / (double)g_qpcFreq;
}
// WHAM@5 transform 5: guard-close
#endif // WHAM_ONCE_CBAC54EBDA1336CE03DB5CC1
// WHAM@5 end-transform 5
// WHAM@5 end 2
// WHAM@5 begin 6: src/animations/curves.h
// WHAM@5 transform 9: guard-open
#ifndef WHAM_ONCE_5AB94E6FC9EA43773DE08576
#define WHAM_ONCE_5AB94E6FC9EA43773DE08576
// WHAM@5 end-transform 9
// WHAM@5 transform 7: pragma-once
// WHAM@5 end-transform 7

// WHAM@5 reference 8: src/animations/common.h -> 2

// Motion curves, as Hyprland and niri define them: easing curves over a fixed
// duration, and Hyprland's spring, which has no duration of its own.

static double Clamp01(double v) {
  return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
}

static double Lerp(double a, double b, double e) {
  return a + (b - a) * e;
}

struct Bezier {
  double x1, y1, x2, y2;

  static double Axis(double t, double p1, double p2) {
    const double mt = 1.0 - t;
    return 3.0 * mt * mt * t * p1 + 3.0 * mt * t * t * p2 + t * t * t;
  }

  // The eased value at time x: solves the curve's x(t) = x, then returns y(t).
  double operator()(double x) const {
    if (x <= 0.0) return 0.0;
    if (x >= 1.0) return 1.0;
    double t = x;
    for (int i = 0; i < 8; i++) {
      const double err = Axis(t, x1, x2) - x;
      if (std::fabs(err) < 1e-6) break;
      const double mt = 1.0 - t;
      const double slope = 3.0 * mt * mt * x1 + 6.0 * mt * t * (x2 - x1) + 3.0 * t * t * (1.0 - x2);
      if (std::fabs(slope) < 1e-6) break;
      t = Clamp01(t - err / slope);
    }
    // Newton can stall on flat stretches; bisection finishes the job.
    double lo = 0.0, hi = 1.0;
    for (int i = 0; i < 20 && std::fabs(Axis(t, x1, x2) - x) > 1e-5; i++) {
      if (Axis(t, x1, x2) < x) lo = t; else hi = t;
      t = (lo + hi) / 2.0;
    }
    return Axis(t, y1, y2);
  }
};

// Order matches the curve options in the settings. kNiriSpring is niri's
// window-movement spring.
enum Curve { kSpring, kEaseOutQuint, kEaseOutExpo, kEaseOutCubic, kEaseOutQuad, kAlmostLinear, kLinear, kNiriSpring };
static const wchar_t* const kCurveNames[] = {
    L"spring", L"easeOutQuint", L"easeOutExpo", L"easeOutCubic", L"easeOutQuad", L"almostLinear", L"linear",
    L"niriSpring",
};
static_assert(sizeof(kCurveNames) / sizeof(kCurveNames[0]) == kNiriSpring + 1, "every curve has a name");

static int CurveIndex(PCWSTR name, int fallback) {
  for (int i = 0; i <= kNiriSpring; i++) {
    if (wcscmp(name, kCurveNames[i]) == 0) return i;
  }
  return fallback;
}

// Hyprland's curves are beziers; niri's are the functions themselves.
static const Bezier kQuintBezier = {0.23, 1.0, 0.32, 1.0};         // Hyprland's easeOutQuint
static const Bezier kAlmostLinearBezier = {0.5, 0.5, 0.75, 1.0};   // Hyprland's fades

static double Ease(int curve, double x) {
  x = Clamp01(x);
  const double u = 1.0 - x;
  switch (curve) {
    case kEaseOutQuint: return kQuintBezier(x);
    case kEaseOutExpo: return x >= 1.0 ? 1.0 : 1.0 - std::pow(2.0, -10.0 * x);
    case kEaseOutCubic: return 1.0 - u * u * u;
    case kEaseOutQuad: return 1.0 - u * u;
    case kAlmostLinear: return kAlmostLinearBezier(x);
  }
  return x;
}

static bool IsSpring(int curve) {
  return curve == kSpring || curve == kNiriSpring;
}

// Hyprland's default spring ("easy"), and niri's window-movement spring
// (critically damped, stiffness 800), both unit mass. Advanced exactly as
// hyprutils does (advanceSpring): value runs from 0 towards 1, velocity in
// units per second.
static void AdvanceSpring(int curve, double* value, double* velocity, double dtS) {
  if (dtS <= 0.0) return;
  const double x = *value - 1.0;
  const double v = *velocity;
  const double stiffness = curve == kNiriSpring ? 800.0 : 238.1191;
  const double damping = curve == kNiriSpring ? 2.0 * std::sqrt(800.0) : 24.21279333;
  const double w0 = std::sqrt(stiffness);
  const double g = damping / 2.0;
  if (g < w0) {
    const double wd = std::sqrt(w0 * w0 - g * g);
    const double e = std::exp(-g * dtS);
    const double s = std::sin(wd * dtS);
    const double c = std::cos(wd * dtS);
    *value = 1.0 + e * (x * c + (v + g * x) / wd * s);
    *velocity = e * (v * c - (g * v + w0 * w0 * x) / wd * s);
    return;
  }
  // Critically damped; neither spring is overdamped.
  const double e = std::exp(-g * dtS);
  const double b = v + g * x;
  *value = 1.0 + e * (x + b * dtS);
  *velocity = e * (v - g * b * dtS);
}

// How long the spring takes from rest to within a fraction of a pixel of a
// typical window's end, for what needs a duration: hold budgets and a late
// start's catch-up.
static int SpringSettleMs(int curve) {
  double value = 0.0, velocity = 0.0;
  for (int ms = 1; ms < 3000; ms++) {
    AdvanceSpring(curve, &value, &velocity, 0.001);
    if (std::fabs(1.0 - value) <= 0.002 && std::fabs(velocity) <= 0.2) return ms;
  }
  return 3000;
}
// WHAM@5 transform 10: guard-close
#endif // WHAM_ONCE_5AB94E6FC9EA43773DE08576
// WHAM@5 end-transform 10
// WHAM@5 end 6
// WHAM@5 begin 11: src/animations/panel.h
// WHAM@5 transform 15: guard-open
#ifndef WHAM_ONCE_26D2FB23BF3FBE79F5417416
#define WHAM_ONCE_26D2FB23BF3FBE79F5417416
// WHAM@5 end-transform 15
// WHAM@5 transform 12: pragma-once
// WHAM@5 end-transform 12

// WHAM@5 reference 13: src/animations/common.h -> 2
// WHAM@5 reference 14: src/animations/curves.h -> 6

// The overlay is a click-through, topmost host window with no pixels of its
// own, carrying a DirectComposition tree that only the animation thread
// touches:
//
//   blob     clipped to a rounded, anti-aliased rectangle (the window's
//            shape), with the animation's opacity
//   content  a live thumbnail of the real, cloaked window (the kind Alt+Tab
//            uses), scaled and placed by its transform
//
// DWM does all of the scaling and blending, so a frame costs a handful of
// property updates however large the window is.

#include <dcomp.h>

#ifdef __CRT_UUID_DECL
__CRT_UUID_DECL(IDCompositionVisual, 0x4d93059d, 0x097b, 0x4651, 0x9a, 0x60, 0xf0, 0xf2, 0x51,
                0x16, 0xe2, 0xf3)
#endif

static const wchar_t kOverlayClass[] = L"MultiWMAnimationsOverlay";

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                       LPARAM lParam) {
  switch (msg) {
    case WM_NCDESTROY:
      RemovePropW(hwnd, L"NonRudeHWND");
      break;
    case WM_NCHITTEST:
      return HTTRANSPARENT;
    case WM_MOUSEACTIVATE:
      return MA_NOACTIVATE;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT: {
      // BeginPaint/EndPaint, not ValidateRect: only they also clear an internal
      // paint request, which would otherwise come back forever.
      PAINTSTRUCT ps;
      BeginPaint(hwnd, &ps);
      EndPaint(hwnd, &ps);
      return 0;
    }
  }
  return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// DirectComposition
// ---------------------------------------------------------------------------

// dwmapi exports these by ordinal only. DwmpCreateSharedThumbnailVisual makes
// a live window thumbnail into a DirectComposition visual; its thumbnail
// properties are fixed when it is created.
using CreateSharedThumbnailVisual_t = HRESULT(WINAPI*)(HWND dst, HWND src, DWORD flags,
                                                         DWM_THUMBNAIL_PROPERTIES* props,
                                                         void* device, void** visual,
                                                         HTHUMBNAIL* thumb);
using QueryWindowThumbnailSourceSize_t = HRESULT(WINAPI*)(HWND src, BOOL clientOnly, SIZE* size);
using DCompositionCreateDevice3_t = HRESULT(WINAPI*)(IUnknown* renderingDevice, REFIID iid,
                                                     void** device);

static CreateSharedThumbnailVisual_t g_createSharedThumbnail = nullptr;
static QueryWindowThumbnailSourceSize_t g_queryThumbnailSourceSize = nullptr;
static HMODULE g_dcompModule = nullptr;
static IDCompositionDesktopDevice* g_dcomp = nullptr;
static bool g_dcompTried = false;

// Animation thread only, once per process. dcomp.dll is only loaded here, in
// processes that animate.
static bool InitDComp() {
  if (g_dcompTried) return g_dcomp != nullptr;
  g_dcompTried = true;
  HMODULE dwm = GetModuleHandleW(L"dwmapi.dll");
  if (!dwm) return false;
  g_createSharedThumbnail =
      (CreateSharedThumbnailVisual_t)GetProcAddress(dwm, MAKEINTRESOURCEA(147));
  g_queryThumbnailSourceSize =
      (QueryWindowThumbnailSourceSize_t)GetProcAddress(dwm, MAKEINTRESOURCEA(162));
  if (!g_createSharedThumbnail || !g_queryThumbnailSourceSize) return false;
  const long long q0 = QpcNow();
  g_dcompModule = LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  auto create = g_dcompModule ? (DCompositionCreateDevice3_t)GetProcAddress(
                                    g_dcompModule, "DCompositionCreateDevice3")
                              : nullptr;
  if (!create ||
      FAILED(create(nullptr, __uuidof(IDCompositionDesktopDevice), (void**)&g_dcomp))) {
    g_dcomp = nullptr;
  }
  Wh_Log(L"DirectComposition %s (%.2f ms)", g_dcomp ? L"ready" : L"unavailable",
         QpcToMs(QpcNow() - q0));
  return g_dcomp != nullptr;
}

static void FreeDComp() {
  if (g_dcomp) g_dcomp->Release();
  g_dcomp = nullptr;
  if (g_dcompModule) FreeLibrary(g_dcompModule);
  g_dcompModule = nullptr;
  g_dcompTried = false;
}

// The window's live content in the composition tree: a visual of ours,
// holding the thumbnail's visual. The thumbnail is replaced when its source
// rectangle changes, since it cannot be updated.
struct Layer {
  IDCompositionVisual2* holder = nullptr;
  IDCompositionVisual* thumbVisual = nullptr;
  HTHUMBNAIL thumb = nullptr;
};

static void ClearLayerThumb(Layer& l) {
  if (l.thumbVisual) {
    if (l.holder) l.holder->RemoveVisual(l.thumbVisual);
    l.thumbVisual->Release();
    l.thumbVisual = nullptr;
  }
  if (l.thumb) DwmUnregisterThumbnail(l.thumb);
  l.thumb = nullptr;
}

static void FreeLayer(Layer& l) {
  ClearLayerThumb(l);
  if (l.holder) l.holder->Release();
  l = Layer();
}

// Shows `src` (a rectangle of window `from`) in the layer, at its own size at
// the layer's origin; the layer's transform places and scales it. With `fit`,
// the whole source instead, stretched by DWM to src's size on every frame,
// whatever size the source has: the frame a window is resized included.
static bool SetLayerThumb(HWND host, Layer& l, HWND from, RECT src, bool fit = false) {
  ClearLayerThumb(l);
  DWM_THUMBNAIL_PROPERTIES p = {};
  p.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_OPACITY | DWM_TNP_VISIBLE |
              DWM_TNP_SOURCECLIENTAREAONLY | (fit ? 0 : DWM_TNP_RECTSOURCE);
  p.rcSource = src;
  p.rcDestination = {0, 0, src.right - src.left, src.bottom - src.top};
  p.opacity = 255;
  p.fVisible = TRUE;
  p.fSourceClientAreaOnly = FALSE;
  IUnknown* visual = nullptr;
  if (FAILED(g_createSharedThumbnail(host, from, 2, &p, g_dcomp, (void**)&visual, &l.thumb)) ||
      !visual) {
    if (l.thumb) DwmUnregisterThumbnail(l.thumb);
    l.thumb = nullptr;
    return false;
  }
  const HRESULT hr = visual->QueryInterface(__uuidof(IDCompositionVisual), (void**)&l.thumbVisual);
  visual->Release();
  if (FAILED(hr) || FAILED(l.holder->AddVisual(l.thumbVisual, FALSE, nullptr))) {
    ClearLayerThumb(l);
    return false;
  }
  return true;
}

static void SetLayerTransform(Layer& l, double sx, double sy, double dx, double dy) {
  if (!l.holder) return;
  const D2D_MATRIX_3X2_F m = {(FLOAT)sx, 0.0f, 0.0f, (FLOAT)sy, (FLOAT)dx, (FLOAT)dy};
  l.holder->SetTransform(m);
}

// ---------------------------------------------------------------------------
// Overlay pool
// ---------------------------------------------------------------------------

// A host and its composition tree, created once and reused: window management
// calls are by far the most expensive part of starting an animation. Between
// animations the host is hidden, so it never sits over a fullscreen app.
struct Overlay {
  HWND host = nullptr;
  RECT hostRect{};
  bool busy = false;
  IDCompositionTarget* target = nullptr;
  IDCompositionVisual2* blob = nullptr;
  IDCompositionRectangleClip* clip = nullptr;
  IDCompositionEffectGroup* blobFx = nullptr;  // the animation's opacity
  int blobAlpha = -1;
  Layer contentLayer;
};

// Enough for the tiles one app has in a layout. Made when first needed.
static const int kMaxOverlays = 8;
static Overlay g_overlays[kMaxOverlays];

static void FreeComposition(Overlay* o) {
  FreeLayer(o->contentLayer);
  if (o->clip) o->clip->Release();
  if (o->blobFx) o->blobFx->Release();
  if (o->blob) o->blob->Release();
  if (o->target) o->target->Release();
  o->clip = nullptr;
  o->blobFx = nullptr;
  o->blob = nullptr;
  o->target = nullptr;
}

static void DestroyOverlay(Overlay* o) {
  FreeComposition(o);
  if (g_dcomp) g_dcomp->Commit();
  if (o->host) DestroyWindow(o->host);
  *o = Overlay();
}

static void SetBlobAlpha(Overlay* o, int alpha) {
  alpha = ClampInt(alpha, 0, 255);
  if (alpha == o->blobAlpha) return;
  o->blobFx->SetOpacity(alpha / 255.0f);
  o->blobAlpha = alpha;
}

static bool CreateComposition(Overlay* o) {
  if (FAILED(g_dcomp->CreateTargetForHwnd(o->host, TRUE, &o->target)) ||
      FAILED(g_dcomp->CreateVisual(&o->blob)) || FAILED(g_dcomp->CreateRectangleClip(&o->clip)) ||
      FAILED(g_dcomp->CreateEffectGroup(&o->blobFx)) ||
      FAILED(g_dcomp->CreateVisual(&o->contentLayer.holder))) {
    return false;
  }
  o->blob->SetClip(o->clip);
  o->blob->SetEffect(o->blobFx);
  SetBlobAlpha(o, 0);
  // Anti-aliased edges for the clip and for the scaled content.
  o->blob->SetBorderMode(DCOMPOSITION_BORDER_MODE_SOFT);
  o->contentLayer.holder->SetBorderMode(DCOMPOSITION_BORDER_MODE_SOFT);
  return SUCCEEDED(o->blob->AddVisual(o->contentLayer.holder, FALSE, nullptr)) &&
         SUCCEEDED(o->target->SetRoot(o->blob)) && SUCCEEDED(g_dcomp->Commit());
}

// Set when another mod in this process (Titlebar For Everyone, for one) takes
// WS_EX_NOREDIRECTIONBITMAP off new windows. The overlay would then be opaque
// black over the whole monitor, so this process's windows don't animate.
static std::atomic<bool> g_overlayBlocked{false};

static bool CreateOverlay(Overlay* o) {
  if (!InitDComp()) return false;
  o->host = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                            kOverlayClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                            g_module, nullptr);
  if (!o->host) return false;
  if (!(GetWindowLongW(o->host, GWL_EXSTYLE) & WS_EX_NOREDIRECTIONBITMAP)) {
    Wh_Log(L"Another mod changed the overlay's style; windows of this process won't animate");
    g_overlayBlocked.store(true);
    DestroyOverlay(o);
    return false;
  }
  // It covers the whole monitor. Without this the shell takes it for a fullscreen
  // app and turns on Do Not Disturb.
  SetPropW(o->host, L"NonRudeHWND", (HANDLE)TRUE);
  SetLayeredWindowAttributes(o->host, 0, 255, LWA_ALPHA);
  if (!CreateComposition(o)) {
    DestroyOverlay(o);
    return false;
  }
  return true;
}

static Overlay* AcquireOverlay() {
  for (Overlay& o : g_overlays) {
    if (!o.busy && o.host) {
      o.busy = true;
      return &o;
    }
  }
  for (Overlay& o : g_overlays) {
    if (!o.busy && !o.host) {
      if (!CreateOverlay(&o)) return nullptr;
      o.busy = true;
      return &o;
    }
  }
  return nullptr;
}

static void ReleaseOverlay(Overlay* o) {
  if (!o) return;
  // Nothing of this animation may show when the host is shown again.
  ClearLayerThumb(o->contentLayer);
  SetBlobAlpha(o, 0);
  g_dcomp->Commit();
  SetWindowPos(o->host, nullptr, 0, 0, 0, 0,
               SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
  o->busy = false;
}

static void DestroyOverlays() {
  for (Overlay& o : g_overlays) DestroyOverlay(&o);
  FreeDComp();
}
// WHAM@5 transform 16: guard-close
#endif // WHAM_ONCE_26D2FB23BF3FBE79F5417416
// WHAM@5 end-transform 16
// WHAM@5 end 11
// WHAM@5 begin 17: src/animations/store_apps.h
// WHAM@5 transform 20: guard-open
#ifndef WHAM_ONCE_BECFEB0D35EC558BE76A3538
#define WHAM_ONCE_BECFEB0D35EC558BE76A3538
// WHAM@5 end-transform 20
// WHAM@5 transform 18: pragma-once
// WHAM@5 end-transform 18

// WHAM@5 reference 19: src/animations/common.h -> 2

// ---------------------------------------------------------------------------
// Store apps
//
// A Store app's window is a frame that belongs to ApplicationFrameHost, with the
// app's own window inside it. The copy of the mod in ApplicationFrameHost animates
// it like any other window, but Explorer decides when it is seen: it uncloaks the
// frame once the app has started, and cloaks it as soon as it is asked to close,
// a moment before ApplicationFrameHost destroys it. The copy in Explorer
//
//   - leaves out the cloak of a closing frame, which so stays on screen until it
//     is destroyed, as other windows do;
//   - says so before it uncloaks an opening frame (AnnounceOpen).
//
// Explorer cloaks frames on other virtual desktops too. What tells these apart is
// the transition it asks DWM for first, with a function that dwmapi exports by
// number only. That number is read from Explorer's own code. If it isn't found,
// Store apps open and close as they do without the mod.
// ---------------------------------------------------------------------------

static bool IsStoreFrame(HWND h) {
  wchar_t cls[32] = L"";
  return GetClassNameW(h, cls, 32) && wcscmp(cls, L"ApplicationFrameWindow") == 0;
}

// Hides an opening frame. Not with a cloak: that extends to the app's window inside
// the frame, and the app draws nothing until it is lifted. A transparent window is
// drawn, and thumbnails show it opaque. False if the frame has its own transparency.
static bool MakeTransparent(HWND frame) {
  const LONG ex = GetWindowLongW(frame, GWL_EXSTYLE);
  if (ex & WS_EX_LAYERED) return false;
  SetWindowLongW(frame, GWL_EXSTYLE, ex | WS_EX_LAYERED);
  return SetLayeredWindowAttributes(frame, 0, 0, LWA_ALPHA);
}

static void MakeOpaque(HWND frame) {
  SetLayeredWindowAttributes(frame, 0, 255, LWA_ALPHA);
}

// Takes away the style of a frame that is opaque again. Its thread is sent messages
// about that, so no lock may be held here.
static void EndTransparency(HWND frame) {
  BYTE alpha = 0;
  if (!GetLayeredWindowAttributes(frame, nullptr, &alpha, nullptr) || alpha != 255) return;
  SetWindowLongW(frame, GWL_EXSTYLE, GetWindowLongW(frame, GWL_EXSTYLE) & ~WS_EX_LAYERED);
}

static bool IsProcess(PCWSTR name) {
  wchar_t path[MAX_PATH] = L"";
  GetModuleFileNameW(nullptr, path, MAX_PATH);
  const wchar_t* file = wcsrchr(path, L'\\');
  return file && _wcsicmp(file + 1, name) == 0;
}

using TransitionWindow_t = HRESULT(WINAPI*)(HWND, DWORD);
static const DWORD kOpeningTransition = 0x5d;
static const DWORD kClosingTransition = 0x20000055;

// A closed frame is cloaked and destroyed well within this time.
static const DWORD kClosingMs = 1000;

// The number of the dwmapi function that a call through import slot `slot` of the
// module at `base` reaches, or 0.
static WORD DwmImportNumber(const BYTE* base, const void* slot) {
  const auto* nt = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
  const auto* directories = nt->OptionalHeader.DataDirectory;
  const auto find = [&](DWORD dll, DWORD slotsAt, DWORD namesAt) -> WORD {
    if (!strstr((const char*)(base + dll), "dwmapi")) return 0;
    const auto* slots = (const IMAGE_THUNK_DATA*)(base + slotsAt);
    const auto* names = (const IMAGE_THUNK_DATA*)(base + namesAt);
    for (; names->u1.AddressOfData; slots++, names++) {
      if (slots == slot) return IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal) ? IMAGE_ORDINAL(names->u1.Ordinal) : 0;
    }
    return 0;
  };
  if (const DWORD at = directories[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress) {
    for (const auto* d = (const IMAGE_IMPORT_DESCRIPTOR*)(base + at); d->Name; d++) {
      if (const WORD number = find(d->Name, d->FirstThunk, d->OriginalFirstThunk)) return number;
    }
  }
  if (const DWORD at = directories[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT].VirtualAddress) {
    for (const auto* d = (const IMAGE_DELAYLOAD_DESCRIPTOR*)(base + at); d->DllNameRVA; d++) {
      if (const WORD number = find(d->DllNameRVA, d->ImportAddressTableRVA, d->ImportNameTableRVA)) return number;
    }
  }
  return 0;
}

// Reading Explorer's code: `LoadsClosing` says whether the instruction at `code` loads
// kClosingTransition as a call's second argument, and `NextCallSlot` gives the import
// slot that the next call after it goes through, or null. Both stay within the code
// section or module, from `begin` to `end`.
#if defined(_M_X64) || defined(__x86_64__)

static const int kCodeStep = 1;

static bool LoadsClosing(const BYTE* code, const BYTE*, const BYTE* end) {
  const BYTE load[] = {0xba, 0x55, 0x00, 0x00, 0x20};  // mov edx, kClosingTransition
  return end - code >= (ptrdiff_t)sizeof(load) && memcmp(code, load, sizeof(load)) == 0;
}

static const void* NextCallSlot(const BYTE* code, const BYTE*, const BYTE*) {
  for (int i = 0; i < 8; i++) {
    WH_DISASM_RESULT instruction;
    if (!Wh_Disasm((void*)code, &instruction) || !instruction.length) return nullptr;
    if (strncmp(instruction.text, "call", 4) == 0) {
      unsigned long long slot = 0;
      return sscanf(instruction.text, "call [0x%llx]", &slot) == 1 ? (const void*)slot : nullptr;
    }
    code += instruction.length;
  }
  return nullptr;
}

#elif defined(_M_ARM64) || defined(__aarch64__)

static const int kCodeStep = 4;

// The signed number in bits 5 to 23 of an instruction.
static ptrdiff_t Offset19(DWORD instruction) {
  return (LONG)(instruction << 8) >> 13;
}

static bool LoadsClosing(const BYTE* code, const BYTE* begin, const BYTE* end) {
  const DWORD load = *(const DWORD*)code;
  if ((load & 0xff00001f) != 0x18000001) return false;  // ldr w1, <a value stored beside the code>
  const BYTE* const value = code + Offset19(load) * 4;
  return value >= begin && end - value >= 4 && *(const DWORD*)value == kClosingTransition;
}

static const void* NextCallSlot(const BYTE* code, const BYTE* begin, const BYTE* end) {
  for (int i = 0; i < 8 && end - code >= 4; i++, code += 4) {
    const DWORD call = *(const DWORD*)code;
    if ((call & 0xfc000000) != 0x94000000) continue;  // bl <stub>
    const BYTE* const at = code + ((LONG)(call << 6) >> 6) * (ptrdiff_t)4;
    if (at < begin || end - at < 12) return nullptr;
    const auto* stub = (const DWORD*)at;
    if ((stub[0] & 0x9f00001f) != 0x90000010 ||  // adrp x16, <page of the slot>
        (stub[1] & 0xffc003ff) != 0xf9400210 ||  // ldr x16, [x16, <offset in the page>]
        stub[2] != 0xd61f0200) {                 // br x16
      return nullptr;
    }
    const ptrdiff_t pages = Offset19(stub[0]) * 4 + (stub[0] >> 29 & 3);
    return (const BYTE*)((ULONG_PTR)at & ~(ULONG_PTR)0xfff) + pages * 0x1000 + (stub[1] >> 10 & 0xfff) * 8;
  }
  return nullptr;
}

#else  // Explorer doesn't run as anything else on Windows 11.

static const int kCodeStep = 1;

static bool LoadsClosing(const BYTE*, const BYTE*, const BYTE*) {
  return false;
}

static const void* NextCallSlot(const BYTE*, const BYTE*, const BYTE*) {
  return nullptr;
}

#endif

// The number of the function that the module at `base` calls with kClosingTransition,
// or 0 if there is none, or more than one.
static WORD FindTransitionNumber(const BYTE* base) {
  const auto* nt = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
  const auto* section = IMAGE_FIRST_SECTION(nt);
  const BYTE* const moduleEnd = base + nt->OptionalHeader.SizeOfImage;
  WORD number = 0;
  for (int i = 0; i < nt->FileHeader.NumberOfSections; i++, section++) {
    if (!(section->Characteristics & IMAGE_SCN_MEM_EXECUTE)) continue;
    const BYTE* const begin = base + section->VirtualAddress;
    const BYTE* const end = begin + section->Misc.VirtualSize;
    for (const BYTE* p = begin; end - p >= 4; p += kCodeStep) {
      if (!LoadsClosing(p, begin, end)) continue;
      const void* const slot = NextCallSlot(p, base, moduleEnd);
      const WORD found = slot ? DwmImportNumber(base, slot) : 0;
      // On ARM, the module has a second copy of its code, for emulated programs, that
      // calls through imports of its own.
      if (!found) continue;
      if (number && number != found) {
        Wh_Log(L"Store apps: transition function not certain (%d or %d)", number, found);
        return 0;
      }
      number = found;
    }
  }
  return number;
}

// Finds the function in the code that closes Store apps: wherever that loads
// kClosingTransition as the second argument, the call that follows is to it.
static TransitionWindow_t FindTransitionWindow() {
  // Only to be read: the module isn't started, and its imports aren't loaded.
  const HMODULE module = LoadLibraryExW(L"twinui.pcshell.dll", nullptr,
                                        LOAD_LIBRARY_AS_IMAGE_RESOURCE | LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!module) return nullptr;
  const WORD number = FindTransitionNumber((const BYTE*)((ULONG_PTR)module & ~(ULONG_PTR)3));
  FreeLibrary(module);
  Wh_Log(L"Store apps: transition function %d", number);
  if (!number) return nullptr;
  return (TransitionWindow_t)GetProcAddress(GetModuleHandleW(L"dwmapi.dll"), MAKEINTRESOURCEA(number));
}

// Frames whose cloak was left out. One that isn't destroyed after all is cloaked a
// moment later, so that no closed app stays on screen.
struct UncloakedFrame {
  HWND frame;
  HANDLE timer;
};
static SRWLOCK g_uncloakedLock = SRWLOCK_INIT;
static std::vector<UncloakedFrame> g_uncloaked;
static HANDLE g_uncloakedTimers = nullptr;  // null once the mod unloads

// Takes the frame off the list, under the lock. Doesn't wait for its timer, which
// then finds nothing to do.
static bool RemoveUncloaked(HWND frame) {
  const auto it = std::find_if(g_uncloaked.begin(), g_uncloaked.end(),
                               [&](const UncloakedFrame& u) { return u.frame == frame; });
  if (it == g_uncloaked.end()) return false;
  // Deleting the queue deletes its timers.
  if (g_uncloakedTimers) (void)DeleteTimerQueueTimer(g_uncloakedTimers, it->timer, nullptr);
  g_uncloaked.erase(it);
  return true;
}

static void CloakLeftover(HWND frame) {
  AcquireSRWLockExclusive(&g_uncloakedLock);
  if (RemoveUncloaked(frame) && IsStoreFrame(frame)) {
    Wh_Log(L"Store apps: closed frame %p still there, cloaked now", (void*)frame);
    SetCloak(frame, true);
  }
  ReleaseSRWLockExclusive(&g_uncloakedLock);
}

static void CALLBACK OnUncloakedTimer(void* frame, BOOLEAN) {
  CloakLeftover((HWND)frame);
}

static bool LeaveUncloaked(HWND frame) {
  AcquireSRWLockExclusive(&g_uncloakedLock);
  RemoveUncloaked(frame);
  HANDLE timer = nullptr;
  const bool left = g_uncloakedTimers && CreateTimerQueueTimer(&timer, g_uncloakedTimers, OnUncloakedTimer, frame,
                                                               kClosingMs, 0, WT_EXECUTEONLYONCE);
  if (left) g_uncloaked.push_back({frame, timer});
  ReleaseSRWLockExclusive(&g_uncloakedLock);
  return left;
}

// Explorer shows the frame again itself.
static void ForgetUncloaked(HWND frame) {
  AcquireSRWLockExclusive(&g_uncloakedLock);
  RemoveUncloaked(frame);
  ReleaseSRWLockExclusive(&g_uncloakedLock);
}

static void CloakLeftovers() {
  AcquireSRWLockExclusive(&g_uncloakedLock);
  const HANDLE timers = std::exchange(g_uncloakedTimers, nullptr);
  ReleaseSRWLockExclusive(&g_uncloakedLock);
  if (!timers) return;
  // Waits for the timers' calls, which take the lock.
  DeleteTimerQueueEx(timers, INVALID_HANDLE_VALUE);
  while (!g_uncloaked.empty()) CloakLeftover(g_uncloaked.back().frame);
}
// WHAM@5 transform 21: guard-close
#endif // WHAM_ONCE_BECFEB0D35EC558BE76A3538
// WHAM@5 end-transform 21
// WHAM@5 end 17
// WHAM@5 begin 22: src/animations/engine.h
// WHAM@5 transform 28: guard-open
#ifndef WHAM_ONCE_E9A9BC21E5DB2A1FD4FDECCC
#define WHAM_ONCE_E9A9BC21E5DB2A1FD4FDECCC
// WHAM@5 end-transform 28
// WHAM@5 transform 23: pragma-once
// WHAM@5 end-transform 23

// WHAM@5 reference 24: src/animations/common.h -> 2
// WHAM@5 reference 25: src/animations/curves.h -> 6
// WHAM@5 reference 26: src/animations/panel.h -> 11
// WHAM@5 reference 27: src/animations/store_apps.h -> 17

// ---------------------------------------------------------------------------
// Animation slots
//
// A hook claims a slot, prepares the window (cloaks it for an open, holds it
// for a close) and publishes the slot. Everything else happens on a single
// animation thread per process, started when the process creates its first
// app window, so it is warm by the time that window is shown.
// ---------------------------------------------------------------------------

// kMove: a move or resize made from another process (a tiling window manager),
// which the window makes under the overlay while that glides to the new frame.
enum Kind { kOpen, kRestore, kClose, kHide, kMinimize, kMove };

static bool IsOpenKind(int kind) {
  return kind == kOpen || kind == kRestore;
}

// Animations that keep the window cloaked until they hand it back.
static bool HoldsCloak(int kind) {
  return IsOpenKind(kind) || kind == kMove;
}

static const wchar_t* KindName(int kind) {
  switch (kind) {
    case kOpen: return L"open";
    case kRestore: return L"restore";
    case kClose: return L"close";
    case kHide: return L"hide";
    case kMinimize: return L"minimize";
    case kMove: return L"move";
  }
  return L"?";
}

// kShowing: the window is being shown, and not picked up yet (see ShowSettled).
enum SlotState { kFree, kClaimed, kShowing, kPending, kActive };
// kWaitReady: an open starts when the window is drawn, as on Hyprland, where a
// window animates in once it has its first frame.
enum Phase { kWaitShown, kWaitReady, kCover, kAnimate, kHandoff };
// Whether the overlay covers a closing window, settled once: by the animation
// thread (covered, failed) or by a hook that gave up waiting (abandoned).
enum Gate { kGateWaiting, kGateCovered, kGateAbandoned, kGateFailed };
enum Step { kStepDone, kStepAnimating, kStepHolding, kStepWaiting };

static const int kMaxSlots = 16;

struct Look {
  double l, t, r, b;  // the window's edges, physical px
  double radius;
  double alpha;
};

// Who cloaked a window: this mod, and what the app itself last asked for
// meanwhile (-1 nothing, 0 uncloaked, 1 cloaked). The frame of an opening Store app
// is transparent instead (MakeTransparent).
struct Cloak {
  bool ours = false;
  int app = -1;
  bool transparent = false;
};

// An animation's own state, used by the animation thread alone. A claimed slot
// starts with these defaults.
struct Animation {
  int phase = kAnimate;
  Overlay* ov = nullptr;
  POINT hostOrg{};
  bool contentLive = false;
  double scale = 1.0;
  RECT frame{};
  RECT insets{};
  SIZE winSize{};
  // The visible frame in thumbnail source units.
  double srcX = 0.0, srcY = 0.0, srcW = 1.0, srcH = 1.0;
  // The source size the content thumbnail was made for.
  SIZE contentSize{};
  bool measured = false;      // the values above are this animation's own
  bool measureFailed = false;  // they are out of date (see ReadFrame)
  // A move's thumbnail source (see UpdateSourceScale): its shape and scale,
  // measured before the move, and drawnW/H, the size in window px of the
  // window as the app last drew it.
  bool srcWindowShaped = false;
  double srcSx = 1.0, srcSy = 1.0;
  double drawnW = 0.0, drawnH = 0.0;
  double rWin = 0.0;
  // The motion runs from `from` to its target: an opening window's live frame
  // (so it follows the window if it moves), or a closing one's popin rect. A
  // new animation of the same window starts from `cur`, wherever the last one
  // was, so a reversal never jumps.
  Motion m;
  Look from{};
  Look cur{};
  RECT closeTarget{};
  double closeRadius = 0.0;
  double clockMs = 0.0;  // time into the motion
  double speed = 1.0;    // above 1 while a late open catches up
  // The spring's progress (0 to 1, past 1 when it overshoots) and its rate per
  // second; springPx is the farthest an edge travels, to tell when it is still.
  double springP = 0.0, springV = 0.0;
  double springPx = 1.0;
  bool springDone = false;
  // Continues another animation, from its look and at its width velocity
  // (px/s), which a spring keeps.
  bool adopted = false;
  double adoptVelPx = 0.0;
  long long lastStepQpc = 0;
  bool moved = false;  // a move's window has left where it was
  long long takenOverQpc = 0;
  long long readyQpc = 0;
  int handoffFrames = 0;
  int coverFrames = 0;
  long long hiddenSince = 0;
  long long visibleSince = 0;  // while kShowing
  // Diagnostics.
  long long startQpc = 0;
  long long shownQpc = 0;
  int frames = 0;
  double maxStepMs = 0.0;
};

struct Slot : Animation {
  std::atomic<int> state{kFree};
  // The animation thread holds one reference; a hook holds another while it
  // may still touch the slot. The slot is free again when both let go.
  std::atomic<int> refs{0};
  // The window, for as long as this slot owns its cloak and transitions: the
  // hooks look the slot up by it. Ownership is given up by clearing it, and
  // whoever clears it (HandBack, or a close that takes the window over) gives
  // the window back.
  std::atomic<HWND> key{nullptr};

  // Written by the claiming hook before the slot is published.
  HWND target = nullptr;
  int kind = kOpen;
  Settings s;
  long long requestQpc = 0;

  // Shared with the hooks.
  std::atomic<bool> cloakedByUs{false};  // see Cloak
  std::atomic<int> appCloak{-1};
  std::atomic<bool> transparent{false};
  std::atomic<bool> appUncloaked{false};
  std::atomic<long long> lastPaint{0};
  std::atomic<bool> paintDone{false};
  std::atomic<int> gate{kGateWaiting};
  HANDLE gateEvent = nullptr;
  // Whether the overlay shows the window's live content. A window must not be
  // destroyed while it does: its composition thumbnail would turn into DWM's
  // placeholder image. contentEvent is set once DWM has taken the content off
  // screen, and dropContent asks for that at once.
  std::atomic<bool> showingContent{false};
  std::atomic<bool> dropContent{false};
  HANDLE contentEvent = nullptr;
  // When the window was let go to be hidden or destroyed (QPC), or 0. It stays
  // cloaked until it is gone, and the hook's reference with it (Leave).
  std::atomic<long long> leaving{0};
};

static Slot g_slots[kMaxSlots];
static std::atomic<int> g_activeSlots{0};
static HANDLE g_wakeEvent = nullptr;
static HANDLE g_animThread = nullptr;
static SRWLOCK g_threadLock = SRWLOCK_INIT;
static DWORD g_pid = 0;

static Slot* FindSlot(HWND hwnd) {
  if (!hwnd || g_activeSlots.load(std::memory_order_acquire) == 0) return nullptr;
  for (Slot& a : g_slots) {
    if (a.key.load(std::memory_order_acquire) == hwnd) return &a;
  }
  return nullptr;
}

static Slot* ClaimSlot(HWND hwnd, int kind, const Settings& s) {
  for (Slot& a : g_slots) {
    int expected = kFree;
    if (!a.state.compare_exchange_strong(expected, kClaimed)) continue;
    static_cast<Animation&>(a) = {};
    a.target = hwnd;
    a.kind = kind;
    a.s = s;
    a.requestQpc = QpcNow();
    a.cloakedByUs.store(false);
    a.appCloak.store(-1);
    a.transparent.store(false);
    a.appUncloaked.store(false);
    a.lastPaint.store(0);
    a.paintDone.store(false);
    a.gate.store(kGateWaiting);
    a.showingContent.store(false);
    a.dropContent.store(false);
    a.leaving.store(0);
    a.refs.store(1);
    if (!a.gateEvent) a.gateEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (a.gateEvent) ResetEvent(a.gateEvent);
    if (!a.contentEvent) a.contentEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (a.contentEvent) ResetEvent(a.contentEvent);
    g_activeSlots.fetch_add(1, std::memory_order_acq_rel);
    a.key.store(hwnd, std::memory_order_release);
    return &a;
  }
  return nullptr;
}

static void ReleaseSlot(Slot* a) {
  a->key.store(nullptr, std::memory_order_release);
  a->target = nullptr;
  g_activeSlots.fetch_sub(1, std::memory_order_acq_rel);
  a->state.store(kFree, std::memory_order_release);
}

static void UnrefSlot(Slot* a) {
  if (a->refs.fetch_sub(1) == 1) ReleaseSlot(a);
}

static Cloak CloakOf(Slot* a) {
  return {a->cloakedByUs.load(), a->appCloak.load(), a->transparent.load()};
}

// Puts the window back the way the app wants it: visible unless the app asked
// for its own cloak while we held ours. Every animated window ends here. The
// window manager mark (MarkAnimationCloak) goes after the uncloak: a window
// the app keeps cloaked then reads as hidden.
static void GiveBackWindow(HWND h, const Cloak& c) {
  if (!IsWindow(h)) return;
  if (c.ours || c.app != -1) SetCloak(h, c.app == 1);
  if (c.transparent) MakeOpaque(h);
  ClearAnimationCloak(h);
  SetTransitionsDisabled(h, false);
}

// Held while a slot gives up its window and while a hook records what the app
// asks of the cloak. The app's request is then either recorded before the window
// is given back, or applied after it; between the two it would be undone, and
// the window could stay invisible. Re-entrant (not an SRWLOCK), because Windows
// can call the app back on this thread when the cloak changes.
static CRITICAL_SECTION g_cloakLock;

// Takes window `h` from the slot, if it still owns it, for a close to continue.
static bool TakeOver(Slot* a, HWND h, Cloak* cloak) {
  EnterCriticalSection(&g_cloakLock);
  HWND expected = h;
  const bool owned = a->key.compare_exchange_strong(expected, nullptr);
  if (owned) *cloak = CloakOf(a);
  LeaveCriticalSection(&g_cloakLock);
  return owned;
}

// Gives the window back if this slot still owns it.
static bool HandBack(Slot* a) {
  EnterCriticalSection(&g_cloakLock);
  Cloak cloak;
  const bool owned = TakeOver(a, a->target, &cloak);
  if (owned) GiveBackWindow(a->target, cloak);
  LeaveCriticalSection(&g_cloakLock);
  return owned;
}

// An opening or moving window that a close took over. This animation keeps
// its look until the close continues from it (see FindDonor).
static bool TakenOver(Slot* a) {
  return HoldsCloak(a->kind) && a->phase != kHandoff && !a->key.load();
}

// Gives a leaving window back now that it is gone (which shows nothing), or is
// not going after all: an app can refuse a hide. Its thread does so as Windows
// reports the change, or else the animation thread, a second later.
static void FinishLeaving(Slot* a) {
  if (!a->leaving.exchange(0)) return;
  GiveBackWindow(a->target, CloakOf(a));
  UnrefSlot(a);
}

static void FinishLeaving(HWND h) {
  if (g_activeSlots.load(std::memory_order_relaxed) == 0) return;
  for (Slot& a : g_slots) {
    if (a.leaving.load() && a.target == h) FinishLeaving(&a);
  }
}

static bool IsLeaving(HWND h) {
  for (Slot& a : g_slots) {
    if (a.leaving.load() && a.target == h) return true;
  }
  return false;
}

static DWORD WINAPI AnimThreadProc(void*);
static void AnswerSentMessages();

static bool EnsureAnimThread() {
  if (g_animThread) return true;
  AcquireSRWLockExclusive(&g_threadLock);
  if (!g_animThread && !g_unloading.load()) {
    if (!g_wakeEvent) g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_wakeEvent) {
      g_animThread = CreateThread(nullptr, 0, AnimThreadProc, nullptr, 0, nullptr);
    }
  }
  const bool ok = g_animThread != nullptr;
  ReleaseSRWLockExclusive(&g_threadLock);
  return ok;
}

static void Wake() {
  if (g_wakeEvent) SetEvent(g_wakeEvent);
}

// The window of `a` is on its way out. Takes over the caller's reference.
static void Leave(Slot* a) {
  a->leaving.store(QpcNow());
  Wake();
}

static void PublishSlot(Slot* a) {
  a->state.store(kPending, std::memory_order_release);
  Wake();
}

// ---------------------------------------------------------------------------
// Geometry
// ---------------------------------------------------------------------------

// Whether the cursor is over a taskbar (or its overflow flyout), meaning the
// user just clicked a taskbar button. Deliberately not WindowFromPoint: that
// sends WM_NCHITTEST to the window under the cursor, and during a close that
// is the window whose thread is waiting on this one.
static bool CursorOnTaskbar(POINT* pt) {
  if (!GetCursorPos(pt)) return false;
  static const wchar_t* const kClasses[] = {
      L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd", L"NotifyIconOverflowWindow",
      L"TopLevelWindowForOverflowXamlIsland"};
  for (const wchar_t* cls : kClasses) {
    HWND w = nullptr;
    while ((w = FindWindowExW(nullptr, w, cls, nullptr))) {
      RECT r;
      if (IsWindowVisible(w) && GetWindowRect(w, &r) && PtInRect(&r, *pt)) return true;
    }
  }
  return false;
}

// Where a minimized window goes when we cannot tell which taskbar button was
// used: the taskbar edge, straight below (or beside) the window.
static POINT TaskbarPoint(const RECT& f, const MONITORINFO& mi) {
  const RECT& m = mi.rcMonitor;
  const RECT& w = mi.rcWork;
  const int cx = ClampInt((f.left + f.right) / 2, m.left, m.right - 1);
  const int cy = ClampInt((f.top + f.bottom) / 2, m.top, m.bottom - 1);
  if (w.bottom < m.bottom) return {cx, (w.bottom + m.bottom) / 2};
  if (w.top > m.top) return {cx, (m.top + w.top) / 2};
  if (w.left > m.left) return {(m.left + w.left) / 2, cy};
  if (w.right < m.right) return {(w.right + m.right) / 2, cy};
  return {cx, m.bottom - 1};
}

// Where the window minimizes to and restores from, in the taskbar style: the
// taskbar button that was clicked (under the cursor), or else the taskbar
// edge; a small rectangle of the window's shape.
static RECT TaskbarRect(Slot* a) {
  POINT pt;
  if (!CursorOnTaskbar(&pt)) {
    MONITORINFO mi = {sizeof(mi), {}, {}, 0};
    GetMonitorInfoW(MonitorFromRect(&a->frame, MONITOR_DEFAULTTONEAREST), &mi);
    pt = TaskbarPoint(a->frame, mi);
  }
  const double fw = a->frame.right - a->frame.left;
  const double fh = a->frame.bottom - a->frame.top;
  const double k = 64.0 * a->scale / (fw > fh ? fw : fh);
  const double hw = fw * k / 2.0;
  const double hh = fh * k / 2.0;
  return {(LONG)std::lround(pt.x - hw), (LONG)std::lround(pt.y - hh), (LONG)std::lround(pt.x + hw),
          (LONG)std::lround(pt.y + hh)};
}

static double WindowRadius(Slot* a) {
  HWND h = a->target;
  if (IsZoomed(h)) return 0.0;
  DWORD pref = 0;
  DwmGetWindowAttribute(h, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
  if (pref == DWMWCP_DONOTROUND) return 0.0;
  MONITORINFO mi = {sizeof(mi), {}, {}, 0};
  if (GetMonitorInfoW(MonitorFromRect(&a->frame, MONITOR_DEFAULTTONEAREST), &mi)) {
    const RECT& m = mi.rcMonitor;
    if (a->frame.left <= m.left && a->frame.top <= m.top && a->frame.right >= m.right &&
        a->frame.bottom >= m.bottom) {
      return 0.0;  // fullscreen
    }
  }
  double r = a->s.cornerRadius * a->scale;
  if (pref == DWMWCP_ROUNDSMALL) r *= 0.5;
  return r;
}

// Maps the window's visible frame into thumbnail source coordinates. DWM
// normally measures a thumbnail's source from the visible frame, without the
// invisible resize borders (a 3066x1801 window with 11px borders has a
// 3044x1790 source); scaled (DPI-unaware) windows have a smaller source. The
// content thumbnail is made for one source size, so it is remade here when
// that changes.
static void ReleaseContent(Slot* a);

static void UpdateSourceScale(Slot* a) {
  const double fw = a->frame.right - a->frame.left;
  const double fh = a->frame.bottom - a->frame.top;
  const double ww = a->winSize.cx;
  const double wh = a->winSize.cy;
  SIZE src = {};
  const bool sized = SUCCEEDED(g_queryThumbnailSourceSize(a->target, FALSE, &src));
  if (!sized || src.cx <= 0 || src.cy <= 0 || fw <= 0 || fh <= 0 || ww <= 0 || wh <= 0) {
    if (a->measured) {
      // The thumbnail still shows the window; ReadFrame measures again.
      if (!a->measureFailed) {
        Wh_Log(L"%s: source size %s %ldx%ld, the last one kept", KindName(a->kind), sized ? L"ok" : L"failed",
               src.cx, src.cy);
      }
      a->measureFailed = true;
      return;
    }
    Wh_Log(L"%s: no content, source size %s %ldx%ld", KindName(a->kind), sized ? L"ok" : L"failed",
           src.cx, src.cy);
    ReleaseContent(a);
    return;
  }
  a->measured = true;
  a->measureFailed = false;
  const double frameErr = std::fabs(src.cx * fh - src.cy * fw);
  const double windowErr = std::fabs(src.cx * wh - src.cy * ww);
  const bool windowShaped = windowErr < frameErr;
  if (a->kind == kMove) {
    // A thumbnail made for one source size shows a resized window's new size
    // unscaled until it is remade, a frame after the resize. A move's has no
    // source rectangle instead: DWM stretches the whole source over it on
    // every frame, so the resize changes nothing here. The source's shape and
    // scale are the window's own, measured once, before the move.
    if (!a->contentSize.cx) {
      a->srcWindowShaped = windowShaped;
      a->srcSx = src.cx / (a->srcWindowShaped ? ww : fw);
      a->srcSy = src.cy / (a->srcWindowShaped ? wh : fh);
      if (!SetLayerThumb(a->ov->host, a->ov->contentLayer, a->target, {0, 0, src.cx, src.cy}, true)) {
        Wh_Log(L"%s: no content, composition thumbnail failed", KindName(a->kind));
        ReleaseContent(a);
        return;
      }
      a->contentSize = src;
    }
    // The window as the app last drew it, in window px: it keeps its old size
    // until the app draws again.
    const double insW = a->insets.left + a->insets.right;
    const double insH = a->insets.top + a->insets.bottom;
    a->drawnW = src.cx / a->srcSx + (a->srcWindowShaped ? 0.0 : insW);
    a->drawnH = src.cy / a->srcSy + (a->srcWindowShaped ? 0.0 : insH);
    // The visible frame in the thumbnail's units: all of it, or the window
    // without its invisible borders.
    const double D = a->contentSize.cx, E = a->contentSize.cy;
    a->srcX = a->srcWindowShaped ? a->insets.left * D / ww : 0.0;
    a->srcY = a->srcWindowShaped ? a->insets.top * E / wh : 0.0;
    a->srcW = a->srcWindowShaped ? fw * D / ww : D;
    a->srcH = a->srcWindowShaped ? fh * E / wh : E;
    return;
  }
  const double sx = windowShaped ? src.cx / ww : src.cx / fw;
  const double sy = windowShaped ? src.cy / wh : src.cy / fh;
  // A composition thumbnail counts its source from the window rect, invisible
  // borders included, whatever shape the reported source has (measured: an
  // 11px-bordered window showed 11px to the right with a frame-sized source).
  a->srcX = a->insets.left * sx;
  a->srcY = a->insets.top * sy;
  a->srcW = fw * sx;
  a->srcH = fh * sy;
  const SIZE whole = {(LONG)std::lround(ww * sx), (LONG)std::lround(wh * sy)};
  if (whole.cx != a->contentSize.cx || whole.cy != a->contentSize.cy) {
    if (SetLayerThumb(a->ov->host, a->ov->contentLayer, a->target, {0, 0, whole.cx, whole.cy})) {
      a->contentSize = whole;
    } else {
      Wh_Log(L"%s: no content, composition thumbnail failed", KindName(a->kind));
      ReleaseContent(a);
    }
  }
}

// Reads the visible frame of the target (without the invisible resize
// borders). The DWM call is only made when the window's size changes.
static bool ReadFrame(Slot* a, bool force) {
  RECT wr;
  if (!GetWindowRect(a->target, &wr) || wr.right <= wr.left || wr.bottom <= wr.top) {
    return false;
  }
  const SIZE size = {wr.right - wr.left, wr.bottom - wr.top};
  const bool resized = size.cx != a->winSize.cx || size.cy != a->winSize.cy;
  if (force || resized) {
    RECT fr;
    if (FAILED(DwmGetWindowAttribute(a->target, DWMWA_EXTENDED_FRAME_BOUNDS, &fr,
                                     sizeof(fr))) ||
        fr.right <= fr.left || fr.bottom <= fr.top) {
      fr = wr;
    }
    a->insets = {fr.left - wr.left, fr.top - wr.top, wr.right - fr.right,
                 wr.bottom - fr.bottom};
    a->winSize = size;
  }
  a->frame = {wr.left + a->insets.left, wr.top + a->insets.top,
              wr.right - a->insets.right, wr.bottom - a->insets.bottom};
  if (resized || force) {
    // Also on the forced read when the window first appears: its size and
    // maximized state can change during the app's ShowWindow.
    a->rWin = WindowRadius(a);
    if (a->contentLive) UpdateSourceScale(a);
  } else if (a->contentLive && a->measureFailed) {
    UpdateSourceScale(a);
  }
  return a->frame.right > a->frame.left && a->frame.bottom > a->frame.top;
}

// ---------------------------------------------------------------------------
// Applying a frame
//
// Positions are not rounded, so the window moves smoothly between pixels, and
// at rest it is exactly the window's frame. The clip gives the content the
// window's rounded, anti-aliased corners.
// ---------------------------------------------------------------------------

static void ApplyLook(Slot* a, const Look& k) {
  a->cur = k;
  Overlay* o = a->ov;
  const double L = k.l - a->hostOrg.x;
  const double T = k.t - a->hostOrg.y;
  const double R = k.r - a->hostOrg.x > L + 2.0 ? k.r - a->hostOrg.x : L + 2.0;
  const double B = k.b - a->hostOrg.y > T + 2.0 ? k.b - a->hostOrg.y : T + 2.0;
  const double w = R - L;
  const double h = B - T;
  const double half = (w < h ? w : h) / 2.0;
  const float rr = (float)(k.radius < 0.0 ? 0.0 : (k.radius > half ? half : k.radius));

  IDCompositionRectangleClip* c = o->clip;
  c->SetLeft((float)L);
  c->SetTop((float)T);
  c->SetRight((float)R);
  c->SetBottom((float)B);
  c->SetTopLeftRadiusX(rr);
  c->SetTopLeftRadiusY(rr);
  c->SetTopRightRadiusX(rr);
  c->SetTopRightRadiusY(rr);
  c->SetBottomLeftRadiusX(rr);
  c->SetBottomLeftRadiusY(rr);
  c->SetBottomRightRadiusX(rr);
  c->SetBottomRightRadiusY(rr);

  // The content fills the rectangle. A move stretches it (niri also fades from
  // the window's old image); otherwise, when the two differ in shape (an
  // animation that took over another's), it is cropped to it.
  if (a->contentLive) {
    const double kx = w / a->srcW;
    const double ky = h / a->srcH;
    if (a->kind == kMove) {
      SetLayerTransform(o->contentLayer, kx, ky, L - a->srcX * kx, T - a->srcY * ky);
    } else {
      const double kk = kx > ky ? kx : ky;
      const double cx0 = a->srcX + (a->srcW - w / kk) / 2.0;
      const double cy0 = a->srcY + (a->srcH - h / kk) / 2.0;
      SetLayerTransform(o->contentLayer, kk, kk, L - cx0 * kk, T - cy0 * kk);
    }
  }
  SetBlobAlpha(o, (int)std::lround(255.0 * Clamp01(k.alpha)));
  g_dcomp->Commit();
}

// ---------------------------------------------------------------------------
// Motion
//
// Geometry runs from `from` to the target on the curve, or on the spring;
// opacity runs on its own fade, or with the geometry's progress. A late open
// runs faster (speed), so it ends when it would have without the delay.
// ---------------------------------------------------------------------------

static RECT ScaleRect(const RECT& r, double s) {
  const double cx = (r.left + r.right) / 2.0;
  const double cy = (r.top + r.bottom) / 2.0;
  const double hw = (r.right - r.left) * s / 2.0;
  const double hh = (r.bottom - r.top) * s / 2.0;
  return {(LONG)std::lround(cx - hw), (LONG)std::lround(cy - hh), (LONG)std::lround(cx + hw),
          (LONG)std::lround(cy + hh)};
}

static Look LookAt(const RECT& r, double radius, double alpha) {
  return {(double)r.left, (double)r.top, (double)r.right, (double)r.bottom, radius, alpha};
}

static const RECT& MotionTarget(Slot* a) {
  return HoldsCloak(a->kind) ? a->frame : a->closeTarget;
}

static bool ViaTaskbar(Slot* a) {
  return a->s.viaTaskbar && (a->kind == kMinimize || a->kind == kRestore);
}

// Where a fresh animation starts: an open or restore from the window at its
// popin size (or the taskbar), invisible; a close, hide, minimize or move from
// the window itself.
static Look FreshStart(Slot* a) {
  if (!IsOpenKind(a->kind)) return LookAt(a->frame, a->rWin, 1.0);
  if (ViaTaskbar(a)) return LookAt(TaskbarRect(a), 0.0, 0.0);
  return LookAt(ScaleRect(a->frame, a->m.scale), a->rWin, 0.0);
}

// Starts the motion at `from`, at rest.
static void StartMotion(Slot* a, const Look& from) {
  a->from = from;
  const RECT& to = MotionTarget(a);
  a->clockMs = 0.0;
  a->springP = a->springV = 0.0;
  a->springDone = false;
  const double travel = std::fmax(std::fmax(std::fabs(a->from.l - to.left), std::fabs(a->from.t - to.top)),
                                  std::fmax(std::fabs(a->from.r - to.right), std::fabs(a->from.b - to.bottom)));
  a->springPx = travel > 1.0 ? travel : 1.0;
}

static void BeginMotion(Slot* a) {
  if (!a->adopted) {
    StartMotion(a, FreshStart(a));
    return;
  }
  StartMotion(a, a->from);
  // A spring carries on at the speed of the animation it took over.
  const RECT& to = MotionTarget(a);
  const double dw = (to.right - to.left) - (a->from.r - a->from.l);
  if (std::fabs(dw) >= 1.0) a->springV = a->adoptVelPx / dw;
}

static void AdvanceMotion(Slot* a, double dtMs) {
  const double dt = dtMs * a->speed;
  a->clockMs += dt;
  if (!IsSpring(a->m.curve) || a->springDone) return;
  AdvanceSpring(a->m.curve, &a->springP, &a->springV, dt / 1000.0);
  // At rest within a quarter pixel, moving less than that per frame: the
  // overlay is where the window is, and the window can take over.
  if (std::fabs(1.0 - a->springP) * a->springPx <= 0.25 &&
      std::fabs(a->springV) * a->springPx <= 15.0) {
    a->springP = 1.0;
    a->springV = 0.0;
    a->springDone = true;
  }
}

static double MotionProgress(Slot* a) {
  if (IsSpring(a->m.curve)) return a->springP;
  return a->m.ms > 0 ? Ease(a->m.curve, a->clockMs / a->m.ms) : 1.0;
}

static bool MotionDone(Slot* a) {
  const bool moved = IsSpring(a->m.curve) ? a->springDone : a->clockMs >= a->m.ms;
  return moved && (a->m.fadeMs <= 0 || a->clockMs >= a->m.fadeMs);
}

static Look MotionLook(Slot* a, double radius, double alphaTo) {
  const RECT& to = MotionTarget(a);
  const double p = MotionProgress(a);
  const double f = a->m.fadeMs > 0 ? Ease(kAlmostLinear, a->clockMs / a->m.fadeMs) : Clamp01(p);
  return {Lerp(a->from.l, to.left, p),  Lerp(a->from.t, to.top, p),
          Lerp(a->from.r, to.right, p), Lerp(a->from.b, to.bottom, p),
          Lerp(a->from.radius, radius, p), Lerp(a->from.alpha, alphaTo, f)};
}

// How fast the motion's progress is changing, per second.
static double ProgressRate(Slot* a) {
  if (IsSpring(a->m.curve)) return a->springV * a->speed;  // 0 once done
  if (a->m.ms <= 0 || a->clockMs >= a->m.ms) return 0.0;
  const double x = a->clockMs / a->m.ms;
  const double h = 0.001;
  return (Ease(a->m.curve, x + h) - Ease(a->m.curve, x)) / h * 1000.0 / a->m.ms * a->speed;
}

// How fast the window's width is changing (px/s), for an animation that takes
// this one over.
static double WidthVelocity(Slot* a) {
  if (a->phase != kAnimate) return 0.0;
  const RECT& to = MotionTarget(a);
  return ProgressRate(a) * ((to.right - to.left) - (a->from.r - a->from.l));
}

// A move whose window got a new frame: the motion continues from where it is
// on screen towards the new frame, at its current speed, as Hyprland and niri
// retarget a window that moves again.
static void Retarget(Slot* a, const RECT& oldTo) {
  const double rate = ProgressRate(a);
  const double oldD[4] = {oldTo.left - a->from.l, oldTo.top - a->from.t, oldTo.right - a->from.r,
                          oldTo.bottom - a->from.b};
  StartMotion(a, a->cur);
  a->readyQpc = 0;  // at rest again only at the new frame
  // The mark expires (AnimationProtocol::kCloakMaxAgeMs), and a window can keep moving
  // for longer. Not if a close took the window over: it is not this slot's to mark.
  EnterCriticalSection(&g_cloakLock);
  if (a->key.load()) MarkAnimationCloak(a->target);
  LeaveCriticalSection(&g_cloakLock);
  // The spring's new rate keeps the edge that travels farthest at its speed.
  const RECT& to = a->frame;
  const double d[4] = {to.left - a->from.l, to.top - a->from.t, to.right - a->from.r,
                       to.bottom - a->from.b};
  int e = 0;
  for (int i = 1; i < 4; i++) {
    if (std::fabs(d[i]) > std::fabs(d[e])) e = i;
  }
  if (IsSpring(a->m.curve) && std::fabs(d[e]) >= 1.0) a->springV = rate * oldD[e] / d[e];
}

// Whether the app has drawn its window. Signals, strongest first: the app
// lifted its own cloak (Chromium and other DirectComposition apps), the UI
// thread painted and has nothing left to paint, or the window has no pending
// paint and has been shown for a moment (apps drawing with DirectX).
static bool IsReady(Slot* a, long long now) {
  if (a->kind == kRestore) return true;
  const double elapsed = QpcToMs(now - a->requestQpc);
  if (elapsed >= a->s.maxWaitMs) return true;
  if (a->appCloak.load() == 1) return false;
  if (a->appUncloaked.load()) return true;
  RECT ur;
  if (GetUpdateRect(a->target, &ur, FALSE)) return false;
  if (a->paintDone.load()) return true;
  const long long lp = a->lastPaint.load();
  if (lp) return QpcToMs(now - lp) >= 50.0;
  return a->shownQpc && QpcToMs(now - a->shownQpc) >= 40.0;
}

// The overlay shows a closing window's image: the window is cloaked under it,
// and the hook goes on. False if the hook has given up waiting.
static bool CoverClosing(Slot* a) {
  int expected = kGateWaiting;
  if (!a->gate.compare_exchange_strong(expected, kGateCovered)) return false;
  if (SetCloak(a->target, true)) {
    a->cloakedByUs.store(true);
    // Taken over while opening: the cloak hides it now.
    if (a->transparent.load()) MakeOpaque(a->target);
  }
  a->phase = kAnimate;
  // DWM keeps drawing a minimized window's last frame in its thumbnails (the
  // taskbar's previews need it), so a minimize goes ahead now: the app is not
  // held, and a restore can continue this animation. A hidden window keeps its
  // frame only for some apps (File Explorer's turns into DWM's placeholder at
  // once), so a hide waits, as a close does, until the content is gone.
  if (a->kind == kMinimize) a->key.store(nullptr);
  SetEvent(a->gateEvent);
  return true;
}

// Ends the slot's hold on its window: an opening or moving one is given back,
// a hook still waiting for a closing one to be covered goes on without.
static void LetGo(Slot* a) {
  if (HoldsCloak(a->kind)) {
    HandBack(a);
    return;
  }
  int expected = kGateWaiting;
  a->gate.compare_exchange_strong(expected, kGateFailed);
  SetEvent(a->gateEvent);
}

// Reports the content gone (see Slot::showingContent) once DWM has applied
// its release. Called a frame after ReleaseContent, by when it has, so the
// wait costs nothing; at once when the slot ends.
static void SettleContentRelease(Slot* a) {
  if (a->contentLive || !a->showingContent.load()) return;
  g_dcomp->WaitForCommitCompletion();
  a->showingContent.store(false);
  SetEvent(a->contentEvent);
}

static void ReleaseContent(Slot* a) {
  if (a->ov && a->contentLive) {
    ClearLayerThumb(a->ov->contentLayer);
    g_dcomp->Commit();
  }
  a->contentLive = false;
  a->contentSize = {};
}

// ---------------------------------------------------------------------------
// Slot lifecycle on the animation thread
// ---------------------------------------------------------------------------

static void FinishSlot(Slot* a) {
  // An opening or moving window is back before its overlay goes; a closing one
  // only goes on once its content is gone (see Slot::showingContent).
  if (HoldsCloak(a->kind)) LetGo(a);
  ReleaseContent(a);
  SettleContentRelease(a);
  ReleaseOverlay(a->ov);
  a->ov = nullptr;
  if (!HoldsCloak(a->kind)) LetGo(a);
  if (a->transparent.load()) EndTransparency(a->target);
  if (a->startQpc) {
    Wh_Log(L"%s done: %d frames, max step %.2f ms, total %.0f ms", KindName(a->kind),
           a->frames, a->maxStepMs, QpcToMs(QpcNow() - a->requestQpc));
  }
  a->key.store(nullptr);
  // Parked until any hook still holding the slot lets go; never picked up again.
  a->state.store(kClaimed);
  UnrefSlot(a);
}

// A running animation of the same window that this one continues from: a
// close of a window that is still opening or moving (the hook took it over),
// or an open or restore of one that is still closing, hiding or minimizing.
static Slot* FindDonor(Slot* a) {
  if (a->kind == kMove) return nullptr;
  for (Slot& b : g_slots) {
    if (&b == a || b.state.load() != kActive || b.target != a->target || !b.ov) continue;
    if (IsOpenKind(a->kind) ? !HoldsCloak(b.kind) : TakenOver(&b)) return &b;
  }
  return nullptr;
}

// Takes over the donor's overlay, live content, current look and speed, and
// ends it.
static void Adopt(Slot* a, Slot* donor) {
  a->ov = donor->ov;
  donor->ov = nullptr;
  a->hostOrg = donor->hostOrg;
  if (donor->contentLive) {
    donor->contentLive = false;
    a->contentLive = true;
    a->contentSize = donor->contentSize;
    a->showingContent.store(donor->showingContent.exchange(false));
  }
  a->from = donor->cur;
  a->cur = donor->cur;
  a->adoptVelPx = WidthVelocity(donor);
  a->adopted = true;
  Wh_Log(L"%s continues the %s animation", KindName(a->kind), KindName(donor->kind));
  FinishSlot(donor);
}

static bool StartSlot(Slot* a) {
  HWND h = a->target;
  const bool opening = IsOpenKind(a->kind);
  a->phase = opening ? kWaitShown : (a->kind == kMove ? kAnimate : kCover);
  a->m = opening ? a->s.in : (a->kind == kMove ? a->s.move : a->s.out);
  a->startQpc = QpcNow();
  if (!IsWindow(h)) return false;
  if (!ReadFrame(a, true)) return false;

  MONITORINFO mi = {sizeof(mi), {}, {}, 0};
  if (!GetMonitorInfoW(MonitorFromRect(&a->frame, MONITOR_DEFAULTTONEAREST), &mi)) {
    return false;
  }

  if (Slot* donor = FindDonor(a)) Adopt(a, donor);

  AnswerSentMessages();
  if (!a->ov) {
    a->ov = AcquireOverlay();
    if (!a->ov) return false;
    // The host covers the window's monitor. It is only moved when that
    // changes, and it is shown (topmost) with a single call once the first
    // frame is set.
    RECT hostRect;
    UnionRect(&hostRect, &mi.rcMonitor, &a->frame);
    if (!EqualRect(&hostRect, &a->ov->hostRect)) {
      SetWindowPos(a->ov->host, nullptr, hostRect.left, hostRect.top,
                   hostRect.right - hostRect.left, hostRect.bottom - hostRect.top,
                   SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOREDRAW);
      a->ov->hostRect = hostRect;
    }
    a->hostOrg = {hostRect.left, hostRect.top};
  }
  const UINT dpi = GetDpiForWindow(a->ov->host);
  a->scale = dpi ? dpi / 96.0 : 1.0;
  a->rWin = WindowRadius(a);
  a->closeTarget = ViaTaskbar(a) && !opening ? TaskbarRect(a) : ScaleRect(a->frame, a->m.scale);
  a->closeRadius = ViaTaskbar(a) ? 0.0 : a->rWin;

  AnswerSentMessages();
  // The window's live content. Its thumbnail is made in UpdateSourceScale,
  // once the source size is known. Without it there is nothing to animate:
  // no stand-in is ever shown.
  a->contentLive = true;
  UpdateSourceScale(a);
  if (!a->contentLive) return false;
  a->showingContent.store(true);

  a->lastStepQpc = QpcNow();
  BeginMotion(a);
  if (!a->adopted) {
    // An open starts invisible; a close starts on the window's exact image,
    // and the window is only cloaked once that is on screen.
    ApplyLook(a, a->from);
  } else if (!opening) {
    // Taken over from an opening window, which this overlay already covers.
    if (!CoverClosing(a)) return false;
  }
  AnswerSentMessages();
  if (a->kind == kMove) {
    // Right above the window, so it stays under the windows that are over it,
    // and the hand-off changes nothing on screen.
    HWND above = GetWindow(h, GW_HWNDPREV);
    if (above == a->ov->host) above = GetWindow(above, GW_HWNDPREV);
    const bool topmost = (GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (!topmost) {
      SetWindowPos(a->ov->host, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    SetWindowPos(a->ov->host, above ? above : HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
  } else {
    SetWindowPos(a->ov->host, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
  }
  wchar_t cls[64] = L"";
  GetClassNameW(h, cls, 64);
  Wh_Log(L"%s start: setup %.2f ms, %ldx%ld, radius %.1f, dpi %u, class %s", KindName(a->kind),
         QpcToMs(QpcNow() - a->startQpc), a->frame.right - a->frame.left,
         a->frame.bottom - a->frame.top, a->rWin, dpi, cls);
  return true;
}

// Ends an open or a move: the real window is uncloaked under the overlay,
// which shows exactly its image, and which StepSlot then takes away. A close
// that takes the window over at this very moment has it instead.
static int Reveal(Slot* a) {
  if (!HandBack(a)) return kStepHolding;
  a->phase = kHandoff;
  return kStepAnimating;
}

static int StepOpen(Slot* a, long long now, double dtMs) {
  HWND h = a->target;
  const bool shown = IsWindowVisible(h) && !IsIconic(h);
  const bool wasAnimating = a->phase == kAnimate;

  if (a->phase == kWaitShown) {
    if (!shown) {
      if (QpcToMs(now - a->startQpc) > 1000) return kStepDone;
      return kStepWaiting;
    }
    a->shownQpc = now;
    ReadFrame(a, true);
    a->phase = a->kind == kOpen && !a->adopted ? kWaitReady : kAnimate;
    BeginMotion(a);
  }

  // Some apps hide their window once while starting up and show it again.
  // That is not the end of the launch; wait a little for it to come back.
  if (!shown) {
    if (IsIconic(h)) return kStepDone;
    if (!a->hiddenSince) a->hiddenSince = now;
    if (QpcToMs(now - a->hiddenSince) > 1000) return kStepDone;
    return kStepHolding;
  }
  a->hiddenSince = 0;
  ReadFrame(a, false);
  if (!a->contentLive) return Reveal(a);
  if (!a->readyQpc && IsReady(a, now)) a->readyQpc = now;

  if (a->phase == kWaitReady) {
    if (!a->readyQpc) return kStepHolding;  // nothing on screen yet
    // The animation's time runs from when the window was shown, so an app
    // that draws late gets only what is left of it (played faster), and one
    // that draws after that appears at once: never later than it would
    // without the mod.
    const double total = a->m.ms > a->m.fadeMs ? a->m.ms : a->m.fadeMs;
    const double left = total - QpcToMs(now - a->shownQpc);
    a->speed = left > total * 0.01 ? total / left : 1e6;
    a->phase = kAnimate;
    BeginMotion(a);
  } else if (wasAnimating) {
    AdvanceMotion(a, dtMs);
  }

  ApplyLook(a, MotionLook(a, a->rWin, 1.0));
  if (!MotionDone(a)) return kStepAnimating;
  if (!a->readyQpc) return kStepHolding;
  Wh_Log(L"%s reveal: shown at %.0f ms, ready at %.0f ms, revealed at %.0f ms",
         KindName(a->kind), QpcToMs(a->shownQpc - a->requestQpc),
         QpcToMs(a->readyQpc - a->requestQpc), QpcToMs(now - a->requestQpc));
  return Reveal(a);
}

static int StepClose(Slot* a, double dtMs) {
  // Asked to by a hook that cannot wait any longer, or destroyed by a path the
  // hooks do not hold: drop the content at once, which ends the animation.
  if (a->contentLive && (a->dropContent.load() || !IsWindow(a->target))) {
    Wh_Log(L"%s: content dropped (%s)", KindName(a->kind), a->dropContent.load() ? L"asked" : L"window gone");
    ReleaseContent(a);
  }
  if (!a->contentLive) return a->showingContent.load() ? kStepAnimating : kStepDone;
  const bool wasAnimating = a->phase == kAnimate;
  if (a->phase == kCover) {
    if (++a->coverFrames < 2) return kStepAnimating;
    if (!CoverClosing(a)) return kStepDone;
  }
  if (wasAnimating) AdvanceMotion(a, dtMs);
  const Look k = MotionLook(a, a->closeRadius, 0.0);
  ApplyLook(a, k);
  if (k.alpha <= 0.0 || MotionDone(a)) {
    // Faded out: the window may go once DWM has taken its image off screen.
    ReleaseContent(a);
    a->key.store(nullptr);
  }
  return kStepAnimating;
}

static int StepMove(Slot* a, long long now, double dtMs) {
  if (!IsWindowVisible(a->target) || IsIconic(a->target)) return kStepDone;
  const RECT before = a->frame;
  ReadFrame(a, false);
  if (!EqualRect(&before, &a->frame)) {
    Retarget(a, before);
    a->moved = true;
  } else {
    AdvanceMotion(a, dtMs);
  }
  // A resized app hands DWM its new size when it next draws.
  if (a->moved) UpdateSourceScale(a);
  if (!a->contentLive) return Reveal(a);
  ApplyLook(a, MotionLook(a, a->rWin, 1.0));
  // The window is moved right after it is covered; one that is not (the move
  // was refused, or changed nothing) is given back as it is.
  if (!a->moved) return QpcToMs(now - a->startQpc) > 250 ? Reveal(a) : kStepAnimating;
  if (!MotionDone(a)) return kStepAnimating;
  // At rest: handed back once the app has drawn its new size (the real window
  // would show its old drawing unstretched), or after half a second.
  if (!a->readyQpc) a->readyQpc = now;
  const bool drawn = std::fabs(a->drawnW - a->winSize.cx) <= 2.0 &&
                     std::fabs(a->drawnH - a->winSize.cy) <= 2.0;
  if (!drawn && QpcToMs(now - a->readyQpc) < 500) return kStepHolding;
  return Reveal(a);
}

static int StepSlot(Slot* a, long long now) {
  SettleContentRelease(a);
  const double dtMs = QpcToMs(now - a->lastStepQpc);
  a->lastStepQpc = now;
  if (!HoldsCloak(a->kind)) return StepClose(a, dtMs);

  if (a->dropContent.load() || !IsWindow(a->target)) return kStepDone;
  if (a->phase == kHandoff) {
    // The overlay stays up for two compositions, so the real window is on
    // screen underneath it before it goes.
    if (++a->handoffFrames >= 2 || !ReadFrame(a, false)) return kStepDone;
    ApplyLook(a, LookAt(a->frame, a->rWin, 1.0));
    return kStepAnimating;
  }
  if (TakenOver(a)) {
    if (!a->takenOverQpc) a->takenOverQpc = now;
    return QpcToMs(now - a->takenOverQpc) > 250 ? kStepDone : kStepHolding;
  }
  return a->kind == kMove ? StepMove(a, now, dtMs) : StepOpen(a, now, dtMs);
}

static void PumpMessages() {
  MSG msg;
  // Bounded, so that no message can keep this thread from its next frame.
  for (int i = 0; i < 32 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); i++) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
}

// Answers messages that other threads of the app are waiting on. When the app
// activates a window, Windows sends messages to every top-level window of the
// process, the overlay's included, and the app's ShowWindow waits for the
// replies; this keeps it from waiting on the overlay's setup.
static void AnswerSentMessages() {
  MSG msg;
  PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
}

// Frame pacing. DwmFlush blocks until the next composition but cannot wake
// for messages, so it runs on a separate thread that owns no windows and
// signals each frame. The animation thread waits for that signal and for its
// messages at the same time, and so never keeps the app waiting.
static HANDLE g_vsyncThread = nullptr;
static HANDLE g_vsyncRun = nullptr;    // manual reset: set while animating
static HANDLE g_frameEvent = nullptr;  // auto reset: one per composed frame

// When the last composition finished and how long a refresh takes, recorded by
// the vsync thread, so that the animation thread can predict when its frame
// will be on screen without asking DWM (a synchronous call) every frame.
static std::atomic<long long> g_lastComposeQpc{0};
static std::atomic<long long> g_refreshQpc{0};

static void RefreshPeriod() {
  DWM_TIMING_INFO ti = {};
  ti.cbSize = sizeof(ti);
  if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) && ti.qpcRefreshPeriod) {
    g_refreshQpc.store((long long)ti.qpcRefreshPeriod);
  }
}

static DWORD WINAPI VsyncThreadProc(void*) {
  long long lastPeriodCheck = 0;
  while (!g_unloading.load()) {
    WaitForSingleObject(g_vsyncRun, INFINITE);
    if (g_unloading.load()) break;
    if (FAILED(DwmFlush())) Sleep(8);
    const long long now = QpcNow();
    g_lastComposeQpc.store(now);
    if (QpcToMs(now - lastPeriodCheck) > 1000) {
      RefreshPeriod();
      lastPeriodCheck = now;
    }
    SetEvent(g_frameEvent);
  }
  return 0;
}

// When the frame being prepared will be shown: the composition after the last
// one, on the refresh cadence. Falls back to now when the cadence is unknown.
static long long PresentTime() {
  const long long now = QpcNow();
  const long long last = g_lastComposeQpc.load();
  const long long period = g_refreshQpc.load();
  if (!last || period <= 0 || now - last > 4 * period) return now;
  return last + ((now - last) / period + 1) * period;
}

static bool EnsureVsyncThread() {
  if (g_vsyncThread) return true;
  if (!g_vsyncRun) g_vsyncRun = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_frameEvent) g_frameEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (!g_vsyncRun || !g_frameEvent) return false;
  g_vsyncThread = CreateThread(nullptr, 0, VsyncThreadProc, nullptr, 0, nullptr);
  return g_vsyncThread != nullptr;
}

static bool HasSlotIn(int state) {
  for (Slot& a : g_slots) {
    if (a.state.load() == state) return true;
  }
  return false;
}

// Lets the app finish showing a window before doing any window work.
static void YieldToShows() {
  for (int i = 0; i < 20 && HasSlotIn(kShowing) && !g_unloading.load(); i++) {
    AnswerSentMessages();
    Sleep(1);
  }
  AnswerSentMessages();
}

// Whether a window has been visible, though cloaked, for a frame. Overlay work
// while the app is showing a window competes with it for the window manager's
// lock and measurably slows it down, and the app's call has normally returned by
// then (File Explorer's can take 150 ms).
static bool ShowSettled(Slot* a, long long now) {
  if (!IsWindowVisible(a->target) || IsIconic(a->target)) return false;
  // An app that has asked for its uncloak by now is still cloaked: it was only noted.
  if (!a->cloakedByUs.load() && a->appCloak.load() == -1 && !a->transparent.load()) return false;
  if (!a->visibleSince) a->visibleSince = now;
  return QpcToMs(now - a->visibleSince) >= 16.0;
}

// Done once per process, after it creates its first app window: the first
// window creation on a thread and the composition device are the expensive
// parts of an animation and would otherwise delay its first frame. It waits
// for the app to settle first and steps aside whenever the app is showing a
// window, so it never competes with the app's own startup. If the app shows
// its window before this has run, that animation simply sets things up itself.
static void Prewarm() {
  const long long q0 = QpcNow();
  if (WaitForSingleObject(g_wakeEvent, 50) == WAIT_OBJECT_0) SetEvent(g_wakeEvent);
  if (g_unloading.load() || HasSlotIn(kPending)) return;
  YieldToShows();
  Overlay* o = AcquireOverlay();
  if (!o) return;
  ReleaseOverlay(o);
  EnsureVsyncThread();
  Wh_Log(L"prewarm: %.2f ms", QpcToMs(QpcNow() - q0));
}

// The animation thread's message-only window. Other processes' copies of the
// mod find it by its class and process (FindAnimator): it tells them that the
// mod runs here, and they ask it (kMoveRequestMsg, wParam the window, sent) to
// cover one of this process's windows before they move it.
//
// Covering waits for DWM, a frame or so. MultiWM therefore first posts
// kPrepareMoveMsg (wParam the window) for every window a layout is about to
// move, so that all apps cover theirs at the same time, each with one wait. It
// is only a hint: the request that follows decides, and a window that is not
// moved after all is soon given back (StepMove).
static const UINT kMoveRequestMsg = WM_APP + 1;
// Explorer is about to show the frame of a Store app (AnnounceOpen).
static const UINT kOpenRequestMsg = WM_APP + 3;
// The answers to a move request. Preparing: this thread is busy, ask again.
enum MoveAnswer { kMoveUncovered, kMoveCovered, kMovePreparing };
// Set while this thread steps or starts animations. A request can arrive then
// (see AnswerSentMessages); its work must not nest.
static bool g_inSlotWork = false;
static void CoverForMove(HWND animator, HWND h);
static bool IsCovered(HWND h);
static void AnimateStoreOpen(HWND h);

static LRESULT CALLBACK AnimatorWndProc(HWND w, UINT msg, WPARAM wParam, LPARAM lParam) {
  if (msg == kMoveRequestMsg || msg == AnimationProtocol::kPrepareMoveMsg) {
    if (g_inSlotWork) return kMovePreparing;
    g_inSlotWork = true;
    CoverForMove(w, (HWND)wParam);
    g_inSlotWork = false;
    return IsCovered((HWND)wParam) ? kMoveCovered : kMoveUncovered;
  }
  if (msg == kOpenRequestMsg) {
    AnimateStoreOpen((HWND)wParam);
    return IsCovered((HWND)wParam) ? kMoveCovered : kMoveUncovered;
  }
  return DefWindowProcW(w, msg, wParam, lParam);
}

static HWND FindAnimator(DWORD pid) {
  HWND w = nullptr;
  while ((w = FindWindowExW(HWND_MESSAGE, w, AnimationProtocol::kAnimatorClass, nullptr))) {
    DWORD owner = 0;
    if (GetWindowThreadProcessId(w, &owner) && owner == pid) break;
  }
  return w;
}

static void RegisterWindowClass(PCWSTR name, WNDPROC proc) {
  WNDCLASSEXW wc = {sizeof(wc)};
  wc.lpfnWndProc = proc;
  wc.hInstance = g_module;
  wc.lpszClassName = name;
  RegisterClassExW(&wc);
}

static void CloseHandleAndClear(HANDLE& h) {
  if (h) CloseHandle(h);
  h = nullptr;
}

// Everything this thread makes (window classes, windows, the pacing thread,
// the composition device) it also takes down before it ends.
static DWORD WINAPI AnimThreadProc(void*) {
  t_bypass = true;
  // The overlay never takes input. Without this, the thread's first window
  // creates an IME window and initializes text services, which loads DLLs
  // under the loader lock at the very moment the app is showing its window.
  ImmDisableIME(GetCurrentThreadId());
  SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  RegisterWindowClass(kOverlayClass, OverlayWndProc);
  RegisterWindowClass(AnimationProtocol::kAnimatorClass, AnimatorWndProc);
  Prewarm();
  const HWND animator = CreateWindowExW(0, AnimationProtocol::kAnimatorClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                        nullptr, g_module, nullptr);

  bool pacing = false;
  while (!g_unloading.load()) {
    bool animating = false;
    bool holding = false;
    bool waiting = false;
    // One timestamp for every window this frame, as niri does: the moment the
    // frame will be on screen, so frames stay evenly spaced even when this
    // loop runs late.
    const long long frameTime = PresentTime();
    g_inSlotWork = true;
    for (Slot& a : g_slots) {
      int st = a.state.load(std::memory_order_acquire);
      if (const long long since = a.leaving.load()) {
        holding = true;
        if (!IsWindow(a.target) || QpcToMs(QpcNow() - since) > 1000) FinishLeaving(&a);
      }
      if (st == kShowing) {
        // Not shown after all (an app can refuse a restore), or taken over by a close.
        if (!a.key.load() || (!a.visibleSince && QpcToMs(QpcNow() - a.requestQpc) > 1000)) {
          FinishSlot(&a);
          continue;
        }
        waiting = true;
        if (!ShowSettled(&a, QpcNow())) continue;
        a.state.store(st = kPending);
      }
      if (st == kPending) {
        a.state.store(kActive);
        if (!StartSlot(&a)) {
          FinishSlot(&a);
          continue;
        }
        st = kActive;
      }
      if (st != kActive) continue;
      const long long t0 = QpcNow();
      const int r = StepSlot(&a, frameTime);
      const double cost = QpcToMs(QpcNow() - t0);
      if (cost > a.maxStepMs) a.maxStepMs = cost;
      a.frames++;
      if (r == kStepDone) {
        FinishSlot(&a);
      } else if (r == kStepAnimating) {
        animating = true;
      } else if (r == kStepWaiting) {
        waiting = true;
      } else {
        holding = true;
      }
    }
    g_inSlotWork = false;
    PumpMessages();

    if (animating && EnsureVsyncThread()) {
      if (!pacing) {
        SetEvent(g_vsyncRun);
        pacing = true;
      }
      // One step per composed frame; messages are answered while waiting.
      HANDLE handles[2] = {g_frameEvent, g_wakeEvent};
      for (;;) {
        const DWORD r = MsgWaitForMultipleObjects(2, handles, FALSE, 50, QS_ALLINPUT);
        if (r != WAIT_OBJECT_0 + 2 || g_unloading.load()) break;
        PumpMessages();
      }
      continue;
    }
    if (pacing) {
      ResetEvent(g_vsyncRun);
      pacing = false;
    }
    if (animating) {
      if (FAILED(DwmFlush())) Sleep(8);  // no pacing thread: fall back
      continue;
    }
    // Waiting for a window to become visible polls briefly; holding for a
    // slow app is event driven (paint completion and the app's own uncloak
    // wake this thread at once).
    MsgWaitForMultipleObjects(1, &g_wakeEvent, FALSE, waiting ? 1 : (holding ? 16 : INFINITE),
                              QS_ALLINPUT);
  }

  for (Slot& a : g_slots) {
    const int st = a.state.load();
    if (st == kShowing || st == kPending || st == kActive) FinishSlot(&a);
  }
  if (animator) DestroyWindow(animator);
  DestroyOverlays();
  UnregisterClassW(AnimationProtocol::kAnimatorClass, g_module);
  UnregisterClassW(kOverlayClass, g_module);
  if (g_vsyncThread) {
    SetEvent(g_vsyncRun);  // it sees g_unloading
    WaitForSingleObject(g_vsyncThread, INFINITE);
  }
  CloseHandleAndClear(g_vsyncThread);
  CloseHandleAndClear(g_vsyncRun);
  CloseHandleAndClear(g_frameEvent);
  return 0;
}
// WHAM@5 transform 29: guard-close
#endif // WHAM_ONCE_E9A9BC21E5DB2A1FD4FDECCC
// WHAM@5 end-transform 29
// WHAM@5 end 22

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static int CurveSetting(PCWSTR name, int fallback) {
  PCWSTR value = Wh_GetStringSetting(name);
  const int index = CurveIndex(value, fallback);
  Wh_FreeStringSetting(value);
  return index;
}

static Motion CustomMotion(PCWSTR scale, PCWSTR curve, int curveFallback, PCWSTR duration,
                           PCWSTR fade) {
  Motion m;
  m.scale = ClampInt(Wh_GetIntSetting(scale), 10, 100) / 100.0;
  m.curve = CurveSetting(curve, curveFallback);
  m.ms = ClampInt(Wh_GetIntSetting(duration), 0, 3000);
  m.fadeMs = ClampInt(Wh_GetIntSetting(fade), 0, 3000);
  return m;
}

static void LoadSettings() {
  Settings s;
  s.open = Wh_GetIntSetting(L"openAnimation") != 0;
  s.close = Wh_GetIntSetting(L"closeAnimation") != 0;
  s.minimizeRestore = Wh_GetIntSetting(L"minimizeRestore") != 0;
  PCWSTR minimizeStyle = Wh_GetStringSetting(L"minimizeStyle");
  s.viaTaskbar = wcscmp(minimizeStyle, L"taskbar") == 0;
  Wh_FreeStringSetting(minimizeStyle);
  s.moves = Wh_GetIntSetting(L"windowMoves") != 0;
  s.hideAsClose = Wh_GetIntSetting(L"hideAsClose") != 0;
  s.dialogs = Wh_GetIntSetting(L"animateDialogs") != 0;
  s.maxWaitMs = ClampInt(Wh_GetIntSetting(L"maxWait"), 0, 8000);  // below AnimationProtocol::kCloakMaxAgeMs
  s.cornerRadius = ClampInt(Wh_GetIntSetting(L"cornerRadius"), 0, 64);
  PCWSTR preset = Wh_GetStringSetting(L"preset");
  if (wcscmp(preset, L"niri") == 0) {
    // niri's window-open, window-close and window-movement defaults.
    s.in = {0.5, kEaseOutExpo, 150, 0};
    s.out = {0.8, kEaseOutQuad, 150, 0};
    s.move = {1.0, kNiriSpring, 0, 0};
  } else if (wcscmp(preset, L"custom") == 0) {
    s.in = CustomMotion(L"custom.openScale", L"custom.openCurve", kSpring, L"custom.openDuration",
                        L"custom.fadeInDuration");
    s.out = CustomMotion(L"custom.closeScale", L"custom.closeCurve", kLinear,
                         L"custom.closeDuration", L"custom.fadeOutDuration");
    s.move = {1.0, CurveSetting(L"custom.moveCurve", kSpring),
              ClampInt(Wh_GetIntSetting(L"custom.moveDuration"), 0, 3000), 0};
  } else {
    // Hyprland's defaults: windowsIn (spring "easy", popin 87%), windowsOut
    // (speed 1.49, linear, popin 87%), fadeIn (1.73), fadeOut (1.46) and
    // windowsMove (spring "easy"; as a bezier, the windows leaf's speed 4.79,
    // the Custom move duration's default).
    s.in = {0.87, kSpring, 0, 173};
    s.out = {0.87, kLinear, 149, 146};
    s.move = {1.0, kSpring, 0, 0};
  }
  Wh_FreeStringSetting(preset);
  // A spring has no duration; what needs one uses its settling time.
  for (Motion* m : {&s.in, &s.out, &s.move}) {
    if (IsSpring(m->curve)) m->ms = SpringSettleMs(m->curve);
  }

  AcquireSRWLockExclusive(&g_settingsLock);
  g_settings = s;
  ReleaseSRWLockExclusive(&g_settingsLock);
  g_anyEnabled.store(s.open || s.close || s.moves, std::memory_order_relaxed);
}

// ---------------------------------------------------------------------------
// Which windows animate
// ---------------------------------------------------------------------------

static const wchar_t* const kExcludedClasses[] = {
    L"Windows.UI.Core.CoreWindow",
    L"Microsoft.UI.Content.PopupWindowSiteBridge",
    L"XamlExplorerHostIslandWindow",
    L"Windows.UI.Composition.DesktopWindowContentBridge",
    L"Shell_TrayWnd",
    L"Shell_SecondaryTrayWnd",
    L"NotifyIconOverflowWindow",
    L"Progman",
    L"WorkerW",
    L"TaskListThumbnailWnd",
    L"MultitaskingViewFrame",
    L"ForegroundStaging",
    L"#32768",
    L"Ghost",
    L"MsoSplash",
    L"CEF-OSC-WIDGET",
    kOverlayClass,
};

// A caption, or a sizing border with minimize or maximize: an app's window.
static bool HasAppFrame(LONG style) {
  return (style & WS_CAPTION) == WS_CAPTION ||
         ((style & WS_THICKFRAME) && (style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX)));
}

// `cloaks` are the kinds of cloak (DWM_CLOAKED_*) it may have.
static bool IsCandidate(HWND h, const Settings& s, DWORD cloaks) {
  if (g_overlayBlocked.load()) return false;
  DWORD pid = 0;
  if (!GetWindowThreadProcessId(h, &pid) || pid != g_pid) return false;
  const LONG style = GetWindowLongW(h, GWL_STYLE);
  if (style & WS_CHILD) return false;
  const LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
  if (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) return false;
  if (!HasAppFrame(style)) return false;
  if (!s.dialogs) {
    HWND owner = GetWindow(h, GW_OWNER);
    if (owner && IsWindowVisible(owner)) return false;
  }
  wchar_t cls[96] = L"";
  if (!GetClassNameW(h, cls, 96)) return false;
  if (!s.dialogs && wcscmp(cls, L"#32770") == 0) return false;
  for (const wchar_t* c : kExcludedClasses) {
    if (wcscmp(cls, c) == 0) return false;
  }
  if (!IsIconic(h)) {
    RECT r;
    if (!GetWindowRect(h, &r) || r.right - r.left < 160 || r.bottom - r.top < 100) {
      return false;
    }
  }
  // A window cloaked by the shell lives on another virtual desktop; one that
  // is cloaked when it goes away is not on screen to begin with.
  return (GetCloakedFlags(h) & ~cloaks) == 0;
}

using RtlDllShutdownInProgress_t = BOOLEAN(NTAPI*)();
static RtlDllShutdownInProgress_t g_shutdownInProgress = nullptr;

// ---------------------------------------------------------------------------
// Open: cloak before the window becomes visible. The animation thread takes
// over once the window has been visible for a frame (ShowSettled).
// ---------------------------------------------------------------------------

static void CloakForOpen(Slot* a) {
  HWND h = a->target;
  if (GetCloakedFlags(h) & DWM_CLOAKED_APP) {
    // Chromium and friends cloak their window until the first frame; their
    // own uncloak becomes our ready signal. It may already have been recorded.
    int none = -1;
    a->appCloak.compare_exchange_strong(none, 1);
  } else if (SetCloak(h, true)) {
    a->cloakedByUs.store(true);
  } else {
    ClearAnimationCloak(h);
  }
}

// `h` is about to be shown, or restored from minimized.
static void AnimateOpen(HWND h) {
  const Settings s = GetSettings();
  const int kind = IsWindowVisible(h) ? kRestore : kOpen;
  if (!s.open || (kind == kRestore && !s.minimizeRestore)) return;
  if (FindSlot(h) || !IsCandidate(h, s, DWM_CLOAKED_APP) || !EnsureAnimThread()) return;
  Slot* a = ClaimSlot(h, kind, s);
  if (!a) return;
  // Marked before the cloak, so a window manager reacting to the cloak or the
  // show already sees the mark. GiveBackWindow clears it.
  MarkAnimationCloak(h);
  CloakForOpen(a);
  SetTransitionsDisabled(h, true);
  a->state.store(kShowing);
  Wake();
}

// Explorer is about to uncloak `h`, the frame of a Store app, for the first time.
static void AnimateStoreOpen(HWND h) {
  const Settings s = GetSettings();
  if (!s.open || g_unloading.load() || !IsWindowVisible(h) || IsIconic(h)) return;
  if (FindSlot(h) || !IsCandidate(h, s, DWM_CLOAKED_SHELL)) return;
  Slot* a = ClaimSlot(h, kOpen, s);
  if (!a) return;
  if (MakeTransparent(h)) a->transparent.store(true);
  // Explorer waits a moment only. If it went on, the app is on screen already.
  if (!a->transparent.load() || !(GetCloakedFlags(h) & DWM_CLOAKED_SHELL)) {
    FinishSlot(a);
    return;
  }
  SetTransitionsDisabled(h, true);
  a->state.store(kShowing);
  Wake();
}

// ---------------------------------------------------------------------------
// Close: let the overlay take over the window's image, hold the window until
// its image has faded out, then let it really go away.
// ---------------------------------------------------------------------------

// Waits for the overlay while still answering messages other threads send to
// this one (posted messages stay queued). Other apps' broadcasts and DWM never
// wait on a closing window, and nothing runs that the app did not already
// allow by making cross-thread calls.
static void WaitAnsweringSent(HANDLE ev, ULONGLONG end) {
  for (;;) {
    const ULONGLONG now = GetTickCount64();
    if (now >= end) return;
    const DWORD r = MsgWaitForMultipleObjectsEx(1, &ev, (DWORD)(end - now), QS_SENDMESSAGE, 0);
    if (r != WAIT_OBJECT_0 + 1) return;
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
  }
}

// A window must not die while the overlay shows its live content (see
// Slot::showingContent). Waits until `deadline` (a tick count) for the content
// to fade out, then has it dropped at once.
static void WaitForContentGone(Slot* a, ULONGLONG deadline) {
  if (!a->showingContent.load()) return;
  WaitAnsweringSent(a->contentEvent, deadline);
  if (!a->showingContent.load()) return;
  Wh_Log(L"%s: window going away, its content dropped", KindName(a->kind));
  a->dropContent.store(true);
  Wake();
  WaitAnsweringSent(a->contentEvent, GetTickCount64() + 100);
}

// How long a window is held at most: until its image has faded, plus the
// overlay's setup.
static ULONGLONG HoldDeadline(const Settings& s) {
  return GetTickCount64() + 300 + FadeOutMs(s);
}

// A minimized window can still be on screen in an animation: a minimize lets
// the app go on as soon as the overlay covers the window, and an app may then
// destroy it. The destroy waits for the image to fade out, as a close would
// have; an opening window's image is dropped at once. (A visible window's
// destroy is animated as a close, and a hide is held until its image faded.)
static void WaitForContentRelease(HWND h) {
  if (g_activeSlots.load(std::memory_order_relaxed) == 0) return;
  if (IsWindowVisible(h) && !IsIconic(h)) return;
  for (Slot& a : g_slots) {
    if (a.state.load() != kActive || a.target != h) continue;
    // Hold a reference, so the slot cannot be reused while this waits on it.
    int r = a.refs.load();
    do {
      if (r <= 0) break;
    } while (!a.refs.compare_exchange_weak(r, r + 1));
    if (r <= 0) continue;
    if (a.state.load() == kActive && a.target == h) {
      WaitForContentGone(&a, HoldsCloak(a.kind) ? 0 : HoldDeadline(a.s));
    }
    UnrefSlot(&a);
  }
}

static bool IsOwnedBy(HWND w, HWND owner) {
  while ((w = GetWindow(w, GW_OWNER))) {
    if (w == owner) return true;
  }
  return false;
}

// When the window in front goes away, Windows focuses the next one behind it
// but skips cloaked windows, and so one that is only cloaked for its animation.
// Focuses that one before `h` goes, and returns true; any other choice is left
// to Windows. A window with a visible owner is left alone too: its owner is next.
static bool FocusAnimatingNext(HWND h) {
  if (GetForegroundWindow() != h) return false;
  HWND owner = GetWindow(h, GW_OWNER);
  if (owner && IsWindowVisible(owner)) return false;
  for (HWND next = GetWindow(h, GW_HWNDNEXT); next; next = GetWindow(next, GW_HWNDNEXT)) {
    // The windows Windows skips, and those that go away with `h`.
    if (!IsWindowVisible(next) || IsIconic(next) || !IsWindowEnabled(next) ||
        (GetWindowLongW(next, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) || IsOwnedBy(next, h)) {
      continue;
    }
    const DWORD cloaked = GetCloakedFlags(next);
    if (!cloaked) return false;
    if (cloaked == DWM_CLOAKED_APP && GetPropW(next, AnimationProtocol::kCloakProperty)) {
      return SetForegroundWindow(next);
    }
  }
  return false;
}

// Plays the animation of `h` going away, up to where it may really go. Returns
// its slot, with a reference for the caller, who gives the window back once it
// is gone. Null if nothing animates; the window is as it was then.
// `cloak` is the window's when this takes it over from an open or a move.
static Slot* HoldForFade(HWND h, int kind, const Settings& s, Cloak cloak) {
  Slot* a = ClaimSlot(h, kind, s);
  bool covered = false;
  if (a && EnsureAnimThread()) {
    a->cloakedByUs.store(cloak.ours);
    a->appCloak.store(cloak.app);
    a->transparent.store(cloak.transparent);
    SetTransitionsDisabled(h, true);
    const ULONGLONG deadline = HoldDeadline(s);
    a->refs.fetch_add(1);
    PublishSlot(a);
    WaitAnsweringSent(a->gateEvent, deadline);
    // Without an overlay by now, the window goes natively.
    int g = kGateWaiting;
    covered = !a->gate.compare_exchange_strong(g, kGateAbandoned) && g == kGateCovered;
    // A minimized window can still be shown (see CoverClosing).
    if (covered && kind != kMinimize) WaitForContentGone(a, deadline);
    cloak = CloakOf(a);
  }
  if (covered) return a;
  if (a) UnrefSlot(a);
  GiveBackWindow(h, cloak);
  return nullptr;
}

static Slot* AnimateAway(HWND h, int kind, const Settings& s) {
  // During process shutdown other threads may already be gone; never wait.
  if (g_shutdownInProgress && g_shutdownInProgress()) return nullptr;
  Cloak cloak;
  bool taken = false;
  if (Slot* opening = FindSlot(h)) {
    // A window that is still opening or moving continues that animation.
    if (!HoldsCloak(opening->kind) || !TakeOver(opening, h, &cloak)) return nullptr;
    taken = true;
    Wake();
  }
  // A window taken over is cloaked by this mod, which the open check allows.
  if (IsCandidate(h, s, taken ? DWM_CLOAKED_APP : 0)) return HoldForFade(h, kind, s, cloak);
  if (taken) GiveBackWindow(h, cloak);
  return nullptr;
}

// ---------------------------------------------------------------------------
// Move: another process (a tiling window manager) is about to move or resize
// some of this process's windows and says so first (kPrepareMoveMsg,
// AnnounceMove). The overlay takes a window's place, then the window is
// cloaked: DWM applies the two in that order, so the move happens out of
// sight, and the overlay glides to the new frame. Runs on the animation thread.
// ---------------------------------------------------------------------------

// Puts the overlay over `h`, which is not cloaked yet. Null if the window is
// not one to animate, or already animates.
static Slot* StartMove(HWND h, const Settings& s) {
  if (!IsWindow(h) || FindSlot(h)) return nullptr;
  if (!IsWindowVisible(h) || IsIconic(h) || IsZoomed(h) || !IsCandidate(h, s, 0)) return nullptr;
  Slot* a = ClaimSlot(h, kMove, s);
  if (!a) return nullptr;
  MarkAnimationCloak(h);  // so MultiWM keeps laying the window out
  a->state.store(kActive);
  if (StartSlot(a)) return a;
  FinishSlot(a);
  return nullptr;
}

// Covers `h` and every other window announced so far, with one wait for DWM.
// The others are read from the queue here because a request, which is sent,
// arrives before the announcements posted ahead of it. It is waiting, so on a
// busy PC, where each overlay takes long, those not reached in time stay queued
// for the next call.
static void CoverForMove(HWND animator, HWND h) {
  const Settings s = GetSettings();
  if (!s.moves || g_unloading.load()) return;
  Slot* started[kMaxSlots];
  int count = 0;
  const long long t0 = QpcNow();
  if (Slot* a = StartMove(h, s)) started[count++] = a;
  MSG msg;
  while (QpcToMs(QpcNow() - t0) < 40.0 &&
         PeekMessageW(&msg, animator, AnimationProtocol::kPrepareMoveMsg,
                      AnimationProtocol::kPrepareMoveMsg, PM_REMOVE)) {
    if (Slot* a = StartMove((HWND)msg.wParam, s)) started[count++] = a;
  }
  if (!count) return;
  g_dcomp->WaitForCommitCompletion();
  for (int i = 0; i < count; i++) {
    Slot* a = started[i];
    if (!SetCloak(a->target, true)) {
      FinishSlot(a);  // the window would show twice
      continue;
    }
    a->cloakedByUs.store(true);
    SetTransitionsDisabled(a->target, true);
  }
  Wake();
}

// Whether `h` can move out of sight: covered for a move, or opening. Either
// animation follows the window's frame.
static bool IsCovered(HWND h) {
  Slot* a = FindSlot(h);
  return a && HoldsCloak(a->kind);
}

static bool HooksActive() {
  return !t_bypass && g_anyEnabled.load(std::memory_order_relaxed) &&
         !g_unloading.load(std::memory_order_relaxed);
}

// ---------------------------------------------------------------------------
// Where windows are seen to come and go
//
// Whichever call shows, hides, minimizes, restores or destroys a window, from
// whichever thread or process, Windows tells the window's own thread before it
// does. A CBT hook on that thread sees minimize, restore and destroy, and a
// subclass on the window sees show and hide. (Seen too late: a minimize made by
// another process with a call that waits, such as ShowWindow.)
//
// The subclass goes on as the window is first shown, in front of the procedure an
// app may install after creating it (Firefox). Until then, a message hook on the
// thread waits for that show. It doesn't stay: with one, every message a thread
// sends to its own windows goes through the kernel, some hundred times slower.
//
// The app is inside its own call here, or another process waits in one, so
// nothing may run that the app has not allowed for (WaitAnsweringSent).
// ---------------------------------------------------------------------------

static bool IsMinimizeCmd(int cmd) {
  return cmd == SW_MINIMIZE || cmd == SW_SHOWMINIMIZED || cmd == SW_SHOWMINNOACTIVE ||
         cmd == SW_FORCEMINIMIZE;
}

static bool IsOnScreen(HWND h) {
  return IsWindowVisible(h) && !IsIconic(h);
}

// Windows owned by another are shown, hidden and destroyed along with it, and
// only their owner animates then: the window being destroyed, and the one being
// shown or hidden with its owner, from Windows' notice of that to the change.
static thread_local HWND t_destroying = nullptr;
static thread_local HWND t_withOwner = nullptr;

static bool GoesWithDestroyed(HWND h) {
  return IsWindow(t_destroying) && IsOwnedBy(h, t_destroying);
}

// A window whose focus was passed on during its hide. Windows chose how to end the
// hide while the window was still active, and would now activate it again, hidden;
// LibreWolf then shows it again. That activation is refused (CbtHook).
static thread_local HWND t_passedFocus = nullptr;

static void OnHiding(HWND h) {
  // A hide is announced twice; by the second time the window is leaving.
  if (!IsOnScreen(h) || IsLeaving(h) || GoesWithDestroyed(h)) return;
  const Settings s = GetSettings();
  // A Store app's frame is hidden as it closes, and only then destroyed.
  Slot* a = s.close && (s.hideAsClose || IsStoreFrame(h)) ? AnimateAway(h, kHide, s) : nullptr;
  if (FocusAnimatingNext(h)) t_passedFocus = h;
  if (a) Leave(a);
}

static void OnDestroying(HWND h) {
  if (GetWindowLongW(h, GWL_STYLE) & WS_CHILD) return;
  WaitForContentRelease(h);
  if (!IsOnScreen(h) || IsLeaving(h) || GoesWithDestroyed(h)) return;
  t_destroying = h;
  const Settings s = GetSettings();
  Slot* a = s.close ? AnimateAway(h, kClose, s) : nullptr;
  FocusAnimatingNext(h);
  if (a) Leave(a);
}

// Minimizes `h` here, and returns true, if it animates or if the focus is to go
// to a window that Windows would skip: Windows' own minimize would choose again,
// a moment later. The minimize that is under way is then refused.
static bool OnMinimizing(HWND h, int cmd) {
  const Settings s = GetSettings();
  Slot* a = s.close && s.minimizeRestore ? AnimateAway(h, kMinimize, s) : nullptr;
  const bool passed = FocusAnimatingNext(h);
  if (!a && !passed) return false;
  t_bypass = true;
  ShowWindow(h, passed ? SW_SHOWMINNOACTIVE : cmd);
  t_bypass = false;
  if (a) {
    GiveBackWindow(h, CloakOf(a));
    UnrefSlot(a);
  }
  return true;
}

// After a display change (plugging in the charger can change the refresh rate),
// Windows updates a minimized window's position as its restore starts, and can
// minimize it once more before the restore goes on. For a window hidden in the
// tray, that focuses the next window, which then stays in front. (That update is
// put off while a window is cloaked, and would minimize it at our uncloak; so a
// restore is only cloaked once Windows announces it, which is after the update.)
//
// A minimize of a window that is hidden and minimized is therefore refused, and
// asked for again to run after the current call. If the window was restored
// meanwhile it is dropped then; if not, the app wanted it, and it goes ahead.
static thread_local HWND t_postponed = nullptr;
static thread_local bool t_postponedDropped = false;

static bool PostponeMinimize(HWND h, int cmd) {
  if (t_postponed == h) {
    t_postponed = nullptr;
    return t_postponedDropped;
  }
  if (IsWindowVisible(h) || !IsIconic(h)) return false;
  t_postponed = h;
  t_postponedDropped = false;
  if (!ShowWindowAsync(h, cmd)) t_postponed = nullptr;
  Wh_Log(L"minimize of a hidden, minimized window put off (command %d)", cmd);
  return t_postponed == h;
}

// Counts the threads inside a hook below, so the mod isn't unloaded under them. They
// still are while the hooks after it run.
static std::atomic<int> g_inThreadHook{0};
struct ThreadHookScope {
  ThreadHookScope() { g_inThreadHook.fetch_add(1); }
  ~ThreadHookScope() { g_inThreadHook.fetch_sub(1); }
};

static void OnShowOrHide(HWND h, bool show) {
  if (t_withOwner == h || (GetWindowLongW(h, GWL_STYLE) & WS_CHILD)) return;
  if (!show) {
    OnHiding(h);
  } else if (!IsWindowVisible(h) && !IsIconic(h)) {
    AnimateOpen(h);
  }
}

static bool TellsOfShowOrHide(UINT message) {
  return message == WM_WINDOWPOSCHANGING || message == WM_WINDOWPOSCHANGED || message == WM_SHOWWINDOW ||
         message == WM_QUERYOPEN;
}

static bool IsShow(UINT message, WPARAM wParam, LPARAM lParam) {
  return message == WM_SHOWWINDOW ? wParam != 0
                                  : message == WM_WINDOWPOSCHANGING &&
                                        (((const WINDOWPOS*)lParam)->flags & SWP_SHOWWINDOW);
}

// One of the messages above, before the app gets it.
static void OnWindowMessage(HWND h, UINT message, WPARAM wParam, LPARAM lParam) {
  if (message == WM_WINDOWPOSCHANGED) {
    FinishLeaving(h);
    if (t_withOwner == h) t_withOwner = nullptr;
    if (t_passedFocus == h) t_passedFocus = nullptr;
  } else if (HooksActive()) {
    if (message == WM_SHOWWINDOW) {
      if (lParam) {
        t_withOwner = h;
      } else {
        OnShowOrHide(h, wParam != 0);
      }
    } else if (message == WM_WINDOWPOSCHANGING) {
      const UINT flags = ((const WINDOWPOS*)lParam)->flags;
      if (flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)) OnShowOrHide(h, (flags & SWP_SHOWWINDOW) != 0);
    } else if (IsIconic(h)) {
      AnimateOpen(h);  // restored by another process, which the CBT hook does not see
    }
  }
}

// The windows with the subclass. One that an app's own procedure is in front of
// may miss messages, so the message hook keeps serving it.
struct WatchedWindow {
  HWND h;
  bool byHook;
};
static SRWLOCK g_watchedLock = SRWLOCK_INIT;
static std::vector<WatchedWindow> g_watched;

enum class Watch { None, BySubclass, ByHook };

static Watch WatchOf(HWND h) {
  Watch watch = Watch::None;
  AcquireSRWLockShared(&g_watchedLock);
  for (const WatchedWindow& w : g_watched) {
    if (w.h == h) watch = w.byHook ? Watch::ByHook : Watch::BySubclass;
  }
  ReleaseSRWLockShared(&g_watchedLock);
  return watch;
}

static void SetWatch(HWND h, Watch watch) {
  AcquireSRWLockExclusive(&g_watchedLock);
  std::erase_if(g_watched, [&](const WatchedWindow& w) { return w.h == h; });
  if (watch != Watch::None) g_watched.push_back({h, watch == Watch::ByHook});
  ReleaseSRWLockExclusive(&g_watchedLock);
}

static LRESULT CALLBACK WatchProc(HWND h, UINT message, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
  if (TellsOfShowOrHide(message)) {
    ThreadHookScope scope;
    if (WatchOf(h) == Watch::BySubclass) OnWindowMessage(h, message, wParam, lParam);
  } else if (message == WM_NCDESTROY) {
    SetWatch(h, Watch::None);
  }
  return DefSubclassProc(h, message, wParam, lParam);
}

// All subclasses on a window share one procedure of comctl32's.
static bool IsSubclassInFront(HWND h) {
  HMODULE module = nullptr;
  wchar_t path[MAX_PATH];
  if (!GetModuleHandleExW(
          GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
          (LPCWSTR)GetWindowLongPtrW(h, GWLP_WNDPROC), &module)) {
    return false;
  }
  const DWORD length = GetModuleFileNameW(module, path, MAX_PATH);
  const wchar_t* name = length && length < MAX_PATH ? wcsrchr(path, L'\\') : nullptr;
  return name && _wcsicmp(name + 1, L"comctl32.dll") == 0;
}

// Puts the subclass on `h`, or notes that an app's procedure has gone in front.
static void WatchWindow(HWND h) {
  const Watch before = WatchOf(h);
  if (before == Watch::ByHook || g_unloading.load()) return;
  if (before == Watch::None) {
    SetWatch(h, Watch::BySubclass);
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(h, WatchProc, 0)) {
      SetWatch(h, Watch::None);
      return;
    }
  }
  if (!IsSubclassInFront(h)) SetWatch(h, Watch::ByHook);
}

static void UnwatchWindows() {
  std::vector<WatchedWindow> watched;
  AcquireSRWLockExclusive(&g_watchedLock);
  watched.swap(g_watched);
  ReleaseSRWLockExclusive(&g_watchedLock);
  for (const WatchedWindow& w : watched) {
    DWORD pid = 0;
    if (GetWindowThreadProcessId(w.h, &pid) && pid == g_pid) {
      WindhawkUtils::RemoveWindowSubclassFromAnyThread(w.h, WatchProc);
    }
  }
}

static LRESULT CALLBACK CbtHook(int code, WPARAM wParam, LPARAM lParam);
static LRESULT CALLBACK SentMessageHook(int code, WPARAM wParam, LPARAM lParam);

struct HookedThread {
  DWORD id;
  HANDLE thread;  // kept open, so the id isn't used again
  HHOOK cbt;
  HHOOK sent;  // null while no window needs it
};
static SRWLOCK g_hookedLock = SRWLOCK_INIT;
static std::vector<HookedThread> g_hooked;

// Hooks the thread, with the message hook or without.
static void HookThread(DWORD id, bool messages) {
  AcquireSRWLockExclusive(&g_hookedLock);
  // Windows removes the hooks of a thread that ends.
  std::erase_if(g_hooked, [](const HookedThread& t) {
    if (WaitForSingleObject(t.thread, 0) != WAIT_OBJECT_0) return false;
    CloseHandle(t.thread);
    return true;
  });
  if (!g_unloading.load()) {
    auto it = std::find_if(g_hooked.begin(), g_hooked.end(), [&](const HookedThread& t) { return t.id == id; });
    if (it == g_hooked.end()) {
      if (HANDLE thread = OpenThread(SYNCHRONIZE, FALSE, id)) {
        it = g_hooked.insert(it, {id, thread, SetWindowsHookExW(WH_CBT, CbtHook, nullptr, id), nullptr});
      }
    }
    if (it != g_hooked.end() && messages != (it->sent != nullptr)) {
      if (messages) {
        it->sent = SetWindowsHookExW(WH_CALLWNDPROC, SentMessageHook, nullptr, id);
      } else {
        UnhookWindowsHookEx(it->sent);
        it->sent = nullptr;
      }
    }
  }
  ReleaseSRWLockExclusive(&g_hookedLock);
}

static void UnhookThreads() {
  AcquireSRWLockExclusive(&g_hookedLock);
  for (const HookedThread& t : g_hooked) {
    if (t.cbt) UnhookWindowsHookEx(t.cbt);
    if (t.sent) UnhookWindowsHookEx(t.sent);
    CloseHandle(t.thread);
  }
  g_hooked.clear();
  ReleaseSRWLockExclusive(&g_hookedLock);
}

// Whether the thread needs the message hook: one of its windows, other than
// `leaving`, is an app's window still to be shown, or one the hook serves for good.
struct MessageHookNeed {
  HWND leaving;
  bool needed;
};

static BOOL CALLBACK FindMessageHookNeed(HWND h, LPARAM param) {
  MessageHookNeed& need = *(MessageHookNeed*)param;
  if (h == need.leaving) return TRUE;
  const Watch watch = WatchOf(h);
  need.needed = watch == Watch::ByHook || (watch == Watch::None && HasAppFrame(GetWindowLongW(h, GWL_STYLE)));
  return !need.needed;
}

static void HookThreadAsNeeded(DWORD id, HWND leaving = nullptr) {
  MessageHookNeed need{leaving, false};
  EnumThreadWindows(id, FindMessageHookNeed, (LPARAM)&need);
  HookThread(id, need.needed);
}

static LRESULT CALLBACK SentMessageHook(int code, WPARAM wParam, LPARAM lParam) {
  ThreadHookScope scope;
  const CWPSTRUCT* m = (const CWPSTRUCT*)lParam;
  // Every message sent to the thread passes here, so the others leave at once.
  if (code != HC_ACTION || !TellsOfShowOrHide(m->message)) return CallNextHookEx(nullptr, code, wParam, lParam);
  if (WatchOf(m->hwnd) == Watch::None && IsShow(m->message, m->wParam, m->lParam) && HooksActive() &&
      HasAppFrame(GetWindowLongW(m->hwnd, GWL_STYLE)) && !(GetWindowLongW(m->hwnd, GWL_STYLE) & WS_CHILD)) {
    WatchWindow(m->hwnd);  // it gets this message too
    HookThreadAsNeeded(GetCurrentThreadId());
  }
  if (WatchOf(m->hwnd) != Watch::BySubclass) OnWindowMessage(m->hwnd, m->message, m->wParam, m->lParam);
  return CallNextHookEx(nullptr, code, wParam, lParam);
}

// `h` is getting the focus. That finds windows whose first show was not seen as an
// app's window (they got their frame later, or have none), and those an app has
// since put its procedure on: Firefox does so after showing its startup placeholder.
static void OnFocusing(HWND h) {
  h = GetAncestor(h, GA_ROOT);
  if (!h || GetWindowThreadProcessId(h, nullptr) != GetCurrentThreadId() || WatchOf(h) == Watch::ByHook) return;
  if (WatchOf(h) == Watch::BySubclass && IsSubclassInFront(h)) return;
  WatchWindow(h);
  HookThreadAsNeeded(GetCurrentThreadId());
}

static LRESULT CALLBACK CbtHook(int code, WPARAM wParam, LPARAM lParam) {
  ThreadHookScope scope;
  const HWND h = (HWND)wParam;
  if (code == HCBT_ACTIVATE && h == t_passedFocus && !IsWindowVisible(h)) return 1;
  if ((code == HCBT_ACTIVATE || code == HCBT_SETFOCUS) && h && HooksActive()) OnFocusing(h);
  if ((code == HCBT_MINMAX || code == HCBT_DESTROYWND) && HooksActive()) {
    const int cmd = LOWORD(lParam);
    if (code == HCBT_DESTROYWND) {
      OnDestroying(h);
      if (WatchOf(h) != Watch::BySubclass && HasAppFrame(GetWindowLongW(h, GWL_STYLE)) && !IsLeaving(h)) {
        HookThreadAsNeeded(GetCurrentThreadId(), h);
      }
    } else if (!IsMinimizeCmd(cmd)) {
      if (t_postponed == h) t_postponedDropped = true;
      if (IsIconic(h)) AnimateOpen(h);
    } else if (PostponeMinimize(h, cmd) || (IsOnScreen(h) && OnMinimizing(h, cmd))) {
      return 1;
    }
  }
  return CallNextHookEx(nullptr, code, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Function hooks
// ---------------------------------------------------------------------------

// The window this process is dragging. Tools that drag other apps' windows
// (AltSnap's Alt+drag) post them WM_ENTERSIZEMOVE first and WM_EXITSIZEMOVE
// after, as Windows' own move loop sends them; MultiWM's companion counts a
// drag by the same two messages. Seen here, where they are posted, because
// the window may read the first one only after the drag's first move.
static std::atomic<HWND> g_dragged{nullptr};

static void NoteSizeMove(HWND h, UINT msg) {
  if (msg == WM_ENTERSIZEMOVE) {
    g_dragged.store(h);
  } else if (msg == WM_EXITSIZEMOVE) {
    HWND expected = h;
    g_dragged.compare_exchange_strong(expected, nullptr);
  }
}

using PostMessageW_t = decltype(&PostMessageW);
static PostMessageW_t PostMessageW_Original = PostMessageW;
static BOOL WINAPI PostMessageW_Hook(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
  NoteSizeMove(h, msg);
  return PostMessageW_Original(h, msg, wParam, lParam);
}

using PostMessageA_t = decltype(&PostMessageA);
static PostMessageA_t PostMessageA_Original = PostMessageA;
static BOOL WINAPI PostMessageA_Hook(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
  NoteSizeMove(h, msg);
  return PostMessageA_Original(h, msg, wParam, lParam);
}

// Asks another process's animation thread to cover its window `h`, and waits
// until it has, 100 ms at most.
static bool RequestCover(HWND animator, UINT request, HWND h, UINT flags) {
  const ULONGLONG end = GetTickCount64() + 100;
  HANDLE pause = nullptr;
  DWORD_PTR answer = kMovePreparing;
  while (answer == kMovePreparing) {
    const ULONGLONG now = GetTickCount64();
    if (now >= end || !SendMessageTimeoutW(animator, request, (WPARAM)h, 0,
                                           SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT | flags, (UINT)(end - now),
                                           &answer)) {
      answer = kMoveUncovered;
    } else if (answer == kMovePreparing) {
      // Asking again at once would keep that thread answering instead of
      // preparing. Sleep's shortest pause is up to 16 ms, this timer's is not.
      if (!pause) {
        pause = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                       TIMER_ALL_ACCESS);
      }
      LARGE_INTEGER due;
      due.QuadPart = -5000;  // 0.5 ms
      if (pause && SetWaitableTimer(pause, &due, 0, nullptr, nullptr, FALSE)) {
        WaitForSingleObject(pause, 20);
      } else {
        Sleep(1);
      }
    }
  }
  if (pause) CloseHandle(pause);
  return answer == kMoveCovered;
}

// A move or resize of another process's window, about to be made from this
// one (MultiWM places tiles this way): has the copy of the mod in that process
// cover the window first (CoverForMove). Where that copy is missing or stuck, the
// window just moves. So it does for a caller that asked not to wait for the other
// process (SWP_ASYNCWINDOWPOS). A dragged window follows the pointer as it is.
// Windows refuses the request where it refuses the move too: from a normal app to
// an elevated one, unless the caller has UIAccess.
static void AnnounceMove(HWND h, int x, int y, int cx, int cy, UINT flags) {
  if (flags & SWP_ASYNCWINDOWPOS) return;
  if ((flags & (SWP_NOMOVE | SWP_NOSIZE)) == (SWP_NOMOVE | SWP_NOSIZE)) return;
  if (h == g_dragged.load()) return;
  DWORD pid = 0;
  if (!GetWindowThreadProcessId(h, &pid) || pid == g_pid) return;
  if (!GetSettings().moves) return;
  if ((GetWindowLongW(h, GWL_STYLE) & WS_CHILD) || !IsWindowVisible(h) || IsIconic(h) ||
      IsZoomed(h)) {
    return;
  }
  RECT r;
  if (!GetWindowRect(h, &r)) return;
  const bool moves = !(flags & SWP_NOMOVE) && (x != r.left || y != r.top);
  const bool sizes = !(flags & SWP_NOSIZE) && (cx != r.right - r.left || cy != r.bottom - r.top);
  if (!moves && !sizes) return;
  // Already covered, most often because it was prepared (kPrepareMoveMsg): seen
  // from here, which saves waiting for the other process to say so.
  if (GetPropW(h, AnimationProtocol::kCloakProperty) && GetCloakedFlags(h) == DWM_CLOAKED_APP) return;
  HWND animator = FindAnimator(pid);
  if (!animator) return;
  const long long t0 = QpcNow();
  const bool covered = RequestCover(animator, kMoveRequestMsg, h, 0);
  Wh_Log(L"move of another process's window: %s in %.2f ms", covered ? L"covered" : L"not covered",
         QpcToMs(QpcNow() - t0));
}

using SetWindowPos_t = decltype(&SetWindowPos);
static SetWindowPos_t SetWindowPos_Original = SetWindowPos;

BOOL WINAPI SetWindowPos_Hook(HWND h, HWND after, int x, int y, int cx, int cy,
                              UINT flags) {
  if (!(flags & SWP_HIDEWINDOW) && HooksActive()) AnnounceMove(h, x, y, cx, cy, flags);
  return SetWindowPos_Original(h, after, x, y, cx, cy, flags);
}

using MoveWindow_t = decltype(&MoveWindow);
static MoveWindow_t MoveWindow_Original = MoveWindow;

BOOL WINAPI MoveWindow_Hook(HWND h, int x, int y, int cx, int cy, BOOL repaint) {
  if (HooksActive()) AnnounceMove(h, x, y, cx, cy, 0);
  return MoveWindow_Original(h, x, y, cx, cy, repaint);
}

// A thread is hooked before it creates its first top-level window, and gets the
// message hook before each app's window, which can be shown while it is created
// (WS_VISIBLE).
static void BeforeCreate(DWORD style, HWND parent) {
  static thread_local bool hooked = false;
  if ((style & WS_CHILD) || parent == HWND_MESSAGE || !HooksActive()) return;
  if (HasAppFrame((LONG)style)) {
    HookThread(GetCurrentThreadId(), true);
  } else if (!hooked) {
    HookThread(GetCurrentThreadId(), false);
  }
  hooked = true;
}

// The animation thread is started (and warmed up) as soon as the process
// creates its first app-like window, which is normally well before it is
// shown. Processes that never create one never get the thread; every process
// with one has it, whichever animations are on, to answer other processes
// (see FindAnimator).
static void OnCreated(HWND h, DWORD style, DWORD exStyle) {
  if (h && !(style & WS_CHILD) && !(exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) &&
      HasAppFrame((LONG)style) && HooksActive()) {
    EnsureAnimThread();
  }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original = CreateWindowExW;

HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x,
                                 int y, int w, int h, HWND parent, HMENU menu,
                                 HINSTANCE inst, LPVOID param) {
  BeforeCreate(style, parent);
  HWND hwnd = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu,
                                       inst, param);
  OnCreated(hwnd, style, ex);
  return hwnd;
}

using CreateWindowExA_t = decltype(&CreateWindowExA);
static CreateWindowExA_t CreateWindowExA_Original = CreateWindowExA;

HWND WINAPI CreateWindowExA_Hook(DWORD ex, LPCSTR cls, LPCSTR name, DWORD style, int x,
                                 int y, int w, int h, HWND parent, HMENU menu,
                                 HINSTANCE inst, LPVOID param) {
  BeforeCreate(style, parent);
  HWND hwnd = CreateWindowExA_Original(ex, cls, name, style, x, y, w, h, parent, menu,
                                       inst, param);
  OnCreated(hwnd, style, ex);
  return hwnd;
}

// The frames of Store apps are created with this instead.
using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                             HINSTANCE, LPVOID, DWORD, DWORD);
static CreateWindowInBandEx_t CreateWindowInBandEx_Original = nullptr;

HWND WINAPI CreateWindowInBandEx_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w, int h,
                                      HWND parent, HMENU menu, HINSTANCE inst, LPVOID param, DWORD band, DWORD type) {
  BeforeCreate(style, parent);
  HWND hwnd = CreateWindowInBandEx_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param, band, type);
  OnCreated(hwnd, style, ex);
  return hwnd;
}

// Explorer's side of Store apps (see store_apps.h): the frame it is closing on this
// thread, whose cloak comes next, and those it is opening, which it uncloaks from
// another thread.
static TransitionWindow_t TransitionWindow_Original = nullptr;
static thread_local HWND t_closingFrame = nullptr;
static thread_local DWORD t_closingSince = 0;
static SRWLOCK g_openingLock = SRWLOCK_INIT;
static std::vector<HWND> g_openingFrames;

static void RememberOpening(HWND frame) {
  AcquireSRWLockExclusive(&g_openingLock);
  // Also drops the frames of apps that never got as far as being shown.
  std::erase_if(g_openingFrames, [&](HWND h) { return h == frame || !IsWindow(h); });
  g_openingFrames.push_back(frame);
  ReleaseSRWLockExclusive(&g_openingLock);
}

static bool TakeOpening(HWND frame) {
  AcquireSRWLockExclusive(&g_openingLock);
  const bool opening = std::erase(g_openingFrames, frame) != 0;
  ReleaseSRWLockExclusive(&g_openingLock);
  return opening;
}

static HWND FrameAnimator(HWND frame) {
  DWORD pid = 0;
  return GetWindowThreadProcessId(frame, &pid) ? FindAnimator(pid) : nullptr;
}

static HRESULT WINAPI TransitionWindow_Hook(HWND h, DWORD transition) {
  if (HooksActive() && IsStoreFrame(h)) {
    if (transition == kClosingTransition && GetSettings().close && FrameAnimator(h)) {
      t_closingFrame = h;
      t_closingSince = GetTickCount();
      return S_OK;  // in place of Windows' own animation
    }
    if (transition == kOpeningTransition && GetCloakedFlags(h) == DWM_CLOAKED_SHELL) RememberOpening(h);
  }
  return TransitionWindow_Original(h, transition);
}

// Has ApplicationFrameHost's copy of the mod hide the frame its own way before
// Explorer uncloaks it. Explorer can hold a lock here, so this thread answers no
// messages meanwhile (SMTO_BLOCK).
static void AnnounceOpen(HWND frame) {
  if (!GetSettings().open) return;
  HWND animator = FrameAnimator(frame);
  if (!animator) return;
  const long long t0 = QpcNow();
  const bool covered = RequestCover(animator, kOpenRequestMsg, frame, SMTO_BLOCK);
  Wh_Log(L"Store app opening: %s in %.2f ms", covered ? L"covered" : L"not covered", QpcToMs(QpcNow() - t0));
}

// Explorer cloaks or uncloaks a frame. Returns true if that is to be left out.
static bool OnFrameCloak(HWND frame, bool cloak) {
  if (cloak) {
    // Later than that, the close came to nothing and this is a desktop switch.
    return std::exchange(t_closingFrame, nullptr) == frame && GetTickCount() - t_closingSince < kClosingMs &&
           LeaveUncloaked(frame);
  }
  ForgetUncloaked(frame);
  if (TakeOpening(frame) && HooksActive()) AnnounceOpen(frame);
  return false;
}

// Paint tracking, used to decide when an opening window is ready. Costs one
// atomic read while nothing is animating.
using EndPaint_t = decltype(&EndPaint);
static EndPaint_t EndPaint_Original = EndPaint;

BOOL WINAPI EndPaint_Hook(HWND h, const PAINTSTRUCT* ps) {
  const BOOL result = EndPaint_Original(h, ps);
  if (g_activeSlots.load(std::memory_order_relaxed) > 0) {
    HWND root = GetAncestor(h, GA_ROOT);
    Slot* a = FindSlot(root ? root : h);
    if (a && a->kind == kOpen && !a->paintDone.load()) {
      a->lastPaint.store(QpcNow());
      // This runs on the painting thread itself. Once it has no window left
      // to paint (the frame and all of its child controls), the app is drawn.
      if (!(HIWORD(GetQueueStatus(QS_PAINT)) & QS_PAINT)) {
        a->paintDone.store(true);
        Wake();
      }
    }
  }
  return result;
}

// While the mod holds a window's cloak, the app's own cloak requests are
// recorded instead of applied, and an uncloak means "my first frame is ready".
// An app that cloaks a window on screen is hiding it: Discord does so right before
// it hides it, which is then too late to animate.
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND h, DWORD attr, LPCVOID data, DWORD size) {
  if (attr == DWMWA_CLOAK && data && size >= sizeof(BOOL) && !t_bypass) {
    const bool cloak = *(const BOOL*)data != FALSE;
    if (TransitionWindow_Original && IsStoreFrame(h) && OnFrameCloak(h, cloak)) return S_OK;
    EnterCriticalSection(&g_cloakLock);
    Slot* a = FindSlot(h);
    if (a) {
      a->appCloak.store(cloak ? 1 : 0);
      if (!cloak) a->appUncloaked.store(true);
    }
    LeaveCriticalSection(&g_cloakLock);
    if (a) {
      Wake();
      return S_OK;
    }
    if (cloak && HooksActive() && GetWindowThreadProcessId(h, nullptr) == GetCurrentThreadId()) {
      const Settings s = GetSettings();
      if (IsOnScreen(h) && s.close && s.hideAsClose && IsCandidate(h, s, 0)) {
        Slot* hiding = HoldForFade(h, kHide, s, {});
        FocusAnimatingNext(h);
        const HRESULT result = g_origDwmSetWindowAttribute(h, attr, data, size);
        if (hiding) {
          GiveBackWindow(h, {false, 1});  // it stays cloaked
          UnrefSlot(hiding);
        }
        return result;
      }
    }
  }
  return g_origDwmSetWindowAttribute(h, attr, data, size);
}

// ---------------------------------------------------------------------------
// Lifecycle
// ---------------------------------------------------------------------------

static bool IsWindows11() {
  using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
  auto fn = (RtlGetVersion_t)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
  RTL_OSVERSIONINFOW v = {sizeof(v)};
  if (!fn || fn(&v) != 0) return true;
  return v.dwBuildNumber >= 22000;
}

BOOL Wh_ModInit() {
  // Services have no desktop to animate on, and Chromium/Electron helper
  // processes (renderers, GPU, utilities) never own a top-level window.
  DWORD session = 0;
  if (ProcessIdToSessionId(GetCurrentProcessId(), &session) && session == 0) return FALSE;
  if (wcsstr(GetCommandLineW(), L" --type=")) return FALSE;

  LARGE_INTEGER f;
  QueryPerformanceFrequency(&f);
  g_qpcFreq = f.QuadPart ? f.QuadPart : 1;
  // The overlay is built on Windows 11's DWM (shared composition thumbnails).
  if (!IsWindows11()) return FALSE;
  g_pid = GetCurrentProcessId();
  GetModuleHandleExW(
      GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
      (LPCWSTR)&OverlayWndProc, (HMODULE*)&g_module);
  g_shutdownInProgress = (RtlDllShutdownInProgress_t)GetProcAddress(
      GetModuleHandleW(L"ntdll.dll"), "RtlDllShutdownInProgress");
  InitializeCriticalSection(&g_cloakLock);
  LoadSettings();

  WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
  WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook, &MoveWindow_Original);
  WindhawkUtils::SetFunctionHook(PostMessageW, PostMessageW_Hook, &PostMessageW_Original);
  WindhawkUtils::SetFunctionHook(PostMessageA, PostMessageA_Hook, &PostMessageA_Original);
  WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                 &CreateWindowExW_Original);
  WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook,
                                 &CreateWindowExA_Original);
  WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook, &EndPaint_Original);
  WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSetWindowAttribute_Hook,
                                 &g_origDwmSetWindowAttribute);
  if (IsProcess(L"ApplicationFrameHost.exe")) {
    if (auto create = (CreateWindowInBandEx_t)GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowInBandEx")) {
      WindhawkUtils::SetFunctionHook(create, CreateWindowInBandEx_Hook, &CreateWindowInBandEx_Original);
    }
  } else if (IsProcess(L"explorer.exe") && (g_uncloakedTimers = CreateTimerQueue())) {
    if (TransitionWindow_t transition = FindTransitionWindow()) {
      WindhawkUtils::SetFunctionHook(transition, TransitionWindow_Hook, &TransitionWindow_Original);
    }
  }
  return TRUE;
}

// The threads that already have an app's window when the mod loads, or when its
// animations are turned on, are hooked now. With a window on screen, the process
// also gets its animation thread, so it can answer other processes before it
// next creates a window.
static BOOL CALLBACK HookAppWindowThread(HWND w, LPARAM) {
  DWORD pid = 0;
  const DWORD thread = GetWindowThreadProcessId(w, &pid);
  if (pid != g_pid || !HasAppFrame(GetWindowLongW(w, GWL_STYLE))) return TRUE;
  if (IsWindowVisible(w)) {
    if (!IsHungAppWindow(w)) WatchWindow(w);
    EnsureAnimThread();
  }
  HookThreadAsNeeded(thread);
  return TRUE;
}

void Wh_ModAfterInit() {
  if (g_anyEnabled.load()) EnumWindows(HookAppWindowThread, 0);
}

void Wh_ModSettingsChanged() {
  LoadSettings();
  Wh_ModAfterInit();
}

void Wh_ModBeforeUninit() {
  g_unloading.store(true);
  Wake();
  UnhookThreads();
}

void Wh_ModUninit() {
  g_unloading.store(true);
  Wake();
  CloakLeftovers();
  if (g_animThread) WaitForSingleObject(g_animThread, INFINITE);
  CloseHandleAndClear(g_animThread);
  for (Slot& a : g_slots) {
    // Claimed but never picked up by the thread: give the window back and
    // release any hook that is still waiting.
    if (a.state.load() != kFree) LetGo(&a);
  }
  UnwatchWindows();
  // An app's thread can still be in a thread hook, which Windhawk doesn't know of.
  while (g_inThreadHook.load() > 0) Sleep(1);
  // Only now, as those threads can still let a window go (Leave).
  CloseHandleAndClear(g_wakeEvent);
  for (Slot& a : g_slots) {
    FinishLeaving(&a);
    if (a.state.load() != kFree) continue;  // a function hook may still use its events
    CloseHandleAndClear(a.gateEvent);
    CloseHandleAndClear(a.contentEvent);
  }
  DeleteCriticalSection(&g_cloakLock);
}
// #region WHAM recovery
// clang-format off
// WHAM@5 recovery-begin
// {
//   "type": "manifest",
//   "version": 5,
//   "root": "src/animations/multiwm-animations.cpp",
//   "files": [
//     {
//       "path": "src/animations/common.h",
//       "hash": "f82d3129e787d667a344b916e2ade7f12a8357e0201c8b014f78366152f0fed7",
//       "bom": false
//     },
//     {
//       "path": "src/animations/curves.h",
//       "hash": "c557b7c198b630e28cc2a88d3f707a64103152f2f91a22b3b023fb292ad80a17",
//       "bom": false
//     },
//     {
//       "path": "src/animations/engine.h",
//       "hash": "5f47a0d49de1c9658ee7f2d4f02ab5c63c879eb52038457cb0b73b7af5147a2f",
//       "bom": false
//     },
//     {
//       "path": "src/animations/multiwm-animations.cpp",
//       "hash": "f4dd352331977914421ea8a0d8b8b079b73bb8f528948808c5ac128f7795ae7c",
//       "bom": false
//     },
//     {
//       "path": "src/animations/panel.h",
//       "hash": "ff7753cf025a4d8ac9075e54aaef8cd68db1026c950da7759534f025a9a9fcf1",
//       "bom": false
//     },
//     {
//       "path": "src/animations/store_apps.h",
//       "hash": "15c6782ca2552b3c13adfffed3e53f2f1561af58ffdfd0fecb2365166e89dc80",
//       "bom": false
//     },
//     {
//       "path": "src/shared/animation_protocol.h",
//       "hash": "2381df81f7eb81f962be2621b28a1c07c6740296ea0d61cc47d3bbcac01e8a3d",
//       "bom": false
//     }
//   ],
//   "config": {
//     "formatVersion": 1,
//     "sourceDirectory": "src",
//     "outputDirectory": "output",
//     "entries": [
//       "animations/multiwm-animations.cpp"
//     ],
//     "exclude": [],
//     "includeDirectories": [
//       "src"
//     ],
//     "externalIncludes": [],
//     "inlineAngleIncludes": false
//   },
//   "tail": "",
//   "records": [
//     {
//       "type": "include",
//       "id": 1,
//       "path": "src/shared/animation_protocol.h",
//       "directive": "#include \"../shared/animation_protocol.h\"\r\n"
//     },
//     {
//       "type": "include",
//       "id": 2,
//       "path": "src/animations/common.h",
//       "directive": "#include \"common.h\"\r\n"
//     },
//     {
//       "type": "transform",
//       "id": 3,
//       "kind": "pragma-once",
//       "directive": "#pragma once\r\n",
//       "hash": "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
//     },
//     {
//       "type": "transform",
//       "id": 4,
//       "kind": "guard-open",
//       "hash": "82ff1f9f3758dfda3c0975de6447c87366e8ae5d261c7a4408fea589e632e826"
//     },
//     {
//       "type": "transform",
//       "id": 5,
//       "kind": "guard-close",
//       "hash": "d81e22b5fd46c0598decbc305500b71aa2dac0b1f8788353c68cd9e068868581"
//     },
//     {
//       "type": "include",
//       "id": 6,
//       "path": "src/animations/curves.h",
//       "directive": "#include \"curves.h\"\r\n"
//     },
//     {
//       "type": "transform",
//       "id": 7,
//       "kind": "pragma-once",
//       "directive": "#pragma once\r\n",
//       "hash": "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
//     },
//     {
//       "type": "reference",
//       "id": 8,
//       "path": "src/animations/common.h",
//       "directive": "#include \"common.h\"\r\n",
//       "bodyId": 2
//     },
//     {
//       "type": "transform",
//       "id": 9,
//       "kind": "guard-open",
//       "hash": "dd44721bcd63829a72c654d8834bcbe6dacfecda8e009ef1df38e5c6053371ee"
//     },
//     {
//       "type": "transform",
//       "id": 10,
//       "kind": "guard-close",
//       "hash": "d3b1b3b994a48eb39b29dc84598f2470ae72084ab8a611dfd0c5dd91606ca56c"
//     },
//     {
//       "type": "include",
//       "id": 11,
//       "path": "src/animations/panel.h",
//       "directive": "#include \"panel.h\"\r\n"
//     },
//     {
//       "type": "transform",
//       "id": 12,
//       "kind": "pragma-once",
//       "directive": "#pragma once\r\n",
//       "hash": "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
//     },
//     {
//       "type": "reference",
//       "id": 13,
//       "path": "src/animations/common.h",
//       "directive": "#include \"common.h\"\r\n",
//       "bodyId": 2
//     },
//     {
//       "type": "reference",
//       "id": 14,
//       "path": "src/animations/curves.h",
//       "directive": "#include \"curves.h\"\r\n",
//       "bodyId": 6
//     },
//     {
//       "type": "transform",
//       "id": 15,
//       "kind": "guard-open",
//       "hash": "e25c834689a61fcb7745dcc0198cb3b0e0406133a07ccc56e3f4d94aa638618e"
//     },
//     {
//       "type": "transform",
//       "id": 16,
//       "kind": "guard-close",
//       "hash": "d8155040bd5593bcbcb0d59ccf3e891435c905ef6bb88497af0b8e5435b69f2f"
//     },
//     {
//       "type": "include",
//       "id": 17,
//       "path": "src/animations/store_apps.h",
//       "directive": "#include \"store_apps.h\"\r\n"
//     },
//     {
//       "type": "transform",
//       "id": 18,
//       "kind": "pragma-once",
//       "directive": "#pragma once\r\n",
//       "hash": "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
//     },
//     {
//       "type": "reference",
//       "id": 19,
//       "path": "src/animations/common.h",
//       "directive": "#include \"common.h\"\r\n",
//       "bodyId": 2
//     },
//     {
//       "type": "transform",
//       "id": 20,
//       "kind": "guard-open",
//       "hash": "38beb714ec42f896965e46db06c83eb8ffa724f582c8293d0d2e490d095d4d15"
//     },
//     {
//       "type": "transform",
//       "id": 21,
//       "kind": "guard-close",
//       "hash": "6813d38c1f5e56d96fa5a05e9c387ab48c093a12cb4b646a644576755edcd88e"
//     },
//     {
//       "type": "include",
//       "id": 22,
//       "path": "src/animations/engine.h",
//       "directive": "#include \"engine.h\"\r\n"
//     },
//     {
//       "type": "transform",
//       "id": 23,
//       "kind": "pragma-once",
//       "directive": "#pragma once\r\n",
//       "hash": "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
//     },
//     {
//       "type": "reference",
//       "id": 24,
//       "path": "src/animations/common.h",
//       "directive": "#include \"common.h\"\r\n",
//       "bodyId": 2
//     },
//     {
//       "type": "reference",
//       "id": 25,
//       "path": "src/animations/curves.h",
//       "directive": "#include \"curves.h\"\r\n",
//       "bodyId": 6
//     },
//     {
//       "type": "reference",
//       "id": 26,
//       "path": "src/animations/panel.h",
//       "directive": "#include \"panel.h\"\r\n",
//       "bodyId": 11
//     },
//     {
//       "type": "reference",
//       "id": 27,
//       "path": "src/animations/store_apps.h",
//       "directive": "#include \"store_apps.h\"\r\n",
//       "bodyId": 17
//     },
//     {
//       "type": "transform",
//       "id": 28,
//       "kind": "guard-open",
//       "hash": "5d4c0cba8db32c63bb62880bb6f5027eff8ec269b35f21a8b613fd4126f2f382"
//     },
//     {
//       "type": "transform",
//       "id": 29,
//       "kind": "guard-close",
//       "hash": "8a8e77190181611f559e6bdba694a0652a81768aeeeb2a0a43c34b3551629c6f"
//     }
//   ]
// }
// WHAM@5 recovery-end
// clang-format on
// #endregion
