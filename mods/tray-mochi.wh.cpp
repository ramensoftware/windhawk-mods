// ==WindhawkMod==
// @id              tray-mochi
// @name            TrayMochi
// @description     A playful taskbar buddy with presets, hats, physics, app reactions, and sparkles.
// @version         1.0.0
// @author          _Kalan_
// @github          https://github.com/Kalan10000
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# TrayMochi v1

TrayMochi is a layered, DPI-aware Windows taskbar companion (running in its own `windhawk.exe` process) that peeks out from
alongside your taskbar, reacts to your cursor and keyboard, adapts to foreground apps and sites,
and can be dragged, dropped, and customized with palettes, accessories, and physics.

![Every interaction](https://i.imgur.com/9pqjYSg.gif)

## Visuals & Presets

![All presets](https://i.imgur.com/SLhpr9B.gif)

- **10 Named Presets**: *Lime Mochi*, *Matcha Sprout*, *Sakura Puff*, *Berry Bean*, *Honey Butter*,
  *Taro Boba*, *Cloud Ghost*, *Midnight Cat*, *Peach Soda*, and *Mint Choco*—each with its own
  body shading, ear/cheek tones, eye palette, blush level, and matching accessory colors.
- **Custom Hex Overrides**: Enable custom colors to supply your own hex values for body, hat/accessory,
  accent/trim, and eye color (`#RRGGBB` or `RRGGBB`).
- **Live Preset Showcase**: Keeps the buddy perched near the taskbar edge while cycling through all
  10 presets every ~3.5 seconds with a preview label.
- **DPI & Scale Support**: Automatically adapts to display DPI scaling and supports custom scale
  percentages from **75%** to **160%**.

## Hats & Accessories

![All hats](https://i.imgur.com/AsPdUsA.gif)

- **11 Accessory Styles** (plus *None*): *Sprout*, *Beanie*, *Wizard Hat*, *Crown*, *Beret*,
  *Top Hat*, *Cat Ears* (which swap in pointed ears and inner ear shading), *Halo*, *Propeller Cap*
  (with dynamic blade spin speed), *Party Hat*, and *Sakura Flower*.
- **Motion & Accent Reactions**: Hats and accessories sway with movement, bob with motion and music
  beats, and react with extra energy during triple-click actions.

## Physics, Lifecycles & Interactions
- **Peek & Retreat Lifecycle**: Cycles through dormant waiting, edge-gripping, emerging, optional
  low-peek glances, active perching, cursor-triggered alert/retreat, and full-screen awareness
  (automatically retreating when a full-screen window is active).
- **Stay Up vs. Cursor Panic**: *Stay Up* prevents timed auto-retreats during normal peeking while
  keeping cursor panic active independently whenever *Panic When Cursor Is Close* is enabled.
- **Drag & Throw**: Grab and drag the buddy around the screen. He hangs from the cursor like a pendulum
  while held, with a centrifugal kick from the swing. Let go while moving the cursor and he is thrown
  along the cursor's exact direction and speed, going up and down under gravity, turning upright on the
  way, and squishing once when he lands. A gentle release just drops him straight down. He stays behind
  the taskbar while dragged. After landing he stays calm for a second, even with
  *Panic When Cursor Is Close* on.
- **Cursor, Headpats & Input Reactions**: Eyes track the cursor, blink (including occasional double
  blinks), squint on clicks, get dizzy from rapid cursor swirling or click spam, and
  react to headpats, taskbar-edge hover peeks, mouse wheel scrolling, and keyboard typing/Enter hops.
- **Password Privacy** (off by default, turn on in settings): When a password field is focused, he looks away,
  closes his eyes, and covers them with his hands (palms facing him). Detection uses UI Automation,
  so classic Windows password boxes and password fields in Chrome, Edge and Firefox are covered.
  UI Automation is only loaded while this is on, and it is skipped while the focused app is not responding.
- **Idle Antics & Sleeping**: Idling leads into a drowsy state with floating `Z`s; moving the mouse,
  scrolling, or typing wakes the buddy up (with a welcome wave after longer idle periods), and
  occasional yawns can play during active idle time.

## App & Site Context Reactions
- **YouTube**: Displays play-button eyes when a YouTube window title is active.
- **Coding Editors & IDEs**: Displays `</>` code eyes with neutral brows (e.g., VS Code, Cursor,
  Notepad++, Vim/Neovim, JetBrains IDEs).
- **Dragging**: Hangs from the cursor like a pendulum and can flip over with circular motion. Its body
  wobbles like jelly, stretching and squishing with centrifugal force, and its hands always drop toward the
  ground. Released buddies turn upright on the way down.
- **Music Apps**: Displays music-note eyes with beat-synced bobbing, sway, and squash/stretch
  (e.g., Spotify, Apple Music, SoundCloud, Deezer, Tidal).
- **Streaming Services (Non-Fullscreen)**: Netflix, Crunchyroll, Disney+, Paramount+, Prime Video, Hulu,
  Apple TV, Peacock and HBO Max. Brings out a striped popcorn bucket and uses the left hand to reach
  for kernels, carry a piece toward the mouth, and munch.
- **Messaging Apps**: Discord, Slack, Telegram, WhatsApp, and messenger windows (native or in a browser
  tab) show letters A to Z in the eyes, one letter at a time.
- **Websites**: Other browser windows get occasional talking bursts with a bobbing head and flapping mouth.

## Notes & Limitations
- Runs in its own background process instead of inside Explorer, so a problem with it can't take the taskbar down.
- Expects the taskbar at the bottom of the primary monitor. Top or side taskbars and secondary monitors aren't supported yet.
- Click reactions respond to any click on the desktop, not only clicks on the buddy. Left and right follow your system button-swap setting.
- Scroll reactions are read through Raw Input, so the mod doesn't sit in the mouse input path.
- Follows display scale changes on the taskbar's monitor without a restart.
- App detection uses the focused window. Minimized windows and closed apps stop their reactions right away.

## How It Differs From Similar Mods
Taskbar Cat, Desktop Companions and Hourly Peek Buddy are related companions. TrayMochi is a single mochi with its
own peek-from-behind-the-taskbar cycle, cursor panic, drag and drop physics, hats and presets, and reactions to
specific apps (YouTube, code editors, music apps, streaming-service popcorn, messaging letters, website chatter,
and password privacy).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preset: lime_mochi
  $name: Buddy Preset
  $description: Choose which named buddy palette and matching accessory colors to use.
  $options:
    - lime_mochi: Lime Mochi (Default)
    - matcha_sprout: Matcha Sprout
    - sakura_puff: Sakura Puff
    - berry_bean: Berry Bean
    - honey_butter: Honey Butter
    - taro_boba: Taro Boba
    - cloud_ghost: Cloud Ghost
    - midnight_cat: Midnight Cat
    - peach_soda: Peach Soda
    - mint_choco: Mint Choco
- hat: none
  $name: Accessory / Hat
  $description: Select no accessory or one of the 11 hat styles.
  $options:
    - none: None (Default)
    - sprout: Sprout (Plant)
    - beanie: Beanie
    - wizard: Wizard Hat
    - crown: Crown
    - beret: Beret
    - top_hat: Top Hat
    - cat_ears: Cat Ears
    - halo: Halo
    - propeller: Propeller Cap
    - party_hat: Party Hat
    - sakura: Sakura Flower
- useCustomColors: false
  $name: Enable Custom Colors
  $description: Override the selected preset palette with custom hex values below.
- bodyColorHex: "#C4F072"
  $name: Custom Body Color (Hex)
  $description: Main body hex color, e.g. #C4F072 or FF88AA.
- hatColorHex: "#B3EB5C"
  $name: Custom Hat Color (Hex)
  $description: Hat or accessory hex color, e.g. #B3EB5C.
- accentColorHex: "#F8FFB2"
  $name: Custom Accent Color (Hex)
  $description: Trim, pom, sparkles, and highlights, e.g. #F8FFB2.
- eyeColorHex: "#18241C"
  $name: Custom Eye Color (Hex)
  $description: Iris and pupil hex color, e.g. #18241C.
- previewMode: false
  $name: Live Preset Showcase
  $description: Keeps the buddy above the taskbar and cycles all 10 presets every ~3.5s.
- scalePercent: 100
  $name: Buddy Scale (%)
  $description: Scale factor from 75 to 160 percent.
- peekFrequency: normal
  $name: Peek Frequency
  $description: How often the buddy pops out during normal use.
  $options:
    - shy: Shy (Longer breaks)
    - normal: Normal
    - clingy: Clingy (Pops out often)
- stayUp: false
  $name: Stay Up (No Auto-Retreat)
  $description: Prevents timed auto-retreats while still allowing cursor panic when enabled.
- panicOnCursor: true
  $name: Panic When Cursor Is Close
  $description: Retreats under the taskbar when the cursor approaches outside protected states.
- sparkles: true
  $name: Sparkle Particles
  $description: Spawns star particles on clicks, landings, headpats, typing, and idle intervals.
- idleAntics: true
  $name: Idle Antics
  $description: Enables occasional yawns and extra squash-and-stretch motion.
- specialActions: true
  $name: Hat and Preset Actions
  $description: Enables double-click love hops and triple-click hat or preset actions.
- passwordPrivacy: false
  $name: Password Privacy
  $description: Covers his eyes while a password field is focused. Off by default. In browsers and Electron apps this turns on their accessibility support, which uses some CPU and memory.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include <objbase.h>
#include <uiautomation.h>

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kBaseW = 156.0f;
constexpr float kBaseH = 136.0f;
// The window has a margin around the buddy, so swings, stretches, and hats are never clipped.
// The top margin is larger because drag swings and hats reach above the head.
constexpr float kPadX = 30.0f;
constexpr float kPadTop = 40.0f;
constexpr float kPadBottom = 30.0f;
constexpr float kWinBaseW = kBaseW + 2.0f * kPadX;
constexpr float kWinBaseH = kBaseH + kPadTop + kPadBottom;
constexpr float kCxBase = 78.0f;

constexpr float kYHidden = 186.0f;
constexpr float kYStealth = 112.0f;
constexpr float kYFull = 96.0f;

constexpr float kHandHidden = 148.0f;
constexpr float kHandGrip = 121.0f;

constexpr float kHandCarry = 118.0f;
constexpr float kYCarry = 92.0f;

constexpr int kParticleCount = 18;

constexpr wchar_t kClassName[] = L"TrayMochiLayerCls";
HANDLE g_stopEvent = nullptr;
HANDLE g_thread = nullptr;

// UI Automation client, created on the worker thread when Password Privacy is on. Used for password field detection.
static IUIAutomation* g_uia = nullptr;

// Letters as rounded strokes on a 4 x 6 grid (x right, y down). Each glyph is a polyline.
// (-1, -1) starts a new stroke, (-9, -9) ends the glyph.
static const float kGlyph[26][40] = {
    { 0,6, 2,0, 4,6, -1,-1, 1,4, 3,4, -9,-9 },                                   // A
    { 0,0, 0,6, 3,6, 4,5, 4,4, 3,3, 0,3, -1,-1, 0,0, 3,0, 4,1, 4,2, 3,3, -9,-9 }, // B
    { 4,1, 3,0, 1,0, 0,1, 0,5, 1,6, 3,6, 4,5, -9,-9 },                           // C
    { 0,0, 0,6, 2,6, 3,5, 4,3, 3,1, 2,0, 0,0, -9,-9 },                           // D
    { 4,0, 0,0, 0,6, 4,6, -1,-1, 0,3, 3,3, -9,-9 },                              // E
    { 4,0, 0,0, 0,6, -1,-1, 0,3, 3,3, -9,-9 },                                   // F
    { 4,1, 3,0, 1,0, 0,1, 0,5, 1,6, 3,6, 4,5, 4,3, 2,3, -9,-9 },                 // G
    { 0,0, 0,6, -1,-1, 4,0, 4,6, -1,-1, 0,3, 4,3, -9,-9 },                       // H
    { 1,0, 3,0, -1,-1, 2,0, 2,6, -1,-1, 1,6, 3,6, -9,-9 },                       // I
    { 4,0, 4,5, 3,6, 1,6, 0,5, -9,-9 },                                          // J
    { 0,0, 0,6, -1,-1, 4,0, 0,3, 4,6, -9,-9 },                                   // K
    { 0,0, 0,6, 4,6, -9,-9 },                                                    // L
    { 0,6, 0,0, 2,4, 4,0, 4,6, -9,-9 },                                          // M
    { 0,6, 0,0, 4,6, 4,0, -9,-9 },                                               // N
    { 1,0, 3,0, 4,1, 4,5, 3,6, 1,6, 0,5, 0,1, 1,0, -9,-9 },                      // O
    { 0,6, 0,0, 3,0, 4,1, 4,2, 3,3, 0,3, -9,-9 },                                // P
    { 1,0, 3,0, 4,1, 4,5, 3,6, 1,6, 0,5, 0,1, 1,0, -1,-1, 3,4, 4,6, -9,-9 },     // Q
    { 0,6, 0,0, 3,0, 4,1, 4,2, 3,3, 0,3, -1,-1, 2,3, 4,6, -9,-9 },               // R
    { 4,1, 3,0, 1,0, 0,1, 0,2, 1,3, 3,3, 4,4, 4,5, 3,6, 1,6, 0,5, -9,-9 },       // S
    { 0,0, 4,0, -1,-1, 2,0, 2,6, -9,-9 },                                        // T
    { 0,0, 0,5, 1,6, 3,6, 4,5, 4,0, -9,-9 },                                     // U
    { 0,0, 2,6, 4,0, -9,-9 },                                                    // V
    { 0,0, 1,6, 2,3, 3,6, 4,0, -9,-9 },                                          // W
    { 0,0, 4,6, -1,-1, 4,0, 0,6, -9,-9 },                                        // X
    { 0,0, 2,3, 4,0, -1,-1, 2,3, 2,6, -9,-9 },                                   // Y
    { 0,0, 4,0, 0,6, 4,6, -9,-9 },                                               // Z
};

enum class Phase {
    Dormant,
    EdgeGrip,
    Emerging,
    LowPause,
    Active,
    Alerted,
    Retreating,
    Dragging,
    Falling,
};

enum class HatStyle {
    None = 0,
    Sprout,
    Beanie,
    Wizard,
    Crown,
    Beret,
    TopHat,
    CatEars,
    Halo,
    Propeller,
    PartyHat,
    Sakura,
};

enum class AppMood {
    Default = 0,
    YouTube,
    Coding,
    Music,
    Chat,
    Netflix,
    Web,
};

struct Pix {
    float r, g, b, a;
};

struct Particle {
    float x, y, vx, vy, age, life, size;
    bool alive;
};

struct PresetPalette {
    const wchar_t* label;
    float inkR, inkG, inkB;
    float topR, topG, topB;
    float midR, midG, midB;
    float botR, botG, botB;
    float glossR, glossG, glossB;
    float hatR, hatG, hatB;
    float hatShadeR, hatShadeG, hatShadeB;
    float hatTrimR, hatTrimG, hatTrimB;
    float earR, earG, earB;
    float cheekR, cheekG, cheekB;
    float irisR, irisG, irisB;
    float irisGlowR, irisGlowG, irisGlowB;
    float lidTopR, lidTopG, lidTopB;
    float lidBotR, lidBotG, lidBotB;
    float pawR, pawG, pawB;
    float padR, padG, padB;
    float baseBlush;
};

// Plan for the turn during a fall: a cubic angle curve that ends upright at the landing time.
struct SpinPlan {
    float a, b, c, d;
    float T, endAngle;
    bool active;
};

static inline float Clamp(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

static inline float SmoothStep01(float t) {
    float c = Clamp(t, 0.0f, 1.0f);
    return c * c * (3.0f - 2.0f * c);
}

// Nearest equivalent angle in (-pi, pi]. A whole turn is invisible, so this never changes the look.
static inline float WrapTurn(float a) {
    return a - 6.2831853f * floorf(a / 6.2831853f + 0.5f);
}

static bool ContainsInsensitive(const wchar_t* hay, const wchar_t* needle) {
    if (!hay || !needle || !*needle) return false;
    size_t nLen = wcslen(needle);
    for (const wchar_t* p = hay; *p; ++p) {
        size_t i = 0;
        while (i < nLen && p[i] && towlower(p[i]) == towlower(needle[i])) {
            ++i;
        }
        if (i == nLen) return true;
    }
    return false;
}

// Matches a service name in a window title. Covers the bare name ("Netflix"), a title that starts with it
// ("Netflix - Watch", "Discord | #general") and a title that carries it after a separator, which is how
// browser tabs show it ("Stranger Things - Netflix - Google Chrome").
static bool TitleNamesService(const wchar_t* title, const wchar_t* name) {
    const size_t n = wcslen(name);
    if (_wcsicmp(title, name) == 0) return true;
    if (_wcsnicmp(title, name, n) == 0 && title[n] == L' ' && (title[n + 1] == L'-' || title[n + 1] == L'|')) return true;
    wchar_t sep[64];
    wcscpy_s(sep, _countof(sep), L" - ");
    wcscat_s(sep, _countof(sep), name);
    if (ContainsInsensitive(title, sep)) return true;
    wcscpy_s(sep, _countof(sep), L" | ");
    wcscat_s(sep, _countof(sep), name);
    return ContainsInsensitive(title, sep);
}

// Streaming services that get the popcorn break.
static bool IsStreamingService(const wchar_t* title) {
    static const wchar_t* kServices[] = {
        L"Netflix", L"Crunchyroll", L"Disney+", L"Paramount+", L"Prime Video",
        L"Hulu", L"Apple TV", L"Peacock", L"HBO Max"
    };
    for (const wchar_t* svc : kServices) {
        if (TitleNamesService(title, svc)) return true;
    }
    return false;
}

// Native messaging apps are matched by process name. Windows and browser tabs are matched by service name,
// so a mail folder or search called "Messages" no longer triggers the letters.
static bool IsMessagingApp(const wchar_t* title, const wchar_t* modPath) {
    if (ContainsInsensitive(modPath, L"discord.exe") || ContainsInsensitive(modPath, L"slack.exe") ||
        ContainsInsensitive(modPath, L"telegram.exe") || ContainsInsensitive(modPath, L"whatsapp.exe")) {
        return true;
    }
    static const wchar_t* kChats[] = {
        L"Discord", L"Slack", L"Telegram", L"WhatsApp", L"Messenger", L"Messages for web"
    };
    for (const wchar_t* svc : kChats) {
        if (TitleNamesService(title, svc)) return true;
    }
    return false;
}

// Returns the app mood of the focused window and reports which window that was.
static AppMood DetectForegroundAppMood(HWND& outFg) {
    HWND fg = GetForegroundWindow();
    outFg = fg;
    if (!fg || !IsWindowVisible(fg) || IsIconic(fg)) return AppMood::Default;

    wchar_t title[256] = {};
    if (GetWindowTextW(fg, title, 256) <= 0 || !title[0]) return AppMood::Default;

    wchar_t modPath[MAX_PATH] = {};
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid != 0) {
        HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (hProc) {
            DWORD sz = MAX_PATH;
            QueryFullProcessImageNameW(hProc, 0, modPath, &sz);
            CloseHandle(hProc);
        }
    }

    if (ContainsInsensitive(title, L" - YouTube")) return AppMood::YouTube;
    if (IsStreamingService(title)) return AppMood::Netflix;

    if (ContainsInsensitive(modPath, L"spotify.exe") || ContainsInsensitive(title, L" - Spotify") ||
        ContainsInsensitive(title, L" - SoundCloud") || ContainsInsensitive(title, L" - Deezer") ||
        ContainsInsensitive(title, L" - TIDAL") || ContainsInsensitive(title, L"apple music")) {
        return AppMood::Music;
    }

    if (ContainsInsensitive(title, L"visual studio code") || ContainsInsensitive(modPath, L"code.exe") ||
        ContainsInsensitive(modPath, L"cursor.exe") || ContainsInsensitive(modPath, L"notepad++.exe") ||
        ContainsInsensitive(modPath, L"vim.exe") || ContainsInsensitive(modPath, L"pycharm64.exe") ||
        ContainsInsensitive(modPath, L"idea64.exe") || ContainsInsensitive(modPath, L"clion64.exe") ||
        ContainsInsensitive(modPath, L"rider64.exe")) {
        return AppMood::Coding;
    }

    if (IsMessagingApp(title, modPath)) return AppMood::Chat;

    // Any other browser window counts as a website.
    if (ContainsInsensitive(modPath, L"chrome.exe") || ContainsInsensitive(modPath, L"msedge.exe") ||
        ContainsInsensitive(modPath, L"firefox.exe") || ContainsInsensitive(modPath, L"brave.exe") ||
        ContainsInsensitive(modPath, L"opera.exe") || ContainsInsensitive(modPath, L"vivaldi.exe")) {
        return AppMood::Web;
    }

    return AppMood::Default;
}

// Classic Win32 password boxes can be checked without UI Automation, so no other app is touched.
static bool IsClassicPasswordFocused() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    GUITHREADINFO gti = {};
    gti.cbSize = sizeof(gti);
    if (!GetGUIThreadInfo(GetWindowThreadProcessId(fg, nullptr), &gti) || !gti.hwndFocus) return false;
    wchar_t cls[16] = {};
    if (!GetClassNameW(gti.hwndFocus, cls, ARRAYSIZE(cls))) return false;
    return _wcsicmp(cls, L"Edit") == 0 && (GetWindowLongW(gti.hwndFocus, GWL_STYLE) & ES_PASSWORD) != 0;
}

// Web and Electron password fields need UI Automation. Only called when Password Privacy is on, and
// only while he is out. Browsers and Electron apps turn on accessibility support when this is queried.
static bool IsPasswordFieldFocused() {
    if (IsClassicPasswordFocused()) return true;
    if (!g_uia) return false;
    IUIAutomationElement* el = nullptr;
    if (FAILED(g_uia->GetFocusedElement(&el)) || !el) return false;
    BOOL isPassword = FALSE;
    const HRESULT hr = el->get_CurrentIsPassword(&isPassword);
    el->Release();
    return SUCCEEDED(hr) && isPassword;
}

// UI Automation is created on first use and only while Password Privacy is on.
static void EnsureUia() {
    if (g_uia) return;
    CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                     IID_IUIAutomation, (void**)&g_uia);
    if (!g_uia) return;
    // A hung app must not stall the worker for long.
    IUIAutomation2* uia2 = nullptr;
    if (SUCCEEDED(g_uia->QueryInterface(IID_IUIAutomation2, (void**)&uia2)) && uia2) {
        uia2->put_ConnectionTimeout(200);
        uia2->put_TransactionTimeout(200);
        uia2->Release();
    }
}

static void ReleaseUia() {
    if (g_uia) { g_uia->Release(); g_uia = nullptr; }
}

static bool ParseHexColor(PCWSTR s, float& outR, float& outG, float& outB) {
    if (!s) return false;
    while (*s == L' ' || *s == L'\t') ++s;
    if (*s == L'#') ++s;
    wchar_t hex[7] = {};
    int n = 0;
    while (s[n] && n < 6) {
        wchar_t c = s[n];
        bool ok = (c >= L'0' && c <= L'9') || (c >= L'a' && c <= L'f') || (c >= L'A' && c <= L'F');
        if (!ok) return false;
        hex[n] = c;
        ++n;
    }
    if (n != 6) return false;
    unsigned int val = wcstoul(hex, nullptr, 16);
    outR = (float)((val >> 16) & 0xFF) / 255.0f;
    outG = (float)((val >> 8) & 0xFF) / 255.0f;
    outB = (float)(val & 0xFF) / 255.0f;
    return true;
}

static inline PresetPalette GetPresetPalette(int presetId) {
    switch (presetId) {
        case 1:
            return {
                L"Matcha Sprout",
                0.12f, 0.22f, 0.14f,
                0.73f, 0.89f, 0.56f, 0.54f, 0.78f, 0.41f, 0.36f, 0.61f, 0.29f,
                0.92f, 0.98f, 0.83f,
                0.32f, 0.62f, 0.28f, 0.21f, 0.44f, 0.19f, 0.96f, 0.93f, 0.76f,
                0.97f, 0.74f, 0.72f, 0.96f, 0.60f, 0.62f,
                0.11f, 0.19f, 0.13f, 0.56f, 0.83f, 0.45f,
                0.56f, 0.80f, 0.43f, 0.50f, 0.75f, 0.38f,
                0.54f, 0.78f, 0.41f, 0.97f, 0.74f, 0.72f, 0.40f
            };
        case 2:
            return {
                L"Sakura Puff",
                0.29f, 0.13f, 0.20f,
                1.00f, 0.78f, 0.86f, 0.98f, 0.61f, 0.75f, 0.88f, 0.44f, 0.62f,
                1.00f, 0.94f, 0.97f,
                0.92f, 0.38f, 0.61f, 0.72f, 0.23f, 0.45f, 0.68f, 0.95f, 0.78f,
                1.00f, 0.88f, 0.92f, 0.98f, 0.45f, 0.61f,
                0.26f, 0.10f, 0.17f, 0.98f, 0.68f, 0.79f,
                0.98f, 0.64f, 0.77f, 0.94f, 0.55f, 0.70f,
                0.98f, 0.61f, 0.75f, 1.00f, 0.86f, 0.90f, 0.55f
            };
        case 3:
            return {
                L"Berry Bean",
                0.22f, 0.11f, 0.29f,
                0.86f, 0.66f, 1.00f, 0.73f, 0.48f, 0.95f, 0.57f, 0.33f, 0.82f,
                0.97f, 0.91f, 1.00f,
                0.46f, 0.22f, 0.76f, 0.31f, 0.13f, 0.56f, 1.00f, 0.83f, 0.36f,
                0.99f, 0.72f, 0.84f, 0.98f, 0.54f, 0.74f,
                0.18f, 0.09f, 0.26f, 0.77f, 0.55f, 0.99f,
                0.75f, 0.51f, 0.96f, 0.68f, 0.43f, 0.90f,
                0.73f, 0.48f, 0.95f, 0.99f, 0.72f, 0.84f, 0.45f
            };
        case 4:
            return {
                L"Honey Butter",
                0.29f, 0.18f, 0.08f,
                1.00f, 0.90f, 0.53f, 0.98f, 0.79f, 0.34f, 0.89f, 0.62f, 0.21f,
                1.00f, 0.98f, 0.82f,
                0.86f, 0.46f, 0.15f, 0.64f, 0.31f, 0.09f, 1.00f, 0.93f, 0.63f,
                1.00f, 0.73f, 0.64f, 0.99f, 0.56f, 0.54f,
                0.26f, 0.15f, 0.07f, 0.99f, 0.82f, 0.39f,
                0.97f, 0.78f, 0.36f, 0.92f, 0.70f, 0.28f,
                0.98f, 0.79f, 0.34f, 1.00f, 0.73f, 0.64f, 0.46f
            };
        case 5:
            return {
                L"Taro Boba",
                0.20f, 0.16f, 0.29f,
                0.81f, 0.75f, 0.97f, 0.67f, 0.60f, 0.89f, 0.51f, 0.44f, 0.77f,
                0.96f, 0.94f, 1.00f,
                0.38f, 0.29f, 0.58f, 0.26f, 0.19f, 0.42f, 1.00f, 0.80f, 0.87f,
                0.98f, 0.75f, 0.85f, 0.96f, 0.58f, 0.74f,
                0.15f, 0.12f, 0.23f, 0.73f, 0.66f, 0.95f,
                0.70f, 0.63f, 0.91f, 0.63f, 0.56f, 0.85f,
                0.67f, 0.60f, 0.89f, 0.98f, 0.75f, 0.85f, 0.42f
            };
        case 6:
            return {
                L"Cloud Ghost",
                0.20f, 0.24f, 0.33f,
                0.95f, 0.97f, 1.00f, 0.84f, 0.89f, 0.96f, 0.69f, 0.77f, 0.89f,
                1.00f, 1.00f, 1.00f,
                0.45f, 0.64f, 0.88f, 0.30f, 0.46f, 0.68f, 1.00f, 0.94f, 0.62f,
                0.98f, 0.79f, 0.88f, 0.96f, 0.66f, 0.79f,
                0.16f, 0.21f, 0.32f, 0.66f, 0.84f, 1.00f,
                0.82f, 0.88f, 0.96f, 0.76f, 0.83f, 0.93f,
                0.84f, 0.89f, 0.96f, 0.98f, 0.79f, 0.88f, 0.36f
            };
        case 7:
            return {
                L"Midnight Cat",
                0.07f, 0.08f, 0.14f,
                0.28f, 0.31f, 0.46f, 0.20f, 0.22f, 0.35f, 0.13f, 0.15f, 0.25f,
                0.66f, 0.74f, 0.98f,
                0.28f, 0.68f, 0.62f, 0.17f, 0.46f, 0.44f, 1.00f, 0.84f, 0.36f,
                0.96f, 0.63f, 0.74f, 0.95f, 0.52f, 0.67f,
                0.04f, 0.05f, 0.08f, 0.34f, 0.49f, 0.86f,
                0.26f, 0.29f, 0.43f, 0.21f, 0.24f, 0.37f,
                0.20f, 0.22f, 0.35f, 0.96f, 0.63f, 0.74f, 0.45f
            };
        case 8:
            return {
                L"Peach Soda",
                0.30f, 0.16f, 0.14f,
                1.00f, 0.82f, 0.66f, 1.00f, 0.67f, 0.49f, 0.94f, 0.50f, 0.36f,
                1.00f, 0.96f, 0.90f,
                0.24f, 0.72f, 0.64f, 0.15f, 0.51f, 0.46f, 1.00f, 0.93f, 0.48f,
                1.00f, 0.74f, 0.72f, 0.99f, 0.54f, 0.60f,
                0.25f, 0.13f, 0.13f, 0.56f, 0.92f, 0.83f,
                1.00f, 0.70f, 0.54f, 0.95f, 0.62f, 0.47f,
                1.00f, 0.67f, 0.49f, 1.00f, 0.74f, 0.72f, 0.48f
            };
        case 9:
            return {
                L"Mint Choco",
                0.20f, 0.13f, 0.10f,
                0.68f, 0.96f, 0.86f, 0.47f, 0.87f, 0.74f, 0.31f, 0.71f, 0.59f,
                0.91f, 1.00f, 0.96f,
                0.33f, 0.21f, 0.16f, 0.21f, 0.13f, 0.10f, 1.00f, 0.76f, 0.80f,
                0.98f, 0.72f, 0.77f, 0.97f, 0.56f, 0.65f,
                0.18f, 0.11f, 0.09f, 0.46f, 0.88f, 0.74f,
                0.49f, 0.86f, 0.73f, 0.42f, 0.80f, 0.67f,
                0.47f, 0.87f, 0.74f, 0.98f, 0.72f, 0.77f, 0.42f
            };
        case 0:
        default:
            return {
                L"Lime Mochi",
                0.14f, 0.27f, 0.11f,
                0.77f, 0.97f, 0.44f, 0.62f, 0.90f, 0.29f, 0.47f, 0.77f, 0.21f,
                0.92f, 1.00f, 0.74f,
                0.70f, 0.92f, 0.36f, 0.44f, 0.70f, 0.16f, 0.97f, 1.00f, 0.70f,
                0.86f, 0.98f, 0.58f, 0.99f, 0.57f, 0.66f,
                0.11f, 0.20f, 0.11f, 0.59f, 0.94f, 0.32f,
                0.63f, 0.90f, 0.30f, 0.60f, 0.88f, 0.28f,
                0.62f, 0.90f, 0.29f, 0.99f, 0.67f, 0.72f, 0.42f
            };
    }
}

struct ModConfig {
    int presetId;
    HatStyle hat;
    bool useCustomColors;
    float bodyR, bodyG, bodyB;
    float hatR, hatG, hatB;
    float accentR, accentG, accentB;
    float eyeR, eyeG, eyeB;
    bool previewMode;
    int scalePercent;
    int freqMode;
    bool stayUp;
    bool panicOnCursor;
    bool sparkles;
    bool idleAntics;
    bool specialActions;
    bool passwordPrivacy;
};

// Wh_GetStringSetting never returns NULL, so the value is copied and freed without null checks.
static void ReadString(PCWSTR name, wchar_t (&out)[32]) {
    PCWSTR value = Wh_GetStringSetting(name);
    wcsncpy_s(out, _countof(out), value, _TRUNCATE);
    Wh_FreeStringSetting(value);
}

static ModConfig LoadModConfig() {
    ModConfig cfg = {};
    cfg.presetId = 0;
    cfg.hat = HatStyle::None;
    cfg.useCustomColors = false;
    cfg.bodyR = 0.77f; cfg.bodyG = 0.97f; cfg.bodyB = 0.44f;
    cfg.hatR = 0.70f; cfg.hatG = 0.92f; cfg.hatB = 0.36f;
    cfg.accentR = 0.97f; cfg.accentG = 1.00f; cfg.accentB = 0.70f;
    cfg.eyeR = 0.10f; cfg.eyeG = 0.14f; cfg.eyeB = 0.11f;
    cfg.previewMode = false;
    cfg.scalePercent = 100;
    cfg.freqMode = 1;
    cfg.stayUp = false;
    cfg.panicOnCursor = true;
    cfg.sparkles = true;
    cfg.idleAntics = true;
    cfg.specialActions = true;
    cfg.passwordPrivacy = false;

    wchar_t s[32];

    ReadString(L"preset", s);
    if (wcscmp(s, L"matcha_sprout") == 0) cfg.presetId = 1;
    else if (wcscmp(s, L"sakura_puff") == 0) cfg.presetId = 2;
    else if (wcscmp(s, L"berry_bean") == 0) cfg.presetId = 3;
    else if (wcscmp(s, L"honey_butter") == 0) cfg.presetId = 4;
    else if (wcscmp(s, L"taro_boba") == 0) cfg.presetId = 5;
    else if (wcscmp(s, L"cloud_ghost") == 0) cfg.presetId = 6;
    else if (wcscmp(s, L"midnight_cat") == 0) cfg.presetId = 7;
    else if (wcscmp(s, L"peach_soda") == 0) cfg.presetId = 8;
    else if (wcscmp(s, L"mint_choco") == 0) cfg.presetId = 9;

    ReadString(L"hat", s);
    if (wcscmp(s, L"sprout") == 0) cfg.hat = HatStyle::Sprout;
    else if (wcscmp(s, L"beanie") == 0) cfg.hat = HatStyle::Beanie;
    else if (wcscmp(s, L"wizard") == 0) cfg.hat = HatStyle::Wizard;
    else if (wcscmp(s, L"crown") == 0) cfg.hat = HatStyle::Crown;
    else if (wcscmp(s, L"beret") == 0) cfg.hat = HatStyle::Beret;
    else if (wcscmp(s, L"top_hat") == 0) cfg.hat = HatStyle::TopHat;
    else if (wcscmp(s, L"cat_ears") == 0) cfg.hat = HatStyle::CatEars;
    else if (wcscmp(s, L"halo") == 0) cfg.hat = HatStyle::Halo;
    else if (wcscmp(s, L"propeller") == 0) cfg.hat = HatStyle::Propeller;
    else if (wcscmp(s, L"party_hat") == 0) cfg.hat = HatStyle::PartyHat;
    else if (wcscmp(s, L"sakura") == 0) cfg.hat = HatStyle::Sakura;

    cfg.useCustomColors = Wh_GetIntSetting(L"useCustomColors") != 0;

    // ParseHexColor leaves the defaults in place when the text isn't a valid color.
    ReadString(L"bodyColorHex", s);
    ParseHexColor(s, cfg.bodyR, cfg.bodyG, cfg.bodyB);
    ReadString(L"hatColorHex", s);
    ParseHexColor(s, cfg.hatR, cfg.hatG, cfg.hatB);
    ReadString(L"accentColorHex", s);
    ParseHexColor(s, cfg.accentR, cfg.accentG, cfg.accentB);
    ReadString(L"eyeColorHex", s);
    ParseHexColor(s, cfg.eyeR, cfg.eyeG, cfg.eyeB);

    cfg.previewMode = Wh_GetIntSetting(L"previewMode") != 0;

    const int pct = Wh_GetIntSetting(L"scalePercent");
    cfg.scalePercent = pct < 75 ? 75 : (pct > 160 ? 160 : pct);

    ReadString(L"peekFrequency", s);
    if (wcscmp(s, L"shy") == 0) cfg.freqMode = 0;
    else if (wcscmp(s, L"clingy") == 0) cfg.freqMode = 2;

    cfg.stayUp = Wh_GetIntSetting(L"stayUp") != 0;
    cfg.panicOnCursor = Wh_GetIntSetting(L"panicOnCursor") != 0;
    cfg.sparkles = Wh_GetIntSetting(L"sparkles") != 0;
    cfg.idleAntics = Wh_GetIntSetting(L"idleAntics") != 0;
    cfg.specialActions = Wh_GetIntSetting(L"specialActions") != 0;
    cfg.passwordPrivacy = Wh_GetIntSetting(L"passwordPrivacy") != 0;
    return cfg;
}

static PresetPalette BuildEffectivePalette(const ModConfig& cfg, int activePresetId) {
    PresetPalette pal = GetPresetPalette(activePresetId);
    if (!cfg.useCustomColors) return pal;

    pal.topR = Clamp(cfg.bodyR * 1.12f, 0.0f, 1.0f);
    pal.topG = Clamp(cfg.bodyG * 1.12f, 0.0f, 1.0f);
    pal.topB = Clamp(cfg.bodyB * 1.12f, 0.0f, 1.0f);
    pal.midR = cfg.bodyR; pal.midG = cfg.bodyG; pal.midB = cfg.bodyB;
    pal.botR = cfg.bodyR * 0.76f; pal.botG = cfg.bodyG * 0.76f; pal.botB = cfg.bodyB * 0.76f;
    pal.pawR = cfg.bodyR * 0.96f; pal.pawG = cfg.bodyG * 0.96f; pal.pawB = cfg.bodyB * 0.96f;
    pal.padR = cfg.bodyR * 0.86f; pal.padG = cfg.bodyG * 0.86f; pal.padB = cfg.bodyB * 0.86f;

    pal.hatR = cfg.hatR; pal.hatG = cfg.hatG; pal.hatB = cfg.hatB;
    pal.hatShadeR = cfg.hatR * 0.72f;
    pal.hatShadeG = cfg.hatG * 0.72f;
    pal.hatShadeB = cfg.hatB * 0.72f;
    pal.hatTrimR = cfg.accentR; pal.hatTrimG = cfg.accentG; pal.hatTrimB = cfg.accentB;
    pal.glossR = Clamp(Lerp(0.95f, cfg.accentR, 0.35f), 0.0f, 1.0f);
    pal.glossG = Clamp(Lerp(0.95f, cfg.accentG, 0.35f), 0.0f, 1.0f);
    pal.glossB = Clamp(Lerp(0.95f, cfg.accentB, 0.35f), 0.0f, 1.0f);
    pal.irisR = cfg.eyeR; pal.irisG = cfg.eyeG; pal.irisB = cfg.eyeB;
    return pal;
}

CRITICAL_SECTION g_cfgLock;
ModConfig g_cfg = {};

static ModConfig SnapshotConfig() {
    EnterCriticalSection(&g_cfgLock);
    ModConfig c = g_cfg;
    LeaveCriticalSection(&g_cfgLock);
    return c;
}

struct WorldSparkle {
    float x, y, baseX, baseY, phase, radius;
    bool initialized;
};

struct FrameState {
    float bodyY, gripY, jitterX, shiftX, hatSway;
    float orbRadius, dotRadius;
    float lookX[2], lookY[2], topLid[2], botLid[2], lidTilt[2], archLift[2], archAngle[2];
    float happySquint, spinAlpha, spinPhase, blushAlpha;
    float sleepZAlpha, sleepZPhase;
    float sp1LocalX, sp1LocalY, sp1Alpha, sp1Rad;
    float sp2LocalX, sp2LocalY, sp2Alpha, sp2Rad;
    float sqX, sqY, time;
    float swingAngle, neckStretch, jelly;
    float propPhase;
    float hatBoost, alphaMul;
    float popcornAmt, popcornMunch, popcornPieceProg, popcornLeftGrab, popcornPieceHeld;
    float waveRightAmt, waveRightPhase;
    float coverAmt;
    int mouthMode, presetId;
    int chatLetter;
    AppMood appMood;
    HatStyle hat;
    ModConfig cfg;
    bool previewCard;
    Particle parts[kParticleCount];
};

static inline float Rand01() { return (float)rand() / (float)RAND_MAX; }
static inline float RandRange(float lo, float hi) { return lo + (hi - lo) * Rand01(); }
static inline float EaseInCubic(float t) { float c = Clamp(t, 0.0f, 1.0f); return c * c * c; }
static inline float EaseOutBack(float t) {
    float c = Clamp(t, 0.0f, 1.0f);
    constexpr float c1 = 1.70158f, c3 = c1 + 1.0f;
    float u = c - 1.0f;
    return 1.0f + c3 * u * u * u + c1 * u * u;
}
static inline float Smin(float a, float b, float k) {
    float h = Clamp(0.5f + 0.5f * (b - a) / k, 0.0f, 1.0f);
    return Lerp(b, a, h) - k * h * (1.0f - h);
}
static inline float SdCircle(float px, float py, float cx, float cy, float r) {
    float dx = px - cx, dy = py - cy;
    return sqrtf(dx * dx + dy * dy) - r;
}
static inline float SdEllipse(float px, float py, float cx, float cy, float rx, float ry) {
    float dx = (px - cx) / rx, dy = (py - cy) / ry;
    float k1 = sqrtf(dx * dx + dy * dy);
    float k2 = sqrtf((dx / rx) * (dx / rx) + (dy / ry) * (dy / ry));
    if (k2 < 1e-6f) return -(rx < ry ? rx : ry);
    return k1 * (k1 - 1.0f) / k2;
}
static inline float SdRotatedEllipse(float px, float py, float cx, float cy, float rx, float ry, float cosA, float sinA) {
    float dx = px - cx, dy = py - cy;
    return SdEllipse(dx * cosA + dy * sinA, -dx * sinA + dy * cosA, 0.0f, 0.0f, rx, ry);
}
static inline float SdCapsule(float px, float py, float ax, float ay, float bx, float by, float r) {
    float pax = px - ax, pay = py - ay, bax = bx - ax, bay = by - ay;
    float denom = bax * bax + bay * bay;
    float h = (denom > 1e-6f) ? Clamp((pax * bax + pay * bay) / denom, 0.0f, 1.0f) : 0.0f;
    float dx = pax - bax * h, dy = pay - bay * h;
    return sqrtf(dx * dx + dy * dy) - r;
}
static inline float SdTaper(float px, float py, float ax, float ay, float bx, float by, float ra, float rb) {
    float pax = px - ax, pay = py - ay, bax = bx - ax, bay = by - ay;
    float denom = bax * bax + bay * bay;
    float h = (denom > 1e-6f) ? Clamp((pax * bax + pay * bay) / denom, 0.0f, 1.0f) : 0.0f;
    float dx = pax - bax * h, dy = pay - bay * h;
    return sqrtf(dx * dx + dy * dy) - Lerp(ra, rb, h);
}
static inline float SdRoundBox(float px, float py, float cx, float cy, float hx, float hy, float r) {
    float qx = fabsf(px - cx) - hx + r, qy = fabsf(py - cy) - hy + r;
    float ox = fmaxf(qx, 0.0f), oy = fmaxf(qy, 0.0f);
    return sqrtf(ox * ox + oy * oy) + fminf(fmaxf(qx, qy), 0.0f) - r;
}
static inline float SdLeafVesica(float px, float py, float bx, float by, float len, float halfW, float cosA, float sinA, float rounding) {
    float mx = bx + cosA * (len * 0.5f), my = by + sinA * (len * 0.5f);
    float dx = px - mx, dy = py - my;
    float lx = fabsf(dx * cosA + dy * sinA), ly = fabsf(-dx * sinA + dy * cosA);
    float a = len * 0.5f, r = (a * a + halfW * halfW) / (2.0f * halfW), d = r - halfW;
    float b = sqrtf(fmaxf(r * r - d * d, 0.0f));
    float sdf = ((lx - b) * d > ly * b) ? sqrtf((lx - b) * (lx - b) + ly * ly) : (sqrtf(lx * lx + (ly + d) * (ly + d)) - r);
    return sdf - rounding;
}
static inline float SdTriangle(float px, float py, float ax, float ay, float bx, float by, float cx, float cy) {
    float e0x = bx - ax, e0y = by - ay, e1x = cx - bx, e1y = cy - by, e2x = ax - cx, e2y = ay - cy;
    float v0x = px - ax, v0y = py - ay, v1x = px - bx, v1y = py - by, v2x = px - cx, v2y = py - cy;
    float pq0x = v0x - e0x * Clamp((v0x * e0x + v0y * e0y) / (e0x * e0x + e0y * e0y + 1e-6f), 0.0f, 1.0f);
    float pq0y = v0y - e0y * Clamp((v0x * e0x + v0y * e0y) / (e0x * e0x + e0y * e0y + 1e-6f), 0.0f, 1.0f);
    float pq1x = v1x - e1x * Clamp((v1x * e1x + v1y * e1y) / (e1x * e1x + e1y * e1y + 1e-6f), 0.0f, 1.0f);
    float pq1y = v1y - e1y * Clamp((v1x * e1x + v1y * e1y) / (e1x * e1x + e1y * e1y + 1e-6f), 0.0f, 1.0f);
    float pq2x = v2x - e2x * Clamp((v2x * e2x + v2y * e2y) / (e2x * e2x + e2y * e2y + 1e-6f), 0.0f, 1.0f);
    float pq2y = v2y - e2y * Clamp((v2x * e2x + v2y * e2y) / (e2x * e2x + e2y * e2y + 1e-6f), 0.0f, 1.0f);
    float s = (e0x * e2y - e0y * e2x) >= 0.0f ? 1.0f : -1.0f;
    float d = fminf(fminf(pq0x * pq0x + pq0y * pq0y, pq1x * pq1x + pq1y * pq1y), pq2x * pq2x + pq2y * pq2y);
    float c0 = s * (v0x * e0y - v0y * e0x), c1 = s * (v1x * e1y - v1y * e1x), c2 = s * (v2x * e2y - v2y * e2x);
    return ((c0 > 0.0f && c1 > 0.0f && c2 > 0.0f) ? -1.0f : 1.0f) * sqrtf(d);
}
static inline float SdRoundedTriangle(float px, float py, float ax, float ay, float bx, float by, float cx, float cy, float cornerR) {
    return SdTriangle(px, py, ax, ay, bx, by, cx, cy) - cornerR;
}
static inline float SdBottomArc(float px, float py, float cx, float cy, float r, float halfSpanRad, float thickness) {
    float lx = fabsf(px - cx), ly = py - cy, sx = sinf(halfSpanRad), sy = cosf(halfSpanRad);
    float d = (sy * lx < sx * ly) ? fabsf(sqrtf(lx * lx + ly * ly) - r)
                                : sqrtf((lx - sx * r) * (lx - sx * r) + (ly - sy * r) * (ly - sy * r));
    return d - thickness;
}
static inline float SdLetterZ(float px, float py, float cx, float cy, float halfW, float halfH, float thick) {
    return fminf(
        fminf(SdCapsule(px, py, cx - halfW, cy - halfH, cx + halfW, cy - halfH, thick),
              SdCapsule(px, py, cx + halfW, cy - halfH, cx - halfW, cy + halfH, thick)),
        SdCapsule(px, py, cx - halfW, cy + halfH, cx + halfW, cy + halfH, thick)
    );
}
static inline float SdStar4(float px, float py, float cx, float cy, float rOuter, float rInner) {
    float dx = fabsf(px - cx), dy = fabsf(py - cy);
    if (dx < dy) { float t = dx; dx = dy; dy = t; }
    float dAxis = fminf(dx + dy * 0.45f, dy + dx * 0.45f);
    return sqrtf(dx * dx + dy * dy) * 0.65f - rInner + (dAxis > rOuter ? (dAxis - rOuter) * 0.25f : 0.0f);
}

// Signed distance (logical pixels) to a rounded letter stroke. Each stroke segment is a capsule,
// so corners and ends are round instead of pointed.
static float LetterSdf(int letter, float dx, float dy, float unit) {
    const float u = dx / unit + 2.0f, v = dy / unit + 3.0f;
    const float* g = kGlyph[letter];
    float best = 1e9f;
    bool havePrev = false;
    float px = 0.0f, py = 0.0f;
    for (int i = 0; i < 40; i += 2) {
        const float x = g[i], y = g[i + 1];
        if (x < -8.0f) break;
        if (x < -0.5f) { havePrev = false; continue; }
        if (havePrev) best = fminf(best, SdCapsule(u, v, px, py, x, y, 0.0f));
        px = x; py = y; havePrev = true;
    }
    return (best - 0.4f) * unit;
}

static inline float SdCodeEye(float px, float py, float cx, float cy, float r) {
    const float w = r * 0.82f;
    const float h = r * 0.56f;
    const float thick = fmaxf(1.05f, r * 0.145f);
    const float dLeft1 = SdCapsule(px, py, cx - w * 0.36f, cy - h, cx - w * 0.92f, cy, thick);
    const float dLeft2 = SdCapsule(px, py, cx - w * 0.92f, cy, cx - w * 0.36f, cy + h, thick);
    const float dSlash = SdCapsule(px, py, cx - w * 0.16f, cy + h * 1.15f, cx + w * 0.18f, cy - h * 1.15f, thick * 0.92f);
    const float dRight1 = SdCapsule(px, py, cx + w * 0.36f, cy - h, cx + w * 0.92f, cy, thick);
    const float dRight2 = SdCapsule(px, py, cx + w * 0.92f, cy, cx + w * 0.36f, cy + h, thick);
    return fminf(fminf(fminf(dLeft1, dLeft2), dSlash), fminf(dRight1, dRight2));
}

static inline float SdMusicNoteEye(float px, float py, float cx, float cy, float r) {
    const float headRx = r * 0.36f;
    const float headRy = r * 0.26f;
    const float headX = cx - r * 0.18f;
    const float headY = cy + r * 0.44f;
    const float dHead = SdRotatedEllipse(px, py, headX, headY, headRx, headRy, 0.88f, -0.47f);
    const float stemX = headX + headRx * 0.85f;
    const float topY = cy - r * 0.56f;
    const float stemThick = fmaxf(1.05f, r * 0.14f);
    const float dStem = SdCapsule(px, py, stemX, headY - headRy * 0.2f, stemX, topY, stemThick);
    const float dFlag = SdCapsule(px, py, stemX, topY, stemX + r * 0.48f, topY + r * 0.26f, stemThick * 0.9f);
    return fminf(fminf(dHead, dStem), dFlag);
}

// Maps a sample point into the hand's own (unrotated) frame, so the pad and highlight move with the palm.
static inline void HandLocalPoint(float x, float y, float hx, float hy, float tiltRad,
                                  float pivotDx, float pivotDy, float& lx, float& ly) {
    lx = x; ly = y;
    if (fabsf(tiltRad) <= 1e-4f) return;
    const float px = hx + pivotDx, py = hy + pivotDy;
    const float dx = x - px, dy = y - py;
    const float c = cosf(tiltRad), s = sinf(tiltRad);
    lx = px + dx * c - dy * s;
    ly = py + dx * s + dy * c;
}

static inline float SdHandShape(float x, float y, float hx, float hy, float side, float tiltRad = 0.0f,
                                float pivotDx = 0.0f, float pivotDy = 0.0f) {
    float rx = x, ry = y;
    if (fabsf(tiltRad) > 1e-4f) {
        const float px = hx + pivotDx, py = hy + pivotDy;
        const float dx = x - px, dy = y - py;
        const float c = cosf(tiltRad), s = sinf(tiltRad);
        rx = px + dx * c - dy * s;
        ry = py + dx * s + dy * c;
    }
    float d = SdEllipse(rx, ry, hx, hy + 5.0f, 7.2f, 5.8f);
    d = Smin(d, SdCircle(rx, ry, hx - 5.2f, hy + 0.6f, 4.0f), 2.1f);
    d = Smin(d, SdCircle(rx, ry, hx, hy - 1.4f, 4.3f), 2.1f);
    d = Smin(d, SdCircle(rx, ry, hx + 5.2f, hy + 0.6f, 4.0f), 2.1f);
    d = Smin(d, SdCircle(rx, ry, hx + side * 6.5f, hy + 5.6f, 3.3f), 2.3f);
    return d;
}

static inline float EarSdf(float bx, float by, float cx, float bodyY, bool catMode, float t) {
    if (catMode) {
        const float headTopY = bodyY - 23.0f;
        const float wob = sinf(t * 2.4f) * 0.55f;
        const float dL = SdTriangle(bx, by, cx - 32.0f, headTopY + 18.0f, cx - 9.0f, headTopY + 6.5f, cx - 26.5f + wob, headTopY - 14.5f) - 1.9f;
        const float dR = SdTriangle(bx, by, cx + 9.0f, headTopY + 6.5f, cx + 32.0f, headTopY + 18.0f, cx + 26.5f - wob, headTopY - 14.5f) - 1.9f;
        return fminf(dL, dR);
    }
    const float ey = bodyY - 18.0f;
    const float ex = 23.0f;
    const float er = 9.8f;
    return fminf(SdCircle(bx, by, cx - ex, ey, er), SdCircle(bx, by, cx + ex, ey, er));
}
static inline float EarInnerSdf(float bx, float by, float cx, float bodyY, bool catMode, float t) {
    if (catMode) {
        const float headTopY = bodyY - 23.0f;
        const float wob = sinf(t * 2.4f) * 0.55f;
        const float dL = SdTriangle(bx, by, cx - 27.0f, headTopY + 12.5f, cx - 13.5f, headTopY + 7.2f, cx - 24.0f + wob, headTopY - 7.5f) - 0.9f;
        const float dR = SdTriangle(bx, by, cx + 13.5f, headTopY + 7.2f, cx + 27.0f, headTopY + 12.5f, cx + 24.0f - wob, headTopY - 7.5f) - 0.9f;
        return fminf(dL, dR);
    }
    const float ey = bodyY - 17.4f;
    const float ex = 23.0f;
    const float er = 5.2f;
    return fminf(SdCircle(bx, by, cx - ex, ey, er), SdCircle(bx, by, cx + ex, ey, er));
}

static inline float Cov(float d, float scale) { return Clamp(0.5f - d * scale, 0.0f, 1.0f); }
static inline void Over(Pix& d, float sr, float sg, float sb, float sa) {
    if (sa <= 0.0f) return;
    if (sa > 1.0f) sa = 1.0f;
    float inv = 1.0f - sa;
    d.r = sr * sa + d.r * inv;
    d.g = sg * sa + d.g * inv;
    d.b = sb * sa + d.b * inv;
    d.a = sa + d.a * inv;
}
static inline void PaintRGB(Pix& p, float d, float scale, float r, float g, float b, float a = 1.0f) {
    Over(p, r, g, b, Cov(d, scale) * a);
}
static inline void InkRim(Pix& p, float d, float scale, const PresetPalette& pal, float w = 1.5f) {
    Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(d - w, scale));
}

static void SpawnParticle(Particle* parts, int count, float x, float y, float speed) {
    for (int k = 0; k < count; ++k) {
        int slot = -1;
        for (int i = 0; i < kParticleCount; ++i) {
            if (!parts[i].alive) { slot = i; break; }
        }
        if (slot < 0) return;
        Particle& q = parts[slot];
        float a = RandRange(-kPi * 0.92f, -kPi * 0.08f);
        float sp = speed * RandRange(0.5f, 1.0f);
        q.x = x; q.y = y;
        q.vx = cosf(a) * sp; q.vy = sinf(a) * sp;
        q.age = 0.0f; q.life = RandRange(0.5f, 0.95f);
        q.size = RandRange(2.2f, 3.6f);
        q.alive = true;
    }
}

static void DrawPreviewBadge(HDC memDc, uint32_t* pixels, int winW, int winH, float scale,
                              const PresetPalette& pal, int presetId) {
    HFONT hFont = CreateFontW((int)(13.0f * scale + 0.5f), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                              VARIABLE_PITCH, L"Segoe UI");
    if (!hFont) return;

    wchar_t buf[64];
    wsprintfW(buf, L"%d/10  %s", presetId + 1, pal.label);
    const int padX = (int)(8.0f * scale), padY = (int)(2.0f * scale);
    const int textW = winW - 2 * padX, textH = (int)(20.0f * scale) - padY;
    if (textW <= 0 || textH <= 0) { DeleteObject(hFont); return; }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = textW;
    bmi.bmiHeader.biHeight = -textH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* maskBits = nullptr;
    HDC maskDc = CreateCompatibleDC(memDc);
    HBITMAP maskBm = maskDc ? CreateDIBSection(maskDc, &bmi, DIB_RGB_COLORS, &maskBits, nullptr, 0) : nullptr;
    if (!maskDc || !maskBm || !maskBits) {
        if (maskBm) DeleteObject(maskBm);
        if (maskDc) DeleteDC(maskDc);
        DeleteObject(hFont);
        return;
    }

    HGDIOBJ oldMaskBm = SelectObject(maskDc, maskBm);
    HGDIOBJ oldFont = SelectObject(maskDc, hFont);
    memset(maskBits, 0, (size_t)textW * (size_t)textH * 4u);
    SetBkMode(maskDc, TRANSPARENT);
    SetTextColor(maskDc, RGB(255, 255, 255));
    RECT local = { 0, 0, textW, textH };
    DrawTextW(maskDc, buf, -1, &local, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    GdiFlush();

    const uint32_t* mask = (const uint32_t*)maskBits;
    for (int y = 0; y < textH; ++y) {
        const int sy = padY + y;
        if (sy < 0 || sy >= winH) continue;
        for (int x = 0; x < textW; ++x) {
            const int sx = padX + x;
            if (sx < 0 || sx >= winW) continue;
            const uint32_t m = mask[y * textW + x];
            uint32_t peak = (m >> 16) & 0xFF;
            if (((m >> 8) & 0xFF) > peak) peak = (m >> 8) & 0xFF;
            if ((m & 0xFF) > peak) peak = m & 0xFF;
            if (peak == 0) continue;

            const float cov = (float)peak / 255.0f;
            const float inv = 1.0f - cov;
            uint32_t& dst = pixels[sy * winW + sx];
            const float dA = (float)((dst >> 24) & 0xFF);
            const float dR = (float)((dst >> 16) & 0xFF);
            const float dG = (float)((dst >> 8) & 0xFF);
            const float dB = (float)(dst & 0xFF);
            const float outA = 255.0f * cov + dA * inv;
            const float outR = 255.0f * pal.inkR * cov + dR * inv;
            const float outG = 255.0f * pal.inkG * cov + dG * inv;
            const float outB = 255.0f * pal.inkB * cov + dB * inv;
            dst = ((uint32_t)(outA + 0.5f) << 24) | ((uint32_t)(outR + 0.5f) << 16) |
                  ((uint32_t)(outG + 0.5f) << 8) | (uint32_t)(outB + 0.5f);
        }
    }

    SelectObject(maskDc, oldFont);
    SelectObject(maskDc, oldMaskBm);
    DeleteObject(maskBm);
    DeleteDC(maskDc);
    DeleteObject(hFont);
}

static void RenderHat(Pix& p, float x, float y, float scale, float cx, float headTopY,
                      float sway, HatStyle hat, const PresetPalette& pal, float spin, float t, float boost) {
    if (hat == HatStyle::None || hat == HatStyle::CatEars) return;
    const float hx = cx + sway * 1.9f;

    switch (hat) {
        case HatStyle::Sprout: {
            const float bx = cx + sway * 0.5f, by = headTopY + 3.0f;
            const float mx = bx + sway * 1.9f, my = headTopY - 5.2f;
            const float tx = bx + sway * 4.8f + 0.6f, ty = headTopY - 12.0f;
            const float dStem = fminf(SdCapsule(x, y, bx, by, mx, my, 1.5f), SdCapsule(x, y, mx, my, tx, ty, 1.25f));
            const float aL = -2.35f + sway * 0.28f, aR = -0.68f + sway * 0.28f;
            const float lbx = tx - 0.3f, lby = ty + 0.5f;
            const float rbx = tx + 0.5f, rby = ty + 0.5f;
            const float dLL = SdLeafVesica(x, y, lbx, lby, 12.0f, 3.8f, cosf(aL), sinf(aL), 0.9f);
            const float dLR = SdLeafVesica(x, y, rbx, rby, 9.8f, 3.1f, cosf(aR), sinf(aR), 0.8f);
            InkRim(p, fminf(dStem, fminf(dLL, dLR)), scale, pal, 1.6f);
            PaintRGB(p, dStem, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            PaintRGB(p, dLL, scale, pal.hatR, pal.hatG, pal.hatB);
            PaintRGB(p, dLR, scale, Lerp(pal.hatR, pal.hatTrimR, 0.35f), Lerp(pal.hatG, pal.hatTrimG, 0.35f), Lerp(pal.hatB, pal.hatTrimB, 0.35f));
            const float dVL = SdCapsule(x, y, lbx, lby, lbx + cosf(aL) * 8.8f, lby + sinf(aL) * 8.8f, 0.5f);
            const float dVR = SdCapsule(x, y, rbx, rby, rbx + cosf(aR) * 7.2f, rby + sinf(aR) * 7.2f, 0.45f);
            PaintRGB(p, fminf(dVL, dVR), scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB, 0.85f);
            const float dx = lbx + cosf(aL) * 10.6f, dy = lby + sinf(aL) * 10.6f;
            PaintRGB(p, SdCircle(x, y, dx, dy + 0.2f, 1.5f), scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            PaintRGB(p, SdCircle(x, y, dx - 0.45f, dy - 0.35f, 0.5f), scale, 1.0f, 1.0f, 1.0f, 0.9f);
            break;
        }

        case HatStyle::Beanie: {
            const float curve = ((x - hx) * (x - hx)) * 0.0046f;
            const float yCurved = y - curve;
            const float dDome = SdEllipse(x, yCurved, hx, headTopY + 1.5f, 32.5f, 16.5f);
            const float dCuff = SdRoundBox(x, yCurved, hx, headTopY + 6.0f, 31.8f, 5.2f, 3.6f);
            const float pomX = hx + sway * 2.5f;
            const float pomY = headTopY - 15.8f + sinf(t * 3.0f) * 0.45f - boost * 1.6f;
            const float ang = atan2f(y - pomY, x - pomX);
            const float dPom = SdCircle(x, y, pomX, pomY, 6.8f + boost * 0.7f)
                             + 0.65f * sinf(ang * 12.0f) * cosf(ang * 3.0f);

            InkRim(p, fminf(fminf(dDome, dCuff), dPom), scale, pal, 1.55f);

            const float domeLit = Clamp(0.58f - (x - hx) * 0.015f - (y - headTopY) * 0.025f, 0.0f, 1.0f);
            const float rib = 0.5f + 0.5f * cosf((x - hx) * 0.85f);
            const float knit = 0.5f + 0.5f * sinf((yCurved - headTopY) * 2.2f + cosf((x - hx) * 0.85f) * 1.1f);
            const float domeMix = rib * 0.34f + knit * 0.14f + (1.0f - domeLit) * 0.25f;
            Over(p, Lerp(pal.hatR, pal.hatShadeR, domeMix), Lerp(pal.hatG, pal.hatShadeG, domeMix),
                 Lerp(pal.hatB, pal.hatShadeB, domeMix), Cov(dDome, scale));
            PaintRGB(p, SdEllipse(x, yCurved, hx - 10.5f, headTopY - 5.5f, 10.5f, 3.4f),
                     scale, pal.glossR, pal.glossG, pal.glossB, 0.45f);

            PaintRGB(p, fmaxf(dDome, (yCurved - (headTopY + 1.6f))), scale, pal.inkR, pal.inkG, pal.inkB, 0.16f);

            const float cuffRib = 0.5f + 0.5f * cosf((x - hx) * 1.48f);
            const float cuffGrad = Clamp((yCurved - (headTopY + 0.8f)) / 10.5f, 0.0f, 1.0f);
            Over(p, Lerp(pal.hatTrimR, pal.hatShadeR, cuffRib * 0.28f + cuffGrad * 0.22f),
                 Lerp(pal.hatTrimG, pal.hatShadeG, cuffRib * 0.28f + cuffGrad * 0.22f),
                 Lerp(pal.hatTrimB, pal.hatShadeB, cuffRib * 0.28f + cuffGrad * 0.22f), Cov(dCuff, scale));
            const float dStitch = fabsf(SdRoundBox(x, yCurved, hx, headTopY + 6.0f, 29.0f, 2.9f, 2.3f)) - 0.5f;
            PaintRGB(p, dStitch, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB, 0.35f);

            const float pomShade = Clamp(0.5f - (x - pomX) * 0.06f - (y - pomY) * 0.06f, 0.0f, 1.0f);
            Over(p, Lerp(pal.hatShadeR, pal.hatTrimR, 0.55f + 0.45f * pomShade),
                 Lerp(pal.hatShadeG, pal.hatTrimG, 0.55f + 0.45f * pomShade),
                 Lerp(pal.hatShadeB, pal.hatTrimB, 0.55f + 0.45f * pomShade), Cov(dPom, scale));
            PaintRGB(p, SdCircle(x, y, pomX - 2.1f, pomY - 2.2f, 2.0f), scale, pal.glossR, pal.glossG, pal.glossB, 0.78f);
            break;
        }

        case HatStyle::Wizard: {
            const float p1x = hx + 2.0f + sway, p1y = headTopY - 13.0f;
            const float p2x = hx + 8.5f + sway * 2.2f, p2y = headTopY - 24.5f;
            const float p3x = hx + 18.0f + sway * 3.4f, p3y = headTopY - 28.5f + sinf(t * 1.7f) * 0.6f - boost * 2.0f;
            const float dCone = fminf(SdTaper(x, y, hx, headTopY + 2.0f, p1x, p1y, 14.0f, 9.8f),
                                fminf(SdTaper(x, y, p1x, p1y, p2x, p2y, 9.8f, 5.2f),
                                      SdTaper(x, y, p2x, p2y, p3x, p3y, 5.2f, 1.6f)));
            const float dBrim = SdEllipse(x, y, hx, headTopY + 5.8f, 38.0f, 5.6f);
            const float dBand = fmaxf(dCone, fabsf(y - (headTopY - 1.2f)) - 2.1f);
            const float dBuckle = fmaxf(dBand, fabsf(x - (hx + 2.0f)) - 3.6f);
            const float dMoonA = SdCircle(x, y, hx - 5.2f, headTopY - 9.0f, 4.1f);
            const float dMoonB = SdCircle(x, y, hx - 3.3f, headTopY - 10.2f, 3.4f);
            const float dMoon = fmaxf(fmaxf(dMoonA, -dMoonB), dCone + 0.7f);

            InkRim(p, fminf(dCone, dBrim), scale, pal, 1.6f);
            PaintRGB(p, dBrim, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            const float shadeAmt = 0.1f + 0.28f * Clamp((x - hx) / 16.0f, 0.0f, 1.0f);
            Over(p, Lerp(pal.hatR, pal.hatShadeR, shadeAmt), Lerp(pal.hatG, pal.hatShadeG, shadeAmt),
                 Lerp(pal.hatB, pal.hatShadeB, shadeAmt), Cov(dCone, scale));
            PaintRGB(p, dBand, scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            PaintRGB(p, dBuckle, scale, pal.glossR, pal.glossG, pal.glossB);
            PaintRGB(p, dMoon, scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            const float tw = 2.8f + 0.5f * sinf(t * 3.2f) + boost * 1.4f;
            PaintRGB(p, SdStar4(x, y, hx + 18.5f, headTopY - 15.0f, tw, 0.7f), scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            PaintRGB(p, SdStar4(x, y, hx - 17.5f, headTopY - 19.0f, 2.2f, 0.55f), scale, pal.glossR, pal.glossG, pal.glossB, 0.95f);
            break;
        }

        case HatStyle::Crown: {
            const float by0 = headTopY + 5.6f - boost * 3.0f;
            const float curveDrop = ((x - hx) * (x - hx)) * 0.0080f;
            const float yc = y - curveDrop;
            const float tilt = sway * 0.42f;
            const float spX[5] = { -18.2f, -9.2f, 0.0f, 9.2f, 18.2f };
            const float spH[5] = { 10.6f, 16.2f, 20.6f, 16.2f, 10.6f };

            const float dVelvet = SdEllipse(x, yc, hx, by0 - 4.5f, 15.8f, 9.8f);
            float dAll = SdRoundBox(x, yc, hx, by0, 22.0f, 4.2f, 2.6f);
            for (int i = 0; i < 5; ++i) {
                const float ax = hx + spX[i] * 0.90f;
                const float tx = hx + spX[i] + tilt * (float)(i - 2) * 0.45f;
                dAll = Smin(dAll, SdTaper(x, yc, ax, by0 - 1.5f, tx, by0 - spH[i], 4.6f, 1.9f), 1.6f);
            }
            float dPearls = 1e6f;
            for (int i = 0; i < 5; ++i) {
                const float tx = hx + spX[i] + tilt * (float)(i - 2) * 0.45f;
                const float ty = by0 - spH[i] - 0.6f;
                dPearls = fminf(dPearls, SdCircle(x, yc, tx, ty, (i == 2) ? 2.6f : 1.95f));
            }

            InkRim(p, fminf(fminf(dVelvet, dAll), dPearls), scale, pal, 1.5f);

            const float vLit = Clamp(0.55f - (y - by0) * 0.03f, 0.0f, 1.0f);
            Over(p, Lerp(pal.hatShadeR * 0.85f, pal.hatR, vLit * 0.65f),
                 Lerp(pal.hatShadeG * 0.85f, pal.hatG, vLit * 0.65f),
                 Lerp(pal.hatShadeB * 0.85f, pal.hatB, vLit * 0.65f), Cov(dVelvet, scale));

            const float lit = Clamp(0.5f - (x - hx) * 0.022f, 0.0f, 1.0f);
            const float sheen = expf(-((x - (hx - 6.5f)) * (x - (hx - 6.5f))) / 42.0f) * 0.45f;
            Over(p, Clamp(Lerp(pal.hatShadeR, pal.hatTrimR, lit) + sheen, 0.0f, 1.0f),
                 Clamp(Lerp(pal.hatShadeG, pal.hatTrimG, lit) + sheen, 0.0f, 1.0f),
                 Clamp(Lerp(pal.hatShadeB, pal.hatTrimB, lit) + sheen, 0.0f, 1.0f), Cov(dAll, scale));

            PaintRGB(p, fabsf(yc - (by0 - 2.6f)) - 0.55f, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB,
                     Cov(dAll, scale) * 0.65f);

            PaintRGB(p, dPearls, scale, pal.glossR, pal.glossG, pal.glossB);
            for (int i = 0; i < 5; ++i) {
                const float tx = hx + spX[i] + tilt * (float)(i - 2) * 0.45f;
                const float ty = by0 - spH[i] - 0.6f;
                PaintRGB(p, SdCircle(x, yc, tx - 0.55f, ty - 0.55f, 0.7f), scale, 1.0f, 1.0f, 1.0f, 0.9f);
            }

            for (int i = 0; i < 5; ++i) {
                const float gx = hx + spX[i] * 0.88f, gy = by0 + 0.1f + (spX[i] * spX[i]) * 0.0080f;
                const float gr = (i == 2) ? 2.6f : 1.85f;
                PaintRGB(p, SdCircle(x, y, gx, gy, gr + 0.7f), scale, pal.inkR, pal.inkG, pal.inkB, 0.6f);
                PaintRGB(p, SdCircle(x, y, gx, gy, gr), scale, pal.hatR, pal.hatG, pal.hatB);
                PaintRGB(p, SdCircle(x, y, gx - 0.55f, gy - 0.6f, gr * 0.36f), scale, 1.0f, 1.0f, 1.0f, 0.92f);
            }
            const float twinkle = 0.5f + 0.5f * sinf(t * 4.5f + boost * 6.0f);
            PaintRGB(p, SdStar4(x, yc, hx, by0 - 13.0f, 2.5f + boost * 1.6f, 0.65f), scale,
                     pal.glossR, pal.glossG, pal.glossB, 0.55f + 0.45f * twinkle);
            break;
        }

        case HatStyle::Beret: {
            const float tilt = -0.20f + sway * 0.022f;
            const float c = cosf(tilt), s = sinf(tilt);
            const float bcx = hx + 2.2f, bcy = headTopY + 2.0f;
            const float curve = ((x - hx) * (x - hx)) * 0.0042f;
            const float dBand = SdEllipse(x, y - curve, hx, headTopY + 5.8f, 28.0f, 4.4f);
            const float dDisk = SdRotatedEllipse(x, y, bcx, bcy - 1.8f, 32.0f, 10.6f, c, s);
            const float dPuff = SdRotatedEllipse(x, y, bcx + 3.4f, bcy - 5.4f, 21.5f, 6.8f, c, s);
            const float dBody = Smin(Smin(dDisk, dPuff, 3.8f), dBand, 2.2f);
            const float nubX = bcx + 3.8f + sway * 0.8f, nubY = bcy - 11.4f - boost * 1.1f;
            const float dNub = SdCapsule(x, y, nubX, nubY + 2.0f, nubX + 0.8f, nubY - 1.8f, 1.9f);

            InkRim(p, fminf(dBody, dNub), scale, pal, 1.55f);

            const float wool = 0.5f + 0.5f * sinf((x + y) * 1.6f) * cosf((x - y) * 1.2f);
            const float lit = Clamp(0.55f - (x - bcx) * 0.022f - (y - bcy) * 0.02f, 0.0f, 1.0f);
            Over(p, Lerp(pal.hatShadeR, pal.hatR, lit - wool * 0.08f),
                 Lerp(pal.hatShadeG, pal.hatG, lit - wool * 0.08f),
                 Lerp(pal.hatShadeB, pal.hatB, lit - wool * 0.08f), Cov(dBody, scale));

            const float dCrease = SdRotatedEllipse(x, y, bcx + 1.0f, bcy + 1.6f, 23.0f, 3.2f, c, s);
            PaintRGB(p, dCrease, scale, pal.inkR, pal.inkG, pal.inkB, Cov(dBody, scale) * 0.16f);

            PaintRGB(p, dBand, scale, pal.hatShadeR * 0.9f, pal.hatShadeG * 0.9f, pal.hatShadeB * 0.9f, 0.92f);
            PaintRGB(p, SdRotatedEllipse(x, y, bcx - 10.0f, bcy - 6.6f, 10.5f, 2.6f, c, s),
                     scale, pal.glossR, pal.glossG, pal.glossB, 0.48f);
            PaintRGB(p, dNub, scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            break;
        }

        case HatStyle::TopHat: {
            const float ox = hx + sway * 1.3f;
            const float base = headTopY - boost * 3.5f;
            const float dBrim = SdRoundBox(x, y, ox, base + 5.2f, 36.5f, 4.2f, 3.4f);
            const float dCyl = SdRoundBox(x, y, ox, base - 12.2f, 16.5f, 15.2f, 4.0f);
            const float dBand = SdRoundBox(x, y, ox, base - 1.8f, 17.0f, 3.0f, 1.0f);
            const float dBuckle = SdRoundBox(x, y, ox, base - 1.8f, 4.2f, 2.5f, 0.7f);
            const float dShineL = fmaxf(SdRoundBox(x, y, ox - 10.2f, base - 14.0f, 1.2f, 8.2f, 0.9f), dCyl + 0.6f);
            const float dShineR = fmaxf(SdRoundBox(x, y, ox - 5.8f, base - 16.5f, 0.7f, 4.2f, 0.6f), dCyl + 0.6f);
            InkRim(p, fminf(dBrim, dCyl), scale, pal, 1.6f);
            PaintRGB(p, dBrim, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            const float lit = Clamp((x - (ox - 16.5f)) / 33.0f, 0.0f, 1.0f);
            Over(p, Lerp(pal.hatShadeR, pal.hatR, lit), Lerp(pal.hatShadeG, pal.hatG, lit),
                 Lerp(pal.hatShadeB, pal.hatB, lit), Cov(dCyl, scale));
            PaintRGB(p, dShineL, scale, 1.0f, 1.0f, 1.0f, 0.55f);
            PaintRGB(p, dShineR, scale, 1.0f, 1.0f, 1.0f, 0.30f);
            PaintRGB(p, dBand, scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            PaintRGB(p, dBuckle, scale, pal.glossR, pal.glossG, pal.glossB);
            break;
        }

        case HatStyle::Halo: {
            const float hcx = hx + sway * 0.8f;
            const float hcy = headTopY - 14.5f + sinf(t * 2.0f) * 0.8f - boost * 2.4f;
            const float rx = 24.0f + boost * 2.8f, ry = 6.0f + boost * 0.7f;
            const float ringSdf = SdEllipse(x, y, hcx, hcy, rx, ry);
            const float ring = fabsf(ringSdf) - 1.8f;
            const float shimmer = 0.5f + 0.5f * cosf(atan2f((y - hcy) / ry, (x - hcx) / rx) - t * 2.8f);
            PaintRGB(p, fabsf(ringSdf) - 5.5f, scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB, 0.20f + 0.28f * boost);
            Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(ring - 1.0f, scale));
            Over(p, Lerp(pal.hatTrimR, 1.0f, shimmer * 0.65f), Lerp(pal.hatTrimG, 1.0f, shimmer * 0.65f),
                 Lerp(pal.hatTrimB, 1.0f, shimmer * 0.65f), Cov(ring, scale));
            const float a1 = t * 1.5f, a2 = a1 + kPi;
            PaintRGB(p, SdStar4(x, y, hcx + cosf(a1) * rx, hcy + sinf(a1) * ry, 1.8f + boost, 0.45f), scale, 1.0f, 1.0f, 1.0f, 0.95f);
            PaintRGB(p, SdStar4(x, y, hcx + cosf(a2) * rx, hcy + sinf(a2) * ry, 1.3f + boost * 0.7f, 0.35f), scale, pal.glossR, pal.glossG, pal.glossB, 0.8f);
            break;
        }

        case HatStyle::Propeller: {
            const float cy0 = headTopY + 5.6f - boost * 3.5f;
            const float curve = ((x - hx) * (x - hx)) * 0.0044f;
            const float yCurved = y - curve;
            const float dCap = SdEllipse(x, yCurved, hx, cy0, 30.8f, 13.0f);
            const float dVisor = SdRotatedEllipse(x, y, hx + 11.2f, cy0 + 4.8f, 16.5f, 3.6f, 0.985f, 0.17f);
            const float hubX = hx, hubY = cy0 - 15.8f;
            const float dPost = SdCapsule(x, y, hx, cy0 - 8.5f, hubX, hubY, 2.0f);
            const float c = cosf(spin), s = sinf(spin);
            const float L = 23.0f;
            const float b1 = SdTaper(x, y, hubX, hubY, hubX + c * L, hubY + s * 2.8f, 2.9f, 1.3f);
            const float b2 = SdTaper(x, y, hubX, hubY, hubX - c * L, hubY - s * 2.8f, 2.9f, 1.3f);
            const float dBlades = fminf(b1, b2);
            const float dSpinner = SdEllipse(x, y, hubX, hubY, 3.9f, 3.3f);

            InkRim(p, fminf(fminf(dCap, dVisor), fminf(dPost, dBlades)), scale, pal, 1.5f);

            PaintRGB(p, SdEllipse(x, y, hubX, hubY, L + 3.0f, 4.1f), scale,
                     pal.hatTrimR, pal.hatTrimG, pal.hatTrimB, 0.16f + 0.18f * boost);

            const float panX = x - hx;
            const float capFill = Cov(dCap, scale);
            if (capFill > 0.0f) {
                const bool altPanel = (fabsf(panX) > 10.5f && fabsf(panX) < 22.0f);
                const float rBase = altPanel ? pal.hatTrimR : pal.hatR;
                const float gBase = altPanel ? pal.hatTrimG : pal.hatG;
                const float bBase = altPanel ? pal.hatTrimB : pal.hatB;
                const float capLit = Clamp(0.55f - (yCurved - cy0) * 0.03f - panX * 0.01f, 0.0f, 1.0f);
                Over(p, Lerp(rBase * 0.80f, Clamp(rBase * 1.1f, 0.0f, 1.0f), capLit),
                     Lerp(gBase * 0.80f, Clamp(gBase * 1.1f, 0.0f, 1.0f), capLit),
                     Lerp(bBase * 0.80f, Clamp(bBase * 1.1f, 0.0f, 1.0f), capLit), capFill);
                const float seam = fminf(fabsf(fabsf(panX) - 10.5f), fabsf(fabsf(panX) - 22.0f)) - 0.5f;
                PaintRGB(p, seam, scale, pal.inkR, pal.inkG, pal.inkB, capFill * 0.25f);
                PaintRGB(p, SdEllipse(x, yCurved, hx - 9.0f, cy0 - 5.5f, 8.5f, 2.6f), scale, 1.0f, 1.0f, 1.0f, capFill * 0.35f);
            }

            PaintRGB(p, dVisor, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            PaintRGB(p, SdRotatedEllipse(x, y, hx + 11.2f, cy0 + 4.0f, 11.5f, 1.4f, 0.985f, 0.17f),
                     scale, pal.glossR, pal.glossG, pal.glossB, 0.42f);

            PaintRGB(p, dPost, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            const bool b1Front = s < 0.0f;
            PaintRGB(p, b1, scale, b1Front ? pal.hatTrimR : pal.hatShadeR,
                     b1Front ? pal.hatTrimG : pal.hatShadeG, b1Front ? pal.hatTrimB : pal.hatShadeB);
            PaintRGB(p, b2, scale, b1Front ? pal.hatShadeR : pal.hatTrimR,
                     b1Front ? pal.hatShadeG : pal.hatTrimG, b1Front ? pal.hatShadeB : pal.hatTrimB);
            PaintRGB(p, dSpinner, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            PaintRGB(p, SdCircle(x, y, hubX - 0.9f, hubY - 0.9f, 1.1f), scale, 1.0f, 1.0f, 1.0f, 0.88f);
            break;
        }

        case HatStyle::PartyHat: {
            const float bob = sinf(t * 6.0f) * 0.7f;
            const float bend = sway * 2.5f + 7.0f;
            const float mx = hx + bend * 0.42f, my = headTopY - 12.0f;
            const float tipX = hx + bend, tipY = headTopY - 28.0f - boost * 2.5f;
            const float dCone = fminf(SdTaper(x, y, hx, headTopY + 5.0f, mx, my, 19.0f, 10.8f),
                                      SdTaper(x, y, mx, my, tipX, tipY, 10.8f, 1.7f));
            const float pomY = tipY - 1.8f + bob;
            const float dPom = SdCircle(x, y, tipX, pomY, 4.6f + boost * 0.9f);
            const float dRim = SdEllipse(x, y, hx, headTopY + 4.8f, 20.0f, 3.0f);
            InkRim(p, fminf(dCone, dPom), scale, pal, 1.6f);
            PaintRGB(p, dCone, scale, pal.hatR, pal.hatG, pal.hatB);
            const float spiral = fabsf(fmodf((y - headTopY) * 0.55f + x * 0.35f + 30.0f, 7.0f) - 3.5f) - 1.3f;
            Over(p, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB, Cov(spiral, scale) * Cov(dCone, scale) * 0.92f);
            const float frill = 0.5f + 0.5f * cosf((x - hx) * 1.4f);
            Over(p, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB, Cov(dRim, scale) * (0.78f + 0.22f * frill));
            PaintRGB(p, dPom, scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB);
            PaintRGB(p, SdCircle(x, y, tipX - 1.4f, pomY - 1.4f, 1.4f), scale, 1.0f, 1.0f, 1.0f, 0.85f);
            break;
        }

        case HatStyle::Sakura: {
            const float fx = hx + 12.5f + sway * 1.1f;
            const float fy = headTopY + 1.5f + sinf(t * 2.2f) * 0.45f - boost * 1.8f;

            const float dLeaf1 = SdLeafVesica(x, y, fx - 2.0f, fy + 3.0f, 13.0f, 4.2f, cosf(2.65f), sinf(2.65f), 0.7f);
            const float dLeaf2 = SdLeafVesica(x, y, fx + 2.0f, fy + 2.5f, 12.0f, 3.8f, cosf(0.45f), sinf(0.45f), 0.7f);
            const float dLeaves = fminf(dLeaf1, dLeaf2);

            float dFlower = 1e6f;
            const float rot = -0.22f + sway * 0.08f + boost * 0.25f;
            for (int i = 0; i < 5; ++i) {
                const float a = rot + (float)i * (2.0f * kPi / 5.0f);
                const float ca = cosf(a), sa = sinf(a);
                const float px0 = fx + ca * 6.8f, py0 = fy + sa * 6.8f;
                const float dPetal = SdRotatedEllipse(x, y, px0, py0, 7.6f, 5.2f, ca, sa);
                const float dNotch = SdCircle(x, y, fx + ca * 14.2f, fy + sa * 14.2f, 2.3f);
                dFlower = fminf(dFlower, fmaxf(dPetal, -dNotch));
            }
            InkRim(p, fminf(dLeaves, dFlower), scale, pal, 1.45f);

            PaintRGB(p, dLeaf1, scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB);
            PaintRGB(p, dLeaf2, scale, Lerp(pal.hatShadeR, pal.hatR, 0.35f),
                     Lerp(pal.hatShadeG, pal.hatG, 0.35f),
                     Lerp(pal.hatShadeB, pal.hatB, 0.35f));

            const float dx = x - fx, dy = y - fy;
            const float dist = sqrtf(dx * dx + dy * dy);
            const float grad = Clamp(dist / 13.0f, 0.0f, 1.0f);
            Over(p,
                 Lerp(pal.hatR, Lerp(pal.hatTrimR, pal.glossR, 0.55f), grad),
                 Lerp(pal.hatG, Lerp(pal.hatTrimG, pal.glossG, 0.55f), grad),
                 Lerp(pal.hatB, Lerp(pal.hatTrimB, pal.glossB, 0.55f), grad),
                 Cov(dFlower, scale));

            PaintRGB(p, SdCircle(x, y, fx, fy, 3.2f), scale, pal.hatShadeR, pal.hatShadeG, pal.hatShadeB, 0.90f);
            for (int i = 0; i < 5; ++i) {
                const float a = rot + 0.31f + (float)i * (2.0f * kPi / 5.0f);
                const float sx = fx + cosf(a) * 4.4f, sy = fy + sinf(a) * 4.4f;
                PaintRGB(p, SdCapsule(x, y, fx, fy, sx, sy, 0.4f), scale, pal.hatTrimR, pal.hatTrimG, pal.hatTrimB, 0.92f);
                PaintRGB(p, SdCircle(x, y, sx, sy, 0.95f), scale, pal.glossR, pal.glossG, pal.glossB);
            }
            break;
        }

        default:
            break;
    }
}

// The creature's pivot is the top of the head (held at the cursor). From there the body is squished and
// stretched (jelly), the top half is stretched upward (neck), and the whole thing swings around the pivot.
static inline void CreatureScreen(float lx, float ly, float cx, float centerY, float jelly, float neck, float angle,
                                  float& outX, float& outY) {
    const float jx = cx + (lx - cx) * (1.0f - 0.5f * jelly);
    const float jy = centerY + (ly - centerY) * (1.0f + jelly);
    float nx = jx, ny = jy;
    if (jy < centerY) {
        nx = cx + (jx - cx) * (1.0f - 0.25f * neck);
        ny = centerY + (jy - centerY) * (1.0f + neck);
    }
    const float px = cx, py = centerY - 35.0f * (1.0f + jelly) * (1.0f + neck);
    const float dx = nx - px, dy = ny - py;
    const float c = cosf(angle), s = sinf(angle);
    outX = px + dx * c - dy * s;
    outY = py + dx * s + dy * c;
}

// Inverse of CreatureScreen: maps a screen-space sample back into the creature's rest frame.
// c and s are cos and sin of the swing angle, computed once per frame by the caller.
static inline void CreatureLocal(float x, float y, float cx, float centerY, float jelly, float neck,
                                 float c, float s, float& outX, float& outY) {
    const float pivotY = centerY - 35.0f * (1.0f + jelly) * (1.0f + neck);
    const float dx = x - cx, dy = y - pivotY;
    const float qx = cx + dx * c + dy * s;
    const float qy = pivotY - dx * s + dy * c;
    float nx = qx, ny = qy;
    if (qy < centerY) {
        nx = cx + (qx - cx) / (1.0f - 0.25f * neck);
        ny = centerY + (qy - centerY) / (1.0f + neck);
    }
    outX = cx + (nx - cx) / (1.0f - 0.5f * jelly);
    outY = centerY + (ny - centerY) / (1.0f + jelly);
}

static void RenderSurface(uint32_t* dst, int winW, int winH, float scale, const FrameState& st) {
    const PresetPalette pal = BuildEffectivePalette(st.cfg, st.presetId);
    constexpr float strokeW = 1.9f;
    const bool drawBody = st.bodyY < 180.0f;
    const bool drawHands = st.gripY < 140.0f;
    const bool catMode = st.hat == HatStyle::CatEars;

    memset(dst, 0, (size_t)winW * (size_t)winH * sizeof(uint32_t));
    if (!drawBody && !drawHands) return;

    const float cx = kCxBase + st.jitterX;
    const float headCy = st.bodyY + 6.0f;
    const float headTopY = headCy - 29.0f;
    constexpr float cosG = 0.91f, sinG = -0.41f;
    const float pivotY = st.bodyY + 34.0f;
    const float sqX = st.sqX, sqY = st.sqY;

    const float ox[2] = { cx - 16.0f + st.shiftX, cx + 16.0f + st.shiftX };
    const float oy = st.bodyY - 1.0f;
    const float mouthX = cx + st.shiftX * 0.92f, mouthY = oy + 8.0f;

    const float browAX[2] = { ox[0] + 6.8f, ox[1] - 6.8f };
    const float browBX[2] = { ox[0] - 6.8f, ox[1] + 6.8f };
    float browAY[2], browBY[2];
    for (int i = 0; i < 2; ++i) {
        float baseB = oy - st.orbRadius - 4.2f - st.archLift[i] * 4.4f;
        browAY[i] = baseB + st.archAngle[i] * 3.8f;
        browBY[i] = baseB - st.archAngle[i] * 2.1f;
    }

    const float bucketDropOffset = (1.0f - st.popcornAmt) * 26.0f;
    const float bcx = cx + 38.0f;
    const float bcy = st.bodyY + 13.0f + bucketDropOffset - st.popcornMunch * 1.1f;
    const float bucketHalfTop = 9.5f, bucketHalfBot = 6.8f, bucketHalfH = 6.8f;
    const float bucketTopY = bcy - bucketHalfH - 2.4f;

    const float restHandX[2] = { cx - 47.0f, cx + 47.0f };
    const float restHandY = st.gripY + 1.5f;
    float handX[2] = { restHandX[0], restHandX[1] };
    float handY[2] = { restHandY, restHandY };
    float handTilt[2] = { 0.0f, 0.0f };
    float handPivotDx[2] = { 0.0f, 0.0f };
    float handPivotDy[2] = { 0.0f, 0.0f };

    bool holdingPieceInHand = false;
    float pieceX = mouthX, pieceY = mouthY;

    if (drawBody && st.popcornAmt > 0.02f && st.popcornLeftGrab > 0.005f) {
        const float grab = SmoothStep01(st.popcornLeftGrab);
        const float reachX = bcx - 2.0f;
        const float reachY = bucketTopY - 2.0f;
        const float feedX = mouthX - 7.5f;
        const float feedY = mouthY + 6.5f;

        if (st.popcornPieceProg > 0.005f) {
            const float u = SmoothStep01(st.popcornPieceProg);
            const float arc = sinf(u * kPi) * 6.0f;
            const float targetX = Lerp(reachX, feedX, u);
            const float targetY = Lerp(reachY, feedY, u) - arc;
            handX[0] = Lerp(restHandX[0], targetX, grab);
            handY[0] = Lerp(restHandY, targetY, grab);
            if (st.popcornPieceHeld > 0.02f) {
                pieceX = Lerp(handX[0] + 2.2f, mouthX - 1.5f, u * 0.78f);
                pieceY = Lerp(handY[0] - 6.2f, mouthY + 0.5f, u * 0.85f);
                holdingPieceInHand = true;
            }
        } else {
            handX[0] = Lerp(restHandX[0], reachX, grab);
            handY[0] = Lerp(restHandY, reachY, grab);
        }
        handTilt[0] = -0.62f * grab;
    }

    if (drawHands && st.waveRightAmt > 0.01f) {
        const float wAmt = SmoothStep01(st.waveRightAmt);
        const float waveSwing = sinf(st.waveRightPhase * 8.5f);
        const float waveX = cx + 44.0f + waveSwing * 5.0f;
        const float waveY = st.bodyY - 12.0f - fabsf(waveSwing) * 3.5f;
        handX[1] = Lerp(restHandX[1], waveX, wAmt);
        handY[1] = Lerp(restHandY, waveY, wAmt);
        handTilt[1] = waveSwing * 0.34f * wAmt;
        handPivotDx[1] = -50.0f;
        handPivotDy[1] = 76.0f;
    }

    // Password covering: both hands move up over the eyes, palms toward his face.
    if (drawHands && st.coverAmt > 0.001f) {
        const float c = SmoothStep01(st.coverAmt);
        for (int h = 0; h < 2; ++h) {
            handX[h] = Lerp(handX[h], ox[h], c);
            handY[h] = Lerp(handY[h], oy - 1.0f, c);
            handTilt[h] *= (1.0f - c);
        }
    }

    const float z1t = st.sleepZPhase, z2t = z1t - floorf(z1t + 0.5f) + 0.5f;
    const float z1x = cx + 27.0f + sinf(z1t * 2.0f * kPi) * 2.5f + z1t * 9.0f, z1y = headTopY - 3.0f - z1t * 28.0f, z1a = st.sleepZAlpha * sinf(z1t * kPi);
    const float z2x = cx + 28.0f + sinf(z2t * 2.0f * kPi + 1.4f) * 2.5f + z2t * 10.0f, z2y = headTopY - 2.0f - z2t * 27.0f, z2a = st.sleepZAlpha * sinf(z2t * kPi);

    float handCX[2], handCY[2];
    for (int h = 0; h < 2; ++h) {
        CreatureScreen(handX[h], handY[h], cx, st.bodyY + 12.0f, st.jelly, st.neckStretch, st.swingAngle, handCX[h], handCY[h]);
        handCY[h] += 22.0f * (1.0f - cosf(st.swingAngle)) * 0.5f;
    }

    // The swing angle is the same for every pixel in the frame, so its sine and cosine are computed once here.
    const float swingC = cosf(st.swingAngle), swingS = sinf(st.swingAngle);

    auto toU8 = [](float v) -> uint32_t {
        int i = (int)(v * 255.0f + 0.5f);
        return (uint32_t)(i < 0 ? 0 : (i > 255 ? 255 : i));
    };

    for (int py = 0; py < winH; ++py) {
        const float yRow = ((float)py + 0.5f) / scale - kPadTop;
        const float edgeShade = st.previewCard ? 0.0f : Clamp((yRow - (kBaseH - 3.5f)) / 3.5f, 0.0f, 1.0f);

        for (int px = 0; px < winW; ++px) {
            float x = ((float)px + 0.5f) / scale - kPadX;
            float y = yRow;
            Pix p = { 0.0f, 0.0f, 0.0f, 0.0f };

            if (st.sp1Alpha > 0.01f) {
                float dSp1 = SdStar4(x, y, st.sp1LocalX, st.sp1LocalY, st.sp1Rad, st.sp1Rad * 0.24f);
                if (dSp1 < 1.8f) Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(dSp1, scale) * st.sp1Alpha);
            }
            if (st.sp2Alpha > 0.01f) {
                float dSp2 = SdStar4(x, y, st.sp2LocalX, st.sp2LocalY, st.sp2Rad, st.sp2Rad * 0.24f);
                if (dSp2 < 1.8f) Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(dSp2, scale) * st.sp2Alpha);
            }

            const float xs = x, ys = y;
            if (fabsf(st.swingAngle) > 1e-4f || st.neckStretch > 1e-4f || fabsf(st.jelly) > 1e-4f) {
                float cxl = x, cyl = y;
                CreatureLocal(x, y, cx, st.bodyY + 12.0f, st.jelly, st.neckStretch, swingC, swingS, cxl, cyl);
                x = cxl; y = cyl;
            }

            if (drawBody) {
                const float bx = cx + (x - cx) / sqX;
                const float by = pivotY + (y - pivotY) / sqY;

                const float dHead = SdEllipse(bx, by, cx, headCy, 36.0f, 29.0f);
                const float dEars = EarSdf(bx, by, cx, st.bodyY, catMode, st.time);
                const float dEarIn = EarInnerSdf(bx, by, cx, st.bodyY, catMode, st.time);
                const float dFeet = fminf(SdCircle(bx, by, cx - 19.0f, headCy + 6.0f, 18.0f),
                                          SdCircle(bx, by, cx + 19.0f, headCy + 6.0f, 18.0f));
                const float dBody = Smin(Smin(dHead, dFeet, 7.5f), dEars, catMode ? 5.2f : 5.0f);

                const float covOuter = Cov(dBody - strokeW, scale);
                if (covOuter > 0.0f) {
                    Over(p, pal.inkR, pal.inkG, pal.inkB, covOuter);
                    const float covFill = Cov(dBody, scale);
                    if (covFill > 0.0f) {
                        const float grad = Clamp((by - (headCy - 28.0f)) / 50.0f, 0.0f, 1.0f);
                        const float br = grad < 0.45f ? Lerp(pal.topR, pal.midR, grad / 0.45f) : Lerp(pal.midR, pal.botR, (grad - 0.45f) / 0.55f);
                        const float bg = grad < 0.45f ? Lerp(pal.topG, pal.midG, grad / 0.45f) : Lerp(pal.midG, pal.botG, (grad - 0.45f) / 0.55f);
                        const float bb = grad < 0.45f ? Lerp(pal.topB, pal.midB, grad / 0.45f) : Lerp(pal.midB, pal.botB, (grad - 0.45f) / 0.55f);
                        Over(p, br, bg, bb, covFill);

                        const float dGl = fminf(SdRotatedEllipse(bx, by, cx - 14.5f, headCy - 17.5f, 7.6f, 3.5f, cosG, sinG),
                                                SdCircle(bx, by, cx - 5.2f, headCy - 21.8f, 2.0f));
                        Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(dGl, scale) * covFill * 0.58f);
                        const float dSh = SdCircle(bx, by, cx + 18.0f, headCy + 12.0f, 2.4f);
                        Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(dSh, scale) * covFill * 0.28f);

                        Over(p, pal.earR, pal.earG, pal.earB, Cov(dEarIn, scale) * covFill * 0.88f);

                        if (st.blushAlpha > 0.01f) {
                            const float covB = Cov(fminf(SdEllipse(bx, by, ox[0] - 8.5f, oy + 9.8f, 6.2f, 3.3f),
                                                         SdEllipse(bx, by, ox[1] + 8.5f, oy + 9.8f, 6.2f, 3.3f)), scale);
                            if (covB > 0.0f) Over(p, pal.cheekR, pal.cheekG, pal.cheekB, covB * covFill * st.blushAlpha * 0.58f);
                            if (st.blushAlpha > 0.55f) {
                                const float hashAmt = (st.blushAlpha - 0.55f) / 0.45f;
                                const float dH = fminf(
                                    fminf(SdCapsule(bx, by, ox[0] - 10.8f, oy + 8.8f, ox[0] - 9.4f, oy + 10.8f, 0.55f),
                                          SdCapsule(bx, by, ox[0] - 7.8f, oy + 8.8f, ox[0] - 6.4f, oy + 10.8f, 0.55f)),
                                    fminf(SdCapsule(bx, by, ox[1] + 6.4f, oy + 10.8f, ox[1] + 7.8f, oy + 8.8f, 0.55f),
                                          SdCapsule(bx, by, ox[1] + 9.4f, oy + 10.8f, ox[1] + 10.8f, oy + 8.8f, 0.55f)));
                                Over(p, 0.96f, 0.42f, 0.52f, Cov(dH, scale) * covFill * hashAmt * 0.55f);
                            }
                        }
                    }
                }

                if (by < headTopY + 19.0f) {
                    RenderHat(p, bx, by, scale, cx, headTopY, st.hatSway, st.hat, pal, st.propPhase, st.time, st.hatBoost);
                }

                for (int i = 0; i < 2; ++i) {
                    const float ex = ox[i], ey = oy;
                    if (st.happySquint > 0.55f) {
                        const float cyArc = ey + 4.8f;
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(SdBottomArc(bx, 2.0f * cyArc - by, ex, cyArc, 7.2f, 1.08f, 1.95f), scale));
                    } else {
                        const float dOrb = SdCircle(bx, by, ex, ey, st.orbRadius);
                        const float cOuter = Cov(dOrb - 1.8f, scale);
                        if (cOuter > 0.0f) {
                            Over(p, pal.inkR, pal.inkG, pal.inkB, cOuter);
                            const float cSclera = Cov(dOrb, scale);
                            if (cSclera > 0.0f) {
                                Over(p, 0.98f, 0.99f, 0.98f, cSclera);
                                const float shadeY = Clamp((by - (ey - st.orbRadius)) / (2.0f * st.orbRadius), 0.0f, 1.0f);
                                Over(p, 0.78f, 0.86f, 0.80f, cSclera * shadeY * 0.25f);

                                if (st.spinAlpha > 0.01f) {
                                    const float dx = bx - ex, dy = by - ey, r = sqrtf(dx * dx + dy * dy);
                                    if (r < st.orbRadius - 0.9f) {
                                        const float ang = atan2f(dy, dx) + st.spinPhase * ((i == 0) ? 1.0f : -1.0f);
                                        const float tt = r / 3.2f - ang / (2.0f * kPi);
                                        const float dSp = fminf(fabsf(tt - floorf(tt + 0.5f)) * 3.2f - 0.85f, r - 1.15f);
                                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(dSp, scale) * cSclera * st.spinAlpha);
                                    }
                                }
                                if (st.spinAlpha < 0.99f) {
                                    const float pAmt = 1.0f - st.spinAlpha;
                                    const float dotX = ex + st.lookX[i] * 0.45f;
                                    const float dotY = ey + st.lookY[i] * 0.45f;
                                    if (st.appMood == AppMood::YouTube) {
                                        const float pr = fmaxf(8.2f, st.orbRadius * 0.68f);
                                        const float dPlay = SdRoundedTriangle(bx, by,
                                                                              dotX - pr * 0.52f, dotY - pr * 0.70f,
                                                                              dotX - pr * 0.52f, dotY + pr * 0.70f,
                                                                              dotX + pr * 0.80f, dotY,
                                                                              pr * 0.16f);
                                        const float cPlay = Cov(dPlay, scale) * cSclera * pAmt;
                                        if (cPlay > 0.0f) {
                                            Over(p, pal.irisR, pal.irisG, pal.irisB, cPlay);
                                            Over(p, 1.0f, 1.0f, 1.0f,
                                                 Cov(SdCircle(bx, by, dotX - pr * 0.22f, dotY - pr * 0.28f, 1.35f), scale) * cSclera * pAmt);
                                        }
                                    } else if (st.appMood == AppMood::Coding) {
                                        const float codeR = fmaxf(7.6f, st.orbRadius * 0.68f);
                                        const float dCode = SdCodeEye(bx, by, dotX, dotY, codeR);
                                        const float cCode = Cov(dCode, scale) * cSclera * pAmt;
                                        if (cCode > 0.0f) {
                                            Over(p, pal.irisR, pal.irisG, pal.irisB, cCode);
                                        }
                                    } else if (st.appMood == AppMood::Music) {
                                        const float beatScale = 1.0f + 0.14f * fabsf(sinf(st.time * 5.2f));
                                        const float noteR = fmaxf(7.4f, st.orbRadius * 0.66f) * beatScale;
                                        const float dNote = SdMusicNoteEye(bx, by, dotX, dotY, noteR);
                                        const float cNote = Cov(dNote, scale) * cSclera * pAmt;
                                        if (cNote > 0.0f) {
                                            Over(p, pal.irisR, pal.irisG, pal.irisB, cNote);
                                            Over(p, 1.0f, 1.0f, 1.0f,
                                                 Cov(SdCircle(bx, by, dotX - noteR * 0.22f, dotY + noteR * 0.32f, 1.0f), scale) * cSclera * pAmt * 0.8f);
                                        }
                                    } else if (st.appMood == AppMood::Chat) {
                                        const float unit = st.orbRadius * 0.27f;
                                        const float cLetter = Cov(LetterSdf(st.chatLetter, bx - dotX, by - dotY, unit), scale);
                                        const float cL = cLetter * cSclera * pAmt;
                                        if (cL > 0.0f) {
                                            Over(p, pal.irisR, pal.irisG, pal.irisB, cL);
                                        }
                                    } else {
                                        const float cDot = Cov(SdCircle(bx, by, dotX, dotY, st.dotRadius), scale) * cSclera * pAmt;
                                        if (cDot > 0.0f) {
                                            Over(p, pal.irisR, pal.irisG, pal.irisB, cDot);
                                            Over(p, pal.irisGlowR, pal.irisGlowG, pal.irisGlowB,
                                                 Cov(SdEllipse(bx, by, dotX, dotY + st.dotRadius * 0.52f, st.dotRadius * 0.66f, st.dotRadius * 0.32f), scale) * cDot * 0.52f);
                                            Over(p, 1.0f, 1.0f, 1.0f,
                                                 Cov(SdCircle(bx, by, dotX - st.dotRadius * 0.33f, dotY - st.dotRadius * 0.33f, fmaxf(1.3f, st.dotRadius * 0.34f)), scale) * cSclera * pAmt);
                                            Over(p, 1.0f, 1.0f, 1.0f,
                                                 Cov(SdCircle(bx, by, dotX + st.dotRadius * 0.38f, dotY + st.dotRadius * 0.42f, fmaxf(0.7f, st.dotRadius * 0.14f)), scale) * cSclera * pAmt * 0.8f);
                                        }
                                    }
                                }
                                const float s = (i == 0) ? -1.0f : 1.0f;
                                if (st.topLid[i] > 0.01f) {
                                    const float lidY = (ey - st.orbRadius) + 2.0f * st.orbRadius * st.topLid[i] - s * (bx - ex) * st.lidTilt[i];
                                    Over(p, pal.lidTopR, pal.lidTopG, pal.lidTopB, Cov(by - lidY, scale) * cSclera);
                                    Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(fabsf(by - lidY) - 1.0f, scale) * cSclera);
                                }
                                if (st.botLid[i] > 0.01f) {
                                    const float lidY = (ey + st.orbRadius) - 2.0f * st.orbRadius * st.botLid[i];
                                    Over(p, pal.lidBotR, pal.lidBotG, pal.lidBotB, Cov(lidY - by, scale) * cSclera);
                                    Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(fabsf(lidY - by) - 0.95f, scale) * cSclera);
                                }
                            }
                        }
                    }
                    Over(p, pal.inkR, pal.inkG, pal.inkB,
                         Cov(SdCapsule(bx, by, browAX[i], browAY[i], browBX[i], browBY[i], 1.6f), scale));
                }

                if (fabsf(bx - mouthX) < 9.5f && fabsf(by - mouthY) < 8.0f) {
                    if (st.mouthMode == 1) {
                        const float dO = SdEllipse(bx, by, mouthX, mouthY + 0.6f, 2.9f, 3.6f);
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(dO - 1.2f, scale));
                        Over(p, 0.92f, 0.44f, 0.54f, Cov(dO, scale));
                    } else if (st.mouthMode == 2) {
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(fabsf(SdCircle(bx, by, mouthX, mouthY + 0.3f, 1.9f)) - 0.85f, scale));
                    } else if (st.mouthMode == 3) {
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(SdCapsule(bx, by, mouthX - 3.6f, mouthY + 0.5f, mouthX + 3.6f, mouthY - 0.5f, 1.0f), scale));
                    } else if (st.mouthMode == 4) {
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(SdBottomArc(bx, by, mouthX, mouthY - 1.4f, 2.8f, 1.05f, 0.9f), scale));
                    } else if (st.mouthMode == 5) {
                        const float wx = Clamp(bx - mouthX, -4.8f, 4.8f);
                        const float wy = mouthY + 0.4f + sinf(wx * 0.95f + st.spinPhase * 0.45f) * 1.45f;
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(sqrtf((bx - (mouthX + wx)) * (bx - (mouthX + wx)) + (by - wy) * (by - wy)) - 0.95f, scale));
                    } else if (st.mouthMode == 6) {
                        const float dO = SdEllipse(bx, by, mouthX, mouthY + 0.8f, 2.8f, 4.0f);
                        Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(dO - 1.2f, scale));
                        Over(p, 0.98f, 0.50f, 0.60f, Cov(dO, scale));
                    } else {
                        Over(p, pal.inkR, pal.inkG, pal.inkB,
                             Cov(fminf(SdBottomArc(bx, by, mouthX - 2.6f, mouthY - 1.2f, 2.7f, 1.32f, 1.0f),
                                       SdBottomArc(bx, by, mouthX + 2.6f, mouthY - 1.2f, 2.7f, 1.32f, 1.0f)), scale));
                    }
                }
            }

            if (drawBody && st.sleepZAlpha > 0.02f) {
                if (z1a > 0.02f) {
                    const float dZ1 = SdLetterZ(x, y, z1x, z1y, 3.0f, 3.4f, 0.85f);
                    Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(dZ1 - 0.9f, scale) * z1a);
                    Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(dZ1, scale) * z1a);
                }
                if (z2a > 0.02f) {
                    const float dZ2 = SdLetterZ(x, y, z2x, z2y, 2.3f, 2.6f, 0.72f);
                    Over(p, pal.inkR, pal.inkG, pal.inkB, Cov(dZ2 - 0.8f, scale) * z2a);
                    Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(dZ2, scale) * z2a);
                }
            }

            if (drawBody && holdingPieceInHand && st.popcornAmt > 0.02f) {
                const float dPiece = SdCircle(x, y, pieceX, pieceY, 3.4f);
                InkRim(p, dPiece, scale, pal, 1.2f);
                PaintRGB(p, dPiece, scale, 1.0f, 0.95f, 0.64f, st.popcornAmt);
            }

            if (drawHands) {
                for (int h = 0; h < 2; ++h) {
                    const float hxc = handCX[h];
                    const float hy = handCY[h];
                    const float side = (h == 0) ? -1.0f : 1.0f;
                    const float dHand = SdHandShape(xs, ys, hxc, hy, side, handTilt[h], handPivotDx[h], handPivotDy[h]);
                    float lx = xs, ly = ys;
                    HandLocalPoint(xs, ys, hxc, hy, handTilt[h], handPivotDx[h], handPivotDy[h], lx, ly);
                    const float cOuter = Cov(dHand - 1.6f, scale);
                    if (cOuter > 0.0f) {
                        Over(p, pal.inkR, pal.inkG, pal.inkB, cOuter);
                        const float cFill = Cov(dHand, scale);
                        if (cFill > 0.0f) {
                            Over(p, pal.pawR, pal.pawG, pal.pawB, cFill);
                            const bool hideEatingPad = (st.coverAmt > 0.5f) ||
                                                       (h == 0 && st.popcornAmt > 0.02f && st.popcornLeftGrab > 0.02f);
                            if (!hideEatingPad) {
                                Over(p, pal.padR, pal.padG, pal.padB,
                                     Cov(SdEllipse(lx, ly, hxc, hy + 6.5f, 4.0f, 2.2f), scale) * cFill * 0.7f);
                            }
                            Over(p, 1.0f, 1.0f, 1.0f,
                                 Cov(SdCircle(lx, ly, hxc - 1.6f, hy + 0.2f, 1.0f), scale) * cFill * 0.35f);
                        }
                    }
                }
            }

            if (drawBody && st.popcornAmt > 0.02f) {
                const float dBucketA = SdTriangle(x, y,
                                                  bcx - bucketHalfTop, bcy - bucketHalfH,
                                                  bcx + bucketHalfTop, bcy - bucketHalfH,
                                                  bcx + bucketHalfBot, bcy + bucketHalfH);
                const float dBucketB = SdTriangle(x, y,
                                                  bcx - bucketHalfTop, bcy - bucketHalfH,
                                                  bcx + bucketHalfBot, bcy + bucketHalfH,
                                                  bcx - bucketHalfBot, bcy + bucketHalfH);
                const float dCup = fminf(dBucketA, dBucketB) - 1.1f;

                const float dKernels = fminf(
                    fminf(SdCircle(x, y, bcx - 5.8f, bcy - bucketHalfH - 1.4f, 2.9f),
                          SdCircle(x, y, bcx + 5.8f, bcy - bucketHalfH - 1.4f, 2.9f)),
                    fminf(SdCircle(x, y, bcx - 1.8f, bcy - bucketHalfH - 2.5f, 3.3f),
                          SdCircle(x, y, bcx + 2.6f, bcy - bucketHalfH - 2.1f, 3.1f))
                );

                const float pVis = st.popcornAmt;
                InkRim(p, fminf(dCup, dKernels), scale, pal, 1.3f);
                PaintRGB(p, dKernels, scale, 1.0f, 0.94f, 0.62f, pVis);
                const float stripe = fabsf(fmodf((x - bcx) + 24.0f, 6.6f) - 3.3f) - 1.4f;
                PaintRGB(p, dCup, scale, 0.86f, 0.14f, 0.20f, pVis);
                PaintRGB(p, fmaxf(dCup, stripe), scale, 0.99f, 0.96f, 0.85f, pVis);
            }

            for (int i = 0; i < kParticleCount; ++i) {
                const Particle& q = st.parts[i];
                if (!q.alive) continue;
                const float fade = Clamp(1.0f - q.age / q.life, 0.0f, 1.0f);
                const float d = SdStar4(x, y, q.x, q.y, q.size * (0.6f + 0.4f * fade), q.size * 0.26f);
                if (d < 2.0f) Over(p, pal.glossR, pal.glossG, pal.glossB, Cov(d, scale) * fade);
            }

            if (edgeShade > 0.0f && p.a > 0.0f) {
                const float dark = 1.0f - edgeShade * 0.24f;
                p.r *= dark; p.g *= dark; p.b *= dark;
            }
            if (st.alphaMul < 0.999f && p.a > 0.0f) {
                p.r *= st.alphaMul; p.g *= st.alphaMul; p.b *= st.alphaMul; p.a *= st.alphaMul;
            }
            dst[py * winW + px] = (toU8(p.a) << 24) | (toU8(p.r) << 16) | (toU8(p.g) << 8) | toU8(p.b);
        }
    }
}

static bool IsFullscreenForeground(const RECT& rcWork) {
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindowVisible(fg)) return false;
    wchar_t cls[64] = {};
    if (GetClassNameW(fg, cls, 64) > 0 &&
        (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
         wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) return false;
    RECT rcFg = {};
    if (!GetWindowRect(fg, &rcFg)) return false;
    POINT refPt = { rcWork.left + 10, rcWork.top + 10 };
    HMONITOR mon = MonitorFromPoint(refPt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {}; mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return false;
    bool coversMon = rcFg.left <= mi.rcMonitor.left && rcFg.top <= mi.rcMonitor.top &&
                     rcFg.right >= mi.rcMonitor.right && rcFg.bottom >= mi.rcMonitor.bottom - 2;
    if (!coversMon) return false;
    LONG style = GetWindowLongW(fg, GWL_STYLE);
    return (!(style & WS_CAPTION)) || (mi.rcWork.bottom < mi.rcMonitor.bottom && rcFg.bottom >= mi.rcMonitor.bottom - 2);
}

static int PickSpawnX(const RECT& rcWork, int winW, const POINT& cursor, float scale) {
    int width = rcWork.right - rcWork.left;
    int minX = rcWork.left + (int)(width * 0.12f);
    int maxX = rcWork.right - winW - (int)(width * 0.14f);
    if (maxX <= minX) return rcWork.left + (width - winW) / 2;
    int best = minX + (int)(Rand01() * (float)(maxX - minX));
    for (int i = 0; i < 8; ++i) {
        int cand = minX + (int)(Rand01() * (float)(maxX - minX));
        if (fabsf((float)cand + (float)winW * 0.5f - (float)cursor.x) >= 230.0f * scale) return cand;
        best = cand;
    }
    return best;
}

static int GetTaskbarAnchorY(const RECT& rcWork, int winH, float scale) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT rcTray = {};
    if (tray && IsWindowVisible(tray) && GetWindowRect(tray, &rcTray)) {
        int overlap = (int)(12.0f * scale);
        return rcTray.top + overlap - winH;
    }
    return rcWork.bottom - winH;
}

static double NowMs() {
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return (double)count.QuadPart * 1000.0 / (double)freq.QuadPart;
}

static float GetTaskbarDpiScale() {
    UINT dpi = 0;
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray) dpi = GetDpiForWindow(tray);
    if (dpi == 0) {
        HDC screenDc = GetDC(nullptr);
        dpi = screenDc ? (UINT)GetDeviceCaps(screenDc, LOGPIXELSX) : 96u;
        if (screenDc) ReleaseDC(nullptr, screenDc);
    }
    return Clamp((float)dpi / 96.0f, 0.85f, 2.5f);
}

struct DragState {
    bool dragging, dragStartRequest, dragReleaseRequest;
    LONG wheelDelta;   // Raw Input wheel total, read and cleared by the worker loop
    int winW, winH;
    const uint32_t* pixels;
};

static float PredictFallTime(float y, float vy, float floorY) {
    const float g = 920.0f, vmax = 560.0f, step = 1.0f / 120.0f;
    float t = 0.0f;
    for (int i = 0; i < 600; ++i) {
        vy += g * step;
        if (vy > vmax) vy = vmax;
        y += vy * step;
        t += step;
        if (y >= floorY) return t;
    }
    return 5.0f;
}

static SpinPlan MakeSpinPlan(float th0, float w0, float T, float thEnd) {
    SpinPlan p = {};
    p.a = th0; p.b = w0; p.T = fmaxf(T, 1e-3f); p.endAngle = thEnd; p.active = true;
    const float D = thEnd - th0 - w0 * p.T;
    const float T2 = p.T * p.T, T3 = T2 * p.T;
    p.d = -(2.0f * D + w0 * p.T) / T3;
    p.c = -(w0 + 3.0f * p.d * T2) / (2.0f * p.T);
    return p;
}

static void EvalSpinPlan(const SpinPlan& p, float t, float& th, float& w) {
    t = Clamp(t, 0.0f, p.T);
    th = p.a + p.b * t + p.c * t * t + p.d * t * t * t;
    w  = p.b + 2.0f * p.c * t + 3.0f * p.d * t * t;
}

// Precomputes the turn for the whole fall. It picks the upright landing (a whole number of turns) whose
// spin is closest to his current spin, rejecting any plan that reverses the spin direction or accelerates
// too hard. The turn is then followed exactly, so he lands upright without any sudden changes.
static SpinPlan PlanUprightTurn(float th0, float w0, float T) {
    // The turn must end exactly when he lands, so the plan uses the real remaining time.
    const float Tc = fmaxf(T, 0.15f);
    const float maxSpin = 4.0f;                 // rad/s: a calm turn, never a spin
    SpinPlan best = {};
    float bestScore = 1e9f;
    for (int n = -4; n <= 4; ++n) {
        const float endAngle = 6.2831853f * (float)n;
        SpinPlan p = MakeSpinPlan(th0, w0, Tc, endAngle);
        bool ok = true;
        float maxAcc = 0.0f, maxAbsW = 0.0f;
        float prevW = w0;
        const int steps = 24;
        for (int i = 1; i <= steps; ++i) {
            float th = 0.0f, w = 0.0f;
            EvalSpinPlan(p, Tc * (float)i / (float)steps, th, w);
            if (w0 > 0.05f && w < -0.05f) ok = false;
            if (w0 < -0.05f && w > 0.05f) ok = false;
            maxAcc = fmaxf(maxAcc, fabsf(w - prevW) / (Tc / (float)steps));
            maxAbsW = fmaxf(maxAbsW, fabsf(w));
            prevW = w;
        }
        if (!ok) continue;
        const float meanRate = (endAngle - th0) / Tc;
        const float score = fabsf(meanRate - w0) + 0.3f * maxAbsW + 4.0f * fmaxf(0.0f, maxAbsW - maxSpin) + 0.02f * maxAcc;
        if (score < bestScore) { bestScore = score; best = p; }
    }
    if (!best.active) best = MakeSpinPlan(th0, 0.0f, Tc, 0.0f);
    return best;
}

static LRESULT CALLBACK OverlayProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    DragState* ds = (DragState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    switch (msg) {
        case WM_NCHITTEST: {
            if (!ds || !ds->pixels || ds->winW <= 0 || ds->winH <= 0) return HTTRANSPARENT;
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            ScreenToClient(hwnd, &pt);
            if (pt.x < 0 || pt.y < 0 || pt.x >= ds->winW || pt.y >= ds->winH) return HTTRANSPARENT;
            uint8_t alpha = (uint8_t)((ds->pixels[pt.y * ds->winW + pt.x] >> 24) & 0xFF);
            return (alpha >= 24) ? HTCAPTION : HTTRANSPARENT;
        }
        case WM_NCLBUTTONDOWN:
            if (wParam == HTCAPTION && ds) {
                ds->dragStartRequest = true;
                SetCapture(hwnd);
                return 0;
            }
            break;
        case WM_LBUTTONUP:
        case WM_NCLBUTTONUP:
        case WM_CAPTURECHANGED:
            if (ds && ds->dragging) {
                ReleaseCapture();
                ds->dragReleaseRequest = true;
                return 0;
            }
            break;
        case WM_INPUT: {
            RAWINPUT ri = {};
            UINT size = sizeof(ri);
            if (ds && GetRawInputData((HRAWINPUT)lParam, RID_INPUT, &ri, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
                ri.header.dwType == RIM_TYPEMOUSE && (ri.data.mouse.usButtonFlags & RI_MOUSE_WHEEL)) {
                ds->wheelDelta += (LONG)(short)ri.data.mouse.usButtonData;
            }
            break;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        default:
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI WorkerProc(LPVOID) {
    // UI Automation is not created here. It is created on first use, only while Password Privacy is on (see EnsureUia).
    const HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool coInited = SUCCEEDED(coHr);

    srand((unsigned)(GetTickCount64() ^ (ULONGLONG)GetCurrentProcessId()));
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) {
        if (g_uia) { g_uia->Release(); g_uia = nullptr; }
        if (coInited) CoUninitialize();
        return 0;
    }

    HDC memDc = CreateCompatibleDC(nullptr);
    if (!memDc) {
        UnregisterClassW(kClassName, hInst);
        if (g_uia) { g_uia->Release(); g_uia = nullptr; }
        if (coInited) CoUninitialize();
        return 0;
    }

    ModConfig curCfg = SnapshotConfig();
    float dpiScale = GetTaskbarDpiScale();
    float scale = dpiScale * ((float)curCfg.scalePercent / 100.0f);
    int winW = (int)(kWinBaseW * scale + 0.5f), winH = (int)(kWinBaseH * scale + 0.5f);

    DragState ds = {};
    auto createSurface = [&](int w, int h, HBITMAP& outHbm, uint32_t*& outPix, HGDIOBJ& outPrev) -> bool {
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP hbm = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!hbm || !bits) { if (hbm) DeleteObject(hbm); return false; }
        outPrev = SelectObject(memDc, hbm); outHbm = hbm; outPix = (uint32_t*)bits;
        ds.winW = w; ds.winH = h; ds.pixels = outPix;
        return true;
    };

    HBITMAP hbm = nullptr; HGDIOBJ oldBm = nullptr; uint32_t* pixels = nullptr;
    if (!createSurface(winW, winH, hbm, pixels, oldBm)) {
        DeleteDC(memDc);
        UnregisterClassW(kClassName, hInst);
        if (g_uia) { g_uia->Release(); g_uia = nullptr; }
        if (coInited) CoUninitialize();
        return 0;
    }

    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kClassName, L"", WS_POPUP, 0, 0, winW, winH, nullptr, nullptr, hInst, nullptr);
    if (!hwnd) {
        SelectObject(memDc, oldBm); DeleteObject(hbm); DeleteDC(memDc);
        UnregisterClassW(kClassName, hInst);
        if (g_uia) { g_uia->Release(); g_uia = nullptr; }
        if (coInited) CoUninitialize();
        return 0;
    }
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)&ds);

    RAWINPUTDEVICE rid = { 0x01, 0x02, RIDEV_INPUTSINK, hwnd };
    const bool wheelRegistered = RegisterRawInputDevices(&rid, 1, sizeof(rid)) != FALSE;
    if (!wheelRegistered) Wh_Log(L"RegisterRawInputDevices failed; scroll reactions disabled");

    RECT rcWork = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
    POINT cur = {}; GetCursorPos(&cur); POINT prevCur = cur;

    int anchorY = GetTaskbarAnchorY(rcWork, (int)(kBaseH * scale + 0.5f), scale);
    int posX = PickSpawnX(rcWork, winW, cur, scale), posY = anchorY;
    float fPosX = (float)posX, fPosY = (float)posY, velX = 0.0f, velY = 0.0f;
    int prevDragPosX = posX, prevDragPosY = posY;
    bool shown = false;

    WorldSparkle sp1 = { 0, 0, 0, 0, 0.0f, 3.0f, false }, sp2 = { 0, 0, 0, 0, 1.8f, 2.3f, false };

    Phase phase = Phase::Dormant;
    float phaseTime = 0.0f, dormantWait = 0.6f, watchLimit = RandRange(28.0f, 46.0f), lowWait = RandRange(2.4f, 4.0f);
    bool doLowFirst = false;

    float bodyY = kYHidden, startBodyY = kYHidden, targetBodyY = kYFull, gripY = kHandHidden, startGripY = kHandHidden;
    float totalTime = 0.0f, previewCycleTimer = 0.0f;
    int previewPresetOffset = 0;
    float topmostTick = 0.0f, blinkTimer = RandRange(2.0f, 4.4f), blinkClock = -1.0f;
    bool doubleBlinkQueued = false;
    float appPollTimer = 0.0f;
    AppMood appMood = AppMood::Default;
    HWND fgNow = nullptr;
    HWND talkFg = nullptr;
    bool passwordFocused = false;
    float pwPollTimer = 0.0f;
    float smoothCover = 0.0f;

    float talkBurstTimer = RandRange(2.0f, 4.0f), talkActiveTimer = 0.0f, talkFlap = 0.0f, talkBob = 0.0f;
    int chatLetter = 0;
    float chatLetterTimer = 0.0f;

    float idleTimer = 0.0f, sleepAmt = 0.0f, sleepZPhase = 0.0f, wakeTimer = 0.0f;
    float welcomeWaveTimer = 0.0f, welcomeWavePhase = 0.0f;
    float lClickBurst = 0.0f, rClickBurst = 0.0f, spamMeter = 0.0f;
    float curiousTimer = 0.0f, dizzyTimer = 0.0f, spinEnergy = 0.0f, spinPhase = 0.0f, glanceTarget = 0.0f, glanceTimer = 0.8f;
    float petAmt = 0.0f, petSparkleCd = 0.0f, hoverPeekTimer = 0.0f;
    float scrollBounce = 0.0f, scrollBoost = 0.0f, typingAmt = 0.0f, enterHop = 0.0f;
    bool prevKeyDown[256] = {};
    float typingSparkleCd = 0.0f;

    float popcornAmt = 0.0f, popcornTimer = 0.4f, popcornMunch = 0.0f;
    float popcornReachAmt = 0.0f, popcornCarryAmt = 0.0f, popcornHoldAmt = 0.0f;
    bool popcornCycleActive = false;

    float prevVx = 0.0f, prevVy = 0.0f;
    bool hadFastVel = false, prevLDown = false, prevRDown = false;

    float smoothLookX[2] = {}, smoothLookY[2] = {}, smoothShiftX = 0.0f, smoothHatSway = 0.0f;
    float smoothOrbR = 11.8f, smoothDotR = 7.2f;
    float smoothTopLid[2] = {}, smoothBotLid[2] = {}, smoothLidTilt[2] = {}, smoothArchLift[2] = {}, smoothArchAngle[2] = {};
    float smoothSpinAlpha = 0.0f, smoothBlush = 0.42f;

    float sqX = 1.0f, sqY = 1.0f, svX = 0.0f, svY = 0.0f;
    float pendAngle = 0.0f, pendOmega = 0.0f, neckStretch = 0.0f, pendPrevVX = 0.0f, pendPrevVY = 0.0f;
    float pendAx = 0.0f, pendAy = 0.0f;
    float jelly = 0.0f, jellyVel = 0.0f;
    SpinPlan fallPlan = {};
    float fallClock = 0.0f;
    bool needFallPlan = false;
    float dragAmt = 0.0f;
    float wallSquish = 0.0f;   // 1 = just hit a side wall, fades out over a moment
    float calmTimer = 0.0f;    // after landing he ignores the cursor for a second
    Particle parts[kParticleCount] = {};
    float sparkleTimer = RandRange(0.6f, 1.4f);
    float yawnTimer = RandRange(20.0f, 40.0f), yawnTime = 0.0f;

    float propPhase = 0.0f;
    float hatBoost = 0.0f, lovePulse = 0.0f, bubbleTimer = 0.6f;
    int lClickStreak = 0;
    ULONGLONG lastLClickTick = 0;

    double lastFrameMs = NowMs();
    double nextFrameMs = 0.0;
    unsigned renderFrame = 0;

    for (;;) {
        const double nowMs = NowMs();
        const DWORD waitMs = nowMs >= nextFrameMs ? 0 : (DWORD)(nextFrameMs - nowMs + 0.999);
        if (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, waitMs, QS_ALLINPUT) == WAIT_OBJECT_0) break;

        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) goto cleanup;
            TranslateMessage(&msg); DispatchMessageW(&msg);
        }

        if (NowMs() < nextFrameMs) continue;
        nextFrameMs = NowMs() + ((phase == Phase::Dormant && !curCfg.previewMode) ? 80.0 : 18.0);

        curCfg = SnapshotConfig();

        {
            const float liveDpiScale = GetTaskbarDpiScale();
            const float liveScale = liveDpiScale * ((float)curCfg.scalePercent / 100.0f);
            const int liveW = (int)(kWinBaseW * liveScale + 0.5f), liveH = (int)(kWinBaseH * liveScale + 0.5f);
            if (liveW == winW && liveH == winH) {
                scale = liveScale; dpiScale = liveDpiScale;
            } else {
                HBITMAP newHbm = nullptr; uint32_t* newPixels = nullptr; HGDIOBJ prevBm = nullptr;
                if (createSurface(liveW, liveH, newHbm, newPixels, prevBm)) {
                    if (prevBm) DeleteObject(prevBm);
                    hbm = newHbm; pixels = newPixels;
                    winW = liveW; winH = liveH;
                    scale = liveScale; dpiScale = liveDpiScale;
                    shown = false;
                }
            }
        }

        const double frameNowMs = NowMs();
        float dt = Clamp((float)(frameNowMs - lastFrameMs) / 1000.0f, 0.001f, 0.05f);
        lastFrameMs = frameNowMs; totalTime += dt; phaseTime += dt;

        appPollTimer -= dt;
        if (appPollTimer <= 0.0f) {
            appMood = DetectForegroundAppMood(fgNow);
            if (fgNow != talkFg) {
                talkFg = fgNow;
                talkActiveTimer = 0.0f;
                talkBurstTimer = RandRange(2.0f, 4.0f);
            }
            appPollTimer = 0.2f;
        }

        SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
        anchorY = GetTaskbarAnchorY(rcWork, (int)(kBaseH * scale + 0.5f), scale);
        bool fullScreen = !curCfg.previewMode && phase != Phase::Dragging && phase != Phase::Falling && IsFullscreenForeground(rcWork);

        // Password privacy. Off: nothing is queried and the UI Automation client is released.
        // On: checked every 200 ms, only while he is out and not fullscreen, and never for a hung app.
        pwPollTimer -= dt;
        if (!curCfg.passwordPrivacy) {
            passwordFocused = false;
            ReleaseUia();
        } else if (phase == Phase::Active && !fullScreen) {
            if (pwPollTimer <= 0.0f) {
                pwPollTimer = 0.2f;
                EnsureUia();
                const HWND pwFg = GetForegroundWindow();
                passwordFocused = (pwFg != nullptr) && !::IsHungAppWindow(pwFg) && IsPasswordFieldFocused();
            }
        } else {
            passwordFocused = false;
        }

        const bool netflixPopcornActive = (appMood == AppMood::Netflix && !fullScreen && !curCfg.previewMode);
        if (netflixPopcornActive) {
            idleTimer = 0.0f;
            if (phase == Phase::Dormant || phase == Phase::Retreating) {
                if (phase == Phase::Dormant) {
                    posX = PickSpawnX(rcWork, winW, cur, scale); posY = anchorY;
                    fPosX = (float)posX; fPosY = (float)posY;
                    bodyY = kYHidden; gripY = kHandHidden;
                }
                startBodyY = bodyY; startGripY = gripY; targetBodyY = kYFull;
                phase = Phase::Emerging; phaseTime = 0.0f;
            }
            popcornAmt = Lerp(popcornAmt, 1.0f, Clamp(dt * 7.0f, 0.0f, 1.0f));
            if (phase == Phase::Active) {
                if (!popcornCycleActive) {
                    popcornTimer -= dt;
                    popcornReachAmt = Lerp(popcornReachAmt, 0.0f, Clamp(dt * 5.5f, 0.0f, 1.0f));
                    popcornCarryAmt = Lerp(popcornCarryAmt, 0.0f, Clamp(dt * 6.5f, 0.0f, 1.0f));
                    popcornHoldAmt = Lerp(popcornHoldAmt, 0.0f, Clamp(dt * 12.0f, 0.0f, 1.0f));
                    if (popcornTimer <= 0.0f) {
                        popcornCycleActive = true;
                        popcornTimer = RandRange(1.25f, 2.0f);
                    }
                } else {
                    popcornReachAmt = Lerp(popcornReachAmt, 1.0f, Clamp(dt * 5.2f, 0.0f, 1.0f));
                    if (popcornReachAmt > 0.72f) {
                        popcornCarryAmt = Lerp(popcornCarryAmt, 1.0f, Clamp(dt * 4.4f, 0.0f, 1.0f));
                        popcornHoldAmt = Lerp(popcornHoldAmt, 1.0f, Clamp(dt * 9.0f, 0.0f, 1.0f));
                    }
                    if (popcornCarryAmt >= 0.94f) {
                        popcornCycleActive = false;
                        popcornHoldAmt = 0.0f;
                        popcornMunch = 1.0f;
                        sqX = 1.06f; sqY = 0.94f;
                        if (curCfg.sparkles) SpawnParticle(parts, 1, kCxBase, bodyY + 4.0f, 24.0f);
                    }
                }
            }
        } else {
            popcornAmt = Lerp(popcornAmt, 0.0f, Clamp(dt * 11.0f, 0.0f, 1.0f));
            popcornReachAmt = Lerp(popcornReachAmt, 0.0f, Clamp(dt * 8.0f, 0.0f, 1.0f));
            popcornCarryAmt = Lerp(popcornCarryAmt, 0.0f, Clamp(dt * 8.0f, 0.0f, 1.0f));
            popcornHoldAmt = Lerp(popcornHoldAmt, 0.0f, Clamp(dt * 12.0f, 0.0f, 1.0f));
            popcornCycleActive = false;
        }
        popcornMunch = fmaxf(0.0f, popcornMunch - dt * 3.2f);

        {
            const float k = 180.0f, damp = 13.0f;
            svX += ((1.0f - sqX) * k - svX * damp) * dt; sqX += svX * dt;
            svY += ((1.0f - sqY) * k - svY * damp) * dt; sqY += svY * dt;
            sqX = Clamp(sqX, 0.65f, 1.35f); sqY = Clamp(sqY, 0.65f, 1.35f);
            wallSquish = fmaxf(0.0f, wallSquish - dt * 3.0f);
            calmTimer = fmaxf(0.0f, calmTimer - dt);
        }

        if (ds.dragStartRequest) {
            ds.dragStartRequest = false;
            ds.dragging = true;
            prevDragPosX = posX; prevDragPosY = posY;
            velX = 0.0f; velY = 0.0f;
            phase = Phase::Dragging; phaseTime = 0.0f;
        }
        if (ds.dragReleaseRequest) {
            ds.dragReleaseRequest = false;
            ds.dragging = false;
            fPosX = (float)posX; fPosY = (float)posY;

            // Keep the swing sane however much he was spun: the angle is wrapped so he always turns
            // back upright the short way, and the spin rate used for the kick and the turn is limited.
            pendAngle = WrapTurn(pendAngle);
            pendOmega = Clamp(pendOmega, -5.0f, 5.0f);

            // Throw: keep the cursor's velocity (its exact direction and speed) plus the swing's
            // centrifugal kick. Fast releases fly along the cursor's direction; slow ones just drop.
            velX = Clamp(velX + 36.0f * scale * pendOmega * cosf(pendAngle), -1400.0f, 1400.0f);
            velY = Clamp(velY - 36.0f * scale * pendOmega * sinf(pendAngle), -1400.0f, 1400.0f);
            const float throwSpeed = sqrtf(velX * velX + velY * velY);

            if (throwSpeed > 35.0f) {
                // Launched: flies, falls with gravity, turns upright, and squishes once on landing.
                phase = Phase::Falling; phaseTime = 0.0f;
                needFallPlan = true;
                const float speedRatio = Clamp((throwSpeed - 35.0f) / 900.0f, 0.0f, 1.0f);
                sqX = 1.0f - 0.10f * speedRatio;
                sqY = 1.0f + 0.14f * speedRatio;
                if (curCfg.sparkles) SpawnParticle(parts, 3 + (int)(speedRatio * 5.0f), kCxBase, bodyY + 12.0f, 55.0f + speedRatio * 65.0f);
            } else {
                // Gentle release: straight drop, no sideways movement.
                velX = 0.0f;
                velY = Clamp(velY, 0.0f, 420.0f);
                if (fPosY >= (float)anchorY - 40.0f * scale) {
                    // Released at the taskbar: settle straight onto it.
                    fPosY = (float)anchorY; posY = anchorY;
                    velY = 0.0f;
                    sqX = 1.14f; sqY = 0.86f;
                    phase = Phase::Active; phaseTime = 0.0f;
                    calmTimer = 1.0f;
                    if (curCfg.sparkles) SpawnParticle(parts, 3, kCxBase, kYFull + 24.0f, 48.0f);
                } else {
                    phase = Phase::Falling; phaseTime = 0.0f;
                    needFallPlan = true;
                }
            }
        }

        const LONG wDelta = ds.wheelDelta;
        ds.wheelDelta = 0;
        if (wDelta != 0) {
            if (idleTimer >= 300.0f) {
                welcomeWaveTimer = 2.6f;
                welcomeWavePhase = 0.0f;
            }
            idleTimer = 0.0f;
            if (sleepAmt > 0.4f) wakeTimer = 0.55f;
            const float dir = (wDelta > 0) ? -1.0f : 1.0f;
            scrollBounce = Clamp(scrollBounce + dir * 4.5f, -9.0f, 9.0f);
            scrollBoost = Clamp(scrollBoost + 0.55f, 0.0f, 2.2f);
            sqX = (wDelta > 0) ? 0.92f : 1.10f;
            sqY = (wDelta > 0) ? 1.10f : 0.91f;
            if (curCfg.sparkles && phase == Phase::Active) {
                SpawnParticle(parts, 1, kCxBase + RandRange(-20.0f, 20.0f), bodyY - 22.0f, 44.0f);
            }
        }
        scrollBounce = Lerp(scrollBounce, 0.0f, Clamp(dt * 9.0f, 0.0f, 1.0f));
        scrollBoost = fmaxf(0.0f, scrollBoost - dt * 1.4f);

        bool typedNow = false;
        bool enterNow = false;
        for (int vk = 0x30; vk <= 0x5A; ++vk) {
            bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
            if (down && !prevKeyDown[vk]) typedNow = true;
            prevKeyDown[vk] = down;
        }
        {
            bool spDown = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
            if (spDown && !prevKeyDown[VK_SPACE]) typedNow = true;
            prevKeyDown[VK_SPACE] = spDown;

            bool entDown = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;
            if (entDown && !prevKeyDown[VK_RETURN]) { typedNow = true; enterNow = true; }
            prevKeyDown[VK_RETURN] = entDown;
        }
        if (typedNow) {
            if (idleTimer >= 300.0f) {
                welcomeWaveTimer = 2.6f;
                welcomeWavePhase = 0.0f;
            }
            idleTimer = 0.0f;
            if (sleepAmt > 0.45f) wakeTimer = 0.55f;
            typingAmt = Clamp(typingAmt + 0.35f, 0.0f, 1.0f);
            sqX = 1.05f; sqY = 0.95f;
            if (enterNow) {
                enterHop = 1.0f;
                sqX = 0.92f; sqY = 1.12f;
                if (curCfg.sparkles && phase == Phase::Active) SpawnParticle(parts, 2, kCxBase, bodyY - 24.0f, 58.0f);
            } else if (curCfg.sparkles && phase == Phase::Active && typingSparkleCd <= 0.0f) {
                SpawnParticle(parts, 1, kCxBase + RandRange(-24.0f, 24.0f), bodyY - 18.0f, 32.0f);
                typingSparkleCd = (appMood == AppMood::Coding) ? 0.30f : 0.55f;
            }
        }
        typingAmt = fmaxf(0.0f, typingAmt - dt * 1.1f);
        enterHop = fmaxf(0.0f, enterHop - dt * 2.6f);
        typingSparkleCd = fmaxf(0.0f, typingSparkleCd - dt);

        GetCursorPos(&cur);
        float vx = (float)(cur.x - prevCur.x) / dt, vy = (float)(cur.y - prevCur.y) / dt;
        float speed = sqrtf(vx * vx + vy * vy);
        bool moved = abs(cur.x - prevCur.x) > 1 || abs(cur.y - prevCur.y) > 1;
        if (moved) {
            if (idleTimer >= 300.0f) {
                welcomeWaveTimer = 2.6f;
                welcomeWavePhase = 0.0f;
            }
            if (sleepAmt > 0.45f) wakeTimer = 0.65f;
            idleTimer = 0.0f;
        } else {
            idleTimer += dt;
        }

        if (welcomeWaveTimer > 0.0f) {
            welcomeWaveTimer = fmaxf(0.0f, welcomeWaveTimer - dt);
            welcomeWavePhase += dt;
        }

        {
            const float headScreenX = (float)posX + kCxBase * scale;
            const float headTopScreenY = (float)posY + (bodyY - 22.0f) * scale;
            const bool overHead = fabsf((float)cur.x - headScreenX) < 38.0f * scale &&
                                  fabsf((float)cur.y - headTopScreenY) < 28.0f * scale;
            if (phase == Phase::Active && overHead && moved && fabsf(vx) > 45.0f && fabsf(vx) < 900.0f) {
                petAmt = Clamp(petAmt + dt * 3.8f, 0.0f, 1.0f);
                petSparkleCd -= dt;
                if (curCfg.sparkles && petSparkleCd <= 0.0f) {
                    SpawnParticle(parts, 2, kCxBase + RandRange(-18.0f, 18.0f), bodyY - 26.0f, 42.0f);
                    petSparkleCd = 0.26f;
                }
            } else {
                petAmt = fmaxf(0.0f, petAmt - dt * 1.9f);
                petSparkleCd = fmaxf(0.0f, petSparkleCd - dt);
            }
        }

        const bool nearTaskbarEdge = fabsf((float)cur.x - ((float)posX + kCxBase * scale)) < 78.0f * scale &&
                                     (float)cur.y >= (float)rcWork.bottom - 58.0f * scale &&
                                     (float)cur.y <= (float)rcWork.bottom + 8.0f * scale;
        if (phase == Phase::Active && nearTaskbarEdge && petAmt < 0.05f && sleepAmt < 0.35f) {
            hoverPeekTimer = Clamp(hoverPeekTimer + dt * 2.5f, 0.0f, 1.0f);
            curiousTimer = fmaxf(curiousTimer, 0.25f);
        } else {
            hoverPeekTimer = fmaxf(0.0f, hoverPeekTimer - dt * 2.0f);
        }

        const float musicSpin = (appMood == AppMood::Music) ? (6.5f + 4.5f * fabsf(sinf(totalTime * 5.2f))) : 0.0f;
        propPhase += dt * (7.0f + fminf(speed * 0.004f, 10.0f) + hatBoost * 18.0f + petAmt * 6.0f + scrollBoost * 14.0f + typingAmt * 3.5f + musicSpin);

        spinEnergy = fmaxf(0.0f, spinEnergy - dt * 2.1f);
        if (speed > 430.0f) {
            if (hadFastVel) {
                float pSpd = sqrtf(prevVx * prevVx + prevVy * prevVy);
                if (pSpd > 260.0f) spinEnergy += acosf(Clamp((vx * prevVx + vy * prevVy) / (speed * pSpd), -1.0f, 1.0f)) * 0.28f;
            }
            prevVx = vx; prevVy = vy; hadFastVel = true;
        } else hadFastVel = false;
        if (spinEnergy >= 3.1f && phase == Phase::Active && dizzyTimer <= 0.0f) { dizzyTimer = 2.5f; spinEnergy = 0.0f; }
        prevCur = cur;

        const bool buttonsSwapped = GetSystemMetrics(SM_SWAPBUTTON) != 0;
        bool lDown = (GetAsyncKeyState(buttonsSwapped ? VK_RBUTTON : VK_LBUTTON) & 0x8000) != 0;
        bool rDown = (GetAsyncKeyState(buttonsSwapped ? VK_LBUTTON : VK_RBUTTON) & 0x8000) != 0;
        lClickBurst = fmaxf(0.0f, lClickBurst - dt * 2.4f);
        rClickBurst = fmaxf(0.0f, rClickBurst - dt * 2.4f);
        spamMeter = fmaxf(0.0f, spamMeter - dt * 0.85f);
        if (lDown && !prevLDown) {
            const ULONGLONG clickNow = GetTickCount64();
            lClickStreak = (clickNow - lastLClickTick < 420) ? lClickStreak + 1 : 1;
            lastLClickTick = clickNow;

            lClickBurst = fminf(1.5f, lClickBurst + 0.85f);
            spamMeter += 0.35f;
            sqX = 1.12f; sqY = 0.88f;
            if (curCfg.sparkles) SpawnParticle(parts, 3, kCxBase, bodyY - 20.0f, 70.0f);

            if (curCfg.specialActions) {
                if (lClickStreak == 2) lovePulse = 1.0f;
                if (lClickStreak >= 3) {
                    lClickStreak = 0;
                    hatBoost = 1.0f;
                    if (curCfg.sparkles) SpawnParticle(parts, kParticleCount, kCxBase, bodyY - 26.0f, 130.0f);
                    switch (curCfg.hat) {
                        case HatStyle::PartyHat:  if (curCfg.sparkles) SpawnParticle(parts, kParticleCount, kCxBase, bodyY - 36.0f, 170.0f); break;
                        case HatStyle::Halo:      wakeTimer = 0.65f; break;
                        case HatStyle::Propeller: propPhase += 6.0f; break;
                        case HatStyle::Wizard:    sqX = 1.15f; sqY = 0.85f; break;
                        case HatStyle::Sakura:    if (curCfg.sparkles) SpawnParticle(parts, kParticleCount, kCxBase, bodyY - 30.0f, 90.0f); break;
                        default: break;
                    }
                    switch (curCfg.presetId) {
                        case 0: wakeTimer = 0.65f; break;
                        case 3: lovePulse = 1.0f; break;
                        case 4: if (curCfg.sparkles) SpawnParticle(parts, kParticleCount, kCxBase, bodyY, 60.0f); break;
                        case 8: bubbleTimer = 0.0f; break;
                        default: break;
                    }
                }
            }
        }
        if (rDown && !prevRDown) {
            rClickBurst = fminf(1.5f, rClickBurst + 0.95f);
            curiousTimer = 1.2f;
            spamMeter += 0.35f;
            sqX = 0.94f; sqY = 1.08f;
            if (curCfg.sparkles) SpawnParticle(parts, 2, kCxBase, bodyY - 20.0f, 60.0f);
        }
        if (spamMeter >= 2.2f && dizzyTimer <= 0.0f) {
            dizzyTimer = 2.0f;
            spamMeter = 0.0f;
        }
        prevLDown = lDown; prevRDown = rDown;

        if (wakeTimer > 0.0f) wakeTimer = fmaxf(0.0f, wakeTimer - dt);
        if (curiousTimer > 0.0f) curiousTimer = fmaxf(0.0f, curiousTimer - dt);
        if (dizzyTimer > 0.0f) { dizzyTimer = fmaxf(0.0f, dizzyTimer - dt); spinPhase += dt * 11.5f; }
        hatBoost = fmaxf(0.0f, hatBoost - dt * 0.9f);
        lovePulse = fmaxf(0.0f, lovePulse - dt * 1.6f);

        if (curCfg.sparkles && phase == Phase::Active && sleepAmt < 0.3f) {
            sparkleTimer -= dt;
            if (sparkleTimer <= 0.0f) {
                SpawnParticle(parts, 1, kCxBase + RandRange(-30.0f, 30.0f), bodyY - RandRange(12.0f, 30.0f), 20.0f);
                sparkleTimer = RandRange(0.8f, 1.8f);
            }
        }
        if (curCfg.specialActions && curCfg.presetId == 8 && phase == Phase::Active) {
            bubbleTimer -= dt;
            if (bubbleTimer <= 0.0f) {
                if (curCfg.sparkles) SpawnParticle(parts, 1, kCxBase + RandRange(-22.0f, 22.0f), bodyY + 14.0f, 22.0f);
                bubbleTimer = RandRange(0.7f, 1.4f);
            }
        }
        if (curCfg.idleAntics && phase == Phase::Active && sleepAmt < 0.2f && !wakeTimer && dizzyTimer <= 0.0f && !netflixPopcornActive) {
            if (yawnTime <= 0.0f) {
                yawnTimer -= dt;
                if (yawnTimer <= 0.0f) {
                    yawnTime = 1.7f;
                    yawnTimer = RandRange(25.0f, 50.0f);
                    sqX = 0.96f; sqY = 1.06f;
                }
            }
        }
        if (yawnTime > 0.0f) yawnTime = fmaxf(0.0f, yawnTime - dt);

        if (appMood == AppMood::Chat && !fullScreen && !curCfg.previewMode) {
            chatLetterTimer += dt;
            if (chatLetterTimer >= 0.6f) {
                chatLetterTimer = 0.0f;
                chatLetter = (chatLetter + 1) % 26;
            }
        } else {
            chatLetterTimer = 0.0f;
            chatLetter = 0;
        }

        {
            const bool talkMood = (appMood == AppMood::Web) && !curCfg.previewMode && !fullScreen;
            const bool canTalk = talkMood && phase == Phase::Active && sleepAmt < 0.3f && dizzyTimer <= 0.0f && !netflixPopcornActive;
            if (canTalk) {
                talkBurstTimer -= dt;
                if (talkActiveTimer <= 0.0f && talkBurstTimer <= 0.0f) {
                    talkActiveTimer = RandRange(1.0f, 1.6f);
                    talkBurstTimer = RandRange(10.0f, 16.0f);
                }
                if (talkActiveTimer > 0.0f) {
                    talkActiveTimer -= dt;
                    talkFlap += dt;
                }
            } else {
                talkActiveTimer = 0.0f;
            }
        }
        const bool talkingNow = talkActiveTimer > 0.0f;
        const bool talkOpenNow = talkingNow && fmodf(talkFlap * 5.0f, 1.0f) < 0.5f;
        talkBob = talkingNow ? -fabsf(sinf(talkFlap * 5.0f * kPi)) * 1.6f : 0.0f;

        for (int i = 0; i < kParticleCount; ++i) {
            Particle& q = parts[i];
            if (!q.alive) continue;
            q.age += dt;
            q.x += q.vx * dt;
            q.y += q.vy * dt;
            q.vy += 34.0f * dt;
            q.vx *= (1.0f - 2.0f * dt);
            if (q.age >= q.life) q.alive = false;
        }

        if (fullScreen && phase != Phase::Dormant && phase != Phase::Retreating) {
            phase = Phase::Retreating; phaseTime = 0.0f; startBodyY = bodyY; startGripY = gripY;
        }

        float headCenterScreenX = (float)posX + kCxBase * scale;
        float distCur = sqrtf(((float)cur.x - headCenterScreenX) * ((float)cur.x - headCenterScreenX) +
                              ((float)cur.y - ((float)posY + bodyY * scale)) * ((float)cur.y - ((float)posY + bodyY * scale)));

        float catchRadius = 92.0f * scale;
        float jitterX = 0.0f;
        float launchWiggle = 0.0f;
        float neckTarget = 0.0f;
        bool wantAlert = false;
        float freqMul = (curCfg.freqMode == 0) ? 2.2f : ((curCfg.freqMode == 2) ? 0.35f : 1.0f);
        const bool canCursorPanic = (!netflixPopcornActive && curCfg.panicOnCursor && petAmt < 0.05f && hoverPeekTimer < 0.1f && calmTimer <= 0.0f);

        if (curCfg.previewMode && phase != Phase::Dragging && phase != Phase::Falling) {
            posX = rcWork.right - winW - (int)(18.0f * dpiScale);
            posY = anchorY - (int)(6.0f * dpiScale);
            fPosX = (float)posX; fPosY = (float)posY;
            previewCycleTimer += dt;
            if (previewCycleTimer >= 3.5f) { previewCycleTimer = 0.0f; previewPresetOffset = (previewPresetOffset + 1) % 10; }
            gripY = kHandGrip;
            bodyY = kYFull + sinf(totalTime * 2.5f) * 1.1f + scrollBounce;
            sleepAmt = 0.0f;
            phase = Phase::Active;
        } else {
            previewPresetOffset = 0; previewCycleTimer = 0.0f;
            switch (phase) {
                case Phase::Dragging: {
                    // Limits are on the visible body: 41 px left and 115 px right of the origin, and
                    // 68 px above it at the top, so he touches the screen edges exactly.
                    posX = Clamp((int)lroundf((float)cur.x - kCxBase * scale),
                                 rcWork.left - (int)(41.0f * scale), rcWork.right - (int)(115.0f * scale));
                    posY = Clamp((int)lroundf((float)cur.y - (kYCarry + 12.0f - 35.0f * (1.0f + jelly) * (1.0f + neckStretch)) * scale),
                                 rcWork.top - (int)(68.0f * scale), anchorY);

                    const float rawVX = (float)(posX - prevDragPosX) / dt;
                    const float rawVY = (float)(posY - prevDragPosY) / dt;
                    velX = Lerp(velX, Clamp(rawVX, -1400.0f, 1400.0f), 0.55f);
                    velY = Lerp(velY, Clamp(rawVY, -1400.0f, 1400.0f), 0.55f);
                    neckTarget = Clamp(fabsf(velY) * 0.00022f + fabsf(velX) * 0.00006f, 0.0f, 0.2f);
                    prevDragPosX = posX; prevDragPosY = posY;
                    fPosX = (float)posX; fPosY = (float)posY;

                    bodyY = kYCarry;
                    gripY = kHandCarry + sinf(totalTime * 6.5f) * 0.65f;
                    wantAlert = false;

                    const float speedX = fminf(fabsf(velX) * 0.00020f, 0.14f);
                    const float speedY = fminf(fabsf(velY) * 0.00014f, 0.10f);
                    const float jig = sinf(totalTime * 11.5f) * 0.03f;
                    // Pushing the cursor past a side of the screen squashes him against it.
                    const float rawX = (float)cur.x - kCxBase * scale;
                    if (rawX < (float)rcWork.left - 41.0f * scale || rawX > (float)rcWork.right - 115.0f * scale)
                        wallSquish = 1.0f;
                    const float side = 0.30f * wallSquish;
                    const float tX = (1.0f + speedX + jig - speedY * 0.45f) * (1.0f - side);
                    const float tY = (1.0f - speedX * 0.45f + speedY - jig * 0.45f) * (1.0f + side);
                    const float ease = Clamp(dt * 14.0f, 0.0f, 1.0f);
                    sqX = Lerp(sqX, tX, ease);
                    sqY = Lerp(sqY, tY, ease);
                    svX = 0.0f; svY = 0.0f;
                    break;
                }
                case Phase::Falling: {
                    velY += 920.0f * dt;
                    if (velY > 560.0f) velY = 560.0f;
                    // Light air drag only: a sideways launch keeps its momentum through the fall.
                    const float airX = powf(0.998f, dt * 60.0f);
                    velX *= airX;
                    // In the last stretch above the taskbar, sideways speed bleeds off completely so
                    // he lands perfectly straight.
                    const float heightAbove = (float)anchorY - fPosY;
                    if (heightAbove < 90.0f * scale) velX *= powf(0.001f, dt);
                    if (heightAbove < 40.0f * scale) velX = 0.0f;

                    fPosX += velX * dt;
                    fPosY += velY * dt;

                    // Walls and ceiling stop the throw (no bounce).
                    // Bounce off the body's edges and the ceiling, squashing on impact.
                    // A bounce changes the remaining fall time, so the turn is replanned from the current spin.
                    const float leftX = (float)rcWork.left - 41.0f * scale;
                    const float rightX = (float)rcWork.right - 115.0f * scale;
                    if (fPosX < leftX) { fPosX = leftX; velX = fabsf(velX) * 0.6f; wallSquish = 1.0f; needFallPlan = true; }
                    if (fPosX > rightX) { fPosX = rightX; velX = -fabsf(velX) * 0.6f; wallSquish = 1.0f; needFallPlan = true; }
                    const float ceilingY = (float)rcWork.top - 68.0f * scale;
                    if (fPosY < ceilingY) { fPosY = ceilingY; velY = fabsf(velY) * 0.5f; wallSquish = 1.0f; needFallPlan = true; }

                    posX = (int)(fPosX + 0.5f);
                    posY = (int)(fPosY + 0.5f);

                    const float stretch = Clamp(fabsf(velY) * 0.00028f, 0.0f, 0.14f);
                    sqY = 1.0f + stretch;
                    sqX = 1.0f - stretch * 0.55f;
                    // Squash from a wall or ceiling hit, fading out.
                    sqX *= 1.0f - 0.30f * wallSquish;
                    sqY *= 1.0f + 0.30f * wallSquish;
                    svX = 0.0f; svY = 0.0f;

                    bodyY = Lerp(bodyY, kYFull, Clamp(dt * 8.0f, 0.0f, 1.0f));
                    gripY = Lerp(gripY, kHandGrip, Clamp(dt * 8.0f, 0.0f, 1.0f));

                    const float floorY = (float)anchorY;
                    if (fPosY >= floorY) {
                        // Land, squish once, and stop.
                        fPosY = floorY; posY = (int)floorY;
                        velY = 0.0f; velX = 0.0f;
                        fallPlan.active = false;   // landed: he is upright
                        calmTimer = 1.0f;          // a second of calm after landing
                        sqX = 1.22f; sqY = 0.78f;
                        phase = Phase::Active; phaseTime = 0.0f;
                        if (curCfg.sparkles) SpawnParticle(parts, 3, kCxBase, kYFull + 24.0f, 46.0f);
                    }
                    break;
                }
                case Phase::Dormant:
                    if (shown) { ShowWindow(hwnd, SW_HIDE); shown = false; }
                    if (!fullScreen && nearTaskbarEdge) {
                        dormantWait = fminf(dormantWait, phaseTime + 0.15f);
                    }
                    if (!fullScreen && phaseTime >= dormantWait) {
                        posX = PickSpawnX(rcWork, winW, cur, scale); posY = anchorY;
                        fPosX = (float)posX; fPosY = (float)posY;
                        doLowFirst = (!netflixPopcornActive && !curCfg.stayUp && Rand01() < 0.36f);
                        targetBodyY = doLowFirst ? kYStealth : kYFull;
                        lowWait = RandRange(2.4f, 4.0f); watchLimit = RandRange(28.0f, 46.0f);
                        bodyY = kYHidden; gripY = kHandHidden;
                        dizzyTimer = curiousTimer = wakeTimer = sleepAmt = lClickBurst = rClickBurst = spamMeter = petAmt = hoverPeekTimer = 0.0f;
                        yawnTime = 0.0f;
                        phase = Phase::EdgeGrip; phaseTime = 0.0f;
                    }
                    continue;
                case Phase::EdgeGrip:
                    posY = anchorY; fPosY = (float)posY;
                    gripY = Lerp(kHandHidden, kHandGrip, EaseOutBack(Clamp(phaseTime / 0.30f, 0.0f, 1.0f)));
                    bodyY = kYHidden;
                    if (phaseTime >= 0.45f) {
                        phase = Phase::Emerging;
                        phaseTime = 0.0f;
                        startBodyY = kYHidden;
                        sqX = 0.9f;
                        sqY = 1.14f;
                    }
                    break;
                case Phase::Emerging: {
                    posY = anchorY; fPosY = (float)posY;
                    float dur = (startBodyY > 125.0f) ? 0.45f : 0.30f;
                    float t = Clamp(phaseTime / dur, 0.0f, 1.0f);
                    gripY = kHandGrip;
                    bodyY = Lerp(startBodyY, targetBodyY, EaseOutBack(t));
                    launchWiggle = sinf(t * 2.0f * kPi) * 2.6f * (1.0f - t);
                    if (canCursorPanic && bodyY < 114.0f && distCur < catchRadius) {
                        phase = Phase::Alerted;
                        phaseTime = 0.0f;
                        wantAlert = true;
                        break;
                    }
                    if (t >= 1.0f) {
                        phaseTime = 0.0f;
                        sqX = 1.08f; sqY = 0.93f;
                        if (doLowFirst && targetBodyY > kYFull + 1.0f) {
                            phase = Phase::LowPause;
                            glanceTarget = (Rand01() < 0.5f) ? -1.0f : 1.0f;
                            glanceTimer = 0.9f;
                        } else {
                            phase = Phase::Active; doLowFirst = false;
                        }
                    }
                    break;
                }
                case Phase::LowPause:
                    posY = anchorY; fPosY = (float)posY;
                    gripY = kHandGrip; bodyY = kYStealth + sinf(totalTime * 2.2f) * 0.7f;
                    glanceTimer -= dt;
                    if (glanceTimer <= 0.0f) { glanceTarget = -glanceTarget; glanceTimer = RandRange(0.7f, 1.2f); }
                    if (canCursorPanic && distCur < catchRadius) {
                        phase = Phase::Alerted;
                        phaseTime = 0.0f;
                        wantAlert = true;
                        break;
                    }
                    if (phaseTime >= lowWait || netflixPopcornActive || curCfg.stayUp) {
                        doLowFirst = false;
                        startBodyY = bodyY;
                        targetBodyY = kYFull;
                        phase = Phase::Emerging;
                        phaseTime = 0.0f;
                    }
                    break;
                case Phase::Active: {
                    if (posY > anchorY) { posY = anchorY; fPosY = (float)posY; }
                    gripY = kHandGrip;

                    const float sleepAfter = (curCfg.specialActions && curCfg.presetId == 7) ? 5.0f : 8.5f;
                    float sleepTarget = (!netflixPopcornActive && idleTimer > sleepAfter && dizzyTimer <= 0.0f) ? 1.0f : 0.0f;
                    sleepAmt = Lerp(sleepAmt, sleepTarget, Clamp(dt * (sleepTarget > 0.5f ? 1.4f : 9.0f), 0.0f, 1.0f));
                    float breath = sinf(totalTime * (sleepAmt > 0.5f ? 1.7f : 2.5f)) * (sleepAmt > 0.5f ? 1.7f : 0.85f);
                    float hop = -sinf(Clamp(lClickBurst, 0.0f, 1.0f) * kPi) * 4.5f;
                    float wakeHop = (wakeTimer > 0.42f) ? -sinf((wakeTimer - 0.42f) / 0.23f * kPi) * 4.2f : 0.0f;
                    float dizzyBob = (dizzyTimer > 0.0f) ? sinf(totalTime * 10.0f) * 2.0f : 0.0f;
                    const float loveHop = -sinf(Clamp(lovePulse, 0.0f, 1.0f) * kPi) * 6.0f;
                    const float boostPop = -hatBoost * 3.0f;
                    const float ghostBob = (curCfg.specialActions && curCfg.presetId == 6) ? sinf(totalTime * 1.3f) * 2.0f : 0.0f;
                    const float petSquish = petAmt * 1.8f;
                    const float typeBob = sinf(totalTime * 14.0f) * typingAmt * 1.4f;
                    const float entBounce = -sinf(enterHop * kPi) * 4.8f;
                    const float peekLift = -hoverPeekTimer * 4.5f;
                    const float musicBob = (appMood == AppMood::Music) ? -fabsf(sinf(totalTime * 5.2f)) * 3.2f : 0.0f;
                    const float munchBob = -popcornMunch * 2.2f;
                    bodyY = kYFull + sleepAmt * 5.0f + breath + hop + wakeHop + dizzyBob + loveHop + boostPop + ghostBob + petSquish + scrollBounce + typeBob + entBounce + peekLift + musicBob + munchBob + talkBob;

                    if (dizzyTimer > 0.0f) jitterX = sinf(totalTime * 16.0f) * 2.6f;
                    else if (petAmt > 0.05f) jitterX = sinf(totalTime * 10.0f) * petAmt * 1.6f;
                    else if (appMood == AppMood::Music) jitterX = sinf(totalTime * 5.2f) * 2.1f;

                    if (canCursorPanic && distCur < catchRadius) {
                        phase = Phase::Alerted;
                        phaseTime = 0.0f;
                        wantAlert = true;
                        break;
                    }
                    if (!netflixPopcornActive && !curCfg.stayUp && phaseTime >= watchLimit) {
                        phase = Phase::Retreating;
                        phaseTime = 0.0f;
                        startBodyY = bodyY;
                        startGripY = gripY;
                    }
                    break;
                }
                case Phase::Alerted:
                    wantAlert = true; gripY = kHandGrip; jitterX = sinf(phaseTime * 75.0f) * 3.8f;
                    bodyY = Lerp(bodyY, fminf(bodyY, kYFull - 2.0f), Clamp(dt * 18.0f, 0.0f, 1.0f));
                    if (phaseTime >= 0.19f) {
                        phase = Phase::Retreating;
                        phaseTime = 0.0f;
                        startBodyY = bodyY;
                        startGripY = gripY;
                    }
                    break;
                case Phase::Retreating: {
                    float t = Clamp(phaseTime / 0.28f, 0.0f, 1.0f);
                    bodyY = Lerp(startBodyY, kYHidden, EaseInCubic(t));
                    float ht = Clamp((phaseTime - 0.08f) / 0.22f, 0.0f, 1.0f);
                    gripY = Lerp(startGripY, kHandHidden, EaseInCubic(ht));
                    wantAlert = (t < 0.85f);
                    if (t >= 1.0f && ht >= 1.0f) {
                        phase = Phase::Dormant;
                        phaseTime = 0.0f;
                        dormantWait = RandRange(2.6f, 4.8f) * freqMul;
                    }
                    break;
                }
            }
        }

        if (!sp1.initialized) {
            sp1.baseX = (float)posX + (kCxBase - 18.0f) * scale;
            sp1.baseY = (float)posY + (kYFull - 26.0f) * scale;
            sp1.initialized = true;
        }
        if (!sp2.initialized) {
            sp2.baseX = (float)posX + (kCxBase + 22.0f) * scale;
            sp2.baseY = (float)posY + (kYFull - 20.0f) * scale;
            sp2.initialized = true;
        }
        sp1.phase += dt; sp2.phase += dt;
        sp1.x = sp1.baseX + sinf(sp1.phase * 1.9f) * 2.0f * scale; sp1.y = sp1.baseY + cosf(sp1.phase * 1.4f) * 2.0f * scale;
        sp2.x = sp2.baseX + cosf(sp2.phase * 1.7f) * 2.2f * scale; sp2.y = sp2.baseY + sinf(sp2.phase * 2.1f) * 1.8f * scale;

        sleepZPhase += dt * 0.42f;
        if (sleepZPhase >= 1.0f) sleepZPhase -= 1.0f;

        float blinkAmt = 0.0f;
        if (phase == Phase::Active && sleepAmt < 0.3f && !wantAlert && dizzyTimer <= 0.0f && wakeTimer <= 0.0f && yawnTime <= 0.0f && petAmt < 0.2f) {
            if (blinkClock >= 0.0f) {
                blinkClock += dt;
                if (blinkClock >= 0.16f) {
                    blinkClock = -1.0f;
                    if (doubleBlinkQueued) { doubleBlinkQueued = false; blinkTimer = 0.14f; }
                    else { blinkTimer = RandRange(2.2f, 5.0f); doubleBlinkQueued = (Rand01() < 0.22f); }
                } else blinkAmt = sinf((blinkClock / 0.16f) * kPi);
            } else { blinkTimer -= dt; if (blinkTimer <= 0.0f) blinkClock = 0.0f; }
        }

        dragAmt = Lerp(dragAmt, (phase == Phase::Dragging || phase == Phase::Falling) ? 1.0f : 0.0f, Clamp(dt * 9.0f, 0.0f, 1.0f));

        int activePreset = curCfg.previewMode ? ((curCfg.presetId + previewPresetOffset) % 10) : curCfg.presetId;
        PresetPalette pal = BuildEffectivePalette(curCfg, activePreset);

        float tgtOrbR = 11.8f + Clamp(lClickBurst, 0.0f, 1.0f) * 0.7f;
        float tgtDotR = 7.2f;
        float tgtTopLid[2] = {}, tgtBotLid[2] = {}, tgtLidTilt[2] = {}, tgtArchLift[2] = {}, tgtArchAngle[2] = {};
        float tgtSpinAlpha = (dizzyTimer > 0.0f) ? 1.0f : 0.0f;
        float tgtBlush = Clamp(pal.baseBlush + Clamp(lClickBurst + rClickBurst, 0.0f, 1.0f) * 0.25f + petAmt * 0.55f + enterHop * 0.3f + popcornAmt * 0.25f + ((welcomeWaveTimer > 0.0f) ? 0.35f : 0.0f), 0.0f, 1.0f);
        float happySquint = fmaxf(fmaxf(Clamp(lClickBurst, 0.0f, 1.0f), dragAmt), fmaxf(petAmt, fmaxf(enterHop * 0.8f, (welcomeWaveTimer > 0.0f) ? 0.75f : 0.0f)));
        int mouthMode = 0;

        if (phase == Phase::Dragging || phase == Phase::Falling) {
            tgtArchLift[0] = tgtArchLift[1] = 0.6f;
            tgtArchAngle[0] = tgtArchAngle[1] = -0.2f;
            tgtBlush = 0.95f;
            mouthMode = 1;
        } else if (petAmt > 0.2f) {
            tgtArchLift[0] = tgtArchLift[1] = 0.35f;
            tgtArchAngle[0] = tgtArchAngle[1] = -0.15f;
            tgtBlush = 0.96f;
            mouthMode = 0;
        } else if (wantAlert || wakeTimer > 0.0f) {
            tgtOrbR = 13.4f;
            tgtDotR = 3.8f;
            tgtArchLift[0] = tgtArchLift[1] = 1.0f;
            tgtArchAngle[0] = tgtArchAngle[1] = -0.35f;
            tgtBlush = wantAlert ? 0.96f : 0.72f; mouthMode = 1;
        } else if (dizzyTimer > 0.0f) {
            tgtOrbR = 12.2f;
            tgtArchLift[0] = 0.45f;
            tgtArchLift[1] = -0.15f;
            tgtArchAngle[0] = -0.55f;
            tgtArchAngle[1] = 0.45f;
            tgtBlush = 0.98f; mouthMode = 5;
        } else if (curiousTimer > 0.0f) {
            tgtArchLift[0] = 0.92f;
            tgtArchAngle[0] = -0.25f;
            tgtArchLift[1] = -0.3f;
            tgtArchAngle[1] = 0.75f;
            mouthMode = 2;
        } else if (yawnTime > 0.0f) {
            const float yawnEase = sinf(Clamp(yawnTime / 1.7f, 0.0f, 1.0f) * kPi);
            tgtTopLid[0] = tgtTopLid[1] = 0.25f + 0.45f * yawnEase;
            tgtArchLift[0] = tgtArchLift[1] = 0.35f * yawnEase;
            tgtArchAngle[0] = tgtArchAngle[1] = -0.2f * yawnEase;
            mouthMode = 6;
        } else if (netflixPopcornActive) {
            tgtTopLid[0] = tgtTopLid[1] = blinkAmt;
            tgtArchLift[0] = tgtArchLift[1] = 0.20f;
            mouthMode = (popcornMunch > 0.25f) ? 1 : 0;
        } else if (appMood == AppMood::Coding) {
            tgtArchLift[0] = tgtArchLift[1] = 0.0f;
            tgtArchAngle[0] = tgtArchAngle[1] = 0.0f;
            mouthMode = (typingAmt > 0.2f) ? 2 : 0;
        } else if (appMood == AppMood::Music) {
            const float beat = fabsf(sinf(totalTime * 5.2f));
            tgtArchLift[0] = tgtArchLift[1] = 0.25f + beat * 0.25f;
            mouthMode = 0;
        } else if (appMood == AppMood::Chat) {
            tgtOrbR = 12.4f;
            tgtArchLift[0] = tgtArchLift[1] = 0.25f;
            mouthMode = 0;
        } else {
            tgtTopLid[0] = tgtTopLid[1] = fmaxf(blinkAmt, sleepAmt * 0.66f); tgtBotLid[0] = tgtBotLid[1] = sleepAmt * 0.14f;
            mouthMode = (sleepAmt > 0.48f) ? 4 : 0;
        }

        if (talkingNow && mouthMode == 0) mouthMode = talkOpenNow ? 1 : 0;

        const bool coverWanted = passwordFocused && phase == Phase::Active && !curCfg.previewMode;
        if (coverWanted) {
            tgtTopLid[0] = tgtTopLid[1] = 1.0f;
            tgtBotLid[0] = tgtBotLid[1] = 0.0f;
            tgtLidTilt[0] = tgtLidTilt[1] = 0.0f;
            tgtArchLift[0] = tgtArchLift[1] = 0.1f;
            tgtArchAngle[0] = tgtArchAngle[1] = 0.0f;
            tgtBlush = fmaxf(tgtBlush, 0.6f);
            mouthMode = 2;
        }
        smoothCover = Lerp(smoothCover, coverWanted ? 1.0f : 0.0f, Clamp(dt * 10.0f, 0.0f, 1.0f));

        float tgtShiftX = Clamp(((float)cur.x - headCenterScreenX) / (260.0f * scale), -1.0f, 1.0f) * 3.0f + Clamp(velX * 0.008f, -2.5f, 2.5f);
        if (phase == Phase::LowPause) tgtShiftX = glanceTarget * 2.4f;
        else if (sleepAmt > 0.5f) tgtShiftX = 0.0f;
        tgtShiftX += launchWiggle;
        if (coverWanted) tgtShiftX = -2.6f;
        float tgtSway = sinf(totalTime * 2.3f) * 0.25f + tgtShiftX * 0.16f
                      + Clamp(velY * 0.003f, -0.6f, 0.6f)
                      + Clamp(velX * 0.002f, -1.1f, 1.1f)
                      + ((appMood == AppMood::Music) ? sinf(totalTime * 5.2f) * 0.55f : 0.0f);

        smoothShiftX = Lerp(smoothShiftX, tgtShiftX, Clamp(dt * 12.0f, 0.0f, 1.0f));
        smoothHatSway = Lerp(smoothHatSway, tgtSway, Clamp(dt * 14.0f, 0.0f, 1.0f));
        smoothOrbR = Lerp(smoothOrbR, tgtOrbR, Clamp(dt * 16.0f, 0.0f, 1.0f));
        smoothDotR = Lerp(smoothDotR, tgtDotR, Clamp(dt * 16.0f, 0.0f, 1.0f));
        smoothSpinAlpha = Lerp(smoothSpinAlpha, tgtSpinAlpha, Clamp(dt * 9.0f, 0.0f, 1.0f));
        smoothBlush = Lerp(smoothBlush, tgtBlush, Clamp(dt * 8.0f, 0.0f, 1.0f));

        for (int i = 0; i < 2; ++i) {
            float lx = 0.0f, ly = 0.0f, maxTravel = fmaxf(1.5f, smoothOrbR - smoothDotR - 1.5f);
            if (phase == Phase::LowPause) { lx = glanceTarget * maxTravel * 0.85f; ly = 0.4f; }
            else if (sleepAmt > 0.5f) { lx = 0.0f; ly = maxTravel * 0.45f; }
            else {
                float dx = (float)cur.x - ((float)posX + (kCxBase + jitterX + (i == 0 ? -16.0f : 16.0f) + smoothShiftX) * scale);
                float dy = (float)cur.y - ((float)posY + (bodyY - 1.0f) * scale);
                float d = sqrtf(dx * dx + dy * dy);
                if (d > 1.0f) {
                    float amt = Clamp(d / (110.0f * scale), 0.0f, 1.0f);
                    lx = (dx / d) * maxTravel * amt;
                    ly = (dy / d) * maxTravel * amt;
                }
            }
            if (smoothCover > 0.5f) { lx = -maxTravel; ly = 0.0f; }
            smoothLookX[i] = Lerp(smoothLookX[i], lx, Clamp(dt * 16.0f, 0.0f, 1.0f));
            smoothLookY[i] = Lerp(smoothLookY[i], ly, Clamp(dt * 16.0f, 0.0f, 1.0f));
            smoothTopLid[i] = Lerp(smoothTopLid[i], tgtTopLid[i], Clamp(dt * 24.0f, 0.0f, 1.0f));
            smoothBotLid[i] = Lerp(smoothBotLid[i], tgtBotLid[i], Clamp(dt * 12.0f, 0.0f, 1.0f));
            smoothLidTilt[i] = Lerp(smoothLidTilt[i], tgtLidTilt[i], Clamp(dt * 12.0f, 0.0f, 1.0f));
            smoothArchLift[i] = Lerp(smoothArchLift[i], tgtArchLift[i], Clamp(dt * 12.0f, 0.0f, 1.0f));
            smoothArchAngle[i] = Lerp(smoothArchAngle[i], tgtArchAngle[i], Clamp(dt * 12.0f, 0.0f, 1.0f));
        }

        FrameState st = {};
        st.bodyY = bodyY;
        {
            const float pendLen = 36.0f * scale;
            const float gPx = 920.0f;

            if (phase == Phase::Dragging) {
                // Held by the cursor: hangs like a pendulum and swings.
                fallPlan.active = false;
                needFallPlan = false;
                const float rawAx = Clamp((velX - pendPrevVX) / dt, -6000.0f, 6000.0f);
                const float rawAy = Clamp((velY - pendPrevVY) / dt, -6000.0f, 6000.0f);
                pendPrevVX = velX; pendPrevVY = velY;
                pendAx += (rawAx - pendAx) * 0.2f;
                pendAy += (rawAy - pendAy) * 0.2f;
                const float pivotAx = pendAx, pivotAy = pendAy;

                const float sA = sinf(pendAngle), cA = cosf(pendAngle);
                const float angAcc = (-gPx * sA - (pivotAx * cA - pivotAy * sA)) / pendLen - 0.6f * pendOmega;
                pendOmega = Clamp(pendOmega + angAcc * dt, -40.0f, 40.0f);
                pendAngle += pendOmega * dt;

                const float jellyT = Clamp(pendOmega * pendOmega * pendLen * 0.0001f + (fabsf(pivotAx) + fabsf(pivotAy)) * 0.00003f, 0.0f, 0.3f);
                jellyVel += (150.0f * (jellyT - jelly) - 6.0f * jellyVel) * dt;
                jelly = Clamp(jelly + jellyVel * dt, -0.1f, 0.5f);
            } else {
                pendAx = 0.0f; pendAy = 0.0f;
                pendPrevVX = velX; pendPrevVY = velY;
                jellyVel = 0.0f;
                jelly = Lerp(jelly, 0.0f, Clamp(dt * 10.0f, 0.0f, 1.0f));
                if (phase == Phase::Falling) {
                    // Plan the whole turn once at release (and again after each bounce), then follow it.
                    if (needFallPlan) {
                        fallPlan = PlanUprightTurn(pendAngle, pendOmega, PredictFallTime(fPosY, velY, (float)anchorY));
                        fallClock = 0.0f;
                        needFallPlan = false;
                    }
                    if (fallPlan.active) {
                        fallClock += dt;
                        if (fallClock < fallPlan.T) {
                            EvalSpinPlan(fallPlan, fallClock, pendAngle, pendOmega);
                        } else {
                            pendAngle = WrapTurn(fallPlan.endAngle);
                            pendOmega = 0.0f;
                            fallPlan.active = false;
                        }
                    } else {
                        pendAngle = Lerp(WrapTurn(pendAngle), 0.0f, Clamp(dt * 10.0f, 0.0f, 1.0f));
                        pendOmega = 0.0f;
                    }
                } else {
                    // Landed or standing: settle upright the short way, never unwinding whole turns.
                    pendAngle = Lerp(WrapTurn(pendAngle), 0.0f, Clamp(dt * 10.0f, 0.0f, 1.0f));
                    pendOmega = 0.0f;
                }
            }
        }
        neckStretch += (neckTarget - neckStretch) * Clamp(dt * (ds.dragging ? 9.0f : 4.0f), 0.0f, 1.0f);

        st.gripY = gripY;
        st.swingAngle = -pendAngle;
        st.neckStretch = neckStretch;
        st.jelly = jelly;
        st.jitterX = jitterX;
        st.shiftX = smoothShiftX;
        st.hatSway = smoothHatSway;
        st.orbRadius = smoothOrbR; st.dotRadius = smoothDotR; st.happySquint = happySquint;
        st.spinAlpha = smoothSpinAlpha; st.spinPhase = spinPhase; st.blushAlpha = smoothBlush;
        st.sleepZAlpha = (phase == Phase::Active) ? Clamp((sleepAmt - 0.55f) / 0.4f, 0.0f, 1.0f) : 0.0f;
        st.sleepZPhase = sleepZPhase;
        st.sp1LocalX = (sp1.x - (float)posX) / scale; st.sp1LocalY = (sp1.y - (float)posY) / scale;
        st.sp1Alpha = (0.35f + 0.35f * sinf(sp1.phase * 3.1f)) * ((phase == Phase::Dormant) ? 0.0f : 1.0f);
        st.sp1Rad = sp1.radius;
        st.sp2LocalX = (sp2.x - (float)posX) / scale; st.sp2LocalY = (sp2.y - (float)posY) / scale;
        st.sp2Alpha = (0.30f + 0.30f * sinf(sp2.phase * 2.7f + 1.8f)) * ((phase == Phase::Dormant) ? 0.0f : 1.0f);
        st.sp2Rad = sp2.radius;
        const float musicSq = (appMood == AppMood::Music && phase == Phase::Active)
                              ? sinf(totalTime * 5.2f) * 0.05f : 0.0f;
        st.sqX = sqX + ((curCfg.specialActions && curCfg.presetId == 5 && phase == Phase::Active)
                        ? sinf(totalTime * 3.2f) * 0.02f : 0.0f) + petAmt * 0.06f + musicSq;
        st.sqY = sqY - petAmt * 0.05f - musicSq * 0.7f;
        st.time = totalTime;
        st.propPhase = propPhase;
        st.hatBoost = hatBoost;
        st.alphaMul = (curCfg.specialActions && curCfg.presetId == 6 && phase == Phase::Active)
                      ? 0.8f + 0.15f * sinf(totalTime * 1.3f) : 1.0f;
        st.popcornAmt = popcornAmt;
        st.popcornMunch = popcornMunch;
        st.popcornPieceProg = popcornCarryAmt;
        st.popcornLeftGrab = popcornReachAmt;
        st.popcornPieceHeld = popcornHoldAmt;
        st.waveRightAmt = (welcomeWaveTimer > 0.0f) ? sinf(Clamp(welcomeWaveTimer / 2.6f, 0.0f, 1.0f) * kPi) : 0.0f;
        st.waveRightPhase = welcomeWavePhase;
        st.coverAmt = smoothCover;
        st.mouthMode = mouthMode;
        st.chatLetter = chatLetter;
        st.presetId = activePreset;
        st.appMood = appMood;
        st.hat = curCfg.hat;
        st.cfg = curCfg;
        st.previewCard = curCfg.previewMode;
        for (int i = 0; i < 2; ++i) {
            st.lookX[i] = smoothLookX[i]; st.lookY[i] = smoothLookY[i];
            st.topLid[i] = smoothTopLid[i];
            st.botLid[i] = smoothBotLid[i];
            st.lidTilt[i] = smoothLidTilt[i];
            st.archLift[i] = smoothArchLift[i]; st.archAngle[i] = smoothArchAngle[i];
        }
        for (int i = 0; i < kParticleCount; ++i) st.parts[i] = parts[i];

        ++renderFrame;
        const bool skipRender = (phase == Phase::Active && sleepAmt > 0.5f && !curCfg.previewMode &&
                                 shown && (renderFrame & 1u) != 0u);
        if (!skipRender) {
            RenderSurface(pixels, winW, winH, scale, st);
            if (curCfg.previewMode) DrawPreviewBadge(memDc, pixels, winW, winH, scale, pal, activePreset);

            const int padXPx = (int)lroundf(kPadX * scale);
            const int padTopPx = (int)lroundf(kPadTop * scale);
            POINT ptDst = { posX - padXPx, posY - padTopPx }; SIZE szWin = { winW, winH }; POINT ptSrc = { 0, 0 };
            BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
            UpdateLayeredWindow(hwnd, nullptr, &ptDst, &szWin, memDc, &ptSrc, 0, &bf, ULW_ALPHA);
        }

        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        bool tuckedBehindTray = (tray != nullptr && !curCfg.previewMode);
        HWND insertAfter = tuckedBehindTray ? tray : HWND_TOPMOST;

        if (!shown) {
            const int padXPx = (int)lroundf(kPadX * scale);
            const int padTopPx = (int)lroundf(kPadTop * scale);
            SetWindowPos(hwnd, insertAfter, posX - padXPx, posY - padTopPx, winW, winH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            shown = true; topmostTick = 0.0f;
        } else {
            topmostTick += dt;
            if (phase == Phase::Falling || phase == Phase::Dragging || topmostTick >= 0.85f) {
                topmostTick = 0.0f;
                SetWindowPos(hwnd, insertAfter, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
            }
        }
    }

cleanup:
    if (wheelRegistered) {
        RAWINPUTDEVICE ridRemove = { 0x01, 0x02, RIDEV_REMOVE, nullptr };
        RegisterRawInputDevices(&ridRemove, 1, sizeof(ridRemove));
    }
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
    DestroyWindow(hwnd);
    SelectObject(memDc, oldBm);
    DeleteObject(hbm);
    DeleteDC(memDc);
    UnregisterClassW(kClassName, hInst);
    if (g_uia) { g_uia->Release(); g_uia = nullptr; }
    if (coInited) CoUninitialize();
    return 0;
}

}  // namespace

void WhTool_ModSettingsChanged() {
    ModConfig nextCfg = LoadModConfig();
    EnterCriticalSection(&g_cfgLock); g_cfg = nextCfg; LeaveCriticalSection(&g_cfgLock);
}

BOOL WhTool_ModInit() {
    InitializeCriticalSection(&g_cfgLock);
    ModConfig initCfg = LoadModConfig();
    EnterCriticalSection(&g_cfgLock); g_cfg = initCfg; LeaveCriticalSection(&g_cfgLock);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) { DeleteCriticalSection(&g_cfgLock); return FALSE; }

    g_thread = CreateThread(nullptr, 0, WorkerProc, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent); g_stopEvent = nullptr;
        DeleteCriticalSection(&g_cfgLock);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
    DeleteCriticalSection(&g_cfgLock);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process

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
