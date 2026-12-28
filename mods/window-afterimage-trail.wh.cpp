// ==WindhawkMod==
// @id              window-afterimage-trail
// @name            Window Afterimage Trail
// @description     Leaves a fading afterimage trail behind windows while they are dragged, matching the pointer and drag afterimage trails
// @version         0.1.3
// @author          NovaTweaking
// @github          https://github.com/Nova31k
// @homepage        https://linktr.ee/NovaTweaking
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -lgdi32 -luser32 -lshcore -lwinmm -ldwmapi -ld3d11 -ldxgi -lole32 -lruntimeobject -lwindowsapp
// @license         MIT
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Window Afterimage Trail
Leaves a fading afterimage trail behind windows while they are dragged,
matching the Pointer Afterimage Motion Blur and Drag Afterimage Trail look.

## Features
- Captures the real window and leaves fading copies along the path it was
  dragged through, using the same copy spacing and fade curve as Pointer
  Afterimage Motion Blur so the number of visible copies matches the cursor
  trail.
- Always uses the latest presented window frame for the blurred
  replacement and preserves window transparency in captures, blur and trails,
  so transparent windows stay transparent and never bake the desktop or
  background behind them into the trail.
- Works with normal title bar drags for desktop apps, File Explorer,
  RustyFiles and other windowed programs.
- Optionally hides the real dragged window when moving fast and shows only the
  directionally motion-blurred trail, restoring the real window immediately
  when you slow down, stop, or release the drag.
- Adjustable Blur Amount (0-200%) controls directional motion blur strength
  separately from trail duration (trailMs). The scale is linear: 0 turns blur
  completely off, 100% is 8 px maximum blur radius at 100% display scaling,
  and 200% is 16 px (double 100%). Small values 1-10 increase gradually along
  the same linear scale. The radius scales with the monitor DPI, so the blur
  stays proportional to the window at 125%-500% Windows scaling and on 720p,
  1080p, 2K and 4K displays. The active blur radius scales linearly with
  movement speed (crisp below ~100 px/s, full radius at ~2000 px/s) and its
  direction follows the window's actual velocity vector, including diagonals.
- Works with every Windows DPI mode (per-monitor aware, system aware and
  DPI-unaware apps). The trail and blur always match the window's real
  on-screen size, including when a window is partially off-screen or
  overlapped by another window.
- While the real dragged window is hidden, the blurred replacement is always
  fully opaque at full brightness so hide/restore and movement stay seamless
  without desktop bleed-through or brightness pop.
- Trail updates are timed to the desktop compositor's refresh for smooth,
  tear-free motion.
- Pauses itself automatically when no window is being dragged, and uses no
  CPU while idle.

## Resource use
- Runs inside explorer.exe and watches the currently active move loop.
- Uses a small worker pool only while a trail frame is being drawn.
- About 25 MB of cached drawing surfaces on a 1080p monitor (more on larger
  or multi-monitor desktops), released when the mod unloads.

## Credits
Created by NovaTweaking: https://linktr.ee/NovaTweaking
Rendering approach adapted from Pointer Afterimage Motion Blur by sidlikesgrapess:
https://github.com/sidlikesgrapess/CursorMotionBlur
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- trailOpacity: 97
  $name: Trail opacity (%)
  $description: 1-100. How solid the afterimage is right behind the window.
- trailMs: 48
  $name: Trail length (ms)
  $description: 10-300. How far back in time the afterimage trail reaches.
- blurAmount: 100
  $name: Blur Amount (%)
  $description: >-
    0-200. Directional motion blur applied to the moving window trail on a
    linear scale: 0 turns blur completely off, 1-50 subtle, 100 moderate
    (default, 8 px max radius at 100% display scaling), 200 doubles 100
    (16 px at 100% scaling). Each 1% adds the same 0.08 px of maximum blur
    radius at 100% scaling; the radius scales with the monitor DPI so it
    stays proportional to the window at 125%-500% Windows scaling.
    Independent of trail length (ms).
- hideWhenFast: true
  $name: Hide When Fast
  $description: >-
    Check this to hide the real dragged window while it moves faster than
    "Hide above speed" and show only the motion-blurred replacement/trail.
    The real window returns as soon as you slow down or stop. Uncheck it to
    keep the real window visible at all times.
- hideSpeed: 20
  $name: Hide above speed (cm/s)
  $description: >-
    Speed threshold for Hide When Fast (0-300 cm/s). Lower values hide the real
    window sooner; 0 hides it as soon as you start dragging. Default: 20;
    recommended range: 10-30. Measured on the main monitor; the same hand speed
    applies on every monitor.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <mmsystem.h>
#include <d3d11.h>
#include <dxgi.h>
#include <roapi.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <windows.graphics.capture.interop.h>
#include <emmintrin.h>
#include <atomic>
#include <chrono>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#ifdef WAT_DIAG
#include <stdio.h>
#include <stdarg.h>
#endif

#define MAX_SAMPLES         512
#define COVER_PX            10.0
#define FRAME_GAP_MS        8
#define HOLD_MS             10
#define SHOW_WINDOW_MS      12
// Treat a drag as stopped after a short no-motion gap (> one 60 Hz update
// interval). Blur radius decays from the velocity estimator as soon as motion
// stops, so the window is clear again within ~50 ms of stopping.
#define HIDE_STOP_MS        20
// Once hidden, require sustained clearly-slower motion before showing the
// window again, so noisy samples around the threshold cannot flicker it.
// Natural back-and-forth drags briefly slow at each turnaround; 200 ms spans
// that slow phase and avoids blur/hide blinking during ongoing movement.
#define HIDE_RESTORE_MS     70
// After a restore during an ongoing button-held drag, wait this long before
// hiding again so a brief slow turnaround cannot produce a restore->hide flicker.
#define HIDE_REHIDE_GUARD_MS 140
// After a restore during an ongoing drag, require clearly faster motion to
// hide again. This prevents threshold-boundary blinking (hide -> restore ->
// hide every few hundred ms) while our hysteresis window is warm.
#define HIDE_REHIDE_BOOST_MS 800
#define HIDE_REHIDE_BOOST_FACTOR 1.40
// Hidden replacement head blur transitions (hideWhenFast):
//  - hide: the head starts as an exact crisp copy of the real window and
//    eases into the current speed-matched motion blur so the original window
//    never pops out;
//  - restore: the head eases back to crisp while still covering the window,
//    and only then hands off to the real window, so it never pops back in.
#define HIDE_BLUR_RAMP_MS    120.0
#define HIDE_DEFOCUS_MS      120.0
#define HIDE_HEAD_CRISP_PX   0.05f
#define MARGIN_PX           192
#define MAX_SPRITE_PIXELS   (8u * 1024 * 1024)
#define STAMP_PIXELS        32000000.0
#define STAMP_MAX_COPIES    256
// Blur Amount maps 0-200% linearly to a 0-16 px maximum directional blur
// radius (0.08 px per 1%): 0% turns blur off, 100% = 8 px, 200% = 16 px
// (exactly double 100%).
#define MAX_BLUR_RADIUS     16
#define MAX_BLUR_TAPS       161
#define DEFAULT_BLUR_AMOUNT 100
#define BLUR_AMOUNT_MIN     0
#define BLUR_AMOUNT_MAX     200
#define CRISP_MARGIN        0
#define CRISP_INSET         0
#define MAX_TRAIL_COPIES    512
// Spatial reach of the dense active smear scales with the configured trailMs
// (about 0.65 px per ms of configured lifetime: ~33 px at 50 ms, ~195 px at
// 300 ms). At ordinary speeds the actual path during trailMs is shorter than
// this cap, so 50 ms stays short while 300 ms is substantially longer. There
// is no fixed 30 px clamp.
#define TRAIL_TAIL_PX_PER_MS    0.65
// Long stationary gaps between position-change events are compressed so a new
// move starts cleanly at the last resting position instead of stretching the
// first step across the pause.
#define TRAIL_BLEND_MAX_MS      20.0
// Blur intensity is a linear function of movement speed between these limits:
// below BLUR_START_SPEED the afterimage stays crisp; at BLUR_FULL_SPEED it
// reaches the configured Blur Amount radius. The range is intentionally wider
// than typical drag speeds (roughly 100-2000 px/s) so slow drags stay nearly
// crisp, medium drags get moderate blur, and only fast flicks reach the cap.
#define BLUR_START_SPEED    100.0
#define BLUR_FULL_SPEED     2000.0
#define BLUR_SPEED_WINDOW_MS 20.0
// Direction is estimated from the net displacement over a short timestamped
// position window, independent of the scalar path-speed intensity. The line
// orientation (symmetric blur, period 180 degrees) is then low-passed with a
// short time constant so reversals and diagonal corrections rotate smoothly
// instead of snapping.
#define BLUR_DIR_WINDOW_MS  12.0
#define BLUR_DIR_MIN_DISP_PX 0.50
#define BLUR_DIR_SMOOTH_MS  9.0
// Velocity-vector smoothing and prompt stop decay. Samples arrive in OS move
// bursts (one per displayed frame while dragging); the hold covers one 60 Hz
// interval so a normal gap between updates does not make the blur breathe,
// and once motion really stops the speed decays to zero in a few ms.
#define BLUR_VEL_TAU_MS     26.0
#define BLUR_VEL_HOLD_MS    17.5
#define BLUR_VEL_DECAY_MS   4.5
// Blur radius follows velocity promptly when slowing (gone <= 50 ms after a
// stop) and eases in gradually when speeding up (~60 ms time constant) so the
// blur ramps smoothly with speed instead of jumping to maximum at drag start.
#define BLUR_RISE_MS        60.0
#define BLUR_FALL_MS        5.5
// The hidden replacement head chases the already-smoothed speed-matched trail
// radius continuously. Rise is eased over ~30 ms; fall is fast enough to be
// crisp within ~50 ms after the window stops.
#define HEAD_RISE_MS        30.0
#define HEAD_FALL_MS        6.0
#define HEAD_SLOW_FALL_MS   12.0
// Below this full-resolution radius the blur runs at full sprite resolution;
// above it, it runs on a cached half-resolution sprite (2 full px tap spacing)
// and is bilinearly upscaled. This cuts blur rebuild cost by ~4x and keeps the
// hidden head/trail updates inside a single compositor frame.
#define BLUR_HALF_MIN_PX    1.6f
// Active-motion trail strength ramp (pixels/second). Ordinary window dragging
// (roughly 35-700 px/s) is visibly in range; opacity rises smoothly with speed
// and caps below configured opacity even at very fast speeds. Release fade
// duration/curve is unchanged.
#define TRAIL_SUBTLE_START_SPEED 35.0
#define TRAIL_FULL_SPEED         700.0
#define TRAIL_MAX_STRENGTH       0.80
#define TRAIL_SPEED_WINDOW_MS    48.0
#define TRAIL_SPEED_SMOOTH_MS    24.0
// Back-and-forth wiggles accumulate path speed without much net movement.
// Measure direction persistence over a longer span and damp those wiggles so
// straight fast flicks keep the full strength.
#define TRAIL_STRAIGHT_WINDOW_MS 120.0
#define TRAIL_WIGGLE_MIN         0.45

// DwmGetWindowAttribute constants not present in all SDK headers.
#define DWMWA_EXTENDED_FRAME_BOUNDS_ 9
#define DWMWA_WINDOW_CORNER_PREFERENCE_ 33
#define DWMWA_TRANSITIONS_FORCEDISABLED_ 3
#define DWMWA_USE_IMMERSIVE_DARK_MODE_ 20
#define DWMWA_USE_IMMERSIVE_DARK_MODE_OLD_ 19
#define DWMWCP_DONOTROUND_ 1

// td is the sub-millisecond QPC timestamp (ms) used for velocity/direction
// estimation and trail path spacing; t remains the integer-ms timestamp for
// existing timing/keep logic.
struct Sample { int x, y, w, h; LONGLONG t; double td; };
// Trail copies sampled along the live path; sub-millisecond timestamps keep
// dense copies individually graded by age. On release/stop this list is
// snapshotted in place (fade0) so the fade never re-spaces or jumps copies.
struct TrailCopy { int x, y; double t; float fade0; };
static TrailCopy g_copies[MAX_TRAIL_COPIES];
static int g_copyN;
// Current signed movement heading for the trail geometry (unit vector from the
// newest path step). Used only to keep trail copies behind the live window and
// to discard retraced pre-turnaround history; blur/strength use their own path.
static double g_trailGeomHX = 1.0, g_trailGeomHY = 0.0;
static bool g_trailGeomValid;

static bool g_topmostTrail;
static bool g_overlayExcluded;

// Settings, written on the Windhawk settings thread and read by the render thread.
static std::atomic<int> g_opacity{97}, g_trailMs{48}, g_hideWhenFast{1}, g_hideSpeed{20};
static std::atomic<int> g_blurAmount{DEFAULT_BLUR_AMOUNT};

// Thread and overlay lifetime.
static HANDLE g_stopEvent, g_readyEvent, g_thread;
static std::atomic<bool> g_stop{false};
static std::atomic<bool> g_overlayReady{false};
static bool g_started;
static LARGE_INTEGER g_freq, g_start;

// Overlay windows and surfaces (owned by the render thread). One fixed-size
// layered window is kept per monitor so a layered window never spans or moves
// across monitors with different DPI/scale factors.
#define MAX_MON_OVERLAYS 8
struct MonOverlay {
    RECT mon;
    HWND hwnd;
    HDC hdc;
    HBITMAP dib;
    HGDIOBJ old;
    UINT32* bits;
    int w, h;
    bool shown;
    bool hasDirty;
    RECT dirty;
};
static MonOverlay g_monOv[MAX_MON_OVERLAYS];
static HWND g_overlayBehindHwnd;
static int g_monOvN;
static HINSTANCE g_overlayInst;
static HDC g_memDc;
static HBITMAP g_dib;
static HGDIOBJ g_dibOld;
static UINT32* g_bits;
static UINT32* g_trail;
static UINT32* g_smooth;
static int g_smoothCap;
static RECT g_canvas;          // screen rect covered by the canvas
static RECT g_virtualRect;
static int g_cw, g_ch;
static bool g_surfaceRecreated;
static RECT g_liveRect;        // screen rect that may contain trail pixels
static RECT g_restoreMaskLocal; // prepared restore handoff bitmap region
static bool g_restoreMaskValid;
static bool g_shown;

// A separate window draws the crisp replacement copy. The window, its DC/DIB
// and every move/UpdateLayeredWindow call are owned by TrackThread (its
// creator). RenderThread only fills a host-side pixel buffer and bumps a
// content version, so position and bitmap content are applied atomically on
// the owning thread at ~1 ms cadence. Cross-thread ULW/SetWindowPos calls on
// an owned window can synchronously wait on the owner and caused stale jumps
// (and deadlocks when locked), which produced readable duplicate windows.
static HWND g_crisp;
static HDC g_crispHdc;                 // owned by TrackThread
static HBITMAP g_crispDib;             // owned by TrackThread
static HGDIOBJ g_crispOld;             // owned by TrackThread
static int g_crispDibW, g_crispDibH;   // owned by TrackThread
static UINT32* g_crispPixels;          // host buffer filled by RenderThread
static int g_crispW, g_crispH;         // host buffer dimensions
static SRWLOCK g_crispBufLock = SRWLOCK_INIT;
static std::atomic<unsigned> g_crispContentVer{0};
static std::atomic<bool> g_crispWantVisible{false};
static std::atomic<bool> g_crispShown{false};
static int g_crispX = 0, g_crispY = 0; // owned by TrackThread

// Dedicated head overlay window (owned by TrackThread, just like the crisp
// helper). The head bitmap (sprite + optional synthetic DWM shadow) is composed
// by RenderThread into a double-buffered shared surface and published with a
// version counter. TrackThread uploads changed content and follows the live
// dragged-window rectangle at ~1 ms cadence using cheap SetWindowPos moves, so
// the opaque replacement never lags behind the real window (no exposed DWM hide
// fade / double image) and does not inherit the trail overlay's redraw cost.
static HWND g_headHwnd;                 // owned by TrackThread
static HDC g_headHdc;                   // owned by TrackThread
static HBITMAP g_headDib;               // owned by TrackThread
static HGDIOBJ g_headOld;               // owned by TrackThread
static int g_headDibW, g_headDibH;      // owned by TrackThread
static UINT32* g_headDibBits;           // owned by TrackThread
static bool g_headShown;                // owned by TrackThread
static int g_headWinX, g_headWinY;      // owned by TrackThread
static int g_headMetaSide, g_headMetaTop; // owned by TrackThread (from latest content)
static long long g_headLastRaiseSeq;    // owned by TrackThread
static UINT32* g_headShareBuf[2];
static int g_headShareCap[2];
static int g_headShareActive;           // index of latest published buffer
static SRWLOCK g_headBufLock = SRWLOCK_INIT;
static std::atomic<unsigned> g_headShareVer{0};
static std::atomic<unsigned> g_headAppliedVer{0};
static std::atomic<bool> g_headWantVisible{false};
static std::atomic<unsigned> g_headRaiseSeq{0};
static std::atomic<unsigned> g_headRaiseApplied{0};
static std::atomic<bool> g_headWindowReady{false};
static std::atomic<bool> g_headShownAtomic{false};
// Actual head ULW completion (QpcMs*1000) and smoothed duration, written by
// TrackThread after content uploads so RenderThread can pace head-only frames
// on the real submit boundary instead of guessing from RenderFrame time.
static std::atomic<long long> g_headUlwEndUs{0};
static std::atomic<int> g_headUlwDurUs{0};
// Metadata for the active shared buffer (written under g_headBufLock before
// the version bump, read by TrackThread under the same lock).
static int g_headShareW, g_headShareH;
static int g_headShareSide, g_headShareTop;
// Content cache signature (RenderThread only).
static bool g_headContentValid;
static unsigned g_headContentSpriteVer;
static int g_headContentKind;           // 0 crisp sprite, 1 trail blur, 2 head blur
static float g_headContentR, g_headContentDx, g_headContentDy;
static double g_headContentLastBlurMs;
static bool g_headContentShadow;
static UINT32 g_headContentShadowK;
static int g_headContentSide, g_headContentTop, g_headContentBot;
static int g_headContentW, g_headContentH;
// Relative trail stamps composed into the live-moved head bitmap. Keeping
// the tail in the same layered window as the replacement head makes trail and
// window one rigid bitmap, so arbitrary live motion cannot open a gap.
struct HeadTailStamp { int dx, dy; UINT32 alpha; };
static HeadTailStamp g_headComposeTail[STAMP_MAX_COPIES + 2];
static int g_headComposeTailN;
static const UINT32* g_headComposeTailSrc;
static bool g_headComposeTailRounded;
static HeadTailStamp g_headContentTail[STAMP_MAX_COPIES + 2];
static int g_headContentTailN;
static bool g_headContentTailUsesBlur;
static double g_headContentTailBlurMs;
static bool g_headContentTailRounded;
static HeadTailStamp g_lastTailStamps[STAMP_MAX_COPIES + 2];
static int g_lastTailN;
static bool g_lastTailUsesBlur;
static bool g_tailInHead;
static bool g_tailTransferPending;
static double g_diagHeadUploadMs;
static UINT32* g_blurTmp;
static int g_blurTmpCap;
static UINT32* g_blurOut;
static int g_blurOutCap;
static UINT32* g_blurAlt;
static int g_blurAltCap;
static UINT32* g_blurWriteTarget;
// Half-resolution sprite pyramid + scratch buffers used by the fast blur path.
static UINT32* g_spriteHalf;
static int g_spriteHalfW, g_spriteHalfH, g_spriteHalfCap;
static unsigned g_spriteHalfVer;
static UINT32* g_blurLowA;
static UINT32* g_blurLowB;
static UINT32* g_blurLowTmp;
static int g_blurLowCap;
// Current blur pass source/dimensions (full sprite or its half-res copy).
static const UINT32* g_blurSrc;
static int g_blurW, g_blurH;
static UINT32* g_blurTmpCur;
static int g_blurRX, g_blurRY;
static bool g_blurAlphaMode;      // premultiplied RGBA blur for transparent sprites
static bool g_upAlphaMode;
static int g_crispBlurRX, g_crispBlurRY;
static float g_crispBlurRadius;
static float g_crispBlurDirX, g_crispBlurDirY;
static int g_blurTapDx[MAX_BLUR_TAPS], g_blurTapDy[MAX_BLUR_TAPS];
static int g_blurTapW00[MAX_BLUR_TAPS], g_blurTapW10[MAX_BLUR_TAPS];
static int g_blurTapW01[MAX_BLUR_TAPS], g_blurTapW11[MAX_BLUR_TAPS];
static bool g_blurMajorX;
static int g_blurTaps;
static bool g_crispValid;
static float g_liveBlur;
static float g_blurTargetDbg;
static float g_liveDirX, g_liveDirY;
static LONGLONG g_blurUpdateTime;
static double g_lastCrispBitmapMs;
static unsigned g_spriteVersion;
static unsigned g_crispBlurSpriteVer;
static bool g_stampUseBlur;
static bool g_fadeStampUseBlur;
static const UINT32* g_stampSprite;
// Hidden-head blur transition buffers/state. The trail stamps keep using the
// normal speed-matched g_blurOut bitmap; the hidden replacement head can use
// its own transitional radius so hide/restore blur is continuous without
// altering trail appearance.
static const UINT32* g_headSprite;
static UINT32* g_headBlurOut;
static int g_headBlurOutCap;
static UINT32* g_headBlurAlt;
static int g_headBlurAltCap;
static bool g_headBlurValid;
static float g_headBlurRadius;
static float g_headBlurDirX = 0.0f, g_headBlurDirY = -1.0f;
static unsigned g_headBlurSpriteVer;
static bool g_headBlendActive;
static float g_headBlendR;
static float g_headBlendFromR;
static double g_headBlendStartMs;
static double g_headBlendDurMs;
static double g_headBlendLastMs;
static bool g_headBlendCrisp;
static bool g_headBlendToCrisp;
static float g_headDisplayedR;
static bool g_headEaseActive;
static float g_headEaseFromR;
static double g_headEaseStartMs;
static double g_headEaseDurMs;
static double g_hideShadowStartMs;
static UINT32 g_headShadowMixK = 256;
static bool g_wasHiddenView;
static bool g_hideDefocusActive;
static bool g_hideDefocusCrisp;
static bool g_releaseDefocus;
static bool g_releaseCoverActive;
static HWND g_releaseCoverHwnd;
static double g_releaseCoverUntilMs;
static double g_releaseCoverHardUntilMs;
static double g_releaseCoverCleanSinceMs;
static const double RELEASE_COVER_HOLD_MS = 100.0;
static const double RELEASE_COVER_MAX_MS = 220.0;
static const double RELEASE_COVER_SETTLE_MS = 32.0;
static bool g_skipHeadBlendUpdate;
static bool g_headBlendFramePrepared;
static float g_lastTrailR;
static bool g_lastTrailUsesBlur;

// Lightweight tracker that follows the native window position between
// compositor frames so the blurred replacement never lags behind the real
// window and lets sharp text peek out in front during quick movements.
static HWND g_trackHwnd;
static int g_trackOffX, g_trackOffY;
static std::atomic<int> g_trackPosX{0}, g_trackPosY{0};
static HANDLE g_trackThread;
static HANDLE g_crispReadyEvent;
static bool g_lastHideMode;

// Only the main Explorer shell process may own the trail overlay. Windows can
// run additional explorer.exe COM factory processes for folder windows; letting
// each of them run the mod would stack multiple overlays, hide/restore the same
// dragged window independently, and make the hidden replacement look opaque or
// leave it non-interactive during races.
static HANDLE g_instanceMutex;

// Small worker pool used while a window trail frame is being rendered.
#define MAX_POOL_WORKERS 20
static SRWLOCK g_poolLock = SRWLOCK_INIT;
static CONDITION_VARIABLE g_workCv = CONDITION_VARIABLE_INIT;
static CONDITION_VARIABLE g_doneCv = CONDITION_VARIABLE_INIT;
static HANDLE g_workerThreads[MAX_POOL_WORKERS];
static int g_workerCount;
static bool g_poolExit;
static unsigned long long g_jobGen;
static int g_jobDone;
static void (*g_jobFn)(int, int);

struct StampDef { int x, y; UINT32 alpha; };
static StampDef g_stampList[STAMP_MAX_COPIES + 2];
static int g_stampN;
static RECT g_jobBandRect;
static RECT g_jobDecayRect;
static UINT32 g_jobDecayK;
static RECT g_jobSmoothLocal;
// When stamping active/fade trail copies, the inner window area is hidden by
// the real window. Skip it except for a safety border inside the trailing
// edges large enough to cover window movement until the next presentation.
static bool g_stampClipCore;
static RECT g_stampCoreRect;
static RECT g_headRect;
static UINT32 g_headK;
// Software DWM-style drop shadow for the simulated (hidden) window head.
// The real window hides during fast drags, taking its DWM shadow with it.
// Drawing a matching soft shadow under the hidden snapshot keeps the window
// edge/shadow stable across fast <-> slow transitions.
static RECT g_headShadowRect;
static bool g_headDrawShadow;
static float g_spriteCornerRadius;
static float g_spriteDpiScale = 1.0f;
static float g_shadowDpiScale = 1.0f;
static int g_shadowSideDist = 58;
static int g_shadowTopDist = 36;
static int g_shadowBottomDist = 90;
// Absolute 1D falloff profiles (0..1) indexed by physical pixel distance.
static float g_shadowTopProf[400];
static float g_shadowBottomProf[400];
static float g_shadowSideProf[400];
// Windows 11 renders the real DWM drop shadow at full table strength for
// dark-mode windows, but about half strength for light-mode windows. Store the
// active target's per-region multipliers so the synthetic hidden shadow always
// matches that window's real DWM shadow.
static float g_shadowTopScale = 1.0f;
static float g_shadowBottomScale = 1.0f;
static float g_shadowSideScale = 1.0f;
// Normalized horizontal falloff outside left/right edges (1 = center).
static float g_shadowHOutBot[400];
static float g_shadowHOutTop[400];
// Normalized inside-width horizontal modulation and side vertical weight.
static float g_shadowHInBot[129];
static float g_shadowHInTop[129];
static float g_shadowSideW[129];
// Per-sprite cached synthetic shadow alpha layer (window-local coordinates).
// Precomputing this once per sprite geometry/theme removes the expensive
// per-pixel shadow math from every hidden trail frame. Multiple slots keep
// both monitors' DPI geometries cached across repeated crossings.
#define SHADOW_CACHE_SLOTS 4
struct HeadShadowCacheSlot {
    int cw, ch, winW, winH;
    float dpiScale, sideDist, topDist, bottomDist;
    float topScale, bottomScale, sideScale, corner;
    unsigned char* data;
};
static HeadShadowCacheSlot g_headShadowSlots[SHADOW_CACHE_SLOTS];
static int g_headShadowSlotNext;
static unsigned char* g_headShadowCache;
static int g_headShadowCacheW, g_headShadowCacheH;
static int g_headShadowCacheWinW, g_headShadowCacheWinH;
static float g_headShadowCacheDpiScale;
static float g_headShadowCacheSideDist, g_headShadowCacheTopDist, g_headShadowCacheBottomDist;
static float g_headShadowCacheTopScale, g_headShadowCacheBottomScale, g_headShadowCacheSideScale;
static float g_headShadowCacheCornerRadius;
static bool g_headShadowCacheValid;
static void BuildHeadShadowCache();

// Current window snapshot.
static UINT32* g_sprite;
static unsigned char* g_spriteRowOpaque;
static int g_spriteW, g_spriteH;
static int g_spriteOffX, g_spriteOffY; // visible frame offset inside GetWindowRect
static int g_captureWrW, g_captureWrH;
static LONGLONG g_spriteCaptureTime;
static HWND g_spriteHwnd;
// True when the captured window content itself carries transparency (per-pixel
// alpha or layered constant alpha/color-key), as opposed to only the rounded
// corner mask of an otherwise opaque window.
static bool g_spriteContentAlpha;

// Drag session state (owned by the render thread).
static bool g_activeSession;
static bool g_fadingOut;        // mouse released: keep aging existing copies until gone
static bool g_trailAging;       // stationary/release fade factor active (60 Hz pacing)
static LONGLONG g_fadeStart;    // elapsed-time origin of the current fade-out
static int g_fadeMs;            // configured fade duration captured at fade start
static bool g_fadeZeroPresented; // transparent frame presented before hiding overlay
static LONGLONG g_fadeZeroAt;     // time the transparent frame was presented
static int g_lastMotionX, g_lastMotionY; // target position observed at last render
static LONGLONG g_lastMotionTime;        // time target position (or cursor) last changed
// Transition-state reliability: track the RenderThread sampling cadence and
// cursor motion so a delayed/stalled window-position sample is not mistaken
// for a genuine stop.
static LONGLONG g_lastRecordSampleTime;
static bool g_haveCursorPos;
static int g_lastCursorX, g_lastCursorY;
static double g_trailSpeedEma;           // smoothed recent path speed (px/s) for active strength
static double g_trailStraightEma = 1.0;  // smoothed net/path ratio (damps wiggles)
static LONGLONG g_trailSpeedAt;          // last time g_trailSpeedEma was updated
static HWND g_activeHwnd;
static HWND g_pendingHwnd;
static RECT g_pendingWr;
static LONGLONG g_pendingTime;
static bool g_pendingSpriteValid;
static HWND g_preHwnd;
static RECT g_preWr;
static LONGLONG g_preTime;
static bool g_preValid;
static HWND g_hoverHwnd;
static RECT g_hoverWr;
static double g_hoverSinceMs;
static LONG g_hoverCursorX;
static LONG g_hoverCursorY;
static double g_preCaptureMs;
static HWND g_preFailHwnd;
static double g_preFailUntilMs;
static LONGLONG g_lastCaptureFail;
static bool g_inResize;
static int g_resizeObsW, g_resizeObsH;
static std::atomic<bool> g_sampleActive{false};
static SRWLOCK g_histLock = SRWLOCK_INIT;
static LONGLONG g_lastResizeCapture;
static LONGLONG g_lastResizeChange;
static bool g_crossActive;
// True while Windows is resizing the dragged window for a monitor DPI change.
// Position samples pause/change geometry during this interval; hold the blur
// velocity instead of letting it collapse to crisp and pop back.
static std::atomic<bool> g_crossGuard{false};
static std::atomic<bool> g_velReseed{false};
static std::atomic<LONGLONG> g_velGraceT{0};
static double g_diagCrossLastLogMs;
static void ResetSpriteCache();
static bool RescaleSpriteForWindow(HWND hwnd, const RECT& wr);
// Pause after a window size/DPI change before re-capturing the sprite and
// resuming the normal move trail. This keeps resize gestures trail-free and
// avoids recreating WGC capture sessions during monitor/DPI transitions.
#define RESIZE_SETTLE_MS 110
static bool g_sessionWasTopmost;

static Sample g_hist[MAX_SAMPLES];
static int g_histN;
// Smoothed window velocity vector (px/s), kept for diagnostics/reset state.
// Blur speed and direction are computed separately from the short timestamped
// position history so reversals cannot cancel the scalar speed.
static double g_velX, g_velY;
static float g_dbgVelSpeed, g_dbgVelX, g_dbgVelY, g_dbgVelAge;
static LONGLONG g_velLastT;
// Sub-millisecond timestamp of the last distinct position change (guarded by
// g_histLock). Used for the prompt stop hold/decay of the scalar path speed.
static double g_velLastTd;
// Last valid blur direction target (line unit vector) and scalar speed, kept
// across tiny net-displacement moments and DPI crossings so the direction and
// intensity do not collapse when a single short window is ambiguous.
static float g_blurDirCacheX, g_blurDirCacheY;
static double g_blurSpeedCache;
static bool g_blurDirCacheValid;
// Last distinct position change observed by TrackThread (duplicate history
// samples appended by the RenderThread fallback must not shrink the dt used
// for velocity steps).
static bool g_velHavePos;
static int g_velPosX, g_velPosY;
static LONGLONG g_velPosT;
static LONGLONG g_velPrevT;
static int g_velPrevX, g_velPrevY;
static LONGLONG g_lastMove, g_lastFast;
static LONGLONG g_hideSlowSince;
static LONGLONG g_lastRestoreTime;
// A restore caused by sustained slow motion (not a stop/release) keeps the
// re-hide boost for the rest of the drag so threshold-boundary wiggles cannot
// cycle hide -> restore -> hide and blink the blurred replacement.
static bool g_hideRestoreSlow;
// After a resize/DPI change (e.g., crossing between monitors), do not hide the
// real window for a short cooldown. Aggressive left/right crossings otherwise
// repeat hide/restore transitions during monitor changes.
static LONGLONG g_hideSuppressUntil;
static LONGLONG g_lastCrossResizeMs;
// Set while ShowWindow/restore is transitioning the real dragged window. The
// window can momentarily report its pre-drag rect during SW_SHOW, which must
// not be recorded as real movement (otherwise speed spikes to ~50,000 px/s and
// causes an immediate restore->hide flicker and a blown-up blur).
static std::atomic<bool> g_histTransitionGuard{false};
static bool g_hideWanted;

// Actual dragged-window hiding (hideWhenFast). ShowWindow(SW_HIDE) keeps the
// native modal move loop and mouse capture alive (the window keeps tracking
// the cursor invisibly), and unlike a transparent layered window it does not
// slow DWM updates of our trail overlay. DWM transitions are disabled for the
// target first so hiding/restoring is immediate without a fade-out ghost.
static bool g_realHidden;
static std::atomic<bool> g_realHiddenAtomic{false};
static HWND g_realHiddenHwnd;
static bool g_restoreHoldActive;
static HWND g_restoreHoldHwnd;
static RECT g_restoreHoldWr;
static double g_restoreHoldStartMs;
static double g_restoreHoldUntilMs;
static double g_restoreHoldHardUntilMs;
static double g_restoreHoldCleanSinceMs;
static const double RESTORE_HOLD_MAX_MS = 220.0;
static bool g_realOrigTransitionsDisabled;
static bool g_transitionsForcedDisabled;
static HRESULT g_transitionsSetHr = S_OK;
static HRESULT g_transitionsRestoreHr = S_OK;
static HRESULT g_transitionsGetHr = S_OK;
static bool g_realHideFailLogged;
static HANDLE g_realHiddenThread;
static int g_realOrigThreadPriority;
static bool g_realBoostedThread;
static int g_curX, g_curY;
static int g_lastStampX, g_lastStampY;
static LONGLONG g_lastStampTime;
static LONGLONG g_lastFrame;
static bool g_trailActive;
static bool g_needBaseStamp;
static HMONITOR g_mon;
static double g_pxPerCm;
static int g_gap = FRAME_GAP_MS;
static double g_activeGapMs = 8.3;     // half the monitor refresh period, like pointer/drag
static double g_activeNextRenderMs = 0.0;
#ifdef WAT_DIAG
static std::atomic<int> g_diagSpriteSeq{-1};
static double g_diagPresCopyMs = 0.0;
static double g_diagPresUlwMs = 0.0;
static int g_diagPresMons = 0;
static int g_diagPresFull = 0;
static double g_diagLastSampleMs = 0.0;
static double g_diagMaxTrackGap = 0.0;
static long long WallMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return (long long)((u.QuadPart - 116444736000000000ULL) / 10000ULL);
}
static FILE* g_diagFile = nullptr;
static CRITICAL_SECTION g_diagLock;
static bool g_diagLockInit = false;
static char g_diagFileBuf[65536];
static void DiagLog(const char* fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf) - 2, fmt, ap);
    va_end(ap);
    if (n < 0) return;
    if (n > (int)sizeof(buf) - 3) n = sizeof(buf) - 3;
    buf[n++] = '\n';
    if (!g_diagLockInit) {
        InitializeCriticalSection(&g_diagLock);
        g_diagLockInit = true;
    }
    EnterCriticalSection(&g_diagLock);
    if (!g_diagFile) {
        g_diagFile = _wfopen(L"C:\\Users\\Admin\\AppData\\Local\\Temp\\opencode\\wat_diag.csv", L"ab");
        if (g_diagFile) setvbuf(g_diagFile, g_diagFileBuf, _IOFBF, sizeof(g_diagFileBuf));
    }
    if (g_diagFile) fwrite(buf, 1, (size_t)n, g_diagFile);
    LeaveCriticalSection(&g_diagLock);
}
static void DiagClose() {
    if (!g_diagLockInit) return;
    EnterCriticalSection(&g_diagLock);
    if (g_diagFile) {
        fflush(g_diagFile);
        fclose(g_diagFile);
        g_diagFile = nullptr;
    }
    LeaveCriticalSection(&g_diagLock);
}
#define DIAG(...) DiagLog(__VA_ARGS__)
#else
#define DIAG(...) ((void)0)
#endif

// Pacing: present trail updates at a fixed integer number of compositor ticks.
static double g_tickPeriodMs = 16.667;
static double g_tickMeasuredAtMs = -100000.0;
static double g_paceAnchor;
static int g_paceTicks = 1;
static int g_paceFrameIdx;
static double g_paceWorkMs;
static int g_paceHighCount;
static int g_paceLowCount;
static double g_updateDurEstMs = 0.4;
static double g_renderComputeEma = 2.0;
static double g_renderStartMs;
static double g_prePaceWaitMs;
static bool g_lastPresented;
static double g_framePaceWaitMs;
static bool g_inPaceWait;
static double g_curPaceDeadline;
static bool g_blurDeferredThisFrame;
static int g_blurDeferStreak;
static double g_blurBuildEma = 2.0;
static HANDLE g_waitTimer;
static double QpcMs();

static void PreciseWaitUntil(double deadline) {
    double rem = deadline - QpcMs();
    if (rem <= 0) return;
    if (rem > 0.35) {
        if (!g_waitTimer) {
            g_waitTimer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002, TIMER_ALL_ACCESS);
        }
        if (g_waitTimer) {
            double sleepMs = rem - 0.20;
            if (sleepMs < 0.1) sleepMs = 0.1;
            LARGE_INTEGER due;
            due.QuadPart = -(LONGLONG)(sleepMs * 10000.0);
            if (SetWaitableTimer(g_waitTimer, &due, 0, nullptr, nullptr, FALSE)) {
                WaitForSingleObject(g_waitTimer, (DWORD)(rem + 20.0));
            }
        } else {
            DWORD sl = (DWORD)(rem > 2.0 ? rem - 1.0 : 0.0);
            if (sl) Sleep(sl);
        }
    }
    int guard = 0;
    while (QpcMs() < deadline && guard++ < 100000) _mm_pause();
}

static LONGLONG Now() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (t.QuadPart - g_start.QuadPart) * 1000 / g_freq.QuadPart;
}
static double QpcMs() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (double)(t.QuadPart - g_start.QuadPart) * 1000.0 / (double)g_freq.QuadPart;
}
// During release fade-out or a stationary hold where copies are simply aging
// with no new motion, present on every compositor tick so the short trail
// lifetime resolves into multiple gradual opacity steps instead of a single
// coarse update. Moving drags keep the normal paced cadence.
static bool FadePacingActive() {
    return g_fadingOut || g_trailAging;
}
static double MeasureTickPeriod(int samples) {
    if (samples < 1) samples = 1;
    if (samples > 8) samples = 8;
    double vals[8];
    int n = 0;
    DwmFlush();
    double prev = QpcMs();
    for (int i = 0; i < samples; i++) {
        DwmFlush();
        double now = QpcMs();
        double d = now - prev;
        prev = now;
        if (d > 0.15 && d < 120.0) vals[n++] = d;
    }
    g_tickMeasuredAtMs = QpcMs();
    if (n <= 0) return 0.0;
    double total = 0;
    for (int i = 0; i < n; i++) total += vals[i];
    double avg = total / n;
    return avg;
}
static DWORD WINAPI PoolWorker(void* arg) {
    int index = (int)(intptr_t)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
    unsigned long long seen = 0;
    AcquireSRWLockExclusive(&g_poolLock);
    for (;;) {
        while (!g_poolExit && seen == g_jobGen) {
            SleepConditionVariableSRW(&g_workCv, &g_poolLock, INFINITE, 0);
        }
        if (g_poolExit) {
            ReleaseSRWLockExclusive(&g_poolLock);
            break;
        }
        seen = g_jobGen;
        void (*fn)(int, int) = g_jobFn;
        int parts = g_workerCount + 1;
        ReleaseSRWLockExclusive(&g_poolLock);
        if (fn) fn(index + 1, parts);
        AcquireSRWLockExclusive(&g_poolLock);
        g_jobDone++;
        if (g_jobDone >= g_workerCount) WakeAllConditionVariable(&g_doneCv);
    }
    return 0;
}

static void PoolStart() {
    g_workerCount = 0;
    g_poolExit = false;
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    int cores = (int)si.dwNumberOfProcessors;
    // Use more helper threads on many-core systems so directional blur
    // rebuilds and the hidden-head shadow composite fit inside one 120 Hz
    // compositor tick even under background CPU/GPU load.
    int want = cores >= 16 ? 7 : (cores >= 8 ? 3 : (cores >= 4 ? 1 : 0));
    if (want > MAX_POOL_WORKERS) want = MAX_POOL_WORKERS;
    for (int i = 0; i < want; i++) {
        HANDLE h = CreateThread(nullptr, 0, PoolWorker, (void*)(intptr_t)i, 0, nullptr);
        if (!h) break;
        g_workerThreads[g_workerCount++] = h;
    }
}

static void PoolStop() {
    AcquireSRWLockExclusive(&g_poolLock);
    bool any = g_workerCount > 0;
    if (any) {
        g_poolExit = true;
        g_jobGen++;
        WakeAllConditionVariable(&g_workCv);
    }
    ReleaseSRWLockExclusive(&g_poolLock);
    if (any) {
        WaitForMultipleObjects((DWORD)g_workerCount, g_workerThreads, TRUE, INFINITE);
        for (int i = 0; i < g_workerCount; i++) {
            CloseHandle(g_workerThreads[i]);
            g_workerThreads[i] = nullptr;
        }
        g_workerCount = 0;
    }
}

static void RunParallel(void (*fn)(int, int)) {
    if (g_workerCount <= 0) {
        fn(0, 1);
        return;
    }
    AcquireSRWLockExclusive(&g_poolLock);
    g_jobFn = fn;
    g_jobDone = 0;
    g_jobGen++;
    WakeAllConditionVariable(&g_workCv);
    ReleaseSRWLockExclusive(&g_poolLock);
    fn(0, g_workerCount + 1);
    AcquireSRWLockExclusive(&g_poolLock);
    while (g_jobDone < g_workerCount) {
        SleepConditionVariableSRW(&g_doneCv, &g_poolLock, INFINITE, 0);
    }
    ReleaseSRWLockExclusive(&g_poolLock);
}

static int Clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void LoadSettings() {
    g_opacity = Clamp(Wh_GetIntSetting(L"trailOpacity"), 1, 100);
    g_trailMs = Clamp(Wh_GetIntSetting(L"trailMs"), 10, 300);
    int blur = Wh_GetIntSetting(L"blurAmount");
    // 0 is a real user setting meaning blur completely off. The metadata
    // default is 100 so Windhawk initializes the setting to 100 for new users.
    g_blurAmount = Clamp(blur, BLUR_AMOUNT_MIN, BLUR_AMOUNT_MAX);
    g_hideWhenFast = Wh_GetIntSetting(L"hideWhenFast") != 0 ? 1 : 0;
    g_hideSpeed = Clamp(Wh_GetIntSetting(L"hideSpeed"), 0, 300);
}

// Refresh rate for active-trail update pacing (half a refresh, like the
// working pointer/drag trails).
static int RefreshRate(HMONITOR mon) {
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    DEVMODEW dm = {};
    dm.dmSize = sizeof(dm);
    if (GetMonitorInfoW(mon, &mi) && EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) &&
        dm.dmDisplayFrequency > 1)
        return (int)dm.dmDisplayFrequency;
    return 60;
}

// Physical pixel density of a monitor, matching the pointer/drag trail speed units.
static double PixelsPerCm(HMONITOR mon, UINT dpi) {
    double fallback = dpi / 2.54 < 20 ? 20 : dpi / 2.54;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return fallback;
    HDC dc = CreateDCW(L"DISPLAY", mi.szDevice, nullptr, nullptr);
    if (!dc) return fallback;
    int mm = GetDeviceCaps(dc, HORZSIZE), px = GetDeviceCaps(dc, HORZRES);
    DeleteDC(dc);
    return mm >= 150 && mm <= 2500 && px >= 320 ? px / (mm / 10.0) : fallback;
}

static double PxPerCmAt(POINT pt) {
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    HMONITOR mainMon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    UINT dpi = 96, mainDpi = 96, dy;
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dy)) || !dpi) dpi = 96;
    if (FAILED(GetDpiForMonitor(mainMon, MDT_EFFECTIVE_DPI, &mainDpi, &dy)) || !mainDpi) mainDpi = 96;
    double mainPx = PixelsPerCm(mainMon, mainDpi);
    return mainPx * dpi / mainDpi;
}

static RECT MakeRect(int l, int t, int r, int b) { RECT x = {l, t, r, b}; return x; }
static bool IsEmpty(const RECT& r) { return r.right <= r.left || r.bottom <= r.top; }
static void GetVirtualRect(RECT* r) {
    r->left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    r->top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    r->right = r->left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    r->bottom = r->top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
}

static void HideCrisp();
static void HideOverlay();
static void SyncMonitorOverlays();
static void DestroyMonitorOverlays();
static bool IsOverlayWindow(HWND hwnd);

// ---- window capture ----

// Windows Graphics Capture fallback for windows without a GDI redirection
// surface (WinUI / DirectComposition / games): Settings, Discord, Chromium
// with GPU overlays, GPUI apps, and fullscreen/windowed games.
extern "C" HRESULT WINAPI CreateDirect3D11DeviceFromDXGIDevice(IDXGIDevice*, IInspectable**);
MIDL_INTERFACE("A9B3D012-3DF2-4EE3-B8D1-8695F457D3C1") IDxgiAccessW : public IUnknown {
  public:
    virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID iid, void** p) = 0;
};
__CRT_UUID_DECL(IDxgiAccessW, 0xA9B3D012, 0x3DF2, 0x4EE3, 0xB8,0xD1,0x86,0x95,0xF4,0x57,0xD3,0xC1)

namespace wgc = winrt::Windows::Graphics::Capture;
namespace wgd = winrt::Windows::Graphics::DirectX;
namespace wgdd = winrt::Windows::Graphics::DirectX::Direct3D11;

static SRWLOCK g_wgcLock = SRWLOCK_INIT;
static SRWLOCK g_wgcCopyLock = SRWLOCK_INIT;
// Held shared for the full lifetime of a FrameArrived callback. Session teardown
// takes it exclusively, waits for accepted callbacks to finish, and then marks
// g_wgcStopping so any already-dispatched callbacks become no-ops. WGC session
// and frame-pool objects are only closed after the exclusive drain, so Close()
// can never race a callback's TryGetNextFrame()/Recreate() calls.
static SRWLOCK g_wgcCbGate = SRWLOCK_INIT;
static HANDLE g_wgcInitThread;
static HANDLE g_wgcInitEvent;
static HANDLE g_wgcFrameEvent;
static std::atomic<int> g_wgcInitState{0}; // 0 none, 1 running, 2 ready, 3 failed
static std::atomic<bool> g_wgcStopping{true};
static std::atomic<unsigned long long> g_wgcGeneration{0};
static std::atomic<int> g_wgcSizeMismatch{0};
static ID3D11Device* g_wgcDev;
static ID3D11DeviceContext* g_wgcCtx;
static wgdd::IDirect3DDevice g_wgcRtDevice{nullptr};
static wgc::GraphicsCaptureItem g_wgcItem{nullptr};
static wgc::Direct3D11CaptureFramePool g_wgcPool{nullptr};
static wgc::GraphicsCaptureSession g_wgcSession{nullptr};
static winrt::event_token g_wgcToken{};
static bool g_wgcHasToken;
static HWND g_wgcHwnd;
static int g_wgcPoolW, g_wgcPoolH;
static UINT32* g_wgcPixels;
static UINT32* g_wgcCbBuf;
static int g_wgcCbW, g_wgcCbH;
static int g_wgcPixW, g_wgcPixH;
static LONGLONG g_wgcPixTime;
static int g_wgcPixSeq;
static int g_wgcConsumedSeq;
static ID3D11Texture2D* g_wgcStaging;
static int g_wgcStagingW, g_wgcStagingH;
static volatile LONG g_wgcCbActive;
static std::atomic<int> g_wgcContinuous{0};
static volatile LONG g_wgcNeedCopy;
// After a capture-size mismatch, leave the WGC session closed briefly so a
// window crossing monitors / changing DPI is not repeatedly torn down and
// recreated inside DWM; the normal post-resize capture restarts it once stable.
static double g_wgcRestartBlockedUntilMs = 0.0;

// Continuous WGC frame pump (owned by a dedicated MTA worker thread so
// session creation never blocks the render thread). It keeps the latest
// presented window frame available with its real premultiplied alpha, so the
// sprite/blur never transitions on an outdated cached screenshot and
// transparent windows never include the desktop behind them.
static SRWLOCK g_wgcPumpLock = SRWLOCK_INIT;
static CONDITION_VARIABLE g_wgcPumpCv = CONDITION_VARIABLE_INIT;
static HANDLE g_wgcPumpThread;
static bool g_wgcPumpExit;
static HWND g_wgcPumpWant;
static int g_wgcPumpWantW, g_wgcPumpWantH;
static HWND g_wgcPumpCur;
static int g_wgcPumpCurW, g_wgcPumpCurH;
static bool g_wgcPumpBusy;
static bool g_wgcPumpSessionOk;
static unsigned long long g_wgcPumpEpoch;
static unsigned long long g_wgcPumpWorkerEpoch;
static HWND g_wgcPumpFailHwnd;
static int g_wgcPumpFailW, g_wgcPumpFailH;
static double g_wgcPumpFailUntilMs;
static double g_wgcPumpHoldUntilMs;
// Render-thread tracking of the newest WGC frame already considered.
static HWND g_wgcSeenHwnd;
static int g_wgcSeenSeq;
static LONGLONG g_wgcSeenTime;
static HWND g_wgcLastGoodHwnd;
static double g_lastWgcInstallMs;

static DWORD WINAPI WgcInitThreadProc(void*) {
    RoInitialize(RO_INIT_MULTITHREADED);
    bool ok = false;
    try {
        bool supp = wgc::GraphicsCaptureSession::IsSupported();
        if (supp) {
            HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                           D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                           D3D11_SDK_VERSION, &g_wgcDev, nullptr, &g_wgcCtx);
            if (FAILED(hr)) {
                hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
                                       D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                       D3D11_SDK_VERSION, &g_wgcDev, nullptr, &g_wgcCtx);
            }
            if (SUCCEEDED(hr) && g_wgcDev) {
                winrt::com_ptr<IDXGIDevice> dxgi;
                if (SUCCEEDED(g_wgcDev->QueryInterface(IID_PPV_ARGS(dxgi.put())))) {
                    winrt::com_ptr<IInspectable> insp;
                    HRESULT hr2 = CreateDirect3D11DeviceFromDXGIDevice(dxgi.get(), insp.put());
                    if (SUCCEEDED(hr2)) {
                        g_wgcRtDevice = insp.as<wgdd::IDirect3DDevice>();
                        ok = (g_wgcRtDevice != nullptr);
                    }
                }
            } else {
            }
        }
    } catch (...) {
        ok = false;
    }
    if (!ok) {
        if (g_wgcCtx) { g_wgcCtx->Release(); g_wgcCtx = nullptr; }
        if (g_wgcDev) { g_wgcDev->Release(); g_wgcDev = nullptr; }
        g_wgcRtDevice = nullptr;
    }
    g_wgcInitState.store(ok ? 2 : 3, std::memory_order_release);
    if (g_wgcInitEvent) SetEvent(g_wgcInitEvent);
    RoUninitialize();
    return 0;
}

static bool WgcEnsureDevice() {
    int st = g_wgcInitState.load(std::memory_order_acquire);
    if (st == 0) return false;
    if (st == 1 && g_wgcInitEvent) WaitForSingleObject(g_wgcInitEvent, 3000);
    return g_wgcInitState.load(std::memory_order_acquire) == 2 && g_wgcDev && g_wgcRtDevice;
}

static void WgcOnFrame(wgc::Direct3D11CaptureFramePool const& pool) {
    InterlockedIncrement(&g_wgcCbActive);
    try {
        auto frame = pool.TryGetNextFrame();
        if (frame) {
#ifdef WAT_DIAG
            double diagAcq = QpcMs();
#endif
            auto cs = frame.ContentSize();
            int fw = cs.Width, fh = cs.Height;
            if (fw > 0 && fh > 0) {
                DIAG("wgc_acquire,fw=%d,fh=%d,t=%.3f", fw, fh, diagAcq);
                AcquireSRWLockExclusive(&g_wgcCopyLock);
                int pw, ph;
                AcquireSRWLockShared(&g_wgcLock);
                pw = g_wgcPoolW; ph = g_wgcPoolH;
                ReleaseSRWLockShared(&g_wgcLock);
                if (fw != pw || fh != ph) {
                    // Never recreate the pool from inside FrameArrived: that
                    // races session.Close()/pool.Close() and deadlocks in WGC.
                    // The render thread restarts the session outside callbacks.
                    g_wgcSizeMismatch.store(1, std::memory_order_release);
                } else {
                    // Do not publish capture frames while the real window is
                    // hidden; a blank/occluded hidden-window frame would be
                    // consumed after restore and replace the good live sprite.
                    bool want = false;
                    if (!g_realHiddenAtomic.load(std::memory_order_acquire)) {
                        want = g_wgcContinuous.load(std::memory_order_relaxed) != 0 ||
                               InterlockedExchange(&g_wgcNeedCopy, 0) != 0;
                    }
                    if (want && g_wgcDev && g_wgcCtx) {
                        try {
                            auto surface = frame.Surface();
                            auto access = surface.as<IDxgiAccessW>();
                            winrt::com_ptr<ID3D11Texture2D> tex;
                            if (SUCCEEDED(access->GetInterface(__uuidof(ID3D11Texture2D), tex.put_void()))) {
                                if (!g_wgcStaging || g_wgcStagingW != fw || g_wgcStagingH != fh) {
                                    if (g_wgcStaging) { g_wgcStaging->Release(); g_wgcStaging = nullptr; }
                                    D3D11_TEXTURE2D_DESC sd = {};
                                    sd.Width = (UINT)fw; sd.Height = (UINT)fh; sd.MipLevels = 1; sd.ArraySize = 1;
                                    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM; sd.SampleDesc.Count = 1;
                                    sd.Usage = D3D11_USAGE_STAGING; sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                                    if (SUCCEEDED(g_wgcDev->CreateTexture2D(&sd, nullptr, &g_wgcStaging))) {
                                        g_wgcStagingW = fw; g_wgcStagingH = fh;
                                    }
                                }
                                if (g_wgcStaging) {
#ifdef WAT_DIAG
                                    double diagCopy0 = QpcMs();
#endif
                                    g_wgcCtx->CopyResource(g_wgcStaging, tex.get());
                                    D3D11_MAPPED_SUBRESOURCE map = {};
                                    if (SUCCEEDED(g_wgcCtx->Map(g_wgcStaging, 0, D3D11_MAP_READ, 0, &map))) {
                                        if (!g_wgcCbBuf || g_wgcCbW != fw || g_wgcCbH != fh) {
                                            free(g_wgcCbBuf);
                                            g_wgcCbBuf = (UINT32*)malloc((size_t)fw * (size_t)fh * 4);
                                            g_wgcCbW = g_wgcCbBuf ? fw : 0;
                                            g_wgcCbH = g_wgcCbBuf ? fh : 0;
                                        }
                                        UINT32* buf = g_wgcCbBuf;
                                        if (buf) {
                                            for (int y = 0; y < fh; y++) {
                                                memcpy(buf + (size_t)y * fw,
                                                       (const BYTE*)map.pData + (size_t)y * map.RowPitch,
                                                       (size_t)fw * 4);
                                            }
                                        }
                                        g_wgcCtx->Unmap(g_wgcStaging, 0);
                                        if (buf) {
#ifdef WAT_DIAG
                                            double diagCopyDone = QpcMs();
                                            int diagSeq = 0;
                                            double diagPub = 0;
#endif
                                            AcquireSRWLockExclusive(&g_wgcLock);
                                            UINT32* oldPixels = g_wgcPixels;
                                            int oldW = g_wgcPixW, oldH = g_wgcPixH;
                                            g_wgcPixels = buf;
                                            g_wgcPixW = fw; g_wgcPixH = fh; g_wgcPixTime = Now();
                                            g_wgcPixSeq++;
                                            g_wgcCbBuf = oldPixels;
                                            g_wgcCbW = oldW;
                                            g_wgcCbH = oldH;
#ifdef WAT_DIAG
                                            diagSeq = g_wgcPixSeq;
                                            diagPub = QpcMs();
#endif
                                            ReleaseSRWLockExclusive(&g_wgcLock);
#ifdef WAT_DIAG
                                            int diagAge = 0;
                                            if (fw > 4 && fh > 4) {
                                                UINT32 px = buf[(size_t)(fh * 55 / 100) * fw + fw / 2];
                                                int rr = (px >> 16) & 255, gg = (px >> 8) & 255, bb = px & 255;
                                                int dec24 = (rr << 16) | (gg << 8) | bb;
                                                using namespace std::chrono;
                                                long long ms = duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
                                                int now24 = (int)(ms & 0xFFFFFFLL);
                                                diagAge = now24 - dec24;
                                                if (diagAge > 0x800000) diagAge -= 0x1000000;
                                                if (diagAge < -0x800000) diagAge += 0x1000000;
                                            }
                                            DIAG("wgc_copy_done,seq=%d,t=%.3f,dur=%.3f,age=%d", diagSeq, diagCopyDone, diagCopyDone - diagCopy0, diagAge);
                                            DIAG("wgc_publish,seq=%d,t=%.3f", diagSeq, diagPub);
#endif
                                            if (g_wgcFrameEvent) SetEvent(g_wgcFrameEvent);
                                        }
                                    }
                                }
                            }
                        } catch (...) {}
                    }
                }
                ReleaseSRWLockExclusive(&g_wgcCopyLock);
            }
            frame.Close();
        }
    } catch (...) {}
    InterlockedDecrement(&g_wgcCbActive);
}

static void WgcStopSession() {
    // Drain accepted callbacks before touching the session/pool. Callbacks that
    // are dispatched after this point acquire the gate, see g_wgcStopping, and
    // return immediately without entering WGC.
    AcquireSRWLockExclusive(&g_wgcCbGate);
    g_wgcStopping.store(true, std::memory_order_release);
    wgc::GraphicsCaptureSession session = nullptr;
    wgc::Direct3D11CaptureFramePool pool = nullptr;
    wgc::GraphicsCaptureItem item = nullptr;
    winrt::event_token tok{};
    bool hasTok = false;
    AcquireSRWLockExclusive(&g_wgcLock);
    session = g_wgcSession; pool = g_wgcPool; item = g_wgcItem;
    tok = g_wgcToken; hasTok = g_wgcHasToken;
    g_wgcSession = nullptr; g_wgcPool = nullptr; g_wgcItem = nullptr;
    g_wgcHasToken = false; g_wgcHwnd = nullptr;
    g_wgcPoolW = g_wgcPoolH = 0;
    g_wgcContinuous.store(0, std::memory_order_relaxed);
    InterlockedExchange(&g_wgcNeedCopy, 0);
    g_wgcSizeMismatch.store(0, std::memory_order_release);
    g_wgcGeneration.fetch_add(1, std::memory_order_acq_rel);
    ReleaseSRWLockExclusive(&g_wgcLock);
    ReleaseSRWLockExclusive(&g_wgcCbGate);
    // No accepted callback can be in WGC now; callbacks dispatched after the
    // drain are rejected before touching these objects.
    if (session) { try { session.Close(); } catch (...) {} }
    if (pool) {
        if (hasTok) { try { pool.FrameArrived(tok); } catch (...) {} }
        try { pool.Close(); } catch (...) {}
    }
    AcquireSRWLockExclusive(&g_wgcLock);
    free(g_wgcPixels);
    g_wgcPixels = nullptr; g_wgcPixW = g_wgcPixH = 0; g_wgcPixTime = 0;
    free(g_wgcCbBuf);
    g_wgcCbBuf = nullptr; g_wgcCbW = g_wgcCbH = 0;
    g_wgcPixSeq = 0; g_wgcConsumedSeq = 0;
    g_wgcSizeMismatch.store(0, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_wgcLock);
}

static bool WgcStartSession(HWND hwnd, int targetW, int targetH) {
    bool haveTarget = targetW > 0 && targetH > 0;
    AcquireSRWLockShared(&g_wgcLock);
    bool same = (g_wgcHwnd == hwnd && g_wgcSession != nullptr &&
                 (!haveTarget || (g_wgcPoolW == targetW && g_wgcPoolH == targetH)));
    ReleaseSRWLockShared(&g_wgcLock);
    if (same) return true;
    // Preserve the continuous-stream request across WgcStopSession(), which
    // resets the flag while tearing down any previous session.
    bool wantContinuous = g_wgcContinuous.load(std::memory_order_relaxed) != 0;
    WgcStopSession();
    if (!WgcEnsureDevice()) { return false; }
    try {
        auto interop = winrt::get_activation_factory<wgc::GraphicsCaptureItem, IGraphicsCaptureItemInterop>();
        wgc::GraphicsCaptureItem item = nullptr;
        HRESULT hr = interop->CreateForWindow(hwnd, winrt::guid_of<wgc::GraphicsCaptureItem>(), winrt::put_abi(item));
        if (FAILED(hr) || !item) return false;
        auto sz = item.Size();
        if (sz.Width <= 0 || sz.Height <= 0 || (size_t)sz.Width * (size_t)sz.Height > MAX_SPRITE_PIXELS) return false;
        auto pool = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(
            g_wgcRtDevice, wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, sz);
        auto session = pool.CreateCaptureSession(item);
        try { session.IsCursorCaptureEnabled(false); } catch (...) {}
        try { session.IsBorderRequired(false); } catch (...) {}
        try { session.MinUpdateInterval(winrt::Windows::Foundation::TimeSpan{ std::chrono::milliseconds(8) }); } catch (...) {}
        unsigned long long gen = g_wgcGeneration.fetch_add(1, std::memory_order_acq_rel) + 1;
        bool continuous = wantContinuous;
        auto token = pool.FrameArrived([gen](wgc::Direct3D11CaptureFramePool const& p,
                                              winrt::Windows::Foundation::IInspectable const&) {
            AcquireSRWLockShared(&g_wgcCbGate);
            if (!g_wgcStopping.load(std::memory_order_acquire) &&
                gen == g_wgcGeneration.load(std::memory_order_acquire)) {
                WgcOnFrame(p);
            }
            ReleaseSRWLockShared(&g_wgcCbGate);
        });
        AcquireSRWLockExclusive(&g_wgcCbGate);
        AcquireSRWLockExclusive(&g_wgcLock);
        g_wgcItem = item; g_wgcPool = pool; g_wgcSession = session;
        g_wgcToken = token; g_wgcHasToken = true;
        g_wgcHwnd = hwnd; g_wgcPoolW = sz.Width; g_wgcPoolH = sz.Height;
        g_wgcContinuous.store(continuous ? 1 : 0, std::memory_order_relaxed);
        g_wgcSizeMismatch.store(0, std::memory_order_release);
        g_wgcStopping.store(false, std::memory_order_release);
        ReleaseSRWLockExclusive(&g_wgcLock);
        ReleaseSRWLockExclusive(&g_wgcCbGate);
        try { session.StartCapture(); } catch (...) { WgcStopSession(); return false; }
        return true;
    } catch (...) {
        WgcStopSession();
        return false;
    }
}

static void WgcSetContinuous(bool on) {
    g_wgcContinuous.store(on ? 1 : 0, std::memory_order_relaxed);
    if (!on) InterlockedExchange(&g_wgcNeedCopy, 0);
}

static bool WgcHasSession() {
    AcquireSRWLockShared(&g_wgcLock);
    bool has = g_wgcSession != nullptr;
    ReleaseSRWLockShared(&g_wgcLock);
    return has;
}

// Returns a newly allocated opaque BGRA buffer matching the extended frame
// bounds (the WGC item size is exactly the DWM extended frame bounds size).
static bool WgcGrabFrame(HWND hwnd, const RECT& ext, UINT32** outPixels, LONGLONG* outTime) {
    int tw = ext.right - ext.left, th = ext.bottom - ext.top;
    if (tw <= 0 || th <= 0 || (size_t)tw * (size_t)th > MAX_SPRITE_PIXELS) return false;
    if (!WgcStartSession(hwnd, tw, th)) return false;
    bool continuous = g_wgcContinuous.load(std::memory_order_relaxed) != 0;
    int startSeq = 0;
    bool haveFresh = false;
    {
        AcquireSRWLockShared(&g_wgcLock);
        startSeq = g_wgcPixSeq;
        haveFresh = continuous && g_wgcPixels && g_wgcPixW > 0 && g_wgcPixH > 0 && Now() - g_wgcPixTime <= 200;
        ReleaseSRWLockShared(&g_wgcLock);
    }
    if (!haveFresh) {
        if (!continuous) InterlockedExchange(&g_wgcNeedCopy, 1);
        double deadline = QpcMs() + 180.0;
        for (;;) {
            double rem = deadline - QpcMs();
            if (rem <= 0) return false;
            // Arm the auto-reset event before checking the sequence, so a
            // frame published between the check and the wait is not missed.
            if (g_wgcFrameEvent) ResetEvent(g_wgcFrameEvent);
            bool got = false;
            AcquireSRWLockShared(&g_wgcLock);
            got = g_wgcPixels && g_wgcPixW > 0 && g_wgcPixH > 0 && g_wgcPixSeq != startSeq;
            ReleaseSRWLockShared(&g_wgcLock);
            if (got) break;
            if (!continuous) InterlockedExchange(&g_wgcNeedCopy, 1);
            DWORD wr = WaitForSingleObject(g_wgcFrameEvent, (DWORD)(rem > 25.0 ? 25.0 : (rem < 1.0 ? 1.0 : rem)));
            if (wr == WAIT_OBJECT_0) {
                AcquireSRWLockShared(&g_wgcLock);
                got = g_wgcPixels && g_wgcPixW > 0 && g_wgcPixH > 0 && g_wgcPixSeq != startSeq;
                ReleaseSRWLockShared(&g_wgcLock);
                if (got) break;
            }
        }
    }
    AcquireSRWLockShared(&g_wgcLock);
    if (!g_wgcPixels || g_wgcPixW <= 0 || g_wgcPixH <= 0) {
        ReleaseSRWLockShared(&g_wgcLock);
        return false;
    }
    int fw = g_wgcPixW, fh = g_wgcPixH;
    UINT32* out = (UINT32*)malloc((size_t)tw * (size_t)th * 4);
    if (!out) {
        ReleaseSRWLockShared(&g_wgcLock);
        return false;
    }
    if (fw == tw && fh == th) {
        memcpy(out, g_wgcPixels, (size_t)tw * th * 4);
    } else {
        for (int y = 0; y < th; y++) {
            int sy = (int)((LONGLONG)y * fh / th);
            const UINT32* srow = g_wgcPixels + (size_t)sy * fw;
            UINT32* drow = out + (size_t)y * tw;
            for (int x = 0; x < tw; x++) {
                int sx = (int)((LONGLONG)x * fw / tw);
                drow[x] = srow[sx];
            }
        }
    }
    if (outTime) *outTime = g_wgcPixTime;
    g_wgcConsumedSeq = g_wgcPixSeq;
    ReleaseSRWLockShared(&g_wgcLock);
    *outPixels = out;
    return true;
}

// ---- continuous WGC frame pump ----
// The worker owns session/pool creation and teardown because creating a WGC
// item takes tens of milliseconds; the render thread only asks for a target
// and consumes whichever latest frame the callback has published.

static void WgcPumpResetSeen() {
    g_wgcSeenHwnd = nullptr;
    g_wgcSeenSeq = 0;
    g_wgcSeenTime = 0;
    g_wgcLastGoodHwnd = nullptr;
}

static void WgcPumpEnsureTarget(HWND hwnd, int w, int h) {
    if (!hwnd || w <= 0 || h <= 0) return;
    if (QpcMs() < g_wgcPumpHoldUntilMs) return;
    AcquireSRWLockExclusive(&g_wgcPumpLock);
    if (g_wgcPumpWant != hwnd || g_wgcPumpWantW != w || g_wgcPumpWantH != h) {
        g_wgcPumpWant = hwnd;
        g_wgcPumpWantW = w;
        g_wgcPumpWantH = h;
        g_wgcPumpFailHwnd = nullptr;
        g_wgcPumpFailUntilMs = 0;
        g_wgcPumpEpoch++;
        WgcPumpResetSeen();
        WakeAllConditionVariable(&g_wgcPumpCv);
    } else if (g_wgcPumpCur == hwnd &&
               (!g_wgcPumpSessionOk || g_wgcSizeMismatch.load(std::memory_order_acquire)) &&
               !g_wgcPumpBusy && QpcMs() >= g_wgcPumpFailUntilMs) {
        // Retry a target whose earlier WGC session attempt failed, was
        // invalidated by a cancel/stop, or whose frame content size no longer
        // matches the pool (stuck capture item) once its backoff has elapsed.
        g_wgcPumpEpoch++;
        g_wgcPumpFailUntilMs = QpcMs() + 1500.0;
        WakeAllConditionVariable(&g_wgcPumpCv);
    }
    ReleaseSRWLockExclusive(&g_wgcPumpLock);
}

static void WgcPumpCancel() {
    AcquireSRWLockExclusive(&g_wgcPumpLock);
    if (g_wgcPumpWant) {
        g_wgcPumpWant = nullptr;
        g_wgcPumpWantW = g_wgcPumpWantH = 0;
    }
    g_wgcPumpSessionOk = false;
    g_wgcPumpEpoch++;
    WgcPumpResetSeen();
    WakeAllConditionVariable(&g_wgcPumpCv);
    ReleaseSRWLockExclusive(&g_wgcPumpLock);
}

static bool WgcPumpStopAndWait(double timeoutMs) {
    AcquireSRWLockExclusive(&g_wgcPumpLock);
    if (!g_wgcPumpWant && g_wgcPumpCur == nullptr && !g_wgcPumpBusy &&
        !g_wgcPumpSessionOk && g_wgcPumpWorkerEpoch == g_wgcPumpEpoch) {
        WgcPumpResetSeen();
        ReleaseSRWLockExclusive(&g_wgcPumpLock);
        return true;
    }
    if (g_wgcPumpWant) {
        g_wgcPumpWant = nullptr;
        g_wgcPumpWantW = g_wgcPumpWantH = 0;
    }
    g_wgcPumpSessionOk = false;
    g_wgcPumpEpoch++;
    WgcPumpResetSeen();
    WakeAllConditionVariable(&g_wgcPumpCv);
    double deadline = QpcMs() + timeoutMs;
    bool idle = false;
    for (;;) {
        if (!g_wgcPumpBusy && g_wgcPumpCur == nullptr &&
            g_wgcPumpWorkerEpoch == g_wgcPumpEpoch) {
            idle = true;
            break;
        }
        double rem = deadline - QpcMs();
        if (rem <= 0.0) break;
        DWORD waitMs = (DWORD)(rem > 50.0 ? 50.0 : (rem < 1.0 ? 1.0 : rem));
        if (!SleepConditionVariableSRW(&g_wgcPumpCv, &g_wgcPumpLock, waitMs, 0)) {
            if (QpcMs() >= deadline) break;
        }
    }
    if (!idle) WgcPumpResetSeen();
    ReleaseSRWLockExclusive(&g_wgcPumpLock);
    return idle;
}

static bool WgcPumpIsActiveFor(HWND hwnd, int w, int h) {
    if (!hwnd || w <= 0 || h <= 0) return false;
    AcquireSRWLockShared(&g_wgcPumpLock);
    bool pumpOk = g_wgcPumpSessionOk && g_wgcPumpCur == hwnd &&
                  g_wgcPumpCurW == w && g_wgcPumpCurH == h;
    ReleaseSRWLockShared(&g_wgcPumpLock);
    if (!pumpOk) return false;
    if (g_wgcSizeMismatch.load(std::memory_order_acquire)) return false;
    AcquireSRWLockShared(&g_wgcLock);
    bool has = g_wgcSession != nullptr && g_wgcHwnd == hwnd;
    ReleaseSRWLockShared(&g_wgcLock);
    return has;
}

static bool WgcPumpActiveHwnd(HWND hwnd) {
    if (!hwnd) return false;
    AcquireSRWLockShared(&g_wgcPumpLock);
    bool ok = g_wgcPumpSessionOk && g_wgcPumpCur == hwnd;
    ReleaseSRWLockShared(&g_wgcPumpLock);
    if (!ok) return false;
    if (g_wgcSizeMismatch.load(std::memory_order_acquire)) return false;
    AcquireSRWLockShared(&g_wgcLock);
    bool has = g_wgcSession != nullptr && g_wgcHwnd == hwnd;
    ReleaseSRWLockShared(&g_wgcLock);
    return has;
}

// Returns a copy of the newest frame only when it differs from the last frame
// already consumed for that window.
static bool WgcCopyLatestRaw(HWND hwnd, UINT32** outPixels, int* outW, int* outH,
                             LONGLONG* outTime, int* outSeq) {
    AcquireSRWLockShared(&g_wgcLock);
    if (!g_wgcPixels || g_wgcHwnd != hwnd || g_wgcPixW <= 0 || g_wgcPixH <= 0 ||
        g_wgcPixSeq <= 0) {
        ReleaseSRWLockShared(&g_wgcLock);
        return false;
    }
    int w = g_wgcPixW, h = g_wgcPixH, seq = g_wgcPixSeq;
    LONGLONG tm = g_wgcPixTime;
    if (g_wgcSeenHwnd == hwnd && g_wgcSeenSeq == seq && g_wgcSeenTime == tm) {
        ReleaseSRWLockShared(&g_wgcLock);
        return false;
    }
    size_t n = (size_t)w * (size_t)h;
    UINT32* buf = (UINT32*)malloc(n * 4);
    if (!buf) {
        ReleaseSRWLockShared(&g_wgcLock);
        return false;
    }
    memcpy(buf, g_wgcPixels, n * 4);
    g_wgcSeenHwnd = hwnd;
    g_wgcSeenSeq = seq;
    g_wgcSeenTime = tm;
    ReleaseSRWLockShared(&g_wgcLock);
    *outPixels = buf;
    *outW = w;
    *outH = h;
    *outTime = tm;
    *outSeq = seq;
    return true;
}

static DWORD WINAPI WgcPumpThreadProc(void*) {
    RoInitialize(RO_INIT_MULTITHREADED);
    for (;;) {
        HWND want = nullptr;
        int ww = 0, hh = 0;
        bool exitNow = false;
        unsigned long long workEpoch = 0;
        AcquireSRWLockExclusive(&g_wgcPumpLock);
        for (;;) {
            exitNow = g_wgcPumpExit;
            want = g_wgcPumpWant;
            ww = g_wgcPumpWantW;
            hh = g_wgcPumpWantH;
            bool sameWant = (want == g_wgcPumpCur &&
                             (want == nullptr || (ww == g_wgcPumpCurW && hh == g_wgcPumpCurH)));
            bool epochPending = (g_wgcPumpWorkerEpoch != g_wgcPumpEpoch);
            if (exitNow || !sameWant || epochPending) break;
            SleepConditionVariableSRW(&g_wgcPumpCv, &g_wgcPumpLock, INFINITE, 0);
        }
        if (exitNow) {
            g_wgcPumpBusy = false;
            ReleaseSRWLockExclusive(&g_wgcPumpLock);
            break;
        }
        workEpoch = g_wgcPumpEpoch;
        g_wgcPumpBusy = true;
        ReleaseSRWLockExclusive(&g_wgcPumpLock);

        if (!want) {
            if (WgcHasSession()) WgcStopSession();
            AcquireSRWLockExclusive(&g_wgcPumpLock);
            g_wgcPumpCur = nullptr;
            g_wgcPumpCurW = g_wgcPumpCurH = 0;
            g_wgcPumpSessionOk = false;
            g_wgcPumpWorkerEpoch = workEpoch;
            g_wgcPumpBusy = false;
            WakeAllConditionVariable(&g_wgcPumpCv);
            ReleaseSRWLockExclusive(&g_wgcPumpLock);
        } else {
            bool cancelled = false;
            AcquireSRWLockExclusive(&g_wgcPumpLock);
            cancelled = (g_wgcPumpExit || g_wgcPumpWant != want ||
                         g_wgcPumpWantW != ww || g_wgcPumpWantH != hh);
            ReleaseSRWLockExclusive(&g_wgcPumpLock);
            bool ok = false;
            if (!cancelled) {
                // Reuse an already-running matching session (e.g. after a
                // Cancel+Ensure of the same target) instead of tearing down
                // and recreating it; otherwise create a fresh one.
                bool match = false;
                AcquireSRWLockShared(&g_wgcLock);
                match = g_wgcSession != nullptr && g_wgcHwnd == want &&
                        g_wgcPoolW == ww && g_wgcPoolH == hh;
                ReleaseSRWLockShared(&g_wgcLock);
                if (match && g_wgcSizeMismatch.load(std::memory_order_acquire)) {
                    WgcStopSession();
                    match = false;
                }
                WgcSetContinuous(true);
                ok = match ? true : WgcStartSession(want, ww, hh);
            }
            if (ok) {
                AcquireSRWLockShared(&g_wgcPumpLock);
                bool stillWanted = !g_wgcPumpExit && g_wgcPumpWant == want &&
                                   g_wgcPumpWantW == ww && g_wgcPumpWantH == hh;
                ReleaseSRWLockShared(&g_wgcPumpLock);
                if (!stillWanted) {
                    // Target was cancelled or changed while the session was
                    // being created; tear down this now-unwanted session on
                    // the worker thread before reporting anything active.
                    WgcStopSession();
                    ok = false;
                    cancelled = true;
                }
            }
            AcquireSRWLockExclusive(&g_wgcPumpLock);
            g_wgcPumpWorkerEpoch = workEpoch;
            if (ok) {
                g_wgcPumpCur = want;
                g_wgcPumpCurW = ww;
                g_wgcPumpCurH = hh;
                g_wgcPumpSessionOk = true;
                g_wgcPumpFailHwnd = nullptr;
                g_wgcPumpFailUntilMs = 0;
#ifdef WAT_DIAG
                DIAG("wgc_pump_start,hwnd=%p,w=%d,h=%d,ok=1,t=%.3f", want, ww, hh, QpcMs());
#endif
            } else if (!cancelled && !g_wgcPumpExit && g_wgcPumpWant == want &&
                       g_wgcPumpWantW == ww && g_wgcPumpWantH == hh) {
                // Record the failed target and back off before retrying so an
                // uncapturable window cannot spin the worker.
                g_wgcPumpCur = want;
                g_wgcPumpCurW = ww;
                g_wgcPumpCurH = hh;
                g_wgcPumpSessionOk = false;
                g_wgcPumpFailHwnd = want;
                g_wgcPumpFailW = ww;
                g_wgcPumpFailH = hh;
                g_wgcPumpFailUntilMs = QpcMs() + 1500.0;
#ifdef WAT_DIAG
                DIAG("wgc_pump_fail,hwnd=%p,w=%d,h=%d,t=%.3f", want, ww, hh, QpcMs());
#endif
            } else {
                g_wgcPumpCur = nullptr;
                g_wgcPumpCurW = g_wgcPumpCurH = 0;
                g_wgcPumpSessionOk = false;
            }
            g_wgcPumpBusy = false;
            WakeAllConditionVariable(&g_wgcPumpCv);
            ReleaseSRWLockExclusive(&g_wgcPumpLock);
        }
    }
    if (WgcHasSession()) WgcStopSession();
    RoUninitialize();
    return 0;
}

static void WgcPumpStartThread() {
    if (g_wgcPumpThread) return;
    g_wgcPumpExit = false;
    g_wgcPumpThread = CreateThread(nullptr, 0, WgcPumpThreadProc, nullptr, 0, nullptr);
}

static void WgcPumpStopThread() {
    if (!g_wgcPumpThread) return;
    AcquireSRWLockExclusive(&g_wgcPumpLock);
    g_wgcPumpExit = true;
    g_wgcPumpWant = nullptr;
    g_wgcPumpWantW = g_wgcPumpWantH = 0;
    WakeAllConditionVariable(&g_wgcPumpCv);
    ReleaseSRWLockExclusive(&g_wgcPumpLock);
    // Always join the worker: it owns/tears down WGC objects, so releasing
    // the D3D/WinRT globals while it is still starting a session would be a
    // use-after-free during uninit.
    WaitForSingleObject(g_wgcPumpThread, INFINITE);
    CloseHandle(g_wgcPumpThread);
    g_wgcPumpThread = nullptr;
    AcquireSRWLockExclusive(&g_wgcPumpLock);
    g_wgcPumpCur = nullptr;
    g_wgcPumpCurW = g_wgcPumpCurH = 0;
    g_wgcPumpSessionOk = false;
    g_wgcPumpBusy = false;
    ReleaseSRWLockExclusive(&g_wgcPumpLock);
}

static void WgcShutdown() {
    WgcPumpStopThread();
    WgcStopSession();
    if (g_wgcInitThread) {
        WaitForSingleObject(g_wgcInitThread, 3000);
        CloseHandle(g_wgcInitThread);
        g_wgcInitThread = nullptr;
    }
    if (g_wgcInitEvent) { CloseHandle(g_wgcInitEvent); g_wgcInitEvent = nullptr; }
    if (g_wgcFrameEvent) { CloseHandle(g_wgcFrameEvent); g_wgcFrameEvent = nullptr; }
    if (g_wgcStaging) { g_wgcStaging->Release(); g_wgcStaging = nullptr; }
    g_wgcSession = nullptr; g_wgcPool = nullptr; g_wgcItem = nullptr;
    g_wgcRtDevice = nullptr;
    if (g_wgcCtx) { g_wgcCtx->Release(); g_wgcCtx = nullptr; }
    if (g_wgcDev) { g_wgcDev->Release(); g_wgcDev = nullptr; }
    free(g_wgcPixels);
    g_wgcPixels = nullptr; g_wgcPixW = g_wgcPixH = 0;
    free(g_wgcCbBuf);
    g_wgcCbBuf = nullptr; g_wgcCbW = g_wgcCbH = 0;
}

// Electron/Chromium windows (Discord, Chrome) briefly present their flat
// BrowserWindow background while their swapchain is being hidden/shown or
// recreated (e.g. Discord's dark #070c17). Those pixels are non-zero, so the
// simple non-black test below accepts them and the hidden replacement or live
// sprite turns into a flat dark window for a frame. Detect near-uniform dark
// frames from the interior (ignoring the 1px border) and reject them.
static bool ImageLooksBlankDark(const UINT32* px, int w, int h) {
    if (!px || w < 16 || h < 16) return true;
    int x0 = 4, x1 = w - 4, y0 = 4, y1 = h - 4;
    int step = ((x1 - x0) > 256 || (y1 - y0) > 256) ? 8 : 4;
    int total = 0, bright = 0;
    double sum = 0.0, sum2 = 0.0;
    for (int y = y0; y < y1; y += step) {
        const UINT32* row = px + (size_t)y * w;
        for (int x = x0; x < x1; x += step) {
            UINT32 v = row[x];
            int r = (v >> 16) & 0xFF, g = (v >> 8) & 0xFF, b = v & 0xFF;
            int lum = (r * 77 + g * 150 + b * 29) >> 8;
            sum += lum;
            sum2 += (double)lum * lum;
            total++;
            if (lum >= 64) bright++;
        }
    }
    if (total <= 0) return true;
    double mean = sum / total;
    double var = sum2 / total - mean * mean;
    double sd = var > 0.0 ? sqrt(var) : 0.0;
    // Normal dark Discord UI has ~14% bright (>=64) pixels and stddev ~32.
    // A blank background is nearly uniform, dark, and has almost no UI pixels.
    return mean < 28.0 && sd < 18.0 && bright * 100 < total * 3;
}

static bool ImageHasContent(const UINT32* px, int w, int h) {
    // PrintWindow / hardware-surface fallbacks can succeed while producing a
    // black bitmap (or a black client area). Require a meaningful fraction of
    // non-black samples, not just one stray pixel. Transparent windows are
    // valid even when most pixels are transparent/zero; only reject frames
    // with no visible premultiplied content at all.
    int total = 0, nonzero = 0, zeroAlpha = 0, partAlpha = 0, nzAlpha = 0;
    int step = 8;
    if (((w + 7) / 8) * ((h + 7) / 8) < 64) step = (w > 128 || h > 128) ? 2 : 1;
    for (int y = 0; y < h; y += step) {
        const UINT32* row = px + (size_t)y * w;
        for (int x = 0; x < w; x += step) {
            UINT32 v = row[x];
            total++;
            if (v & 0x00FFFFFF) nonzero++;
            UINT32 a = v >> 24;
            if (a == 0) zeroAlpha++;
            else { nzAlpha++; if (a != 255) partAlpha++; }
        }
    }
    if (total <= 0) return false;
    if (zeroAlpha * 50 >= total || partAlpha * 20 >= total) {
        // Transparent frame: count any pixel with non-zero alpha as visible
        // content. Opaque or translucent black pixels are valid window content
        // even though their premultiplied RGB is zero; a fully transparent
        // frame (all alpha 0) is still rejected. Small windows sample fewer
        // pixels, so scale the minimum count with the sample size.
        if (nzAlpha < (total >= 64 ? 4 : 1)) return false;
        // Mostly-opaque frames that only tripped the translucent test through
        // antialiased edges still get the blank-dark check.
        if (partAlpha * 2 < total && zeroAlpha * 20 < total &&
            ImageLooksBlankDark(px, w, h)) {
            return false;
        }
        return true;
    }
    if (!(nonzero * 200 >= total)) return false;
    return !ImageLooksBlankDark(px, w, h);
}

// PrintWindow into a zeroed BI_RGB DIB can leave alpha=0 for some classic GDI
// windows even though the RGB content was rendered. Treat that as opaque;
// windows with real per-pixel alpha come through WGC instead.
static void EnsurePrintWindowAlpha(UINT32* px, int w, int h) {
    if (!px || w <= 0 || h <= 0) return;
    int stepY = h > 32 ? 4 : 1;
    int stepX = w > 32 ? 4 : 1;
    for (int y = 0; y < h; y += stepY) {
        const UINT32* row = px + (size_t)y * w;
        for (int x = 0; x < w; x += stepX) {
            if (row[x] >> 24) return;
        }
    }
    size_t n = (size_t)w * (size_t)h;
    for (size_t i = 0; i < n; i++) px[i] |= 0xFF000000u;
}

// True when the captured raw content itself has non-opaque pixels inside the
// frame (ignoring the narrow edge/corner band that DWM antialiasing can make
// partially transparent on every rounded window).
static bool RawHasContentAlpha(const UINT32* px, int w, int h, int radius) {
    if (!px || w < 8 || h < 8) return false;
    int margin = radius + 2;
    if (margin < 4) margin = 4;
    if (w <= margin * 2 || h <= margin * 2) return false;
    int x0 = margin, x1 = w - margin;
    const __m128i ff = _mm_set1_epi32(0xFF);
    for (int y = margin; y < h - margin; y++) {
        const UINT32* row = px + (size_t)y * w;
        int x = x0;
        for (; x + 4 <= x1; x += 4) {
            __m128i v = _mm_loadu_si128((const __m128i*)(row + x));
            __m128i a = _mm_srli_epi32(v, 24);
            __m128i eq = _mm_cmpeq_epi32(a, ff);
            if (_mm_movemask_epi8(eq) != 0xFFFF) return true;
        }
        for (; x < x1; x++) {
            if ((row[x] >> 24) != 255) return true;
        }
    }
    return false;
}

// True for UpdateLayeredWindow (per-pixel alpha) windows, where
// GetLayeredWindowAttributes fails. Those windows must keep the alpha their
// capture reports; an alpha-less PrintWindow result must not be forced opaque.
static bool IsPerPixelLayered(HWND hwnd) {
    if (!hwnd || !(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED)) return false;
    COLORREF key = 0;
    BYTE alpha = 255;
    DWORD flags = 0;
    return GetLayeredWindowAttributes(hwnd, &key, &alpha, &flags) == FALSE;
}

// Apply layered-window transparency (SetLayeredWindowAttributes constant
// alpha / color-key) to a raw content capture. Windows that use per-pixel
// UpdateLayeredWindow transparency already carry premultiplied alpha in the
// WGC frame and GetLayeredWindowAttributes fails for them, leaving it intact.
static bool ApplyLayeredTransparency(UINT32* px, int w, int h, HWND hwnd) {
    if (!px || !hwnd) return false;
    if (!(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED)) return false;
    COLORREF key = 0;
    BYTE alpha = 255;
    DWORD flags = 0;
    if (!GetLayeredWindowAttributes(hwnd, &key, &alpha, &flags)) return false;
    bool useKey = (flags & LWA_COLORKEY) != 0;
    bool useAlpha = (flags & LWA_ALPHA) != 0 && alpha < 255;
    if (!useKey && !useAlpha) return false;
    UINT32 keyBgr = ((UINT32)(key & 0xFF) << 16) |
                    ((UINT32)(key & 0xFF00)) |
                    ((UINT32)((key >> 16) & 0xFF));
    for (int y = 0; y < h; y++) {
        UINT32* row = px + (size_t)y * w;
        for (int x = 0; x < w; x++) {
            UINT32 v = row[x];
            if (useKey && ((v & 0x00FFFFFFu) == keyBgr)) {
                row[x] = 0;
                continue;
            }
            if (useAlpha) {
                UINT32 k = (UINT32)alpha;
                UINT32 b = ((v & 255u) * k + 127u) / 255u;
                UINT32 g = (((v >> 8) & 255u) * k + 127u) / 255u;
                UINT32 r = (((v >> 16) & 255u) * k + 127u) / 255u;
                UINT32 a = (((v >> 24) & 255u) * k + 127u) / 255u;
                v = b | (g << 8) | (r << 16) | (a << 24);
                row[x] = v;
            }
        }
    }
    return true;
}

static bool WindowHasSystemBackdrop(HWND hwnd) {
    int bd = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, 38, &bd, sizeof(bd))) && bd != 0) return true;
    return false;
}

// Soft rounded-corner mask matching the default Windows 11 window corners.
static void ApplyRoundedCorners(UINT32* px, int w, int h, int radius) {
    if (radius < 2 || w < radius * 2 || h < radius * 2) return;
    static const double offs[4] = {0.125, 0.375, 0.625, 0.875};
    for (int cy = 0; cy < radius; cy++) {
        for (int cx = 0; cx < radius; cx++) {
            // Distance test for the top-left quarter circle of this corner pixel.
            int inside = 0;
            for (int sy = 0; sy < 4; sy++) {
                double py = cy + offs[sy] - radius;
                for (int sx = 0; sx < 4; sx++) {
                    double pxi = cx + offs[sx] - radius;
                    if (pxi * pxi + py * py <= (double)radius * radius) inside++;
                }
            }
            if (inside == 16) continue;
            UINT32 cov = (UINT32)((inside * 255 + 8) / 16);
            int xs[4] = {cx, w - 1 - cx, cx, w - 1 - cx};
            int ys[4] = {cy, cy, h - 1 - cy, h - 1 - cy};
            for (int c = 0; c < 4; c++) {
                UINT32* p = px + (size_t)ys[c] * w + xs[c];
                UINT32 v = *p;
                if (cov == 0) {
                    *p = 0;
                } else {
                    // Premultiplied BGRA after multiplying by corner coverage.
                    // Preserve existing alpha for already-transparent content
                    // pixels instead of overwriting it with corner coverage.
                    UINT32 b = ((v & 0xFF) * cov) / 255;
                    UINT32 g = (((v >> 8) & 0xFF) * cov) / 255;
                    UINT32 r = (((v >> 16) & 0xFF) * cov) / 255;
                    UINT32 oa = v >> 24;
                    UINT32 na = (oa == 255) ? cov : (oa * cov + 127) / 255;
                    *p = b | (g << 8) | (r << 16) | (na << 24);
                }
            }
        }
    }
}

// Screen BitBlt is much faster than PrintWindow and never blocks the dragged
// window's UI thread, but it is only valid when the window is fully on screen
// and nothing visible (taskbar, tooltip, another window, or a topmost overlay
// such as the pointer afterimage trail) covers it. On Windows 11 DWM, BitBlt
// from the screen includes layered windows even without CAPTUREBLT, so the
// pointer trail must be treated as an obscurer: otherwise its cursor ghosts
// get baked into the captured window sprite and appear painted on the window.
static bool WindowUnobscuredOnScreen(HWND hwnd, const RECT& ext) {
    RECT virt;
    GetVirtualRect(&virt);
    RECT inter;
    if (!IntersectRect(&inter, &ext, &virt) || !EqualRect(&inter, &ext)) return false;
    bool targetLayered = (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED) != 0;
    for (HWND w = GetWindow(hwnd, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
        if (IsOverlayWindow(w) || w == g_crisp) continue;
        if (!IsWindowVisible(w) || IsIconic(w)) continue;
        wchar_t cls[64] = {};
        int cn = GetClassNameW(w, cls, 64);
        if (cn > 0 &&
            (wcsstr(cls, L"WindowAfterimageTrail") == cls ||
             wcscmp(cls, L"SysDragImage") == 0 ||
             wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0)) {
            continue;
        }
        bool pointerOverlay = cn > 0 && wcsstr(cls, L"PointerAfterimage") == cls;
        if (!targetLayered && !pointerOverlay &&
            (GetWindowLongPtrW(w, GWL_EXSTYLE) & WS_EX_LAYERED)) {
            // Screen BitBlt without CAPTUREBLT normally excludes ordinary
            // layered windows, but the pointer afterimage band is a layered
            // topmost overlay that DWM DOES include on screen grabs. Never
            // skip it here: let the rect test below treat it as an obscurer.
            continue;
        }
        RECT wr;
        if (!GetWindowRect(w, &wr)) continue;
        if (wr.right <= wr.left || wr.bottom <= wr.top) continue;
        if (IntersectRect(&inter, &wr, &ext)) return false;
    }
    return true;
}

// Replace the outer frame/border with the adjacent interior pixels. The
// motion-blurred copy covers the whole visible window rectangle (including the
// real border), so extending the interior outward removes the sharp 1px frame
// while keeping the rounded corners from ApplyRoundedCorners.
static void StripWindowBorder(UINT32* px, int w, int h, int b) {
    if (b < 1 || w <= b * 2 || h <= b * 2) return;
    for (int y = 0; y < h; y++) {
        int sy = y < b ? b : (y >= h - b ? h - 1 - b : y);
        UINT32* row = px + (size_t)y * w;
        if (y >= b && y < h - b) {
            for (int x = 0; x < b; x++) row[x] = px[(size_t)sy * w + b];
            for (int x = w - b; x < w; x++) row[x] = px[(size_t)sy * w + (w - 1 - b)];
        } else {
            const UINT32* src = px + (size_t)sy * w;
            for (int x = 0; x < w; x++) {
                int sx = x < b ? b : (x >= w - b ? w - 1 - b : x);
                row[x] = src[sx];
            }
        }
    }
}

// ClearType subpixel antialiasing leaves strong red/blue fringes around black
// text. Blurring those RGB values directly creates colored halos during motion.
// Smooth only the horizontal chroma (keeping luminance sharp), which cancels
// the subpixel color fringes while leaving real colored UI areas colored.
static void CleanSubpixelFringes(UINT32* px, int w, int h) {
    if (!px || w < 3 || h < 1) return;
    int* buf = (int*)malloc((size_t)w * 6 * sizeof(int));
    if (!buf) return;
    int* dr = buf;
    int* dg = buf + w;
    int* db = buf + 2 * w;
    int* tmp = buf + 3 * w;
    for (int y = 0; y < h; y++) {
        UINT32* row = px + (size_t)y * w;
        for (int x = 0; x < w; x++) {
            UINT32 v = row[x];
            int r = (int)((v >> 16) & 255);
            int g = (int)((v >> 8) & 255);
            int b = (int)(v & 255);
            int lum = (77 * r + 150 * g + 29 * b + 128) >> 8;
            dr[x] = r - lum;
            dg[x] = g - lum;
            db[x] = b - lum;
        }
        for (int c = 0; c < 3; c++) {
            int* src = buf + c * w;
            for (int x = 0; x < w; x++) {
                int x0 = x > 1 ? x - 2 : 0;
                int x1 = x > 0 ? x - 1 : 0;
                int x3 = x + 1 < w ? x + 1 : w - 1;
                int x4 = x + 2 < w ? x + 2 : w - 1;
                tmp[x] = (src[x0] + 2 * src[x1] + 3 * src[x] + 2 * src[x3] + src[x4] + 4) / 9;
            }
            memcpy(src, tmp, (size_t)w * sizeof(int));
        }
        for (int x = 0; x < w; x++) {
            UINT32 v = row[x];
            int r = (int)((v >> 16) & 255);
            int g = (int)((v >> 8) & 255);
            int b = (int)(v & 255);
            int lum = (77 * r + 150 * g + 29 * b + 128) >> 8;
            int nr = lum + dr[x];
            int ng = lum + dg[x];
            int nb = lum + db[x];
            if (nr < 0) nr = 0; else if (nr > 255) nr = 255;
            if (ng < 0) ng = 0; else if (ng > 255) ng = 255;
            if (nb < 0) nb = 0; else if (nb > 255) nb = 255;
            row[x] = (v & 0xFF000000u) | ((UINT32)nb) | ((UINT32)ng << 8) | ((UINT32)nr << 16);
        }
    }
    free(buf);
}

static float InterpShadowKnots(const float* xs, const float* ys, int n, float x) {
    if (x <= xs[0]) return ys[0];
    if (x >= xs[n - 1]) return ys[n - 1];
    for (int i = 1; i < n; i++) {
        if (x <= xs[i]) {
            float t = (x - xs[i - 1]) / (xs[i] - xs[i - 1]);
            return ys[i - 1] + (ys[i] - ys[i - 1]) * t;
        }
    }
    return ys[n - 1];
}

// Empirical 2D DWM shadow model measured from real Windows 11 windows on a
// uniform background relative to DWMWA_EXTENDED_FRAME_BOUNDS.
//
// Key measured properties:
//  - fixed vertical falloff: top ~25% over ~35 px, bottom ~59% over ~88 px;
//  - side falloff ~35% near mid-height over ~42 px, strengthening toward the
//    bottom and weakening near the top;
//  - horizontal modulation inside the window width scales with window width,
//    is weakest at the side edges (~60% bottom, ~52% top), and reaches full
//    strength at the center; bottom shadow does NOT extend as a dark uniform
//    rectangle through the corners;
//  - top/bottom corners fade smoothly in both axes (rounded-corner shadow).
// These tables are built once per sprite size/DPI and sampled per pixel.
static void BuildShadowProfiles(UINT dpi) {
    static UINT lastDpi = 0;
    if (lastDpi == dpi) return;
    lastDpi = dpi;
    double s = (double)dpi / 96.0;
    if (s < 1.0) s = 1.0;
    if (s > 3.5) s = 3.5;
    g_shadowDpiScale = (float)s;
    int sd = (int)ceil(58.0 * s);
    int td = (int)ceil(36.0 * s);
    int bd = (int)ceil(90.0 * s);
    if (sd < 4) sd = 4;
    if (td < 4) td = 4;
    if (bd < 4) bd = 4;
    if (sd > 395) sd = 395;
    if (td > 395) td = 395;
    if (bd > 395) bd = 395;
    g_shadowSideDist = sd;
    g_shadowTopDist = td;
    g_shadowBottomDist = bd;

    // Horizontal modulation inside the width, as a function of
    // u = distance-from-nearest-side / half-width (0 = side, 1 = center).
    static const float kHinBotX[] = {0.0f, 0.05f, 0.10f, 0.15f, 0.22f, 0.30f, 0.40f, 0.50f, 0.65f, 0.80f, 1.0f};
    static const float kHinBotY[] = {0.800f, 0.835f, 0.855f, 0.865f, 0.885f, 0.908f, 0.930f, 0.950f, 0.975f, 0.990f, 1.0f};
    static const float kHinTopX[] = {0.0f, 0.05f, 0.10f, 0.15f, 0.22f, 0.34f, 0.45f, 0.57f, 0.68f, 0.80f, 1.0f};
    static const float kHinTopY[] = {0.790f, 0.800f, 0.815f, 0.840f, 0.860f, 0.920f, 0.937f, 0.955f, 0.970f, 0.985f, 1.0f};
    static const float kSideWX[] = {0.0f, 0.01f, 0.02f, 0.04f, 0.10f, 0.15f, 0.28f, 0.435f, 0.60f, 0.75f, 0.95f, 0.985f, 1.0f};
    static const float kSideWY[] = {0.34f, 0.50f, 0.60f, 0.66f, 0.71f, 0.76f, 0.89f, 1.000f, 1.08f, 1.125f, 1.125f, 1.090f, 0.97f};
    // Outside left/right horizontal falloff, normalized to center strength.
    static const float kOutBotX[] = {0.0f, 1.0f, 2.0f, 4.0f, 8.0f, 12.0f, 16.0f, 24.0f, 32.0f, 40.0f, 48.0f, 54.0f, 58.0f};
    static const float kOutBotY[] = {0.598f, 0.565f, 0.545f, 0.495f, 0.400f, 0.315f, 0.240f, 0.122f, 0.055f, 0.018f, 0.004f, 0.0f, 0.0f};
    static const float kOutTopX[] = {0.0f, 1.0f, 2.0f, 4.0f, 8.0f, 12.0f, 16.0f, 24.0f, 32.0f, 36.0f};
    static const float kOutTopY[] = {0.516f, 0.470f, 0.438f, 0.375f, 0.283f, 0.187f, 0.139f, 0.048f, 0.0f, 0.0f};
    for (int i = 0; i <= 128; i++) {
        float v = (float)i / 128.0f;
        g_shadowHInBot[i] = InterpShadowKnots(kHinBotX, kHinBotY, 11, v);
        g_shadowHInTop[i] = InterpShadowKnots(kHinTopX, kHinTopY, 11, v);
        g_shadowSideW[i] = InterpShadowKnots(kSideWX, kSideWY, 13, v);
    }
    // Center-edge vertical profiles measured from real Windows 11 DWM:
    // top ~25% -> 0 over ~35 px; bottom ~59% -> 0 over ~88 px; side mid-height
    // ~35% -> 0 over ~42 px. Linear interpolation between measured points.
    static const float kTopPX[] = {0, 1, 2, 4, 8, 12, 16, 20, 24, 28, 32, 35, 36};
    static const float kTopPY[] = {0.267f, 0.251f, 0.235f, 0.204f, 0.149f, 0.098f, 0.059f, 0.035f, 0.020f, 0.008f, 0.004f, 0.0f, 0.0f};
    static const float kBotPX[] = {0, 1, 2, 4, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 90};
    static const float kBotPY[] = {0.596f, 0.592f, 0.584f, 0.565f, 0.525f, 0.424f, 0.333f, 0.247f, 0.165f, 0.106f, 0.059f, 0.027f, 0.012f, 0.004f, 0.0f, 0.0f};
    static const float kSidePX[] = {0, 1, 2, 3, 4, 5, 6, 8, 10, 12, 14, 16, 20, 24, 28, 32, 40, 42};
    static const float kSidePY[] = {0.365f, 0.349f, 0.333f, 0.314f, 0.302f, 0.282f, 0.263f, 0.231f, 0.204f, 0.173f, 0.149f, 0.122f, 0.086f, 0.055f, 0.035f, 0.020f, 0.004f, 0.0f};
    for (int d = 0; d < 400; d++) {
        float dd = (float)((double)d / s); // distance in 96-DPI pixels
        g_shadowTopProf[d] = InterpShadowKnots(kTopPX, kTopPY, 13, dd);
        g_shadowBottomProf[d] = InterpShadowKnots(kBotPX, kBotPY, 16, dd);
        g_shadowSideProf[d] = InterpShadowKnots(kSidePX, kSidePY, 18, dd);
        g_shadowHOutBot[d] = InterpShadowKnots(kOutBotX, kOutBotY, 13, dd);
        g_shadowHOutTop[d] = InterpShadowKnots(kOutTopX, kOutTopY, 10, dd);
    }
}

// Per-size cache of real captured sprites within the current drag session.
// When a hidden window crosses monitors repeatedly, the cache lets it switch
// back to the exact previously captured sprite for that DPI instead of
// repeatedly resampling an already-resampled copy.
#define SPRITE_CACHE_SLOTS 4
struct SpriteCacheSlot { HWND hwnd; int w, h; UINT32* px; };
static SpriteCacheSlot g_spriteCache[SPRITE_CACHE_SLOTS];
static int g_spriteCacheNext;

static void ResetSpriteCache() {
    for (int i = 0; i < SPRITE_CACHE_SLOTS; i++) {
        free(g_spriteCache[i].px);
        g_spriteCache[i].px = nullptr;
        g_spriteCache[i].hwnd = nullptr;
        g_spriteCache[i].w = g_spriteCache[i].h = 0;
    }
    g_spriteCacheNext = 0;
}

static void UpdateSpriteCache(HWND hwnd) {
    if (!g_sprite || g_spriteW < 2 || g_spriteH < 2) return;
    int slot = -1;
    for (int i = 0; i < SPRITE_CACHE_SLOTS; i++) {
        if (g_spriteCache[i].px && g_spriteCache[i].hwnd == hwnd &&
            g_spriteCache[i].w == g_spriteW && g_spriteCache[i].h == g_spriteH) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        slot = g_spriteCacheNext;
        g_spriteCacheNext = (g_spriteCacheNext + 1) % SPRITE_CACHE_SLOTS;
        free(g_spriteCache[slot].px);
        g_spriteCache[slot].px = nullptr;
        g_spriteCache[slot].px = (UINT32*)malloc((size_t)g_spriteW * (size_t)g_spriteH * 4);
        if (!g_spriteCache[slot].px) { g_spriteCache[slot].hwnd = nullptr; g_spriteCache[slot].w = g_spriteCache[slot].h = 0; return; }
        g_spriteCache[slot].hwnd = hwnd;
        g_spriteCache[slot].w = g_spriteW;
        g_spriteCache[slot].h = g_spriteH;
    }
    memcpy(g_spriteCache[slot].px, g_sprite, (size_t)g_spriteW * (size_t)g_spriteH * 4);
}

static bool GetWindowExtBounds(HWND hwnd, const RECT& wr, RECT* out) {
    RECT de;
    RECT ext = wr;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS_, &de, sizeof(de))) &&
        de.right > de.left && de.bottom > de.top) {
        RECT inter;
        if (IntersectRect(&inter, &wr, &de)) ext = inter;
    }
    if (ext.right <= ext.left || ext.bottom <= ext.top) return false;
    *out = ext;
    return true;
}

static void RebuildSpriteRowOpaque() {
    free(g_spriteRowOpaque);
    g_spriteRowOpaque = nullptr;
    if (!g_sprite || g_spriteW <= 0 || g_spriteH <= 0) return;
    g_spriteRowOpaque = (unsigned char*)malloc((size_t)g_spriteH);
    if (!g_spriteRowOpaque) return;
    if (g_spriteContentAlpha) {
        // Transparent content can have blurred alpha in rows that are opaque
        // in the crisp sprite; disable the fully-opaque row fast paths for
        // every derivative sprite/head/trail blend.
        memset(g_spriteRowOpaque, 0, (size_t)g_spriteH);
        return;
    }
    const __m128i ff = _mm_set1_epi32(0xFF);
    for (int y = 0; y < g_spriteH; y++) {
        const UINT32* row = g_sprite + (size_t)y * g_spriteW;
        unsigned char opaque = 1;
        int x = 0;
        for (; x + 4 <= g_spriteW; x += 4) {
            __m128i v = _mm_loadu_si128((const __m128i*)(row + x));
            __m128i a = _mm_srli_epi32(v, 24);
            __m128i eq = _mm_cmpeq_epi32(a, ff);
            if (_mm_movemask_epi8(eq) != 0xFFFF) { opaque = 0; break; }
        }
        if (opaque) {
            for (; x < g_spriteW; x++) {
                if ((row[x] >> 24) != 255) { opaque = 0; break; }
            }
        }
        g_spriteRowOpaque[y] = opaque;
    }
}

// Computes DPI/theme/corner metadata for a sprite of ew x eh and publishes the
// geometry + offsets used by capture and rendering.
static int ComputeSpriteStyle(HWND hwnd, int ew, int eh, const RECT& wr, const RECT& ext) {
    DWORD pref = 0;
    int radius = 0;
    UINT dpi = 96, dy = 96;
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (FAILED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpi, &dy)) || !dpi) dpi = 96;
    g_spriteDpiScale = (float)dpi / 96.0f;
    if (g_spriteDpiScale < 0.5f) g_spriteDpiScale = 0.5f;
    if (g_spriteDpiScale > 5.0f) g_spriteDpiScale = 5.0f;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE_, &pref, sizeof(pref))) &&
        pref != DWMWCP_DONOTROUND_) {
        radius = (int)(8.0 * dpi / 96.0 + 0.5);
        if (radius < 5) radius = 5;
        if (radius > 14) radius = 14;
    }
    g_spriteCornerRadius = (float)radius;
    BuildShadowProfiles(dpi);
    {
        // Match the real DWM shadow strength for this window's theme. Windows
        // 11 uses the full measured profile for dark-mode windows and roughly
        // half strength for light-mode windows.
        int darkMode = 0;
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE_,
                                         &darkMode, sizeof(darkMode)))) {
            DwmGetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE_OLD_,
                                  &darkMode, sizeof(darkMode));
        }
        if (darkMode) {
            g_shadowTopScale = 1.0f;
            g_shadowBottomScale = 1.0f;
            g_shadowSideScale = 1.0f;
        } else {
            g_shadowTopScale = 0.42f;
            g_shadowBottomScale = 0.50f;
            g_shadowSideScale = 0.46f;
        }
    }
    g_spriteW = ew;
    g_spriteH = eh;
    g_spriteOffX = ext.left - wr.left;
    g_spriteOffY = ext.top - wr.top;
    g_captureWrW = wr.right - wr.left;
    g_captureWrH = wr.bottom - wr.top;
    return radius;
}

// Finish a raw window capture (premultiplied BGRA, ext-sized) into the active
// sprite: match rounded corners, strip the window border, clean ClearType
// fringes and publish the sprite + its screen offset.
static bool InstallSprite(UINT32* out, int ew, int eh, HWND hwnd, const RECT& wr,
                          const RECT& ext, LONGLONG captureTime, bool fast = false) {
#ifdef WAT_DIAG
    double diagInst0 = QpcMs();
    double diagInstP = 0, diagInstStrip = 0, diagInstRow = 0;
#endif
    int radius = ComputeSpriteStyle(hwnd, ew, eh, wr, ext);
    bool contentAlpha = RawHasContentAlpha(out, ew, eh, radius);
    if (!g_inResize && !fast && !contentAlpha) CleanSubpixelFringes(out, ew, eh);
#ifdef WAT_DIAG
    diagInstP = QpcMs();
#endif
    int border = radius > 0 ? ((radius + 1) / 3 + 2) : 3;
    if (border < 3) border = 3;
    StripWindowBorder(out, ew, eh, border);
    if (radius >= 2) ApplyRoundedCorners(out, ew, eh, radius);
#ifdef WAT_DIAG
    diagInstStrip = QpcMs();
#endif

    free(g_sprite);
    g_sprite = out;
    g_spriteContentAlpha = contentAlpha;
    g_spriteHwnd = hwnd;
    g_crispValid = false;
    g_spriteVersion++;
    g_spriteCaptureTime = captureTime;
    UpdateSpriteCache(hwnd);
#ifdef WAT_DIAG
    DIAG("sprite_install,hwnd=%p,ew=%d,eh=%d,wr=%dx%d,ext=%dx%d,dpiScale=%.3f,corner=%d,off=%d,%d,fast=%d,t=%.3f",
         hwnd, ew, eh, wr.right - wr.left, wr.bottom - wr.top, ext.right - ext.left, ext.bottom - ext.top,
         (double)g_spriteDpiScale, radius, g_spriteOffX, g_spriteOffY, fast ? 1 : 0, QpcMs());
#endif
    RebuildSpriteRowOpaque();
    BuildHeadShadowCache();
#ifdef WAT_DIAG
    double diagInstEnd = QpcMs();
    DIAG("install_sprite_diag,total=%.3f,build=%.3f,strip=%.3f,row=%.3f,fast=%d,ew=%d,eh=%d,t=%.3f",
         diagInstEnd - diagInst0, diagInstP - diagInst0, diagInstStrip - diagInstP,
         diagInstEnd - diagInstStrip, fast ? 1 : 0, ew, eh, diagInstEnd);
#endif
    return true;
}

// Rescales the current sprite to a new physical frame size immediately when a
// window crosses a DPI boundary during a drag. Prefers an exact cached sprite
// previously captured at the target size.
static bool RescaleSpriteForWindow(HWND hwnd, const RECT& wr) {
    if (!g_sprite || g_spriteW < 4 || g_spriteH < 4) return false;
    RECT ext;
    if (!GetWindowExtBounds(hwnd, wr, &ext)) return false;
    int nw = ext.right - ext.left, nh = ext.bottom - ext.top;
    int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
    if (nw < 4 || nh < 4 || (size_t)nw * (size_t)nh > MAX_SPRITE_PIXELS) return false;
    if (nw == g_spriteW && nh == g_spriteH && ww == g_captureWrW && wh == g_captureWrH &&
        ext.left - wr.left == g_spriteOffX && ext.top - wr.top == g_spriteOffY) {
        return true;
    }
#ifdef WAT_DIAG
    double diagSc0 = QpcMs();
#endif
    UINT32* out = nullptr;
    bool cached = false;
    for (int i = 0; i < SPRITE_CACHE_SLOTS; i++) {
        if (g_spriteCache[i].px && g_spriteCache[i].hwnd == hwnd &&
            g_spriteCache[i].w == nw && g_spriteCache[i].h == nh) {
            out = (UINT32*)malloc((size_t)nw * (size_t)nh * 4);
            if (out) {
                memcpy(out, g_spriteCache[i].px, (size_t)nw * (size_t)nh * 4);
                cached = true;
            }
            break;
        }
    }
    if (!out) {
        out = (UINT32*)malloc((size_t)nw * (size_t)nh * 4);
        if (!out) return false;
        int ow = g_spriteW, oh = g_spriteH;
        for (int y = 0; y < nh; y++) {
            double sy = ((double)y + 0.5) * (double)oh / (double)nh - 0.5;
            if (sy < 0.0) sy = 0.0;
            if (sy > (double)(oh - 1)) sy = (double)(oh - 1);
            int y0 = (int)sy;
            int y1 = y0 + 1 < oh ? y0 + 1 : y0;
            double fy = sy - (double)y0;
            for (int x = 0; x < nw; x++) {
                double sx = ((double)x + 0.5) * (double)ow / (double)nw - 0.5;
                if (sx < 0.0) sx = 0.0;
                if (sx > (double)(ow - 1)) sx = (double)(ow - 1);
                int x0 = (int)sx;
                int x1 = x0 + 1 < ow ? x0 + 1 : x0;
                double fx = sx - (double)x0;
                UINT32 p00 = g_sprite[(size_t)y0 * ow + x0];
                UINT32 p10 = g_sprite[(size_t)y0 * ow + x1];
                UINT32 p01 = g_sprite[(size_t)y1 * ow + x0];
                UINT32 p11 = g_sprite[(size_t)y1 * ow + x1];
                UINT32 res = 0;
                for (int shift = 0; shift < 32; shift += 8) {
                    double v00 = (double)((p00 >> shift) & 255u);
                    double v10 = (double)((p10 >> shift) & 255u);
                    double v01 = (double)((p01 >> shift) & 255u);
                    double v11 = (double)((p11 >> shift) & 255u);
                    double top = v00 + (v10 - v00) * fx;
                    double bot = v01 + (v11 - v01) * fx;
                    double v = top + (bot - top) * fy;
                    int iv = (int)lround(v);
                    if (iv < 0) iv = 0;
                    if (iv > 255) iv = 255;
                    res |= (UINT32)iv << shift;
                }
                out[(size_t)y * nw + x] = res;
            }
        }
    }
    free(g_sprite);
    g_sprite = out;
    ComputeSpriteStyle(hwnd, nw, nh, wr, ext);
    g_spriteContentAlpha = RawHasContentAlpha(out, nw, nh, (int)g_spriteCornerRadius);
    g_spriteHwnd = hwnd;
    g_crispValid = false;
    g_spriteVersion++;
    g_spriteCaptureTime = Now();
    UpdateSpriteCache(hwnd);
    RebuildSpriteRowOpaque();
    BuildHeadShadowCache();
#ifdef WAT_DIAG
    DIAG("sprite_rescale,ew=%d,eh=%d,wr=%dx%d,off=%d,%d,dpiScale=%.3f,cached=%d,t=%.3f,dur=%.3f",
         nw, nh, ww, wh, g_spriteOffX, g_spriteOffY, (double)g_spriteDpiScale,
         cached ? 1 : 0, QpcMs(), QpcMs() - diagSc0);
#endif
    return true;
}

static bool GetWindowRectInWindowDpi(HWND hwnd, RECT* out);
static bool IsDpiVirtualizedWindow(HWND hwnd);
static bool ScalePrintWindowToPhysical(UINT32* bits, int ww, int wh, HWND hwnd);

// Captures the visible window frame into a premultiplied BGRA buffer and
// returns its visible screen rect (DWM extended frame bounds).
static bool CaptureWindowRects(HWND hwnd, const RECT& wr, RECT ext, bool onlyPrint) {
    LONGLONG captureTime = Now();
    int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
    if (ww < 8 || wh < 8 || ww > 8192 || wh > 8192) return false;
    // Keep the full visible frame (including its outer border) so the crisp
    // copy covers the real border while the blur is active.
    int ew = ext.right - ext.left, eh = ext.bottom - ext.top;
    if (ew < 4 || eh < 4 || (size_t)ew * (size_t)eh > MAX_SPRITE_PIXELS) return false;

    HDC screenDc = GetDC(nullptr);
    HDC memDc = CreateCompatibleDC(screenDc);
    if (!memDc) {
        if (screenDc) ReleaseDC(nullptr, screenDc);
        return false;
    }
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), ww, -wh, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* rawBits = nullptr;
    HBITMAP dib = CreateDIBSection(memDc, &bi, DIB_RGB_COLORS, &rawBits, nullptr, 0);
    if (!dib || !rawBits) {
        DeleteDC(memDc);
        if (screenDc) ReleaseDC(nullptr, screenDc);
        return false;
    }
    HGDIOBJ oldBmp = SelectObject(memDc, dib);
    UINT32* bits = (UINT32*)rawBits;

    bool crispOverlay = g_crisp && g_crispShown.load(std::memory_order_acquire);
    bool ok = false;
    bool usedScreen = false;
    bool layered = (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYERED) != 0;
#ifdef WAT_DIAG
    double diagCap0 = QpcMs();
    double diagCapBlt = 0, diagCapPrint = 0, diagCapCheck = 0;
    bool diagUsedPrint = true;
#endif
    // Capture the window's own content first. Screen BitBlt is a flattened
    // desktop grab and bakes whatever is behind transparent windows into the
    // sprite, so it is never used for layered/backdrop windows. PW_RENDERFULLCONTENT
    // returns the window content itself (including DWM/DirectComposition content)
    // for solid windows and preserves constant alpha/color-key metadata via
    // ApplyLayeredTransparency below.
#ifdef WAT_DIAG
    double diagCapP0 = QpcMs();
#endif
    memset(bits, 0, (size_t)ww * wh * 4);
    ok = PrintWindow(hwnd, memDc, 2) != FALSE;
    if (ok) ok = ScalePrintWindowToPhysical(bits, ww, wh, hwnd);
    // For per-pixel layered windows an all-zero alpha from PrintWindow means
    // the capture has no real content; leave it zero so ImageHasContent rejects
    // it and the WGC frame pump supplies the alpha-correct content.
    if (ok && !IsPerPixelLayered(hwnd)) EnsurePrintWindowAlpha(bits, ww, wh);
#ifdef WAT_DIAG
    diagCapPrint = QpcMs() - diagCapP0;
#endif
    if (ok && !ImageHasContent(bits, ww, wh)) ok = false;
    if (!ok && !onlyPrint && !crispOverlay && screenDc && !layered &&
        !WindowHasSystemBackdrop(hwnd) && WindowUnobscuredOnScreen(hwnd, ext)) {
        // Last-resort opaque-window path only. Never screen-grab a layered or
        // system-backdrop window: that would flatten the desktop behind it.
#ifdef WAT_DIAG
        double diagCap1 = QpcMs();
        diagUsedPrint = false;
#endif
        memset(bits, 0, (size_t)ww * wh * 4);
        ok = BitBlt(memDc, 0, 0, ww, wh, screenDc, wr.left, wr.top, SRCCOPY) != FALSE;
#ifdef WAT_DIAG
        diagCapBlt = QpcMs() - diagCap1;
        diagCapCheck = QpcMs() - diagCap1;
#endif
        if (ok && !ImageHasContent(bits, ww, wh)) ok = false;
        usedScreen = ok;
    }
    if (screenDc) ReleaseDC(nullptr, screenDc);
#ifdef WAT_DIAG
    double diagCapCopy0 = QpcMs();
#endif

    if (!ok) {
        SelectObject(memDc, oldBmp);
        DeleteObject(dib);
        DeleteDC(memDc);
        return false;
    }
    int ox0 = ext.left - wr.left, oy0 = ext.top - wr.top;
    if (ox0 < 0 || oy0 < 0 || ox0 + ew > ww || oy0 + eh > wh) {
        SelectObject(memDc, oldBmp);
        DeleteObject(dib);
        DeleteDC(memDc);
        return false;
    }

    UINT32* out = (UINT32*)malloc((size_t)ew * eh * 4);
    if (!out) {
        SelectObject(memDc, oldBmp);
        DeleteObject(dib);
        DeleteDC(memDc);
        return false;
    }
    int ox = ext.left - wr.left, oy = ext.top - wr.top;
    for (int y = 0; y < eh; y++) {
        const UINT32* srcRow = bits + (size_t)(oy + y) * ww + ox;
        UINT32* dstRow = out + (size_t)y * ew;
        if (usedScreen) {
            for (int x = 0; x < ew; x++) dstRow[x] = srcRow[x] | 0xFF000000u;
        } else {
            // Preserve premultiplied alpha from content/WGC captures; obtain a
            // fresh content capture with per-pixel alpha via the WGC frame pump
            // when the window uses UpdateLayeredWindow transparency.
            for (int x = 0; x < ew; x++) dstRow[x] = srcRow[x];
        }
    }
    if (!usedScreen) ApplyLayeredTransparency(out, ew, eh, hwnd);

    SelectObject(memDc, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDc);
#ifdef WAT_DIAG
    double diagCapCopy1 = QpcMs();
#endif
    bool diagInst = InstallSprite(out, ew, eh, hwnd, wr, ext, captureTime);
#ifdef WAT_DIAG
    double diagCapEnd = QpcMs();
    DIAG("capture_rects_diag,total=%.3f,blt=%.3f,check=%.3f,print=%.3f,usedPrint=%d,copy=%.3f,install=%.3f,ok=%d,t=%.3f",
         diagCapEnd - diagCap0, diagCapBlt, diagCapCheck, diagCapPrint, diagUsedPrint ? 1 : 0,
         diagCapCopy1 - diagCapCopy0, diagCapEnd - diagCapCopy1, diagInst ? 1 : 0, diagCapEnd);
#endif
    return diagInst;
}

// Read a window rect in the window's own DPI awareness context. For a
// DPI-unaware window on a scaled monitor this returns the logical (96-DPI)
// rect, while GetWindowRect in our per-monitor-aware thread returns the
// physical rect.
static bool GetWindowRectInWindowDpi(HWND hwnd, RECT* out) {
    DPI_AWARENESS_CONTEXT ctx = GetWindowDpiAwarenessContext(hwnd);
    if (!ctx) return false;
    DPI_AWARENESS_CONTEXT old = SetThreadDpiAwarenessContext(ctx);
    BOOL ok = GetWindowRect(hwnd, out);
    if (old) SetThreadDpiAwarenessContext(old);
    return ok != FALSE;
}

// True when Windows bitmap-scales this window's own rendering (DPI-unaware,
// or system-aware on a monitor whose DPI differs from the system DPI).
// PrintWindow renders such windows at their logical size in the top-left of
// a physical-size bitmap, which makes the captured sprite look smaller than
// the real window. Prefer WGC for these windows: it captures the composited
// physical pixels that are actually on screen.
static bool IsDpiVirtualizedWindow(HWND hwnd) {
    RECT wr, lwr;
    if (!GetWindowRect(hwnd, &wr)) return false;
    if (!GetWindowRectInWindowDpi(hwnd, &lwr)) return false;
    return (wr.right - wr.left) != (lwr.right - lwr.left) ||
           (wr.bottom - wr.top) != (lwr.bottom - lwr.top);
}

// PrintWindow fallback for a DPI-virtualized window: the logical-size image
// sits in the top-left of the physical-size bitmap. Stretch it to the full
// physical window size so the sprite matches what DWM shows on screen.
static bool ScalePrintWindowToPhysical(UINT32* bits, int ww, int wh, HWND hwnd) {
    RECT lwr;
    if (!GetWindowRectInWindowDpi(hwnd, &lwr)) return true;
    int lw = lwr.right - lwr.left, lh = lwr.bottom - lwr.top;
    if (lw < 2 || lh < 2 || (lw == ww && lh == wh)) return true;
    if (lw > ww || lh > wh) return true;
    UINT32* tmp = (UINT32*)malloc((size_t)ww * (size_t)wh * 4);
    if (!tmp) return false;
    for (int y = 0; y < wh; y++) {
        double sy = ((double)y + 0.5) * (double)lh / (double)wh - 0.5;
        if (sy < 0.0) sy = 0.0;
        if (sy > (double)(lh - 1)) sy = (double)(lh - 1);
        int y0 = (int)sy;
        int y1 = y0 + 1 < lh ? y0 + 1 : y0;
        double fy = sy - (double)y0;
        for (int x = 0; x < ww; x++) {
            double sx = ((double)x + 0.5) * (double)lw / (double)ww - 0.5;
            if (sx < 0.0) sx = 0.0;
            if (sx > (double)(lw - 1)) sx = (double)(lw - 1);
            int x0 = (int)sx;
            int x1 = x0 + 1 < lw ? x0 + 1 : x0;
            double fx = sx - (double)x0;
            UINT32 p00 = bits[(size_t)y0 * ww + x0];
            UINT32 p10 = bits[(size_t)y0 * ww + x1];
            UINT32 p01 = bits[(size_t)y1 * ww + x0];
            UINT32 p11 = bits[(size_t)y1 * ww + x1];
            UINT32 out = 0;
            for (int shift = 0; shift < 32; shift += 8) {
                double v00 = (double)((p00 >> shift) & 255u);
                double v10 = (double)((p10 >> shift) & 255u);
                double v01 = (double)((p01 >> shift) & 255u);
                double v11 = (double)((p11 >> shift) & 255u);
                double top = v00 + (v10 - v00) * fx;
                double bot = v01 + (v11 - v01) * fx;
                double v = top + (bot - top) * fy;
                int iv = (int)lround(v);
                if (iv < 0) iv = 0;
                if (iv > 255) iv = 255;
                out |= (UINT32)iv << shift;
            }
            tmp[(size_t)y * ww + x] = out;
        }
    }
    memcpy(bits, tmp, (size_t)ww * (size_t)wh * 4);
    free(tmp);
    return true;
}

static bool CaptureWindowEx(HWND hwnd, bool onlyPrint) {
    RECT wr;
    if (!GetWindowRect(hwnd, &wr)) return false;
    RECT ext = wr;
    RECT de;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS_, &de, sizeof(de))) &&
        de.right > de.left && de.bottom > de.top) {
        RECT inter;
        if (IntersectRect(&inter, &wr, &de)) ext = inter;
    }
    // Always prefer the screen composite / PrintWindow capture. For the
    // foreground window being dragged this captures the real composited pixels
    // without touching DWM's window-capture pipeline. WGC is only a one-shot
    // fallback when those paths fail, and its session is closed immediately.
    if (CaptureWindowRects(hwnd, wr, ext, onlyPrint)) return true;
    // No WGC fallback: screen composite / PrintWindow only, so DWM's window
    // capture pipeline is never invoked during a drag or monitor crossing.
    return false;
}

static bool CaptureWindow(HWND hwnd) {
    return CaptureWindowEx(hwnd, false);
}

// Install the newest WGC frame published for hwnd as the active sprite. WGC
// frames are the window's own presented content (premultiplied BGRA with real
// alpha for transparent windows), never a flattened screen grab. Non-forced
// updates are throttled slightly while visible; callers force a consume at
// drag start and when blur is about to take over (hideWhenFast).
static bool TryInstallLatestWgcFrame(HWND hwnd, bool fast, bool force) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    if (!WgcPumpActiveHwnd(hwnd)) return false;
    double nowMs = QpcMs();
    double spriteArea = (g_spriteW > 0 && g_spriteH > 0)
                            ? (double)g_spriteW * (double)g_spriteH : 600000.0;
    double minInterval = 28.0 + spriteArea * 6.0e-6;
    if (!force && g_lastWgcInstallMs > 0.0 &&
        nowMs - g_lastWgcInstallMs < minInterval) {
        return false;
    }
    UINT32* raw = nullptr;
    int fw = 0, fh = 0, seq = 0;
    LONGLONG frameTime = 0;
    if (!WgcCopyLatestRaw(hwnd, &raw, &fw, &fh, &frameTime, &seq)) return false;
    RECT wr, ext;
    if (!GetWindowRect(hwnd, &wr) || !GetWindowExtBounds(hwnd, wr, &ext)) {
        free(raw);
        return false;
    }
    int ew = ext.right - ext.left, eh = ext.bottom - ext.top;
    if (ew < 4 || eh < 4 || (size_t)ew * (size_t)eh > MAX_SPRITE_PIXELS) {
        free(raw);
        return false;
    }
    UINT32* out = raw;
    if (fw != ew || fh != eh) {
        out = (UINT32*)malloc((size_t)ew * (size_t)eh * 4);
        if (!out) { free(raw); return false; }
        for (int y = 0; y < eh; y++) {
            int sy = (int)((LONGLONG)y * fh / eh);
            const UINT32* srow = raw + (size_t)sy * fw;
            UINT32* drow = out + (size_t)y * ew;
            for (int x = 0; x < ew; x++) {
                int sx = (int)((LONGLONG)x * fw / ew);
                drow[x] = srow[sx];
            }
        }
        free(raw);
    }
    ApplyLayeredTransparency(out, ew, eh, hwnd);
    if (!ImageHasContent(out, ew, eh)) {
        free(out);
        return false;
    }
    bool ok = InstallSprite(out, ew, eh, hwnd, wr, ext, frameTime > 0 ? frameTime : Now(), fast);
    if (ok) {
        g_wgcLastGoodHwnd = hwnd;
        g_lastWgcInstallMs = QpcMs();
#ifdef WAT_DIAG
        DIAG("wgc_install,hwnd=%p,ew=%d,eh=%d,fw=%d,fh=%d,seq=%d,alpha=%d,fast=%d,t=%.3f",
             hwnd, ew, eh, fw, fh, seq, g_spriteContentAlpha ? 1 : 0, fast ? 1 : 0, QpcMs());
#endif
    }
    return ok;
}

static double g_lastLiveRefresh = -1000.0;
static double g_liveRefreshBackoff = 1.0;
static double g_liveUnchangedBackoff = 1.0;
// Asynchronous live sprite capture: the GDI screen BitBlt/PrintWindow capture
// is expensive under GPU load (10-20 ms) and must never block the paced render
// thread. A dedicated worker captures raw pixels and detects unchanged frames;
// the render thread only consumes a ready changed frame inside pacing slack.
static SRWLOCK g_liveLock = SRWLOCK_INIT;
static CONDITION_VARIABLE g_liveCv = CONDITION_VARIABLE_INIT;
static HANDLE g_liveThread;
static std::atomic<bool> g_liveExit{false};
static bool g_liveReqPending;
static HWND g_liveReqHwnd;
static unsigned long long g_liveReqSerial;
static bool g_liveResultReady;
static bool g_liveResultOk;
static bool g_liveResultChanged;
static UINT32* g_liveResultPixels;
static HWND g_liveResultHwnd;
static RECT g_liveResultWr;
static RECT g_liveResultExt;
static int g_liveResultEw, g_liveResultEh;
static LONGLONG g_liveResultTime;
static unsigned long long g_liveResultSerial;
static void PerformLiveRefresh(double deadline);

// Cheap live refresh of the crisp/trail source image. Classic GDI windows are
// read straight from their own window DC (does not block their UI thread and
// does not include our overlay). DirectComposition/GPU windows use the live
// Windows Graphics Capture frame stream instead.
static bool CaptureLiveSprite(HWND hwnd) {
    if (!hwnd || !g_sprite) return false;
    RECT wr;
    if (!GetWindowRect(hwnd, &wr)) return false;
    int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
    if (ww != g_captureWrW || wh != g_captureWrH) return false;
    RECT ext = wr;
    RECT de;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS_, &de, sizeof(de))) &&
        de.right > de.left && de.bottom > de.top) {
        RECT inter;
        if (IntersectRect(&inter, &wr, &de)) ext = inter;
    }
    int ew = ext.right - ext.left, eh = ext.bottom - ext.top;
    if (ew != g_spriteW || eh != g_spriteH) return false;
    {
        int ox0 = ext.left - wr.left, oy0 = ext.top - wr.top;
        if (ox0 < 0 || oy0 < 0 || ox0 + ew > ww || oy0 + eh > wh) return false;
    }

    UINT32* out = nullptr;
    LONGLONG frameTime = Now();
    // Live refresh never opens a WGC session. Read the composited desktop
    // region instead; if the window is obscured/offscreen, skip this refresh
    // (the last good sprite stays in use) rather than starting DWM capture.

    // Live refresh must use the composited desktop content. GetWindowDC only
    // exposes the legacy GDI redirection surface for DWM/DirectComposition
    // windows (Windows 11 Task Manager, File Explorer, WinUI apps); it can
    // return a black client with just the icon/border. That partial image can
    // pass the weak nonblack check and then replace a good sprite, causing the
    // hidden replacement/trail to turn black or lose its top bar/files. Use
    // the unobscured screen composite first, then PW_RENDERFULLCONTENT when
    // another window overlaps; skip refresh rather than installing partial data.
    bool unobscured = WindowUnobscuredOnScreen(hwnd, ext);
    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return false;
    HDC memDc = CreateCompatibleDC(screenDc);
    if (!memDc) { ReleaseDC(nullptr, screenDc); return false; }
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), ww, -wh, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* rawBits = nullptr;
    HBITMAP dib = CreateDIBSection(memDc, &bi, DIB_RGB_COLORS, &rawBits, nullptr, 0);
    if (!dib || !rawBits) {
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);
        return false;
    }
    HGDIOBJ oldBmp = SelectObject(memDc, dib);
    UINT32* bits = (UINT32*)rawBits;
    bool ok = false;
#ifdef WAT_DIAG
    const char* diagMethod = "none";
#endif
    if (unobscured) {
        ok = BitBlt(memDc, 0, 0, ww, wh, screenDc, wr.left, wr.top, SRCCOPY) != FALSE;
        if (ok && !ImageHasContent(bits, ww, wh)) {
#ifdef WAT_DIAG
            DIAG("image_rejected,phase=gdi_live_screen,w=%d,h=%d,t=%.3f", ww, wh, QpcMs());
#endif
            ok = false;
        }
#ifdef WAT_DIAG
        if (ok) diagMethod = "screen";
#endif
    }
    if (!ok) {
        memset(bits, 0, (size_t)ww * (size_t)wh * 4);
        ok = PrintWindow(hwnd, memDc, 2) != FALSE;
        if (ok) ok = ScalePrintWindowToPhysical(bits, ww, wh, hwnd);
        if (ok && !ImageHasContent(bits, ww, wh)) {
#ifdef WAT_DIAG
            DIAG("image_rejected,phase=gdi_live_print,w=%d,h=%d,t=%.3f", ww, wh, QpcMs());
#endif
            ok = false;
        }
#ifdef WAT_DIAG
        if (ok) diagMethod = "print2";
#endif
    }
    ReleaseDC(nullptr, screenDc);
#ifdef WAT_DIAG
    DIAG("live_capture,method=%s,ok=%d,unobscured=%d,w=%d,h=%d,wall=%lld",
         diagMethod, ok ? 1 : 0, unobscured ? 1 : 0, ww, wh, WallMs());
#endif
    if (ok) {
        out = (UINT32*)malloc((size_t)ew * (size_t)eh * 4);
        if (out) {
            int ox = ext.left - wr.left, oy = ext.top - wr.top;
            for (int y = 0; y < eh; y++) {
                const UINT32* srcRow = bits + (size_t)(oy + y) * ww + ox;
                UINT32* dstRow = out + (size_t)y * ew;
                for (int x = 0; x < ew; x++) dstRow[x] = srcRow[x] | 0xFF000000u;
            }
        } else ok = false;
    }
    SelectObject(memDc, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDc);
    if (!ok) { free(out); return false; }
    return InstallSprite(out, ew, eh, hwnd, wr, ext, frameTime, true);
}

// Captures one raw window frame (window-rect sized, bottom-up? no: top-down
// 32bpp DIB converted to a malloc'd ww*wh buffer). Thread-safe with respect to
// the render thread: touches no render/sprite globals.
static bool CaptureLiveFrameRaw(HWND hwnd, RECT* outWr, RECT* outExt,
                                UINT32** outRaw, int* outWw, int* outWh,
                                LONGLONG* outTime) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    RECT wr;
    if (!GetWindowRect(hwnd, &wr)) return false;
    int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
    if (ww < 8 || wh < 8 || ww > 8192 || wh > 8192) return false;
    RECT ext;
    if (!GetWindowExtBounds(hwnd, wr, &ext)) return false;
    int ew = ext.right - ext.left, eh = ext.bottom - ext.top;
    if (ew < 4 || eh < 4 || (size_t)ew * (size_t)eh > MAX_SPRITE_PIXELS) return false;
    {
        int ox0 = ext.left - wr.left, oy0 = ext.top - wr.top;
        if (ox0 < 0 || oy0 < 0 || ox0 + ew > ww || oy0 + eh > wh) return false;
    }
    bool unobscured = WindowUnobscuredOnScreen(hwnd, ext);
    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return false;
    HDC memDc = CreateCompatibleDC(screenDc);
    if (!memDc) { ReleaseDC(nullptr, screenDc); return false; }
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), ww, -wh, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* rawBits = nullptr;
    HBITMAP dib = CreateDIBSection(memDc, &bi, DIB_RGB_COLORS, &rawBits, nullptr, 0);
    if (!dib || !rawBits) {
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);
        return false;
    }
    HGDIOBJ oldBmp = SelectObject(memDc, dib);
    UINT32* bits = (UINT32*)rawBits;
    bool ok = false;
    if (unobscured) {
        ok = BitBlt(memDc, 0, 0, ww, wh, screenDc, wr.left, wr.top, SRCCOPY) != FALSE;
        if (ok && !ImageHasContent(bits, ww, wh)) ok = false;
    }
#ifdef WAT_DIAG
    double diagRaw0 = QpcMs();
    bool diagPrinted = false;
#endif
    if (!ok) {
#ifdef WAT_DIAG
        diagPrinted = true;
#endif
        memset(bits, 0, (size_t)ww * (size_t)wh * 4);
        ok = PrintWindow(hwnd, memDc, 2) != FALSE;
        if (ok) ok = ScalePrintWindowToPhysical(bits, ww, wh, hwnd);
        if (ok && !ImageHasContent(bits, ww, wh)) ok = false;
    }
    ReleaseDC(nullptr, screenDc);
#ifdef WAT_DIAG
    DIAG("live_raw_diag,dur=%.3f,unobscured=%d,printed=%d,ok=%d,ww=%d,wh=%d,hwnd=%p,t=%.3f",
         QpcMs() - diagRaw0, unobscured ? 1 : 0, diagPrinted ? 1 : 0, ok ? 1 : 0, ww, wh, hwnd, QpcMs());
#endif
    UINT32* raw = nullptr;
    if (ok) {
        raw = (UINT32*)malloc((size_t)ww * (size_t)wh * 4);
        if (raw) {
            memcpy(raw, bits, (size_t)ww * (size_t)wh * 4);
            *outWr = wr;
            *outExt = ext;
            *outWw = ww;
            *outWh = wh;
            *outTime = Now();
        } else ok = false;
    }
    SelectObject(memDc, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDc);
    if (!ok) { free(raw); return false; }
    *outRaw = raw;
    return true;
}

static DWORD WINAPI LiveCaptureThread(void*) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    UINT32* lastRaw = nullptr;
    int lastWw = 0, lastWh = 0;
    HWND lastHwnd = nullptr;
    for (;;) {
        HWND hwnd = nullptr;
        unsigned long long serial = 0;
        AcquireSRWLockExclusive(&g_liveLock);
        while (!g_liveExit.load(std::memory_order_acquire) && !g_liveReqPending) {
            SleepConditionVariableSRW(&g_liveCv, &g_liveLock, INFINITE, 0);
        }
        if (g_liveExit.load(std::memory_order_acquire)) {
            ReleaseSRWLockExclusive(&g_liveLock);
            break;
        }
        hwnd = g_liveReqHwnd;
        serial = g_liveReqSerial;
        ReleaseSRWLockExclusive(&g_liveLock);

        RECT wr = {}, ext = {};
        UINT32* raw = nullptr;
        int ww = 0, wh = 0;
        LONGLONG capTime = 0;
        bool ok = CaptureLiveFrameRaw(hwnd, &wr, &ext, &raw, &ww, &wh, &capTime);
        bool changed = false;
        UINT32* out = nullptr;
        int ew = 0, eh = 0;
        if (ok && raw) {
            bool sameRaw = lastRaw && lastHwnd == hwnd && lastWw == ww && lastWh == wh &&
                           memcmp(lastRaw, raw, (size_t)ww * (size_t)wh * 4) == 0;
            if (sameRaw) {
                changed = false;
            } else {
                changed = true;
                if (!lastRaw || lastHwnd != hwnd || lastWw != ww || lastWh != wh) {
                    free(lastRaw);
                    lastRaw = (UINT32*)malloc((size_t)ww * (size_t)wh * 4);
                    if (lastRaw) { lastHwnd = hwnd; lastWw = ww; lastWh = wh; }
                }
                if (lastRaw) memcpy(lastRaw, raw, (size_t)ww * (size_t)wh * 4);
                ew = ext.right - ext.left;
                eh = ext.bottom - ext.top;
                out = (UINT32*)malloc((size_t)ew * (size_t)eh * 4);
                if (out) {
                    int ox = ext.left - wr.left, oy = ext.top - wr.top;
                    for (int y = 0; y < eh; y++) {
                        const UINT32* srcRow = raw + (size_t)(oy + y) * ww + ox;
                        UINT32* dstRow = out + (size_t)y * ew;
                        for (int x = 0; x < ew; x++) dstRow[x] = srcRow[x] | 0xFF000000u;
                    }
                } else {
                    changed = false;
                }
            }
            free(raw);
        }

        AcquireSRWLockExclusive(&g_liveLock);
        if (changed && out) {
            free(g_liveResultPixels);
            g_liveResultPixels = out;
            g_liveResultHwnd = hwnd;
            g_liveResultWr = wr;
            g_liveResultExt = ext;
            g_liveResultEw = ew;
            g_liveResultEh = eh;
            g_liveResultTime = capTime;
            g_liveResultSerial = serial;
            g_liveResultOk = true;
            g_liveResultChanged = true;
            g_liveResultReady = true;
        } else {
            free(out);
            g_liveResultHwnd = hwnd;
            g_liveResultSerial = serial;
            g_liveResultOk = ok;
            g_liveResultChanged = false;
            g_liveResultPixels = nullptr;
            g_liveResultReady = true;
        }
        g_liveReqPending = false;
        ReleaseSRWLockExclusive(&g_liveLock);
    }
    free(lastRaw);
    return 0;
}

static void StopLiveCaptureThread() {
    if (!g_liveThread) return;
    AcquireSRWLockExclusive(&g_liveLock);
    g_liveExit.store(true, std::memory_order_release);
    g_liveReqPending = false;
    WakeAllConditionVariable(&g_liveCv);
    ReleaseSRWLockExclusive(&g_liveLock);
    WaitForSingleObject(g_liveThread, 4000);
    CloseHandle(g_liveThread);
    g_liveThread = nullptr;
    AcquireSRWLockExclusive(&g_liveLock);
    free(g_liveResultPixels);
    g_liveResultPixels = nullptr;
    g_liveResultReady = false;
    g_liveReqPending = false;
    ReleaseSRWLockExclusive(&g_liveLock);
}

// Discards/consumes any finished async live capture. Installs a changed frame
// only when installOk is true (caller has enough pacing slack).
static bool ConsumeLiveCapture(bool installOk) {
    AcquireSRWLockExclusive(&g_liveLock);
    if (!g_liveResultReady) {
        ReleaseSRWLockExclusive(&g_liveLock);
        return false;
    }
    if (!installOk && g_liveResultOk && g_liveResultChanged && g_liveResultPixels &&
        g_activeSession && !g_realHidden && !g_fadingOut && g_activeHwnd == g_liveResultHwnd) {
        // Keep a changed frame pending until the next frame with enough slack
        // (only while it is still a valid, installable frame for this session).
        ReleaseSRWLockExclusive(&g_liveLock);
        return false;
    }
    bool ready = g_liveResultReady;
    bool ok = g_liveResultOk;
    bool changed = g_liveResultChanged;
    UINT32* pixels = g_liveResultPixels;
    HWND hwnd = g_liveResultHwnd;
    RECT wr = g_liveResultWr, ext = g_liveResultExt;
    int ew = g_liveResultEw, eh = g_liveResultEh;
    LONGLONG capTime = g_liveResultTime;
    unsigned long long serial = g_liveResultSerial;
    g_liveResultReady = false;
    g_liveResultPixels = nullptr;
    g_liveResultChanged = false;
    ReleaseSRWLockExclusive(&g_liveLock);
    if (!ready || !ok) {
        if (pixels) free(pixels);
        if (!ok && g_liveRefreshBackoff < 8.0) g_liveRefreshBackoff *= 1.5;
        return false;
    }
    bool valid = g_activeSession && !g_realHidden && !g_fadingOut && g_activeHwnd &&
                 hwnd == g_activeHwnd && g_sprite && ew == g_spriteW && eh == g_spriteH &&
                 (wr.right - wr.left) == g_captureWrW && (wr.bottom - wr.top) == g_captureWrH;
    if (!changed) {
        if (g_liveUnchangedBackoff < 3.0) g_liveUnchangedBackoff *= 1.35;
        g_liveRefreshBackoff = 1.0;
        return false;
    }
    if (!valid || !installOk || !pixels) {
        if (pixels) free(pixels);
        return false;
    }
    bool installed = InstallSprite(pixels, ew, eh, hwnd, wr, ext, capTime, true);
    if (!installed) {
        // InstallSprite owns/frees pixels in all paths once called.
        return false;
    }
    g_liveRefreshBackoff = 1.0;
    g_liveUnchangedBackoff = 1.0;
    return true;
}

// Schedules an async live capture when due. Never blocks.
static void MaybeRequestLiveCapture() {
    if (!g_activeSession || !g_activeHwnd || !g_sprite || g_realHidden || g_fadingOut ||
        g_restoreHoldActive || g_crossActive) return;
    double area = (double)g_spriteW * (double)g_spriteH;
    double refreshInterval = 34.0 + area * 6.0e-6;
    double effInterval = refreshInterval * g_liveRefreshBackoff * g_liveUnchangedBackoff;
    double nowMs = QpcMs();
    if (nowMs - g_lastLiveRefresh < effInterval) return;
    AcquireSRWLockExclusive(&g_liveLock);
    if (g_liveReqPending || g_liveResultReady) {
        ReleaseSRWLockExclusive(&g_liveLock);
        return;
    }
    g_liveReqPending = true;
    g_liveReqHwnd = g_activeHwnd;
    g_liveReqSerial++;
    g_lastLiveRefresh = nowMs;
    WakeConditionVariable(&g_liveCv);
    ReleaseSRWLockExclusive(&g_liveLock);
}

// ---- per-monitor overlay windows ----

static bool ShowOverlayTransparent(MonOverlay* m);
static bool CreateMonitorOverlay(MonOverlay* m, const RECT& mon) {
    int w = mon.right - mon.left, h = mon.bottom - mon.top;
    if (w < 8 || h < 8) return false;
    if (!g_overlayInst) return false;
    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                L"WindowAfterimageTrailOverlay", L"", WS_POPUP,
                                mon.left, mon.top, w, h, nullptr, nullptr, g_overlayInst, nullptr);
    if (!hwnd) return false;
    HDC hdc = CreateCompatibleDC(nullptr);
    if (!hdc) { DestroyWindow(hwnd); return false; }
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        DeleteDC(hdc);
        DestroyWindow(hwnd);
        return false;
    }
    HGDIOBJ old = SelectObject(hdc, dib);
    memset(m, 0, sizeof(*m));
    m->mon = mon;
    m->hwnd = hwnd;
    m->hdc = hdc;
    m->dib = dib;
    m->old = old;
    m->bits = (UINT32*)bits;
    m->w = w;
    m->h = h;
    m->shown = false;
    m->hasDirty = false;
    ShowOverlayTransparent(m);
    return true;
}

// Keep every monitor's layered overlay window alive and shown fully
// transparent between trails. First-time UpdateLayeredWindow on a hidden
// layered window uploads the whole monitor surface (5-12 ms under load);
// keeping it already composed makes every trail update a small dirty-rect
// ULW (0.2-0.7 ms) even at drag start and across monitor crossings.
static bool ShowOverlayTransparent(MonOverlay* m) {
    if (!m || !m->hwnd || !m->hdc || !m->bits || m->w <= 0 || m->h <= 0) return false;
    if (m->shown) return true;
    memset(m->bits, 0, (size_t)m->w * (size_t)m->h * 4);
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    RECT md = {0, 0, m->w, m->h};
    POINT dst = {m->mon.left, m->mon.top};
    POINT src = {0, 0};
    SIZE size = {m->w, m->h};
    UPDATELAYEREDWINDOWINFO u = {sizeof(u), nullptr, &dst, &size, m->hdc, &src, 0, &bf, ULW_ALPHA, &md};
    BOOL ok = UpdateLayeredWindowIndirect(m->hwnd, &u);
    if (ok) {
        SetWindowPos(m->hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        m->shown = true;
        m->hasDirty = false;
        m->dirty = {};
    }
    return ok != FALSE;
}

static void DestroyMonitorOverlay(MonOverlay* m) {
    if (!m) return;
    if (m->hdc && m->dib) SelectObject(m->hdc, m->old);
    if (m->dib) DeleteObject(m->dib);
    if (m->hdc) DeleteDC(m->hdc);
    if (m->hwnd) DestroyWindow(m->hwnd);
    memset(m, 0, sizeof(*m));
}

static void DestroyMonitorOverlays() {
    for (int i = 0; i < g_monOvN; i++) DestroyMonitorOverlay(&g_monOv[i]);
    g_monOvN = 0;
}

struct MonEnumCtx { RECT rects[MAX_MON_OVERLAYS]; int n; };
static BOOL CALLBACK MonitorEnumProc(HMONITOR hm, HDC, LPRECT, LPARAM lp) {
    MonEnumCtx* ctx = (MonEnumCtx*)lp;
    MONITORINFO mi = {sizeof(mi)};
    if (ctx->n < MAX_MON_OVERLAYS && GetMonitorInfoW(hm, &mi)) ctx->rects[ctx->n++] = mi.rcMonitor;
    return TRUE;
}

static void SyncMonitorOverlays() {
    MonEnumCtx ctx = {};
    EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, (LPARAM)&ctx);
    int wantN = ctx.n;
    if (wantN > MAX_MON_OVERLAYS) wantN = MAX_MON_OVERLAYS;
    bool usedOld[MAX_MON_OVERLAYS] = {};
    MonOverlay next[MAX_MON_OVERLAYS];
    int nextN = 0;
    for (int i = 0; i < wantN; i++) {
        int found = -1;
        for (int j = 0; j < g_monOvN; j++) {
            if (!usedOld[j] && EqualRect(&g_monOv[j].mon, &ctx.rects[i])) { found = j; break; }
        }
        if (found >= 0) {
            usedOld[found] = true;
            next[nextN++] = g_monOv[found];
        } else {
            MonOverlay m = {};
            if (CreateMonitorOverlay(&m, ctx.rects[i])) next[nextN++] = m;
        }
    }
    for (int j = 0; j < g_monOvN; j++) {
        if (!usedOld[j]) DestroyMonitorOverlay(&g_monOv[j]);
    }
    for (int i = 0; i < nextN; i++) g_monOv[i] = next[i];
    g_monOvN = nextN;
    for (int i = 0; i < g_monOvN; i++) ShowOverlayTransparent(&g_monOv[i]);
    g_overlayBehindHwnd = nullptr;
    g_shown = false;
}

static bool IsOverlayWindow(HWND hwnd) {
    if (hwnd && (hwnd == g_headHwnd || hwnd == g_crisp)) return true;
    for (int i = 0; i < g_monOvN; i++) {
        if (g_monOv[i].hwnd == hwnd) return true;
    }
    return false;
}

// ---- canvas / overlay ----

static bool AllocSurface(const RECT& newCanvas) {
    int nw = newCanvas.right - newCanvas.left, nh = newCanvas.bottom - newCanvas.top;
    if (nw <= 0 || nh <= 0) return false;
    UINT32* nt = (UINT32*)calloc((size_t)nw * nh, 4);
    if (!nt) return false;

    if (g_trail && !IsEmpty(g_canvas)) {
        RECT ov;
        if (IntersectRect(&ov, &g_canvas, &newCanvas)) {
            int copyW = ov.right - ov.left, copyH = ov.bottom - ov.top;
            int oldOx = ov.left - g_canvas.left, oldOy = ov.top - g_canvas.top;
            int newOx = ov.left - newCanvas.left, newOy = ov.top - newCanvas.top;
            for (int y = 0; y < copyH; y++) {
                memcpy(nt + (size_t)(newOy + y) * nw + newOx,
                       g_trail + (size_t)(oldOy + y) * g_cw + oldOx, (size_t)copyW * 4);
            }
        }
    }

    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), nw, -nh, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
    void* bitsPtr = nullptr;
    HBITMAP dib = CreateDIBSection(g_memDc, &bi, DIB_RGB_COLORS, &bitsPtr, nullptr, 0);
    if (!dib || !bitsPtr) {
        free(nt);
        return false;
    }
    if (g_dib) {
        SelectObject(g_memDc, g_dibOld);
        DeleteObject(g_dib);
    }
    free(g_trail);
    g_trail = nt;
    g_dib = dib;
    g_dibOld = SelectObject(g_memDc, g_dib);
    g_bits = (UINT32*)bitsPtr;
    g_canvas = newCanvas;
    g_cw = nw;
    g_ch = nh;
    g_surfaceRecreated = true;
    return true;
}

static void ReleaseSurface() {
    if (g_dib) {
        SelectObject(g_memDc, g_dibOld);
        DeleteObject(g_dib);
        g_dib = nullptr;
        g_dibOld = nullptr;
    }
    free(g_trail);
    g_trail = nullptr;
    g_bits = nullptr;
    g_cw = g_ch = 0;
    g_canvas = {};
    g_surfaceRecreated = false;
}

static bool EnsureCanvas(const RECT& needScreen) {
    RECT virt;
    GetVirtualRect(&virt);
    if (!EqualRect(&virt, &g_virtualRect)) {
        g_virtualRect = virt;
        HideOverlay();
        SyncMonitorOverlays();
        ReleaseSurface();
        g_liveRect = {};
    }
    RECT clipped;
    if (!IntersectRect(&clipped, &needScreen, &virt)) return false;
    if (IsEmpty(clipped)) return false;

    if (!g_trail) {
        RECT init = clipped;
        InflateRect(&init, MARGIN_PX, MARGIN_PX);
        RECT b;
        if (IntersectRect(&b, &init, &virt)) init = b;
        return AllocSurface(init);
    }

    RECT inter;
    if (IntersectRect(&inter, &g_canvas, &clipped) && EqualRect(&inter, &clipped)) return true;

    // Grow to cover the monitor as well so dragging across it does not
    // repeatedly reallocate the canvas near the screen edge.
    RECT mon = clipped;
    POINT center = {(clipped.left + clipped.right) / 2, (clipped.top + clipped.bottom) / 2};
    MONITORINFO mi = {sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST), &mi)) mon = mi.rcMonitor;
    RECT nr;
    UnionRect(&nr, &g_canvas, &clipped);
    UnionRect(&nr, &nr, &mon);
    RECT b;
    if (IntersectRect(&b, &nr, &virt)) nr = b;
    if (EqualRect(&nr, &g_canvas)) return true;
    return AllocSurface(nr);
}

static void ZeroTrailRect(const RECT& screen) {
    if (!g_trail || IsEmpty(g_canvas)) return;
    RECT c;
    if (!IntersectRect(&c, &screen, &g_canvas)) return;
    int l = c.left - g_canvas.left, t = c.top - g_canvas.top;
    int r = c.right - g_canvas.left, b = c.bottom - g_canvas.top;
    if (l < 0) l = 0;
    if (t < 0) t = 0;
    if (r > g_cw) r = g_cw;
    if (b > g_ch) b = g_ch;
    if (r <= l || b <= t) return;
    for (int y = t; y < b; y++) {
        memset(g_trail + (size_t)y * g_cw + l, 0, (size_t)(r - l) * 4);
    }
}

static void ClearOutside(const RECT& oldScreen, const RECT& newScreen) {
    if (!g_trail || IsEmpty(oldScreen)) return;
    RECT oldR, newR;
    if (!IntersectRect(&oldR, &oldScreen, &g_canvas)) return;
    bool haveNew = IntersectRect(&newR, &newScreen, &g_canvas) != FALSE && !IsEmpty(newR);
    if (!haveNew) {
        ZeroTrailRect(oldR);
        return;
    }
    int top = oldR.top, bot = oldR.bottom;
    if (top < newR.top) {
        ZeroTrailRect(MakeRect(oldR.left, top, oldR.right, (bot < newR.top ? bot : newR.top)));
    }
    if (bot > newR.bottom) {
        ZeroTrailRect(MakeRect(oldR.left, (top > newR.bottom ? top : newR.bottom), oldR.right, bot));
    }
    int mt = top > newR.top ? top : newR.top;
    int mb = bot < newR.bottom ? bot : newR.bottom;
    if (mt < mb) {
        if (oldR.left < newR.left) {
            ZeroTrailRect(MakeRect(oldR.left, mt, (oldR.right < newR.left ? oldR.right : newR.left), mb));
        }
        if (oldR.right > newR.right) {
            ZeroTrailRect(MakeRect((oldR.left > newR.right ? oldR.left : newR.right), mt, oldR.right, mb));
        }
    }
}

static inline UINT32 ScalePixel(UINT32 v, UINT32 k) {
    // Round to nearest instead of truncating. With many low-opacity trail
    // copies, truncating each layer drains dark colours several levels and
    // makes the trail visibly darker than the real window.
    UINT32 lo = ((v & 0x00FF00FFu) * k + 0x00800080u) >> 8;
    UINT32 hi = (((v >> 8) & 0x00FF00FFu) * k + 0x00800080u) & 0xFF00FF00u;
    return (lo & 0x00FF00FFu) | hi;
}

// Blends the sprite at a screen position into a canvas-sized BGRA surface.
// Only destination canvas rows [bandTop, bandBottom) are written, which lets
// several worker threads draw disjoint horizontal bands of the same frame.
static void DrawSpriteBand(UINT32* dstSurface, const UINT32* sprite, int sw, int sh,
                           int screenX, int screenY, UINT32 alpha, int bandTop, int bandBottom,
                           const unsigned char* rowOpaque = nullptr,
                           const RECT* clipScreen = nullptr) {
    if (!dstSurface || !sprite || !alpha) return;
    int ox = screenX - g_canvas.left, oy = screenY - g_canvas.top;
    int sx0 = 0, sy0 = 0;
    int dx0 = ox, dy0 = oy;
    if (dx0 < 0) {
        sx0 = -dx0;
        dx0 = 0;
    }
    if (dy0 < bandTop) {
        sy0 += bandTop - dy0;
        dy0 = bandTop;
    }
    if (dy0 < 0) {
        sy0 += -dy0;
        dy0 = 0;
    }
    if (dy0 >= bandBottom || dy0 >= g_ch) return;
    int cw = sw - sx0;
    if (cw > g_cw - dx0) cw = g_cw - dx0;
    int ch = sh - sy0;
    int bandCh = (bandBottom < g_ch ? bandBottom : g_ch) - dy0;
    if (ch > bandCh) ch = bandCh;
    if (cw <= 0 || ch <= 0) return;
    if (clipScreen) {
        int cl = clipScreen->left - g_canvas.left;
        int cr = clipScreen->right - g_canvas.left;
        int ct = clipScreen->top - g_canvas.top;
        int cb = clipScreen->bottom - g_canvas.top;
        int ndx0 = dx0 > cl ? dx0 : cl;
        int ndy0 = dy0 > ct ? dy0 : ct;
        int ndx1 = dx0 + cw < cr ? dx0 + cw : cr;
        int ndy1 = dy0 + ch < cb ? dy0 + ch : cb;
        if (ndx1 <= ndx0 || ndy1 <= ndy0) return;
        sx0 += ndx0 - dx0;
        sy0 += ndy0 - dy0;
        dx0 = ndx0;
        dy0 = ndy0;
        cw = ndx1 - ndx0;
        ch = ndy1 - ndy0;
    }

    UINT32 k = alpha + 1; // 256 means fully opaque
    UINT32 saConst = (255u * k + 128u) >> 8;
    UINT32 invConst = 256 - saConst;
    __m128i kVec = _mm_set1_epi16((short)k);
    __m128i invVec = _mm_set1_epi16((short)invConst);
    __m128i rndVec = _mm_set1_epi16(128);
    __m128i zero = _mm_setzero_si128();

    for (int y = 0; y < ch; y++) {
        const UINT32* src = sprite + (size_t)(sy0 + y) * sw + sx0;
        UINT32* dst = dstSurface + (size_t)(dy0 + y) * g_cw + dx0;
        int x = 0;
        if (rowOpaque && rowOpaque[sy0 + y]) {
            // Fast path for opaque window pixels (the vast majority of a window).
            for (; x + 4 <= cw; x += 4) {
                __m128i s = _mm_loadu_si128((const __m128i*)(src + x));
                __m128i d = _mm_loadu_si128((const __m128i*)(dst + x));
                __m128i sl = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(s, zero), kVec), rndVec), 8);
                __m128i dl = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(d, zero), invVec), rndVec), 8);
                __m128i sh = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(s, zero), kVec), rndVec), 8);
                __m128i dh = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(d, zero), invVec), rndVec), 8);
                __m128i res = _mm_packus_epi16(_mm_add_epi16(sl, dl), _mm_add_epi16(sh, dh));
                _mm_storeu_si128((__m128i*)(dst + x), res);
            }
        }
        for (; x < cw; x++) {
            UINT32 s = src[x];
            if ((s >> 24) == 0) continue;
            s = ScalePixel(s, k);
            UINT32 sa = s >> 24;
            if (!sa) continue;
            UINT32 inv = 256 - sa;
            UINT32 d = ScalePixel(dst[x], inv);
            UINT32 sb = s & 255, sg = (s >> 8) & 255, sr = (s >> 16) & 255, sacc = s >> 24;
            UINT32 db = d & 255, dg = (d >> 8) & 255, dr = (d >> 16) & 255, dacc = d >> 24;
            UINT32 nb = sb + db; if (nb > 255) nb = 255;
            UINT32 ng = sg + dg; if (ng > 255) ng = 255;
            UINT32 nr = sr + dr; if (nr > 255) nr = 255;
            UINT32 na = sacc + dacc; if (na > 255) na = 255;
            dst[x] = nb | (ng << 8) | (nr << 16) | (na << 24);
        }
    }
}

static void DecayBandJob(int part, int parts) {
    if (!g_trail || g_jobDecayK >= 256) return;
    RECT c;
    if (!IntersectRect(&c, &g_jobDecayRect, &g_canvas)) return;
    int l = c.left - g_canvas.left, t = c.top - g_canvas.top;
    int r = c.right - g_canvas.left, b = c.bottom - g_canvas.top;
    int h = b - t;
    if (h <= 0) return;
    int y0 = t + h * part / parts;
    int y1 = t + h * (part + 1) / parts;
    UINT32 k = g_jobDecayK;
    if (k == 0) {
        for (int y = y0; y < y1; y++) {
            memset(g_trail + (size_t)y * g_cw + l, 0, (size_t)(r - l) * 4);
        }
        return;
    }
    __m128i kVec = _mm_set1_epi16((short)k);
    __m128i zero = _mm_setzero_si128();
    for (int y = y0; y < y1; y++) {
        UINT32* row = g_trail + (size_t)y * g_cw + l;
        int w = r - l;
        int x = 0;
        for (; x + 4 <= w; x += 4) {
            __m128i v = _mm_loadu_si128((const __m128i*)(row + x));
            __m128i lo = _mm_srli_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(v, zero), kVec), 8);
            __m128i hi = _mm_srli_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(v, zero), kVec), 8);
            _mm_storeu_si128((__m128i*)(row + x), _mm_packus_epi16(lo, hi));
        }
        for (; x < w; x++) {
            UINT32 v = row[x];
            if (!v) continue;
            UINT32 nv = ScalePixel(v, k);
            row[x] = (nv >> 24) ? nv : 0;
        }
    }
}

static void DrawSpriteMinusCore(int sx, int sy, UINT32 a, const RECT& core, int y0, int y1) {
    if (!a) return;
    const UINT32* sprite = g_stampSprite ? g_stampSprite : g_sprite;
    if (!sprite) return;
    int bx0 = sx, by0 = sy, bx1 = sx + g_spriteW, by1 = sy + g_spriteH;
    int cl = core.left, ct = core.top, cr = core.right, cb = core.bottom;
    if (cr <= bx0 || cl >= bx1 || cb <= by0 || ct >= by1) {
        DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                       g_spriteRowOpaque, nullptr);
        return;
    }
    int mTop = by0 > ct ? by0 : ct;
    int mBot = by1 < cb ? by1 : cb;
    RECT r = {bx0, by0, bx1, mTop};
    if (r.bottom > r.top)
        DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                       g_spriteRowOpaque, &r);
    r = {bx0, mBot, bx1, by1};
    if (r.bottom > r.top)
        DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                       g_spriteRowOpaque, &r);
    if (mBot > mTop) {
        int mL = bx0 > cl ? bx0 : cl;
        int mR = bx1 < cr ? bx1 : cr;
        // Use the captured window sprite's real row alpha instead of a
        // guessed corner radius: fully opaque rows can skip the core fast, but
        // rounded/antialiased rows draw stamps under their transparent pixels
        // so the trail follows the actual window edges.
        int row = mTop;
        while (row < mBot) {
            int ly = row - ct;
            bool opaqueRow = !(ly >= 0 && ly < g_spriteH && g_spriteRowOpaque) ||
                             g_spriteRowOpaque[ly] != 0;
            int start = row++;
            while (row < mBot) {
                int ly2 = row - ct;
                bool o2 = !(ly2 >= 0 && ly2 < g_spriteH && g_spriteRowOpaque) ||
                          g_spriteRowOpaque[ly2] != 0;
                if (o2 != opaqueRow) break;
                row++;
            }
            if (!opaqueRow) {
                r = {bx0, start, bx1, row};
                DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                               g_spriteRowOpaque, &r);
            } else {
                r = {bx0, start, mL, row};
                if (r.right > r.left)
                    DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                                   g_spriteRowOpaque, &r);
                r = {mR, start, bx1, row};
                if (r.right > r.left)
                    DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                                   g_spriteRowOpaque, &r);
            }
        }
    }
}

static void StampBandJob(int part, int parts) {
    if (!g_trail || g_stampN <= 0) return;
    const UINT32* sprite = g_stampSprite ? g_stampSprite : g_sprite;
    if (!sprite) return;
    RECT c;
    if (!IntersectRect(&c, &g_jobBandRect, &g_canvas)) return;
    int top = c.top - g_canvas.top;
    int bot = c.bottom - g_canvas.top;
    int h = bot - top;
    if (h <= 0) return;
    int y0 = top + h * part / parts;
    int y1 = top + h * (part + 1) / parts;
    for (int i = 0; i < g_stampN; i++) {
        int sx = g_stampList[i].x, sy = g_stampList[i].y;
        UINT32 a = g_stampList[i].alpha;
        if (!g_stampClipCore) {
            DrawSpriteBand(g_trail, sprite, g_spriteW, g_spriteH, sx, sy, a, y0, y1,
                           g_spriteRowOpaque, nullptr);
        } else {
            DrawSpriteMinusCore(sx, sy, a, g_stampCoreRect, y0, y1);
        }
    }
}

// Premultiplied source-over helpers used only on the small shadow/corner
// border of the hidden head (opaque rows keep the fast SIMD overwrite path).
static inline UINT32 BlendPremultOver(UINT32 d, UINT32 s) {
    UINT32 sa = s >> 24;
    if (!sa) return d;
    if (sa >= 255) return s;
    UINT32 inv = 256u - sa;
    UINT32 keep = (((d & 0x00FF00FFu) * inv >> 8) & 0x00FF00FFu) |
                  (((d >> 8) & 0x00FF00FFu) * inv & 0xFF00FF00u);
    return keep + s;
}

static inline UINT32 ShadowOver(UINT32 d, UINT32 sa) {
    if (!sa) return d;
    if (sa >= 255u) return 0xFF000000u;
    UINT32 inv = 256u - sa;
    UINT32 keep = (((d & 0x00FF00FFu) * inv >> 8) & 0x00FF00FFu) |
                  (((d >> 8) & 0x00FF00FFu) * inv & 0xFF00FF00u);
    return keep + (sa << 24);
}

static inline float ShadowSample128(const float* tbl, float v) {
    if (v <= 0.0f) return tbl[0];
    if (v >= 1.0f) return tbl[128];
    float f = v * 128.0f;
    int i = (int)f;
    if (i >= 128) return tbl[128];
    float fr = f - (float)i;
    return tbl[i] + (tbl[i + 1] - tbl[i]) * fr;
}

// Horizontal modulation inside the window width for a pixel at distance s
// from its nearest side. A fixed-width ~10 px softened edge transitions from
// the side value into the width-normalized DWM gradient.
static inline float ShadowInModS(int s, int W, float scale, const float* table, float edgeVal) {
    int half = (W - 1) / 2;
    if (half < 1) return 1.0f;
    float sEdge = 10.0f * scale;
    if (sEdge > (float)half) sEdge = (float)half;
    float u10 = sEdge / (float)half;
    float slow10 = ShadowSample128(table, u10);
    if ((float)s < sEdge) {
        return edgeVal + (slow10 - edgeVal) * ((float)s / sEdge);
    }
    float u = (float)s / (float)half;
    if (u > 1.0f) u = 1.0f;
    return ShadowSample128(table, u);
}

static inline float ShadowHInBotS(int s, int W, float scale) {
    return ShadowInModS(s, W, scale, g_shadowHInBot, 0.598f);
}

static inline float ShadowHInTopS(int s, int W, float scale) {
    return ShadowInModS(s, W, scale, g_shadowHInTop, 0.516f);
}

// Alpha (0-255) of the simulated DWM drop shadow at a pixel relative to the
// hidden window's rounded rectangle. Uses the measured 2D DWM structure:
// separable vertical falloff times a width-normalized horizontal modulation
// along top/bottom, a vertically varying side profile, and smooth rounded
// corner blending (no hard bottom-corner shelf or top-corner triangular seam).
// Drawn at full measured DWM strength so hide/restore keeps the real shadow.
static inline UINT32 HeadShadowAlpha(int lx, int ly, int W, int H, int radius, UINT32 headK) {
    if (W < 2 || H < 2) return 0;
    int dx = 0;
    if (lx < 0) dx = -lx;
    else if (lx >= W) dx = lx - W + 1;
    float a = 0.0f;
    // The measured profile knots above store the real Windows 11 DWM shadow
    // at full strength (dark-mode window shadow). Light-mode windows get about
    // half that amplitude (top ~0.42, side ~0.46, bottom ~0.50). The active
    // target's theme multipliers are set in InstallSprite so the synthetic
    // hidden-window shadow matches its real DWM shadow on every app.
    if (ly < 0) {
        int dy = -ly;
        float tp = dy < 400 ? g_shadowTopProf[dy] : 0.0f;
        if (tp > 0.0f) {
            if (dx == 0) {
                int s = lx < (W - 1 - lx) ? lx : (W - 1 - lx);
                if (s < 0) s = 0;
                a = tp * ShadowHInTopS(s, W, g_shadowDpiScale);
            } else if (dx < 400) {
                a = tp * g_shadowHOutTop[dx];
            }
            a *= g_shadowTopScale;
        }
    } else if (ly >= H) {
        int dy = ly - H + 1;
        float bp = dy < 400 ? g_shadowBottomProf[dy] : 0.0f;
        if (bp > 0.0f) {
            if (dx == 0) {
                int s = lx < (W - 1 - lx) ? lx : (W - 1 - lx);
                if (s < 0) s = 0;
                a = bp * ShadowHInBotS(s, W, g_shadowDpiScale);
            } else if (dx < 400) {
                a = bp * g_shadowHOutBot[dx];
            }
            a *= g_shadowBottomScale;
        }
    } else if (dx > 0) {
        float sp = dx < 400 ? g_shadowSideProf[dx] : 0.0f;
        if (sp > 0.0f) {
            float t = H > 1 ? (float)ly / (float)(H - 1) : 0.0f;
            a = sp * ShadowSample128(g_shadowSideW, t) * g_shadowSideScale;
        }
    } else if (radius >= 2) {
        bool leftSide = lx < W / 2;
        bool topSide = ly < H / 2;
        bool inCornerX = leftSide ? (lx < radius) : (lx >= W - radius);
        bool inCornerY = topSide ? (ly < radius) : (ly >= H - radius);
        if (inCornerX && inCornerY) {
            double px = lx + 0.5, py = ly + 0.5;
            double cx = leftSide ? radius : (W - radius);
            double cy = topSide ? radius : (H - radius);
            double ddx = px - cx, ddy = py - cy;
            double dist = sqrt(ddx * ddx + ddy * ddy) - (double)radius;
            if (dist > 0.0) {
                int dEff = (int)lround(dist) + 1;
                int s = leftSide ? lx : (W - 1 - lx);
                if (s < 0) s = 0;
                if (topSide) {
                    float tp = dEff < 400 ? g_shadowTopProf[dEff] : 0.0f;
                    a = tp * ShadowHInTopS(s, W, g_shadowDpiScale) * g_shadowTopScale;
                } else {
                    float bp = dEff < 400 ? g_shadowBottomProf[dEff] : 0.0f;
                    a = bp * ShadowHInBotS(s, W, g_shadowDpiScale) * g_shadowBottomScale;
                }
            }
        }
    }
    if (a <= 0.0f) return 0;
    int sa = (int)lround((double)a * 255.0);
    if (sa < 1) return 0;
    if (sa > 255) sa = 255;
    if (headK < 256u) sa = (sa * (int)headK + 128) >> 8;
    if (sa > 255) sa = 255;
    return (UINT32)sa;
}

// Build (or reuse) the window-local synthetic shadow alpha cache. Runs only
// when sprite geometry, DPI or theme changes; identical live-refresh sprites
// reuse the existing cache.
static void BuildHeadShadowCache() {
    if (g_spriteW < 2 || g_spriteH < 2) return;
    float corner = g_spriteCornerRadius;
    float sd = (float)g_shadowSideDist, td = (float)g_shadowTopDist, bd = (float)g_shadowBottomDist;
    for (int i = 0; i < SHADOW_CACHE_SLOTS; i++) {
        HeadShadowCacheSlot& s = g_headShadowSlots[i];
        if (!s.data) continue;
        if (s.winW == g_spriteW && s.winH == g_spriteH &&
            s.dpiScale == g_shadowDpiScale && s.sideDist == sd && s.topDist == td &&
            s.bottomDist == bd && s.topScale == g_shadowTopScale &&
            s.bottomScale == g_shadowBottomScale && s.sideScale == g_shadowSideScale &&
            s.corner == corner) {
            g_headShadowCache = s.data;
            g_headShadowCacheW = s.cw;
            g_headShadowCacheH = s.ch;
            g_headShadowCacheWinW = s.winW;
            g_headShadowCacheWinH = s.winH;
            g_headShadowCacheDpiScale = s.dpiScale;
            g_headShadowCacheSideDist = s.sideDist;
            g_headShadowCacheTopDist = s.topDist;
            g_headShadowCacheBottomDist = s.bottomDist;
            g_headShadowCacheTopScale = s.topScale;
            g_headShadowCacheBottomScale = s.bottomScale;
            g_headShadowCacheSideScale = s.sideScale;
            g_headShadowCacheCornerRadius = s.corner;
            g_headShadowCacheValid = true;
            return;
        }
    }
#ifdef WAT_DIAG
    double diagT0 = QpcMs();
#endif
    int cw = g_spriteW + 2 * g_shadowSideDist;
    int ch = g_spriteH + g_shadowTopDist + g_shadowBottomDist;
    if (cw < 2 || ch < 2) return;
    int slot = g_headShadowSlotNext;
    g_headShadowSlotNext = (g_headShadowSlotNext + 1) % SHADOW_CACHE_SLOTS;
    HeadShadowCacheSlot& s = g_headShadowSlots[slot];
    unsigned char* nd = (unsigned char*)realloc(s.data, (size_t)cw * (size_t)ch);
    if (!nd) {
        if (g_headShadowCache == s.data) { g_headShadowCache = nullptr; g_headShadowCacheValid = false; }
        s.data = nullptr;
        return;
    }
    s.data = nd;
    s.cw = cw; s.ch = ch; s.winW = g_spriteW; s.winH = g_spriteH;
    s.dpiScale = g_shadowDpiScale; s.sideDist = sd; s.topDist = td; s.bottomDist = bd;
    s.topScale = g_shadowTopScale; s.bottomScale = g_shadowBottomScale; s.sideScale = g_shadowSideScale;
    s.corner = corner;
    int radius = (int)lround((double)corner);
    int W = g_spriteW, H = g_spriteH;
    for (int iy = 0; iy < ch; iy++) {
        int ly = iy - g_shadowTopDist;
        unsigned char* row = s.data + (size_t)iy * cw;
        for (int ix = 0; ix < cw; ix++) {
            int lx = ix - g_shadowSideDist;
            row[ix] = (unsigned char)HeadShadowAlpha(lx, ly, W, H, radius, 256u);
        }
    }
    g_headShadowCache = s.data;
    g_headShadowCacheW = cw;
    g_headShadowCacheH = ch;
    g_headShadowCacheWinW = g_spriteW;
    g_headShadowCacheWinH = g_spriteH;
    g_headShadowCacheDpiScale = g_shadowDpiScale;
    g_headShadowCacheSideDist = sd;
    g_headShadowCacheTopDist = td;
    g_headShadowCacheBottomDist = bd;
    g_headShadowCacheTopScale = g_shadowTopScale;
    g_headShadowCacheBottomScale = g_shadowBottomScale;
    g_headShadowCacheSideScale = g_shadowSideScale;
    g_headShadowCacheCornerRadius = corner;
    g_headShadowCacheValid = true;
#ifdef WAT_DIAG
    DIAG("shadow_cache_build,dur=%.3f,w=%d,h=%d,t=%.3f", QpcMs() - diagT0, cw, ch, QpcMs());
#endif
}

static inline UINT32 CachedHeadShadowAlpha(int lx, int ly, int W, int H) {
    UINT32 sa = 0;
    if (g_headShadowCacheValid && g_headShadowCache &&
        g_headShadowCacheWinW == W && g_headShadowCacheWinH == H) {
        int ix = lx + g_shadowSideDist;
        int iy = ly + g_shadowTopDist;
        if ((unsigned)ix < (unsigned)g_headShadowCacheW &&
            (unsigned)iy < (unsigned)g_headShadowCacheH) {
            sa = g_headShadowCache[(size_t)iy * g_headShadowCacheW + ix];
        }
    } else {
        sa = HeadShadowAlpha(lx, ly, W, H, (int)lround((double)g_spriteCornerRadius), 256u);
    }
    if (g_headShadowMixK < 256) {
        sa = (sa * g_headShadowMixK + 128u) >> 8;
    }
    return sa;
}

// While hideWhenFast is active the real window is hidden and the trail head
// is the only visible representation of it. Replace the dense-copy
// accumulation inside the newest (head) rectangle with one directionally
// blurred snapshot at the same cumulative target opacity. This keeps the tail
// and calibrated opacity intact while making Blur Amount visibly control the
// blur strength of the trail head rather than being masked by copy overlap.
// In hidden mode a synthetic DWM-style shadow is drawn around/under this head
// so the simulated window keeps the same edge/shadow as the real window.
static void OverwriteHeadJob(int part, int parts) {
    const UINT32* sprite = g_headSprite ? g_headSprite : (g_stampSprite ? g_stampSprite : g_sprite);
    if (!g_trail || !sprite) return;
    bool shadow = g_headDrawShadow;
    const RECT& target = shadow ? g_headShadowRect : g_headRect;
    RECT c;
    if (!IntersectRect(&c, &target, &g_canvas)) return;
    int l = c.left - g_canvas.left;
    int r = c.right - g_canvas.left;
    int top = c.top - g_canvas.top;
    int bot = c.bottom - g_canvas.top;
    int h = bot - top;
    if (h <= 0 || r <= l) return;
    int W = g_spriteW, H = g_spriteH;
    int y0 = top + h * part / parts;
    int y1 = top + h * (part + 1) / parts;
    UINT32 k = g_headK;
    // Synthetic DWM shadow stays full strength so hide/restore keeps the real
    // shadow seamlessly.
    const UINT32 shadowK = 256u;
    int winL = g_headRect.left - g_canvas.left;
    int winT = g_headRect.top - g_canvas.top;
    int winR = winL + W;
    int radius = (int)lround(g_spriteCornerRadius);
    __m128i kVec = _mm_set1_epi16((short)k);
    __m128i rndVec = _mm_set1_epi16(128);
    __m128i zero = _mm_setzero_si128();
    for (int y = y0; y < y1; y++) {
        int ly = y - winT;
        int sy = ly;
        UINT32* dst = g_trail + (size_t)y * g_cw + l;
        int count = r - l;
        if (shadow && (ly < 0 || ly >= H)) {
            // Rows above/below the window: shadow only (may fall over the
            // fading trail copies behind the head).
            for (int x = l; x < r; x++) {
                int lx = x - winL;
                UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
                if (sa) {
                    UINT32& d = dst[x - l];
                    d = d ? ShadowOver(d, sa) : (sa << 24);
                }
            }
            continue;
        }
        if (sy < 0 || sy >= H) {
            memset(dst, 0, (size_t)count * 4);
            continue;
        }
        if (shadow) {
            int leftEnd = winL < r ? winL : r;
            for (int x = l; x < leftEnd; x++) {
                int lx = x - winL;
                UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
                if (sa) {
                    UINT32& d = dst[x - l];
                    d = d ? ShadowOver(d, sa) : (sa << 24);
                }
            }
            int rightStart = winR > l ? winR : l;
            for (int x = rightStart; x < r; x++) {
                int lx = x - winL;
                UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
                if (sa) {
                    UINT32& d = dst[x - l];
                    d = d ? ShadowOver(d, sa) : (sa << 24);
                }
            }
        }
        int x0 = l > winL ? l : winL;
        int x1 = r < winR ? r : winR;
        if (x1 <= x0) continue;
        int sx0 = x0 - winL;
        int cnt = x1 - x0;
        UINT32* drow = dst + (x0 - l);
        const UINT32* src = sprite + (size_t)sy * W;
        bool rowOpaque = g_spriteRowOpaque && g_spriteRowOpaque[sy];
        if (rowOpaque && sx0 >= 0 && sx0 + cnt <= W) {
            int x = 0;
            if (shadow) {
                // Hidden replacement is always full-opacity/full-brightness;
                // rowOpaque guarantees every source pixel has alpha 255.
                memcpy(drow, src + sx0, (size_t)cnt * 4);
                x = cnt;
            } else {
                // Visible base snapshot uses normal premultiplied target alpha.
                for (; x + 4 <= cnt; x += 4) {
                    __m128i s = _mm_loadu_si128((const __m128i*)(src + sx0 + x));
                    __m128i lo = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(s, zero), kVec), rndVec), 8);
                    __m128i hi = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(s, zero), kVec), rndVec), 8);
                    _mm_storeu_si128((__m128i*)(drow + x), _mm_packus_epi16(lo, hi));
                }
                for (; x < cnt; x++) {
                    UINT32 v = src[sx0 + x];
                    drow[x] = (v >> 24) ? ScalePixel(v, k) : 0;
                }
            }
        } else {
            for (int x = 0; x < cnt; x++) {
                int sx = sx0 + x;
                UINT32 v = 0;
                if (sx >= 0 && sx < W) v = src[sx];
                UINT32 va = v >> 24;
                UINT32 sv = va ? (shadow ? v : ScalePixel(v, k)) : 0;
                if (shadow) {
                    if (va == 255) {
                        // Opaque window rows inside a corner-rounded row must
                        // fully replace any stamps drawn beneath the cutout
                        // rows, otherwise the backing trail would darken a
                        // horizontal band through the hidden window.
                        drow[x] = sv;
                    } else {
                        // Rounded-corner cutout / antialiased edge: keep the
                        // trailing window copies and shadow behind the head
                        // so the transparent corner reveals them smoothly.
                        UINT32 d = drow[x];
                        int lx = (x0 + x) - winL;
                        UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
                        if (sa) d = d ? ShadowOver(d, sa) : (sa << 24);
                        if (sv) d = BlendPremultOver(d, sv);
                        drow[x] = d;
                    }
                } else {
                    if (sv) {
                        UINT32 sa = sv >> 24;
                        if (sa >= 255) drow[x] = sv;
                        else drow[x] = BlendPremultOver(drow[x], sv);
                    }
                    // Transparent window pixels (e.g. rounded corners) reveal
                    // the trail already painted beneath the base snapshot.
                }
            }
        }
    }
}

// ---- dedicated head overlay window ----
// Composes the opaque replacement (sprite + optional synthetic DWM shadow)
// into a shared surface for TrackThread, which owns the actual layered window
// and moves it at ~1 ms cadence with the real window rectangle.
static const UINT32* g_headComposeSrc;
static UINT32* g_headComposeDst;
static int g_headComposeOutW, g_headComposeOutH;
static int g_headComposeSide, g_headComposeTop;
static bool g_headComposeShadow;

static inline void BlendSpriteRowSegment(UINT32* dst, const UINT32* src, int cnt, UINT32 alpha,
                                         bool rowOpaque) {
    if (!dst || !src || cnt <= 0 || !alpha) return;
    UINT32 k = alpha + 1; // 256 means fully opaque
    if (k > 256) k = 256;
    UINT32 saConst = (255u * k + 128u) >> 8;
    UINT32 invConst = 256 - saConst;
    int x = 0;
    if (rowOpaque) {
        __m128i kVec = _mm_set1_epi16((short)k);
        __m128i invVec = _mm_set1_epi16((short)invConst);
        __m128i rndVec = _mm_set1_epi16(128);
        __m128i zero = _mm_setzero_si128();
        for (; x + 4 <= cnt; x += 4) {
            __m128i s = _mm_loadu_si128((const __m128i*)(src + x));
            __m128i d = _mm_loadu_si128((const __m128i*)(dst + x));
            __m128i sl = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(s, zero), kVec), rndVec), 8);
            __m128i dl = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpacklo_epi8(d, zero), invVec), rndVec), 8);
            __m128i sh = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(s, zero), kVec), rndVec), 8);
            __m128i dh = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(_mm_unpackhi_epi8(d, zero), invVec), rndVec), 8);
            __m128i res = _mm_packus_epi16(_mm_add_epi16(sl, dl), _mm_add_epi16(sh, dh));
            _mm_storeu_si128((__m128i*)(dst + x), res);
        }
    }
    for (; x < cnt; x++) {
        UINT32 s = src[x];
        if ((s >> 24) == 0) continue;
        s = ScalePixel(s, k);
        UINT32 sa = s >> 24;
        if (!sa) continue;
        UINT32 inv = 256 - sa;
        UINT32 d = ScalePixel(dst[x], inv);
        UINT32 sb = s & 255, sg = (s >> 8) & 255, sr = (s >> 16) & 255, sacc = s >> 24;
        UINT32 db = d & 255, dg = (d >> 8) & 255, dr = (d >> 16) & 255, dacc = d >> 24;
        UINT32 nb = sb + db; if (nb > 255) nb = 255;
        UINT32 ng = sg + dg; if (ng > 255) ng = 255;
        UINT32 nr = sr + dr; if (nr > 255) nr = 255;
        UINT32 na = sacc + dacc; if (na > 255) na = 255;
        dst[x] = nb | (ng << 8) | (nr << 16) | (na << 24);
    }
}

static inline void BlendTailRowSegment(UINT32* dstRow, int outW, const UINT32* srow, int W,
                                       int destX, int sx0, int sx1, UINT32 alpha, bool rowOpaque) {
    if (sx0 < 0) sx0 = 0;
    if (sx1 > W) sx1 = W;
    if (sx1 <= sx0) return;
    int dx = destX + sx0;
    if (dx < 0) {
        sx0 += -dx;
        dx = 0;
    }
    if (dx >= outW) return;
    int cnt = sx1 - sx0;
    if (cnt > outW - dx) cnt = outW - dx;
    if (cnt <= 0) return;
    BlendSpriteRowSegment(dstRow + dx, srow + sx0, cnt, alpha, rowOpaque);
}

static void ComposeHeadBandJob(int part, int parts) {
    const UINT32* src = g_headComposeSrc;
    UINT32* dstAll = g_headComposeDst;
    if (!src || !dstAll || g_spriteW < 2 || g_spriteH < 2) return;
    int W = g_spriteW, H = g_spriteH;
    int padX = g_headComposeSide, padT = g_headComposeTop;
    int outW = g_headComposeOutW, outH2 = g_headComposeOutH;
    bool shadow = g_headComposeShadow;
    const UINT32* tailSrc = g_headComposeTailSrc;
    int tailN = tailSrc ? g_headComposeTailN : 0;
    int y0 = outH2 * part / parts, y1 = outH2 * (part + 1) / parts;
    for (int y = y0; y < y1; y++) {
        UINT32* dst = dstAll + (size_t)y * outW;
        memset(dst, 0, (size_t)outW * 4);
        int ly = y - padT;
        bool yIn = (ly >= 0 && ly < H);
        if (tailN > 0) {
            // Follow the actual captured alpha silhouette: only rows that are
            // fully opaque across the window width may skip stamps underneath
            // the core. Rounded/antialiased rows keep the trail painted under
            // their transparent pixels, then the head sprite is composited
            // over it using its real per-pixel alpha (no guessed radius).
            bool coreRow = yIn && g_spriteRowOpaque && g_spriteRowOpaque[ly];
            for (int i = 0; i < tailN; i++) {
                const HeadTailStamp& ts = g_headComposeTail[i];
                int sy = ly - ts.dy;
                if ((unsigned)sy >= (unsigned)H) continue;
                const UINT32* srow = tailSrc + (size_t)sy * W;
                int destX = padX + ts.dx;
                bool rowOpaque = g_spriteRowOpaque && g_spriteRowOpaque[sy];
                if (!coreRow) {
                    BlendTailRowSegment(dst, outW, srow, W, destX, 0, W, ts.alpha, rowOpaque);
                } else {
                    // Core rows are covered by the opaque window body: keep
                    // trailing copies only in the side strips, matching the
                    // overlay's DrawSpriteMinusCore fast path.
                    if (destX < padX) {
                        int e = destX + W;
                        if (e > padX) e = padX;
                        BlendTailRowSegment(dst, outW, srow, W, destX, 0, e - destX, ts.alpha, rowOpaque);
                    }
                    int coreR = padX + W;
                    if (destX + W > coreR) {
                        int s = destX > coreR ? destX : coreR;
                        BlendTailRowSegment(dst, outW, srow, W, destX, s - destX, W, ts.alpha, rowOpaque);
                    }
                }
            }
        }
        if (!shadow) {
            if (yIn) {
                UINT32* drow = dst + padX;
                const UINT32* srow = src + (size_t)ly * W;
                if (g_spriteRowOpaque && g_spriteRowOpaque[ly]) {
                    memcpy(drow, srow, (size_t)W * 4);
                } else {
                    for (int x = 0; x < W; x++) {
                        UINT32 v = srow[x];
                        UINT32 va = v >> 24;
                        if (va == 255) drow[x] = v;
                        else if (va) drow[x] = BlendPremultOver(drow[x], v);
                        // Fully transparent head pixels reveal the tail below.
                    }
                }
            }
            continue;
        }
        if (!yIn) {
            // Above/below the window: shadow over any tail pixels here.
            for (int x = 0; x < outW; x++) {
                int lx = x - padX;
                UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
                if (sa) dst[x] = ShadowOver(dst[x], sa);
            }
            continue;
        }
        // Left/right shadow margins (tail below is darkened by the shadow).
        for (int x = 0; x < padX; x++) {
            int lx = x - padX;
            UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
            if (sa) dst[x] = ShadowOver(dst[x], sa);
        }
        for (int x = padX + W; x < outW; x++) {
            int lx = x - padX;
            UINT32 sa = CachedHeadShadowAlpha(lx, ly, W, H);
            if (sa) dst[x] = ShadowOver(dst[x], sa);
        }
        UINT32* drow = dst + padX;
        const UINT32* srow = src + (size_t)ly * W;
        if (g_spriteRowOpaque && g_spriteRowOpaque[ly]) {
            memcpy(drow, srow, (size_t)W * 4);
        } else {
            for (int x = 0; x < W; x++) {
                UINT32 v = srow[x];
                UINT32 va = v >> 24;
                if (va == 255) {
                    drow[x] = v;
                } else {
                    UINT32 d = drow[x];
                    UINT32 sa = CachedHeadShadowAlpha(x, ly, W, H);
                    if (sa) d = ShadowOver(d, sa);
                    if (va) d = BlendPremultOver(d, v);
                    drow[x] = d;
                }
            }
        }
    }
}

// Publish new head content (if it changed) to TrackThread. spriteKind:
// 0 = crisp snapshot, 1 = trail blur (g_blurOut), 2 = head blur (g_headBlurOut).
// Tail stamps are window-relative copies carried inside the same bitmap.
static bool PublishHeadContentEx(const UINT32* sprite, int spriteKind, float r, float dx, float dy,
                                 bool shadowOn, const HeadTailStamp* tail, int tailN,
                                 const UINT32* tailSprite, bool tailUsesBlur, double tailBlurMs,
                                 bool tailRounded) {
    if (!g_headWindowReady.load(std::memory_order_acquire) || !sprite) return false;
    int W = g_spriteW, H = g_spriteH;
    if (W < 2 || H < 2) return false;
    if (tailN < 0) tailN = 0;
    if (tailN > STAMP_MAX_COPIES + 2) tailN = STAMP_MAX_COPIES + 2;
    if (tailN > 0 && (!tail || !tailSprite)) return false;
    if (tailN == 0) { tailUsesBlur = false; tailBlurMs = 0.0; }
    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    if (trailMs < 1) trailMs = 1;
    int tailPad = (int)ceil((double)trailMs * TRAIL_TAIL_PX_PER_MS) + 3;
    int side = g_shadowSideDist, top = g_shadowTopDist, bot = g_shadowBottomDist;
    if (side < 0) side = 0;
    if (top < 0) top = 0;
    if (bot < 0) bot = 0;
    if (side < tailPad) side = tailPad;
    if (top < tailPad) top = tailPad;
    if (bot < tailPad) bot = tailPad;
    int outW = W + 2 * side;
    int outH = H + top + bot;
    if (outW < 2 || outH < 2) return false;
    if ((long long)outW * (long long)outH > 16LL * 1024 * 1024) return false;
    UINT32 shadowK = shadowOn ? g_headShadowMixK : 0u;
    double blurStamp = (spriteKind == 1) ? g_lastCrispBitmapMs : 0.0;
    bool tailCacheMiss = (g_headContentTailN != tailN) ||
                         (g_headContentTailUsesBlur != tailUsesBlur) ||
                         (g_headContentTailBlurMs != tailBlurMs) ||
                         (g_headContentTailRounded != tailRounded);
    if (!tailCacheMiss && tailN > 0) {
        tailCacheMiss = memcmp(g_headContentTail, tail,
                               (size_t)tailN * sizeof(HeadTailStamp)) != 0;
    }
    if (g_headContentValid &&
        g_headContentKind == spriteKind &&
        g_headContentSpriteVer == g_spriteVersion &&
        fabsf(g_headContentR - r) < 0.0005f &&
        fabsf(g_headContentDx - dx) < 0.0005f &&
        fabsf(g_headContentDy - dy) < 0.0005f &&
        g_headContentLastBlurMs == blurStamp &&
        g_headContentShadow == shadowOn &&
        g_headContentShadowK == shadowK &&
        g_headContentSide == side && g_headContentTop == top && g_headContentBot == bot &&
        g_headContentW == outW && g_headContentH == outH &&
        !tailCacheMiss) {
        return true;
    }
    int back = 1 - g_headShareActive;
    size_t need = (size_t)outW * (size_t)outH;
    if ((int)need > g_headShareCap[back] || !g_headShareBuf[back]) {
        UINT32* np = (UINT32*)realloc(g_headShareBuf[back], need * 4);
        if (!np) return false;
        g_headShareBuf[back] = np;
        g_headShareCap[back] = (int)need;
    }
#ifdef WAT_DIAG
    double diagT0 = QpcMs();
#endif
    g_headComposeSrc = sprite;
    g_headComposeDst = g_headShareBuf[back];
    g_headComposeOutW = outW;
    g_headComposeOutH = outH;
    g_headComposeSide = side;
    g_headComposeTop = top;
    g_headComposeShadow = shadowOn;
    g_headComposeTailSrc = tailN > 0 ? tailSprite : nullptr;
    g_headComposeTailN = tailN;
    g_headComposeTailRounded = tailRounded;
    if (tailN > 0) memcpy(g_headComposeTail, tail, (size_t)tailN * sizeof(HeadTailStamp));
    RunParallel(ComposeHeadBandJob);
    g_headComposeSrc = nullptr;
    g_headComposeDst = nullptr;
    g_headComposeTailSrc = nullptr;
    g_headComposeTailN = 0;
    AcquireSRWLockExclusive(&g_headBufLock);
    g_headShareActive = back;
    g_headShareW = outW;
    g_headShareH = outH;
    g_headShareSide = side;
    g_headShareTop = top;
    ReleaseSRWLockExclusive(&g_headBufLock);
    g_headShareVer.fetch_add(1, std::memory_order_release);
    g_headContentValid = true;
    g_headContentKind = spriteKind;
    g_headContentSpriteVer = g_spriteVersion;
    g_headContentR = r;
    g_headContentDx = dx;
    g_headContentDy = dy;
    g_headContentLastBlurMs = blurStamp;
    g_headContentShadow = shadowOn;
    g_headContentShadowK = shadowK;
    g_headContentSide = side;
    g_headContentTop = top;
    g_headContentBot = bot;
    g_headContentW = outW;
    g_headContentH = outH;
    g_headContentTailN = tailN;
    g_headContentTailUsesBlur = tailUsesBlur;
    g_headContentTailBlurMs = tailBlurMs;
    g_headContentTailRounded = tailRounded;
    if (tailN > 0) memcpy(g_headContentTail, tail, (size_t)tailN * sizeof(HeadTailStamp));
#ifdef WAT_DIAG
    g_diagHeadUploadMs = QpcMs() - diagT0;
    DIAG("head_publish,t=%.3f,kind=%d,shadow=%d,tail=%d,rounded=%d,pad=%d,%d,%d,out=%d,%d,dur=%.3f",
         QpcMs(), spriteKind, shadowOn ? 1 : 0, tailN, tailRounded ? 1 : 0,
         side, top, bot, outW, outH, QpcMs() - diagT0);
#endif
    return true;
}

static void PublishHeadContent(const UINT32* sprite, int spriteKind, float r, float dx, float dy,
                               bool shadowOn) {
    PublishHeadContentEx(sprite, spriteKind, r, dx, dy, shadowOn, nullptr, 0,
                         nullptr, false, 0.0, true);
}

static int MakeRelativeTailStamps(HeadTailStamp* out, int cap) {
    int n = 0;
    for (int i = 0; i < g_stampN && n < cap; i++) {
        out[n].dx = g_stampList[i].x - g_curX;
        out[n].dy = g_stampList[i].y - g_curY;
        out[n].alpha = g_stampList[i].alpha;
        n++;
    }
    return n;
}

static void RememberLastTail(const HeadTailStamp* rel, int n, bool usesBlur) {
    if (n < 0) n = 0;
    if (n > STAMP_MAX_COPIES + 2) n = STAMP_MAX_COPIES + 2;
    if (n > 0) memcpy(g_lastTailStamps, rel, (size_t)n * sizeof(HeadTailStamp));
    g_lastTailN = n;
    g_lastTailUsesBlur = usesBlur;
}

static bool PublishHeadReuseLastTail(const UINT32* sprite, int spriteKind, float r, float dx,
                                     float dy, bool shadowOn, bool rounded) {
    bool usesBlur = g_lastTailUsesBlur && g_blurOut != nullptr;
    const UINT32* ts = usesBlur ? g_blurOut : g_sprite;
    return PublishHeadContentEx(sprite, spriteKind, r, dx, dy, shadowOn,
                                g_lastTailStamps, g_lastTailN, ts, usesBlur,
                                usesBlur ? g_lastCrispBitmapMs : 0.0, rounded);
}

// Pick the sprite/radius currently displayed by the hidden replacement head.
static const UINT32* GetCurrentHeadSprite(int* kind, float* r, float* dx, float* dy) {
    *kind = 0; *r = 0.0f; *dx = 0.0f; *dy = 0.0f;
    if (g_headBlendActive && !g_headBlendCrisp && g_headBlendR > 0.001f) {
        if (g_headBlurValid && g_headBlurSpriteVer == g_spriteVersion && g_headBlurOut) {
            *kind = 2; *r = g_headBlurRadius; *dx = g_headBlurDirX; *dy = g_headBlurDirY;
            return g_headBlurOut;
        }
        return g_sprite;
    }
    if (g_headDisplayedR > 0.001f && g_blurOut && g_crispValid && g_stampUseBlur) {
        *kind = 1; *r = g_crispBlurRadius; *dx = g_crispBlurDirX; *dy = g_crispBlurDirY;
        return g_blurOut;
    }
    return g_sprite;
}

static void SetHeadWantVisible(bool want) {
    bool prev = g_headWantVisible.exchange(want, std::memory_order_acq_rel);
    if (prev != want) {
#ifdef WAT_DIAG
        DIAG("head_visible,want=%d,wall=%lld,t=%.3f", want ? 1 : 0, WallMs(), QpcMs());
#endif
    }
}

static void RequestRaiseHeadTopmost() {
    g_headRaiseSeq.fetch_add(1, std::memory_order_release);
}

// Wait until TrackThread has applied the latest head content, shown the head
// window and (when requested) raised it above the trail overlays. Used right
// before hiding/showing the real window so both layers switch in the same
// compositor frame.
static bool WaitHeadReady(unsigned wantVer, unsigned wantRaise, double timeoutMs) {
    if (!g_headWindowReady.load(std::memory_order_acquire)) return false;
    double t0 = QpcMs();
    while (true) {
        bool want = g_headWantVisible.load(std::memory_order_acquire);
        bool shownOk = g_headShownAtomic.load(std::memory_order_acquire);
        if (!want) {
            if (!shownOk) return true;
        } else {
            bool verOk = g_headAppliedVer.load(std::memory_order_acquire) >= wantVer;
            bool raiseOk = !wantRaise || g_headRaiseApplied.load(std::memory_order_acquire) >= wantRaise;
            if (verOk && shownOk && raiseOk) return true;
        }
        if (QpcMs() - t0 >= timeoutMs) return false;
        Sleep(0);
    }
}

static void CopyTrailToBits(const RECT& local) {
    int l = local.left, t = local.top, r = local.right, b = local.bottom;
    if (l < 0) l = 0;
    if (t < 0) t = 0;
    if (r > g_cw) r = g_cw;
    if (b > g_ch) b = g_ch;
    if (r <= l || b <= t) return;
    for (int y = t; y < b; y++) {
        memcpy(g_bits + (size_t)y * g_cw + l, g_trail + (size_t)y * g_cw + l, (size_t)(r - l) * 4);
    }
}

static inline UINT32 Smooth3(UINT32 a, UINT32 b, UINT32 c) {
    UINT32 lo = (a & 0x00FF00FF) + (((b & 0x00FF00FF) << 1) & 0x01FE01FE) + (c & 0x00FF00FF);
    UINT32 hi = ((a >> 8) & 0x00FF00FF) + ((((b >> 8) & 0x00FF00FF) << 1) & 0x01FE01FE) +
                ((c >> 8) & 0x00FF00FF);
    return ((lo >> 2) & 0x00FF00FF) | (((hi >> 2) & 0x00FF00FF) << 8);
}

static void SmoothHJob(int part, int parts) {
    int l = g_jobSmoothLocal.left, t = g_jobSmoothLocal.top;
    int r = g_jobSmoothLocal.right, b = g_jobSmoothLocal.bottom;
    int w = r - l, h = b - t;
    if (w <= 0 || h <= 0) return;
    int y0 = t + h * part / parts;
    int y1 = t + h * (part + 1) / parts;
    __m128i zero = _mm_setzero_si128();
    for (int y = y0; y < y1; y++) {
        const UINT32* row = g_trail + (size_t)y * g_cw;
        UINT32* dst = g_smooth + (size_t)(y - t) * w;
        int x = 0;
        while (x + 4 <= w && (l + x < 1 || l + x + 4 >= g_cw)) {
            int cx = l + x;
            UINT32 a = cx > 0 ? row[cx - 1] : 0;
            UINT32 m = row[cx];
            UINT32 c = cx + 1 < g_cw ? row[cx + 1] : 0;
            dst[x] = Smooth3(a, m, c);
            x++;
        }
        for (; x + 4 <= w; x += 4) {
            int cx = l + x;
            if (cx < 1 || cx + 4 >= g_cw) break;
            __m128i a = _mm_loadu_si128((const __m128i*)(row + cx - 1));
            __m128i m = _mm_loadu_si128((const __m128i*)(row + cx));
            __m128i c = _mm_loadu_si128((const __m128i*)(row + cx + 1));
            __m128i alo = _mm_unpacklo_epi8(a, zero), ahi = _mm_unpackhi_epi8(a, zero);
            __m128i mlo = _mm_unpacklo_epi8(m, zero), mhi = _mm_unpackhi_epi8(m, zero);
            __m128i clo = _mm_unpacklo_epi8(c, zero), chi = _mm_unpackhi_epi8(c, zero);
            __m128i slo = _mm_add_epi16(_mm_add_epi16(alo, clo), _mm_slli_epi16(mlo, 1));
            __m128i shi = _mm_add_epi16(_mm_add_epi16(ahi, chi), _mm_slli_epi16(mhi, 1));
            __m128i out = _mm_packus_epi16(_mm_srli_epi16(slo, 2), _mm_srli_epi16(shi, 2));
            _mm_storeu_si128((__m128i*)(dst + x), out);
        }
        for (; x < w; x++) {
            int cx = l + x;
            UINT32 a = cx > 0 ? row[cx - 1] : 0;
            UINT32 m = row[cx];
            UINT32 c = cx + 1 < g_cw ? row[cx + 1] : 0;
            dst[x] = Smooth3(a, m, c);
        }
    }
}

static void SmoothVJob(int part, int parts) {
    int l = g_jobSmoothLocal.left, t = g_jobSmoothLocal.top;
    int r = g_jobSmoothLocal.right, b = g_jobSmoothLocal.bottom;
    int w = r - l, h = b - t;
    if (w <= 0 || h <= 0) return;
    int y0 = t + h * part / parts;
    int y1 = t + h * (part + 1) / parts;
    __m128i zero = _mm_setzero_si128();
    for (int y = y0; y < y1; y++) {
        const UINT32* up = y > t ? g_smooth + (size_t)(y - t - 1) * w : nullptr;
        const UINT32* mid = g_smooth + (size_t)(y - t) * w;
        const UINT32* dn = y + 1 < b ? g_smooth + (size_t)(y - t + 1) * w : nullptr;
        UINT32* row = g_bits + (size_t)y * g_cw + l;
        int x = 0;
        for (; x + 4 <= w; x += 4) {
            __m128i u = up ? _mm_loadu_si128((const __m128i*)(up + x)) : zero;
            __m128i m = _mm_loadu_si128((const __m128i*)(mid + x));
            __m128i d = dn ? _mm_loadu_si128((const __m128i*)(dn + x)) : zero;
            __m128i ulo = _mm_unpacklo_epi8(u, zero), uhi = _mm_unpackhi_epi8(u, zero);
            __m128i mlo = _mm_unpacklo_epi8(m, zero), mhi = _mm_unpackhi_epi8(m, zero);
            __m128i dlo = _mm_unpacklo_epi8(d, zero), dhi = _mm_unpackhi_epi8(d, zero);
            __m128i slo = _mm_add_epi16(_mm_add_epi16(ulo, dlo), _mm_slli_epi16(mlo, 1));
            __m128i shi = _mm_add_epi16(_mm_add_epi16(uhi, dhi), _mm_slli_epi16(mhi, 1));
            __m128i out = _mm_packus_epi16(_mm_srli_epi16(slo, 2), _mm_srli_epi16(shi, 2));
            _mm_storeu_si128((__m128i*)(row + x), out);
        }
        for (; x < w; x++) {
            row[x] = Smooth3(up ? up[x] : 0, mid[x], dn ? dn[x] : 0);
        }
    }
}

// Copies the trail into the output bitmap with a light 5-tap smoothing pass
// so fading copies blend into a continuous gradient instead of visible bands.
static void SmoothTrailToBits(const RECT& local) {
    int w = local.right - local.left, h = local.bottom - local.top;
    if (w <= 0 || h <= 0) return;
    int n = w * h;
    if (n > g_smoothCap) {
        UINT32* ns = (UINT32*)realloc(g_smooth, (size_t)n * 4);
        if (!ns) {
            CopyTrailToBits(local);
            return;
        }
        g_smooth = ns;
        g_smoothCap = n;
    }
    g_jobSmoothLocal = local;
    RunParallel(SmoothHJob);
    RunParallel(SmoothVJob);
}

static void ZeroBitsLocal(const RECT& local) {
    int l = local.left < 0 ? 0 : local.left;
    int t = local.top < 0 ? 0 : local.top;
    int r = local.right > g_cw ? g_cw : local.right;
    int b = local.bottom > g_ch ? g_ch : local.bottom;
    if (r <= l || b <= t) return;
    for (int y = t; y < b; y++) {
        memset(g_bits + (size_t)y * g_cw + l, 0, (size_t)(r - l) * 4);
    }
}

// Keep the trail directly below the dragged window in the Z order. The real
// window then masks its own live area even while it moves between trail
// updates, so slow panning cannot leave a transparent gap at its edge.
static void PlaceOverlayBehindActive() {
    if (g_monOvN <= 0 || !g_activeHwnd || !g_shown) return;
    if (!IsWindow(g_activeHwnd)) return;
    if (g_overlayBehindHwnd == g_activeHwnd) return;
    for (int i = 0; i < g_monOvN; i++) {
        MonOverlay& m = g_monOv[i];
        if (!m.hwnd || !m.shown) continue;
        if (GetWindow(m.hwnd, GW_HWNDPREV) == g_activeHwnd) continue;
        SetWindowPos(m.hwnd, g_activeHwnd, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    g_overlayBehindHwnd = g_activeHwnd;
}

static bool SetOverlayCaptureExcluded(bool on) {
    if (g_monOvN <= 0) return false;
    if (on == g_overlayExcluded) return on ? true : false;
    bool any = false;
    for (int i = 0; i < g_monOvN; i++) {
        MonOverlay& m = g_monOv[i];
        if (!m.hwnd) continue;
        any = true;
        SetWindowDisplayAffinity(m.hwnd, on ? 0x11u : 0u);
    }
    if (!any) return false;
    g_overlayExcluded = on;
    return g_overlayExcluded;
}

static void PerformLiveRefresh(double deadline) {
    (void)deadline;
    // Live screen-content recapture during a drag is intentionally disabled:
    // GDI screen BitBlt takes 10-20 ms under load and competes with DWM/GPU
    // composition, causing visible frame stalls. The drag-start / crossing
    // sprite is the motion-blur source; window content is static during a
    // typical titlebar drag, and hidden mode never used live refresh anyway.
}

static void PumpLiveAsync() {
    // No periodic live capture (see PerformLiveRefresh).
}

static void UpdateTrailBlur();
static void UpdateHeadBlend(double nowMs, float trailR, bool trailUsesBlur);
static bool Present(const RECT& dirtyLocal, bool sync) {
    if (g_monOvN <= 0 || !g_memDc || !g_dib || !g_bits) return false;
    RECT d = dirtyLocal;
    if (d.left < 0) d.left = 0;
    if (d.top < 0) d.top = 0;
    if (d.right > g_cw) d.right = g_cw;
    if (d.bottom > g_ch) d.bottom = g_ch;
    if (IsEmpty(d)) return false;
    if (g_renderStartMs > 0) {
        double comp = QpcMs() - g_renderStartMs;
        g_renderStartMs = 0;
        if (comp > 0.1 && comp < 100.0) {
            g_renderComputeEma = g_renderComputeEma * 0.75 + comp * 0.25;
        }
    }
    RECT dirtyScreen = {d.left + g_canvas.left, d.top + g_canvas.top,
                        d.right + g_canvas.left, d.bottom + g_canvas.top};
    double paceWaitMs = 0;
    bool fadePace = g_fadingOut || g_trailAging;
    g_framePaceWaitMs = paceWaitMs;
    g_lastPresented = true;
    LARGE_INTEGER dq0, dq1, dq2;
    QueryPerformanceCounter(&dq0);
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    int okCount = 0, updatedCount = 0;
    bool hadFullShow = false;
    bool raisedTop = false;
#ifdef WAT_DIAG
    double diagCopyMs = 0.0, diagUlwMs = 0.0;
    int diagMons = 0, diagFull = 0;
#endif
    for (int i = 0; i < g_monOvN; i++) {
        MonOverlay& m = g_monOv[i];
        if (!m.hwnd || !m.hdc || !m.bits || m.w <= 0 || m.h <= 0) continue;
        if (!m.shown) {
            hadFullShow = true;
            RECT ov;
            if (!IntersectRect(&ov, &g_canvas, &m.mon)) continue;
#ifdef WAT_DIAG
            double c0 = QpcMs();
#endif
            memset(m.bits, 0, (size_t)m.w * (size_t)m.h * 4);
            int cw = ov.right - ov.left, ch = ov.bottom - ov.top;
            if (cw > 0 && ch > 0 && g_bits) {
                for (int y = 0; y < ch; y++) {
                    memcpy(m.bits + (size_t)(ov.top - m.mon.top + y) * m.w + (ov.left - m.mon.left),
                           g_bits + (size_t)(ov.top - g_canvas.top + y) * g_cw + (ov.left - g_canvas.left),
                           (size_t)cw * 4);
                }
            }
#ifdef WAT_DIAG
            double c1 = QpcMs();
            diagCopyMs += c1 - c0;
#endif
            RECT md = {0, 0, m.w, m.h};
            POINT dst = {m.mon.left, m.mon.top};
            POINT src = {0, 0};
            SIZE size = {m.w, m.h};
            UPDATELAYEREDWINDOWINFO u = {sizeof(u), nullptr, &dst, &size, m.hdc, &src, 0, &bf, ULW_ALPHA, &md};
            BOOL ok = UpdateLayeredWindowIndirect(m.hwnd, &u);
#ifdef WAT_DIAG
            double c2 = QpcMs();
            diagUlwMs += c2 - c1;
            diagMons++;
            diagFull++;
#endif
            updatedCount++;
            if (ok) {
                okCount++;
                if (g_topmostTrail) SetWindowDisplayAffinity(m.hwnd, 0x11u);
                else if (g_overlayExcluded) SetWindowDisplayAffinity(m.hwnd, 0u);
                SetWindowPos(m.hwnd, (g_topmostTrail || g_restoreHoldActive) ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
                if (g_topmostTrail || g_restoreHoldActive) raisedTop = true;
                m.shown = true;
            }
        } else {
            RECT mds, mdc;
            if (!IntersectRect(&mds, &dirtyScreen, &m.mon)) continue;
            if (!IntersectRect(&mdc, &mds, &g_canvas)) continue;
            int cw = mdc.right - mdc.left, ch = mdc.bottom - mdc.top;
            if (cw <= 0 || ch <= 0) continue;
#ifdef WAT_DIAG
            double c0 = QpcMs();
#endif
            for (int y = 0; y < ch; y++) {
                memcpy(m.bits + (size_t)(mdc.top - m.mon.top + y) * m.w + (mdc.left - m.mon.left),
                       g_bits + (size_t)(mdc.top - g_canvas.top + y) * g_cw + (mdc.left - g_canvas.left),
                       (size_t)cw * 4);
            }
#ifdef WAT_DIAG
            double c1 = QpcMs();
            diagCopyMs += c1 - c0;
#endif
            RECT md = {mdc.left - m.mon.left, mdc.top - m.mon.top,
                       mdc.right - m.mon.left, mdc.bottom - m.mon.top};
            POINT dst = {m.mon.left, m.mon.top};
            POINT src = {0, 0};
            SIZE size = {m.w, m.h};
            UPDATELAYEREDWINDOWINFO u = {sizeof(u), nullptr, &dst, &size, m.hdc, &src, 0, &bf, ULW_ALPHA, &md};
            BOOL ok = UpdateLayeredWindowIndirect(m.hwnd, &u);
#ifdef WAT_DIAG
            double c2 = QpcMs();
            diagUlwMs += c2 - c1;
            diagMons++;
#endif
            updatedCount++;
            if (ok) okCount++;
        }
    }
    QueryPerformanceCounter(&dq1);
    BOOL ok = okCount > 0;
#ifdef WAT_DIAG
    g_diagPresCopyMs = diagCopyMs;
    g_diagPresUlwMs = diagUlwMs;
    g_diagPresMons = diagMons;
    g_diagPresFull = diagFull;
    DIAG("trail_present,t=%.3f,fade=%d,aging=%d,q=%d,paceQ=%d,T=%.3f,wait=%.3f,ulw=%.3f,ok=%d,hidden=%d,wall=%lld,mons=%d,full=%d,copy=%.3f,ulwmax=%.3f",
         (double)(dq0.QuadPart - g_start.QuadPart) * 1000.0 / (double)g_freq.QuadPart,
         g_fadingOut ? 1 : 0, g_trailAging ? 1 : 0, FadePacingActive() ? 1 : g_paceTicks,
         g_paceTicks, g_tickPeriodMs, paceWaitMs,
         (double)(dq1.QuadPart - dq0.QuadPart) * 1000.0 / (double)g_freq.QuadPart,
         ok ? 1 : 0, g_realHidden ? 1 : 0, WallMs(),
         diagMons, diagFull, diagCopyMs, diagUlwMs);
#endif
    if (!ok) return false;
    g_shown = true;
    if (g_topmostTrail) {
        for (int i = 0; i < g_monOvN; i++) {
            MonOverlay& m = g_monOv[i];
            if (!m.hwnd || !m.shown) continue;
            DWORD ex = (DWORD)GetWindowLongPtrW(m.hwnd, GWL_EXSTYLE);
            if (!(ex & WS_EX_TOPMOST)) {
                SetWindowPos(m.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
                raisedTop = true;
            }
        }
    } else if (!g_realHidden && !g_restoreHoldActive) {
        PlaceOverlayBehindActive();
    }
    if (raisedTop && g_headWantVisible.load(std::memory_order_acquire)) {
        // The head window must stay above the trail overlay while it covers
        // the real window.
        RequestRaiseHeadTopmost();
    }
    // Align the next trail update with the desktop compositor's refresh.
    // During fade-out, avoid blocking in DwmFlush (under heavy GPU load it
    // can sleep for 20-30+ ms and collapse a short fade to one step); instead
    // PaceWaitBeforeRender schedules unblocked presentations at the measured
    // display tick interval.
    // Active updates are paced by an explicit deadline like the working
    // pointer/drag trails; blocking in DwmFlush here stacked compositor waits
    // on top of render work and made the trail present in coarse steps.
    QueryPerformanceCounter(&dq2);
#ifdef WAT_DIAG
    if (fadePace) {
        DIAG("trail_flush,t=%.3f,ulw=%.3f,flush=%.3f,T=%.3f,updEst=%.3f,ema=%.3f",
             (double)(dq2.QuadPart - g_start.QuadPart) * 1000.0 / (double)g_freq.QuadPart,
             (double)(dq1.QuadPart - dq0.QuadPart) * 1000.0 / (double)g_freq.QuadPart,
             (double)(dq2.QuadPart - dq1.QuadPart) * 1000.0 / (double)g_freq.QuadPart,
             g_tickPeriodMs, g_updateDurEstMs, g_renderComputeEma);
    }
#endif
    if (sync && g_activeSession && fadePace) {
        double updMs = (double)(dq1.QuadPart - dq0.QuadPart) * 1000.0 / (double)g_freq.QuadPart;
        if (!hadFullShow && updMs < 100.0) {
            double cap = g_tickPeriodMs * 0.8;
            if (cap > 0.2 && updMs > cap) updMs = cap;
            g_updateDurEstMs = g_updateDurEstMs <= 0 ? updMs : (g_updateDurEstMs * 0.75 + updMs * 0.25);
        }
        g_paceAnchor = QpcMs();
        g_paceFrameIdx = 1;
        g_paceHighCount = g_paceLowCount = 0;
        g_renderStartMs = 0;
        return true;
    }
    if (sync && g_activeSession) {
        double ret = QpcMs();
        double tAfterUpdate = (double)(dq1.QuadPart - g_start.QuadPart) * 1000.0 / (double)g_freq.QuadPart;
        double updMs = (double)(dq1.QuadPart - dq0.QuadPart) * 1000.0 / (double)g_freq.QuadPart;
        if (!hadFullShow && updMs < 100.0) {
            double cap = g_tickPeriodMs * 0.8;
            if (cap > 0.2 && updMs > cap) updMs = cap;
            g_updateDurEstMs = g_updateDurEstMs <= 0 ? updMs : (g_updateDurEstMs * 0.75 + updMs * 0.25);
        }
        if (g_paceFrameIdx == 0) {
            g_paceAnchor = ret;
            g_paceFrameIdx = 1;
        } else {
            double oldAnchor = g_paceAnchor;
            double rawWork = tAfterUpdate - oldAnchor - paceWaitMs - g_prePaceWaitMs;
            if (rawWork < 0) rawWork = 0;
            double cycle = ret - oldAnchor;
            g_paceAnchor = ret;
            g_paceFrameIdx++;
            double T = g_tickPeriodMs;
            if (T > 0.2) {
                double sample = rawWork;
                if (g_paceWorkMs > 0) {
                    double cap = g_paceWorkMs * 3.0 + 5.0;
                    if (sample > cap) sample = cap;
                }
                g_paceWorkMs = g_paceWorkMs <= 0 ? sample : (g_paceWorkMs * 0.75 + sample * 0.25);
                double safety = 0.7 + 0.08 * T;
                int req = (int)ceil((g_paceWorkMs + safety) / T);
                if (req < 1) req = 1;
                if (req > 8) req = 8;
                int oldQ = g_paceTicks;
                if (g_paceFrameIdx <= 3) {
                    if (req > g_paceTicks + 1) req = g_paceTicks + 1;
                    if (req < g_paceTicks - 1) req = g_paceTicks - 1;
                    g_paceTicks = req;
                    g_paceHighCount = g_paceLowCount = 0;
                } else if (req > g_paceTicks) {
                    g_paceLowCount = 0;
                    if (++g_paceHighCount >= 2) {
                        g_paceTicks++;
                        g_paceHighCount = 0;
                    }
                } else if (req < g_paceTicks) {
                    g_paceHighCount = 0;
                    if (++g_paceLowCount >= 8) {
                        g_paceTicks--;
                        g_paceLowCount = 0;
                    }
                } else {
                    g_paceHighCount = g_paceLowCount = 0;
                }
                if (g_paceTicks != oldQ) {
                }
            }
        }
    }
    return true;
}

static void PaceWaitBeforeRender() {
    g_prePaceWaitMs = 0;
    g_blurDeferredThisFrame = false;
    if (!g_fadingOut && !g_trailAging) {
        // Schedule the START of trail stamping so the ULW submit lands at the
        // same compositor tick multiple. Waiting here (before RenderFrame
        // reads the path/current window) keeps the snapshot-to-presentation
        // gap to just the cheap stamp+submit work, eliminating the detached
        // trail/blur cloud caused by rendering early and waiting inside
        // Present(). Live capture and crisp updates use this wait slack.
        double deadline = g_activeNextRenderMs;
        if (g_activeSession && g_paceAnchor > 0 && g_paceFrameIdx > 0 && g_tickPeriodMs > 0.2) {
            double T = g_tickPeriodMs;
            int q = g_paceTicks;
            if (q < 1) q = 1;
            // g_paceAnchor is the completion time of the previous ULW.
            // Present the next trail exactly q display ticks later: start the
            // ULW one update-duration before that tick boundary so it lands
            // on the compositor tick, and start stamping one build-estimate
            // earlier so the path snapshot is fresh at submission time.
            double targetOffset = (double)q * T - g_updateDurEstMs;
            double minOff = 0.20 * T;
            if (targetOffset < minOff) targetOffset = minOff;
            double ulwDeadline = g_paceAnchor + targetOffset;
            double buildEst = g_renderComputeEma + 0.6;
            deadline = ulwDeadline - buildEst;
        }
        double now = QpcMs();
        if (deadline <= 0.0 || deadline <= now + 0.15) return;
        double waitBegan = now;
        g_inPaceWait = true;
        g_curPaceDeadline = deadline;
#ifdef WAT_DIAG
        int diagLoops = 0;
        double diagLiveMs = 0.0, diagBlurMs = 0.0;
#endif
        while (true) {
            now = QpcMs();
            double rem = deadline - now;
            if (rem <= 0.25) break;
#ifdef WAT_DIAG
            double dl0 = QpcMs();
#endif
            PerformLiveRefresh(deadline);
#ifdef WAT_DIAG
            double dl1 = QpcMs(); diagLiveMs += dl1 - dl0;
            double db0 = QpcMs();
#endif
            g_skipHeadBlendUpdate = true;
            UpdateTrailBlur();
            g_skipHeadBlendUpdate = false;
            if (!g_headBlendFramePrepared) {
                UpdateHeadBlend(QpcMs(), g_lastTrailR, g_lastTrailUsesBlur);
                g_headBlendFramePrepared = true;
            }
#ifdef WAT_DIAG
            double db1 = QpcMs(); diagBlurMs += db1 - db0;
            diagLoops++;
#endif
            now = QpcMs();
            if (now >= deadline - 0.25) break;
            double slice = now + (rem > 2.0 ? 1.5 : rem - 0.25);
            if (slice > deadline) slice = deadline;
            PreciseWaitUntil(slice);
        }
        PreciseWaitUntil(deadline);
        g_inPaceWait = false;
        double waitEnd = QpcMs();
        g_prePaceWaitMs = waitEnd - waitBegan;
#ifdef WAT_DIAG
        if (g_activeSession) {
            DIAG("pace_wait,t=%.3f,dur=%.3f,over=%.3f,loops=%d,live=%.3f,blur=%.3f,deadline=%.3f,anchor=%.3f,q=%d,T=%.3f",
                 waitEnd, g_prePaceWaitMs, waitEnd - deadline, diagLoops, diagLiveMs, diagBlurMs,
                 deadline, g_paceAnchor, g_paceTicks, g_tickPeriodMs);
        }
#endif
        return;
    }
    if (g_paceAnchor <= 0 || g_paceFrameIdx <= 0 || g_tickPeriodMs <= 0.2) return;
    double T = g_tickPeriodMs;
    if (g_fadingOut || g_trailAging) {
        if (T < 1.0 || T > 120.0) T = 8.0;
        double startAt = g_paceAnchor + T - g_updateDurEstMs - g_renderComputeEma - 0.9;
        double now = QpcMs();
        if (startAt <= now + 0.15) return;
        double waitBegan = now;
        while (true) {
            now = QpcMs();
            double rem = startAt - now;
            if (rem <= 0.25) break;
            double slice = now + (rem > 3.0 ? 2.0 : rem - 0.25);
            if (slice > startAt) slice = startAt;
            PreciseWaitUntil(slice);
        }
        g_prePaceWaitMs = QpcMs() - waitBegan;
        return;
    }
    int q = g_paceTicks;
    double targetOffset = ((double)q - 0.62) * T - g_updateDurEstMs;
    double deadlineUpdate = g_paceAnchor + targetOffset;
    double startAt = deadlineUpdate - g_renderComputeEma - 0.9;
    double now = QpcMs();
    if (startAt <= now + 0.15) return;
    double waitBegan = now;
    while (true) {
        now = QpcMs();
        double rem = startAt - now;
        if (rem <= 0.25) break;
        PerformLiveRefresh(deadlineUpdate);
        g_skipHeadBlendUpdate = true;
        UpdateTrailBlur();
        g_skipHeadBlendUpdate = false;
        if (!g_headBlendFramePrepared) {
            UpdateHeadBlend(QpcMs(), g_lastTrailR, g_lastTrailUsesBlur);
            g_headBlendFramePrepared = true;
        }
        now = QpcMs();
        if (now >= startAt - 0.25) break;
        double slice = now + (rem > 3.0 ? 2.0 : rem - 0.25);
        if (slice > startAt) slice = startAt;
        PreciseWaitUntil(slice);
    }
    PreciseWaitUntil(startAt);
    g_prePaceWaitMs = QpcMs() - waitBegan;
}

static RECT ScreenToLocal(const RECT& screen) {
    RECT r = {screen.left - g_canvas.left, screen.top - g_canvas.top,
              screen.right - g_canvas.left, screen.bottom - g_canvas.top};
    return r;
}

// ---- session logic ----

static bool IsValidMoveWindow(HWND hwnd) {
    if (!hwnd || IsOverlayWindow(hwnd) || !IsWindow(hwnd)) return false;
    bool hiddenTarget = g_realHidden && hwnd == g_realHiddenHwnd;
    if (!hiddenTarget && (!IsWindowVisible(hwnd) || IsIconic(hwnd))) return false;
    if (hiddenTarget && IsIconic(hwnd)) return false;
    wchar_t cls[64];
    int n = GetClassNameW(hwnd, cls, 64);
    if (n > 0) {
        if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0)
            return false;
    }
    return true;
}

// Declarations for helper functions defined after RenderFrame.
static void EndSession();
static void BeginFadeOut(LONGLONG now);
static void StartTrailFade(LONGLONG now);
static void BeginReleaseDefocus();
static void FinishReleaseDefocus(LONGLONG now);
static double MeasureTrailPathSpeed(LONGLONG now, double* outStraight);

static void UpdateFrameGap() {
    g_gap = 0; // pacing is handled by the vblank-locked scheduler in Present()
}

static void ApplyMonitorTick(HMONITOR mon, bool allowReset) {
    int hz = RefreshRate(mon);
    if (hz < 24) hz = 60;
    double T = 1000.0 / (double)hz;
    if (T < 2.0) T = 2.0;
    if (T > 120.0) T = 120.0;
    if (fabs(T - g_tickPeriodMs) > 0.25) {
        g_tickPeriodMs = T;
        if (allowReset) {
            g_paceAnchor = 0;
            g_paceFrameIdx = 0;
            g_paceWorkMs = 0;
            g_paceHighCount = g_paceLowCount = 0;
            g_paceTicks = 1;
        }
    }
    g_tickMeasuredAtMs = QpcMs();
}

static void UpdateMonitorAndSpeed(const RECT* extRect) {
    POINT pt = {(extRect->left + extRect->right) / 2, (extRect->top + extRect->bottom) / 2};
    POINT cp;
    if (GetCursorPos(&cp)) pt = cp;
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!g_mon || mon != g_mon) {
        g_mon = mon;
        g_pxPerCm = PxPerCmAt(pt);
        int hz = RefreshRate(mon);
        if (hz < 24) hz = 60;
        g_activeGapMs = 500.0 / (double)hz;
        if (g_activeGapMs < 2.0) g_activeGapMs = 2.0;
        UpdateFrameGap();
        // Match the pacing tick to the refresh rate of the monitor the window
        // is actually on (mixed 60 Hz + 120 Hz desktops). A noisy DwmFlush
        // estimate could mis-pace 60 Hz content at the 120 Hz monitor's rate.
        ApplyMonitorTick(mon, true);
    }
}

static double EdgeStepDist(const Sample& a, const Sample& b) {
    // Use the window origin displacement only. On a monitor/DPI crossing the
    // window size changes by 25%+, and including the right/bottom edge delta
    // would inject a huge fake motion step into path speed / hide detection.
    double dx = (double)b.x - a.x;
    double dy = (double)b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

// Update the smoothed window velocity vector from a changed position sample.
// Must be called with g_histLock held. A long gap means a fresh motion burst
// (e.g. first movement of a drag), so seed directly instead of ramping from
// the stale direction; otherwise blend step velocities with a ~26 ms EMA.
static void UpdateVelocityLocked(int px, int py, LONGLONG pt, int x, int y, LONGLONG now) {
    if (now <= pt) return;
    double dtMs = (double)(now - pt);

    if (dtMs > 80.0) {
        double useDt = dtMs < 4.0 ? 4.0 : dtMs;
        g_velX = (double)(x - px) * 1000.0 / useDt;
        g_velY = (double)(y - py) * 1000.0 / useDt;
    } else {
        double useDt = dtMs < 1.0 ? 1.0 : dtMs;
        double stepX = (double)(x - px) * 1000.0 / useDt;
        double stepY = (double)(y - py) * 1000.0 / useDt;
        double alpha = 1.0 - exp(-dtMs / BLUR_VEL_TAU_MS);
        g_velX += (stepX - g_velX) * alpha;
        g_velY += (stepY - g_velY) * alpha;
    }
    g_velLastT = now;
}

static void AppendHistorySample(int x, int y, int w, int h, LONGLONG now, double nowD) {
    if (g_histTransitionGuard.load(std::memory_order_relaxed)) return;
    AcquireSRWLockExclusive(&g_histLock);
    if (g_histN > 0 && nowD < g_hist[g_histN - 1].td) nowD = g_hist[g_histN - 1].td;
    bool had = g_histN > 0;
    bool changed = !had || g_hist[g_histN - 1].x != x || g_hist[g_histN - 1].y != y ||
                   g_hist[g_histN - 1].w != w || g_hist[g_histN - 1].h != h;
    // TrackThread records the high-frequency samples, so the live "last
    // movement" timestamp must be refreshed here as well; otherwise
    // RecordSample often sees no change and hideWhenFast falsely thinks the
    // drag stopped after HIDE_STOP_MS.
    if (changed) g_lastMove = now;
    if (changed && !g_crossGuard.load(std::memory_order_relaxed)) {
        // Update velocity on every distinct position change using the last
        // distinct change timestamp, independent of duplicate history rows.
        // After a DPI-crossing guard, re-seed the reference position without
        // feeding the reshape pause into the velocity average.
        bool reseed = g_velReseed.exchange(false, std::memory_order_relaxed);
        if (!reseed && g_velHavePos) {
            UpdateVelocityLocked(g_velPosX, g_velPosY, g_velPosT, x, y, now);
        }
        g_velPosX = x;
        g_velPosY = y;
        g_velPosT = now;
        g_velHavePos = true;
        g_velLastT = now;
        g_velLastTd = nowD;
    }
    // Append every distinct position change, even when two changes land in the
    // same integer millisecond, so rapid back-and-forth micro-movements are
    // preserved as separate path turns. Sub-ms td keeps their durations exact.
    bool append = !had || changed || (nowD - g_hist[g_histN - 1].td >= 2.0);
    if (append) {
#ifdef WAT_DIAG
        if (changed && had) {
            Sample ns = {x, y, w, h, (LONGLONG)nowD, nowD};
            double jump = EdgeStepDist(g_hist[g_histN - 1], ns);
            if (jump > 400.0 || nowD < g_hist[g_histN - 1].td) {
                DIAG("hist_jump,src=append,jump=%.1f,prev=%d,%d,%d,%d,%.3f,new=%d,%d,%d,%d,%.3f,t=%.3f",
                     jump, g_hist[g_histN - 1].x, g_hist[g_histN - 1].y, g_hist[g_histN - 1].w, g_hist[g_histN - 1].h, g_hist[g_histN - 1].td,
                     x, y, w, h, nowD, (double)now);
            }
        }
#endif
        LONGLONG sampleT = (LONGLONG)nowD;
        if (had && sampleT < g_hist[g_histN - 1].t) sampleT = g_hist[g_histN - 1].t;
        if (g_histN == MAX_SAMPLES) {
            memmove(g_hist, g_hist + 1, (MAX_SAMPLES - 1) * sizeof(Sample));
            g_histN--;
        }
        g_hist[g_histN++] = {x, y, w, h, sampleT, nowD};
    }
    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    double keep = (double)trailMs * 2.8 + 16.0;
    if (keep < SHOW_WINDOW_MS + 8.0) keep = SHOW_WINDOW_MS + 8.0;
    int drop = 0;
    while (g_histN - drop > 1 && nowD - g_hist[drop].td > keep) drop++;
    if (drop) {
        memmove(g_hist, g_hist + drop, (size_t)(g_histN - drop) * sizeof(Sample));
        g_histN -= drop;
    }
    ReleaseSRWLockExclusive(&g_histLock);
}

static bool PollCursorMoved(LONGLONG now) {
    POINT cp;
    if (!GetCursorPos(&cp)) return false;
    if (!g_haveCursorPos) {
        g_haveCursorPos = true;
        g_lastCursorX = cp.x;
        g_lastCursorY = cp.y;
        return false;
    }
    if (cp.x != g_lastCursorX || cp.y != g_lastCursorY) {
        g_lastCursorX = cp.x;
        g_lastCursorY = cp.y;
        return true;
    }
    (void)now;
    return false;
}

static bool RecordSampleGapStalled(LONGLONG gap) {
    // Normal RecordSample cadence includes one paced render interval. Treat a
    // longer gap (including the documented 70-82 ms ULW/presentation stalls)
    // as untrusted time rather than as evidence that the drag stopped.
    double allowed = 45.0;
    double t = g_tickPeriodMs;
    if (t < 1.0 || t > 120.0) t = 16.667;
    int q = g_paceTicks > 0 ? g_paceTicks : 1;
    double paced = (double)q * t + 20.0;
    if (paced > allowed) allowed = paced;
    return gap > (LONGLONG)allowed;
}

static void RecordSample(int x, int y, int w, int h, LONGLONG now) {
    bool cursorMoved = PollCursorMoved(now);
    LONGLONG recordGap = g_lastRecordSampleTime > 0 ? now - g_lastRecordSampleTime : 0;
    g_lastRecordSampleTime = now;
    bool loopStalled = recordGap > 0 && RecordSampleGapStalled(recordGap);
    AcquireSRWLockExclusive(&g_histLock);
    bool hadSample = g_histN > 0;
    bool changed = !hadSample || g_hist[g_histN - 1].x != x || g_hist[g_histN - 1].y != y ||
                   g_hist[g_histN - 1].w != w || g_hist[g_histN - 1].h != h;
    if (changed || cursorMoved || loopStalled) g_lastMove = now;
    if (changed || cursorMoved) {
        g_lastMotionTime = now;
    } else if (loopStalled && !g_trailAging && !g_fadingOut) {
        // Only delay the START of a stationary fade across an untrusted stall.
        // If a fade is already running, a stall must not look like resumed motion.
        g_lastMotionTime = now;
    }
    if (loopStalled) g_hideSlowSince = 0;
#ifdef WAT_DIAG
    if (loopStalled) {
        DIAG("transition_stall_guard,gap=%.1f,cursorMoved=%d,t=%.3f,wall=%lld",
             (double)recordGap, cursorMoved ? 1 : 0, (double)now, WallMs());
    }
#endif

    // TrackThread (AppendHistorySample) is the sole history writer while a
    // session is active. A second RenderThread fallback writer used a stale
    // loop timestamp for the rectangle it read, inserting same-millisecond /
    // out-of-order samples that made the velocity estimate gap and spike.

    if (g_spriteW > 0 && g_spriteH > 0) {
        RECT ext = {x, y, x + g_spriteW, y + g_spriteH};
        UpdateMonitorAndSpeed(&ext);
    }

    // Speed over the trail window and over the last few ms, like the pointer/drag trail.
    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    double histNow = QpcMs();
    int j = g_histN - 1;
    while (j > 0 && histNow - g_hist[j - 1].td <= SHOW_WINDOW_MS) j--;
    int first = g_histN - 1;
    while (first > 0 && histNow - g_hist[first - 1].td <= trailMs) first--;
    double path = 0, recentPath = 0;
    for (int i = first + 1; i < g_histN; i++) {
        path += EdgeStepDist(g_hist[i - 1], g_hist[i]);
    }
    for (int i = j + 1; i < g_histN; i++) {
        recentPath += EdgeStepDist(g_hist[i - 1], g_hist[i]);
    }
    double dt = g_histN > 1 ? g_hist[g_histN - 1].td - g_hist[first].td : 0.0;
    double speed = dt >= 4.0 ? path * 1000.0 / dt : 0.0;
    double recentDt = histNow - g_hist[j].td;
    double recentSpeed = recentDt >= 4.0 ? recentPath * 1000.0 / recentDt : 0.0;
    // Hide-when-fast uses a shorter path window than the visual trail so a
    // stop is noticed promptly instead of staying hidden on stale 75 ms motion
    // history (which caused 200-467 ms restore latency and rest-state blinks).
    int hf = g_histN - 1;
    while (hf > 0 && histNow - g_hist[hf - 1].td <= 36.0) hf--;
    double hidePath = 0;
    for (int i = hf + 1; i < g_histN; i++) hidePath += EdgeStepDist(g_hist[i - 1], g_hist[i]);
    double hideDt = g_histN > 1 ? g_hist[g_histN - 1].td - g_hist[hf].td : 0.0;
    double hideSpeedCur = hideDt >= 4.0 ? hidePath * 1000.0 / hideDt : speed;

    bool hideWhenFast = g_hideWhenFast.load(std::memory_order_relaxed) != 0;
    int hideSpeed = g_hideSpeed.load(std::memory_order_relaxed);
    bool fadeActive = g_fadingOut || (g_trailAging && g_lastMotionTime <= g_fadeStart);
    if (g_releaseDefocus) {
        // Button released while the replacement was still blurred: keep the
        // head visible while it eases to crisp over the already-shown real
        // window (target radius becomes 0 because g_releaseDefocus is set).
        g_hideWanted = true;
        g_hideSlowSince = 0;
    } else if (!hideWhenFast) {
        g_hideWanted = false;
        g_hideRestoreSlow = false;
    } else if (fadeActive) {
        // A release or stationary fade is in progress; stale trailMs speed
        // history must not re-request hiding until actual motion resumes.
        g_hideWanted = false;
        g_hideRestoreSlow = false;
        g_hideSlowSince = 0;
    } else if (now < g_hideSuppressUntil) {
        // Keep the real window visible during/just after a resize or monitor
        // crossing so rapid left/right flicks cannot cycle hide/restore while
        // Windows changes the window's DPI.
        g_hideWanted = false;
        g_hideRestoreSlow = false;
        g_hideSlowSince = 0;
    } else {
        bool stopped = hadSample && now - g_lastMove > HIDE_STOP_MS;
        if (stopped) {
            // Stop detection takes precedence over stale speed history: while
            // truly stationary the trailMs history still contains pre-stop
            // motion. Clearing hideWanted lets the head radius (already
            // decaying from the velocity estimator) finish to crisp and hand
            // off to the real window.
            if (g_hideWanted) {
#ifdef WAT_DIAG
                DIAG("hide_wanted_off,t=%.3f,reason=stopped,lastMoveAge=%lld,cursorMoved=%d,hidden=%d,wall=%lld",
                     (double)now, (long long)(now - g_lastMove), cursorMoved ? 1 : 0,
                     g_realHidden ? 1 : 0, WallMs());
#endif
                g_hideWanted = false;
            }
            g_hideRestoreSlow = false;
            g_hideSlowSince = 0;
        } else if (hideSpeed <= 0) {
            if (!g_hideWanted) {
#ifdef WAT_DIAG
                DIAG("hide_wanted_on,t=%.3f,speed=0,reason=threshold0,wall=%lld", (double)now, WallMs());
#endif
            }
            g_hideWanted = true;
            g_hideRestoreSlow = false;
            g_lastFast = now;
            g_hideSlowSince = 0;
        } else if (dt >= 8) {
            double hidePx = hideSpeed * g_pxPerCm;
            bool rehideAllowed = (g_lastRestoreTime == 0 || now - g_lastRestoreTime >= HIDE_REHIDE_GUARD_MS);
            double hideOnPx = hidePx;
            if (!g_hideWanted && g_lastRestoreTime != 0 &&
                (g_hideRestoreSlow || now - g_lastRestoreTime < HIDE_REHIDE_BOOST_MS)) {
                hideOnPx = hidePx * HIDE_REHIDE_BOOST_FACTOR;
            }
            if (hideSpeedCur > hideOnPx) {
                if (!g_hideWanted && rehideAllowed) {
#ifdef WAT_DIAG
                    DIAG("hide_wanted_on,t=%.3f,speed=%.1f,hidePx=%.1f,pxPerCm=%.2f,wall=%lld", (double)now, hideSpeedCur, hidePx, g_pxPerCm, WallMs());
#endif
                    g_hideWanted = true;
                    g_hideRestoreSlow = false;
                    g_lastFast = now;
                    g_hideSlowSince = 0;
                } else if (g_hideWanted) {
                    g_lastFast = now;
                    g_hideSlowSince = 0;
                } else {
                    // Restore->rehide guard active: stay visible through a
                    // brief slow turnaround instead of flashing hidden/visible.
                    g_hideSlowSince = 0;
                }
            } else if (g_hideWanted && hideSpeedCur < hidePx * 0.80) {
                if (g_hideSlowSince == 0) g_hideSlowSince = now;
                if (now - g_hideSlowSince >= HIDE_RESTORE_MS) {
                    g_hideWanted = false;
                    g_hideRestoreSlow = true;
#ifdef WAT_DIAG
                    DIAG("hide_wanted_off,t=%.3f,reason=slower,speed=%.1f,hidePx=%.1f,slowMs=%lld,hidden=%d,wall=%lld",
                         (double)now, hideSpeedCur, hidePx, (long long)(now - g_hideSlowSince),
                         g_realHidden ? 1 : 0, WallMs());
#endif
                    g_hideSlowSince = 0;
                }
            } else {
                g_hideSlowSince = 0;
            }
        }
    }
    ReleaseSRWLockExclusive(&g_histLock);
}

static void HideCrisp() {
    // Request the owner thread to hide the crisp replacement on its next
    // loop. Never call SetWindowPos on another thread's window here.
    g_crispWantVisible.store(false, std::memory_order_release);
}

static BOOL CALLBACK RedrawRestoredChild(HWND child, LPARAM) {
    // Only force-repaint separately-painted editor client children (Notepad's
    // Edit / RichEdit). For complex apps like File Explorer, synchronously
    // repainting every child control costs ~20+ ms inside the restore handoff
    // and freezes the topmost mask for several frames; their parent repaint +
    // DWM present is sufficient.
    if (!IsWindowVisible(child)) return TRUE;
    wchar_t cls[64] = {};
    int n = GetClassNameW(child, cls, 64);
    if (n <= 0) return TRUE;
    if (!wcsstr(cls, L"Edit") && !wcsstr(cls, L"EDIT")) return TRUE;
    RedrawWindow(child, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    return TRUE;
}

// Forward declaration for the restore handoff frame (rendered below).
static bool RenderFrame(LONGLONG now, bool restoreMask = false, bool deferPresent = false,
                        bool blurPrepared = false);

static void DemoteOverlaysAfterRestore() {
    if (!g_shown) return;
    if (g_topmostTrail) return;
    // Demote each overlay directly to the slot behind the restored active
    // window in one SetWindowPos call: this clears WS_EX_TOPMOST and inserts
    // it below the real window atomically, with no intermediate frame where
    // the trail overlay sits at the top of the normal z-order band.
    for (int oi = 0; oi < g_monOvN; oi++) {
        MonOverlay& m = g_monOv[oi];
        if (!m.hwnd || !m.shown) continue;
        SetWindowPos(m.hwnd, g_activeHwnd ? g_activeHwnd : HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    g_overlayBehindHwnd = g_activeHwnd;
}

static void RestoreWindowTransitions(HWND hwnd);
static bool WindowHasPendingPaint(HWND hwnd);
static double HoldSettleMs() {
    double T = g_tickPeriodMs;
    if (T < 0.5 || T > 50.0) T = 16.667;
    double s = 2.0 * T;
    if (s < RELEASE_COVER_SETTLE_MS) s = RELEASE_COVER_SETTLE_MS;
    return s;
}

static void ServiceRestoreHandoff() {
    if (!g_restoreHoldActive) return;
    double now = QpcMs();
    if (now < g_restoreHoldUntilMs) return;
    bool pending = false;
    if (now < g_restoreHoldHardUntilMs && g_restoreHoldHwnd && IsWindow(g_restoreHoldHwnd)) {
        pending = WindowHasPendingPaint(g_restoreHoldHwnd);
    }
    if (pending) {
        g_restoreHoldCleanSinceMs = 0;
        if (now < g_restoreHoldHardUntilMs) return;
    } else {
        if (g_restoreHoldCleanSinceMs == 0) g_restoreHoldCleanSinceMs = now;
        if (now < g_restoreHoldHardUntilMs &&
            now - g_restoreHoldCleanSinceMs < HoldSettleMs()) {
            return;
        }
    }
    double elapsed = g_restoreHoldStartMs > 0 ? now - g_restoreHoldStartMs : 0.0;
    g_restoreHoldActive = false;
    g_restoreHoldHwnd = nullptr;
    g_restoreHoldWr = {};
    g_restoreHoldStartMs = 0;
    g_restoreHoldUntilMs = 0;
    g_restoreHoldHardUntilMs = 0;
    g_restoreHoldCleanSinceMs = 0;
    g_lastLiveRefresh = -1000.0;
    g_liveRefreshBackoff = 1.0;
    g_liveUnchangedBackoff = 1.0;
#ifdef WAT_DIAG
    DIAG("restore_handoff_end,t=%.3f,elapsed=%.1f,pending=%d,hidden=%d,shown=%d,fading=%d,active=%d,headR=%.3f,tailInHead=%d",
         now, elapsed, pending ? 1 : 0, g_realHidden ? 1 : 0, g_shown ? 1 : 0, g_fadingOut ? 1 : 0,
         g_activeSession ? 1 : 0, (double)g_headDisplayedR, g_tailInHead ? 1 : 0);
#endif
    RestoreWindowTransitions(g_activeHwnd);
    if (g_tailInHead && g_activeSession) {
        // Keep the rigid head+tail visible until the next normal trail frame
        // has presented the overlay tail; that frame then hides the head.
        // The overlay is still transparent here, so demoting it is safe.
        if (g_shown) DemoteOverlaysAfterRestore();
        g_tailTransferPending = true;
        return;
    }
    g_tailInHead = false;
    g_tailTransferPending = false;
    // Make sure the restored window's first composited frame and the topmost
    // crisp handoff mask are both committed before swapping the head mask away.
    DwmFlush();
    if (g_shown) {
        SetHeadWantVisible(false);
        DemoteOverlaysAfterRestore();
    } else {
        SetHeadWantVisible(false);
    }
}

// Keep the crisp shadowless head overlay covering the restored real window
// until its first repaint has committed. XAML/GPU apps such as File Explorer
// can paint their client background first and finish the content tens of
// milliseconds later; retiring the mask immediately exposes that white/blank
// intermediate frame. The cover is click-through and the trail fade runs
// normally underneath it, so only the mask-retirement moment moves.
static BOOL CALLBACK PendingPaintChildProc(HWND child, LPARAM lParam) {
    if (!IsWindowVisible(child)) return TRUE;
    RECT r;
    if (GetUpdateRect(child, &r, FALSE)) {
        *(bool*)lParam = true;
        return FALSE;
    }
    return TRUE;
}

static bool WindowHasPendingPaint(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    RECT r;
    if (GetUpdateRect(hwnd, &r, FALSE)) return true;
    bool childPending = false;
    EnumChildWindows(hwnd, PendingPaintChildProc, (LPARAM)&childPending);
    return childPending;
}

static void ServiceReleaseCover() {
    if (!g_releaseCoverActive) return;
    double now = QpcMs();
    if (now < g_releaseCoverUntilMs) return;
    bool pending = false;
    if (now < g_releaseCoverHardUntilMs && g_releaseCoverHwnd && IsWindow(g_releaseCoverHwnd)) {
        pending = WindowHasPendingPaint(g_releaseCoverHwnd);
    }
    if (pending) {
        g_releaseCoverCleanSinceMs = 0;
        if (now < g_releaseCoverHardUntilMs) return;
    } else {
        if (g_releaseCoverCleanSinceMs == 0) g_releaseCoverCleanSinceMs = now;
        if (now < g_releaseCoverHardUntilMs &&
            now - g_releaseCoverCleanSinceMs < HoldSettleMs()) {
            return;
        }
    }
    double elapsed = now - (g_releaseCoverUntilMs - RELEASE_COVER_HOLD_MS);
    // Align to a fresh compositor frame so the repainted real window is
    // committed in the same frame the topmost cover retires.
    DwmFlush();
    g_releaseCoverActive = false;
    g_releaseCoverHwnd = nullptr;
    g_releaseCoverUntilMs = 0;
    g_releaseCoverHardUntilMs = 0;
    g_releaseCoverCleanSinceMs = 0;
#ifdef WAT_DIAG
    DIAG("release_cover_end,t=%.3f,elapsed=%.1f,pending=%d,hidden=%d,defocus=%d,hide=%d,hold=%d", QpcMs(),
         elapsed, pending ? 1 : 0, g_realHidden ? 1 : 0, g_releaseDefocus ? 1 : 0,
         g_hideWanted ? 1 : 0, g_restoreHoldActive ? 1 : 0);
#endif
    if (!g_realHidden && !g_releaseDefocus && !g_hideWanted && !g_restoreHoldActive) {
        SetHeadWantVisible(false);
        WaitHeadReady(0, 0, 3.0);
    }
}

static void ClearReleaseCoverFields() {
    g_releaseCoverActive = false;
    g_releaseCoverHwnd = nullptr;
    g_releaseCoverUntilMs = 0;
    g_releaseCoverHardUntilMs = 0;
    g_releaseCoverCleanSinceMs = 0;
}

static void ClearRestoreHoldFields() {
    g_restoreHoldActive = false;
    g_restoreHoldHwnd = nullptr;
    g_restoreHoldWr = {};
    g_restoreHoldStartMs = 0;
    g_restoreHoldUntilMs = 0;
    g_restoreHoldHardUntilMs = 0;
    g_restoreHoldCleanSinceMs = 0;
}

// Put the crisp shadowless window-only head back on top as a fresh repaint
// cover using the current sprite. Used when a new drag starts (or motion
// resumes) while a previous handoff hold/cover is still active, so the new
// drag renders normally while an unpainted real window stays hidden.
static bool RefreshReleaseCover(HWND hwnd) {
    if (!hwnd || !g_sprite || !IsWindow(hwnd)) return false;
    g_tailInHead = false;
    g_tailTransferPending = false;
    g_lastTailN = 0;
    if (!PublishHeadContentEx(g_sprite, 0, 0.0f, 0.0f, 0.0f, false,
                              nullptr, 0, nullptr, false, 0.0, true)) {
#ifdef WAT_DIAG
        DIAG("release_cover_refresh_fail,hwnd=%p,t=%.3f", hwnd, QpcMs());
#endif
        return false;
    }
    SetHeadWantVisible(true);
    RequestRaiseHeadTopmost();
    unsigned wantVer = g_headShareVer.load(std::memory_order_acquire);
    unsigned wantRaise = g_headRaiseSeq.load(std::memory_order_acquire);
    if (!WaitHeadReady(wantVer, wantRaise, 8.0)) {
#ifdef WAT_DIAG
        DIAG("release_cover_refresh_timeout,hwnd=%p,t=%.3f", hwnd, QpcMs());
#endif
        return false;
    }
    g_releaseCoverActive = true;
    g_releaseCoverHwnd = hwnd;
    g_releaseCoverCleanSinceMs = 0;
    g_releaseCoverUntilMs = QpcMs() + RELEASE_COVER_HOLD_MS;
    g_releaseCoverHardUntilMs = g_releaseCoverUntilMs - RELEASE_COVER_HOLD_MS + RELEASE_COVER_MAX_MS;
    return true;
}

static void RaiseShownOverlaysTopmost() {
    if (!g_shown) return;
    for (int oi = 0; oi < g_monOvN; oi++) {
        MonOverlay& m = g_monOv[oi];
        if (!m.hwnd || !m.shown || !IsWindowVisible(m.hwnd)) continue;
        LONG_PTR ex = GetWindowLongPtrW(m.hwnd, GWL_EXSTYLE);
        if (!(ex & WS_EX_TOPMOST)) {
            SetWindowPos(m.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        }
    }
}

static void DemoteShownOverlaysBehindActive() {
    if (!g_shown) return;
    for (int oi = 0; oi < g_monOvN; oi++) {
        MonOverlay& m = g_monOv[oi];
        if (!m.hwnd || !m.shown) continue;
        SetWindowPos(m.hwnd, g_activeHwnd ? g_activeHwnd : HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    g_overlayBehindHwnd = g_activeHwnd;
}

// Suppress DWM's show/hide transition while the real window is swapped with
// the replacement head. Without this, ShowWindow(SW_HIDE) leaves a ~200 ms
// fading ghost of the real window at the hide-time rectangle; as soon as the
// live head keeps moving, that stale ghost is exposed beside it and reads as a
// whole duplicate window for the first part of the drag.
static void ForceWindowTransitionsDisabled(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    // Already forced (e.g. a hold was kept active); never overwrite the saved
    // original transition state with our own forced TRUE value.
    if (g_transitionsForcedDisabled) return;
    BOOL orig = FALSE;
    g_transitionsGetHr = DwmGetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED_,
                                               &orig, sizeof(orig));
    if (SUCCEEDED(g_transitionsGetHr)) {
        g_realOrigTransitionsDisabled = orig != FALSE;
    } else {
        g_realOrigTransitionsDisabled = false;
    }
    BOOL disable = TRUE;
    g_transitionsSetHr = DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED_,
                                               &disable, sizeof(disable));
    if (SUCCEEDED(g_transitionsSetHr)) {
        g_transitionsForcedDisabled = true;
    }
}

static void RestoreWindowTransitions(HWND hwnd) {
    if (!g_transitionsForcedDisabled) return;
    g_transitionsForcedDisabled = false;
    if (!hwnd || !IsWindow(hwnd)) {
        g_realOrigTransitionsDisabled = false;
        return;
    }
    BOOL orig = g_realOrigTransitionsDisabled ? TRUE : FALSE;
    g_transitionsRestoreHr = DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED_, &orig, sizeof(orig));
    if (FAILED(g_transitionsRestoreHr) && !g_realHideFailLogged) {
        g_realHideFailLogged = true;
        Wh_Log(L"Restoring window transitions failed: 0x%08X", (unsigned)g_transitionsRestoreHr);
    }
    g_realOrigTransitionsDisabled = false;
}

static void RestoreRealWindowVisibility(bool simple = false) {
    if (!g_realHidden) return;
    g_topmostTrail = false;
    g_hideShadowStartMs = 0;
    g_headShadowMixK = 256;
    g_headBlendActive = false;
    g_headBlendR = 0;
    g_headBlendFromR = 0;
    g_headBlendToCrisp = false;
    g_headBlendCrisp = true;
    g_headBlurValid = false;
    g_headDisplayedR = 0;
    g_wasHiddenView = false;
    HWND hwnd = g_realHiddenHwnd;
    DWORD err = 0;
    bool ok = true;
#ifdef WAT_DIAG
    double diagT0 = QpcMs();
    double diagMaskMs = 0, diagShowMs = 0, diagRedrawMs = 0, diagChildMs = 0, diagWaitMs = 0, diagFlushMs = 0;
#endif
    if (hwnd && IsWindow(hwnd)) {
        g_restoreMaskValid = false;
        if (simple) {
            // Hard fallback (resize/session gone): drop the head and show the
            // real window immediately.
            g_tailInHead = false;
            g_tailTransferPending = false;
            g_lastTailN = 0;
            SetHeadWantVisible(false);
            WaitHeadReady(0, 0, 6.0);
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
            if (!IsWindowVisible(hwnd)) ShowWindowAsync(hwnd, SW_SHOWNOACTIVATE);
            ok = IsWindowVisible(hwnd) != FALSE;
            if (!ok) err = GetLastError();
            RestoreWindowTransitions(hwnd);
#ifdef WAT_DIAG
            diagShowMs = QpcMs() - diagT0;
#endif
        } else {
            // Handoff sequence that keeps the drop shadow seamless:
            // 1) Keep the crisp head WITH its synthetic shadow topmost while
            //    the real window is still hidden (never remove it into an
            //    empty-shadow frame).
            // 2) Show the real window underneath and let one compositor frame
            //    commit (real DWM shadow now exists beneath the head).
            // 3) Switch the head mask to shadowless before the next frame so
            //    the real DWM shadow shows through the transparent margin.
            unsigned wantVer = g_headShareVer.load(std::memory_order_acquire);
            unsigned wantRaise = g_headRaiseSeq.load(std::memory_order_acquire);
            if (g_activeSession && g_sprite && g_activeHwnd == hwnd) {
                RECT wrNow;
                if (GetWindowRect(hwnd, &wrNow)) {
                    int nx = wrNow.left + g_spriteOffX, ny = wrNow.top + g_spriteOffY;
                    if (g_tailInHead && (nx != g_curX || ny != g_curY)) {
                        int ddx = nx - g_curX, ddy = ny - g_curY;
                        for (int i = 0; i < g_copyN; i++) {
                            g_copies[i].x += ddx;
                            g_copies[i].y += ddy;
                        }
                    }
                    g_curX = nx;
                    g_curY = ny;
                }
                bool pubOk = true;
                if (g_tailInHead) {
                    pubOk = PublishHeadReuseLastTail(g_sprite, 0, 0.0f, 0.0f, 0.0f, true, true);
                }
                if (pubOk && g_tailInHead) {
                    // Tail already composed with shadow in the head bitmap.
                } else {
                    if (g_tailInHead) g_tailInHead = false;
                    PublishHeadContent(g_sprite, 0, 0.0f, 0.0f, 0.0f, true);
                }
                SetHeadWantVisible(true);
                wantVer = g_headShareVer.load(std::memory_order_acquire);
                RaiseShownOverlaysTopmost();
                RequestRaiseHeadTopmost();
                wantRaise = g_headRaiseSeq.load(std::memory_order_acquire);
#ifdef WAT_DIAG
                double w0 = QpcMs();
#endif
                WaitHeadReady(wantVer, wantRaise, 12.0);
#ifdef WAT_DIAG
                diagWaitMs = QpcMs() - w0;
#endif
            }
#ifdef WAT_DIAG
            diagMaskMs = QpcMs() - diagT0;
#endif
            // Align to the start of a compositor frame so the real-window show
            // and the synthetic-shadow removal below are batched into the same
            // upcoming frame: no frame with a missing or doubled DWM shadow.
            {
#ifdef WAT_DIAG
                double fl0 = QpcMs();
#endif
                DwmFlush();
#ifdef WAT_DIAG
                diagFlushMs = QpcMs() - fl0;
#endif
            }
            // Show the real window underneath the topmost crisp + shadow mask.
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
            if (!IsWindowVisible(hwnd)) ShowWindowAsync(hwnd, SW_SHOWNOACTIVATE);
#ifdef WAT_DIAG
            diagShowMs = QpcMs() - diagT0;
            double stepT0 = QpcMs();
#endif
            // Force the restored window to repaint now, while the topmost
            // handoff mask is still covering it. XAML/GPU apps (File Explorer)
            // paint their white/blank background first and finish asynchronously;
            // occlusion-aware apps (Steam/CEF) otherwise wait until the mask
            // retires before painting at all. The held mask absorbs both cases.
            RedrawWindow(hwnd, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
#ifdef WAT_DIAG
            diagRedrawMs = QpcMs() - stepT0; stepT0 = QpcMs();
#endif
            EnumChildWindows(hwnd, RedrawRestoredChild, 0);
#ifdef WAT_DIAG
            diagChildMs = QpcMs() - stepT0;
#endif
            if (g_activeSession && g_sprite && g_activeHwnd == hwnd) {
#ifdef WAT_DIAG
                double w1 = QpcMs();
#endif
                // Real window + real DWM shadow are queued for the same frame;
                // remove the synthetic shadow from the head margin now so that
                // frame shows exactly one (real) shadow.
                bool pub2 = true;
                if (g_tailInHead) {
                    pub2 = PublishHeadReuseLastTail(g_sprite, 0, 0.0f, 0.0f, 0.0f, false, true);
                }
                if (!pub2 || !g_tailInHead) {
                    g_tailInHead = false;
                    PublishHeadContent(g_sprite, 0, 0.0f, 0.0f, 0.0f, false);
                }
                unsigned v2 = g_headShareVer.load(std::memory_order_acquire);
                unsigned r2 = g_headRaiseSeq.load(std::memory_order_acquire);
                WaitHeadReady(v2, r2, 8.0);
#ifdef WAT_DIAG
                diagWaitMs += QpcMs() - w1;
#endif
            }
            double tick = g_tickPeriodMs;
            if (tick < 0.5 || tick > 50.0) tick = 16.667;
            double holdMs = tick * 3.0 + 8.0;
            // Keep the crisp topmost mask at least 100 ms after showing the
            // real window: XAML/GPU apps (File Explorer, WinUI) can spend tens
            // of milliseconds repainting on show; retiring the mask sooner
            // exposes their blank/white first-paint frame as a flash. The
            // fade/aging state still advances underneath while the mask holds.
            if (holdMs < 100.0) holdMs = 100.0;
            if (holdMs > 120.0) holdMs = 120.0;
            // Hold the topmost crisp mask for a few compositor ticks while the
            // real window repaints (the mask keeps following the live window).
            double holdNow = QpcMs();
            g_restoreHoldActive = g_shown || g_headShownAtomic.load(std::memory_order_acquire);
            g_restoreHoldHwnd = hwnd;
            if (hwnd && IsWindow(hwnd)) GetWindowRect(hwnd, &g_restoreHoldWr);
            else g_restoreHoldWr = {};
            g_restoreHoldStartMs = holdNow;
            g_restoreHoldUntilMs = holdNow + holdMs;
            g_restoreHoldHardUntilMs = holdNow + RESTORE_HOLD_MAX_MS;
            g_restoreHoldCleanSinceMs = 0;
            ok = IsWindowVisible(hwnd) != FALSE;
            if (!ok) err = GetLastError();
        }
    }
#ifdef WAT_DIAG
    DIAG("real_window_restore,hwnd=%p,ok=%d,err=%lu,dur=%.3f,visible=%d,t=%.3f,wall=%lld,mask=%.2f,show=%.2f,redraw=%.2f,child=%.2f,flush=%.2f,hold=%.2f,async=%d,waitms=%.2f",
         hwnd, ok ? 1 : 0, err, QpcMs() - diagT0,
         (hwnd && IsWindow(hwnd) && IsWindowVisible(hwnd)) ? 1 : 0, QpcMs(), WallMs(),
         diagMaskMs, diagShowMs, diagRedrawMs, diagChildMs, diagFlushMs, 0.0, simple ? 0 : 1, diagWaitMs);
#endif
    if (g_realBoostedThread && g_realHiddenThread) {
        SetThreadPriority(g_realHiddenThread, g_realOrigThreadPriority);
    }
    if (g_realHiddenThread) {
        CloseHandle(g_realHiddenThread);
        g_realHiddenThread = nullptr;
    }
    g_realBoostedThread = false;
    g_realOrigThreadPriority = 0;
    g_realHidden = false;
    g_realHiddenAtomic.store(false, std::memory_order_release);
    g_realHiddenHwnd = nullptr;
    g_realHideFailLogged = false;
    g_lastRestoreTime = Now();
    g_histTransitionGuard.store(false, std::memory_order_relaxed);
    if (!g_restoreHoldActive) {
        RestoreWindowTransitions(hwnd);
        g_tailInHead = false;
        g_tailTransferPending = false;
        SetHeadWantVisible(false);
        if (g_shown) DemoteOverlaysAfterRestore();
    }
}

// Button released while the hidden replacement is still blurred: the real
// window must become responsive immediately, but showing it normally would
// expose a crisp pop-in. Raise the opaque replacement topmost (its pixels do
// not change), show the real window underneath it, and let the replacement
// ease to crisp before demoting it and starting the normal trail fade. The
// overlay is click-through, so the real window receives input throughout.
static void BeginReleaseDefocus() {
    if (!g_realHidden || g_releaseDefocus) return;
    HWND hwnd = g_realHiddenHwnd;
    g_releaseDefocus = true;
    g_hideWanted = true;
    g_releaseCoverActive = false;
    g_releaseCoverHwnd = nullptr;
    g_releaseCoverUntilMs = 0;
    g_releaseCoverHardUntilMs = 0;
    g_releaseCoverCleanSinceMs = 0;
    // Anchor the ease to the actual release time rather than the next render
    // tick: at 60 Hz the release can fall just after a frame, and waiting for
    // the following tick to start the clock left the first rendered frame at
    // full blur (pushing crispness past ~70 ms and leaving a one-frame step).
    {
        float curR = g_headBlendR;
        if (curR > HIDE_HEAD_CRISP_PX) {
            double dur = (double)curR * 4.0;
            if (dur < 14.0) dur = 14.0;
            if (dur > 32.0) dur = 32.0;
            g_headEaseFromR = curR;
            g_headEaseStartMs = QpcMs();
            g_headEaseDurMs = dur;
            g_headEaseActive = true;
        }
    }
    if (g_shown) {
        for (int oi = 0; oi < g_monOvN; oi++) {
            MonOverlay& m = g_monOv[oi];
            if (!m.hwnd || !m.shown || !IsWindowVisible(m.hwnd)) continue;
            LONG_PTR ex = GetWindowLongPtrW(m.hwnd, GWL_EXSTYLE);
            if (!(ex & WS_EX_TOPMOST)) {
                SetWindowPos(m.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
            }
        }
    }
    g_topmostTrail = true;
    g_overlayBehindHwnd = nullptr;
    // Keep the blurred replacement (with its synthetic shadow) topmost while
    // the real window is queued for the same compositor frame. After showing
    // the real window (which brings its own DWM shadow), switch the head to
    // shadowless immediately so that frame has exactly one shadow.
    SetHeadWantVisible(true);
    {
        unsigned curVer = g_headShareVer.load(std::memory_order_acquire);
        RequestRaiseHeadTopmost();
        unsigned curRaise = g_headRaiseSeq.load(std::memory_order_acquire);
        WaitHeadReady(curVer, curRaise, 8.0);
    }
    // Align to a fresh compositor frame so the show + shadowless swap batch.
    DwmFlush();
    if (hwnd && IsWindow(hwnd)) {
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        if (!IsWindowVisible(hwnd)) ShowWindowAsync(hwnd, SW_SHOWNOACTIVATE);
        // Force the repaint under the held topmost cover (see RestoreRealWindowVisibility).
        RedrawWindow(hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
        EnumChildWindows(hwnd, RedrawRestoredChild, 0);
        g_releaseCoverActive = true;
        g_releaseCoverHwnd = hwnd;
        g_releaseCoverCleanSinceMs = 0;
        g_releaseCoverUntilMs = QpcMs() + RELEASE_COVER_HOLD_MS;
        g_releaseCoverHardUntilMs = g_releaseCoverUntilMs - RELEASE_COVER_HOLD_MS + RELEASE_COVER_MAX_MS;
        int hk = 0;
        float hr = 0.0f, hdx = 0.0f, hdy = 0.0f;
        const UINT32* hs = GetCurrentHeadSprite(&hk, &hr, &hdx, &hdy);
        bool pubOk = true;
        if (g_tailInHead) {
            pubOk = PublishHeadReuseLastTail(hs, hk, hr, hdx, hdy, false, true);
        }
        if (pubOk && g_tailInHead) {
            // Tail carried inside the shadowless replacement head.
        } else {
            if (g_tailInHead) g_tailInHead = false;
            PublishHeadContent(hs, hk, hr, hdx, hdy, false);
        }
        unsigned wantVer = g_headShareVer.load(std::memory_order_acquire);
        unsigned wantRaise = g_headRaiseSeq.load(std::memory_order_acquire);
        WaitHeadReady(wantVer, wantRaise, 8.0);
    }
    if (g_realBoostedThread && g_realHiddenThread) {
        SetThreadPriority(g_realHiddenThread, g_realOrigThreadPriority);
    }
    if (g_realHiddenThread) {
        CloseHandle(g_realHiddenThread);
        g_realHiddenThread = nullptr;
    }
    g_realBoostedThread = false;
    g_realOrigThreadPriority = 0;
    g_realHidden = false;
    g_realHiddenAtomic.store(false, std::memory_order_release);
    g_realHiddenHwnd = nullptr;
    g_realHideFailLogged = false;
    g_lastRestoreTime = Now();
    g_histTransitionGuard.store(false, std::memory_order_relaxed);
#ifdef WAT_DIAG
    DIAG("release_defocus_begin,hwnd=%p,displayedR=%.3f,wall=%lld,t=%.3f",
         hwnd, (double)g_headDisplayedR, WallMs(), QpcMs());
#endif
}

static void FinishReleaseDefocus(LONGLONG now) {
    if (!g_releaseDefocus) return;
    bool deferHead = g_tailInHead;
    bool cover = g_releaseCoverActive && g_activeSession && g_sprite &&
                 g_activeHwnd && IsWindow(g_activeHwnd);
    if (!cover) {
        g_releaseCoverActive = false;
        g_releaseCoverHwnd = nullptr;
        g_releaseCoverUntilMs = 0;
        g_releaseCoverHardUntilMs = 0;
        g_releaseCoverCleanSinceMs = 0;
    }
    if (deferHead && g_activeHwnd && IsWindow(g_activeHwnd)) {
        RECT wr;
        if (GetWindowRect(g_activeHwnd, &wr)) {
            int nx = wr.left + g_spriteOffX, ny = wr.top + g_spriteOffY;
            if (nx != g_curX || ny != g_curY) {
                int ddx = nx - g_curX, ddy = ny - g_curY;
                for (int i = 0; i < g_copyN; i++) {
                    g_copies[i].x += ddx;
                    g_copies[i].y += ddy;
                }
            }
            g_curX = nx;
            g_curY = ny;
        }
    }
    g_releaseDefocus = false;
    g_hideWanted = false;
    g_topmostTrail = false;
    if (!deferHead && !cover) SetHeadWantVisible(false);
    g_headBlendActive = false;
    g_headBlendCrisp = true;
    g_headBlendR = 0;
    g_headDisplayedR = 0;
    g_wasHiddenView = false;
    for (int oi = 0; oi < g_monOvN; oi++) {
        MonOverlay& m = g_monOv[oi];
        if (!m.hwnd || !m.shown) continue;
        SetWindowPos(m.hwnd, g_activeHwnd ? g_activeHwnd : HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    g_overlayBehindHwnd = g_activeHwnd;
    RestoreWindowTransitions(g_activeHwnd);
    if (cover) {
        // Replace the head+tail content with a shadowless crisp window-only
        // cover and wait for it to commit before the trail tail starts fading
        // in the overlay below. The cover then stays topmost (click-through)
        // until ServiceReleaseCover sees the repaint hold elapsed, so the real
        // window's white first-paint frame is never exposed.
        SetHeadWantVisible(true);
        g_tailInHead = false;
        g_tailTransferPending = false;
        PublishHeadContent(g_sprite, 0, 0.0f, 0.0f, 0.0f, false);
        unsigned wantVer = g_headShareVer.load(std::memory_order_acquire);
        unsigned wantRaise = g_headRaiseSeq.load(std::memory_order_acquire);
        WaitHeadReady(wantVer, wantRaise, 8.0);
        g_tailInHead = false;
        g_tailTransferPending = false;
    }
#ifdef WAT_DIAG
    DIAG("release_defocus_end,displayedR=%.3f,wall=%lld,t=%.3f,tailInHead=%d,cover=%d",
         (double)g_headDisplayedR, WallMs(), QpcMs(), g_tailInHead ? 1 : 0, cover ? 1 : 0);
#endif
    if (g_activeSession && !g_fadingOut) BeginFadeOut(now);
    if (!cover) {
        if (deferHead && g_tailInHead && g_activeSession) {
            // Hold the crisp head+tail through the first fade presentation; that
            // frame renders the same relative tail in the overlay and then hides
            // the head, keeping the release handoff gap-free.
            g_tailTransferPending = true;
        } else {
            g_tailInHead = false;
            g_tailTransferPending = false;
            if (deferHead) SetHeadWantVisible(false);
        }
    }
}

static bool ApplyRealWindowHide(HWND hwnd) {
    if (g_realHidden) return g_realHiddenHwnd == hwnd;
    if (!g_hideWanted) return false;
    if (g_restoreHoldActive) return false;
    if (g_releaseDefocus) return false;
    if (!hwnd || !IsWindow(hwnd)) return false;
    // Never hide after the user has already released the drag button. This
    // closes the race where a late-rendered hide frame could leave the real
    // window hidden while the user is trying to click or drag it again.
    if (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000)) return false;
#ifdef WAT_DIAG
    double diagT0 = QpcMs();
#endif
    // Tear down any active Windows Graphics Capture session before hiding the
    // real window. DWM owns window capture; closing the session first prevents
    // it from processing a hidden / monitor-crossing / DPI-changing capture
    // target, and avoids the black/stale frame race while hidden. The latest
    // presented frame has already been consumed by UpdateTrailBlur/head build.
    WgcPumpStopAndWait(8.0);
    // DWM plays a ~200 ms hide fade for ShowWindow(SW_HIDE) even while the
    // window is being dragged. Put the opaque replacement overlay above the
    // real window first (trail overlay topmost, then the dedicated head window
    // topmost above it) so that fade (and the real window's own drop shadow
    // fade) happens underneath the replacement and is never visible. Wait for
    // TrackThread to confirm the head content is applied, shown and topmost at
    // the live window rectangle before hiding the real window.
    unsigned wantVer = g_headShareVer.load(std::memory_order_acquire);
    RaiseShownOverlaysTopmost();
    g_topmostTrail = true;
    g_overlayBehindHwnd = nullptr;
    RequestRaiseHeadTopmost();
    unsigned wantRaise = g_headRaiseSeq.load(std::memory_order_acquire);
#ifdef WAT_DIAG
    double waitT0 = QpcMs();
#endif
    bool headReady = WaitHeadReady(wantVer, wantRaise, 12.0) &&
                     g_headShownAtomic.load(std::memory_order_acquire);
#ifdef WAT_DIAG
    double waitMs = QpcMs() - waitT0;
#endif
    if (!headReady) {
        g_tailInHead = false;
        g_tailTransferPending = false;
        g_topmostTrail = false;
        DemoteShownOverlaysBehindActive();
        SetHeadWantVisible(false);
#ifdef WAT_DIAG
        DIAG("real_window_hide_abort,reason=head_not_ready,wait=%.2f,t=%.3f,wall=%lld",
             waitMs, QpcMs(), WallMs());
#endif
        // Restart capture so the live sprite does not freeze while hide keeps
        // being retried on later frames.
        WgcPumpEnsureTarget(hwnd, g_spriteW, g_spriteH);
        return false;
    }
    g_realHiddenAtomic.store(true, std::memory_order_release);
    g_histTransitionGuard.store(true, std::memory_order_relaxed);
    // Hide via SWP_HIDEWINDOW rather than ShowWindow(SW_HIDE): ShowWindow
    // triggers DWM's ~200 ms hide fade, leaving a fading ghost snapshot at the
    // hide-time rectangle that is exposed as a duplicate window as soon as the
    // live replacement head keeps moving. SWP_HIDEWINDOW removes the real
    // window immediately without that stale fade surface.
    ForceWindowTransitionsDisabled(hwnd);
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                 SWP_NOOWNERZORDER | SWP_HIDEWINDOW);
    if (IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_HIDE);
    g_histTransitionGuard.store(false, std::memory_order_relaxed);
    bool ok = !IsWindowVisible(hwnd);
    if (!ok) {
        RestoreWindowTransitions(hwnd);
        g_realHiddenAtomic.store(false, std::memory_order_release);
        g_tailInHead = false;
        g_tailTransferPending = false;
        g_topmostTrail = false;
        DemoteShownOverlaysBehindActive();
        SetHeadWantVisible(false);
        WgcPumpEnsureTarget(hwnd, g_spriteW, g_spriteH);
    }
    DWORD err = ok ? 0 : GetLastError();
#ifdef WAT_DIAG
    DIAG("real_window_hide,hwnd=%p,ok=%d,err=%lu,dur=%.3f,wait=%.2f,setHr=0x%08X,getHr=0x%08X,forced=%d,origTrans=%d,visible=%d,t=%.3f,wall=%lld",
         hwnd, ok ? 1 : 0, err, QpcMs() - diagT0, waitMs,
         (unsigned)g_transitionsSetHr, (unsigned)g_transitionsGetHr,
         g_transitionsForcedDisabled ? 1 : 0, g_realOrigTransitionsDisabled ? 1 : 0,
         (hwnd && IsWindow(hwnd) && IsWindowVisible(hwnd)) ? 1 : 0, QpcMs(), WallMs());
#endif
    if (!ok) {
        if (!g_realHideFailLogged) {
            g_realHideFailLogged = true;
            Wh_Log(L"Could not hide dragged window %p (error %lu)", hwnd, err);
        }
        return false;
    }
    g_realHidden = true;
    g_realHiddenHwnd = hwnd;
    g_realHideFailLogged = false;
    // While hidden the window no longer receives the foreground scheduling
    // boost; temporarily lift only its UI thread to above-normal and restore
    // its exact original priority when shown again.
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (tid) {
        HANDLE th = OpenThread(THREAD_QUERY_INFORMATION | THREAD_SET_INFORMATION, FALSE, tid);
        if (th) {
            int prio = GetThreadPriority(th);
            if (prio != THREAD_PRIORITY_ERROR_RETURN && prio < THREAD_PRIORITY_ABOVE_NORMAL &&
                SetThreadPriority(th, THREAD_PRIORITY_ABOVE_NORMAL)) {
                g_realHiddenThread = th;
                g_realOrigThreadPriority = prio;
                g_realBoostedThread = true;
            } else {
                CloseHandle(th);
            }
        }
    }
#ifdef WAT_DIAG
    DIAG("real_window_boost,ok=%d,origPrio=%d,hiddenThread=%p,t=%.3f",
         g_realBoostedThread ? 1 : 0, g_realOrigThreadPriority, g_realHiddenThread, QpcMs());
#endif
    return true;
}

static void ReleaseCrisp() {
    HideCrisp();
    // Wait for the owner thread to observe the hide request and finish any
    // in-flight upload so it is no longer reading the host pixel buffer.
    for (int i = 0; i < 100; i++) {
        if (!g_crispShown.load(std::memory_order_acquire)) {
            Sleep(1);
            if (!g_crispShown.load(std::memory_order_acquire)) break;
        } else {
            Sleep(1);
        }
    }
    AcquireSRWLockExclusive(&g_crispBufLock);
    free(g_crispPixels);
    g_crispPixels = nullptr;
    g_crispW = g_crispH = 0;
    ReleaseSRWLockExclusive(&g_crispBufLock);
    free(g_blurTmp);
    g_blurTmp = nullptr;
    g_blurTmpCap = 0;
    free(g_blurOut);
    g_blurOut = nullptr;
    g_blurOutCap = 0;
    free(g_blurAlt);
    g_blurAlt = nullptr;
    g_blurAltCap = 0;
    free(g_headBlurOut);
    g_headBlurOut = nullptr;
    g_headBlurOutCap = 0;
    free(g_headBlurAlt);
    g_headBlurAlt = nullptr;
    g_headBlurAltCap = 0;
    free(g_spriteHalf);
    g_spriteHalf = nullptr;
    g_spriteHalfCap = 0;
    g_spriteHalfW = g_spriteHalfH = 0;
    g_spriteHalfVer = 0;
    free(g_blurLowA);
    g_blurLowA = nullptr;
    free(g_blurLowB);
    g_blurLowB = nullptr;
    free(g_blurLowTmp);
    g_blurLowTmp = nullptr;
    g_blurLowCap = 0;
    g_headBlurValid = false;
    g_blurWriteTarget = nullptr;
    g_crispValid = false;
    g_crispBlurRX = g_crispBlurRY = 0;
    g_crispBlurRadius = 0;
    g_crispBlurDirX = g_crispBlurDirY = 0;
}

static bool EnsureCrispBuffer() {
    if (!g_crisp || !g_sprite) return false;
    int cw = g_spriteW - 2 * CRISP_INSET + 2 * CRISP_MARGIN;
    int ch = g_spriteH - 2 * CRISP_INSET + 2 * CRISP_MARGIN;
    if (cw < 2 || ch < 2) return false;
    AcquireSRWLockExclusive(&g_crispBufLock);
    bool sizeChanged = (!g_crispPixels || g_crispW != cw || g_crispH != ch);
    if (sizeChanged) {
        UINT32* np = (UINT32*)realloc(g_crispPixels, (size_t)cw * ch * 4);
        if (!np) {
            ReleaseSRWLockExclusive(&g_crispBufLock);
            return false;
        }
        g_crispPixels = np;
        g_crispW = cw;
        g_crispH = ch;
        g_crispValid = false;
    }
    ReleaseSRWLockExclusive(&g_crispBufLock);
    size_t n = (size_t)g_spriteW * g_spriteH;
    if ((int)n > g_blurTmpCap) {
        UINT32* nt = (UINT32*)realloc(g_blurTmp, n * 4);
        if (nt) {
            g_blurTmp = nt;
            g_blurTmpCap = (int)n;
        }
    }
    if ((int)n > g_blurOutCap) {
        UINT32* no = (UINT32*)realloc(g_blurOut, n * 4);
        if (no) {
            g_blurOut = no;
            g_blurOutCap = (int)n;
        }
    }
    if ((int)n > g_blurAltCap) {
        UINT32* na = (UINT32*)realloc(g_blurAlt, n * 4);
        if (na) {
            g_blurAlt = na;
            g_blurAltCap = (int)n;
        }
    }
    if ((int)n > g_headBlurOutCap) {
        UINT32* ho = (UINT32*)realloc(g_headBlurOut, n * 4);
        if (ho) {
            g_headBlurOut = ho;
            g_headBlurOutCap = (int)n;
        }
    }
    if ((int)n > g_headBlurAltCap) {
        UINT32* ha = (UINT32*)realloc(g_headBlurAlt, n * 4);
        if (ha) {
            g_headBlurAlt = ha;
            g_headBlurAltCap = (int)n;
        }
    }
    int hw = (g_spriteW + 1) / 2, hh = (g_spriteH + 1) / 2;
    size_t nh = (size_t)hw * (size_t)hh;
    if ((int)nh > g_blurLowCap) {
        UINT32* la = (UINT32*)realloc(g_blurLowA, nh * 4);
        if (la) g_blurLowA = la;
        UINT32* lb = (UINT32*)realloc(g_blurLowB, nh * 4);
        if (lb) g_blurLowB = lb;
        UINT32* lt = (UINT32*)realloc(g_blurLowTmp, nh * 4);
        if (lt) g_blurLowTmp = lt;
        if (la && lb && lt) g_blurLowCap = (int)nh;
    }
    if ((int)nh > g_spriteHalfCap || !g_spriteHalf) {
        UINT32* sh = (UINT32*)realloc(g_spriteHalf, nh * 4);
        if (sh) {
            g_spriteHalf = sh;
            g_spriteHalfCap = (int)nh;
            g_spriteHalfVer = 0;
        }
    }
    return g_blurOut != nullptr && g_blurAlt != nullptr &&
           g_headBlurOut != nullptr && g_headBlurAlt != nullptr &&
           g_blurLowA != nullptr && g_blurLowB != nullptr && g_blurLowTmp != nullptr &&
           g_spriteHalf != nullptr;
}

static inline int ClampInt(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

static void BlurHJob(int part, int parts) {
    int W = g_blurW, H = g_blurH;
    int r = g_blurRX;
    UINT32* outBuf = g_blurWriteTarget;
    const UINT32* blurSrc = g_blurSrc;
    if (!blurSrc || !outBuf || W <= 0 || H <= 0 || r <= 0) return;
    bool final = g_blurRY <= 0;
    if (!final && !g_blurTmpCur) return;
    int width = 2 * r + 1;
    UINT32 recip = (65536u + (UINT32)width / 2) / (UINT32)width;
    int y0 = H * part / parts, y1 = H * (part + 1) / parts;
    for (int y = y0; y < y1; y++) {
        const UINT32* src = blurSrc + (size_t)y * W;
        UINT32* dst = (final ? outBuf : g_blurTmpCur) + (size_t)y * W;
        int sb = 0, sg = 0, sr = 0, sa = 0;
        for (int t = -r; t <= r; t++) {
            int x = ClampInt(t, 0, W - 1);
            UINT32 v = src[x];
            sb += (int)(v & 255);
            sg += (int)((v >> 8) & 255);
            sr += (int)((v >> 16) & 255);
            sa += (int)(v >> 24);
        }
        for (int x = 0; x < W; x++) {
            if (x > 0) {
                int add = x + r; if (add >= W) add = W - 1;
                int rem = x - 1 - r; if (rem < 0) rem = 0;
                UINT32 va = src[add], vr = src[rem];
                sb += (int)(va & 255) - (int)(vr & 255);
                sg += (int)((va >> 8) & 255) - (int)((vr >> 8) & 255);
                sr += (int)((va >> 16) & 255) - (int)((vr >> 16) & 255);
                sa += (int)(va >> 24) - (int)(vr >> 24);
            }
            int ab = (int)(((UINT32)sb * recip + 32768u) >> 16);
            int ag = (int)(((UINT32)sg * recip + 32768u) >> 16);
            int ar = (int)(((UINT32)sr * recip + 32768u) >> 16);
            int aa = (int)(((UINT32)sa * recip + 32768u) >> 16);
            if (ab > 255) ab = 255;
            if (ag > 255) ag = 255;
            if (ar > 255) ar = 255;
            if (aa > 255) aa = 255;
            if (g_blurAlphaMode) {
                // Proper premultiplied RGBA average for transparent windows:
                // blur the alpha channel too so transparent regions stay
                // transparent and semi-transparent content keeps correct color.
                dst[x] = (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | ((UINT32)aa << 24);
            } else if (final) {
                UINT32 a = src[x] >> 24;
                UINT32 b = ((UINT32)ab * a + 127u) / 255u;
                UINT32 g = ((UINT32)ag * a + 127u) / 255u;
                UINT32 rr = ((UINT32)ar * a + 127u) / 255u;
                dst[x] = b | (g << 8) | (rr << 16) | (a << 24);
            } else {
                dst[x] = (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | 0xFF000000u;
            }
        }
    }
}

static void BlurVJob(int part, int parts) {
    int W = g_blurW, H = g_blurH;
    int r = g_blurRY;
    UINT32* outBuf = g_blurWriteTarget;
    const UINT32* blurSrc = g_blurSrc;
    if (!blurSrc || !outBuf || W <= 0 || H <= 0 || r <= 0) return;
    const UINT32* src = g_blurRX > 0 ? g_blurTmpCur : blurSrc;
    if (!src) return;
    int width = 2 * r + 1;
    UINT32 recip = (65536u + (UINT32)width / 2) / (UINT32)width;
    int y0 = H * part / parts, y1 = H * (part + 1) / parts;
    if (y1 <= y0) return;
    bool alphaMode = g_blurAlphaMode;
    int* sums = (int*)calloc((size_t)W * 4, sizeof(int));
    if (!sums) return;
    for (int t = -r; t <= r; t++) {
        int yy = ClampInt(y0 + t, 0, H - 1);
        const UINT32* row = src + (size_t)yy * W;
        for (int x = 0; x < W; x++) {
            UINT32 v = row[x];
            sums[x * 4] += (int)(v & 255);
            sums[x * 4 + 1] += (int)((v >> 8) & 255);
            sums[x * 4 + 2] += (int)((v >> 16) & 255);
            if (alphaMode) sums[x * 4 + 3] += (int)(v >> 24);
        }
    }
    for (int y = y0; y < y1; y++) {
        UINT32* dst = outBuf + (size_t)y * W;
        const UINT32* maskRow = blurSrc + (size_t)y * W;
        for (int x = 0; x < W; x++) {
            int ab = (int)(((UINT32)sums[x * 4] * recip + 32768u) >> 16);
            int ag = (int)(((UINT32)sums[x * 4 + 1] * recip + 32768u) >> 16);
            int ar = (int)(((UINT32)sums[x * 4 + 2] * recip + 32768u) >> 16);
            if (ab > 255) ab = 255;
            if (ag > 255) ag = 255;
            if (ar > 255) ar = 255;
            if (alphaMode) {
                int aa = (int)(((UINT32)sums[x * 4 + 3] * recip + 32768u) >> 16);
                if (aa > 255) aa = 255;
                dst[x] = (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | ((UINT32)aa << 24);
            } else {
                UINT32 a = maskRow[x] >> 24;
                UINT32 b = ((UINT32)ab * a + 127u) / 255u;
                UINT32 g = ((UINT32)ag * a + 127u) / 255u;
                UINT32 rr = ((UINT32)ar * a + 127u) / 255u;
                dst[x] = b | (g << 8) | (rr << 16) | (a << 24);
            }
        }
        if (y + 1 < y1) {
            int addY = ClampInt(y + r + 1, 0, H - 1);
            int remY = ClampInt(y - r, 0, H - 1);
            const UINT32* addRow = src + (size_t)addY * W;
            const UINT32* remRow = src + (size_t)remY * W;
            for (int x = 0; x < W; x++) {
                UINT32 va = addRow[x], vr = remRow[x];
                sums[x * 4] += (int)(va & 255) - (int)(vr & 255);
                sums[x * 4 + 1] += (int)((va >> 8) & 255) - (int)((vr >> 8) & 255);
                sums[x * 4 + 2] += (int)((va >> 16) & 255) - (int)((vr >> 16) & 255);
                if (alphaMode) sums[x * 4 + 3] += (int)(va >> 24) - (int)(vr >> 24);
            }
        }
    }
    free(sums);
}

// Blur along the actual motion vector. Generic diagonal directions are
// sampled at every integer column (or row) along the major axis with
// sub-pixel interpolation on the minor axis. This gives a contiguous smooth
// line integral with no 2-px comb gaps for every angle, while needing only
// one or two source loads per tap instead of 4-way bilinear on every tap.
template <bool MAJOR_X, bool SAFE>
static inline UINT32 BlurDirPixel(int x, int y, int W, int H, uint64_t recip) {
    int taps = g_blurTaps;
    const UINT32* src = g_blurSrc;
    uint32_t sb = 0, sg = 0, sr = 0, sa = 0;
    for (int k = 0; k < taps; k++) {
        int dx = g_blurTapDx[k], dy = g_blurTapDy[k];
        int w00 = g_blurTapW00[k], w10 = g_blurTapW10[k];
        int w01 = g_blurTapW01[k], w11 = g_blurTapW11[k];
        int x0, x1, y0, y1;
        if (SAFE) {
            x0 = x + dx; x1 = x0 + 1;
            y0 = y + dy; y1 = y0 + 1;
        } else {
            x0 = ClampInt(x + dx, 0, W - 1);
            x1 = ClampInt(x + dx + 1, 0, W - 1);
            y0 = ClampInt(y + dy, 0, H - 1);
            y1 = ClampInt(y + dy + 1, 0, H - 1);
        }
        const UINT32* r0 = src + (size_t)y0 * W;
        const UINT32* r1 = src + (size_t)y1 * W;
        UINT32 p00 = r0[x0], p10 = r0[x1], p01 = r1[x0], p11 = r1[x1];
        sb += (p00 & 255u) * (uint32_t)w00 + (p10 & 255u) * (uint32_t)w10 +
              (p01 & 255u) * (uint32_t)w01 + (p11 & 255u) * (uint32_t)w11;
        sg += ((p00 >> 8) & 255u) * (uint32_t)w00 + ((p10 >> 8) & 255u) * (uint32_t)w10 +
              ((p01 >> 8) & 255u) * (uint32_t)w01 + ((p11 >> 8) & 255u) * (uint32_t)w11;
        sr += ((p00 >> 16) & 255u) * (uint32_t)w00 + ((p10 >> 16) & 255u) * (uint32_t)w10 +
              ((p01 >> 16) & 255u) * (uint32_t)w01 + ((p11 >> 16) & 255u) * (uint32_t)w11;
        if (g_blurAlphaMode) {
            sa += ((p00 >> 24) & 255u) * (uint32_t)w00 + ((p10 >> 24) & 255u) * (uint32_t)w10 +
                  ((p01 >> 24) & 255u) * (uint32_t)w01 + ((p11 >> 24) & 255u) * (uint32_t)w11;
        }
    }
    int ab = (int)(((uint64_t)sb * recip) >> 32);
    int ag = (int)(((uint64_t)sg * recip) >> 32);
    int ar = (int)(((uint64_t)sr * recip) >> 32);
    if (ab > 255) ab = 255;
    if (ag > 255) ag = 255;
    if (ar > 255) ar = 255;
    if (g_blurAlphaMode) {
        int aa = (int)(((uint64_t)sa * recip) >> 32);
        if (aa > 255) aa = 255;
        return (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | ((UINT32)aa << 24);
    }
    UINT32 a = src[(size_t)y * W + x] >> 24;
    if (a != 255) {
        ab = (ab * (int)a + 127) / 255;
        ag = (ag * (int)a + 127) / 255;
        ar = (ar * (int)a + 127) / 255;
    }
    return (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | (a << 24);
}

static inline __m128i BlurChannel4(__m128i q00, __m128i q10, __m128i q01, __m128i q11,
                                   int shift, __m128i w00v, __m128i w10v, __m128i w01v, __m128i w11v,
                                   __m128i m255, __m128i zero) {
    if (shift) {
        q00 = _mm_srli_epi32(q00, shift);
        q10 = _mm_srli_epi32(q10, shift);
        q01 = _mm_srli_epi32(q01, shift);
        q11 = _mm_srli_epi32(q11, shift);
    }
    q00 = _mm_and_si128(q00, m255);
    q10 = _mm_and_si128(q10, m255);
    q01 = _mm_and_si128(q01, m255);
    q11 = _mm_and_si128(q11, m255);
    __m128i s00 = _mm_mullo_epi16(_mm_packs_epi32(q00, zero), w00v);
    __m128i s10 = _mm_mullo_epi16(_mm_packs_epi32(q10, zero), w10v);
    __m128i s01 = _mm_mullo_epi16(_mm_packs_epi32(q01, zero), w01v);
    __m128i s11 = _mm_mullo_epi16(_mm_packs_epi32(q11, zero), w11v);
    __m128i sum = _mm_add_epi16(_mm_add_epi16(s00, s10), _mm_add_epi16(s01, s11));
    return _mm_unpacklo_epi16(sum, zero);
}

static inline void AddBlurTapRowSSE(int* ab, int* ag, int* ar, int* aa,
                                    const UINT32* p00, const UINT32* p10,
                                    const UINT32* p01, const UINT32* p11,
                                    int n, int w00, int w10, int w01, int w11) {
    __m128i zero = _mm_setzero_si128();
    __m128i m255 = _mm_set1_epi32(0xFF);
    __m128i w00v = _mm_set1_epi16((short)w00);
    __m128i w10v = _mm_set1_epi16((short)w10);
    __m128i w01v = _mm_set1_epi16((short)w01);
    __m128i w11v = _mm_set1_epi16((short)w11);
    int i = 0;
    for (; i + 4 <= n; i += 4) {
        __m128i q00 = _mm_loadu_si128((const __m128i*)(p00 + i));
        __m128i q10 = _mm_loadu_si128((const __m128i*)(p10 + i));
        __m128i q01 = _mm_loadu_si128((const __m128i*)(p01 + i));
        __m128i q11 = _mm_loadu_si128((const __m128i*)(p11 + i));
        __m128i b = BlurChannel4(q00, q10, q01, q11, 0, w00v, w10v, w01v, w11v, m255, zero);
        __m128i g = BlurChannel4(q00, q10, q01, q11, 8, w00v, w10v, w01v, w11v, m255, zero);
        __m128i r = BlurChannel4(q00, q10, q01, q11, 16, w00v, w10v, w01v, w11v, m255, zero);
        _mm_storeu_si128((__m128i*)(ab + i), _mm_add_epi32(_mm_loadu_si128((const __m128i*)(ab + i)), b));
        _mm_storeu_si128((__m128i*)(ag + i), _mm_add_epi32(_mm_loadu_si128((const __m128i*)(ag + i)), g));
        _mm_storeu_si128((__m128i*)(ar + i), _mm_add_epi32(_mm_loadu_si128((const __m128i*)(ar + i)), r));
        if (aa) {
            __m128i a = BlurChannel4(q00, q10, q01, q11, 24, w00v, w10v, w01v, w11v, m255, zero);
            _mm_storeu_si128((__m128i*)(aa + i), _mm_add_epi32(_mm_loadu_si128((const __m128i*)(aa + i)), a));
        }
    }
    for (; i < n; i++) {
        UINT32 q00 = p00[i], q10 = p10[i], q01 = p01[i], q11 = p11[i];
        ab[i] += (int)((q00 & 255u) * w00 + (q10 & 255u) * w10 + (q01 & 255u) * w01 + (q11 & 255u) * w11);
        ag[i] += (int)(((q00 >> 8) & 255u) * w00 + ((q10 >> 8) & 255u) * w10 +
                       ((q01 >> 8) & 255u) * w01 + ((q11 >> 8) & 255u) * w11);
        ar[i] += (int)(((q00 >> 16) & 255u) * w00 + ((q10 >> 16) & 255u) * w10 +
                       ((q01 >> 16) & 255u) * w01 + ((q11 >> 16) & 255u) * w11);
        if (aa) {
            aa[i] += (int)(((q00 >> 24) & 255u) * w00 + ((q10 >> 24) & 255u) * w10 +
                           ((q01 >> 24) & 255u) * w01 + ((q11 >> 24) & 255u) * w11);
        }
    }
}

template <bool MAJOR_X>
static void BlurDirRows(int part, int parts) {
    int W = g_blurW, H = g_blurH;
    int taps = g_blurTaps;
    if (taps < 1) return;
    uint64_t total = (uint64_t)taps * 256ull;
    uint64_t recip = ((1ull << 32) + total / 2) / total;
    int minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (int k = 0; k < taps; k++) {
        int dx = g_blurTapDx[k], dy = g_blurTapDy[k];
        // The bilinear kernel always loads the +1 column/row neighbor, even
        // when its weight is zero, so bounds must include it.
        int ex = dx + 1;
        int ey = dy + 1;
        if (dx < minX) minX = dx;
        if (ex > maxX) maxX = ex;
        if (dy < minY) minY = dy;
        if (ey > maxY) maxY = ey;
    }
    int safeX0 = -minX; if (safeX0 < 0) safeX0 = 0;
    int safeX1 = W - maxX; if (safeX1 > W) safeX1 = W;
    int safeY0 = -minY; if (safeY0 < 0) safeY0 = 0;
    int safeY1 = H - maxY; if (safeY1 > H) safeY1 = H;
    if (safeX1 < safeX0) safeX1 = safeX0;
    if (safeY1 < safeY0) safeY1 = safeY0;
    int y0 = H * part / parts, y1 = H * (part + 1) / parts;
    UINT32* outBuf = g_blurWriteTarget;
    const UINT32* src = g_blurSrc;
    if (!outBuf || !src) return;
    int n = safeX1 - safeX0;
    bool alphaMode = g_blurAlphaMode;
    int* acc = nullptr;
    if (n > 0) {
        acc = (int*)malloc((size_t)W * (alphaMode ? 4 : 3) * sizeof(int));
        if (!acc) return;
    }
    int* abuf = acc;
    int* gbuf = acc ? acc + W : nullptr;
    int* rbuf = acc ? acc + 2 * W : nullptr;
    int* aabuf = (acc && alphaMode) ? acc + 3 * W : nullptr;
    for (int y = y0; y < y1; y++) {
        UINT32* dst = outBuf + (size_t)y * W;
        bool rowSafe = (y >= safeY0 && y < safeY1);
        if (!rowSafe) {
            for (int x = 0; x < W; x++) dst[x] = BlurDirPixel<MAJOR_X, false>(x, y, W, H, recip);
            continue;
        }
        for (int x = 0; x < safeX0; x++) dst[x] = BlurDirPixel<MAJOR_X, false>(x, y, W, H, recip);
        for (int x = safeX1; x < W; x++) dst[x] = BlurDirPixel<MAJOR_X, false>(x, y, W, H, recip);
        if (n <= 0) continue;
        memset(abuf + safeX0, 0, (size_t)n * sizeof(int));
        memset(gbuf + safeX0, 0, (size_t)n * sizeof(int));
        memset(rbuf + safeX0, 0, (size_t)n * sizeof(int));
        if (aabuf) memset(aabuf + safeX0, 0, (size_t)n * sizeof(int));
        for (int k = 0; k < taps; k++) {
            int dx = g_blurTapDx[k], dy = g_blurTapDy[k];
            const UINT32* row0 = src + (size_t)(y + dy) * W + safeX0 + dx;
            const UINT32* row1 = row0 + W;
            AddBlurTapRowSSE(abuf + safeX0, gbuf + safeX0, rbuf + safeX0,
                             aabuf ? aabuf + safeX0 : nullptr,
                             row0, row0 + 1, row1, row1 + 1, n,
                             g_blurTapW00[k], g_blurTapW10[k], g_blurTapW01[k], g_blurTapW11[k]);
        }
        const UINT32* maskRow = src + (size_t)y * W;
        for (int i = 0; i < n; i++) {
            int x = safeX0 + i;
            int ab = (int)(((uint64_t)(uint32_t)abuf[x] * recip) >> 32);
            int ag = (int)(((uint64_t)(uint32_t)gbuf[x] * recip) >> 32);
            int ar = (int)(((uint64_t)(uint32_t)rbuf[x] * recip) >> 32);
            if (ab > 255) ab = 255;
            if (ag > 255) ag = 255;
            if (ar > 255) ar = 255;
            if (aabuf) {
                int aa = (int)(((uint64_t)(uint32_t)aabuf[x] * recip) >> 32);
                if (aa > 255) aa = 255;
                dst[x] = (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | ((UINT32)aa << 24);
            } else {
                UINT32 a = maskRow[x] >> 24;
                if (a != 255) {
                    ab = (ab * (int)a + 127) / 255;
                    ag = (ag * (int)a + 127) / 255;
                    ar = (ar * (int)a + 127) / 255;
                }
                dst[x] = (UINT32)ab | ((UINT32)ag << 8) | ((UINT32)ar << 16) | (a << 24);
            }
        }
    }
    free(acc);
}

static void BlurDirectionalJob(int part, int parts) {
    if (!g_blurSrc || !g_blurWriteTarget ||
        g_blurW <= 0 || g_blurH <= 0 || g_blurRX <= 0) return;
    if (g_blurMajorX) BlurDirRows<true>(part, parts);
    else BlurDirRows<false>(part, parts);
}

// Estimate the target blur radius and direction from the smoothed window
// velocity vector. Velocity is updated on every changed position sample in
// AppendHistorySample; it is held across normal inter-sample gaps and decays
// quickly to zero once the window stops moving, so blur never sticks while the
// window is still.
// Linear speed -> blur intensity in [0, 1], clamped at the configured minimum
// and maximum speeds. Direction is handled separately from the velocity vector.
static inline double BlurStrengthFromSpeed(double speed) {
    if (speed <= BLUR_START_SPEED) return 0.0;
    if (speed >= BLUR_FULL_SPEED) return 1.0;
    return (speed - BLUR_START_SPEED) / (BLUR_FULL_SPEED - BLUR_START_SPEED);
}

static void ComputeBlurTarget(float* outRadius, float* outDirX, float* outDirY) {
    double nowD = QpcMs();
    double rawSpeed = 0.0;
    double dirDx = 0.0, dirDy = 0.0;
    bool haveDir = false;
    bool crossGuard = g_crossGuard.load(std::memory_order_relaxed);

    AcquireSRWLockShared(&g_histLock);
    int hn = g_histN;
    // Scalar intensity speed: path length over the short timestamped window.
    // Using path speed instead of net-vector magnitude means a reversal cannot
    // cancel the speed and collapse the blur radius while the window is still
    // moving quickly.
    double speedCut = nowD - BLUR_SPEED_WINDOW_MS;
    int firstSpeed = -1, lastSpeed = -1;
    double path = 0.0;
    for (int i = 0; i < hn; i++) {
        if (g_hist[i].td < speedCut) continue;
        if (firstSpeed < 0) {
            firstSpeed = i;
            lastSpeed = i;
            continue;
        }
        path += EdgeStepDist(g_hist[i - 1], g_hist[i]);
        lastSpeed = i;
    }
    if (firstSpeed >= 0 && lastSpeed > firstSpeed) {
        double dt = g_hist[lastSpeed].td - g_hist[firstSpeed].td;
        if (dt > 0.001) rawSpeed = path * 1000.0 / dt;
    }

    // Direction target: net displacement over a short timestamped window gives
    // a stable heading without per-sample differentiation noise or a long lag.
    // If the net displacement is tiny at a turnaround, fall back to the most
    // recent nonzero step within the same short history; line orientation is
    // symmetric modulo 180 degrees, so a pure reversal keeps its line.
    double dirCut = nowD - BLUR_DIR_WINDOW_MS;
    int firstDir = -1;
    for (int i = 0; i < hn; i++) {
        if (g_hist[i].td >= dirCut) {
            firstDir = i;
            break;
        }
    }
    if (firstDir >= 0 && hn - 1 > firstDir) {
        double dx = (double)g_hist[hn - 1].x - g_hist[firstDir].x;
        double dy = (double)g_hist[hn - 1].y - g_hist[firstDir].y;
        double mag = sqrt(dx * dx + dy * dy);
        if (mag >= BLUR_DIR_MIN_DISP_PX) {
            dirDx = dx / mag;
            dirDy = dy / mag;
            haveDir = true;
        }
    }
    if (!haveDir && hn > 1) {
        for (int i = hn - 2; i >= 0 && i >= hn - 40; i--) {
            if (g_hist[i].td < nowD - 24.0) break;
            double dx = (double)g_hist[hn - 1].x - g_hist[i].x;
            double dy = (double)g_hist[hn - 1].y - g_hist[i].y;
            double mag = sqrt(dx * dx + dy * dy);
            if (mag >= 0.25) {
                dirDx = dx / mag;
                dirDy = dy / mag;
                haveDir = true;
                break;
            }
        }
    }
    double lastMoveD = g_velLastTd;
    ReleaseSRWLockShared(&g_histLock);

    LONGLONG graceT = g_velGraceT.load(std::memory_order_relaxed);
    if ((double)graceT > lastMoveD) lastMoveD = (double)graceT;
    double age = lastMoveD > 0.0 ? nowD - lastMoveD : 1e9;
    if (age < 0.0) age = 0.0;
    if (crossGuard) {
        rawSpeed = g_blurSpeedCache;
        if (g_blurDirCacheValid) {
            dirDx = g_blurDirCacheX;
            dirDy = g_blurDirCacheY;
            haveDir = true;
        }
        age = 0.0;
    } else {
        if (age > BLUR_VEL_HOLD_MS) {
            rawSpeed *= exp(-(age - BLUR_VEL_HOLD_MS) / BLUR_VEL_DECAY_MS);
        }
        g_blurSpeedCache = rawSpeed;
        if (haveDir) {
            g_blurDirCacheX = (float)dirDx;
            g_blurDirCacheY = (float)dirDy;
            g_blurDirCacheValid = true;
        } else if (g_blurDirCacheValid) {
            dirDx = g_blurDirCacheX;
            dirDy = g_blurDirCacheY;
            haveDir = true;
        }
    }

    double speed = rawSpeed > 0.0 ? rawSpeed : 0.0;
    g_dbgVelSpeed = (float)speed;
    g_dbgVelX = haveDir ? (float)(dirDx * speed) : 0.0f;
    g_dbgVelY = haveDir ? (float)(dirDy * speed) : 0.0f;
    g_dbgVelAge = (float)age;
    float dirX = 0.0f, dirY = 0.0f;
    if (haveDir) {
        dirX = (float)dirDx;
        dirY = (float)dirDy;
    } else if (speed > 1.0) {
        dirX = 0.0f;
        dirY = -1.0f;
    }
    int amount = g_blurAmount.load(std::memory_order_relaxed);
    if (amount < BLUR_AMOUNT_MIN) amount = BLUR_AMOUNT_MIN;
    if (amount > BLUR_AMOUNT_MAX) amount = BLUR_AMOUNT_MAX;
    double maxRadius = (double)MAX_BLUR_RADIUS * (double)amount / 200.0 * (double)g_spriteDpiScale;
    // Linear speed -> radius (proportional to speed, clamped), matching a
    // half-frame shutter look without the old per-axis squared dependence.
    double x = BlurStrengthFromSpeed(speed);
    *outRadius = (float)(x * maxRadius);
    *outDirX = dirX;
    *outDirY = dirY;
}

// Directional blur pass over an arbitrary source buffer (full sprite or its
// half-resolution copy). The source/dimensions/scratch pointers are published
// in globals for the worker-pool jobs.
static bool RenderBlurPassOn(const UINT32* src, int W, int H, int r, float dirX, float dirY,
                             UINT32* dest, UINT32* tmp, double tapStep) {
    if (r <= 0 || !dest || !src || W <= 0 || H <= 0) return false;
    int maxR = (W < H ? W : H) - 1;
    if (maxR < 0) maxR = 0;
    if (r > maxR / 2) r = maxR / 2;
    if (r <= 0) return false;
    double dx = dirX, dy = dirY;
    double mag = sqrt(dx * dx + dy * dy);
    if (mag < 0.01) {
        dx = 0.0;
        dy = -1.0;
    } else {
        dx /= mag;
        dy /= mag;
    }
    g_blurSrc = src;
    g_blurW = W;
    g_blurH = H;
    g_blurTmpCur = tmp;
    g_blurWriteTarget = dest;
    g_blurRX = r;
    g_blurRY = 0;
    if (fabs(dx) >= 0.995) {
        g_blurRX = r;
        g_blurRY = 0;
        RunParallel(BlurHJob);
    } else if (fabs(dy) >= 0.995) {
        g_blurRX = 0;
        g_blurRY = r;
        RunParallel(BlurVJob);
    } else {
        bool majorX = fabs(dx) >= fabs(dy);
        double major = majorX ? dx : dy;
        double minor = majorX ? dy : dx;
        double absMajor = fabs(major);
        double maxOff = (double)r * absMajor;
        if (tapStep < 0.25) tapStep = 0.25;
        int maxK = (int)floor(maxOff / tapStep + 0.5);
        if (maxK < 1) maxK = 1;
        int taps = 2 * maxK + 1;
        if (taps > MAX_BLUR_TAPS) {
            taps = MAX_BLUR_TAPS;
            if ((taps & 1) == 0) taps--;
            maxK = taps / 2;
            tapStep = maxOff > 0.0 ? maxOff / (double)maxK : 1.0;
            if (tapStep < 0.25) tapStep = 0.25;
        }
        double slope = fabs(major) > 1e-6 ? minor / major : 0.0;
        g_blurMajorX = majorX;
        g_blurTaps = taps;
        for (int k = 0; k < taps; k++) {
            double off = (double)(k - maxK) * tapStep;
            double fx = majorX ? off : off * slope;
            double fy = majorX ? off * slope : off;
            int ix = (int)floor(fx);
            int iy = (int)floor(fy);
            int wx = (int)lround((fx - (double)ix) * 256.0);
            int wy = (int)lround((fy - (double)iy) * 256.0);
            if (wx < 0) wx = 0;
            if (wx > 256) wx = 256;
            if (wy < 0) wy = 0;
            if (wy > 256) wy = 256;
            int w00 = ((256 - wx) * (256 - wy) + 128) >> 8;
            int w10 = (wx * (256 - wy) + 128) >> 8;
            int w01 = ((256 - wx) * wy + 128) >> 8;
            int w11 = 256 - w00 - w10 - w01;
            if (w11 < 0) {
                w00 += w11;
                if (w00 < 0) w00 = 0;
                w11 = 256 - w00 - w10 - w01;
                if (w11 < 0) w11 = 0;
            }
            g_blurTapDx[k] = ix;
            g_blurTapDy[k] = iy;
            g_blurTapW00[k] = w00;
            g_blurTapW10[k] = w10;
            g_blurTapW01[k] = w01;
            g_blurTapW11[k] = w11;
        }
        RunParallel(BlurDirectionalJob);
    }
    g_blurWriteTarget = nullptr;
    return true;
}

static bool RenderBlurPass(int r, float dirX, float dirY, UINT32* dest) {
    return RenderBlurPassOn(g_sprite, g_spriteW, g_spriteH, r, dirX, dirY, dest, g_blurTmp, 1.0);
}

static void BlendBlurBuffers(const UINT32* lo, const UINT32* hi, UINT32* dst, size_t n, float frac) {
    UINT32 wi = (UINT32)lround((double)frac * 256.0);
    if (wi > 256) wi = 256;
    UINT32 wo = 256 - wi;
    size_t i = 0;
    __m128i woV = _mm_set1_epi16((short)wo);
    __m128i wiV = _mm_set1_epi16((short)wi);
    __m128i rnd = _mm_set1_epi16(128);
    __m128i zero = _mm_setzero_si128();
    for (; i + 4 <= n; i += 4) {
        __m128i p = _mm_loadu_si128((const __m128i*)(lo + i));
        __m128i q = _mm_loadu_si128((const __m128i*)(hi + i));
        __m128i pl = _mm_unpacklo_epi8(p, zero), ph = _mm_unpackhi_epi8(p, zero);
        __m128i ql = _mm_unpacklo_epi8(q, zero), qh = _mm_unpackhi_epi8(q, zero);
        __m128i rl = _mm_add_epi16(_mm_add_epi16(_mm_mullo_epi16(pl, woV), _mm_mullo_epi16(ql, wiV)), rnd);
        __m128i rh = _mm_add_epi16(_mm_add_epi16(_mm_mullo_epi16(ph, woV), _mm_mullo_epi16(qh, wiV)), rnd);
        rl = _mm_srli_epi16(rl, 8);
        rh = _mm_srli_epi16(rh, 8);
        _mm_storeu_si128((__m128i*)(dst + i), _mm_packus_epi16(rl, rh));
    }
    for (; i < n; i++) {
        UINT32 p = lo[i], q = hi[i];
        UINT32 b = ((p & 255u) * wo + (q & 255u) * wi + 128u) >> 8;
        UINT32 g = (((p >> 8) & 255u) * wo + ((q >> 8) & 255u) * wi + 128u) >> 8;
        UINT32 r = (((p >> 16) & 255u) * wo + ((q >> 16) & 255u) * wi + 128u) >> 8;
        UINT32 a = (((p >> 24) & 255u) * wo + ((q >> 24) & 255u) * wi + 128u) >> 8;
        dst[i] = b | (g << 8) | (r << 16) | (a << 24);
    }
}

// ---- half-resolution blur pyramid ----
// A cached half-size copy of the current sprite is blurred with half the
// radius and bilinearly upscaled. Tap spacing stays <= 2 full-resolution px,
// the blur is still a continuous line integral along the true velocity angle,
// and the work drops by roughly 4x (plus much better cache locality).
static void DownscaleHalfJob(int part, int parts) {
    const UINT32* src = g_blurSrc;
    UINT32* dst = g_blurWriteTarget;
    int W = g_blurW, H = g_blurH;
    int W2 = g_spriteHalfW, H2 = g_spriteHalfH;
    if (!src || !dst || W <= 0 || H <= 0 || W2 <= 0 || H2 <= 0) return;
    int y0 = H2 * part / parts, y1 = H2 * (part + 1) / parts;
    for (int y = y0; y < y1; y++) {
        int sy0 = y * 2;
        int sy1 = sy0 + 1 < H ? sy0 + 1 : sy0;
        const UINT32* r0 = src + (size_t)sy0 * W;
        const UINT32* r1 = src + (size_t)sy1 * W;
        UINT32* out = dst + (size_t)y * W2;
        for (int x = 0; x < W2; x++) {
            int sx0 = x * 2;
            int sx1 = sx0 + 1 < W ? sx0 + 1 : sx0;
            UINT32 p00 = r0[sx0], p01 = r0[sx1], p10 = r1[sx0], p11 = r1[sx1];
            UINT32 b = ((p00 & 255u) + (p01 & 255u) + (p10 & 255u) + (p11 & 255u) + 2u) >> 2;
            UINT32 g = (((p00 >> 8) & 255u) + ((p01 >> 8) & 255u) + ((p10 >> 8) & 255u) + ((p11 >> 8) & 255u) + 2u) >> 2;
            UINT32 r = (((p00 >> 16) & 255u) + ((p01 >> 16) & 255u) + ((p10 >> 16) & 255u) + ((p11 >> 16) & 255u) + 2u) >> 2;
            UINT32 a = (((p00 >> 24) & 255u) + ((p01 >> 24) & 255u) + ((p10 >> 24) & 255u) + ((p11 >> 24) & 255u) + 2u) >> 2;
            out[x] = b | (g << 8) | (r << 16) | (a << 24);
        }
    }
}

static void EnsureSpriteHalf() {
    if (!g_sprite || g_spriteW <= 0 || g_spriteH <= 0) return;
    int W2 = (g_spriteW + 1) / 2;
    int H2 = (g_spriteH + 1) / 2;
    size_t n = (size_t)W2 * (size_t)H2;
    if ((int)n > g_spriteHalfCap || !g_spriteHalf) {
        UINT32* np = (UINT32*)realloc(g_spriteHalf, n * 4);
        if (!np) return;
        g_spriteHalf = np;
        g_spriteHalfCap = (int)n;
        g_spriteHalfVer = 0;
    }
    g_spriteHalfW = W2;
    g_spriteHalfH = H2;
    if (g_spriteHalfVer == g_spriteVersion && g_spriteHalf) return;
    g_blurSrc = g_sprite;
    g_blurW = g_spriteW;
    g_blurH = g_spriteH;
    g_blurWriteTarget = g_spriteHalf;
    RunParallel(DownscaleHalfJob);
    g_blurWriteTarget = nullptr;
    g_blurSrc = nullptr;
    g_spriteHalfVer = g_spriteVersion;
}

// Bilinear upscale of a half-resolution blurred buffer back to full sprite
// resolution, masked by the crisp sprite silhouette. Coordinate/weight tables
// are prepared once per call so the inner loop is pure integer math.
static const UINT32* g_upSrc;
static UINT32* g_upDst;
static const UINT32* g_upMaskSrc;
static int g_upSrcW, g_upSrcH, g_upDstW, g_upDstH;
static int g_upX0[8192], g_upX1[8192], g_upWx[8192];
static int g_upY0[8192], g_upY1[8192], g_upWy[8192];
static void UpscaleBlurBandJob(int part, int parts) {
    const UINT32* src = g_upSrc;
    UINT32* dst = g_upDst;
    const UINT32* mask = g_upMaskSrc;
    int W = g_upDstW, H = g_upDstH;
    int lw = g_upSrcW, lh = g_upSrcH;
    if (!src || !dst || !mask || W <= 0 || H <= 0 || lw <= 0 || lh <= 0) return;
    UINT32* rowV = (UINT32*)malloc((size_t)lw * 4);
    if (!rowV) return;
    int y0 = H * part / parts, y1 = H * (part + 1) / parts;
    bool exact2x = (W == 2 * lw && H == 2 * lh);
    __m128i zero = _mm_setzero_si128();
    __m128i w64v = _mm_set1_epi16(64);
    __m128i w192v = _mm_set1_epi16(192);
    __m128i rndv = _mm_set1_epi16(128);
    for (int y = y0; y < y1; y++) {
        int yA = g_upY0[y];
        int yB = g_upY1[y];
        int wy = g_upWy[y];
        int wy0 = 256 - wy;
        const UINT32* rowA = src + (size_t)yA * lw;
        const UINT32* rowB = src + (size_t)yB * lw;
        if (yA == yB || wy == 0) {
            memcpy(rowV, rowA, (size_t)lw * 4);
        } else {
            for (int k = 0; k < lw; k++) {
                UINT32 p0 = rowA[k], p1 = rowB[k];
                UINT32 b = ((p0 & 255u) * wy0 + (p1 & 255u) * wy + 128u) >> 8;
                UINT32 g = (((p0 >> 8) & 255u) * wy0 + ((p1 >> 8) & 255u) * wy + 128u) >> 8;
                UINT32 r = (((p0 >> 16) & 255u) * wy0 + ((p1 >> 16) & 255u) * wy + 128u) >> 8;
                UINT32 a = (((p0 >> 24) & 255u) * wy0 + ((p1 >> 24) & 255u) * wy + 128u) >> 8;
                rowV[k] = b | (g << 8) | (r << 16) | (a << 24);
            }
        }
        const UINT32* maskRow = mask + (size_t)y * W;
        UINT32* out = dst + (size_t)y * W;
        bool rowOpaque = g_spriteRowOpaque && g_spriteRowOpaque[y];
        if (g_upAlphaMode) {
            // Transparent content: bilinear upscale all premultiplied RGBA
            // channels of the blurred low-res image; do not re-mask with the
            // crisp source alpha (that would discard the blurred alpha/edge).
            for (int x = 0; x < W; x++) {
                int xA = g_upX0[x];
                int xB = g_upX1[x];
                int wx = g_upWx[x];
                int wx0 = 256 - wx;
                UINT32 p0 = rowV[xA], p1 = rowV[xB];
                UINT32 b = ((p0 & 255u) * wx0 + (p1 & 255u) * wx + 128u) >> 8;
                UINT32 g = (((p0 >> 8) & 255u) * wx0 + ((p1 >> 8) & 255u) * wx + 128u) >> 8;
                UINT32 r = (((p0 >> 16) & 255u) * wx0 + ((p1 >> 16) & 255u) * wx + 128u) >> 8;
                UINT32 a = (((p0 >> 24) & 255u) * wx0 + ((p1 >> 24) & 255u) * wx + 128u) >> 8;
                out[x] = b | (g << 8) | (r << 16) | (a << 24);
            }
            continue;
        }
        if (exact2x && rowOpaque) {
            // Fast 2x upsample of all-opaque rows using 4-channel SIMD
            // interpolation. x=0 and x=W-1 clamp to the edge low-res pixel;
            // each interior pair (2k+1, 2k+2) blends rowV[k]/rowV[k+1] 3:1.
            out[0] = rowV[0] | 0xFF000000u;
            for (int k = 0; k + 1 < lw; k++) {
                __m128i p0 = _mm_unpacklo_epi8(_mm_cvtsi32_si128((int)rowV[k]), zero);
                __m128i p1 = _mm_unpacklo_epi8(_mm_cvtsi32_si128((int)rowV[k + 1]), zero);
                __m128i o1 = _mm_srli_epi16(_mm_add_epi16(
                    _mm_add_epi16(_mm_mullo_epi16(p0, w192v), _mm_mullo_epi16(p1, w64v)), rndv), 8);
                __m128i o2 = _mm_srli_epi16(_mm_add_epi16(
                    _mm_add_epi16(_mm_mullo_epi16(p0, w64v), _mm_mullo_epi16(p1, w192v)), rndv), 8);
                int x1 = 2 * k + 1;
                int x2 = 2 * k + 2;
                out[x1] = (UINT32)_mm_cvtsi128_si32(_mm_packus_epi16(o1, zero)) | 0xFF000000u;
                out[x2] = (UINT32)_mm_cvtsi128_si32(_mm_packus_epi16(o2, zero)) | 0xFF000000u;
            }
            out[W - 1] = rowV[lw - 1] | 0xFF000000u;
            continue;
        }
        for (int x = 0; x < W; x++) {
            UINT32 a = maskRow[x] >> 24;
            if (!a) { out[x] = 0; continue; }
            int xA = g_upX0[x];
            int xB = g_upX1[x];
            int wx = g_upWx[x];
            int wx0 = 256 - wx;
            UINT32 p0 = rowV[xA], p1 = rowV[xB];
            UINT32 b = ((p0 & 255u) * wx0 + (p1 & 255u) * wx + 128u) >> 8;
            UINT32 g = (((p0 >> 8) & 255u) * wx0 + ((p1 >> 8) & 255u) * wx + 128u) >> 8;
            UINT32 r = (((p0 >> 16) & 255u) * wx0 + ((p1 >> 16) & 255u) * wx + 128u) >> 8;
            if (a != 255) {
                b = (b * a + 127u) / 255u;
                g = (g * a + 127u) / 255u;
                r = (r * a + 127u) / 255u;
            }
            out[x] = b | (g << 8) | (r << 16) | (a << 24);
        }
    }
    free(rowV);
}

// Render a directionally blurred full-resolution sprite at arbitrary radius.
// Uses the full sprite for very small radii and the cached half-res pyramid
// above BLUR_HALF_MIN_PX. Fractional radii blend adjacent kernels so radius
// changes stay continuous (no single-step blur snaps).
static bool RenderBlurRaster(float R, float dirX, float dirY, UINT32* dest) {
#ifdef WAT_DIAG
    double diagR0 = QpcMs();
    double diagP1 = 0, diagP2 = 0, diagP3 = 0;
    int diagPath = 0;
    float diagRq = R;
#endif
    if (!g_sprite || !dest || g_spriteW <= 0 || g_spriteH <= 0) return false;
    if (R < 0.0f) R = 0.0f;
    float maxBlur = (float)MAX_BLUR_RADIUS * g_spriteDpiScale;
    if (R > maxBlur) R = maxBlur;
    int W = g_spriteW, H = g_spriteH;
    int maxR = (W < H ? W : H) - 1;
    if (maxR < 0) maxR = 0;
    float maxBySprite = maxR / 2.0f;
    if (R > maxBySprite) R = maxBySprite;
    if (R <= 0.001f) return false;
    g_blurAlphaMode = g_spriteContentAlpha;
    g_upAlphaMode = g_spriteContentAlpha;
    if (R >= BLUR_HALF_MIN_PX) {
        EnsureSpriteHalf();
        int lw = g_spriteHalfW, lh = g_spriteHalfH;
        if (g_spriteHalf && g_spriteHalfVer == g_spriteVersion && lw > 1 && lh > 1 &&
            g_blurLowA && g_blurLowB && g_blurLowTmp) {
            float Rlow = R * 0.5f;
            int rLo = (int)floor((double)Rlow + 1e-4);
            float frac = Rlow - (float)rLo;
            if (frac < 0.02f) frac = 0.0f;
            else if (frac > 0.98f) { rLo++; frac = 0.0f; }
            int maxLow = ((lw < lh ? lw : lh) - 1) / 2;
            if (rLo > maxLow) { rLo = maxLow; frac = 0.0f; }
            const UINT32* low = nullptr;
#ifdef WAT_DIAG
            diagPath = 1;
            double diagQ0 = QpcMs();
#endif
            if (rLo > 0) {
                if (!RenderBlurPassOn(g_spriteHalf, lw, lh, rLo, dirX, dirY, g_blurLowA, g_blurLowTmp, 0.5))
                    return false;
                low = g_blurLowA;
            } else {
                low = g_spriteHalf;
            }
#ifdef WAT_DIAG
            double diagQ1 = QpcMs();
            diagP1 = diagQ1 - diagQ0;
#endif
            if (frac > 0.0f) {
                if (RenderBlurPassOn(g_spriteHalf, lw, lh, rLo + 1, dirX, dirY, g_blurLowB, g_blurLowTmp, 0.5)) {
                    BlendBlurBuffers(low, g_blurLowB, g_blurLowA, (size_t)lw * (size_t)lh, frac);
                }
                low = g_blurLowA;
            } else if (rLo <= 0) {
                // Radius below one half-res pixel: blend crisp half-res source.
                low = g_spriteHalf;
            }
#ifdef WAT_DIAG
            double diagQ2 = QpcMs();
            diagP2 = diagQ2 - diagQ1;
#endif
            if (!low) return false;
            if (W > 8192 || H > 8192) return false;
            {
                double sxScale = (double)lw / (double)W;
                double syScale = (double)lh / (double)H;
                for (int x = 0; x < W; x++) {
                    double fx = ((double)x + 0.5) * sxScale - 0.5;
                    if (fx < 0.0) fx = 0.0;
                    if (fx > (double)(lw - 1)) fx = (double)(lw - 1);
                    int xA = (int)fx;
                    int xB = xA + 1 < lw ? xA + 1 : xA;
                    int wx = (int)lround((fx - (double)xA) * 256.0);
                    if (wx < 0) wx = 0;
                    if (wx > 256) wx = 256;
                    g_upX0[x] = xA; g_upX1[x] = xB; g_upWx[x] = wx;
                }
                for (int y = 0; y < H; y++) {
                    double fy = ((double)y + 0.5) * syScale - 0.5;
                    if (fy < 0.0) fy = 0.0;
                    if (fy > (double)(lh - 1)) fy = (double)(lh - 1);
                    int yA = (int)fy;
                    int yB = yA + 1 < lh ? yA + 1 : yA;
                    int wy = (int)lround((fy - (double)yA) * 256.0);
                    if (wy < 0) wy = 0;
                    if (wy > 256) wy = 256;
                    g_upY0[y] = yA; g_upY1[y] = yB; g_upWy[y] = wy;
                }
            }
            g_upSrc = low;
            g_upSrcW = lw;
            g_upSrcH = lh;
            g_upDst = dest;
            g_upMaskSrc = g_sprite;
            g_upDstW = W;
            g_upDstH = H;
            RunParallel(UpscaleBlurBandJob);
            g_upSrc = nullptr;
            g_upDst = nullptr;
            g_upMaskSrc = nullptr;
#ifdef WAT_DIAG
            diagP3 = QpcMs() - diagQ2;
            if (QpcMs() - diagR0 > 2.0) {
                DIAG("blur_phase,path=half,total=%.2f,p1=%.2f,p2=%.2f,up=%.2f,R=%.2f,rLow=%.2f,frac=%.2f",
                     QpcMs() - diagR0, diagP1, diagP2, diagP3, (double)diagRq, (double)Rlow, (double)frac);
            }
#endif
            return true;
        }
    }
    // Full-resolution path (very small radii or if the pyramid failed).
    int rLo = (int)floor((double)R + 1e-4);
    float frac = R - (float)rLo;
    if (frac < 0.02f) frac = 0.0f;
    else if (frac > 0.98f) { rLo++; frac = 0.0f; }
    int maxBlurInt = (int)floor((double)maxBlur + 1e-4);
    if (rLo > maxBlurInt) { rLo = maxBlurInt; frac = 0.0f; }
    if ((float)(rLo + 1) > maxBySprite + 1e-4f) frac = 0.0f;
    const UINT32* low = nullptr;
    if (rLo > 0) {
        if (!RenderBlurPass(rLo, dirX, dirY, dest)) return false;
        low = dest;
    } else {
        low = g_sprite;
    }
    if (frac > 0.0f) {
        if (!RenderBlurPass(rLo + 1, dirX, dirY, g_blurAlt)) return false;
        BlendBlurBuffers(low, g_blurAlt, dest, (size_t)W * (size_t)H, frac);
    } else if (rLo <= 0) {
        return false;
    }
    return true;
}

static bool UpdateTrailBlurBitmap(float radius, float dirX, float dirY) {
    if (!EnsureCrispBuffer()) return false;
#ifdef WAT_DIAG
    double diagT0 = QpcMs();
#endif
    float R = radius;
    if (R < 0) R = 0;
    if (R <= 0.001f || !g_sprite) {
        g_crispBlurRX = 0;
        g_crispBlurRY = 0;
        g_crispBlurRadius = 0;
        g_crispBlurDirX = dirX;
        g_crispBlurDirY = dirY;
        g_crispBlurSpriteVer = g_spriteVersion;
        g_crispValid = true;
        return false;
    }
    if (!RenderBlurRaster(R, dirX, dirY, g_blurOut)) {
        g_crispBlurRX = 0;
        g_crispBlurRY = 0;
        g_crispBlurRadius = 0;
        g_crispBlurDirX = dirX;
        g_crispBlurDirY = dirY;
        g_crispBlurSpriteVer = g_spriteVersion;
        g_crispValid = true;
        return false;
    }
    float maxBlur = (float)MAX_BLUR_RADIUS * g_spriteDpiScale;
    if (R > maxBlur) R = maxBlur;
    int maxR = ((g_spriteW < g_spriteH ? g_spriteW : g_spriteH) - 1) / 2;
    if (R > maxR) R = (float)maxR;
    g_crispBlurRX = (int)lround((double)R);
    g_crispBlurRY = 0;
    g_crispBlurRadius = R;
    g_crispBlurDirX = dirX;
    g_crispBlurDirY = dirY;
    g_crispBlurSpriteVer = g_spriteVersion;
    g_crispValid = true;
#ifdef WAT_DIAG
    DIAG("trail_blur,r=%d,live=%.2f,target=%.2f,dx=%.3f,dy=%.3f,amount=%d,t=%.1f,dt=%.3f,effR=%.2f,dpiScale=%.2f,vs=%.0f,vx=%.0f,vy=%.0f,vage=%.1f,alpha=%d",
         g_crispBlurRX, (double)g_liveBlur, (double)g_blurTargetDbg, dirX, dirY,
         g_blurAmount.load(std::memory_order_relaxed), QpcMs(), QpcMs() - diagT0, (double)R,
         (double)g_spriteDpiScale, g_dbgVelSpeed, g_dbgVelX, g_dbgVelY, g_dbgVelAge,
         g_spriteContentAlpha ? 1 : 0);
#endif
    return true;
}

// Render the hidden replacement head blur into its own buffer. The trail
// stamps keep using g_blurOut (normal speed-matched blur); this dedicated
// buffer is used while the head radius chases the live speed-matched radius.
static bool BuildHeadBlurBitmap(float radius, float dirX, float dirY) {
    if (!g_sprite || !g_headBlurOut || !g_headBlurAlt) return false;
    float R = radius;
    if (R < 0) R = 0;
    if (R <= 0.001f) {
        g_headBlurValid = false;
        return false;
    }
    if (!EnsureCrispBuffer()) {
        g_headBlurValid = false;
        return false;
    }
    if (!RenderBlurRaster(R, dirX, dirY, g_headBlurOut)) {
        g_headBlurValid = false;
        return false;
    }
    float maxBlur = (float)MAX_BLUR_RADIUS * g_spriteDpiScale;
    if (R > maxBlur) R = maxBlur;
    int maxR = ((g_spriteW < g_spriteH ? g_spriteW : g_spriteH) - 1) / 2;
    if (R > maxR) R = (float)maxR;
    g_headBlurRadius = R;
    g_headBlurDirX = dirX;
    g_headBlurDirY = dirY;
    g_headBlurSpriteVer = g_spriteVersion;
    g_headBlurValid = true;
    return true;
}

// Drive the hidden head's blur state once per rendered frame. The head radius
// chases the speed-matched trail radius continuously (eased rise, fast fall)
// and follows it all the way to crisp when the real window is slowing/stopped
// or released. Because motion is time-based and asymptotic, a stalled frame
// can never skip the whole transition in one step.
static void UpdateHeadBlend(double nowMs, float trailR, bool trailUsesBlur) {
    // Pacing-wait iterations refresh the live trail blur only; the head blur
    // transition must advance/build once per actually presented frame.
    if (g_skipHeadBlendUpdate) return;
    bool headVisible = !g_fadingOut && !g_trailAging && !g_inResize && g_activeSession && g_sprite &&
                       !g_restoreHoldActive && (g_realHidden || g_releaseDefocus || g_hideWanted);
    if (!headVisible) {
        g_wasHiddenView = false;
        g_headBlendActive = false;
        g_headBlendR = 0;
        g_headBlendFromR = 0;
        g_headBlendToCrisp = false;
        g_headBlendCrisp = true;
        g_headBlurValid = false;
        g_headDisplayedR = 0.0f;
        g_hideShadowStartMs = 0;
        g_headShadowMixK = 256;
        g_headBlendLastMs = 0;
        g_headEaseActive = false;
        return;
    }
    float steadyR = trailUsesBlur ? trailR : 0.0f;
    if (!g_wasHiddenView) {
        g_wasHiddenView = true;
        g_headBlendActive = true;
        g_headBlendFromR = 0.0f;
        g_headBlendR = 0.0f;
        g_headBlendStartMs = nowMs;
        g_headBlendDurMs = 0.0;
        g_headBlendToCrisp = false;
        g_headBlendCrisp = true;
        g_headBlurValid = false;
        g_headDisplayedR = 0.0f;
        g_headBlendLastMs = nowMs;
        g_headEaseActive = false;
        // The real window is removed immediately via SWP_HIDEWINDOW (no DWM
        // hide fade), so its real shadow disappears on the same frame. Start
        // the matching synthetic shadow at full strength immediately instead
        // of fading it in over 200 ms (which would leave a brief shadowless
        // pop at the start of hidden motion).
        g_hideShadowStartMs = nowMs - 200.0;
        g_headShadowMixK = 256;
#ifdef WAT_DIAG
        DIAG("hide_blur_ramp_begin,t=%.3f,trailR=%.3f,wall=%lld", nowMs, (double)trailR, WallMs());
#endif
    }
    {
        double shadowElapsed = nowMs - g_hideShadowStartMs;
        if (shadowElapsed < 0.0) shadowElapsed = 0.0;
        double su = shadowElapsed / 200.0;
        if (su > 1.0) su = 1.0;
        double se = su * su * (3.0 - 2.0 * su);
        g_headShadowMixK = (UINT32)lround(se * 256.0);
        if (g_headShadowMixK > 256u) g_headShadowMixK = 256u;
    }
    // Target radius: live speed-matched blur while hiding fast; ease to crisp
    // whenever hiding is no longer wanted (stopped/slow/release/setting).
    float targetR = (g_hideWanted && !g_releaseDefocus) ? steadyR : 0.0f;
    float maxBlur = (float)MAX_BLUR_RADIUS * g_spriteDpiScale;
    float maxBySprite = (((g_spriteW < g_spriteH ? g_spriteW : g_spriteH) - 1) / 2.0f);
    if (targetR > maxBlur) targetR = maxBlur;
    if (targetR > maxBySprite) targetR = maxBySprite;
    if (targetR < 0.0f) targetR = 0.0f;
    double dt = nowMs - g_headBlendLastMs;
    g_headBlendLastMs = nowMs;
    if (dt < 0.0) dt = 0.0;
    if (dt > 100.0) dt = 100.0;
    float R = g_headBlendR;
    bool easingOut = targetR <= 0.001f || !g_hideWanted || g_releaseDefocus;
    if (easingOut) {
        // Ease to crisp along a short smoothstep (about 24-60 ms depending on
        // the displayed radius) so release-while-blurred and stop restores
        // never snap from several pixels of blur to crisp in one frame.
        if (!g_headEaseActive) {
            if (R <= 0.0f) {
                R = 0.0f;
            } else {
                g_headEaseActive = true;
                g_headEaseFromR = R;
                g_headEaseStartMs = nowMs;
                double dur = (double)R * 4.0;
                if (dur < 14.0) dur = 14.0;
                if (dur > 32.0) dur = 32.0;
                g_headEaseDurMs = dur;
            }
        }
        if (g_headEaseActive) {
            double u = (nowMs - g_headEaseStartMs) / (g_headEaseDurMs > 1.0 ? g_headEaseDurMs : 1.0);
            if (u < 0.0) u = 0.0;
            if (u > 1.0) u = 1.0;
            double e = u * u * (3.0 - 2.0 * u);
            R = (float)((double)g_headEaseFromR * (1.0 - e));
        }
    } else {
        g_headEaseActive = false;
        if (dt > 0.0) {
            bool rising = targetR > R;
            double tau = rising ? HEAD_RISE_MS : HEAD_SLOW_FALL_MS;
            double k = 1.0 - exp(-dt / tau);
            R += (targetR - R) * (float)k;
            if (fabsf(targetR - R) < 0.004f) R = targetR;
        }
    }
    if (R < HIDE_HEAD_CRISP_PX) {
        R = 0.0f;
        g_headEaseActive = false;
    }
    g_headBlendR = R;
    g_headDisplayedR = R;
    g_headBlendCrisp = (R <= 0.0f);
    if (R <= 0.0f) {
        g_headBlurValid = false;
        return;
    }
    float dx = g_liveDirX, dy = g_liveDirY;
    if (fabsf(dx) < 0.001f && fabsf(dy) < 0.001f) { dx = 0.0f; dy = -1.0f; }
    double dotHeadDir = fabs((double)dx * g_headBlurDirX + (double)dy * g_headBlurDirY);
    bool headDirChanged = dotHeadDir < 0.9997;
    if (!g_headBlurValid || g_headBlurSpriteVer != g_spriteVersion ||
        fabsf(g_headBlurRadius - R) > 0.004f || headDirChanged) {
        if (BuildHeadBlurBitmap(R, dx, dy)) {
#ifdef WAT_DIAG
            DIAG("head_blur,t=%.3f,R=%.3f,dx=%.3f,dy=%.3f,wall=%lld",
                 nowMs, (double)g_headBlurRadius, dx, dy, WallMs());
#endif
        } else {
            g_headBlurValid = false;
            g_headDisplayedR = 0.0f;
            g_headBlendR = 0.0f;
            g_headBlendCrisp = true;
        }
    }
}

// Called after the live trail blur has been (re)computed for this frame. When
// the head blend was already prepared during pacing-wait slack, keep that
// prepared state for the current presented frame.
static void NotifyTrailBlurForHead(float trailR, bool trailUsesBlur) {
    double nowMs = QpcMs();
    g_lastTrailR = trailR;
    g_lastTrailUsesBlur = trailUsesBlur;
    if (g_skipHeadBlendUpdate) return;
    if (g_headBlendFramePrepared) return;
    UpdateHeadBlend(nowMs, trailR, trailUsesBlur);
}

static void UpdateTrailBlur() {
    if (!g_activeSession || !g_sprite || g_inResize) {
        g_stampUseBlur = false;
        NotifyTrailBlurForHead(0.0f, false);
        return;
    }
    // Never display the old opaque crisp replacement window.
    HideCrisp();

    // Promote the newest presented window frame before the blur/head is built.
    // When hideWhenFast is about to take over, force an immediate consume so
    // the replacement can never show an outdated pre-blur screenshot.
    if (g_activeHwnd && g_sprite && !g_realHidden && !g_fadingOut && !g_trailAging &&
        !g_releaseDefocus && !g_restoreHoldActive && !g_crossActive) {
        if (g_hideWanted) {
            // Blur takeover: consume the newest available frame, then quiesce
            // the WGC stream so no later frame is lost before the head is
            // built and the real window hides in this render.
            TryInstallLatestWgcFrame(g_activeHwnd, true, true);
            WgcPumpStopAndWait(8.0);
        } else {
            WgcPumpEnsureTarget(g_activeHwnd, g_spriteW, g_spriteH);
            TryInstallLatestWgcFrame(g_activeHwnd, true, false);
        }
    }

    LONGLONG now = Now();
    float targetR = 0.0f, mdx = 0.0f, mdy = 0.0f;
    ComputeBlurTarget(&targetR, &mdx, &mdy);
    double dt = g_blurUpdateTime > 0 ? (double)(now - g_blurUpdateTime) / 1000.0 : 0.008;
    g_blurUpdateTime = now;
    if (dt < 0.0) dt = 0.0;
    if (dt > 0.1) dt = 0.1;
    double maxR = (g_spriteW < g_spriteH ? g_spriteW : g_spriteH) - 1;
    if (maxR < 0) maxR = 0;
    g_blurTargetDbg = targetR;
    if (targetR > (float)(maxR / 2.0)) targetR = (float)(maxR / 2.0);
    // Direction comes from the short-history target in ComputeBlurTarget.
    // Motion blur is symmetric, so the line orientation has period 180 degrees;
    // wrap the shortest signed line-angle change and low-pass that angle. This
    // rotates diagonal/obtuse changes smoothly instead of snapping the vector,
    // while a pure reversal keeps the same line orientation.
    if (mdx != 0.0f || mdy != 0.0f) {
        if (g_liveDirX == 0.0f && g_liveDirY == 0.0f) {
            g_liveDirX = mdx;
            g_liveDirY = mdy;
        } else {
            double dmag = sqrt((double)mdx * mdx + (double)mdy * mdy);
            double ix = mdx / dmag, iy = mdy / dmag;
            const double kPi = 3.14159265358979323846;
            const double kHalfPi = 1.5707963267948966;
            double curAng = atan2((double)g_liveDirY, (double)g_liveDirX);
            double tgtAng = atan2(iy, ix);
            double diff = tgtAng - curAng;
            while (diff > kHalfPi) diff -= kPi;
            while (diff <= -kHalfPi) diff += kPi;
            double kd = 1.0 - exp(-dt / (BLUR_DIR_SMOOTH_MS / 1000.0));
            double ang = curAng + diff * kd;
            g_liveDirX = (float)cos(ang);
            g_liveDirY = (float)sin(ang);
        }
    }
    bool rising = targetR > g_liveBlur;
    double tau = (rising ? BLUR_RISE_MS : BLUR_FALL_MS) / 1000.0;
    double k = 1.0 - exp(-dt / tau);
    g_liveBlur += (targetR - g_liveBlur) * (float)k;
    if (fabsf(targetR - g_liveBlur) <= 0.006f) g_liveBlur = targetR;
    if (g_liveBlur < 0.02f) g_liveBlur = 0.0f;
    if (g_liveBlur < 0.0f) g_liveBlur = 0.0f;
    if (g_liveBlur > maxR / 2.0f) g_liveBlur = (float)(maxR / 2.0f);
    double effR = (double)g_liveBlur;
    if (effR <= 0.001) {
        g_crispBlurRX = 0;
        g_crispBlurRY = 0;
        g_crispBlurRadius = 0;
        g_crispBlurDirX = g_liveDirX;
        g_crispBlurDirY = g_liveDirY;
        g_crispBlurSpriteVer = g_spriteVersion;
        g_crispValid = true;
        g_stampUseBlur = false;
        NotifyTrailBlurForHead(0.0f, false);
        return;
    }
    bool dirChanged = true;
    double dirDotLine = 1.0;
    if (g_crispValid) {
        // Symmetric blur: opposite headings are the same line orientation.
        dirDotLine = fabs((double)g_liveDirX * g_crispBlurDirX +
                          (double)g_liveDirY * g_crispBlurDirY);
        dirChanged = dirDotLine < 0.9997; // > ~1.4 degrees
    }
    // A larger orientation change must not sit behind the small-change
    // deferral/throttle and appear as a discrete angular snap later; rebuild
    // it on the current frame so the smoothed line rotation is actually shown.
    bool bigDirChange = g_crispValid && dirDotLine < 0.9970; // > ~4.4 degrees
    bool spriteChanged = g_crispBlurSpriteVer != g_spriteVersion;
    bool radiusChanged = !g_crispValid || fabs(effR - (double)g_crispBlurRadius) > 0.006;
    bool needBitmap = !g_crispValid || radiusChanged || dirChanged || spriteChanged;
    if (needBitmap) {
        double sinceBlurMs = g_lastCrispBitmapMs > 0 ? QpcMs() - g_lastCrispBitmapMs : 1e9;
        if (!spriteChanged && g_crispValid && sinceBlurMs < 7.0 && !bigDirChange) {
            needBitmap = false;
        }
    }
    if (needBitmap) {
        bool haveOldBlur = g_crispValid && g_blurOut != nullptr;
        bool deferBuild = false;
        if (haveOldBlur && !bigDirChange) {
            if (g_blurDeferredThisFrame) {
                deferBuild = true;
            } else if (g_inPaceWait) {
                double rem = g_curPaceDeadline - QpcMs();
                if (rem < g_blurBuildEma + 0.4 && g_blurDeferStreak < 2) {
                    g_blurDeferredThisFrame = true;
                    g_blurDeferStreak++;
                    deferBuild = true;
#ifdef WAT_DIAG
                    DIAG("blur_deferred,t=%.3f,rem=%.2f,ema=%.2f,streak=%d,effR=%.3f,where=wait",
                         QpcMs(), rem, g_blurBuildEma, g_blurDeferStreak, effR);
#endif
                }
            } else if (g_paceAnchor > 0 && g_paceFrameIdx > 0 && g_tickPeriodMs > 0.2) {
                double target = g_paceAnchor + (double)g_paceTicks * g_tickPeriodMs;
                double remToTarget = target - QpcMs();
                double need = g_blurBuildEma + g_renderComputeEma + g_updateDurEstMs + 0.5;
                if (remToTarget < need && g_blurDeferStreak < 2) {
                    g_blurDeferredThisFrame = true;
                    g_blurDeferStreak++;
                    deferBuild = true;
#ifdef WAT_DIAG
                    DIAG("blur_deferred,t=%.3f,rem=%.2f,ema=%.2f,streak=%d,effR=%.3f,where=post",
                         QpcMs(), remToTarget, g_blurBuildEma, g_blurDeferStreak, effR);
#endif
                }
            }
        }
        if (!deferBuild) {
            double blurStartMs = QpcMs();
#ifdef WAT_DIAG
            bool diagWasValid = g_crispValid;
            bool diagSpriteCh = spriteChanged;
            bool diagRadCh = radiusChanged;
            bool diagDirCh = dirChanged;
#endif
            if (!UpdateTrailBlurBitmap((float)effR, g_liveDirX, g_liveDirY)) {
                g_stampUseBlur = false;
#ifdef WAT_DIAG
                DIAG("blur_update_diag,total=%.3f,built=0,reason=%s%s%s,valid0=%d,effR=%.3f,t=%.3f",
                     QpcMs() - blurStartMs,
                     diagSpriteCh ? "S" : "", diagRadCh ? "R" : "", diagDirCh ? "D" : "",
                     diagWasValid ? 1 : 0, effR, QpcMs());
#endif
                NotifyTrailBlurForHead(0.0f, false);
                return;
            }
            double blurEndMs = QpcMs();
            g_lastCrispBitmapMs = blurEndMs;
            double buildDur = blurEndMs - blurStartMs;
            g_blurBuildEma = g_blurBuildEma * 0.5 + buildDur * 0.5;
            if (g_blurBuildEma < 0.4) g_blurBuildEma = 0.4;
            if (g_blurBuildEma > 8.0) g_blurBuildEma = 8.0;
            g_blurDeferStreak = 0;
#ifdef WAT_DIAG
            DIAG("blur_update_diag,total=%.3f,built=1,reason=%s%s%s,valid0=%d,effR=%.3f,t=%.3f,ema=%.2f",
                 buildDur,
                 diagSpriteCh ? "S" : "", diagRadCh ? "R" : "", diagDirCh ? "D" : "",
                 diagWasValid ? 1 : 0, effR, g_lastCrispBitmapMs, g_blurBuildEma);
#endif
        }
    }
    g_stampUseBlur = (g_blurOut != nullptr);
    {
        bool trailUsesBlur = g_stampUseBlur && g_crispValid;
        float trailR = trailUsesBlur ? g_crispBlurRadius : 0.0f;
        NotifyTrailBlurForHead(trailR, trailUsesBlur);
    }
}

static DWORD WINAPI TrackThread(void* arg) {
    HINSTANCE inst = (HINSTANCE)arg;
    // The crisp overlay is never displayed in 000105, so this thread only
    // supplies ~1 ms position samples for the trail path/history. Keep it
    // normal priority so the sampler cannot create CPU scheduling spikes.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
    // Own the crisp replacement window, its DC and its DIB on this thread.
    // Every SetWindowPos/UpdateLayeredWindow call for the crisp copy happens
    // here using the live target rect read in the same loop iteration, so a
    // stale bitmap upload can never move the copy back to an old position.
    g_crisp = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                                  WS_EX_NOACTIVATE,
                              L"WindowAfterimageTrailCrisp", L"", WS_POPUP, 0, 0, 1, 1,
                              nullptr, nullptr, inst, nullptr);
    if (g_crisp) {
        g_crispHdc = CreateCompatibleDC(nullptr);
        if (!g_crispHdc) {
            DestroyWindow(g_crisp);
            g_crisp = nullptr;
        }
    }
    // Dedicated opaque replacement head. Owned and moved exclusively on this
    // thread at the ~1 ms tracker cadence; content arrives from RenderThread
    // through a double-buffered shared surface.
    g_headHwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
                                     WS_EX_NOACTIVATE,
                                 L"WindowAfterimageTrailHead", L"", WS_POPUP, 0, 0, 1, 1,
                                 nullptr, nullptr, inst, nullptr);
    if (g_headHwnd) {
        g_headHdc = CreateCompatibleDC(nullptr);
        if (!g_headHdc) {
            DestroyWindow(g_headHwnd);
            g_headHwnd = nullptr;
        }
    }
    if (g_headHwnd) g_headWindowReady.store(true, std::memory_order_release);
    if (g_crispReadyEvent) SetEvent(g_crispReadyEvent);
    if (!g_crisp || !g_headHwnd) {
        g_headWindowReady.store(false, std::memory_order_release);
        return 0;
    }

    UINT32* dibBits = nullptr;
    unsigned appliedVer = 0;
    bool timerHigh = false;
    while (!g_stop.load(std::memory_order_acquire)) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_stop.load(std::memory_order_acquire)) break;
        bool sample = g_sampleActive.load(std::memory_order_acquire);
        bool want = g_crispWantVisible.load(std::memory_order_acquire);
        bool shown = g_crispShown.load(std::memory_order_acquire);
        bool headWant = g_headWantVisible.load(std::memory_order_acquire);
        bool headShownNow = g_headShown;
        bool headPending = (g_headShareVer.load(std::memory_order_acquire) != g_headAppliedVer.load(std::memory_order_acquire)) ||
                           (g_headRaiseSeq.load(std::memory_order_acquire) != g_headRaiseApplied.load(std::memory_order_acquire));
        bool active = sample || want || shown || headWant || headShownNow || headPending;
        if (active) {
            if (!timerHigh) {
                timeBeginPeriod(1);
                timerHigh = true;
            }
            HWND hwnd = g_trackHwnd;
            int ox = g_trackOffX, oy = g_trackOffY;
            bool targetValid = false;
            int x = 0, y = 0;
            RECT wr = {};
            if (hwnd && IsWindow(hwnd) && GetWindowRect(hwnd, &wr)) {
                x = wr.left + ox;
                y = wr.top + oy;
                targetValid = true;
            }
            if (sample && targetValid) {
                double nowD = QpcMs();
                AppendHistorySample(x, y, wr.right - wr.left, wr.bottom - wr.top,
                                    (LONGLONG)nowD, nowD);
            }
            if (want && targetValid) {
                unsigned ver = g_crispContentVer.load(std::memory_order_acquire);
                bool newContent = false;
                if (ver != appliedVer) {
                    AcquireSRWLockExclusive(&g_crispBufLock);
                    ver = g_crispContentVer.load(std::memory_order_acquire);
                    int Wc = g_crispW, Hc = g_crispH;
                    if (g_crispPixels && Wc > 1 && Hc > 1) {
                        if (g_crispDib && (g_crispDibW != Wc || g_crispDibH != Hc)) {
                            SelectObject(g_crispHdc, g_crispOld);
                            DeleteObject(g_crispDib);
                            g_crispDib = nullptr;
                            g_crispOld = nullptr;
                            dibBits = nullptr;
                        }
                        if (!g_crispDib) {
                            BITMAPINFO bi = {};
                            bi.bmiHeader = {sizeof(BITMAPINFOHEADER), Wc, -Hc, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
                            void* bits = nullptr;
                            g_crispDib = CreateDIBSection(g_crispHdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
                            if (g_crispDib && bits) {
                                dibBits = (UINT32*)bits;
                                g_crispOld = SelectObject(g_crispHdc, g_crispDib);
                                g_crispDibW = Wc;
                                g_crispDibH = Hc;
                            } else {
                                if (g_crispDib) DeleteObject(g_crispDib);
                                g_crispDib = nullptr;
                                dibBits = nullptr;
                                g_crispDibW = g_crispDibH = 0;
                            }
                        }
                        if (g_crispDib && dibBits) {
                            memcpy(dibBits, g_crispPixels, (size_t)Wc * Hc * 4);
                            newContent = true;
                        }
                    }
                    appliedVer = ver;
                    ReleaseSRWLockExclusive(&g_crispBufLock);
                }
                // Re-read the live target rect immediately before submitting
                // the upload/show so a move that happened while the DIB was
                // being filled is never overwritten by an older destination.
                if (hwnd && IsWindow(hwnd) && GetWindowRect(hwnd, &wr)) {
                    x = wr.left + ox;
                    y = wr.top + oy;
                }
                int Wc = g_crispDibW, Hc = g_crispDibH;
                int destX = x - CRISP_MARGIN + CRISP_INSET;
                int destY = y - CRISP_MARGIN + CRISP_INSET;
                bool showNow = !shown || !IsWindowVisible(g_crisp);
                if (Wc > 1 && Hc > 1 && g_crispDib &&
                    g_crispWantVisible.load(std::memory_order_acquire)) {
#ifdef WAT_DIAG
                    double diagT0 = QpcMs();
#endif
                    if (showNow) {
                        SetWindowPos(g_crisp, HWND_TOPMOST, destX, destY, Wc, Hc,
                                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
                    }
                    int oldX = g_crispX, oldY = g_crispY;
                    bool moved = (x != oldX || y != oldY);
                    bool sizeDiff = false;
                    RECT cr;
                    if (!showNow && GetWindowRect(g_crisp, &cr)) {
                        sizeDiff = (cr.right - cr.left) != Wc || (cr.bottom - cr.top) != Hc;
                    }
                    POINT src = {0, 0};
                    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
                    POINT dst = {destX, destY};
                    SIZE size = {Wc, Hc};
                    bool didUlw = false;
                    if (showNow || newContent || sizeDiff) {
                        UpdateLayeredWindow(g_crisp, nullptr, &dst, &size, g_crispHdc, &src, 0, &bf, ULW_ALPHA);
                        didUlw = true;
                    } else if (moved) {
                        SetWindowPos(g_crisp, nullptr, destX, destY, 0, 0,
                                     SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
                    }
                    g_crispX = x;
                    g_crispY = y;
                    g_trackPosX.store(x, std::memory_order_relaxed);
                    g_trackPosY.store(y, std::memory_order_relaxed);
                    if (!shown) {
                        g_crispShown.store(true, std::memory_order_release);
#ifdef WAT_DIAG
                        DIAG("crisp_show,t=%.3f,x=%d,y=%d,ver=%u", QpcMs(), x, y, ver);
#endif
                    }
#ifdef WAT_DIAG
                    if (didUlw) {
                        DIAG("crisp_ulw,t=%.3f,ulw=%.3f,x=%d,y=%d,w=%d,h=%d,ver=%u",
                             diagT0, QpcMs() - diagT0, x, y, Wc, Hc, ver);
                    } else if (moved) {
                        DIAG("track_move,t=%.3f,x=%d,y=%d,dx=%d,dy=%d,dur=%.3f",
                             diagT0, x, y, x - oldX, y - oldY, QpcMs() - diagT0);
                    }
#endif
                    // Keep the blurred replacement above a topmost target.
                    if (g_activeHwnd && IsWindow(g_activeHwnd) &&
                        (GetWindowLongPtrW(g_activeHwnd, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
                        bool crispAbove = false;
                        for (HWND w = GetWindow(g_activeHwnd, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
                            if (w == g_crisp) { crispAbove = true; break; }
                        }
                        if (!crispAbove) {
                            HWND above = GetWindow(g_activeHwnd, GW_HWNDPREV);
                            SetWindowPos(g_crisp, above ? above : HWND_TOPMOST, 0, 0, 0, 0,
                                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
                        }
                    }
                }
            } else if (!want && shown) {
                SetWindowPos(g_crisp, nullptr, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER | SWP_HIDEWINDOW);
                g_crispShown.store(false, std::memory_order_release);
                g_crispX = g_crispY = 0;
#ifdef WAT_DIAG
                DIAG("crisp_hide,t=%.3f", QpcMs());
#endif
            }
            // ---- dedicated head window (owned by this thread) ----
            {
                bool hWant = g_headWantVisible.load(std::memory_order_acquire);
                unsigned hVer = g_headShareVer.load(std::memory_order_acquire);
                unsigned hRaise = g_headRaiseSeq.load(std::memory_order_acquire);
                bool newHeadContent = false;
                if ((hWant || g_headShown) && hVer != g_headAppliedVer.load(std::memory_order_acquire)) {
                    AcquireSRWLockExclusive(&g_headBufLock);
                    hVer = g_headShareVer.load(std::memory_order_acquire);
                    int W2 = g_headShareW, H2 = g_headShareH;
                    int side = g_headShareSide, top = g_headShareTop;
                    UINT32* srcBuf = g_headShareBuf[g_headShareActive];
                    if (srcBuf && W2 > 1 && H2 > 1) {
                        if (g_headDib && (g_headDibW != W2 || g_headDibH != H2)) {
                            if (g_headHdc) SelectObject(g_headHdc, g_headOld);
                            DeleteObject(g_headDib);
                            g_headDib = nullptr;
                            g_headOld = nullptr;
                            g_headDibBits = nullptr;
                            g_headDibW = g_headDibH = 0;
                        }
                        if (!g_headDib) {
                            BITMAPINFO bi = {};
                            bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W2, -H2, 1, 32, BI_RGB, 0, 0, 0, 0, 0};
                            void* bits = nullptr;
                            g_headDib = CreateDIBSection(g_headHdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
                            if (g_headDib && bits) {
                                g_headDibBits = (UINT32*)bits;
                                g_headOld = SelectObject(g_headHdc, g_headDib);
                                g_headDibW = W2;
                                g_headDibH = H2;
                            } else {
                                if (g_headDib) DeleteObject(g_headDib);
                                g_headDib = nullptr;
                                g_headDibBits = nullptr;
                                g_headDibW = g_headDibH = 0;
                            }
                        }
                        if (g_headDib && g_headDibBits && g_headHdc) {
                            memcpy(g_headDibBits, srcBuf, (size_t)W2 * (size_t)H2 * 4);
                            g_headMetaSide = side;
                            g_headMetaTop = top;
                            newHeadContent = true;
                        }
                    }
                    ReleaseSRWLockExclusive(&g_headBufLock);
                }
                if (hwnd && IsWindow(hwnd) && GetWindowRect(hwnd, &wr)) {
                    x = wr.left + ox;
                    y = wr.top + oy;
                    targetValid = true;
                }
                if (hWant && targetValid) {
                    int destX = x - g_headMetaSide;
                    int destY = y - g_headMetaTop;
                    bool visibleNow = IsWindowVisible(g_headHwnd) != FALSE;
                    bool needShow = !g_headShown || !visibleNow;
                    if (g_headDibW > 1 && g_headDibH > 1 && g_headDib) {
                        if (newHeadContent || needShow) {
                            POINT src = {0, 0};
                            BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
                            POINT dst = {destX, destY};
                            SIZE size = {g_headDibW, g_headDibH};
                            double hT0 = QpcMs();
                            BOOL ok = UpdateLayeredWindow(g_headHwnd, nullptr, &dst, &size, g_headHdc,
                                                          &src, 0, &bf, ULW_ALPHA);
                            double ulwDoneMs = QpcMs();
                            int ulwUs = (int)llround((ulwDoneMs - hT0) * 1000.0);
                            if (ulwUs < 0) ulwUs = 0;
                            int oldUs = g_headUlwDurUs.load(std::memory_order_relaxed);
                            int newUs = oldUs <= 0 ? ulwUs : (oldUs * 3 + ulwUs + 2) / 4;
                            g_headUlwDurUs.store(newUs, std::memory_order_relaxed);
                            g_headUlwEndUs.store((long long)llround(ulwDoneMs * 1000.0),
                                                 std::memory_order_release);
                            if (ok) {
                                bool wasHeadShown = g_headShown && !needShow;
                                if (needShow) {
                                    SetWindowPos(g_headHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                                 SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
                                }
                                g_headShown = true;
                                g_headShownAtomic.store(true, std::memory_order_release);
                                g_headWinX = destX;
                                g_headWinY = destY;
                                if (!wasHeadShown) {
                                    // ShowWindow(HWND_TOPMOST) already placed it at the
                                    // top of the topmost band; record the raise request
                                    // satisfied only in this case. If it was already
                                    // visible, the raise check below still needs to run
                                    // after a fresh ULW (content update does not reorder).
                                    g_headRaiseApplied.store(hRaise, std::memory_order_release);
                                }
                            }
#ifdef WAT_DIAG
                            DIAG("head_ulw,t=%.3f,dur=%.3f,ok=%d,x=%d,y=%d,w=%d,h=%d,ver=%u,new=%d",
                                 hT0, QpcMs() - hT0, ok ? 1 : 0, destX, destY, g_headDibW, g_headDibH,
                                 hVer, newHeadContent ? 1 : 0);
#endif
                        } else if (destX != g_headWinX || destY != g_headWinY) {
                            SetWindowPos(g_headHwnd, nullptr, destX, destY, 0, 0,
                                         SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER);
                            g_headWinX = destX;
                            g_headWinY = destY;
                        }
                        if (g_headShown && hRaise != g_headRaiseApplied.load(std::memory_order_acquire)) {
                            SetWindowPos(g_headHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
                            g_headRaiseApplied.store(hRaise, std::memory_order_release);
                        }
                    }
                    if (newHeadContent) {
                        g_headAppliedVer.store(hVer, std::memory_order_release);
                    }
                } else if (!hWant && g_headShown) {
                    SetWindowPos(g_headHwnd, nullptr, 0, 0, 0, 0,
                                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER | SWP_HIDEWINDOW);
                    g_headShown = false;
                    g_headShownAtomic.store(false, std::memory_order_release);
                    g_headWinX = g_headWinY = 0;
                } else if (!hWant) {
                    if (hRaise != g_headRaiseApplied.load(std::memory_order_acquire)) {
                        g_headRaiseApplied.store(hRaise, std::memory_order_release);
                    }
                }
            }
            // The historical crisp overlay needed a busy sub-millisecond
            // loop to keep its own window aligned. It is unused now; poll at
            // ~1 ms while the head window is visible so it tracks the live
            // dragged rectangle closely enough to cover the DWM hide fade.
            bool crispActive = want || shown;
            bool headActive = g_headShown || g_headWantVisible.load(std::memory_order_acquire);
            if (crispActive) {
                DWORD wrv = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 0, QS_ALLINPUT);
                if (wrv == WAIT_TIMEOUT) {
                    for (int sp = 0; sp < 120; sp++) YieldProcessor();
                }
            } else if (headActive) {
                DWORD wrv = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 0, QS_ALLINPUT);
                if (wrv == WAIT_TIMEOUT) {
                    for (int sp = 0; sp < 20; sp++) YieldProcessor();
                }
            } else {
                MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1, QS_ALLINPUT);
            }
        } else {
            if (timerHigh) {
                timeEndPeriod(1);
                timerHigh = false;
            }
            MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 4, QS_ALLINPUT);
        }
    }
    if (timerHigh) timeEndPeriod(1);
    if (g_crisp) {
        DestroyWindow(g_crisp);
        g_crisp = nullptr;
    }
    if (g_crispDib) {
        if (g_crispHdc) SelectObject(g_crispHdc, g_crispOld);
        DeleteObject(g_crispDib);
        g_crispDib = nullptr;
        g_crispOld = nullptr;
        g_crispDibW = g_crispDibH = 0;
    }
    if (g_crispHdc) {
        DeleteDC(g_crispHdc);
        g_crispHdc = nullptr;
    }
    g_crispShown.store(false, std::memory_order_release);
    if (g_headHwnd) {
        DestroyWindow(g_headHwnd);
        g_headHwnd = nullptr;
    }
    if (g_headDib) {
        if (g_headHdc) SelectObject(g_headHdc, g_headOld);
        DeleteObject(g_headDib);
        g_headDib = nullptr;
        g_headOld = nullptr;
        g_headDibBits = nullptr;
        g_headDibW = g_headDibH = 0;
    }
    if (g_headHdc) {
        DeleteDC(g_headHdc);
        g_headHdc = nullptr;
    }
    g_headShown = false;
    g_headShownAtomic.store(false, std::memory_order_release);
    g_headWindowReady.store(false, std::memory_order_release);
    return 0;
}

static void PrimeOverlayHidden() {
    if (!g_bits || !g_memDc || !g_trail) return;
    HideOverlay();
    g_surfaceRecreated = false;
}

static void PreparePendingBuffers(const RECT* wr) {
    if (!g_sprite) return;
    int vx = wr->left + g_spriteOffX, vy = wr->top + g_spriteOffY;
    g_curX = vx;
    g_curY = vy;
    // Pre-allocate the directional blur buffers while the window is still
    // stationary, so the first moving frame has no setup stall.
    EnsureCrispBuffer();
    RECT ext = {vx, vy, vx + g_spriteW, vy + g_spriteH};
    POINT center = {(ext.left + ext.right) / 2, (ext.top + ext.bottom) / 2};
    RECT mon = ext;
    MONITORINFO mi = {sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST), &mi)) mon = mi.rcMonitor;
    if (EnsureCanvas(mon)) PrimeOverlayHidden();
}

static bool IsTitleBarGrab(HWND hwnd, const POINT& cp, RECT* outWr) {
    if (!hwnd || !IsValidMoveWindow(hwnd) || IsZoomed(hwnd)) return false;
    RECT wr;
    if (!GetWindowRect(hwnd, &wr)) return false;
    if (!PtInRect(&wr, cp)) return false;
    HWND hit = WindowFromPoint(cp);
    if (!hit || GetAncestor(hit, GA_ROOT) != hwnd) return false;
    UINT dpi = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                                MDT_EFFECTIVE_DPI, &dpi, &dy)) || !dpi)
        dpi = 96;
    int band = MulDiv(48, (int)dpi, 96);
    int edge = MulDiv(8, (int)dpi, 96);
    int ww = wr.right - wr.left;
    int rx = cp.x - wr.left, ry = cp.y - wr.top;
    bool titleGrab = ry >= edge && ry <= band && rx >= edge && rx <= ww - edge &&
                     rx < ww - MulDiv(138, (int)dpi, 96);
    if (!titleGrab) return false;
    if (outWr) *outWr = wr;
    return true;
}

static void ClearPrecaptureSprite(bool keepWgcPump = false) {
    g_preValid = false;
    g_preHwnd = nullptr;
    g_preWr = {};
    g_preCaptureMs = 0;
    g_hoverHwnd = nullptr;
    g_hoverWr = {};
    g_hoverSinceMs = 0;
    g_hoverCursorX = 0;
    g_hoverCursorY = 0;
    if (!g_activeSession) {
        if (g_sprite) {
            free(g_sprite);
            g_sprite = nullptr;
        }
        free(g_spriteRowOpaque);
        g_spriteRowOpaque = nullptr;
        g_spriteW = g_spriteH = g_spriteOffX = g_spriteOffY = 0;
        g_captureWrW = g_captureWrH = 0;
        g_spriteContentAlpha = false;
        g_spriteHwnd = nullptr;
        ReleaseCrisp();
    }
    if (!keepWgcPump) WgcPumpCancel();
}

// Capture and prepare the title bar target before motion begins. Apps with
// custom title bars enter the move loop only after the cursor starts moving;
// doing the ~35-40 ms capture/install on the first moving frame produced a
// visible initial hitch and could BitBlt a moving/torn window. Hovering a
// foreground title bar now pre-warms the same capture while the window is
// stationary, and the button-down path remains as fallback for an immediate
// click-drag.
static void UpdatePrecapture(LONGLONG now) {
    bool leftDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    POINT cp = {0, 0};
    if (!GetCursorPos(&cp)) return;
    HWND hit = WindowFromPoint(cp);
    HWND cand = hit ? GetAncestor(hit, GA_ROOT) : nullptr;
    RECT candWr = {};
    bool titleGrab = cand && IsTitleBarGrab(cand, cp, &candWr);
    // Pre-capture on hover only for the foreground window: inactive title bars
    // can have a different hover/inactive look. Button-down always falls back
    // to a live capture for activation-then-drag gestures.
    if (!leftDown && titleGrab && GetForegroundWindow() != cand) titleGrab = false;

    if (g_preValid) {
        bool keep = false;
        if (g_preHwnd && IsWindow(g_preHwnd)) {
            RECT cur;
            if (GetWindowRect(g_preHwnd, &cur) && EqualRect(&cur, &g_preWr)) {
                if (g_preHwnd == cand && titleGrab) keep = true;
            }
        }
        if (keep) {
            // Pre-move sample timestamp stays at the current gesture time.
            g_preTime = now;
            // Keep a continuous WGC stream on the hovered window and promote
            // every newly presented frame into the cached sprite, so the drag
            // starts from the freshest window output rather than a stale
            // screenshot (and transparent windows keep their real alpha).
            if (g_sprite) WgcPumpEnsureTarget(g_preHwnd, g_spriteW, g_spriteH);
            if (TryInstallLatestWgcFrame(g_preHwnd, true, false)) {
                RECT curAfter;
                if (GetWindowRect(g_preHwnd, &curAfter) && EqualRect(&curAfter, &g_preWr)) {
                    g_preCaptureMs = QpcMs();
                }
            }
            // Fallback refresh for windows WGC cannot capture (e.g. tool
            // windows): only while no WGC frame has been usable for this hwnd.
            if (!leftDown && g_preCaptureMs > 0 && QpcMs() - g_preCaptureMs > 500.0 &&
                !(g_wgcLastGoodHwnd == g_preHwnd && WgcPumpActiveHwnd(g_preHwnd))) {
                double refT = QpcMs();
                RECT after;
                if (CaptureWindow(g_preHwnd) && GetWindowRect(g_preHwnd, &after) &&
                    EqualRect(&after, &g_preWr)) {
                    g_preCaptureMs = QpcMs();
                } else {
                    // Do not retry immediately if the refresh failed or the
                    // window moved mid-capture.
                    g_preCaptureMs = refT;
                }
            }
            return;
        }
        ClearPrecaptureSprite();
    }
    if (!titleGrab || !cand) {
        g_hoverHwnd = nullptr;
        g_hoverWr = {};
        g_hoverSinceMs = 0;
        WgcPumpCancel();
        return;
    }
    if (!leftDown) {
        if (g_preFailHwnd == cand && QpcMs() < g_preFailUntilMs) {
            // The synchronous fallback capture failed, but the WGC pump may
            // still deliver the real window frame (including per-pixel alpha).
            // Promote it as soon as it is available instead of waiting for the
            // fallback retry/backoff.
            RECT curNow;
            if (GetWindowRect(cand, &curNow) && EqualRect(&curNow, &candWr)) {
                RECT candExt;
                if (GetWindowExtBounds(cand, candWr, &candExt)) {
                    int ew = candExt.right - candExt.left;
                    int eh = candExt.bottom - candExt.top;
                    if (ew >= 4 && eh >= 4 && (size_t)ew * (size_t)eh <= MAX_SPRITE_PIXELS) {
                        WgcPumpEnsureTarget(cand, ew, eh);
                    }
                }
                if (TryInstallLatestWgcFrame(cand, true, false)) {
                    g_preWr = candWr;
                    g_preHwnd = cand;
                    g_preValid = true;
                    PreparePendingBuffers(&g_preWr);
                    g_preTime = now;
                    g_preCaptureMs = QpcMs();
                    g_preFailHwnd = nullptr;
                    g_preFailUntilMs = 0;
                    g_hoverHwnd = nullptr;
                    g_hoverWr = {};
                    g_hoverSinceMs = 0;
                    return;
                }
            }
            return;
        }
        // Require the pointer to rest on the title bar for a short dwell;
        // reset the dwell whenever the cursor moves so sweeps across title
        // bars do not trigger screen-capture work.
        if (g_hoverHwnd != cand || !EqualRect(&g_hoverWr, &candWr)) {
            g_hoverHwnd = cand;
            g_hoverWr = candWr;
            g_hoverSinceMs = now;
            g_hoverCursorX = cp.x;
            g_hoverCursorY = cp.y;
            return;
        }
        if (abs((int)(cp.x - g_hoverCursorX)) > 2 ||
            abs((int)(cp.y - g_hoverCursorY)) > 2) {
            g_hoverSinceMs = now;
            g_hoverCursorX = cp.x;
            g_hoverCursorY = cp.y;
            return;
        }
        if (now - g_hoverSinceMs < 24.0) return;
    } else {
        g_hoverHwnd = nullptr;
        g_hoverWr = {};
        g_hoverSinceMs = 0;
    }

    {
        // Start the continuous WGC stream asynchronously now so it overlaps
        // the synchronous fallback capture and is ready before the drag.
        RECT candExt;
        if (GetWindowExtBounds(cand, candWr, &candExt)) {
            int ew = candExt.right - candExt.left, eh = candExt.bottom - candExt.top;
            if (ew >= 4 && eh >= 4 && (size_t)ew * (size_t)eh <= MAX_SPRITE_PIXELS) {
                WgcPumpEnsureTarget(cand, ew, eh);
            }
        }
    }
    if (!CaptureWindow(cand)) {
        if (!leftDown) {
            g_preFailHwnd = cand;
            g_preFailUntilMs = QpcMs() + 750.0;
            g_hoverHwnd = nullptr;
            g_hoverWr = {};
            g_hoverSinceMs = 0;
        }
        return;
    }
    RECT after;
    if (!GetWindowRect(cand, &after) || !EqualRect(&after, &candWr)) {
        // Window moved during capture (e.g., movement started before the
        // capture finished). Reject the potentially torn/misaligned snapshot
        // rather than flashing it as a duplicate at the start of the drag.
        ClearPrecaptureSprite();
        if (!leftDown) {
            g_preFailHwnd = cand;
            g_preFailUntilMs = QpcMs() + 250.0;
        }
        return;
    }
    g_preWr = candWr;
    g_preHwnd = cand;
    g_preValid = true;
    PreparePendingBuffers(&g_preWr);
    g_preTime = Now();
    g_preCaptureMs = QpcMs();
    g_preFailHwnd = nullptr;
    g_preFailUntilMs = 0;
    g_hoverHwnd = nullptr;
    g_hoverWr = {};
    g_hoverSinceMs = 0;
    (void)now;
}

static bool TryStartSession(HWND hwnd, const RECT* curWr, const RECT* startWr, LONGLONG startTime,
                            LONGLONG now) {
    RestoreRealWindowVisibility();
    bool wgcInstalled = TryInstallLatestWgcFrame(hwnd, true, true);
    bool cached = (wgcInstalled && g_sprite && g_activeHwnd == nullptr &&
                   (startWr->right - startWr->left) == g_captureWrW &&
                   (startWr->bottom - startWr->top) == g_captureWrH) ||
                  (g_pendingSpriteValid && g_sprite && g_activeHwnd == nullptr &&
                   (startWr->right - startWr->left) == g_captureWrW &&
                   (startWr->bottom - startWr->top) == g_captureWrH);
    g_pendingSpriteValid = false;
    if (!cached && !CaptureWindow(hwnd)) return false;
    UpdateSpriteCache(hwnd);
    // Keep a continuous WGC stream on the target while visible so any new
    // window frame is promoted before the blur/head uses the sprite.
    WgcPumpEnsureTarget(hwnd, g_spriteW, g_spriteH);
    // Track fields must reflect the new target before any head publish/wait,
    // because TrackThread positions the head from them.
    g_trackHwnd = hwnd;
    g_trackOffX = g_spriteOffX;
    g_trackOffY = g_spriteOffY;
    // A new drag must render normally even if a previous restore handoff or
    // release cover is still active. Drop a handoff hold early only after
    // restoring DWM transitions, and keep a repaint cover only for its
    // original safe deadline; never lengthen or shorten its repaint guard.
    bool oldRestoreSame = g_restoreHoldActive && g_restoreHoldHwnd == hwnd;
    bool oldCoverSame = g_releaseCoverActive && g_releaseCoverHwnd == hwnd;
    bool hadOldHead = g_restoreHoldActive || g_releaseCoverActive ||
                      g_headWantVisible.load(std::memory_order_acquire) ||
                      g_headShownAtomic.load(std::memory_order_acquire);
    if (g_restoreHoldActive) ClearRestoreHoldFields();
    if (oldRestoreSame) {
        RestoreWindowTransitions(hwnd);
        if (!RefreshReleaseCover(hwnd)) {
            ClearReleaseCoverFields();
            g_tailInHead = false;
            g_tailTransferPending = false;
            if (hadOldHead && !g_realHidden) {
                SetHeadWantVisible(false);
                WaitHeadReady(0, 0, 2.0);
            }
        }
    } else if (oldCoverSame) {
        double coverStart = g_releaseCoverUntilMs - RELEASE_COVER_HOLD_MS;
        if (coverStart > 0.0 &&
            QpcMs() - coverStart >= RELEASE_COVER_HOLD_MS + HoldSettleMs() &&
            !WindowHasPendingPaint(hwnd)) {
            ClearReleaseCoverFields();
            g_tailInHead = false;
            g_tailTransferPending = false;
            if (hadOldHead && !g_realHidden) {
                SetHeadWantVisible(false);
                WaitHeadReady(0, 0, 2.0);
            }
        }
        // Otherwise keep the existing cover/timer so ServiceReleaseCover
        // retires it at its original hold+settle deadline.
    } else {
        ClearReleaseCoverFields();
        g_tailInHead = false;
        g_tailTransferPending = false;
        if (hadOldHead && !g_realHidden) {
            SetHeadWantVisible(false);
            WaitHeadReady(0, 0, 2.0);
        }
    }
    g_hoverHwnd = nullptr;
    g_hoverWr = {};
    g_hoverSinceMs = 0;
    g_overlayBehindHwnd = nullptr;
    g_activeSession = true;
    g_fadingOut = false;
    g_trailAging = false;
    g_fadeStart = 0;
    g_fadeMs = 0;
    g_fadeZeroPresented = false;
    g_trailSpeedEma = 0.0;
    g_trailStraightEma = 1.0;
    g_trailSpeedAt = 0;
    g_activeHwnd = hwnd;
    g_sessionWasTopmost = false;
    if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) {
        // A topmost foreground target (e.g. Task Manager with Always on top)
        // stays above a topmost overlay owned by explorer. Temporarily drop it
        // from the topmost band for the drag; EndSession restores it.
        if (SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER))
            g_sessionWasTopmost = true;
    }
    g_inResize = false;
    g_crossActive = false;
    g_crossGuard.store(false, std::memory_order_relaxed);
    g_velReseed.store(false, std::memory_order_relaxed);
    g_velGraceT.store(0, std::memory_order_relaxed);
    g_lastResizeCapture = 0;
    g_lastResizeChange = 0;
    g_topmostTrail = false;
    AcquireSRWLockExclusive(&g_histLock);
    g_histN = 0;
    ReleaseSRWLockExclusive(&g_histLock);
    g_trailGeomHX = 1.0;
    g_trailGeomHY = 0.0;
    g_trailGeomValid = false;
    g_hideWanted = false;
    g_hideRestoreSlow = false;
    g_hideDefocusActive = false;
    g_hideDefocusCrisp = false;
    g_releaseDefocus = false;
    g_headBlendActive = false;
    g_headBlendR = 0;
    g_headBlendFromR = 0;
    g_headBlendToCrisp = false;
    g_headBlendCrisp = true;
    g_headBlurValid = false;
    g_headDisplayedR = 0;
    g_hideShadowStartMs = 0;
    g_headShadowMixK = 256;
    g_wasHiddenView = false;
    g_headSprite = nullptr;
    g_tailInHead = false;
    g_tailTransferPending = false;
    g_lastTailN = 0;
    g_lastMove = now;
    g_lastFast = 0;
    g_hideSlowSince = 0;
    g_lastRestoreTime = 0;
    g_hideSuppressUntil = 0;
    g_lastCrossResizeMs = 0;
    g_histTransitionGuard.store(false, std::memory_order_relaxed);
    g_lastRecordSampleTime = 0;
    g_haveCursorPos = false;
    g_lastCursorX = g_lastCursorY = 0;
    g_lastFrame = 0;
    g_trailActive = false;
    g_needBaseStamp = false;
    g_mon = nullptr;
    g_liveRect = {};
    g_restoreMaskValid = false;
    g_lastHideMode = false;
    g_copyN = 0;
    g_liveBlur = 0;
    g_crispBlurRadius = 0;
    g_liveDirX = g_liveDirY = 0;
    g_velX = g_velY = 0.0;
    g_velLastT = 0;
    g_velLastTd = 0.0;
    g_blurDirCacheX = g_blurDirCacheY = 0.0f;
    g_blurSpeedCache = 0.0;
    g_blurDirCacheValid = false;
    g_velPrevT = 0;
    g_headBlendLastMs = 0;
    g_headBlendActive = false;
    g_headBlendR = 0;
    g_headBlendCrisp = true;
    // Give the first moving frame one short blur-response step instead of a
    // zero-dt update.
    g_blurUpdateTime = now > 8 ? now - 8 : now;
    g_stampUseBlur = false;
    g_fadeStampUseBlur = false;
    g_stampSprite = nullptr;
    g_headDrawShadow = false;
    g_headShadowRect = {};
    g_paceAnchor = 0;
    g_paceFrameIdx = 0;
    g_paceWorkMs = 0;
    g_paceHighCount = g_paceLowCount = 0;
    g_lastPresented = false;
    g_framePaceWaitMs = 0;
    g_activeNextRenderMs = 0.0;
    g_lastLiveRefresh = -1000.0;
    g_liveRefreshBackoff = 1.0;
    g_liveUnchangedBackoff = 1.0;
    g_wgcRestartBlockedUntilMs = 0.0;
    g_renderStartMs = 0;
    {
        double area = (double)g_spriteW * g_spriteH;
        g_renderComputeEma = 1.2 + area * 2.0e-6;
        if (g_renderComputeEma < 1.5) g_renderComputeEma = 1.5;
        if (g_renderComputeEma > 8.0) g_renderComputeEma = 8.0;
    }
    {
        double T = g_tickPeriodMs;
        if (T < 0.2 || T > 120.0) T = 16.667;
        double area = (double)g_spriteW * g_spriteH;
        double estWork = 2.0 + area * 4.0e-6;
        double safety = 0.7 + 0.08 * T;
        int q = (int)ceil((estWork + safety) / T);
        if (q < 1) q = 1;
        if (q > 8) q = 8;
        g_paceTicks = q;
        g_paceHighCount = g_paceLowCount = 0;
    }

    int sx = startWr->left + g_spriteOffX, sy = startWr->top + g_spriteOffY;
    int cx = curWr->left + g_spriteOffX, cy = curWr->top + g_spriteOffY;
    if (startTime > now) startTime = now;
    // Keep the pre-move sample as a distinct timestamp so the first frame's
    // blur direction/speed sees the real displacement instead of merging both
    // samples at the same millisecond.
    if (startTime >= now) startTime = now - 1;
    g_curX = cx;
    g_curY = cy;
    g_lastMotionX = cx;
    g_lastMotionY = cy;
    g_lastMotionTime = now;
    g_lastStampX = sx;
    g_lastStampY = sy;
    g_lastStampTime = startTime;
    double nowD = QpcMs();
    double startD = nowD - (double)(now - startTime);
    if (startD < 0.0) startD = 0.0;
    g_hist[g_histN++] = {sx, sy, startWr->right - startWr->left, startWr->bottom - startWr->top, startTime, startD};
    g_velPosX = sx;
    g_velPosY = sy;
    g_velPosT = startTime;
    g_velHavePos = true;
    AppendHistorySample(cx, cy, curWr->right - curWr->left, curWr->bottom - curWr->top, now, nowD);
    RecordSample(cx, cy, curWr->right - curWr->left, curWr->bottom - curWr->top, now);
    // If the first movement already happened before the session was created,
    // seed the speed/wiggle ramp from that real displacement. Previously the
    // first rendered frame stayed empty (trailStrength still 0), leaving a
    // 1-2 frame gap before the trail/hidden replacement appeared at drag start.
    {
        double initStraight = 1.0;
        double initSpeed = MeasureTrailPathSpeed(now, &initStraight);
        if (initSpeed > 0.0) {
            g_trailSpeedEma = initSpeed;
            g_trailStraightEma = initStraight;
            g_trailSpeedAt = now;
        }
    }
    UpdateFrameGap();
    g_trackHwnd = hwnd;
    g_trackOffX = g_spriteOffX;
    g_trackOffY = g_spriteOffY;
    g_trackPosX.store(cx, std::memory_order_relaxed);
    g_trackPosY.store(cy, std::memory_order_relaxed);
    g_sampleActive.store(true, std::memory_order_release);
    Wh_Log(L"Started window trail %dx%d on hwnd %p", g_spriteW, g_spriteH, hwnd);
    return true;
}

// ---- rendering ----

static bool ComposeAndPresent(const RECT& updateScreen, int curX, int curY, bool hideNow) {
    if (!g_trail || !g_bits || !g_memDc) return false;
    RECT dirtyScreen = updateScreen;
    if (g_surfaceRecreated || g_ch == 0 || g_cw == 0) dirtyScreen = g_canvas;
    RECT d;
    if (!IntersectRect(&d, &dirtyScreen, &g_canvas)) return false;
    if (IsEmpty(d)) return false;
    RECT local = ScreenToLocal(d);
    if (local.left < 0) local.left = 0;
    if (local.top < 0) local.top = 0;
    if (local.right > g_cw) local.right = g_cw;
    if (local.bottom > g_ch) local.bottom = g_ch;
    if (IsEmpty(local)) return false;

    CopyTrailToBits(local);
    bool ok = Present(local, true);
    if (ok) g_surfaceRecreated = false;
    if (g_trailActive || hideNow) g_lastHideMode = hideNow;
    return ok;
}

static void HideOverlay() {
    // Overlays stay visible (click-through) with transparent pixels; clear only
    // the region that was actually touched so the next presentation is a tiny
    // partial ULW instead of a full-monitor surface re-upload.
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    for (int i = 0; i < g_monOvN; i++) {
        MonOverlay& m = g_monOv[i];
        if (!m.hwnd || !m.shown || !m.hdc || !m.bits) continue;
        if (!m.hasDirty) continue;
        RECT c;
        if (IntersectRect(&c, &m.dirty, &m.mon)) {
            int l = c.left - m.mon.left, t = c.top - m.mon.top;
            int r = c.right - m.mon.left, b = c.bottom - m.mon.top;
            if (l < 0) l = 0;
            if (t < 0) t = 0;
            if (r > m.w) r = m.w;
            if (b > m.h) b = m.h;
            for (int y = t; y < b; y++) {
                memset(m.bits + (size_t)y * m.w + l, 0, (size_t)(r - l) * 4);
            }
            RECT md = {l, t, r, b};
            POINT dst = {m.mon.left, m.mon.top};
            POINT src = {0, 0};
            SIZE size = {m.w, m.h};
            UPDATELAYEREDWINDOWINFO u = {sizeof(u), nullptr, &dst, &size, m.hdc, &src, 0, &bf, ULW_ALPHA, &md};
            UpdateLayeredWindowIndirect(m.hwnd, &u);
        }
        m.hasDirty = false;
        m.dirty = {};
    }
    g_shown = false;
}

// Ending a drag must not erase the visible afterimage. Keep the captured
// sprite and the current copy list alive, stop spawning new copies, keep the
// overlay active, and let RenderFrame age the remaining copies out on the
// normal elapsed-time curve. EndSession runs only after the last copy expires.
static void BeginFadeOut(LONGLONG now) {
    RestoreRealWindowVisibility();
    if (!g_activeSession) { EndSession(); return; }
    if (g_fadingOut) return;
    // Restore may take a few milliseconds; start the elapsed-time fade from
    // the actual post-restore clock so it never jumps mid-fade.
    now = Now();
    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    if (trailMs < 1) trailMs = 1;
    bool anyLive = false;
    if (!g_inResize && g_sprite) {
        for (int i = 0; i < g_copyN; i++) {
            if (g_copies[i].fade0 > 0.0005f) {
                anyLive = true;
                break;
            }
        }
    }
    if (!anyLive) { EndSession(); return; }
    if (!g_trailAging) StartTrailFade(now);
#ifdef WAT_DIAG
    DIAG("fade_begin,t=%.3f,copies=%d,lastAge=%.3f,aging=%d,wall=%lld", (double)now, g_copyN,
         g_copyN > 0 ? (double)(now - g_copies[g_copyN - 1].t) / (double)trailMs : -1.0,
         g_trailAging ? 1 : 0, WallMs());
#endif
    g_fadingOut = true;
    g_trailAging = true;
    g_sampleActive.store(false, std::memory_order_release);
    HideCrisp();
    WgcPumpCancel();
    if (g_sessionWasTopmost && g_activeHwnd && IsWindow(g_activeHwnd)) {
        SetWindowPos(g_activeHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    g_sessionWasTopmost = false;
    g_hideWanted = false;
    g_hideRestoreSlow = false;
    g_lastLiveRefresh = -1000.0;
}

static void EndSession() {
    RestoreRealWindowVisibility();
    g_sampleActive.store(false, std::memory_order_release);
    if (g_sessionWasTopmost && g_activeHwnd && IsWindow(g_activeHwnd)) {
        SetWindowPos(g_activeHwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    g_sessionWasTopmost = false;
    HideCrisp();
    if (g_activeSession) {
        if (g_trail && !IsEmpty(g_liveRect)) {
            RECT live = g_liveRect;
            ZeroTrailRect(live);
            if (g_shown) {
                RECT local;
                if (IntersectRect(&local, &live, &g_canvas)) {
                    ZeroBitsLocal(ScreenToLocal(local));
                    Present(ScreenToLocal(local), false);
                }
            }
        }
    }
    HideOverlay();
    // If the session ends while the normal restore hold is still protecting
    // the freshly shown real window (e.g. stop hidden then release before the
    // adaptive handoff completes), convert the hold into a crisp repaint
    // cover instead of dropping the mask here and exposing an unpainted frame.
    if (g_restoreHoldActive && !g_realHidden && g_sprite &&
        g_restoreHoldHwnd && g_restoreHoldHwnd == g_activeHwnd &&
        IsWindow(g_restoreHoldHwnd)) {
#ifdef WAT_DIAG
        DIAG("restore_hold_to_cover,hwnd=%p,t=%.3f,wall=%lld", g_restoreHoldHwnd, QpcMs(), WallMs());
#endif
        RefreshReleaseCover(g_restoreHoldHwnd);
    }
    bool keepCover = g_releaseCoverActive && g_releaseCoverHwnd && IsWindow(g_releaseCoverHwnd);
    if (!keepCover) {
        SetHeadWantVisible(false);
        WaitHeadReady(0, 0, 4.0);
    }
    g_tailInHead = false;
    g_tailTransferPending = false;
    g_lastTailN = 0;
    g_overlayBehindHwnd = nullptr;
    ClearRestoreHoldFields();
    ReleaseCrisp();
    free(g_sprite);
    g_sprite = nullptr;
    free(g_spriteRowOpaque);
    g_spriteRowOpaque = nullptr;
    g_spriteW = g_spriteH = g_spriteOffX = g_spriteOffY = 0;
    g_captureWrW = g_captureWrH = 0;
    g_spriteContentAlpha = false;
    g_spriteHwnd = nullptr;
    g_activeSession = false;
    g_fadingOut = false;
    g_trailAging = false;
    g_fadeStart = 0;
    g_fadeMs = 0;
    g_fadeZeroPresented = false;
    g_trailSpeedEma = 0.0;
    g_trailStraightEma = 1.0;
    g_trailSpeedAt = 0;
    g_lastMotionTime = 0;
    g_lastRecordSampleTime = 0;
    g_haveCursorPos = false;
    g_lastCursorX = g_lastCursorY = 0;
    RestoreWindowTransitions(g_activeHwnd);
    g_activeHwnd = nullptr;
    g_pendingHwnd = nullptr;
    g_pendingSpriteValid = false;
    g_preHwnd = nullptr;
    g_preValid = false;
    g_preWr = {};
    g_preCaptureMs = 0;
    g_hoverHwnd = nullptr;
    g_hoverWr = {};
    g_hoverSinceMs = 0;
    g_hoverCursorX = 0;
    g_hoverCursorY = 0;
    AcquireSRWLockExclusive(&g_histLock);
    g_histN = 0;
    ReleaseSRWLockExclusive(&g_histLock);
    g_trailGeomHX = 1.0;
    g_trailGeomHY = 0.0;
    g_trailGeomValid = false;
    g_hideWanted = false;
    g_hideRestoreSlow = false;
    g_hideDefocusActive = false;
    g_hideDefocusCrisp = false;
    g_releaseDefocus = false;
    if (!keepCover) {
        g_releaseCoverActive = false;
        g_releaseCoverHwnd = nullptr;
        g_releaseCoverUntilMs = 0;
        g_releaseCoverHardUntilMs = 0;
        g_releaseCoverCleanSinceMs = 0;
    }
    g_headBlendActive = false;
    g_headBlendR = 0;
    g_headBlendFromR = 0;
    g_headBlendToCrisp = false;
    g_headBlendCrisp = true;
    g_headBlurValid = false;
    g_headDisplayedR = 0;
    g_hideShadowStartMs = 0;
    g_headShadowMixK = 256;
    g_wasHiddenView = false;
    g_headSprite = nullptr;
    g_tailInHead = false;
    g_tailTransferPending = false;
    g_lastTailN = 0;
    g_hideSlowSince = 0;
    g_lastRestoreTime = 0;
    g_hideSuppressUntil = 0;
    g_lastCrossResizeMs = 0;
    g_histTransitionGuard.store(false, std::memory_order_relaxed);
    g_trailActive = false;
    g_lastFrame = 0;
    g_mon = nullptr;
    g_needBaseStamp = false;
    g_liveRect = {};
    g_restoreMaskValid = false;
    g_lastHideMode = false;
    g_copyN = 0;
    g_liveBlur = 0;
    g_crispBlurRadius = 0;
    g_liveDirX = g_liveDirY = 0;
    g_velX = g_velY = 0.0;
    g_velLastT = 0;
    g_velLastTd = 0.0;
    g_blurDirCacheX = g_blurDirCacheY = 0.0f;
    g_blurSpeedCache = 0.0;
    g_blurDirCacheValid = false;
    g_velPrevT = 0;
    g_velHavePos = false;
    g_headBlendLastMs = 0;
    g_headBlendActive = false;
    g_headBlendR = 0;
    g_headBlendCrisp = true;
    g_blurUpdateTime = 0;
    g_stampUseBlur = false;
    g_fadeStampUseBlur = false;
    g_stampSprite = nullptr;
    g_headDrawShadow = false;
    g_headShadowRect = {};
    g_inResize = false;
    g_crossActive = false;
    g_crossGuard.store(false, std::memory_order_relaxed);
    g_velReseed.store(false, std::memory_order_relaxed);
    g_velGraceT.store(0, std::memory_order_relaxed);
    g_lastResizeCapture = 0;
    g_lastResizeChange = 0;
    ResetSpriteCache();
    g_paceAnchor = 0;
    g_paceFrameIdx = 0;
    g_paceWorkMs = 0;
    g_paceHighCount = g_paceLowCount = 0;
    g_lastPresented = false;
    g_framePaceWaitMs = 0;
    g_activeNextRenderMs = 0.0;
    g_lastLiveRefresh = -1000.0;
    g_liveRefreshBackoff = 1.0;
    g_liveUnchangedBackoff = 1.0;
    g_wgcRestartBlockedUntilMs = 0.0;
    g_renderStartMs = 0;
    ClearRestoreHoldFields();
    g_topmostTrail = false;
    WgcPumpCancel();
    SetOverlayCaptureExcluded(false);
}

// Returns true when it had something to show/hide and needs calling again soon.
static void HideTrail()
{
    RestoreRealWindowVisibility();
    RECT oldLive = g_liveRect;
    if (!IsEmpty(oldLive)) {
        ZeroTrailRect(oldLive);
        if (g_shown) {
            RECT d;
            if (IntersectRect(&d, &oldLive, &g_canvas)) {
                ZeroBitsLocal(ScreenToLocal(d));
                Present(ScreenToLocal(d), false);
            }
        }
    }
    HideOverlay();
    bool keepCover = g_releaseCoverActive && g_releaseCoverHwnd && IsWindow(g_releaseCoverHwnd);
    if (!keepCover) SetHeadWantVisible(false);
    RestoreWindowTransitions(g_activeHwnd);
    g_tailInHead = false;
    g_tailTransferPending = false;
    if (!keepCover) {
        g_releaseCoverActive = false;
        g_releaseCoverHwnd = nullptr;
        g_releaseCoverUntilMs = 0;
        g_releaseCoverHardUntilMs = 0;
        g_releaseCoverCleanSinceMs = 0;
    }
    g_lastTailN = 0;
    g_liveRect = {};
    g_trailActive = false;
    g_trailAging = false;
    g_fadeZeroPresented = false;
    // Keep the speed ramp alive while an active trail is temporarily empty
    // (low opacity / fractional alpha below the 8-bit stamp threshold);
    // otherwise each empty frame resets the ramp and the trail can never
    // reach its subtle visible range. Session/fade boundaries reset it.
    g_copyN = 0;
    g_lastHideMode = false;
}

// Active-drag copy lifetime curve (unchanged visual character).
static inline double TrailLifeCurve(double age) {
    if (age <= 0.0) return 1.0;
    if (age >= 1.0) return 0.0;
    double life = 1.0 - age * age;
    double tail = 1.0 - age;
    if (tail < 0.18) {
        double u = tail / 0.18;
        life *= u * u * (3.0 - 2.0 * u);
    }
    return life;
}

// Release / stationary fade-out factor over the configured trail duration:
// 1 at the instant fade starts, 0 at the end, with a flat approach to zero so
// the last visible presentation is a small residual rather than a cliff.
static inline double TrailFadeOutFactor(double r) {
    if (r <= 0.0) return 1.0;
    if (r >= 1.0) return 0.0;
    double rem = 1.0 - r;
    return rem * rem;
}

// Freeze the current afterimage opacity profile and start a full-duration
// elapsed-time fade. Existing copies keep their fixed positions and stay
// alive across the fade; opacity is faded from its current value to zero over
// g_fadeMs, so a release can never leave only a sliver of lifetime because
// the last drag render happened a few milliseconds earlier.
static void StartTrailFade(LONGLONG now) {
    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    if (trailMs < 1) trailMs = 1;
    g_fadeStart = now;
    g_fadeMs = trailMs;
    g_fadeZeroPresented = false;
    g_fadeZeroAt = 0;
    // Freeze whether the active trail was stamped from the directional-blurred
    // sprite so the release/stop fade keeps the same blurred appearance.
    g_fadeStampUseBlur = g_stampUseBlur;
    // Keep the active speed/wiggle ramp alive across a stationary hold: if
    // the user keeps dragging after a brief stop, the trail resumes at the
    // correct strength immediately instead of emptying for a frame. Session
    // boundaries (TryStartSession/EndSession) reset these values.
    // fade0 was stored during the last active render for every copy, so the
    // fade begins from exactly the last presented opacity profile even if a
    // long compositor flush delayed release detection by a few milliseconds.
    int keep = 0;
    for (int i = 0; i < g_copyN; i++) {
        if (g_copies[i].fade0 <= 0.0005f) continue;
        if (keep != i) g_copies[keep] = g_copies[i];
        keep++;
    }
    g_copyN = keep;
}

// Smoothstep + mild convex taper mapping recent path speed to active trail
// opacity strength. Zero slope at both ends: no abrupt threshold; no visible
// trail during slow movement/wiggles, clearly less ghosting at moderate
// speeds, and a strong but restrained trail during fast/very-fast movement.
static inline double TrailStrengthFromSpeed(double speed) {
    if (speed <= TRAIL_SUBTLE_START_SPEED) return 0.0;
    if (speed >= TRAIL_FULL_SPEED) return TRAIL_MAX_STRENGTH;
    double t = (speed - TRAIL_SUBTLE_START_SPEED) / (TRAIL_FULL_SPEED - TRAIL_SUBTLE_START_SPEED);
    double s = t * t * (3.0 - 2.0 * t);
    return TRAIL_MAX_STRENGTH * s;
}

// Smoothed recent path speed over the last ~48 ms window (path length, not
// net displacement, so direction reversals and quick wiggles register
// naturally; the longer window averages OS movement bursts so moderate speed
// does not momentarily look fast).
static double MeasureTrailPathSpeed(LONGLONG now, double* outStraight) {
    double nowD = (double)now;
    AcquireSRWLockShared(&g_histLock);
    double cutoff = nowD - TRAIL_SPEED_WINDOW_MS;
    int first = -1, last = -1;
    double path = 0.0;
    for (int i = 0; i < g_histN; i++) {
        if (g_hist[i].td < cutoff) continue;
        if (first < 0) {
            first = i;
            last = i;
            continue;
        }
        path += EdgeStepDist(g_hist[i - 1], g_hist[i]);
        last = i;
    }
    double dt = (first >= 0 && last > first) ? (g_hist[last].td - g_hist[first].td) : 0.0;
    double straight = 1.0;
    {
        double sCut = nowD - TRAIL_STRAIGHT_WINDOW_MS;
        int sf = -1;
        double sPath = 0.0;
        for (int i = 0; i < g_histN; i++) {
            if (g_hist[i].td < sCut) continue;
            if (sf < 0) { sf = i; continue; }
            sPath += EdgeStepDist(g_hist[i - 1], g_hist[i]);
        }
        if (sf >= 0 && g_histN - 1 > sf) {
            double sSpan = g_hist[g_histN - 1].td - g_hist[sf].td;
            if (sSpan >= 60.0) {
                double net = EdgeStepDist(g_hist[sf], g_hist[g_histN - 1]);
                straight = sPath > 0.5 ? net / sPath : 1.0;
                if (straight < 0.0) straight = 0.0;
                if (straight > 1.0) straight = 1.0;
            }
        }
    }
    ReleaseSRWLockShared(&g_histLock);
    if (outStraight) *outStraight = straight;
    if (dt < 4.0) dt = 4.0;
    if (dt > TRAIL_SPEED_WINDOW_MS) dt = TRAIL_SPEED_WINDOW_MS;
    return path * 1000.0 / dt;
}

// Compact spatial motion tail, resampled from the actual sampled window path.
// Each position-change step is interpolated across its real arrival interval
// (long stationary gaps are compressed) and only the most recent short
// distance behind the current window is kept. Copies are uniformly spaced by
// distance (~1 px) and their stacked opacity tapers to zero at the tail end,
// producing one continuous attached smear instead of a chain of readable
// window snapshots or a large temporal-integration cloud.
struct TrailSeg {
    double x0, y0, dx, dy;
    double len;
    double cumStart;
    double t0, t1;
};

static int ActiveTrailCopyBudget(double area) {
    static int cores = 0;
    if (!cores) {
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        cores = (int)si.dwNumberOfProcessors;
        if (cores < 1) cores = 1;
    }
    double pixelBudget = cores <= 4 ? 16000000.0 : (cores <= 8 ? 32000000.0 : 56000000.0);
    int cap = cores <= 4 ? 64 : (cores <= 8 ? 96 : 160);
    int floorCopies = cores <= 4 ? 16 : (cores <= 8 ? 24 : 36);
    int n = (int)(pixelBudget / (area > 1.0 ? area : 1.0));
    if (n > cap) n = cap;
    if (n < floorCopies) n = floorCopies;
    return n;
}

static int BuildActiveTrailCopies(double nowD, int trailMs, double trailStrength) {
    Sample hist[MAX_SAMPLES];
    int hn = 0;
    AcquireSRWLockShared(&g_histLock);
    hn = g_histN;
    if (hn > MAX_SAMPLES) hn = MAX_SAMPLES;
    if (hn > 0) memcpy(hist, g_hist, (size_t)hn * sizeof(Sample));
    ReleaseSRWLockShared(&g_histLock);

    // If the 1 ms tracker appended a newer position after the render thread
    // sampled g_curX/Y, adopt that newest position as the frame head instead
    // of appending an older snapshot after it (which produced a one-frame
    // backward/leading ghost copy during quick reversals).
    if (hn > 0) {
        const Sample& newest = hist[hn - 1];
        if ((newest.x != g_curX || newest.y != g_curY) && newest.td >= nowD - 1.0) {
            g_curX = newest.x;
            g_curY = newest.y;
        }
    }

    // Compress stationary repeats into position-change events. Actual window
    // movement happens as steps; each new event marks arrival at the new rect.
    Sample ev[MAX_SAMPLES + 2];
    int evN = 0;
    for (int i = 0; i < hn; i++) {
        if (evN > 0 && hist[i].x == ev[evN - 1].x && hist[i].y == ev[evN - 1].y) continue;
        double td = hist[i].td;
        if (evN > 0 && td < ev[evN - 1].td) td = ev[evN - 1].td;
        ev[evN++] = {hist[i].x, hist[i].y, hist[i].w, hist[i].h, (LONGLONG)td, td};
    }
    if (evN == 0 || ev[evN - 1].x != g_curX || ev[evN - 1].y != g_curY) {
        double td = nowD;
        if (evN > 0 && td < ev[evN - 1].td) td = ev[evN - 1].td;
        ev[evN++] = {g_curX, g_curY, g_spriteW, g_spriteH, (LONGLONG)td, td};
    }
    if (evN < 2) return 0;

    TrailSeg segs[MAX_SAMPLES + 2];
    int segN = 0;
    double total = 0.0;
    double cutoff = nowD - (double)trailMs + 1.0;
    for (int i = 1; i < evN; i++) {
        double x0 = ev[i - 1].x, y0 = ev[i - 1].y;
        double dx = (double)ev[i].x - x0, dy = (double)ev[i].y - y0;
        double d = sqrt(dx * dx + dy * dy);
        if (d < 0.25) continue;
        double endT = ev[i].td;
        double segStart = ev[i - 1].td;
        double minStart = endT - TRAIL_BLEND_MAX_MS;
        if (segStart < minStart) segStart = minStart;
        if (segStart > endT) segStart = endT;
        if (endT <= cutoff) continue;
        double fracStart = 0.0;
        if (segStart < cutoff) {
            if (endT <= segStart) continue;
            fracStart = (cutoff - segStart) / (endT - segStart);
            if (fracStart < 0.0) fracStart = 0.0;
            if (fracStart >= 1.0) continue;
        }
        double dRem = d * (1.0 - fracStart);
        if (dRem < 0.25) continue;
        double t0 = segStart;
        if (fracStart > 0.0) {
            t0 = segStart + (endT - segStart) * fracStart;
            if (t0 < cutoff) t0 = cutoff;
            if (t0 > endT) t0 = endT;
        }
        TrailSeg& s = segs[segN++];
        s.x0 = x0 + dx * fracStart;
        s.y0 = y0 + dy * fracStart;
        s.dx = dx * (1.0 - fracStart);
        s.dy = dy * (1.0 - fracStart);
        s.len = dRem;
        s.cumStart = total;
        s.t0 = t0;
        s.t1 = endT;
        total += dRem;
    }
    if (segN == 0 || total < 0.5) return 0;

    (void)trailStrength;
    double maxTailLen = (double)trailMs * TRAIL_TAIL_PX_PER_MS;
    if (maxTailLen < 1.0) maxTailLen = 1.0;
    double tailLen = total < maxTailLen ? total : maxTailLen;
    if (tailLen < 0.5) return 0;
    double firstDist = total - tailLen;

    double area = (double)g_spriteW * (double)g_spriteH;
    int budget = ActiveTrailCopyBudget(area);
    double step = tailLen / (double)(budget > 1 ? budget - 1 : 1);
    if (step < 1.0) step = 1.0;
    int intervals = (int)floor(tailLen / step + 1e-6);
    if (intervals < 1) intervals = 1;
    if (intervals > MAX_TRAIL_COPIES - 2) intervals = MAX_TRAIL_COPIES - 2;
    double firstS = total - (double)intervals * step;
    if (firstS < firstDist) firstS = firstDist;
    if (firstS < 0.0) firstS = 0.0;

    int n = 0;
    int segIdx = 0;
    for (int k = 0; k <= intervals; k++) {
        double sDist = firstS + (double)k * step;
        if (sDist > total) sDist = total;
        while (segIdx + 1 < segN && sDist > segs[segIdx].cumStart + segs[segIdx].len) segIdx++;
        const TrailSeg& s = segs[segIdx];
        double frac = s.len > 0.0 ? (sDist - s.cumStart) / s.len : 0.0;
        if (frac < 0.0) frac = 0.0;
        if (frac > 1.0) frac = 1.0;
        double t = s.t0 + (s.t1 - s.t0) * frac;
        double ct = t;
        if (ct > nowD) ct = nowD;
        if (nowD - ct >= (double)trailMs) continue;
        int px = (int)lround(s.x0 + s.dx * frac);
        int py = (int)lround(s.y0 + s.dy * frac);
        if (n > 0 && g_copies[n - 1].x == px && g_copies[n - 1].y == py) {
            // Same rounded pixel as the previous copy: keep the newer time so
            // sub-pixel movement never inflates stacked opacity.
            if (ct >= g_copies[n - 1].t) g_copies[n - 1].t = ct;
            continue;
        }
        g_copies[n++] = {px, py, ct, 0.0f};
    }

    // Directional trail geometry. The newest path step gives the live movement
    // heading immediately (no smoothing delay). Walking the uniformly sampled
    // path backwards from the current window, keep only the contiguous suffix
    // that stays behind the window and whose behind-distance does not start
    // shrinking again (a retraced pre-turnaround leg). Copies slightly ahead
    // of the live head from a render/tracker timing gap are dropped from the
    // newest end too. Sustained straight/curved motion is only trimmed at the
    // invisible leading overlap; a reversal keeps the new-direction run from
    // the turnaround point while old-direction history is cut immediately.
    int rawN = n;
    int rawAhead = 0;
    double rawAheadPx = 0.0;
    if (n > 1) {
        double dx = (double)ev[evN - 1].x - (double)ev[evN - 2].x;
        double dy = (double)ev[evN - 1].y - (double)ev[evN - 2].y;
        double mag = sqrt(dx * dx + dy * dy);
        if (mag >= 0.5) {
            g_trailGeomHX = dx / mag;
            g_trailGeomHY = dy / mag;
            g_trailGeomValid = true;
        }
        if (g_trailGeomValid) {
            const double aheadTol = -0.25;
            const double retraceTol = 0.75;
            double maxBehind = -1e9;
            bool started = false;
            int keepStart = -1, keepEnd = -1;
            for (int i = n - 1; i >= 0; i--) {
                double behind = -(((double)g_copies[i].x - g_curX) * g_trailGeomHX +
                                  ((double)g_copies[i].y - g_curY) * g_trailGeomHY);
#ifdef WAT_DIAG
                if (behind < -1.0) {
                    rawAhead++;
                    if (-behind > rawAheadPx) rawAheadPx = -behind;
                }
#endif
                if (!started) {
                    if (behind < aheadTol) continue;
                    started = true;
                    maxBehind = behind;
                    keepStart = i;
                    keepEnd = i;
                } else {
                    if (behind < aheadTol || behind < maxBehind - retraceTol) break;
                    if (behind > maxBehind) maxBehind = behind;
                    keepStart = i;
                }
            }
            if (!started) {
                n = 0;
            } else if (keepStart > 0 || keepEnd < n - 1) {
                int kn = keepEnd - keepStart + 1;
                memmove(g_copies, g_copies + keepStart, (size_t)kn * sizeof(TrailCopy));
                n = kn;
            }
        }
    }
#ifdef WAT_DIAG
    DIAG("trail_build,trailMs=%d,total=%.1f,tailLen=%.1f,budget=%d,step=%.2f,intervals=%d,firstS=%.1f,n=%d,segN=%d,evN=%d,rawN=%d,trim=%d,rawAhead=%d,rawAheadPx=%.1f,hx=%.3f,hy=%.3f",
         trailMs, total, tailLen, budget, step, intervals, firstS, n, segN, evN,
         rawN, rawN - n, rawAhead, rawAheadPx, g_trailGeomHX, g_trailGeomHY);
#endif
    return n;
}

static bool RenderFrame(LONGLONG now, bool restoreMask, bool deferPresent, bool blurPrepared) {
    if (!g_activeSession || !g_sprite) return false;
    if (!g_hideWhenFast.load(std::memory_order_relaxed)) g_hideWanted = false;
    g_needBaseStamp = false;
    if (g_inResize) {
        // Never draw an afterimage trail during a resize (including the
        // DPI-change resize that happens when a window crosses monitors).
        g_lastFrame = now;
        return false;
    }

    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    if (trailMs < 1) trailMs = 1;
    bool handoffMask = restoreMask || g_restoreHoldActive;
    if (!g_fadingOut && g_histN <= 0) return false;
    int peakPct = g_opacity.load(std::memory_order_relaxed);
    if (peakPct <= 0) {
        if (g_fadingOut) EndSession();
        return false;
    }
    double peak = peakPct / 100.0;

    bool movedNow = (g_curX != g_lastMotionX || g_curY != g_lastMotionY);
    if (movedNow) {
        g_lastMotionX = g_curX;
        g_lastMotionY = g_curY;
        g_lastMotionTime = now;
    }
    if (!g_fadingOut && !g_trailAging && movedNow) {
        double rawStraight = 1.0;
        double rawSpeed = MeasureTrailPathSpeed(now, &rawStraight);
        if (g_trailSpeedAt <= 0) {
            // First moving render after a stationary session start: use the
            // measured initial speed immediately instead of ramping from zero,
            // so the very first moving frame already draws the trail.
            g_trailSpeedEma = rawSpeed;
            g_trailStraightEma = rawStraight;
        } else {
            double dtMs = (double)(now - g_trailSpeedAt);
            if (dtMs < 4.0) dtMs = 4.0;
            if (dtMs > 60.0) dtMs = 60.0;
            double k = 1.0 - exp(-dtMs / TRAIL_SPEED_SMOOTH_MS);
            g_trailSpeedEma += (rawSpeed - g_trailSpeedEma) * k;
            g_trailStraightEma += (rawStraight - g_trailStraightEma) * k;
        }
        g_trailSpeedAt = now;
    }
    double straightMul = TRAIL_WIGGLE_MIN + (1.0 - TRAIL_WIGGLE_MIN) * g_trailStraightEma;
    double trailStrength = TrailStrengthFromSpeed(g_trailSpeedEma) * straightMul;
#ifdef WAT_DIAG
    if (movedNow && !g_fadingOut && !g_trailAging) {
        double diagStraight = 1.0;
        DIAG("trail_strength,t=%.3f,raw=%.1f,ema=%.1f,straight=%.2f,strength=%.3f", (double)now,
             MeasureTrailPathSpeed(now, &diagStraight), g_trailSpeedEma, g_trailStraightEma, trailStrength);
    }
#endif
    // No window/cursor motion for 24 ms while the button is still held:
    // freeze the last presented trail profile and start its full-duration
    // fade before pruning any copies that aged during a compositor flush.
    // While the real window is hidden, wait for the confirmed stop transition
    // (stop cutoff clears hideWanted and RenderThread restores the real window
    // before this frame) so the clipped fade never runs over a hidden window.
    if (!g_fadingOut && !g_trailAging && g_copyN > 0 &&
        !g_realHidden && !g_hideWanted && now - g_lastMove > HIDE_STOP_MS &&
        now - g_lastMotionTime >= 24) {
#ifdef WAT_DIAG
        DIAG("fade_begin_stationary,t=%.3f,copies=%d,hidden=%d,wall=%lld",
             (double)now, g_copyN, g_realHidden ? 1 : 0, WallMs());
#endif
        StartTrailFade(now);
        g_trailAging = true;
    }

    // Active trail: re-derive a dense, uniformly spaced copy list from the
    // actual sampled window path every frame (fixed positions are snapshotted
    // into the same list when a fade begins, preserving the 000097 lifecycle).
    int spawnedThisFrame = 0;
    if (!g_fadingOut) {
        if (g_trailAging && g_lastMotionTime > g_fadeStart) {
            // Motion resumed while the button is still held: discard the
            // paused fade snapshot and start a fresh active trail.
#ifdef WAT_DIAG
            DIAG("fade_abort_resume,t=%.3f,wall=%lld", (double)now, WallMs());
#endif
            g_copyN = 0;
            g_trailAging = false;
            g_activeNextRenderMs = 0.0;
        }
        if (!g_trailAging) {
            if (!blurPrepared) UpdateTrailBlur();
            g_copyN = BuildActiveTrailCopies(QpcMs(), trailMs, trailStrength);
            spawnedThisFrame = g_copyN;
        }
    }

    bool applyFade = g_fadingOut || g_trailAging;
    bool useBlurStamp = applyFade ? (g_fadeStampUseBlur && g_blurOut != nullptr)
                                  : (g_stampUseBlur && g_blurOut != nullptr);
    g_stampSprite = useBlurStamp ? g_blurOut : g_sprite;
    double fadeMul = 1.0;
    if (applyFade) {
        int fadeMs = g_fadeMs > 0 ? g_fadeMs : trailMs;
        double r = (double)(now - g_fadeStart) / (double)fadeMs;
        fadeMul = TrailFadeOutFactor(r);
    }

    g_stampN = 0;
    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    // The dragged window is huge compared with the trail displacement, so a
    // pixel in the exposed trail is covered by many earlier copies at once.
    // Give each copy only the extra opacity needed to make the stacked result
    // follow the target fade curve, instead of saturating into a solid slab.
    double prevTarget = 0.0;  // target opacity of the previous (older) copy
#ifdef WAT_DIAG
    int diagAgeSkip = 0, diagTargetSkip = 0, diagAlphaSkip = 0, diagTimeBack = 0;
    int diagAheadN = 0;
    double diagAheadMax = 0.0;
    double diagMinAge = 9.0, diagMaxAge = -1.0;
    LONGLONG diagPrevT = LLONG_MIN;
#endif
    for (int i = 0; i < g_copyN && g_stampN < STAMP_MAX_COPIES + 2; i++) {
        double target;
        if (applyFade) {
            target = peak * (double)g_copies[i].fade0 * fadeMul;
        } else {
            double age = (QpcMs() - g_copies[i].t) / (double)trailMs;
            if (age < 0) age = 0;
#ifdef WAT_DIAG
            if (age < diagMinAge) diagMinAge = age;
            if (age > diagMaxAge) diagMaxAge = age;
            if (g_copies[i].t < diagPrevT) diagTimeBack++;
            diagPrevT = g_copies[i].t;
#endif
            if (age >= 1.0) {
#ifdef WAT_DIAG
                diagAgeSkip++;
#endif
                continue;
            }
            double life = TrailLifeCurve(age);
            // Spatial taper: zero at the far end of the compact tail and
            // rising smoothly toward the current window. Combined with the
            // oldest-to-newest differential alpha stacking this makes the
            // exposed tail a soft continuous gradient instead of a solid
            // short-window slab or a readable duplicate.
            double spatial = g_copyN > 1 ? (double)i / (double)(g_copyN - 1) : 1.0;
            if (spatial < 0.0) spatial = 0.0;
            if (spatial > 1.0) spatial = 1.0;
            // Strong near the trailing edge, then a smooth decelerating fade
            // to zero at the far end (1 - (1-u)^2). This keeps ordinary-speed
            // trails visible along their length without turning the newest
            // edge opaque or creating discrete copies.
            double taper = spatial * (2.0 - spatial);
            // Speed-dependent active strength; stored in fade0 so the
            // unchanged release fade starts from the exact last presented
            // opacity profile and fades over the same full duration.
            double activeAlpha = life * taper * trailStrength;
            g_copies[i].fade0 = (float)activeAlpha;
            target = peak * activeAlpha;
#ifdef WAT_DIAG
            if (g_trailGeomValid && target > 0.02) {
                double ahead = ((double)g_copies[i].x - g_curX) * g_trailGeomHX +
                               ((double)g_copies[i].y - g_curY) * g_trailGeomHY;
                if (ahead > 1.0) {
                    diagAheadN++;
                    if (target > diagAheadMax) diagAheadMax = target;
                }
            }
#endif
        }
        if (target <= prevTarget) {
#ifdef WAT_DIAG
            diagTargetSkip++;
#endif
            continue;
        }
        double alpha = (target - prevTarget) / (1.0 - prevTarget);
        if (alpha * 255.0 < 0.5) {
#ifdef WAT_DIAG
            diagAlphaSkip++;
#endif
            continue;
        }
        prevTarget = target;
        UINT32 alphaByte = (UINT32)(alpha * 255.0 + 0.5);
        if (alphaByte < 1) alphaByte = 1;
        if (alphaByte > 255) alphaByte = 255;
        int sx = g_copies[i].x, sy = g_copies[i].y;
        g_stampList[g_stampN++] = {sx, sy, alphaByte};
        if (sx < minX) minX = sx;
        if (sy < minY) minY = sy;
        if (sx + g_spriteW > maxX) maxX = sx + g_spriteW;
        if (sy + g_spriteH > maxY) maxY = sy + g_spriteH;
    }
#ifdef WAT_DIAG
    DIAG("trail_frame,t=%.3f,fade=%d,aging=%d,copies=%d,spawn=%d,stamps=%d,fadeMul=%.3f,minAge=%.3f,maxAge=%.3f,ageSkip=%d,targetSkip=%d,alphaSkip=%d,timeBack=%d",
         (double)now, g_fadingOut ? 1 : 0, g_trailAging ? 1 : 0, g_copyN, spawnedThisFrame, g_stampN, fadeMul,
         diagMinAge, diagMaxAge, diagAgeSkip, diagTargetSkip, diagAlphaSkip, diagTimeBack);
    DIAG("trail_ahead,t=%.3f,valid=%d,hx=%.3f,hy=%.3f,aheadN=%d,aheadMax=%.3f",
         (double)now, g_trailGeomValid ? 1 : 0, g_trailGeomHX, g_trailGeomHY,
         diagAheadN, diagAheadMax);
    if (g_stampN > 0) {
        int cminX = g_stampList[0].x, cmaxX = g_stampList[0].x;
        int cminY = g_stampList[0].y, cmaxY = g_stampList[0].y;
        UINT32 amax = 0;
        for (int i = 0; i < g_stampN; i++) {
            if (g_stampList[i].x < cminX) cminX = g_stampList[i].x;
            if (g_stampList[i].x > cmaxX) cmaxX = g_stampList[i].x;
            if (g_stampList[i].y < cminY) cminY = g_stampList[i].y;
            if (g_stampList[i].y > cmaxY) cmaxY = g_stampList[i].y;
            if (g_stampList[i].alpha > amax) amax = g_stampList[i].alpha;
        }
        DIAG("trail_geom,t=%.3f,cur=%d,%d,first=%d,%d,last=%d,%d,min=%d,%d,max=%d,%d,amax=%u",
             (double)now, g_curX, g_curY, g_stampList[0].x, g_stampList[0].y,
             g_stampList[g_stampN - 1].x, g_stampList[g_stampN - 1].y,
             cminX, cminY, cmaxX, cmaxY, amax);
    }
#endif
    bool releaseHeadOnly = g_releaseDefocus && !g_fadingOut && !g_trailAging;
    // Head mode: the opaque replacement lives in its own layered window so it
    // keeps rendering/fading even when the trail has no active copies.
    bool headMode = !handoffMask && !applyFade && g_activeSession && g_sprite &&
                    (g_hideWanted || g_realHidden || g_releaseDefocus);
    if (g_stampN == 0 && !handoffMask && !headMode) {
        if (g_tailInHead && g_tailTransferPending) {
            SetHeadWantVisible(false);
            g_tailInHead = false;
            g_tailTransferPending = false;
            WaitHeadReady(0, 0, 2.0);
        }
#ifdef WAT_DIAG
        DIAG("trail_frame_empty,t=%.3f,fade=%d,aging=%d,zero=%d,copies=%d", (double)now,
             g_fadingOut ? 1 : 0, g_trailAging ? 1 : 0, g_fadeZeroPresented ? 1 : 0, g_copyN);
#endif
        if (g_fadingOut || g_trailAging) {
            if (!g_fadeZeroPresented) {
                // Present one fully transparent overlay frame before hiding
                // the window so the final visual transition is an explicit
                // fade-to-zero step, not a cut from residual pixels to hidden.
                if (!IsEmpty(g_liveRect)) {
                    RECT live = g_liveRect;
                    ZeroTrailRect(live);
                    if (g_shown) {
                        RECT local;
                        if (IntersectRect(&local, &live, &g_canvas)) {
                            ZeroBitsLocal(ScreenToLocal(local));
                            Present(ScreenToLocal(local), true);
                        }
                    }
                }
                g_fadeZeroPresented = true;
                g_fadeZeroAt = now;
                g_lastFrame = now;
                return true;
            }
            // Hold the transparent frame briefly so the final invisible step
            // is observable for at least one display/capture interval before
            // the overlay window is hidden.
            if (now - g_fadeZeroAt < 20) {
                g_lastFrame = now;
                return true;
            }
#ifdef WAT_DIAG
            DIAG("fade_complete,t=%.3f,fadingOut=%d,aging=%d,hidden=%d,wall=%lld",
                 (double)now, g_fadingOut ? 1 : 0, g_trailAging ? 1 : 0,
                 g_realHidden ? 1 : 0, WallMs());
#endif
            if (g_fadingOut) {
                EndSession();
            } else {
                HideTrail();
            }
            return false;
        }
        HideTrail();
        return false;
    }

    RECT curRect = {g_curX, g_curY, g_curX + g_spriteW, g_curY + g_spriteH};
    // Every trail copy uses the same window sprite. Overlapping copies in the
    // current window rectangle therefore only accumulate to one uniform
    // opacity, and the newest copy is overwritten anyway:
    //   - while hiding, the hidden head snapshot overwrites the newest rect;
    //   - while the real window is visible, the real window masks that rect
    //     and one base snapshot below it covers any OS position burst between
    //     snapshot and presentation.
    // So stamp copies only outside the core rectangle and draw the core once.
    // This is visually equivalent but avoids tens of full-window blends per
    // frame (the main CPU spike source on large windows).
    bool hiddenView = headMode;
    // The hidden replacement head is drawn at the live window rect sampled
    // for this frame (curRect), never at a potentially lagging older trail
    // stamp, so the original window's swap to/from the replacement cannot
    // shift position.
    RECT headRect = curRect;
    // During release-defocus the real window is already visible beneath the
    // topmost replacement, so keep its real DWM shadow and skip the synthetic
    // one (no doubled shadow, no shadow swap when the overlay is demoted).
    bool drawHeadShadow = hiddenView && !g_releaseDefocus;
    HeadTailStamp relTail[STAMP_MAX_COPIES + 2];
    int relTailN = 0;
    bool tailSuppressed = false;
    // Publish the replacement head bitmap to TrackThread's dedicated layered
    // window. In hidden/handoff mode the trail tail is composed into that same
    // bitmap so it moves rigidly with the live window at TrackThread cadence.
    if (hiddenView) {
        if (!g_headWantVisible.load(std::memory_order_acquire)) {
            // The replacement window becomes visible on this frame. Start its
            // blur ramp here (with crisp content identical to the window it
            // replaces) rather than when hide was first requested, which could
            // be a pacing-wait frame earlier; otherwise the first presented
            // replacement frame could already carry a large blur radius and
            // read as a single-frame sharp->blur pop.
            g_headBlendActive = true;
            g_headBlendR = 0.0f;
            g_headDisplayedR = 0.0f;
            g_headBlendCrisp = true;
            g_headBlurValid = false;
            g_headEaseActive = false;
            g_headBlendLastMs = QpcMs();
            g_wasHiddenView = true;
        }
        const UINT32* hsprite = g_sprite;
        int hkind = 0;
        float hr = 0.0f, hdx = 0.0f, hdy = 0.0f;
        if (g_headBlendActive && !g_headBlendCrisp && g_headBlendR > 0.001f) {
            if (g_headBlurValid && g_headBlurSpriteVer == g_spriteVersion && g_headBlurOut) {
                hsprite = g_headBlurOut;
                hkind = 2;
                hr = g_headBlurRadius;
                hdx = g_headBlurDirX;
                hdy = g_headBlurDirY;
            } else {
                hsprite = g_sprite;
            }
        } else if (g_headBlendActive && !g_headBlendCrisp && g_headDisplayedR > 0.001f) {
            if (g_blurOut && g_crispValid && g_stampUseBlur) {
                hsprite = g_blurOut;
                hkind = 1;
                hr = g_crispBlurRadius;
                hdx = g_crispBlurDirX;
                hdy = g_crispBlurDirY;
            }
        }
        relTailN = MakeRelativeTailStamps(relTail, STAMP_MAX_COPIES + 2);
        bool tailUsesBlur = relTailN > 0 && useBlurStamp && g_blurOut != nullptr;
        const UINT32* tailSprite = tailUsesBlur ? g_blurOut : g_sprite;
        bool pubOk = PublishHeadContentEx(hsprite, hkind, hr, hdx, hdy, drawHeadShadow,
                                          relTail, relTailN, tailSprite, tailUsesBlur,
                                          tailUsesBlur ? g_lastCrispBitmapMs : 0.0, true);
        if (pubOk) {
            RememberLastTail(relTail, relTailN, tailUsesBlur);
            g_tailInHead = true;
            g_tailTransferPending = false;
            tailSuppressed = true;
        } else {
            // Automatic fallback to the legacy overlay tail if the padded head
            // surface cannot be allocated.
            g_tailInHead = false;
            g_tailTransferPending = false;
            PublishHeadContent(hsprite, hkind, hr, hdx, hdy, drawHeadShadow);
        }
        SetHeadWantVisible(true);
    } else if (handoffMask) {
        // Restore handoff mask: keep the shadowless crisp mask visible and
        // following the window; carry the live trail tail in the same bitmap.
        if (g_tailInHead) {
            relTailN = MakeRelativeTailStamps(relTail, STAMP_MAX_COPIES + 2);
            bool tailUsesBlur = relTailN > 0 && useBlurStamp && g_blurOut != nullptr;
            const UINT32* tailSprite = tailUsesBlur ? g_blurOut : g_sprite;
            bool pubOk = PublishHeadContentEx(g_sprite, 0, 0.0f, 0.0f, 0.0f, false,
                                              relTail, relTailN, tailSprite, tailUsesBlur,
                                              tailUsesBlur ? g_lastCrispBitmapMs : 0.0, false);
            if (pubOk) {
                RememberLastTail(relTail, relTailN, tailUsesBlur);
                tailSuppressed = true;
            } else {
                g_tailInHead = false;
                PublishHeadContent(g_sprite, 0, 0.0f, 0.0f, 0.0f, false);
            }
        }
        SetHeadWantVisible(true);
    } else if (!g_restoreHoldActive && !g_releaseCoverActive) {
        if (!(g_tailInHead && g_tailTransferPending)) SetHeadWantVisible(false);
    }
    bool transferPending = g_tailInHead && g_tailTransferPending && !hiddenView && !handoffMask;
    if (tailSuppressed) {
        // The head bitmap carries the whole tail while hidden/in handoff. Keep
        // the trail overlay transparent, clearing any pre-hide overlay pixels
        // once. Head-only frames are paced by the main loop's head-only path.
        RECT oldLive = g_liveRect;
        if (!IsEmpty(oldLive)) {
            // Do not clear the overlay before the head with the carried tail
            // has actually committed on screen; otherwise one or more frames
            // show the real window without the trail during hide takeover.
            unsigned hv = g_headShareVer.load(std::memory_order_acquire);
            WaitHeadReady(hv, 0, 8.0);
            ZeroTrailRect(oldLive);
            if (g_shown) {
                RECT d;
                if (IntersectRect(&d, &oldLive, &g_canvas) && !IsEmpty(d)) {
                    RECT local = ScreenToLocal(d);
                    if (local.left < 0) local.left = 0;
                    if (local.top < 0) local.top = 0;
                    if (local.right > g_cw) local.right = g_cw;
                    if (local.bottom > g_ch) local.bottom = g_ch;
                    if (!IsEmpty(local)) {
                        CopyTrailToBits(local);
                        Present(local, true);
                    }
                }
            }
        }
        g_liveRect = {};
        g_trailActive = true;
        g_lastFrame = now;
        if (g_trailActive || hiddenView) g_lastHideMode = hiddenView;
        if (g_hideWanted && !applyFade && (g_shown || hiddenView) && !g_realHidden && g_activeHwnd &&
            !g_inResize && !g_releaseDefocus && g_hideWhenFast.load(std::memory_order_relaxed) &&
            (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
            ApplyRealWindowHide(g_activeHwnd);
        }
        return true;
    }
    RECT need = curRect;
    if (g_stampN > 0) {
        RECT stampNeed = MakeRect(minX, minY, maxX, maxY);
        UnionRect(&need, &need, &stampNeed);
    }
    if (!EnsureCanvas(need)) {
        if (g_fadingOut) { EndSession(); return false; }
        HideTrail();
        return false;
    }
    RECT newLive;
    if (!IntersectRect(&newLive, &need, &g_canvas)) {
        if (g_fadingOut) { EndSession(); return false; }
        HideTrail();
        return false;
    }

    RECT oldLive = g_liveRect;
    if (!IsEmpty(oldLive)) ZeroTrailRect(oldLive);
    g_jobBandRect = newLive;
    g_headRect = headRect;
    if (applyFade) {
        // During release/stop fade the real window is restored and masks the
        // current rect; only the exposed tail needs stamping.
        g_stampClipCore = true;
        g_stampCoreRect = curRect;
    } else if (g_stampN > 0) {
        g_stampClipCore = true;
        // The overlay clip uses the full current window rect; DrawSpriteMinusCore
        // skips only rows that are fully opaque in the captured sprite alpha and
        // paints under transparent/rounded corner pixels.
        g_stampCoreRect = curRect;
    } else {
        g_stampClipCore = false;
    }
#ifdef WAT_DIAG
    double diagStampT0 = QpcMs();
#endif
    if (g_stampN > 0) RunParallel(StampBandJob);
    // The head window owns the replacement/mask. The trail overlay only draws
    // a base snapshot under the visible real window so OS position bursts
    // between snapshot and presentation are covered by the trail layer.
    bool doBase = !applyFade && !hiddenView && !handoffMask && g_stampN > 0 && (g_stampSprite || g_sprite);
    if (doBase) {
        g_headRect = curRect;
        g_headDrawShadow = false;
        double baseTarget = prevTarget;
        if (baseTarget < 0.0) baseTarget = 0.0;
        if (baseTarget > 1.0) baseTarget = 1.0;
        int kk = (int)lround(baseTarget * 255.0) + 1;
        if (kk < 1) kk = 1;
        if (kk > 256) kk = 256;
        g_headK = (UINT32)kk;
        g_headSprite = nullptr;
        RunParallel(OverwriteHeadJob);
    }
#ifdef WAT_DIAG
    DIAG("trail_stamp,dur=%.3f,copies=%d,stamps=%d,area=%dx%d,band=%dx%d,clip=%d,core=%d,%d,%d,%d",
         QpcMs() - diagStampT0, g_copyN, g_stampN, g_spriteW, g_spriteH,
         newLive.right - newLive.left, newLive.bottom - newLive.top,
         g_stampClipCore ? 1 : 0, g_stampCoreRect.left, g_stampCoreRect.top,
         g_stampCoreRect.right, g_stampCoreRect.bottom);
#endif

    if (g_stampN == 0) {
        // No trail copies right now (hidden head-only, release defocus, or
        // restore handoff mask). Clear only the previously painted trail area
        // in the overlay; the replacement head is handled by its own window.
        if (!IsEmpty(oldLive)) {
            RECT d;
            if (IntersectRect(&d, &oldLive, &g_canvas) && !IsEmpty(d)) {
                RECT local = ScreenToLocal(d);
                if (local.left < 0) local.left = 0;
                if (local.top < 0) local.top = 0;
                if (local.right > g_cw) local.right = g_cw;
                if (local.bottom > g_ch) local.bottom = g_ch;
                if (!IsEmpty(local)) {
                    CopyTrailToBits(local);
                    Present(local, true);
                }
            }
        }
        g_liveRect = {};
        g_trailActive = true;
        g_lastFrame = now;
        if (g_trailActive || hiddenView) g_lastHideMode = hiddenView;
        if (g_hideWanted && !applyFade && g_shown && !g_realHidden && g_activeHwnd &&
            !g_inResize && !g_releaseDefocus && g_hideWhenFast.load(std::memory_order_relaxed) &&
            (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
            ApplyRealWindowHide(g_activeHwnd);
        }
        return true;
    }

    RECT update;
    UnionRect(&update, &oldLive, &newLive);
    UnionRect(&update, &update, &curRect);
    bool presentedOk = false;
    if (restoreMask && deferPresent) {
        RECT dirtyScreen = update;
        if (g_surfaceRecreated || g_ch == 0 || g_cw == 0) dirtyScreen = g_canvas;
        RECT d;
        if (IntersectRect(&d, &dirtyScreen, &g_canvas) && !IsEmpty(d)) {
            RECT local = ScreenToLocal(d);
            if (local.left < 0) local.left = 0;
            if (local.top < 0) local.top = 0;
            if (local.right > g_cw) local.right = g_cw;
            if (local.bottom > g_ch) local.bottom = g_ch;
            if (!IsEmpty(local)) {
                CopyTrailToBits(local);
                g_restoreMaskLocal = local;
                g_restoreMaskValid = true;
            }
        }
        if (g_trailActive || hiddenView) g_lastHideMode = hiddenView;
    } else {
        presentedOk = ComposeAndPresent(update, g_curX, g_curY, hiddenView);
    }
    g_liveRect = newLive;
    g_trailActive = true;
    g_lastFrame = now;
    if (transferPending && presentedOk) {
        // The overlay tail is now committed; retire the rigid head+tail mask.
        // The real window is already visible underneath, so the swap only
        // removes the duplicated topmost pixels.
        SetHeadWantVisible(false);
        g_tailInHead = false;
        g_tailTransferPending = false;
        WaitHeadReady(0, 0, 3.0);
    }
    // Hide the real window only after the replacement head has been shown and
    // the trail submitted, so both layers switch in the same compositor frame.
    if (g_hideWanted && !applyFade && g_shown && !g_realHidden && g_activeHwnd &&
        !g_inResize && !g_releaseDefocus && g_hideWhenFast.load(std::memory_order_relaxed) &&
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
        ApplyRealWindowHide(g_activeHwnd);
    }
    return true;
}

static void HandleMoveLoop(HWND moveHwnd, LONGLONG now) {
    RECT wr;
    if (!IsValidMoveWindow(moveHwnd) || !GetWindowRect(moveHwnd, &wr) || IsZoomed(moveHwnd)) {
        if (g_activeSession && !g_fadingOut && !g_releaseDefocus) BeginFadeOut(now);
        g_pendingHwnd = nullptr;
        return;
    }

    if (g_activeSession && g_fadingOut) {
        if (moveHwnd == g_activeHwnd && !g_inResize && g_sprite) {
            // A new drag on the same window started before the previous fade
            // finished: drop the residual snapshot cleanly and start fresh so
            // the old trail can never jump back to a brighter opacity.
            g_fadingOut = false;
            g_trailAging = false;
            g_fadeStart = 0;
            g_fadeMs = 0;
            g_copyN = 0;
            g_sampleActive.store(true, std::memory_order_release);
            g_hideWanted = false;
            g_hideRestoreSlow = false;
            g_hideSlowSince = 0;
            g_hideSuppressUntil = 0;
            g_lastCrossResizeMs = 0;
            g_blurUpdateTime = now;
            if (g_sprite) WgcPumpEnsureTarget(moveHwnd, g_spriteW, g_spriteH);
        } else {
            EndSession();
        }
    }

    if (g_activeSession) {
        int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
        if (moveHwnd != g_activeHwnd) {
            EndSession();
        } else {
            bool sizeDiffersFromSprite = (ww != g_captureWrW || wh != g_captureWrH);
            if (sizeDiffersFromSprite) {
                bool firstCross = !g_crossActive;
                if (firstCross || ww != g_resizeObsW || wh != g_resizeObsH) {
                    if (firstCross) {
                        // Stop the WGC stream before the window crosses a DPI
                        // boundary / resizes, and hold restart until settled so
                        // capture never disturbs the transition.
                        WgcPumpStopAndWait(20.0);
                        g_wgcPumpHoldUntilMs = QpcMs() + 150.0;
                    }
                    g_crossActive = true;
                    g_crossGuard.store(true, std::memory_order_relaxed);
                    g_resizeObsW = ww;
                    g_resizeObsH = wh;
                    g_lastResizeChange = now;
                    g_lastResizeCapture = 0;
#ifdef WAT_DIAG
                    if (firstCross) {
                        DIAG("cross_resize_begin,ww=%d,wh=%d,oldW=%d,oldH=%d,hidden=%d,shown=%d,n=%d,t=%.3f",
                             ww, wh, g_captureWrW, g_captureWrH, g_realHidden ? 1 : 0,
                             g_shown ? 1 : 0, g_histN, QpcMs());
                    }
#endif
                }
                // Crossing a DPI boundary resizes the real window. Keep the
                // drag session, pixels, history, blur state and pacing alive:
                // immediately rescale the current sprite to the new physical
                // size so the head/trail stays continuous, then let the normal
                // visible live refresh pick up a real new-DPI capture when the
                // window is visible. Never restore/hide or clear the trail here.
                if (RescaleSpriteForWindow(moveHwnd, wr)) {
                    g_curX = wr.left + g_spriteOffX;
                    g_curY = wr.top + g_spriteOffY;
                    g_trackOffX = g_spriteOffX;
                    g_trackOffY = g_spriteOffY;
                }
            } else if (g_crossActive && now - g_lastResizeChange > 24) {
                g_crossActive = false;
                g_crossGuard.store(false, std::memory_order_relaxed);
                g_velReseed.store(true, std::memory_order_relaxed);
                g_velGraceT.store(Now(), std::memory_order_relaxed);
                g_lastResizeCapture = 0;
                g_lastLiveRefresh = -1000.0;
                g_liveRefreshBackoff = 1.0;
                g_liveUnchangedBackoff = 1.0;
#ifdef WAT_DIAG
                DIAG("cross_resize_settled,ww=%d,wh=%d,hidden=%d,t=%.3f", ww, wh, g_realHidden ? 1 : 0, QpcMs());
#endif
            }
            int visX = wr.left + g_spriteOffX;
            int visY = wr.top + g_spriteOffY;
            g_curX = visX;
            g_curY = visY;
            g_trackOffX = g_spriteOffX;
            g_trackOffY = g_spriteOffY;
            RecordSample(visX, visY, wr.right - wr.left, wr.bottom - wr.top, now);
            return;
        }
    }

    if (g_pendingHwnd != moveHwnd) {
        int ww = wr.right - wr.left, wh = wr.bottom - wr.top;
        if (g_preValid && g_preHwnd == moveHwnd && g_sprite) {
            // Pick up any newer WGC frame that arrived between the last
            // hover poll and this mouse-down/move before consuming the pre
            // sprite, so the drag never starts from an outdated frame.
            if (TryInstallLatestWgcFrame(moveHwnd, true, true)) {
                RECT preNow;
                if (GetWindowRect(moveHwnd, &preNow) && EqualRect(&preNow, &g_preWr)) {
                    g_preCaptureMs = QpcMs();
                }
            }
            ww = wr.right - wr.left;
            wh = wr.bottom - wr.top;
        }
        if (g_preValid && g_preHwnd == moveHwnd && g_sprite &&
            ww == g_captureWrW && wh == g_captureWrH) {
            g_pendingHwnd = moveHwnd;
            g_pendingWr = g_preWr;
            g_pendingTime = g_preTime > 0 ? g_preTime : now;
            g_pendingSpriteValid = true;
            g_preValid = false;
            g_preHwnd = nullptr;
            return;
        }
        // Stale/mismatched pre-capture: release the sprite but keep a WGC
        // pump that is already warming for this same move-loop target so the
        // first real session/frame can still use its freshest frame.
        ClearPrecaptureSprite(true);
        g_pendingHwnd = moveHwnd;
        g_pendingWr = wr;
        g_pendingTime = now;
        g_pendingSpriteValid = false;
        // Do not capture or allocate here: the move loop also runs for
        // border/corner resizes, which must stay completely trail-free and must
        // not open a WGC capture session during a monitor/DPI transition.
        // Titlebar drags were already pre-captured by UpdatePrecapture().
        return;
    }
    int pw = g_pendingWr.right - g_pendingWr.left, ph = g_pendingWr.bottom - g_pendingWr.top;
    int nw = wr.right - wr.left, nh = wr.bottom - wr.top;
    bool sizeChanged = nw != pw || nh != ph;
    bool movedOrResized = wr.left != g_pendingWr.left || wr.top != g_pendingWr.top ||
                          sizeChanged;
    if (movedOrResized) {
        if (sizeChanged) {
            // Resize gesture started before any trail session: never start a
            // move trail for it. Release any titlebar pre-capture sprite and
            // WGC session, and wait for the size to settle.
            ClearPrecaptureSprite();
            g_wgcRestartBlockedUntilMs = 0.0;
            g_pendingWr = wr;
            g_pendingTime = now;
            g_pendingSpriteValid = false;
            return;
        }
        if (now - g_lastCaptureFail >= 100) {
            RECT startWr = g_pendingWr;
            LONGLONG startTime = g_pendingTime;
            if (TryStartSession(moveHwnd, &wr, &startWr, startTime, now)) {
                g_pendingHwnd = nullptr;
                return;
            }
            g_lastCaptureFail = now;
            g_pendingWr = wr;
            g_pendingTime = now;
            g_pendingSpriteValid = false;
        }
    } else {
        g_pendingWr = wr;
        g_pendingTime = now;
    }
}

static LRESULT CALLBACK OverlayProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    // Keep both the trail overlay and the crisp helper unconditionally
    // transparent to hit-testing and activation. WS_EX_TRANSPARENT already
    // provides this, but handling the messages explicitly guarantees that a
    // compositor/theme edge case can never leave an invisible click barrier
    // over a titlebar.
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h, msg, wp, lp);
}

static void PumpMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            g_stop.store(true, std::memory_order_release);
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

static bool NeedsRender(LONGLONG now) {
    if (g_shown || g_trailActive || g_fadingOut || g_trailAging || g_hideWanted || g_needBaseStamp ||
        g_crispShown.load(std::memory_order_acquire)) return true;
    int trailMs = g_trailMs.load(std::memory_order_relaxed);
    return now - g_lastMove <= (LONGLONG)trailMs + 80;
}

static DWORD WINAPI RenderThread(void*) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
    HINSTANCE inst = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)&OverlayProc, &inst)) {
        Wh_Log(L"Could not get the mod module");
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 0;
    }
    const WCHAR* overlayClass = L"WindowAfterimageTrailOverlay";
    const WCHAR* crispClass = L"WindowAfterimageTrailCrisp";
    const WCHAR* headClass = L"WindowAfterimageTrailHead";
    WNDCLASSW wc = {};
    wc.lpfnWndProc = OverlayProc;
    wc.hInstance = inst;
    wc.lpszClassName = overlayClass;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %u", GetLastError());
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 0;
    }
    wc.lpszClassName = crispClass;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW crisp failed: %u", GetLastError());
        UnregisterClassW(overlayClass, inst);
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 0;
    }
    wc.lpszClassName = headClass;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW head failed: %u", GetLastError());
        UnregisterClassW(crispClass, inst);
        UnregisterClassW(overlayClass, inst);
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 0;
    }
    g_overlayInst = inst;
    g_memDc = CreateCompatibleDC(nullptr);
    SyncMonitorOverlays();
    if (!g_memDc || g_monOvN <= 0) {
        Wh_Log(L"Could not create overlay windows");
        DestroyMonitorOverlays();
        if (g_memDc) DeleteDC(g_memDc);
        g_memDc = nullptr;
        UnregisterClassW(headClass, inst);
        UnregisterClassW(crispClass, inst);
        UnregisterClassW(overlayClass, inst);
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 0;
    }
    GetVirtualRect(&g_virtualRect);
    // Pre-allocate one virtual-desktop-sized trail canvas when reasonably
    // sized so crossing monitors never reallocates/copies a giant surface or
    // forces a full-canvas presentation mid-drag.
    {
        long long vw = (long long)g_virtualRect.right - g_virtualRect.left;
        long long vh = (long long)g_virtualRect.bottom - g_virtualRect.top;
        if (vw > 0 && vh > 0 && vw * vh <= 12000000LL) {
            if (AllocSurface(g_virtualRect)) {
                memset(g_bits, 0, (size_t)g_cw * g_ch * 4);
                g_surfaceRecreated = false;
                g_shown = false;
            }
        }
    }
    g_crispReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_trackThread = CreateThread(nullptr, 0, TrackThread, inst, 0, nullptr);
    if (g_crispReadyEvent) {
        WaitForSingleObject(g_crispReadyEvent, 2000);
        CloseHandle(g_crispReadyEvent);
        g_crispReadyEvent = nullptr;
    }
    if (!g_trackThread || !g_crisp || !g_headHwnd) {
        Wh_Log(L"Could not create crisp/head window");
        DestroyMonitorOverlays();
        if (g_memDc) DeleteDC(g_memDc);
        g_memDc = nullptr;
        UnregisterClassW(headClass, inst);
        UnregisterClassW(crispClass, inst);
        UnregisterClassW(overlayClass, inst);
        if (g_readyEvent) SetEvent(g_readyEvent);
        return 0;
    }
    PoolStart();
    {
        POINT cp = {0, 0};
        GetCursorPos(&cp);
        HMONITOR hm = MonitorFromPoint(cp, MONITOR_DEFAULTTONEAREST);
        ApplyMonitorTick(hm, false);
    }
    g_overlayReady.store(true, std::memory_order_release);
    if (g_readyEvent) SetEvent(g_readyEvent);

    bool timerHigh = false;
    while (!g_stop.load(std::memory_order_acquire)) {
        PumpMessages();
        if (g_stop.load(std::memory_order_acquire)) break;
        ServiceRestoreHandoff();
        ServiceReleaseCover();
        // Keep the latest presented frame promoted whenever the dragged window
        // is visible, including stationary pauses between wiggles, so the next
        // motion/blur transition never starts from an outdated snapshot.
        if (g_activeSession && g_activeHwnd && g_sprite && !g_realHidden && !g_fadingOut &&
            !g_trailAging && !g_releaseDefocus && !g_restoreHoldActive && !g_inResize &&
            !g_crossActive) {
            if (g_hideWanted) {
                TryInstallLatestWgcFrame(g_activeHwnd, true, true);
                WgcPumpStopAndWait(8.0);
            } else {
                WgcPumpEnsureTarget(g_activeHwnd, g_spriteW, g_spriteH);
                TryInstallLatestWgcFrame(g_activeHwnd, true, false);
            }
        }

        LONGLONG now = Now();
        bool leftDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        if (g_releaseDefocus &&
            ((g_headBlendCrisp && g_headDisplayedR <= HIDE_HEAD_CRISP_PX) || !g_activeSession)) {
            FinishReleaseDefocus(now);
        }
        if (!leftDown && g_realHidden && g_activeSession && !g_inResize && !g_releaseDefocus) {
            BeginReleaseDefocus();
        }
        bool buttons = leftDown || ((GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0);
        GUITHREADINFO gti = {};
        gti.cbSize = sizeof(gti);
        bool inMove = false;
        HWND moveHwnd = nullptr;
        if (GetGUIThreadInfo(0, &gti) && (gti.flags & GUI_INMOVESIZE) && gti.hwndMoveSize) {
            inMove = true;
            moveHwnd = gti.hwndMoveSize;
        }
        if (inMove) {
            HandleMoveLoop(moveHwnd, now);
            if (g_restoreHoldActive && g_activeSession && !g_realHidden &&
                g_restoreHoldHwnd && g_restoreHoldHwnd == moveHwnd && g_sprite) {
                RECT curHr;
                if (GetWindowRect(moveHwnd, &curHr) &&
                    (curHr.left != g_restoreHoldWr.left || curHr.top != g_restoreHoldWr.top ||
                     curHr.right != g_restoreHoldWr.right || curHr.bottom != g_restoreHoldWr.bottom)) {
                    // Motion resumed during the restore handoff hold: switch to
                    // a fresh crisp cover and return to normal trail/hide
                    // rendering immediately instead of letting the old
                    // handoff mask suppress the first frames of the new motion.
#ifdef WAT_DIAG
                    DIAG("restore_hold_motion_resume,t=%.3f,old=%d,%d,%d,%d,new=%d,%d,%d,%d", QpcMs(),
                         g_restoreHoldWr.left, g_restoreHoldWr.top, g_restoreHoldWr.right, g_restoreHoldWr.bottom,
                         curHr.left, curHr.top, curHr.right, curHr.bottom);
#endif
                    ClearRestoreHoldFields();
                    RestoreWindowTransitions(moveHwnd);
                    RefreshReleaseCover(moveHwnd);
                }
            }
            {
                // Hard restore only for conditions where the real window must
                // come back immediately (session gone, DPI resize, invalid
                // target). Normal slow/stop/release/setting changes let the
                // head radius ease to crisp before the crisp handoff.
                bool hardRestore = (!g_activeSession || g_inResize ||
                                    g_realHiddenHwnd != g_activeHwnd || !IsWindow(g_realHiddenHwnd));
                bool crispReady = !g_hideWanted &&
                                  (g_headBlendCrisp || g_headDisplayedR <= HIDE_HEAD_CRISP_PX);
                if (g_realHidden && (hardRestore || crispReady)) {
                    bool simple = hardRestore && (g_inResize || !g_activeSession);
#ifdef WAT_DIAG
                    DIAG("real_restore_trigger,active=%d,hide=%d,resize=%d,setting=%d,left=%d,hwndEq=%d,iswin=%d,crisp=%d,hard=%d,t=%.3f",
                         g_activeSession ? 1 : 0, g_hideWanted ? 1 : 0, g_inResize ? 1 : 0,
                         g_hideWhenFast.load(std::memory_order_relaxed), leftDown ? 1 : 0,
                         g_realHiddenHwnd == g_activeHwnd ? 1 : 0,
                         IsWindow(g_realHiddenHwnd) ? 1 : 0, crispReady ? 1 : 0, hardRestore ? 1 : 0, QpcMs());
#endif
                    RestoreRealWindowVisibility(simple);
                }
            }
        } else if (g_activeSession) {
            if (g_realHidden && !g_releaseDefocus) {
                // Move loop ended while the real window is still hidden
                // (e.g. cancelled drag): show it and ease the head to crisp.
                BeginReleaseDefocus();
            } else if (!g_fadingOut && !g_releaseDefocus) {
                BeginFadeOut(now);
            }
            g_lastCaptureFail = 0;
        } else if (g_pendingHwnd) {
            EndSession();
            g_lastCaptureFail = 0;
        } else {
            UpdatePrecapture(now);
            if (!g_preValid && !g_preHwnd && !g_pendingHwnd &&
                QpcMs() - g_tickMeasuredAtMs > 5000.0) {
                POINT cp = {0, 0};
                if (GetCursorPos(&cp)) {
                    HMONITOR hm = MonitorFromPoint(cp, MONITOR_DEFAULTTONEAREST);
                    ApplyMonitorTick(hm, false);
                }
            }
        }
        // Independent session watchdog: a hidden real window must never stay
        // hidden once the session or target window is gone. Release and live
        // setting changes are handled smoothly through the head defocus.
        if (g_realHidden &&
            (!g_activeSession || g_realHiddenHwnd != g_activeHwnd || !IsWindow(g_realHiddenHwnd))) {
            RestoreRealWindowVisibility(true);
        }

        // Live capture and crisp updates are serviced inside
        // PaceWaitBeforeRender's compositor pacing slack so they overlap the
        // wait instead of adding to the critical path between trail presents.

        if (g_activeSession) {
            LONGLONG rn = Now();
            bool needsRender = NeedsRender(rn);
            if (needsRender) {
                bool force = g_shown && g_hideWanted != g_lastHideMode;
                if (force || g_lastFrame == 0 || rn - g_lastFrame >= g_gap) {
                    g_headBlendFramePrepared = false;
                    PaceWaitBeforeRender();
                    // Prepare the directional blur before reading the live
                    // window position, so a blur rebuild on a direction change
                    // never sits between the position sample and the present
                    // (which made the visible hidden replacement lag behind
                    // the real window during rapid reversals).
                    bool blurPrepared = false;
                    if (g_activeSession && !g_fadingOut && !g_trailAging && !g_inResize) {
                        UpdateTrailBlur();
                        blurPrepared = true;
                    }
                    if (g_activeHwnd && g_sprite != nullptr) {
                        RECT wr;
                        if (GetWindowRect(g_activeHwnd, &wr)) {
                            g_curX = wr.left + g_spriteOffX;
                            g_curY = wr.top + g_spriteOffY;
                        }
                    }
                    rn = Now();
                    g_lastPresented = false;
                    g_framePaceWaitMs = 0;
                    double activeRenderStart = QpcMs();
                    unsigned verBefore = g_headShareVer.load(std::memory_order_acquire);
                    g_renderStartMs = activeRenderStart;
                    RenderFrame(rn, false, false, blurPrepared);
                    if (!g_lastPresented) {
                        // Head-only frame (hidden replacement with the trail
                        // tail inside the head bitmap): wait briefly for
                        // TrackThread's ULW and pace the next frame from its
                        // actual completion time, mirroring Present() pacing.
                        double qnow = QpcMs();
                        double composeMs = qnow - activeRenderStart;
                        if (composeMs < 0.05) composeMs = 0.05;
                        if (composeMs > 100.0) composeMs = 100.0;
                        unsigned wantVer = g_headShareVer.load(std::memory_order_acquire);
                        bool newContent = wantVer != verBefore;
                        if (newContent) {
                            double wa0 = QpcMs();
                            while (g_headAppliedVer.load(std::memory_order_acquire) < wantVer &&
                                   QpcMs() - wa0 < 2.5) {
                                Sleep(0);
                            }
                        }
                        double qend = QpcMs();
                        double ulwDurMs = (double)g_headUlwDurUs.load(std::memory_order_relaxed) / 1000.0;
                        if (ulwDurMs < 0.05) ulwDurMs = 0.05;
                        if (ulwDurMs > 50.0) ulwDurMs = 50.0;
                        bool applied = g_headAppliedVer.load(std::memory_order_acquire) >= wantVer;
                        double anchor = qend + ulwDurMs;
                        if (newContent && applied) {
                            double endMs = (double)g_headUlwEndUs.load(std::memory_order_acquire) / 1000.0;
                            if (endMs >= activeRenderStart - 1.0 && endMs <= qend + 2.0) anchor = endMs;
                        }
                        g_renderStartMs = 0;
                        g_paceAnchor = anchor;
                        if (g_paceFrameIdx == 0) g_paceFrameIdx = 1;
                        else g_paceFrameIdx++;
                        double cap = g_tickPeriodMs * 0.8;
                        double upd = ulwDurMs;
                        if (cap > 0.2 && upd > cap) upd = cap;
                        g_updateDurEstMs = g_updateDurEstMs <= 0 ? upd : (g_updateDurEstMs * 0.75 + upd * 0.25);
                        g_renderComputeEma = g_renderComputeEma <= 0 ? composeMs
                                                                     : (g_renderComputeEma * 0.75 + composeMs * 0.25);
                        double totalWork = composeMs + ulwDurMs;
                        if (totalWork > 100.0) totalWork = 100.0;
                        g_paceWorkMs = g_paceWorkMs <= 0 ? totalWork : (g_paceWorkMs * 0.75 + totalWork * 0.25);
                        double T = g_tickPeriodMs;
                        if (T > 0.2) {
                            int req = (int)ceil((g_paceWorkMs + 0.7 + 0.08 * T) / T);
                            if (req < 1) req = 1;
                            if (req > 8) req = 8;
                            if (req > g_paceTicks) {
                                g_paceLowCount = 0;
                                if (++g_paceHighCount >= 2) { g_paceTicks++; g_paceHighCount = 0; }
                            } else if (req < g_paceTicks) {
                                g_paceHighCount = 0;
                                if (++g_paceLowCount >= 8) { g_paceTicks--; g_paceLowCount = 0; }
                            } else {
                                g_paceHighCount = g_paceLowCount = 0;
                            }
                        }
                        g_lastPresented = true;
                    }
                    g_lastFrame = rn;
                    if (!g_fadingOut && !g_trailAging) {
                        double work = QpcMs() - activeRenderStart;
                        double period = g_activeGapMs;
                        if (period < work + 1.0) period = work + 1.0;
                        g_activeNextRenderMs = activeRenderStart + period;
                    }
                }
            } else if (g_crispShown.load(std::memory_order_acquire)) {
                HideCrisp();
            }
        }

        bool busy = g_activeSession || g_pendingHwnd || inMove || buttons;
        if (busy && !timerHigh) {
            timeBeginPeriod(1);
            timerHigh = true;
        } else if (!busy && timerHigh) {
            timeEndPeriod(1);
            timerHigh = false;
        }
        DWORD timeout = (g_activeSession || g_pendingHwnd || inMove) ? 3 : (buttons ? 4 : 8);
        if (g_activeSession) {
            bool needsRender = NeedsRender(Now());
            if (needsRender) {
                if (g_lastPresented) {
                    timeout = 0;
                } else if (timeout > 1) {
                    timeout = 1;
                }
            }
        }
        DWORD r = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, timeout, QS_ALLINPUT);
        if (r == WAIT_OBJECT_0) break;
    }

    if (timerHigh) timeEndPeriod(1);
    EndSession();
    PoolStop();
    if (g_trackThread) {
        WaitForSingleObject(g_trackThread, 3000);
        CloseHandle(g_trackThread);
        g_trackThread = nullptr;
    }
    HideOverlay();
    DestroyMonitorOverlays();
    ReleaseSurface();
    free(g_smooth);
    g_smooth = nullptr;
    g_smoothCap = 0;
    if (g_memDc) {
        DeleteDC(g_memDc);
        g_memDc = nullptr;
    }
    UnregisterClassW(overlayClass, inst);
    UnregisterClassW(crispClass, inst);
    UnregisterClassW(headClass, inst);
    return 0;
}

static DWORD WINAPI StartThread(void*) {
    g_stop.store(false, std::memory_order_relaxed);
    g_overlayReady.store(false, std::memory_order_relaxed);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_readyEvent) return 0;
    g_thread = CreateThread(nullptr, 0, RenderThread, nullptr, 0, nullptr);
    if (!g_thread) return 0;
    WaitForSingleObject(g_readyEvent, 5000);
    g_started = g_overlayReady.load(std::memory_order_acquire);
    return 0;
}

static wchar_t LowerAsciiW(wchar_t c) {
    return (c >= L'A' && c <= L'Z') ? (wchar_t)(c + (L'a' - L'A')) : c;
}

static bool EqualsNoCaseW(const wchar_t* a, const wchar_t* b) {
    if (!a || !b) return false;
    while (*a && *b) {
        if (LowerAsciiW(*a) != LowerAsciiW(*b)) return false;
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static bool ContainsNoCaseW(const wchar_t* text, const wchar_t* needle) {
    if (!text || !needle || !*needle) return false;
    for (const wchar_t* p = text; *p; p++) {
        const wchar_t* a = p;
        const wchar_t* b = needle;
        while (*a && *b && LowerAsciiW(*a) == LowerAsciiW(*b)) {
            a++;
            b++;
        }
        if (!*b) return true;
    }
    return false;
}

static bool IsExplorerExeProcess() {
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return false;
    const wchar_t* name = path;
    for (const wchar_t* p = path; *p; p++) {
        if (*p == L'\\' || *p == L'/') name = p + 1;
    }
    return EqualsNoCaseW(name, L"explorer.exe");
}

static bool ClaimMainShellInstance() {
    // Non-Explorer test harnesses (used for diagnostics/validation) must keep
    // working without shell ownership checks.
    if (!IsExplorerExeProcess()) return true;

    // Extra explorer.exe processes launched as COM factories for folder
    // windows must never create their own overlay or hide/restore windows.
    const wchar_t* cmd = GetCommandLineW();
    if (ContainsNoCaseW(cmd, L"/factory") || ContainsNoCaseW(cmd, L"-embedding")) {
        Wh_Log(L"Skipping Explorer COM factory process");
        return false;
    }

    // If the shell window already exists and belongs to another Explorer
    // process, this is a secondary Explorer process.
    HWND shell = GetShellWindow();
    if (!shell) shell = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (shell) {
        DWORD pid = 0;
        GetWindowThreadProcessId(shell, &pid);
        if (pid && pid != GetCurrentProcessId()) {
            Wh_Log(L"Skipping secondary Explorer process (shell pid %lu)", pid);
            return false;
        }
    }

    // Handles startup ordering: only the first eligible Explorer instance
    // claims the overlay for this session.
    HANDLE mutex = CreateMutexW(nullptr, TRUE, L"Local\\WindowAfterimageTrailShellInstance");
    if (mutex) {
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            CloseHandle(mutex);
            Wh_Log(L"Skipping duplicate Explorer mod instance");
            return false;
        }
        g_instanceMutex = mutex;
    }
    return true;
}

BOOL Wh_ModInit() {
    if (!ClaimMainShellInstance()) return FALSE;
    LoadSettings();
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_start);
    g_wgcInitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wgcFrameEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_wgcInitState.store(1, std::memory_order_release);
    g_wgcInitThread = CreateThread(nullptr, 0, WgcInitThreadProc, nullptr, 0, nullptr);
    if (!g_wgcInitThread) {
        g_wgcInitState.store(3, std::memory_order_release);
        if (g_wgcInitEvent) SetEvent(g_wgcInitEvent);
    }
    WgcPumpStartThread();
    DWORD tid = 0;
    HANDLE h = CreateThread(nullptr, 0, StartThread, nullptr, 0, &tid);
    if (h) {
        WaitForSingleObject(h, 5000);
        CloseHandle(h);
    }
    if (!g_started) Wh_Log(L"Overlay not ready");
    Wh_Log(L"Init");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    g_stop.store(true, std::memory_order_release);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    WgcShutdown();
#ifdef WAT_DIAG
    DiagClose();
#endif
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_waitTimer) {
        CloseHandle(g_waitTimer);
        g_waitTimer = nullptr;
    }
    if (g_instanceMutex) {
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
    }
    Wh_Log(L"Uninit");
}



