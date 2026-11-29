// ==WindhawkMod==
// @id              sticky-monitor-borders
// @name            Sticky Monitor Borders
// @description     Adds customizable cursor resistance and transition animations at monitor borders
// @version         1.0.0
// @author          Kozzzigod
// @github          https://github.com/Kozzzigod
// @include         explorer.exe
// @compilerOptions -luser32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Sticky Monitor Borders

Adds a customizable barrier ("stickiness") between multiple monitors so the mouse cursor does not accidentally drift onto an adjacent display.

## Mod authorship

If this pull request introduces a new mod, please complete the section below.

This mod was created by:

- - [ ] The submitter, without AI assistance
- - [ ] The submitter, with AI assistance
- - [ ] Claude
- - [ ] ChatGPT
- - [ ] Gemini
- - [ ] Another AI (please specify): 
- - [ ] Other (please specify): 

## Features
* **Adjustable resistance:** Set how many pixels you need to push against a monitor edge before crossing over.
* **Hard lock mode:** Completely block crossing between displays unless a bypass key (`Ctrl`, `Shift`, or `Alt`) is held.
* **Smart bypasses:** Optionally allow free crossing while dragging with the left mouse button, or apply resistance only when leaving the primary monitor.
* **17 transition animations + edge resistance glow:** Includes **Tear**, **Snapping Thread**, **Bubbles**, **Crackle**, **Material Ripple**, **Material You Sparkle**, **Fluent Reveal**, **Liquid Droplet**, **Dot Matrix**, **Elastic Membrane**, **Chromatic Prism**, **Sonar Ping**, **Glitch Slice**, **Ember Sparks**, **Wave**, **Portal**, and **Light Trail**.

## Notes
* Because the mod hooks mouse movement from `explorer.exe`, Windows UIPI prevents blocking cursor movement while an elevated (administrator) window has focus.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- resistance: 500
  $name: Resistance (pixels)
  $description: Distance in pixels to push past the monitor edge before crossing (recommended 300-800; 0 disables resistance).
- hardLock: false
  $name: Hard lock (require bypass key)
  $description: Completely blocks crossing between monitors unless the bypass key is held down.
- resetTimeout: 300
  $name: Reset timeout (ms)
  $description: Pause duration in milliseconds at the edge before accumulated push distance resets.
- bypassKey: ctrl
  $name: Bypass key
  $description: Hold this key to cross monitor borders freely without resistance.
  $options:
  - none: Disabled
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
- bypassWhileMouseDown: false
  $name: Bypass while dragging (LMB)
  $description: Disables border resistance while holding the left mouse button to drag windows or items.
- onlyFromPrimary: false
  $name: Primary monitor only
  $description: Apply resistance only when leaving the primary monitor; returning to it is instant.
- enableAnimations: true
  $name: Enable border and transition animations
  $description: Show edge resistance glow and transition animation when crossing between monitors.
- animationStyle: tear
  $name: Transition animation style
  $description: Visual effect played at the crossing point between monitors.
  $options:
  - tear: Tear (rift and shards)
  - thread: Snapping thread (elastic string)
  - bubbles: Bubbles (floating and popping)
  - crackle: Crackle (electric fractures)
  - material_ripple: Material Ripple (Material UI)
  - material_sparkle: Material You Sparkle (Android M3)
  - fluent_reveal: Fluent Reveal (Windows 11)
  - liquid_drop: Liquid Droplet (Dynamic Island)
  - dot_matrix: Dot Matrix (LED grid)
  - elastic_membrane: Elastic Membrane (spring physics)
  - prism_split: Chromatic Prism (RGB dispersion)
  - sonar_ping: Sonar Ping (HUD radar)
  - glitch_slice: Glitch Slice (scanline shift)
  - ember_sparks: Ember Sparks (particle burst)
  - wave: Wave (pulse ring)
  - portal: Portal (light slit)
  - slide: Light trail (comet)
- animationDuration: 360
  $name: Transition animation duration (ms)
  $description: Duration of the border-break effect in milliseconds (100-1200).
- animationColor: "#38BDF8"
  $name: Animation color (HEX)
  $description: "Glow color in #RRGGBB format (for example #38BDF8, #A855F7, #22C55E, #EF4444)."
- animationOpacity: 85
  $name: Animation opacity (%)
  $description: Overall opacity of the visual effects from 10 to 100.
*/
// ==/WindhawkModSettings==

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>

#ifndef LLMHF_INJECTED
#define LLMHF_INJECTED 0x00000001
#endif
#ifndef LLMHF_LOWER_IL_INJECTED
#define LLMHF_LOWER_IL_INJECTED 0x00000002
#endif

static constexpr int CANVAS_SIZE = 200;
static constexpr float HALF_CANVAS = 100.0f;
static constexpr float PI_F = 3.14159265f;
static constexpr UINT WM_APP_WAKE_ANIM = WM_APP + 1;
static constexpr UINT_PTR ANIM_TIMER_ID = 1;
static constexpr wchar_t OVERLAY_CLASS_NAME[] = L"WindhawkStickyBordersOverlay";

enum EdgeSide : int {
    EDGE_NONE = 0,
    EDGE_LEFT = 1,
    EDGE_RIGHT = 2,
    EDGE_TOP = 3,
    EDGE_BOTTOM = 4
};

enum AnimStyle : int {
    STYLE_TEAR = 0,
    STYLE_THREAD = 1,
    STYLE_BUBBLES = 2,
    STYLE_CRACKLE = 3,
    STYLE_MATERIAL_RIPPLE = 4,
    STYLE_MATERIAL_SPARKLE = 5,
    STYLE_FLUENT_REVEAL = 6,
    STYLE_LIQUID_DROP = 7,
    STYLE_DOT_MATRIX = 8,
    STYLE_ELASTIC_MEMBRANE = 9,
    STYLE_PRISM_SPLIT = 10,
    STYLE_SONAR_PING = 11,
    STYLE_GLITCH_SLICE = 12,
    STYLE_EMBER_SPARKS = 13,
    STYLE_WAVE = 14,
    STYLE_PORTAL = 15,
    STYLE_SLIDE = 16
};

// Settings
static std::atomic<int> g_resistancePx{500};
static std::atomic<bool> g_hardLock{false};
static std::atomic<int> g_resetTimeoutMs{300};
static std::atomic<int> g_bypassVk{VK_CONTROL};
static std::atomic<bool> g_bypassWhileMouseDown{false};
static std::atomic<bool> g_onlyFromPrimary{false};
static std::atomic<bool> g_enableAnimations{true};
static std::atomic<int> g_animStyle{STYLE_TEAR};
static std::atomic<int> g_animDurationMs{360};
static std::atomic<uint32_t> g_animColorRGB{0x38BDF8};
static std::atomic<int> g_animOpacityPct{85};

// Thread and hook handles
static HANDLE g_instanceMutex = nullptr;
static HANDLE g_hookThread = nullptr;
static DWORD g_hookThreadId = 0;
static HANDLE g_hookReadyEvent = nullptr;
static BOOL g_hookInstalled = FALSE;
static HHOOK g_mouseHook = nullptr;

static HANDLE g_animThread = nullptr;
static DWORD g_animThreadId = 0;
static HANDLE g_animReadyEvent = nullptr;
static std::atomic<HWND> g_animHwnd{nullptr};

// Current monitor state (hook thread only)
static HMONITOR g_currentMonitor = nullptr;
static RECT g_currentRect = {0, 0, 0, 0};
static bool g_currentIsPrimary = false;
static ULONGLONG g_lastMonitorRefreshTime = 0;

static HMONITOR g_pendingTargetMonitor = nullptr;
static long long g_accumulatedPush = 0;
static ULONGLONG g_lastPushTime = 0;

struct AnimSharedState {
    bool pushActive = false;
    int pushX = 0;
    int pushY = 0;
    int pushEdge = EDGE_NONE;
    float pushProgress = 0.0f;
    bool pushHardLock = false;
    ULONGLONG lastPushTick = 0;

    bool burstActive = false;
    int burstX = 0;
    int burstY = 0;
    int burstEdge = EDGE_NONE;
    ULONGLONG burstStartTick = 0;
};

static SRWLOCK g_animLock = SRWLOCK_INIT;
static AnimSharedState g_animState;

static inline float ClampF(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

static inline float SmoothStep(float edge0, float edge1, float x) {
    float t = ClampF((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static inline uint32_t HashU32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

static inline float HashFloat01(uint32_t x) {
    return static_cast<float>(HashU32(x) & 0xFFFFu) / 65535.0f;
}

static inline float DistToSegmentSq(float px, float py, float ax, float ay, float bx, float by) {
    float vx = bx - ax;
    float vy = by - ay;
    float wx = px - ax;
    float wy = py - ay;
    float lenSq = vx * vx + vy * vy;
    float t = (lenSq > 0.0001f) ? ClampF((wx * vx + wy * vy) / lenSq, 0.0f, 1.0f) : 0.0f;
    float dx = px - (ax + t * vx);
    float dy = py - (ay + t * vy);
    return dx * dx + dy * dy;
}

static inline uint32_t PremultiplyBGRA(float r, float g, float b, float a) {
    a = ClampF(a, 0.0f, 1.0f);
    if (a < 0.002f) {
        return 0;
    }
    r = ClampF(r, 0.0f, 1.0f);
    g = ClampF(g, 0.0f, 1.0f);
    b = ClampF(b, 0.0f, 1.0f);

    uint32_t ua = static_cast<uint32_t>(a * 255.0f + 0.5f);
    uint32_t ur = static_cast<uint32_t>(r * ua + 0.5f);
    uint32_t ug = static_cast<uint32_t>(g * ua + 0.5f);
    uint32_t ub = static_cast<uint32_t>(b * ua + 0.5f);
    return (ua << 24) | (ur << 16) | (ug << 8) | ub;
}

static void EnablePerMonitorDpiV2() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        using SetThreadDpiAwarenessContextFn = void*(WINAPI*)(void*);
        auto pSetThreadDpiAwarenessContext =
            reinterpret_cast<SetThreadDpiAwarenessContextFn>(
                GetProcAddress(user32, "SetThreadDpiAwarenessContext"));
        if (pSetThreadDpiAwarenessContext) {
            pSetThreadDpiAwarenessContext(reinterpret_cast<void*>(static_cast<INT_PTR>(-4)));
        }
    }
}

static HMODULE GetSelfModule() {
    HMODULE hSelfMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetSelfModule),
        &hSelfMod);
    if (!hSelfMod) {
        hSelfMod = GetModuleHandleW(nullptr);
    }
    return hSelfMod;
}

static uint32_t ParseHexColor(PCWSTR str) {
    if (!str) {
        return 0x38BDF8;
    }
    while (*str == L' ' || *str == L'\t' || *str == L'#') {
        ++str;
    }
    if (wcslen(str) < 6) {
        return 0x38BDF8;
    }

    auto hexDigit = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'a' && c <= L'f') return 10 + (c - L'a');
        if (c >= L'A' && c <= L'F') return 10 + (c - L'A');
        return -1;
    };

    uint32_t result = 0;
    for (int i = 0; i < 6; ++i) {
        int d = hexDigit(str[i]);
        if (d < 0) {
            return 0x38BDF8;
        }
        result = (result << 4) | static_cast<uint32_t>(d);
    }
    return result;
}

static void LoadSettings() {
    int resistance = Wh_GetIntSetting(L"resistance");
    if (resistance < 0) resistance = 0;
    g_resistancePx.store(resistance, std::memory_order_relaxed);

    g_hardLock.store(Wh_GetIntSetting(L"hardLock") != 0, std::memory_order_relaxed);

    int timeout = Wh_GetIntSetting(L"resetTimeout");
    if (timeout < 0) timeout = 0;
    g_resetTimeoutMs.store(timeout, std::memory_order_relaxed);

    PCWSTR bypassKey = Wh_GetStringSetting(L"bypassKey");
    int vk = 0;
    if (bypassKey) {
        if (wcscmp(bypassKey, L"ctrl") == 0) vk = VK_CONTROL;
        else if (wcscmp(bypassKey, L"shift") == 0) vk = VK_SHIFT;
        else if (wcscmp(bypassKey, L"alt") == 0) vk = VK_MENU;
        Wh_FreeStringSetting(bypassKey);
    }
    g_bypassVk.store(vk, std::memory_order_relaxed);

    g_bypassWhileMouseDown.store(
        Wh_GetIntSetting(L"bypassWhileMouseDown") != 0,
        std::memory_order_relaxed);

    g_onlyFromPrimary.store(
        Wh_GetIntSetting(L"onlyFromPrimary") != 0,
        std::memory_order_relaxed);

    g_enableAnimations.store(
        Wh_GetIntSetting(L"enableAnimations") != 0,
        std::memory_order_relaxed);

    PCWSTR styleStr = Wh_GetStringSetting(L"animationStyle");
    int style = STYLE_TEAR;
    if (styleStr) {
        if (wcscmp(styleStr, L"thread") == 0) style = STYLE_THREAD;
        else if (wcscmp(styleStr, L"bubbles") == 0) style = STYLE_BUBBLES;
        else if (wcscmp(styleStr, L"crackle") == 0) style = STYLE_CRACKLE;
        else if (wcscmp(styleStr, L"material_ripple") == 0) style = STYLE_MATERIAL_RIPPLE;
        else if (wcscmp(styleStr, L"material_sparkle") == 0) style = STYLE_MATERIAL_SPARKLE;
        else if (wcscmp(styleStr, L"fluent_reveal") == 0) style = STYLE_FLUENT_REVEAL;
        else if (wcscmp(styleStr, L"liquid_drop") == 0) style = STYLE_LIQUID_DROP;
        else if (wcscmp(styleStr, L"dot_matrix") == 0) style = STYLE_DOT_MATRIX;
        else if (wcscmp(styleStr, L"elastic_membrane") == 0) style = STYLE_ELASTIC_MEMBRANE;
        else if (wcscmp(styleStr, L"prism_split") == 0) style = STYLE_PRISM_SPLIT;
        else if (wcscmp(styleStr, L"sonar_ping") == 0) style = STYLE_SONAR_PING;
        else if (wcscmp(styleStr, L"glitch_slice") == 0) style = STYLE_GLITCH_SLICE;
        else if (wcscmp(styleStr, L"ember_sparks") == 0) style = STYLE_EMBER_SPARKS;
        else if (wcscmp(styleStr, L"wave") == 0) style = STYLE_WAVE;
        else if (wcscmp(styleStr, L"portal") == 0) style = STYLE_PORTAL;
        else if (wcscmp(styleStr, L"slide") == 0) style = STYLE_SLIDE;
        else style = STYLE_TEAR;
        Wh_FreeStringSetting(styleStr);
    }
    g_animStyle.store(style, std::memory_order_relaxed);

    int duration = Wh_GetIntSetting(L"animationDuration");
    if (duration < 100) duration = 100;
    if (duration > 1200) duration = 1200;
    g_animDurationMs.store(duration, std::memory_order_relaxed);

    PCWSTR colorStr = Wh_GetStringSetting(L"animationColor");
    g_animColorRGB.store(ParseHexColor(colorStr), std::memory_order_relaxed);
    if (colorStr) {
        Wh_FreeStringSetting(colorStr);
    }

    int opacity = Wh_GetIntSetting(L"animationOpacity");
    if (opacity < 10) opacity = 10;
    if (opacity > 100) opacity = 100;
    g_animOpacityPct.store(opacity, std::memory_order_relaxed);
}

static void WakeOverlay() {
    HWND hwnd = g_animHwnd.load(std::memory_order_acquire);
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_WAKE_ANIM, 0, 0);
    }
}

static void NotifyAnimPush(int borderX, int borderY, int edge, float progress, bool hardLock, ULONGLONG now) {
    if (!g_enableAnimations.load(std::memory_order_relaxed)) {
        return;
    }
    AcquireSRWLockExclusive(&g_animLock);
    g_animState.pushActive = true;
    g_animState.pushX = borderX;
    g_animState.pushY = borderY;
    g_animState.pushEdge = edge;
    g_animState.pushProgress = progress;
    g_animState.pushHardLock = hardLock;
    g_animState.lastPushTick = now;
    ReleaseSRWLockExclusive(&g_animLock);
    WakeOverlay();
}

static void NotifyAnimClearPush() {
    AcquireSRWLockExclusive(&g_animLock);
    bool wasActive = g_animState.pushActive;
    g_animState.pushActive = false;
    ReleaseSRWLockExclusive(&g_animLock);
    if (wasActive) {
        WakeOverlay();
    }
}

static void NotifyAnimBurst(int borderX, int borderY, int edge, ULONGLONG now) {
    if (!g_enableAnimations.load(std::memory_order_relaxed)) {
        return;
    }
    AcquireSRWLockExclusive(&g_animLock);
    g_animState.pushActive = false;
    g_animState.burstActive = true;
    g_animState.burstX = borderX;
    g_animState.burstY = borderY;
    g_animState.burstEdge = edge;
    g_animState.burstStartTick = now;
    ReleaseSRWLockExclusive(&g_animLock);
    WakeOverlay();
}

// ============================================================================
// Overlay thread and animation rendering (60 FPS)
// ============================================================================

struct OverlayRuntime {
    HDC memDC = nullptr;
    HBITMAP hBitmap = nullptr;
    HBITMAP hOldBitmap = nullptr;
    uint32_t* pixels = nullptr;
    bool timerRunning = false;
    bool isVisible = false;

    float smoothPushAlpha = 0.0f;
    float smoothProgress = 0.0f;
    int lastPushX = 0;
    int lastPushY = 0;
    int lastPushEdge = EDGE_NONE;
    bool lastPushHardLock = false;
};

struct TearShard {
    float u, v, dirU, dirV, size;
};

struct BubbleItem {
    float u, v, r, alpha;
    bool popping;
    float popT;
};

struct CrackleSeg {
    float au, av, bu, bv;
    float minU, maxU, minV, maxV;
    float width;
    float brightness;
};

struct EmberSpark {
    float au, av, bu, bv;
    float minU, maxU, minV, maxV;
    float alpha;
};

struct GlitchBand {
    bool active;
    float centerU;
    float halfW;
    float shiftRGB;
    float alpha;
};

static OverlayRuntime g_overlay;

static void RenderOverlayFrame(HWND hwnd) {
    if (!g_overlay.pixels || !g_overlay.memDC) {
        return;
    }

    if (!g_enableAnimations.load(std::memory_order_relaxed)) {
        if (g_overlay.isVisible) {
            ShowWindow(hwnd, SW_HIDE);
            g_overlay.isVisible = false;
        }
        if (g_overlay.timerRunning) {
            KillTimer(hwnd, ANIM_TIMER_ID);
            g_overlay.timerRunning = false;
        }
        g_overlay.smoothPushAlpha = 0.0f;
        return;
    }

    ULONGLONG now = GetTickCount64();
    int durationMs = g_animDurationMs.load(std::memory_order_relaxed);
    int resetTimeoutMs = g_resetTimeoutMs.load(std::memory_order_relaxed);
    if (resetTimeoutMs < 150) resetTimeoutMs = 150;

    AnimSharedState snap;
    AcquireSRWLockExclusive(&g_animLock);
    if (g_animState.pushActive && (now - g_animState.lastPushTick > static_cast<ULONGLONG>(resetTimeoutMs))) {
        g_animState.pushActive = false;
    }
    if (g_animState.burstActive && (now - g_animState.burstStartTick >= static_cast<ULONGLONG>(durationMs))) {
        g_animState.burstActive = false;
    }
    snap = g_animState;
    ReleaseSRWLockExclusive(&g_animLock);

    if (snap.pushActive) {
        g_overlay.lastPushX = snap.pushX;
        g_overlay.lastPushY = snap.pushY;
        g_overlay.lastPushEdge = snap.pushEdge;
        g_overlay.lastPushHardLock = snap.pushHardLock;
        g_overlay.smoothPushAlpha = ClampF(g_overlay.smoothPushAlpha + 0.24f, 0.0f, 1.0f);
        g_overlay.smoothProgress += (snap.pushProgress - g_overlay.smoothProgress) * 0.35f;
    } else {
        g_overlay.smoothPushAlpha = ClampF(g_overlay.smoothPushAlpha - 0.14f, 0.0f, 1.0f);
    }

    bool drawPush = (g_overlay.smoothPushAlpha > 0.01f) && (g_overlay.lastPushEdge != EDGE_NONE);
    bool drawBurst = snap.burstActive && (snap.burstEdge != EDGE_NONE);

    if (!drawPush && !drawBurst) {
        if (g_overlay.isVisible) {
            ShowWindow(hwnd, SW_HIDE);
            g_overlay.isVisible = false;
        }
        if (g_overlay.timerRunning) {
            KillTimer(hwnd, ANIM_TIMER_ID);
            g_overlay.timerRunning = false;
        }
        return;
    }

    int centerX = drawBurst ? snap.burstX : g_overlay.lastPushX;
    int centerY = drawBurst ? snap.burstY : g_overlay.lastPushY;
    int edge = drawBurst ? snap.burstEdge : g_overlay.lastPushEdge;

    float burstT = 0.0f;
    if (drawBurst) {
        burstT = ClampF(
            static_cast<float>(now - snap.burstStartTick) / static_cast<float>(durationMs),
            0.0f, 1.0f);
    }

    uint32_t rgb = g_animColorRGB.load(std::memory_order_relaxed);
    float baseR = static_cast<float>((rgb >> 16) & 0xFF) / 255.0f;
    float baseG = static_cast<float>((rgb >> 8) & 0xFF) / 255.0f;
    float baseB = static_cast<float>(rgb & 0xFF) / 255.0f;
    float opacityScale = static_cast<float>(g_animOpacityPct.load(std::memory_order_relaxed)) / 100.0f;
    int style = g_animStyle.load(std::memory_order_relaxed);

    float nowSec = static_cast<float>(now % 60000) * 0.001f;
    float pushLevel = g_overlay.lastPushHardLock
        ? (0.58f + 0.22f * std::sin(nowSec * 9.0f))
        : ClampF(g_overlay.smoothProgress, 0.08f, 1.0f);
    float pushHalfLen = 22.0f + 62.0f * pushLevel;

    float invT = 1.0f - burstT;
    float ease = 1.0f - invT * invT * invT;
    float ease4 = 1.0f - invT * invT * invT * invT;
    float fade = invT * invT;
    uint32_t burstSeed = static_cast<uint32_t>(snap.burstStartTick ^ (snap.burstStartTick >> 17));

    // Per-frame precomputation for complex animations
    TearShard shards[8];
    float tearHalfLen = 0.0f, tearEnvOpen = 0.0f, tearRetract = 0.0f;

    BubbleItem bubbles[10];
    int bubbleCount = 0;

    CrackleSeg crackles[12];
    int crackleCount = 0;

    EmberSpark embers[14];
    int emberCount = 0;

    GlitchBand glitchBands[40];

    float threadGap = 0.0f, threadAmp = 0.0f, threadPhase = 0.0f;
    float liquidR1Sq = 0.0f, liquidR2Sq = 0.0f, liquidR3Sq = 0.0f;
    float liquidU2 = 0.0f, liquidU3 = 0.0f, liquidFade = 0.0f;
    float elasticAmp = 0.0f;
    float sonarR1 = 0.0f, sonarR2 = 0.0f, sonarFade2 = 0.0f;
    uint32_t sparkleStep = static_cast<uint32_t>(burstT * 10.0f);

    if (drawBurst) {
        if (style == STYLE_TEAR) {
            static constexpr float kAngles[8] = {-1.02f, -0.66f, -0.34f, -0.09f, 0.13f, 0.40f, 0.72f, 1.08f};
            static constexpr float kSpeeds[8] = {58.0f, 76.0f, 88.0f, 94.0f, 90.0f, 82.0f, 70.0f, 54.0f};
            static constexpr float kSizes[8] = {3.2f, 4.0f, 4.8f, 3.6f, 4.6f, 3.8f, 4.2f, 3.0f};
            static constexpr float kStartV[8] = {-16.0f, -10.0f, -4.0f, -1.0f, 2.0f, 6.0f, 11.0f, 17.0f};
            float shardScale = 1.0f - 0.55f * burstT;
            for (int i = 0; i < 8; ++i) {
                float c = std::cos(kAngles[i]);
                float s = std::sin(kAngles[i]);
                float dist = kSpeeds[i] * ease;
                shards[i] = {c * dist, kStartV[i] + s * dist, c, s, kSizes[i] * shardScale};
            }
            tearHalfLen = 16.0f + 72.0f * ease;
            tearEnvOpen = std::sin(std::pow(burstT, 0.62f) * PI_F);
            tearRetract = 8.0f + 54.0f * ease;
        } else if (style == STYLE_THREAD) {
            float snapT = ClampF((burstT - 0.06f) / 0.94f, 0.0f, 1.0f);
            float snapEase = 1.0f - (1.0f - snapT) * (1.0f - snapT) * (1.0f - snapT);
            threadGap = (burstT < 0.06f) ? 0.0f : (3.0f + 50.0f * snapEase);
            threadAmp = (burstT < 0.06f)
                ? (16.0f * (burstT / 0.06f))
                : (22.0f * std::exp(-3.6f * snapT));
            threadPhase = snapT * 24.0f;
        } else if (style == STYLE_BUBBLES) {
            bubbleCount = 10;
            for (int i = 0; i < bubbleCount; ++i) {
                uint32_t s = burstSeed + static_cast<uint32_t>(i) * 97u;
                float angle = (HashFloat01(s + 1) - 0.5f) * 2.1f;
                float speed = 34.0f + 56.0f * HashFloat01(s + 2);
                float maxR = 6.5f + 11.5f * HashFloat01(s + 3);
                float popAt = 0.52f + 0.44f * HashFloat01(s + 4);
                float startV = (HashFloat01(s + 5) - 0.5f) * 32.0f;
                float wobble = std::sin(burstT * 10.0f + HashFloat01(s + 6) * 6.28f) * 4.5f * burstT;

                float dist = speed * ease;
                float uPos = 2.0f + std::cos(angle) * dist;
                float vPos = startV + std::sin(angle) * dist + wobble;

                if (burstT < popAt) {
                    float grow = SmoothStep(0.0f, 0.18f, burstT);
                    bubbles[i] = {uPos, vPos, maxR * (0.45f + 0.55f * grow), 1.0f, false, 0.0f};
                } else {
                    float pt = ClampF((burstT - popAt) / 0.22f, 0.0f, 1.0f);
                    float a = (pt < 1.0f) ? (1.0f - pt) * (1.0f - pt) : 0.0f;
                    bubbles[i] = {uPos, vPos, maxR * (1.0f + 0.55f * pt), a, true, pt};
                }
            }
        } else if (style == STYLE_CRACKLE) {
            float flicker = 0.72f + 0.28f * std::sin(burstT * 68.0f);
            float growth = ClampF(burstT / 0.28f, 0.0f, 1.0f);
            auto addSeg = [&](float au, float av, float bu, float bv, float w, float br, float segOrder) {
                if (crackleCount >= 12) return;
                float localG = ClampF((growth - segOrder) / 0.35f, 0.0f, 1.0f);
                if (localG <= 0.01f) return;
                float eu = au + (bu - au) * localG;
                float ev = av + (bv - av) * localG;
                float pad = w * 3.5f + 8.0f;
                crackles[crackleCount++] = {
                    au, av, eu, ev,
                    ((au < eu) ? au : eu) - pad, ((au > eu) ? au : eu) + pad,
                    ((av < ev) ? av : ev) - pad, ((av > ev) ? av : ev) + pad,
                    w, br * fade * flicker
                };
            };

            // Generate 3 jagged main fracture rays + branches
            static constexpr float kBaseAng[3] = {-0.75f, 0.04f, 0.78f};
            for (int r = 0; r < 3; ++r) {
                uint32_t s = burstSeed + static_cast<uint32_t>(r) * 131u;
                float curU = 0.0f;
                float curV = (r - 1) * 4.0f;
                float ang = kBaseAng[r] + (HashFloat01(s + 1) - 0.5f) * 0.35f;
                for (int step = 0; step < 3; ++step) {
                    float len = 22.0f + 12.0f * HashFloat01(s + step * 7u + 2u);
                    float nextU = curU + std::cos(ang) * len;
                    float nextV = curV + std::sin(ang) * len;
                    addSeg(curU, curV, nextU, nextV, 2.3f - step * 0.45f, 1.0f - step * 0.14f, step * 0.20f);
                    if (step == 1) {
                        float bAng = ang + ((HashFloat01(s + 50u) > 0.5f) ? 0.62f : -0.62f);
                        float bLen = 18.0f + 12.0f * HashFloat01(s + 51u);
                        addSeg(nextU, nextV,
                               nextU + std::cos(bAng) * bLen,
                               nextV + std::sin(bAng) * bLen,
                               1.5f, 0.82f, 0.38f);
                    }
                    curU = nextU;
                    curV = nextV;
                    ang += (HashFloat01(s + step * 11u + 5u) - 0.5f) * 0.95f;
                }
            }
        } else if (style == STYLE_LIQUID_DROP) {
            float r1 = 21.0f * (1.0f - 0.76f * ease);
            float r2 = 17.5f * std::pow(ClampF(std::sin(burstT * PI_F), 0.0f, 1.0f), 0.34f);
            float r3 = 8.5f * (1.0f - SmoothStep(0.32f, 0.82f, burstT));
            liquidR1Sq = r1 * r1;
            liquidR2Sq = r2 * r2;
            liquidR3Sq = r3 * r3;
            liquidU2 = 4.0f + 64.0f * ease;
            liquidU3 = 1.0f + 30.0f * ease;
            liquidFade = 1.0f - SmoothStep(0.76f, 1.0f, burstT);
        } else if (style == STYLE_ELASTIC_MEMBRANE) {
            elasticAmp = 38.0f * std::exp(-4.5f * burstT) * std::sin(burstT * 18.5f + 0.35f);
        } else if (style == STYLE_SONAR_PING) {
            sonarR1 = 6.0f + 78.0f * ease;
            float t2 = ClampF((burstT - 0.16f) / 0.84f, 0.0f, 1.0f);
            float ease2 = 1.0f - (1.0f - t2) * (1.0f - t2) * (1.0f - t2);
            sonarR2 = (t2 > 0.0f) ? (4.0f + 56.0f * ease2) : -1.0f;
            sonarFade2 = (1.0f - t2) * (1.0f - t2);
        } else if (style == STYLE_GLITCH_SLICE) {
            uint32_t gStep = static_cast<uint32_t>(burstT * 8.0f);
            for (int b = 0; b < 40; ++b) {
                float bv = (static_cast<float>(b) - 19.5f) * 5.0f;
                float envV = 1.0f - SmoothStep(18.0f, 82.0f, std::fabs(bv));
                uint32_t hs = burstSeed ^ (static_cast<uint32_t>(b) * 2654435761u) ^ (gStep * 97531u);
                float h0 = HashFloat01(hs + 1);
                if (envV > 0.05f && h0 > 0.44f) {
                    float h1 = HashFloat01(hs + 2);
                    float h2 = HashFloat01(hs + 3);
                    glitchBands[b] = {
                        true,
                        -6.0f + 40.0f * ease + (h1 - 0.5f) * 44.0f,
                        7.0f + 26.0f * h2 * (0.4f + 0.6f * invT),
                        3.0f + 4.5f * invT,
                        (0.45f + 0.55f * h0) * envV * fade
                    };
                } else {
                    glitchBands[b] = {false, 0.0f, 0.0f, 0.0f, 0.0f};
                }
            }
        } else if (style == STYLE_EMBER_SPARKS) {
            emberCount = 14;
            for (int i = 0; i < emberCount; ++i) {
                uint32_t s = burstSeed + static_cast<uint32_t>(i) * 173u;
                float ang = (HashFloat01(s + 1) - 0.5f) * 2.15f;
                float spd = 48.0f + 54.0f * HashFloat01(s + 2);
                float startV = (HashFloat01(s + 3) - 0.5f) * 24.0f;
                float curveV = (HashFloat01(s + 4) - 0.5f) * 22.0f;
                float tPrev = ClampF(burstT - 0.085f, 0.0f, 1.0f);
                float easePrev = 1.0f - (1.0f - tPrev) * (1.0f - tPrev) * (1.0f - tPrev);

                float bu = std::cos(ang) * spd * ease;
                float bv = startV + std::sin(ang) * spd * ease + curveV * burstT * burstT;
                float au = std::cos(ang) * spd * easePrev;
                float av = startV + std::sin(ang) * spd * easePrev + curveV * tPrev * tPrev;
                float pad = 7.0f;
                embers[i] = {
                    au, av, bu, bv,
                    ((au < bu) ? au : bu) - pad, ((au > bu) ? au : bu) + pad,
                    ((av < bv) ? av : bv) - pad, ((av > bv) ? av : bv) + pad,
                    fade * (0.65f + 0.35f * HashFloat01(s + 5))
                };
            }
        }
    }

    for (int py = 0; py < CANVAS_SIZE; ++py) {
        float dy = static_cast<float>(py) + 0.5f - HALF_CANVAS;
        uint32_t* row = g_overlay.pixels + py * CANVAS_SIZE;

        for (int px = 0; px < CANVAS_SIZE; ++px) {
            float dx = static_cast<float>(px) + 0.5f - HALF_CANVAS;

            float u = 0.0f;
            float v = 0.0f;
            switch (edge) {
                case EDGE_RIGHT:  u = dx;  v = dy; break;
                case EDGE_LEFT:   u = -dx; v = dy; break;
                case EDGE_BOTTOM: u = dy;  v = dx; break;
                case EDGE_TOP:    u = -dy; v = dx; break;
                default: break;
            }

            float alpha = 0.0f;
            float whiteMix = 0.0f;
            bool customRGB = false;
            float cR = baseR, cG = baseG, cB = baseB;

            // 1. Resistance glow along the current monitor edge
            if (drawPush && !drawBurst && u <= 12.0f && u >= -52.0f && std::fabs(v) <= pushHalfLen + 20.0f) {
                float distU = (u <= 0.0f) ? (-u) : (u * 3.8f);
                float absV = std::fabs(v);
                float vFade = 1.0f - SmoothStep(pushHalfLen * 0.50f, pushHalfLen + 14.0f, absV);
                float glow = std::exp(-distU / (7.0f + 14.0f * pushLevel)) * vFade * (0.42f + 0.58f * pushLevel);
                float core = std::exp(-(distU * distU) / 5.5f) *
                             (1.0f - SmoothStep(pushHalfLen * 0.68f, pushHalfLen + 3.0f, absV));
                alpha = ClampF((glow * 0.72f + core * 0.95f) * g_overlay.smoothPushAlpha, 0.0f, 1.0f);
                whiteMix = ClampF(core * 0.65f * g_overlay.smoothPushAlpha, 0.0f, 1.0f);
            }

            // 2. Border breakthrough transition effect
            if (drawBurst) {
                float bAlpha = 0.0f;
                float bWhite = 0.0f;

                switch (style) {
                    case STYLE_TEAR: {
                        float absV = std::fabs(v);
                        float tornLips = 0.0f;
                        if (absV < tearHalfLen && std::fabs(u) < 34.0f) {
                            float normV = v / tearHalfLen;
                            float profile = std::sqrt(1.0f - normV * normV);
                            float jag = 4.2f * std::sin(v * 0.23f) + 2.2f * std::sin(v * 0.57f + 1.2f);
                            float gapW = (2.0f + 15.0f * tearEnvOpen) * profile;
                            float distFromRift = std::fabs(u - jag * profile);
                            float edgeDist = std::fabs(distFromRift - gapW);
                            tornLips = std::exp(-(edgeDist * edgeDist) / 6.5f) * profile * fade;
                        }
                        float snapEnds = 0.0f;
                        if (std::fabs(u) < 16.0f && absV >= tearRetract - 5.0f && absV <= tearRetract + 36.0f) {
                            float endFade = SmoothStep(tearRetract - 5.0f, tearRetract + 4.0f, absV) *
                                            (1.0f - SmoothStep(tearRetract + 10.0f, tearRetract + 36.0f, absV));
                            snapEnds = std::exp(-(u * u) / 14.0f) * endFade * fade;
                        }
                        float shardGlow = 0.0f;
                        for (int i = 0; i < 8; ++i) {
                            float su = u - shards[i].u;
                            float sv = v - shards[i].v;
                            float bound = shards[i].size * 3.2f;
                            if (std::fabs(su) < bound && std::fabs(sv) < bound) {
                                float proj = su * shards[i].dirU + sv * shards[i].dirV;
                                float perp = -su * shards[i].dirV + sv * shards[i].dirU;
                                float sz = shards[i].size;
                                float d2 = (proj * proj) / (sz * sz * 3.6f) + (perp * perp) / (sz * sz * 0.55f);
                                float sVal = std::exp(-d2) * fade;
                                if (sVal > shardGlow) shardGlow = sVal;
                            }
                        }
                        float flash = (burstT < 0.35f)
                            ? std::exp(-(u * u * 0.05f + v * v * 0.012f)) * (1.0f - burstT / 0.35f)
                            : 0.0f;
                        bAlpha = ClampF(tornLips * 0.95f + snapEnds * 0.92f + shardGlow * 0.98f + flash * 0.90f, 0.0f, 1.0f);
                        bWhite = ClampF(flash * 0.85f + shardGlow * 0.75f + tornLips * 0.45f, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_THREAD: {
                        float absV = std::fabs(v);
                        float stringGlow = 0.0f;
                        float tipGlow = 0.0f;
                        if (std::fabs(u) < 40.0f && absV >= threadGap - 5.0f && absV <= 92.0f) {
                            float along = absV - threadGap;
                            float lenMask = SmoothStep(-2.0f, 2.0f, along) * (1.0f - SmoothStep(72.0f, 92.0f, absV));
                            float uCurve = 0.0f;
                            if (burstT < 0.06f) {
                                float bell = 1.0f - SmoothStep(0.0f, 70.0f, absV);
                                uCurve = threadAmp * bell * bell;
                            } else {
                                float whip = std::exp(-ClampF(along, 0.0f, 90.0f) / 28.0f);
                                float wave = std::cos(ClampF(along, 0.0f, 90.0f) * 0.14f - threadPhase);
                                uCurve = threadAmp * whip * wave;
                            }
                            float du = std::fabs(u - uCurve);
                            float core = std::exp(-(du * du) / 2.2f);
                            float halo = std::exp(-du / 5.5f) * 0.42f;
                            stringGlow = (core + halo) * lenMask * fade;

                            if (burstT >= 0.06f) {
                                float tipU = threadAmp * std::cos(-threadPhase);
                                float dTip2 = (u - tipU) * (u - tipU) + along * along;
                                tipGlow = std::exp(-dTip2 / 14.0f) * fade;
                            }
                        }
                        float snapSpark = (burstT < 0.28f)
                            ? std::exp(-((u - 8.0f) * (u - 8.0f) + v * v) / 48.0f) * (1.0f - burstT / 0.28f)
                            : 0.0f;
                        bAlpha = ClampF(stringGlow * 0.96f + tipGlow * 0.90f + snapSpark * 0.95f, 0.0f, 1.0f);
                        bWhite = ClampF(stringGlow * 0.55f + tipGlow * 0.85f + snapSpark * 0.90f, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_BUBBLES: {
                        for (int i = 0; i < bubbleCount; ++i) {
                            const auto& b = bubbles[i];
                            if (b.alpha < 0.01f) continue;
                            float bu = u - b.u;
                            float bv = v - b.v;
                            float bound = b.r + 4.5f;
                            if (std::fabs(bu) < bound && std::fabs(bv) < bound) {
                                float d = std::sqrt(bu * bu + bv * bv);
                                float val = 0.0f;
                                float wv = 0.0f;
                                if (!b.popping) {
                                    float fill = (1.0f - SmoothStep(b.r - 1.2f, b.r + 0.6f, d)) * 0.22f;
                                    float rim = std::exp(-((d - b.r) * (d - b.r)) / 2.4f) * 0.92f;
                                    float su = bu + b.r * 0.34f;
                                    float sv = bv + b.r * 0.34f;
                                    float spec = std::exp(-(su * su + sv * sv) / (b.r * b.r * 0.14f + 1.0f)) * 0.85f;
                                    val = (fill + rim + spec * 0.6f) * b.alpha * (0.35f + 0.65f * invT);
                                    wv = (rim * 0.45f + spec * 0.95f) * b.alpha;
                                } else {
                                    float ring = std::exp(-((d - b.r) * (d - b.r)) / 2.2f);
                                    float ang = std::atan2(bv, bu);
                                    float dashed = 0.45f + 0.55f * std::sin(ang * 6.0f);
                                    val = ring * dashed * b.alpha * 0.95f;
                                    wv = ring * b.alpha * 0.75f;
                                }
                                if (val > bAlpha) bAlpha = val;
                                if (wv > bWhite) bWhite = wv;
                            }
                        }
                        break;
                    }

                    case STYLE_CRACKLE: {
                        float minVal = 0.0f;
                        float coreVal = 0.0f;
                        for (int i = 0; i < crackleCount; ++i) {
                            const auto& s = crackles[i];
                            if (u >= s.minU && u <= s.maxU && v >= s.minV && v <= s.maxV) {
                                float d2 = DistToSegmentSq(u, v, s.au, s.av, s.bu, s.bv);
                                float c = std::exp(-d2 / (s.width * s.width * 0.55f)) * s.brightness;
                                float h = std::exp(-std::sqrt(d2) / (s.width * 2.8f)) * s.brightness * 0.55f;
                                if (c + h > minVal) minVal = c + h;
                                if (c > coreVal) coreVal = c;
                            }
                        }
                        float impact = (burstT < 0.25f)
                            ? std::exp(-(u * u + v * v) / 60.0f) * (1.0f - burstT / 0.25f)
                            : 0.0f;
                        bAlpha = ClampF(minVal + impact * 0.9f, 0.0f, 1.0f);
                        bWhite = ClampF(coreVal * 0.90f + impact * 0.95f, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_MATERIAL_RIPPLE: {
                        float cu = u - 4.0f;
                        float dist = std::sqrt(cu * cu + v * v);
                        float rad = 10.0f + 78.0f * ease4;
                        float inside = 1.0f - SmoothStep(rad - 2.2f, rad + 1.4f, dist);
                        float edgeWeight = 0.42f + 0.58f * SmoothStep(0.0f, rad, dist);
                        float rim = std::exp(-((dist - rad) * (dist - rad)) / 4.5f) * 0.45f;
                        float enterFade = SmoothStep(0.0f, 0.10f, burstT);
                        float exitFade = 1.0f - SmoothStep(0.32f, 1.0f, burstT);
                        bAlpha = ClampF((inside * edgeWeight * 0.52f + rim) * enterFade * exitFade, 0.0f, 1.0f);
                        bWhite = ClampF(rim * 0.55f * exitFade, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_MATERIAL_SPARKLE: {
                        float cu = u - 6.0f;
                        float dist = std::sqrt(cu * cu + v * v);
                        float rad = 12.0f + 78.0f * ease4;
                        float inside = 1.0f - SmoothStep(rad - 2.5f, rad + 1.8f, dist);
                        float band = std::exp(-((dist - rad * 0.82f) * (dist - rad * 0.82f)) / (24.0f * 24.0f));
                        float exitFade = 1.0f - SmoothStep(0.28f, 1.0f, burstT);
                        float baseWave = inside * (0.24f + 0.34f * band) * exitFade;

                        float spark = 0.0f;
                        if (inside > 0.05f) {
                            uint32_t gx = static_cast<uint32_t>((px / 3));
                            uint32_t gy = static_cast<uint32_t>((py / 3));
                            uint32_t cellHash = HashU32(gx * 73856093u ^ gy * 19349663u ^ (sparkleStep * 83492791u) ^ burstSeed);
                            float hf = static_cast<float>(cellHash & 0xFFFFu) / 65535.0f;
                            if (hf > 0.88f) {
                                spark = ((hf - 0.88f) / 0.12f) * (0.35f + 0.65f * band) * inside * exitFade;
                            }
                        }
                        bAlpha = ClampF(baseWave + spark * 0.82f, 0.0f, 1.0f);
                        bWhite = ClampF(spark * 0.95f, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_FLUENT_REVEAL: {
                        float halfLen = 18.0f + 74.0f * ease;
                        float absV = std::fabs(v);
                        float vMask = 1.0f - SmoothStep(halfLen * 0.35f, halfLen + 8.0f, absV);
                        float borderLine = std::exp(-(u * u) / 2.8f) * vMask;
                        float spotlight = (u >= -12.0f)
                            ? std::exp(-std::sqrt((u - 10.0f * ease) * (u - 10.0f * ease) + v * v) / (20.0f + 22.0f * ease)) *
                              SmoothStep(-12.0f, 4.0f, u) * 0.55f
                            : 0.0f;
                        float env = SmoothStep(0.0f, 0.12f, burstT) * fade;
                        bAlpha = ClampF((borderLine * 0.95f + spotlight) * env, 0.0f, 1.0f);
                        bWhite = ClampF(borderLine * 0.72f * env, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_LIQUID_DROP: {
                        float d1 = (u + 6.0f) * (u + 6.0f) + v * v + 1.0f;
                        float d2 = (u - liquidU2) * (u - liquidU2) + v * v + 1.0f;
                        float d3 = (u - liquidU3) * (u - liquidU3) + v * v + 1.0f;
                        float field = liquidR1Sq / d1 + liquidR2Sq / d2 + liquidR3Sq / d3;
                        if (field > 0.55f) {
                            float body = SmoothStep(0.90f, 1.08f, field);
                            float rim = std::exp(-((field - 1.12f) * (field - 1.12f)) / 0.07f);
                            float sheen = SmoothStep(1.25f, 2.2f, field) * 0.25f;
                            bAlpha = ClampF((body * 0.45f + rim * 0.90f + sheen) * liquidFade, 0.0f, 1.0f);
                            bWhite = ClampF((rim * 0.78f + sheen) * liquidFade, 0.0f, 1.0f);
                        }
                        break;
                    }

                    case STYLE_DOT_MATRIX: {
                        float cellU = std::floor(u / 8.0f) * 8.0f + 4.0f;
                        float cellV = std::floor(v / 8.0f) * 8.0f + 4.0f;
                        float lu = u - cellU;
                        float lv = v - cellV;
                        float dotD = std::sqrt(lu * lu + lv * lv);
                        if (dotD < 3.4f) {
                            float dotMask = 1.0f - SmoothStep(1.9f, 3.1f, dotD);
                            float waveFront = -14.0f + 88.0f * ease - std::fabs(cellV) * 0.38f;
                            float du = cellU - waveFront;
                            float led = std::exp(-(du * du) / (17.0f * 17.0f)) *
                                        (1.0f - SmoothStep(46.0f, 84.0f, std::fabs(cellV))) *
                                        SmoothStep(-24.0f, -6.0f, cellU) * fade;
                            bAlpha = ClampF(dotMask * led * 0.98f, 0.0f, 1.0f);
                            bWhite = ClampF(led * 0.55f, 0.0f, 1.0f);
                        }
                        break;
                    }

                    case STYLE_ELASTIC_MEMBRANE: {
                        float absV = std::fabs(v);
                        if (absV < 82.0f && std::fabs(u) < 52.0f) {
                            float prof = 0.5f * (1.0f + std::cos((v / 82.0f) * PI_F));
                            float uCurve = elasticAmp * prof;
                            float du = std::fabs(u - uCurve);
                            float core = std::exp(-(du * du) / 4.2f);
                            float aura = std::exp(-du / 9.5f) * 0.42f;
                            float endFade = 1.0f - SmoothStep(58.0f, 82.0f, absV);
                            bAlpha = ClampF((core + aura) * endFade * fade, 0.0f, 1.0f);
                            bWhite = ClampF(core * 0.72f * endFade * fade, 0.0f, 1.0f);
                        }
                        break;
                    }

                    case STYLE_PRISM_SPLIT: {
                        float dirMask = 0.55f + 0.45f * SmoothStep(-14.0f, 12.0f, u);
                        auto sampleArc = [&](float offsetU, float rShift) {
                            float cu = u - (12.0f * ease + offsetU);
                            float dist = std::sqrt(cu * cu + v * v);
                            float r = 8.0f + 72.0f * ease + rShift;
                            float w = 7.5f * (1.0f - 0.45f * burstT);
                            float dr = dist - r;
                            return std::exp(-(dr * dr) / (w * w * 0.55f)) * dirMask * fade;
                        };
                        float rW = sampleArc(4.5f, 3.5f);
                        float gW = sampleArc(0.0f, 0.0f);
                        float bW = sampleArc(-4.5f, -3.5f);
                        float maxC = (rW > gW) ? ((rW > bW) ? rW : bW) : ((gW > bW) ? gW : bW);
                        if (maxC > 0.005f) {
                            customRGB = true;
                            cR = ClampF(rW / maxC, 0.0f, 1.0f);
                            cG = ClampF(gW / maxC, 0.0f, 1.0f);
                            cB = ClampF(bW / maxC, 0.0f, 1.0f);
                            bAlpha = ClampF(maxC, 0.0f, 1.0f);
                        }
                        break;
                    }

                    case STYLE_SONAR_PING: {
                        float dist = std::sqrt(u * u + v * v);
                        float ring1 = std::exp(-((dist - sonarR1) * (dist - sonarR1)) / 4.2f) * fade;
                        float ring2 = (sonarR2 > 0.0f)
                            ? std::exp(-((dist - sonarR2) * (dist - sonarR2)) / 3.4f) * sonarFade2 * 0.78f
                            : 0.0f;
                        float ticks = 0.0f;
                        if ((std::fabs(v) < 2.2f || std::fabs(u) < 2.2f) &&
                            dist >= sonarR1 + 2.0f && dist <= sonarR1 + 12.0f) {
                            float cross = (std::fabs(v) < std::fabs(u))
                                ? std::exp(-(v * v) / 1.8f)
                                : std::exp(-(u * u) / 1.8f);
                            ticks = cross * fade * 0.90f;
                        }
                        bAlpha = ClampF(ring1 + ring2 + ticks, 0.0f, 1.0f);
                        bWhite = ClampF((ring1 * 0.55f + ticks * 0.80f), 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_GLITCH_SLICE: {
                        int bIdx = static_cast<int>(std::floor((v + HALF_CANVAS) / 5.0f));
                        if (bIdx >= 0 && bIdx < 40 && glitchBands[bIdx].active) {
                            const auto& gb = glitchBands[bIdx];
                            float dR = std::fabs((u - gb.shiftRGB) - gb.centerU);
                            float dG = std::fabs(u - gb.centerU);
                            float dB = std::fabs((u + gb.shiftRGB) - gb.centerU);
                            float mR = (1.0f - SmoothStep(gb.halfW - 1.5f, gb.halfW + 1.0f, dR)) * gb.alpha;
                            float mG = (1.0f - SmoothStep(gb.halfW - 1.5f, gb.halfW + 1.0f, dG)) * gb.alpha;
                            float mB = (1.0f - SmoothStep(gb.halfW - 1.5f, gb.halfW + 1.0f, dB)) * gb.alpha;
                            float rCh = mR * (0.55f + 0.45f * baseR);
                            float gCh = mG * (0.45f + 0.55f * baseG);
                            float bCh = mB * (0.55f + 0.45f * baseB);
                            float maxC = (rCh > gCh) ? ((rCh > bCh) ? rCh : bCh) : ((gCh > bCh) ? gCh : bCh);
                            if (maxC > 0.005f) {
                                customRGB = true;
                                cR = ClampF(rCh / maxC, 0.0f, 1.0f);
                                cG = ClampF(gCh / maxC, 0.0f, 1.0f);
                                cB = ClampF(bCh / maxC, 0.0f, 1.0f);
                                bAlpha = ClampF(maxC, 0.0f, 1.0f);
                            }
                        }
                        break;
                    }

                    case STYLE_EMBER_SPARKS: {
                        float sparkMax = 0.0f;
                        float coreMax = 0.0f;
                        for (int i = 0; i < emberCount; ++i) {
                            const auto& e = embers[i];
                            if (u >= e.minU && u <= e.maxU && v >= e.minV && v <= e.maxV) {
                                float d2 = DistToSegmentSq(u, v, e.au, e.av, e.bu, e.bv);
                                float c = std::exp(-d2 / 2.2f) * e.alpha;
                                float g = std::exp(-d2 / 14.0f) * e.alpha * 0.58f;
                                if (c + g > sparkMax) sparkMax = c + g;
                                if (c > coreMax) coreMax = c;
                            }
                        }
                        float burstFlash = (burstT < 0.24f)
                            ? std::exp(-(u * u + v * v) / 42.0f) * (1.0f - burstT / 0.24f) * 0.75f
                            : 0.0f;
                        bAlpha = ClampF(sparkMax + burstFlash, 0.0f, 1.0f);
                        bWhite = ClampF(coreMax * 0.88f + burstFlash * 0.90f, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_WAVE: {
                        float cu = u - (10.0f * ease);
                        float dist = std::sqrt(cu * cu + v * v);
                        float ringR = 6.0f + 78.0f * ease;
                        float ringW = 11.0f * (1.0f - 0.55f * burstT);
                        float dr = std::fabs(dist - ringR);
                        float ring = std::exp(-(dr * dr) / (ringW * ringW * 0.45f)) * fade;
                        float dirBoost = 0.65f + 0.35f * SmoothStep(-18.0f, 16.0f, u);
                        float flash = (burstT < 0.45f)
                            ? std::exp(-(u * u * 0.07f + v * v * 0.004f)) * (1.0f - burstT / 0.45f)
                            : 0.0f;
                        bAlpha = ClampF(ring * dirBoost * 0.95f + flash * 0.90f, 0.0f, 1.0f);
                        bWhite = ClampF(flash * 0.80f + ring * 0.35f * fade, 0.0f, 1.0f);
                        break;
                    }

                    case STYLE_PORTAL: {
                        float env = std::sin(burstT * PI_F);
                        float halfLen = 14.0f + 74.0f * env;
                        float width = 2.5f + 16.0f * env;
                        float normV = v / halfLen;
                        float lensW = (std::fabs(normV) < 1.0f)
                            ? width * std::sqrt(1.0f - normV * normV)
                            : 0.0f;
                        float slit = (lensW > 0.15f)
                            ? std::exp(-(u * u) / (lensW * lensW * 0.48f))
                            : 0.0f;
                        float halo = std::exp(-(u * u) / (width * width * 2.2f)) *
                                     (1.0f - SmoothStep(halfLen * 0.50f, halfLen + 14.0f, std::fabs(v)));
                        bAlpha = ClampF((slit * 0.95f + halo * 0.55f) * env, 0.0f, 1.0f);
                        bWhite = ClampF(slit * 0.72f * env, 0.0f, 1.0f);
                        break;
                    }

                    default: { // STYLE_SLIDE
                        float headU = -18.0f + 88.0f * ease;
                        float relU = u - headU;
                        float alongU = (relU > 0.0f)
                            ? std::exp(-(relU * relU) / 45.0f)
                            : std::exp(relU / 26.0f);
                        float spreadV = 12.0f + ((relU < 0.0f) ? (-relU * 0.22f) : 0.0f);
                        float acrossV = std::exp(-(v * v) / (spreadV * spreadV * 0.65f));
                        float comet = alongU * acrossV * fade;
                        float core = std::exp(-(relU * relU + v * v) / 65.0f) * fade;
                        bAlpha = ClampF(comet * 0.92f + core * 0.70f, 0.0f, 1.0f);
                        bWhite = ClampF(core * 0.80f, 0.0f, 1.0f);
                        break;
                    }
                }

                alpha = ClampF(alpha + bAlpha, 0.0f, 1.0f);
                whiteMix = ClampF(whiteMix + bWhite, 0.0f, 1.0f);
            }

            alpha *= opacityScale;
            if (alpha < 0.004f) {
                row[px] = 0;
            } else if (customRGB) {
                row[px] = PremultiplyBGRA(cR, cG, cB, alpha);
            } else {
                float w = whiteMix * 0.72f;
                float r = baseR + (1.0f - baseR) * w;
                float g = baseG + (1.0f - baseG) * w;
                float b = baseB + (1.0f - baseB) * w;
                row[px] = PremultiplyBGRA(r, g, b, alpha);
            }
        }
    }

    POINT ptDst = {centerX - CANVAS_SIZE / 2, centerY - CANVAS_SIZE / 2};
    SIZE sizeWnd = {CANVAS_SIZE, CANVAS_SIZE};
    POINT ptSrc = {0, 0};
    BLENDFUNCTION blend = {};
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;

    if (!g_overlay.isVisible) {
        SetWindowPos(
            hwnd, HWND_TOPMOST, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_overlay.isVisible = true;
    }

    UpdateLayeredWindow(hwnd, nullptr, &ptDst, &sizeWnd, g_overlay.memDC, &ptSrc, 0, &blend, ULW_ALPHA);
}

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_APP_WAKE_ANIM:
            if (!g_overlay.timerRunning) {
                SetTimer(hwnd, ANIM_TIMER_ID, 16, nullptr);
                g_overlay.timerRunning = true;
            }
            RenderOverlayFrame(hwnd);
            return 0;
        case WM_TIMER:
            if (wParam == ANIM_TIMER_ID) {
                RenderOverlayFrame(hwnd);
            }
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

static DWORD WINAPI AnimThreadProc(LPVOID) {
    EnablePerMonitorDpiV2();

    HMODULE hInst = GetSelfModule();
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = OVERLAY_CLASS_NAME;

    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Sticky Monitor Borders: RegisterClassExW failed, error=%lu", GetLastError());
        if (g_animReadyEvent) SetEvent(g_animReadyEvent);
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        OVERLAY_CLASS_NAME,
        L"",
        WS_POPUP,
        0, 0, CANVAS_SIZE, CANVAS_SIZE,
        nullptr, nullptr, hInst, nullptr);

    if (!hwnd) {
        Wh_Log(L"Sticky Monitor Borders: CreateWindowExW failed, error=%lu", GetLastError());
        UnregisterClassW(OVERLAY_CLASS_NAME, hInst);
        if (g_animReadyEvent) SetEvent(g_animReadyEvent);
        return 1;
    }

    HDC screenDC = GetDC(nullptr);
    g_overlay.memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = CANVAS_SIZE;
    bmi.bmiHeader.biHeight = -CANVAS_SIZE;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    g_overlay.hBitmap = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (screenDC) {
        ReleaseDC(nullptr, screenDC);
    }

    if (g_overlay.memDC && g_overlay.hBitmap && bits) {
        g_overlay.hOldBitmap = static_cast<HBITMAP>(SelectObject(g_overlay.memDC, g_overlay.hBitmap));
        g_overlay.pixels = static_cast<uint32_t*>(bits);
    }

    g_animHwnd.store(hwnd, std::memory_order_release);
    if (g_animReadyEvent) {
        SetEvent(g_animReadyEvent);
    }

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_animHwnd.store(nullptr, std::memory_order_release);
    if (g_overlay.timerRunning) {
        KillTimer(hwnd, ANIM_TIMER_ID);
        g_overlay.timerRunning = false;
    }
    DestroyWindow(hwnd);
    UnregisterClassW(OVERLAY_CLASS_NAME, hInst);

    if (g_overlay.memDC) {
        if (g_overlay.hOldBitmap) {
            SelectObject(g_overlay.memDC, g_overlay.hOldBitmap);
            g_overlay.hOldBitmap = nullptr;
        }
        DeleteDC(g_overlay.memDC);
        g_overlay.memDC = nullptr;
    }
    if (g_overlay.hBitmap) {
        DeleteObject(g_overlay.hBitmap);
        g_overlay.hBitmap = nullptr;
    }
    g_overlay = OverlayRuntime{};
    return 0;
}

// ============================================================================
// Low-level mouse hook thread and border resistance logic
// ============================================================================

static void SyncCurrentMonitor(POINT pt) {
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!mon) {
        g_currentMonitor = nullptr;
        return;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(mon, &mi)) {
        g_currentMonitor = mon;
        g_currentRect = mi.rcMonitor;
        g_currentIsPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    } else {
        g_currentMonitor = nullptr;
    }
}

static void ResetPushState() {
    g_accumulatedPush = 0;
    g_pendingTargetMonitor = nullptr;
    NotifyAnimClearPush();
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION || wParam != WM_MOUSEMOVE) {
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    auto* info = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
    if (!info || (info->flags & (LLMHF_INJECTED | LLMHF_LOWER_IL_INJECTED))) {
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    bool hardLock = g_hardLock.load(std::memory_order_relaxed);
    int resistance = g_resistancePx.load(std::memory_order_relaxed);
    if (!hardLock && resistance <= 0) {
        g_currentMonitor = nullptr;
        ResetPushState();
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    POINT pt = info->pt;
    ULONGLONG now = GetTickCount64();

    if (!g_currentMonitor || (now - g_lastMonitorRefreshTime > 1000)) {
        if (!g_currentMonitor) {
            POINT curPt = pt;
            GetCursorPos(&curPt);
            SyncCurrentMonitor(curPt);
        } else {
            MONITORINFO mi = {};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(g_currentMonitor, &mi)) {
                g_currentRect = mi.rcMonitor;
                g_currentIsPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
            } else {
                SyncCurrentMonitor(pt);
            }
        }
        g_lastMonitorRefreshTime = now;
    }

    if (g_currentMonitor && PtInRect(&g_currentRect, pt)) {
        if (g_accumulatedPush != 0 || g_pendingTargetMonitor != nullptr) {
            ResetPushState();
        }
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    MONITORINFO curMi = {};
    curMi.cbSize = sizeof(curMi);
    if (!g_currentMonitor || !GetMonitorInfoW(g_currentMonitor, &curMi)) {
        SyncCurrentMonitor(pt);
        ResetPushState();
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }
    g_currentRect = curMi.rcMonitor;
    g_currentIsPrimary = (curMi.dwFlags & MONITORINFOF_PRIMARY) != 0;

    if (PtInRect(&g_currentRect, pt)) {
        ResetPushState();
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    POINT realCurPt = pt;
    if (GetCursorPos(&realCurPt) && !PtInRect(&g_currentRect, realCurPt)) {
        SyncCurrentMonitor(pt);
        ResetPushState();
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    HMONITOR targetMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONULL);
    if (!targetMonitor || targetMonitor == g_currentMonitor) {
        SyncCurrentMonitor(pt);
        ResetPushState();
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    POINT clamped = pt;
    if (clamped.x < g_currentRect.left) clamped.x = g_currentRect.left;
    else if (clamped.x >= g_currentRect.right) clamped.x = g_currentRect.right - 1;

    if (clamped.y < g_currentRect.top) clamped.y = g_currentRect.top;
    else if (clamped.y >= g_currentRect.bottom) clamped.y = g_currentRect.bottom - 1;

    long long overshootX = 0;
    if (pt.x < g_currentRect.left) {
        overshootX = static_cast<long long>(g_currentRect.left) - pt.x;
    } else if (pt.x >= g_currentRect.right) {
        overshootX = static_cast<long long>(pt.x) - (g_currentRect.right - 1);
    }

    long long overshootY = 0;
    if (pt.y < g_currentRect.top) {
        overshootY = static_cast<long long>(g_currentRect.top) - pt.y;
    } else if (pt.y >= g_currentRect.bottom) {
        overshootY = static_cast<long long>(pt.y) - (g_currentRect.bottom - 1);
    }

    int edge = EDGE_NONE;
    int borderX = clamped.x;
    int borderY = clamped.y;
    if (overshootX >= overshootY) {
        edge = (pt.x < g_currentRect.left) ? EDGE_LEFT : EDGE_RIGHT;
        borderX = (edge == EDGE_LEFT) ? g_currentRect.left : g_currentRect.right;
    } else {
        edge = (pt.y < g_currentRect.top) ? EDGE_TOP : EDGE_BOTTOM;
        borderY = (edge == EDGE_TOP) ? g_currentRect.top : g_currentRect.bottom;
    }

    bool bypass = false;
    int bypassVk = g_bypassVk.load(std::memory_order_relaxed);
    if (bypassVk != 0 && (GetAsyncKeyState(bypassVk) & 0x8000)) {
        bypass = true;
    }
    if (!bypass && g_bypassWhileMouseDown.load(std::memory_order_relaxed) &&
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
        bypass = true;
    }
    if (!bypass && g_onlyFromPrimary.load(std::memory_order_relaxed) && !g_currentIsPrimary) {
        bypass = true;
    }

    if (bypass) {
        NotifyAnimBurst(borderX, borderY, edge, now);
        SyncCurrentMonitor(pt);
        g_accumulatedPush = 0;
        g_pendingTargetMonitor = nullptr;
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    if (!hardLock) {
        long long push = (overshootX > overshootY) ? overshootX : overshootY;
        if (push < 1) push = 1;

        int resetTimeout = g_resetTimeoutMs.load(std::memory_order_relaxed);
        if (targetMonitor != g_pendingTargetMonitor ||
            (resetTimeout > 0 && (now - g_lastPushTime > static_cast<ULONGLONG>(resetTimeout)))) {
            g_accumulatedPush = 0;
        }

        g_pendingTargetMonitor = targetMonitor;
        g_lastPushTime = now;
        g_accumulatedPush += push;

        if (g_accumulatedPush >= static_cast<long long>(resistance)) {
            NotifyAnimBurst(borderX, borderY, edge, now);
            SyncCurrentMonitor(pt);
            g_accumulatedPush = 0;
            g_pendingTargetMonitor = nullptr;
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }

        float progress = ClampF(
            static_cast<float>(g_accumulatedPush) / static_cast<float>(resistance),
            0.0f, 1.0f);
        NotifyAnimPush(borderX, borderY, edge, progress, false, now);
    } else {
        g_pendingTargetMonitor = targetMonitor;
        g_lastPushTime = now;
        NotifyAnimPush(borderX, borderY, edge, 1.0f, true, now);
    }

    if (clamped.x != realCurPt.x || clamped.y != realCurPt.y) {
        SetCursorPos(clamped.x, clamped.y);
    }

    return 1;
}

static DWORD WINAPI HookThreadProc(LPVOID) {
    EnablePerMonitorDpiV2();

    MSG msg = {};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    HMODULE hSelfMod = GetSelfModule();
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, hSelfMod, 0);
    g_hookInstalled = (g_mouseHook != nullptr);

    if (g_hookInstalled) {
        Wh_Log(L"Sticky Monitor Borders: mouse hook installed (PID %lu)", GetCurrentProcessId());
    } else {
        Wh_Log(L"Sticky Monitor Borders: SetWindowsHookExW failed, error=%lu", GetLastError());
    }

    if (g_hookReadyEvent) {
        SetEvent(g_hookReadyEvent);
    }

    if (!g_mouseHook) {
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
    g_currentMonitor = nullptr;
    g_accumulatedPush = 0;
    g_pendingTargetMonitor = nullptr;
    Wh_Log(L"Sticky Monitor Borders: mouse hook removed");
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Sticky Monitor Borders: Wh_ModInit v1.0.0 (PID %lu)", GetCurrentProcessId());

    HWND hShell = GetShellWindow();
    if (hShell) {
        DWORD shellPid = 0;
        GetWindowThreadProcessId(hShell, &shellPid);
        if (shellPid != 0 && shellPid != GetCurrentProcessId()) {
            return FALSE;
        }
    }

    LoadSettings();

    AcquireSRWLockExclusive(&g_animLock);
    g_animState = AnimSharedState{};
    ReleaseSRWLockExclusive(&g_animLock);

    g_instanceMutex = CreateMutexW(nullptr, TRUE, L"Local\\Windhawk_StickyMonitorBorders_v1");
    if (!g_instanceMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_instanceMutex) {
            CloseHandle(g_instanceMutex);
            g_instanceMutex = nullptr;
        }
        return FALSE;
    }

    g_animReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_animReadyEvent) {
        g_animThread = CreateThread(nullptr, 0, AnimThreadProc, nullptr, 0, &g_animThreadId);
        if (g_animThread) {
            WaitForSingleObject(g_animReadyEvent, 3000);
        }
        CloseHandle(g_animReadyEvent);
        g_animReadyEvent = nullptr;
    }

    g_hookInstalled = FALSE;
    g_hookReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hookReadyEvent) {
        if (g_animThread) {
            PostThreadMessageW(g_animThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_animThread, 3000);
            CloseHandle(g_animThread);
            g_animThread = nullptr;
        }
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (!g_hookThread) {
        CloseHandle(g_hookReadyEvent);
        g_hookReadyEvent = nullptr;
        if (g_animThread) {
            PostThreadMessageW(g_animThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_animThread, 3000);
            CloseHandle(g_animThread);
            g_animThread = nullptr;
        }
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_hookReadyEvent, 3000);
    CloseHandle(g_hookReadyEvent);
    g_hookReadyEvent = nullptr;

    if (!g_hookInstalled) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;

        if (g_animThread) {
            PostThreadMessageW(g_animThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_animThread, 3000);
            CloseHandle(g_animThread);
            g_animThread = nullptr;
            g_animThreadId = 0;
        }

        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    if (g_hookThread) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, 3000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        g_hookThreadId = 0;
    }

    if (g_animThread) {
        PostThreadMessageW(g_animThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_animThread, 3000);
        CloseHandle(g_animThread);
        g_animThread = nullptr;
        g_animThreadId = 0;
    }

    if (g_instanceMutex) {
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    WakeOverlay();
    Wh_Log(L"Sticky Monitor Borders: settings reloaded (resistance=%d, hardLock=%d, style=%d)",
           g_resistancePx.load(std::memory_order_relaxed),
           g_hardLock.load(std::memory_order_relaxed) ? 1 : 0,
           g_animStyle.load(std::memory_order_relaxed));
}
