// ==WindhawkMod==
// @id              magniscope
// @name            Magniscope
// @description     A glass magnifying lens that follows your mouse pointer, toggled with Win+Shift+G
// @version         1.0.0
// @author          JudeCJz
// @github          https://github.com/JudeCJz
// @homepage        https://github.com/JudeCJz/magniscope
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -ldwmapi -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Magniscope

Press **Win+Shift+G** and a round glass lens appears around your mouse pointer.
Everything under it is magnified, and the lens follows the pointer until you
press the hotkey again.

![Magniscope over the Windhawk website](https://raw.githubusercontent.com/JudeCJz/magniscope/main/assets/showcase.png)

The lens has no frame. It looks like a piece of curved glass: the middle is
magnified evenly and the image bends toward the edge, with an optional color
fringe (chromatic aberration) and a faint shine.

## Tray icon

Magniscope adds an icon to the notification area:

- **Left click** shows or hides the lens.
- **Right click** opens a menu to change the radius, zoom, refraction, color
  fringing and shine on the fly.

Choices made in the tray menu are remembered. Saving the mod settings in
Windhawk replaces them with the values from the settings page.

## Hotkeys

| Default | Action |
| --- | --- |
| `Win+Shift+G` | Show or hide the lens |
| `Win+Shift+Plus` | Zoom in (only while the lens is open) |
| `Win+Shift+Minus` | Zoom out (only while the lens is open) |
| `Win+Shift+F` | Freeze or unfreeze the lens for screenshots (only while the lens is open) |

Hotkeys are written as modifiers plus a key, for example `Win+Shift+G`,
`Ctrl+Alt+M` or `Alt+F9`. Modifiers are `Ctrl`, `Shift`, `Alt` and `Win`. Keys
can be a letter, a digit, `F1` to `F24`, `Plus`, `Minus`, `Space` and so on.
Type `none` to turn a hotkey off. If another program already owns a
combination, it can't be registered and the mod log says so.

## Notes

- The lens is click-through and never takes focus, so you can keep working
  under it.
- While it moves, the lens is hidden from screen capture so that it doesn't
  magnify itself (this needs Windows 10 version 2004 or newer).

## Screenshots

The lens can't be captured while it is live, because it would end up
magnifying itself. To get it into a screenshot, it freezes:

- Pressing **PrintScreen** or **Win+Shift+S** while the lens is open holds the
  lens still for a couple of seconds and makes it visible to capture, so the
  screenshot includes it. This can be turned off with the "Show in
  screenshots" setting.
- For other screenshot or recording tools, press **Win+Shift+F** to freeze the
  lens where it is. It stays visible to capture until you press the hotkey
  again.

While the lens is open the mod watches for the screenshot keys with a
low-level keyboard hook. When one is pressed, the key is held back for about
50 ms until the frozen lens is on screen, then passed on to the screenshot
tool. The hook only looks at those keys, and it is removed when the lens
closes.
- While the lens is hidden the mod does nothing: no timers and no drawing.
- The mod runs in its own small Windhawk process and does not inject into any
  other program.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: Win+Shift+G
  $name: Toggle hotkey
  $description: Shows or hides the lens
- hotkeyZoomIn: Win+Shift+Plus
  $name: Zoom in hotkey
  $description: Only active while the lens is open
- hotkeyZoomOut: Win+Shift+Minus
  $name: Zoom out hotkey
  $description: Only active while the lens is open
- hotkeyFreeze: Win+Shift+F
  $name: Freeze hotkey
  $description: >-
    Holds the lens still and makes it visible to screenshot and recording
    tools. Press again to unfreeze. Only active while the lens is open
- screenshotVisible: true
  $name: Show in screenshots
  $description: >-
    When PrintScreen or Win+Shift+S is pressed while the lens is open, the
    lens holds still for a moment so the screenshot includes it
- radius: 160
  $name: Lens radius (pixels)
  $description: 40 to 600
- zoom: 200
  $name: Zoom (percent)
  $description: 110 to 1600. 200 means twice as big
- refraction: 50
  $name: Refraction (0 to 100)
  $description: How strongly the image bends toward the edge of the glass. 0 is a flat magnifier
- chromaticAberration: 40
  $name: Color fringing (0 to 100)
  $description: Red and blue separation near the edge of the glass
- shine: true
  $name: Glass shine
  $description: A faint highlight on the glass
- frameRate: 144
  $name: Frame rate
  $description: >-
    Frames per second while the lens is open (30 to 360). 0 follows the
    display refresh rate. The lens can't look smoother than the display's own
    refresh rate
- trayIcon: true
  $name: Tray icon
  $description: Show an icon in the notification area to toggle the lens and change its options
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

////////////////////////////////////////////////////////////////////////////////
// State

struct Settings {
    std::wstring hotkey;
    std::wstring hotkeyZoomIn;
    std::wstring hotkeyZoomOut;
    std::wstring hotkeyFreeze;
    bool screenshotVisible = true;
    int radius = 160;
    int zoom = 200;
    int refraction = 50;
    int chroma = 40;
    bool shine = true;
    int frameRate = 144;
    bool trayIcon = true;
};

enum {
    kHotkeyToggle = 1,
    kHotkeyZoomIn = 2,
    kHotkeyZoomOut = 3,
    kHotkeyFreeze = 4,
};

constexpr UINT_PTR kTimerUnfreeze = 1;
constexpr UINT_PTR kTimerReplayKey = 2;
constexpr UINT kReplayDelayMs = 50;
// Marks key events the mod sends itself so the hook lets them through.
constexpr ULONG_PTR kInjectedMarker = 0x4D41474E;
constexpr UINT kScreenshotFreezeMs = 2500;

enum {
    kCmdToggle = 100,
    kCmdShine = 101,
    kCmdReset = 102,
    kCmdRadiusBase = 1000,
    kCmdZoomBase = 2000,
    kCmdRefractionBase = 3000,
    kCmdChromaBase = 4000,
};

constexpr UINT kMsgSettingsChanged = WM_APP + 1;
constexpr UINT kMsgTray = WM_APP + 2;
constexpr int kPad = 2;

constexpr int kRadiusChoices[] = {80, 120, 160, 200, 260, 320, 400};
constexpr int kZoomChoices[] = {150, 200, 250, 300, 400, 600, 800};
constexpr struct {
    int value;
    PCWSTR name;
} kRefractionChoices[] = {
    {0, L"Off"}, {25, L"Subtle"}, {50, L"Medium"}, {75, L"Strong"},
    {100, L"Extreme"}},
  kChromaChoices[] = {
    {0, L"Off"}, {20, L"Subtle"}, {40, L"Medium"}, {70, L"Strong"}};

Settings g_settings;

HINSTANCE g_instance;
HANDLE g_thread;
DWORD g_threadId;
HANDLE g_readyEvent;
bool g_initOk;

HWND g_msgWnd;
HWND g_lensWnd;
bool g_active;
// Frozen: the lens keeps its last frame, stops capturing and is visible to
// screenshot tools. Manual freezes (hotkey) don't time out.
bool g_frozen;
bool g_frozenManual;
// The live lens window is always excluded from capture (toggling its display
// affinity is applied late and leaves capture tools with stale content). A
// separate, always capturable snapshot window shows the frozen frame instead.
// After unfreezing, screen capture waits a moment until the snapshot window
// is gone so the lens can't capture it.
HWND g_snapWnd;
constexpr ULONGLONG kThawMs = 60;
ULONGLONG g_thawUntil;
POINT g_lastPos;  // Window position of the last rendered frame.
HHOOK g_keyboardHook;
// A screenshot key held back until the frozen lens is on screen.
DWORD g_replayVk;
DWORD g_swallowUpVk;
UINT g_taskbarCreatedMsg;
HICON g_trayHIcon;
bool g_trayAdded;

// Window-sized 32bpp top-down DIB that holds the final lens image.
int g_winSize;
HDC g_memDC;
HBITMAP g_dib;
HGDIOBJ g_dibOld;
DWORD* g_bits;

// DIB that receives the unmagnified screen area under the pointer.
HDC g_capDC;
HBITMAP g_capBmp;
HGDIOBJ g_capOld;
DWORD* g_capBits;
int g_capSize;

// Per output pixel: one bilinear tap per color channel into the capture.
struct Tap {
    DWORD idx;
    BYTE fx;
    BYTE fy;
};
std::vector<Tap> g_taps;  // 3 per pixel: red, green, blue.
// Constant premultiplied color and final alpha (shine) per pixel.
std::vector<DWORD> g_overlay;
// Multiplier (0..256) for the magnified content per pixel.
std::vector<WORD> g_contentMul;
// Per row, the [start, end) columns covered by the lens. Pixels outside stay
// fully transparent and are never touched after BuildLens.
std::vector<int> g_rowStart;
std::vector<int> g_rowEnd;

////////////////////////////////////////////////////////////////////////////////
// Helpers

std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t");
    if (a == std::wstring::npos) {
        return L"";
    }
    size_t b = s.find_last_not_of(L" \t");
    return s.substr(a, b - a + 1);
}

std::wstring Lower(std::wstring s) {
    for (auto& c : s) {
        c = (wchar_t)towlower(c);
    }
    return s;
}

std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

float Clamp01(float v) {
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

float SmoothStep(float e0, float e1, float x) {
    float t = Clamp01((x - e0) / (e1 - e0));
    return t * t * (3.0f - 2.0f * t);
}

bool ParseHotkey(const std::wstring& text, UINT* modifiers, UINT* vk) {
    static const struct {
        PCWSTR name;
        UINT vk;
    } kKeys[] = {
        {L"space", VK_SPACE},     {L"enter", VK_RETURN},
        {L"tab", VK_TAB},         {L"esc", VK_ESCAPE},
        {L"escape", VK_ESCAPE},   {L"insert", VK_INSERT},
        {L"delete", VK_DELETE},   {L"home", VK_HOME},
        {L"end", VK_END},         {L"pageup", VK_PRIOR},
        {L"pagedown", VK_NEXT},   {L"up", VK_UP},
        {L"down", VK_DOWN},       {L"left", VK_LEFT},
        {L"right", VK_RIGHT},     {L"pause", VK_PAUSE},
        {L"plus", VK_OEM_PLUS},   {L"equals", VK_OEM_PLUS},
        {L"minus", VK_OEM_MINUS}, {L"comma", VK_OEM_COMMA},
        {L"period", VK_OEM_PERIOD},
        {L"numplus", VK_ADD},     {L"numminus", VK_SUBTRACT},
    };

    *modifiers = 0;
    *vk = 0;

    std::wstring s = Lower(Trim(text));
    if (s.empty() || s == L"none" || s == L"off") {
        return false;
    }

    size_t start = 0;
    while (start <= s.size()) {
        size_t plus = s.find(L'+', start);
        std::wstring token = Trim(s.substr(
            start, plus == std::wstring::npos ? std::wstring::npos
                                              : plus - start));
        start = plus == std::wstring::npos ? s.size() + 1 : plus + 1;

        if (token == L"ctrl" || token == L"control") {
            *modifiers |= MOD_CONTROL;
        } else if (token == L"shift") {
            *modifiers |= MOD_SHIFT;
        } else if (token == L"alt") {
            *modifiers |= MOD_ALT;
        } else if (token == L"win" || token == L"windows") {
            *modifiers |= MOD_WIN;
        } else if (*vk) {
            return false;
        } else if (token.size() == 1 &&
                   ((token[0] >= L'a' && token[0] <= L'z') ||
                    (token[0] >= L'0' && token[0] <= L'9'))) {
            *vk = (UINT)towupper(token[0]);
        } else if (token.size() >= 2 && token[0] == L'f' &&
                   iswdigit(token[1])) {
            int n = _wtoi(token.c_str() + 1);
            if (n < 1 || n > 24) {
                return false;
            }
            *vk = VK_F1 + (UINT)(n - 1);
        } else {
            bool found = false;
            for (const auto& key : kKeys) {
                if (token == key.name) {
                    *vk = key.vk;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }
    }

    return *vk != 0;
}

void RegisterOneHotkey(int id, const std::wstring& text, PCWSTR label) {
    UnregisterHotKey(g_msgWnd, id);
    UINT modifiers, vk;
    if (!ParseHotkey(text, &modifiers, &vk)) {
        std::wstring lower = Lower(Trim(text));
        if (!lower.empty() && lower != L"none" && lower != L"off") {
            Wh_Log(L"Could not parse the %s hotkey: %s", label, text.c_str());
        }
        return;
    }
    // Zoom hotkeys repeat while held, the toggle does not.
    UINT flags = id == kHotkeyToggle ? MOD_NOREPEAT : 0;
    if (!RegisterHotKey(g_msgWnd, id, modifiers | flags, vk)) {
        Wh_Log(L"Could not register the %s hotkey %s (error %u), it may be in "
               L"use by another program",
               label, text.c_str(), GetLastError());
    }
}

////////////////////////////////////////////////////////////////////////////////
// Settings. Tray menu choices are stored as mod values and override the
// settings page until the settings are saved again.

constexpr PCWSTR kValueNames[] = {L"trayRadius", L"trayZoom",
                                  L"trayRefraction", L"trayChroma",
                                  L"trayShine"};

void LoadSettings() {
    Settings s;
    // An empty hotkey (for example a setting added in a newer version that
    // hasn't been saved yet) uses the default; "none" turns it off.
    auto hotkeySetting = [](PCWSTR name, PCWSTR fallback) {
        std::wstring value = Trim(GetStringSetting(name));
        return value.empty() ? std::wstring(fallback) : value;
    };
    s.hotkey = hotkeySetting(L"hotkey", L"Win+Shift+G");
    s.hotkeyZoomIn = hotkeySetting(L"hotkeyZoomIn", L"Win+Shift+Plus");
    s.hotkeyZoomOut = hotkeySetting(L"hotkeyZoomOut", L"Win+Shift+Minus");
    s.hotkeyFreeze = hotkeySetting(L"hotkeyFreeze", L"Win+Shift+F");
    s.screenshotVisible = Wh_GetIntSetting(L"screenshotVisible") != 0;

    int v = Wh_GetIntSetting(L"radius");
    s.radius = v ? std::clamp(v, 40, 600) : 160;
    v = Wh_GetIntSetting(L"zoom");
    s.zoom = v ? std::clamp(v, 110, 1600) : 200;
    s.refraction = std::clamp(Wh_GetIntSetting(L"refraction"), 0, 100);
    s.chroma = std::clamp(Wh_GetIntSetting(L"chromaticAberration"), 0, 100);
    s.shine = Wh_GetIntSetting(L"shine") != 0;
    v = Wh_GetIntSetting(L"frameRate");
    s.frameRate = v <= 0 ? 0 : std::clamp(v, 30, 360);
    s.trayIcon = Wh_GetIntSetting(L"trayIcon") != 0;

    v = Wh_GetIntValue(L"trayRadius", -1);
    if (v >= 0) {
        s.radius = std::clamp(v, 40, 600);
    }
    v = Wh_GetIntValue(L"trayZoom", -1);
    if (v >= 0) {
        s.zoom = std::clamp(v, 110, 1600);
    }
    v = Wh_GetIntValue(L"trayRefraction", -1);
    if (v >= 0) {
        s.refraction = std::clamp(v, 0, 100);
    }
    v = Wh_GetIntValue(L"trayChroma", -1);
    if (v >= 0) {
        s.chroma = std::clamp(v, 0, 100);
    }
    v = Wh_GetIntValue(L"trayShine", -1);
    if (v >= 0) {
        s.shine = v != 0;
    }

    g_settings = s;
}

void ClearTrayOverrides() {
    for (PCWSTR name : kValueNames) {
        Wh_DeleteValue(name);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Rendering resources

HBITMAP CreateDib(int w, int h, DWORD** bits) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* p = nullptr;
    HBITMAP bmp =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &p, nullptr, 0);
    *bits = (DWORD*)p;
    return bmp;
}

void FreeLens() {
    if (g_capDC) {
        SelectObject(g_capDC, g_capOld);
        DeleteObject(g_capBmp);
        DeleteDC(g_capDC);
        g_capDC = nullptr;
        g_capBmp = nullptr;
        g_capBits = nullptr;
        g_capSize = 0;
    }
    if (g_memDC) {
        SelectObject(g_memDC, g_dibOld);
        DeleteObject(g_dib);
        DeleteDC(g_memDC);
        g_memDC = nullptr;
        g_dib = nullptr;
        g_bits = nullptr;
    }
    std::vector<Tap>().swap(g_taps);
    std::vector<DWORD>().swap(g_overlay);
    std::vector<WORD>().swap(g_contentMul);
    std::vector<int>().swap(g_rowStart);
    std::vector<int>().swap(g_rowEnd);
}

bool CreateBitmapPair(HDC* dc, HBITMAP* bmp, HGDIOBJ* old, DWORD** bits,
                      int size) {
    *dc = CreateCompatibleDC(nullptr);
    *bmp = CreateDib(size, size, bits);
    if (!*dc || !*bmp || !*bits) {
        if (*bmp) {
            DeleteObject(*bmp);
        }
        if (*dc) {
            DeleteDC(*dc);
        }
        *dc = nullptr;
        *bmp = nullptr;
        *bits = nullptr;
        return false;
    }
    *old = SelectObject(*dc, *bmp);
    return true;
}

// Precomputes everything that does not change from frame to frame: the
// refraction map (where each output pixel samples the captured screen, per
// color channel), the round mask with its soft edge, and the shine.
bool BuildLens() {
    FreeLens();

    const Settings& s = g_settings;
    const float R = (float)s.radius;
    const float zoom = s.zoom / 100.0f;
    // Bulge: the source offset grows as r * (1 + k * rho^2), so the middle
    // keeps the chosen zoom and the image is compressed toward the edge,
    // like looking through curved glass.
    const float k = s.refraction / 100.0f * 0.9f;
    // Red and blue are scaled slightly differently, mostly near the edge.
    const float ca = s.chroma / 100.0f * 0.05f;

    const int W = s.radius * 2 + kPad * 2;
    g_winSize = W;

    const float maxScale = (1.0f + k) * (1.0f + ca) / zoom;
    const int capSize = 2 * (int)ceilf(R * maxScale + 2.0f) + 2;

    if (!CreateBitmapPair(&g_memDC, &g_dib, &g_dibOld, &g_bits, W) ||
        !CreateBitmapPair(&g_capDC, &g_capBmp, &g_capOld, &g_capBits,
                          capSize)) {
        Wh_Log(L"Could not create the lens bitmaps");
        FreeLens();
        return false;
    }
    g_capSize = capSize;

    const size_t n = (size_t)W * W;
    g_taps.assign(n * 3, Tap{});
    g_overlay.assign(n, 0);
    g_contentMul.assign(n, 0);
    g_rowStart.assign(W, 0);
    g_rowEnd.assign(W, 0);
    memset(g_bits, 0, n * sizeof(DWORD));

    // The pointer sits on pixel (size / 2) of both the window and the
    // capture; use that pixel's center as the origin for both.
    const float c = W / 2 + 0.5f;
    const float capC = capSize / 2 + 0.5f;
    const float maxCoord = (float)(capSize - 2);
    const float channelScale[3] = {1.0f + ca, 1.0f, 1.0f - ca};

    for (int y = 0; y < W; y++) {
        for (int x = 0; x < W; x++) {
            size_t i = (size_t)y * W + x;
            float dx = x + 0.5f - c;
            float dy = y + 0.5f - c;
            float r = sqrtf(dx * dx + dy * dy);

            float lensA = Clamp01(R - r + 0.5f);
            if (lensA <= 0.0f) {
                continue;
            }
            if (g_rowEnd[y] == 0) {
                g_rowStart[y] = x;
            }
            g_rowEnd[y] = x + 1;

            float rho = std::min(r / R, 1.0f);
            float rho2 = rho * rho;
            float base = (1.0f + k * rho2) / zoom;
            float fringe = rho2 * rho2;

            for (int ch = 0; ch < 3; ch++) {
                float scale =
                    base * (1.0f + (channelScale[ch] - 1.0f) * fringe);
                // Bilinear sample position, in capture pixel coordinates
                // where pixel j covers [j, j + 1).
                float u = std::clamp(capC + dx * scale - 0.5f, 0.0f, maxCoord);
                float v = std::clamp(capC + dy * scale - 0.5f, 0.0f, maxCoord);
                int x0 = (int)u;
                int y0 = (int)v;
                Tap& t = g_taps[i * 3 + ch];
                t.idx = (DWORD)(y0 * capSize + x0);
                t.fx = (BYTE)std::min(255, (int)((u - x0) * 256.0f));
                t.fy = (BYTE)std::min(255, (int)((v - y0) * 256.0f));
            }

            // Glass is a little darker where it is thickest at the rim.
            float edgeShade = 1.0f - 0.10f * SmoothStep(0.80f, 1.0f, rho);

            float shineA = 0.0f;
            if (s.shine) {
                float ex = (dx + 0.18f * R) / (0.62f * R);
                float ey = (dy + 0.48f * R) / (0.30f * R);
                float e = sqrtf(ex * ex + ey * ey);
                shineA = 0.14f * (1.0f - SmoothStep(0.2f, 1.0f, e)) * lensA;
            }

            // Shine over content: alpha = shine + lens * (1 - shine).
            float a = shineA + lensA * (1.0f - shineA);
            DWORD A = (DWORD)lroundf(a * 255.0f);
            DWORD sc = (DWORD)lroundf(shineA * 255.0f);
            g_overlay[i] = (A << 24) | (sc << 16) | (sc << 8) | sc;
            g_contentMul[i] =
                (WORD)lroundf(256.0f * lensA * edgeShade * (1.0f - shineA));
        }
    }

    return true;
}

inline DWORD SampleChannel(const DWORD* cap, int stride, const Tap& t,
                           int shift) {
    const DWORD* p = cap + t.idx;
    DWORD c00 = (p[0] >> shift) & 0xFF;
    DWORD c10 = (p[1] >> shift) & 0xFF;
    DWORD c01 = (p[stride] >> shift) & 0xFF;
    DWORD c11 = (p[stride + 1] >> shift) & 0xFF;
    DWORD fx = t.fx, fy = t.fy;
    DWORD top = c00 * (256 - fx) + c10 * fx;
    DWORD bottom = c01 * (256 - fx) + c11 * fx;
    return (top * (256 - fy) + bottom * fy) >> 16;
}

void RenderFrame() {
    if (!g_memDC || !g_capDC || !g_lensWnd) {
        return;
    }

    POINT pt;
    if (!GetCursorPos(&pt)) {
        return;
    }

    const int W = g_winSize;
    const int cs = g_capSize;

    HDC screen = GetDC(nullptr);

    // The lens window is excluded from capture, so this reads what is
    // underneath it.
    BitBlt(g_capDC, 0, 0, cs, cs, screen, pt.x - cs / 2, pt.y - cs / 2,
           SRCCOPY);
    GdiFlush();

    const DWORD* cap = g_capBits;
    const Tap* taps = g_taps.data();
    const DWORD* ov = g_overlay.data();
    const WORD* cm = g_contentMul.data();
    DWORD* px = g_bits;
    for (int y = 0; y < W; y++) {
        const size_t rowBase = (size_t)y * W;
        for (int x = g_rowStart[y]; x < g_rowEnd[y]; x++) {
            const size_t i = rowBase + x;
            DWORD o = ov[i];
            DWORD m = cm[i];
            const Tap* t = taps + i * 3;
            DWORD r = SampleChannel(cap, cs, t[0], 16);
            DWORD g = SampleChannel(cap, cs, t[1], 8);
            DWORD b = SampleChannel(cap, cs, t[2], 0);
            DWORD a = o >> 24;
            r = std::min(a, ((o >> 16) & 0xFF) + ((r * m) >> 8));
            g = std::min(a, ((o >> 8) & 0xFF) + ((g * m) >> 8));
            b = std::min(a, (o & 0xFF) + ((b * m) >> 8));
            px[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }

    g_lastPos = POINT{pt.x - W / 2, pt.y - W / 2};
    SIZE size{W, W};
    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_lensWnd, screen, &g_lastPos, &size, g_memDC, &src,
                        0, &blend, ULW_ALPHA);

    ReleaseDC(nullptr, screen);
}

// Presents the last rendered frame (exactly the current size, zoom and
// position) in the given window without capturing the screen.
void RepresentFrame(HWND hwnd) {
    if (!g_memDC || !hwnd) {
        return;
    }
    SIZE size{g_winSize, g_winSize};
    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, nullptr, &g_lastPos, &size, g_memDC, &src, 0,
                        &blend, ULW_ALPHA);
}

////////////////////////////////////////////////////////////////////////////////
// Tray icon

// Draws a small magnifying glass: a glass disc with a ring and a handle.
HICON CreateTrayIcon(int size) {
    DWORD* bits;
    HBITMAP color = CreateDib(size, size, &bits);
    if (!color) {
        return nullptr;
    }
    const float w = (float)size;
    const float cx = w * 0.40f, cy = w * 0.40f, rr = w * 0.27f;
    const float ring = std::max(1.5f, w * 0.10f);
    const float handle = std::max(2.0f, w * 0.15f);
    const float hx0 = cx + rr * 0.72f, hy0 = cy + rr * 0.72f;
    const float hx1 = w * 0.90f, hy1 = w * 0.90f;
    const float outline = std::max(1.0f, w / 16.0f);

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float px = x + 0.5f, py = y + 0.5f;
            float d = sqrtf((px - cx) * (px - cx) + (py - cy) * (py - cy));

            // Distance to the handle segment.
            float vx = hx1 - hx0, vy = hy1 - hy0;
            float t = Clamp01(((px - hx0) * vx + (py - hy0) * vy) /
                              (vx * vx + vy * vy));
            float qx = hx0 + vx * t - px, qy = hy0 + vy * t - py;
            float dh = sqrtf(qx * qx + qy * qy);

            float ringCov = Clamp01(ring / 2 - fabsf(d - rr) + 0.5f);
            float handleCov = Clamp01(handle / 2 - dh + 0.5f);
            float shape = std::max(ringCov, handleCov);
            float glass = Clamp01(rr - d + 0.5f) * 0.35f;
            float outer = std::max(
                Clamp01(ring / 2 + outline - fabsf(d - rr) + 0.5f),
                Clamp01(handle / 2 + outline - dh + 0.5f));

            // Dark outline, then light glass tint, then the white shape.
            float a = outer * 0.75f;
            float col = 30.0f;
            a = glass + a * (1.0f - glass);
            col = a > 0 ? (glass * 200.0f + (a - glass) * col) / a : 0;
            float a2 = shape + a * (1.0f - shape);
            col = a2 > 0 ? (shape * 255.0f + (a2 - shape) * col) / a2 : 0;

            // Icons use straight (not premultiplied) alpha.
            DWORD A = (DWORD)lroundf(a2 * 255.0f);
            DWORD C = (DWORD)lroundf(col);
            DWORD B = std::min<DWORD>(255, C + (glass > 0 && shape < 1
                                                    ? 25
                                                    : 0));
            bits[y * size + x] = (A << 24) | (C << 16) | (C << 8) | B;
        }
    }

    std::vector<BYTE> maskBits(((size + 15) / 16) * 2 * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());
    ICONINFO ii{TRUE, 0, 0, mask, color};
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

void UpdateTrayTip() {
    if (!g_trayAdded) {
        return;
    }
    NOTIFYICONDATA nid{sizeof(nid)};
    nid.hWnd = g_msgWnd;
    nid.uID = 1;
    nid.uFlags = NIF_TIP;
    swprintf_s(nid.szTip, L"Magniscope - radius %d px, zoom %.2gx",
               g_settings.radius, g_settings.zoom / 100.0);
    Shell_NotifyIcon(NIM_MODIFY, &nid);
}

void RemoveTrayIcon() {
    if (g_trayAdded) {
        NOTIFYICONDATA nid{sizeof(nid)};
        nid.hWnd = g_msgWnd;
        nid.uID = 1;
        Shell_NotifyIcon(NIM_DELETE, &nid);
        g_trayAdded = false;
    }
    if (g_trayHIcon) {
        DestroyIcon(g_trayHIcon);
        g_trayHIcon = nullptr;
    }
}

void AddTrayIcon() {
    RemoveTrayIcon();
    if (!g_settings.trayIcon) {
        return;
    }
    int size = GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForSystem());
    g_trayHIcon = CreateTrayIcon(size);

    NOTIFYICONDATA nid{sizeof(nid)};
    nid.hWnd = g_msgWnd;
    nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = kMsgTray;
    nid.hIcon = g_trayHIcon;
    wcscpy_s(nid.szTip, L"Magniscope");
    g_trayAdded = Shell_NotifyIcon(NIM_ADD, &nid);
    if (!g_trayAdded) {
        Wh_Log(L"Could not add the tray icon");
    }
    UpdateTrayTip();
}

////////////////////////////////////////////////////////////////////////////////
// Lens

void RegisterLensHotkeys(bool enable) {
    if (enable) {
        RegisterOneHotkey(kHotkeyZoomIn, g_settings.hotkeyZoomIn, L"zoom in");
        RegisterOneHotkey(kHotkeyZoomOut, g_settings.hotkeyZoomOut,
                          L"zoom out");
        RegisterOneHotkey(kHotkeyFreeze, g_settings.hotkeyFreeze, L"freeze");
    } else {
        UnregisterHotKey(g_msgWnd, kHotkeyZoomIn);
        UnregisterHotKey(g_msgWnd, kHotkeyZoomOut);
        UnregisterHotKey(g_msgWnd, kHotkeyFreeze);
    }
}

// Freezing keeps the last frame on screen in the capturable snapshot window
// so screenshot tools see the lens exactly as it is. Screen capture stays off
// meanwhile, or the lens would magnify the snapshot.
void Freeze(bool freeze, bool manual) {
    if (!g_lensWnd || !g_snapWnd) {
        return;
    }
    if (freeze) {
        if (g_frozenManual && !manual) {
            return;  // Already frozen until the hotkey is pressed again.
        }
        KillTimer(g_msgWnd, kTimerUnfreeze);
        if (!g_frozen && g_active && g_memDC) {
            RepresentFrame(g_snapWnd);
            SetWindowPos(g_snapWnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_SHOWWINDOW);
            ShowWindow(g_lensWnd, SW_HIDE);
            g_frozen = true;
        }
        if (!g_frozen) {
            return;
        }
        g_frozenManual = manual;
        if (!manual) {
            SetTimer(g_msgWnd, kTimerUnfreeze, kScreenshotFreezeMs, nullptr);
        }
    } else {
        KillTimer(g_msgWnd, kTimerUnfreeze);
        if (g_frozen) {
            if (g_active) {
                RepresentFrame(g_lensWnd);
                SetWindowPos(g_lensWnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                                 SWP_SHOWWINDOW);
            }
            ShowWindow(g_snapWnd, SW_HIDE);
            g_thawUntil = GetTickCount64() + kThawMs;
        }
        g_frozen = false;
        g_frozenManual = false;
    }
}

// Sends the held-back screenshot key, adding Win and Shift for Win+Shift+S if
// they were already released.
void ReplayScreenshotKey() {
    KillTimer(g_msgWnd, kTimerReplayKey);
    DWORD vk = g_replayVk;
    g_replayVk = 0;
    if (!vk) {
        return;
    }

    INPUT inputs[8]{};
    int n = 0;
    auto add = [&](WORD key, bool up) {
        INPUT& in = inputs[n++];
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = key;
        in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
        in.ki.dwExtraInfo = kInjectedMarker;
    };

    bool addWin = false, addShift = false;
    if (vk == 'S') {
        addWin = !((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) &
                   0x8000);
        addShift = !(GetAsyncKeyState(VK_SHIFT) & 0x8000);
    }
    if (addWin) {
        add(VK_LWIN, false);
    }
    if (addShift) {
        add(VK_LSHIFT, false);
    }
    add((WORD)vk, false);
    add((WORD)vk, true);
    if (addShift) {
        add(VK_LSHIFT, true);
    }
    if (addWin) {
        add(VK_LWIN, true);
    }
    SendInput(n, inputs, sizeof(INPUT));
}

LRESULT CALLBACK KeyboardHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code != HC_ACTION) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    const auto* key = (const KBDLLHOOKSTRUCT*)lParam;
    if (key->dwExtraInfo == kInjectedMarker) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }

    bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
    bool up = wParam == WM_KEYUP || wParam == WM_SYSKEYUP;

    // The key-up of a held-back key; the replay sends its own.
    if (up && g_swallowUpVk && key->vkCode == g_swallowUpVk) {
        g_swallowUpVk = 0;
        return 1;
    }
    // Auto-repeat while the key is still held back.
    if (down && g_replayVk && key->vkCode == g_replayVk) {
        return 1;
    }

    if (down && g_active && !g_frozen) {
        bool screenshot = key->vkCode == VK_SNAPSHOT;
        if (!screenshot && key->vkCode == 'S') {
            bool win = ((GetAsyncKeyState(VK_LWIN) |
                         GetAsyncKeyState(VK_RWIN)) & 0x8000) != 0;
            bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
            screenshot = win && shift;
        }
        if (screenshot) {
            // Screenshot tools grab the screen as soon as they see the key,
            // so hold it back until the frozen lens is on screen.
            Freeze(true, false);
            g_replayVk = key->vkCode;
            g_swallowUpVk = key->vkCode;
            SetTimer(g_msgWnd, kTimerReplayKey, kReplayDelayMs, nullptr);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void InstallKeyboardHook(bool install) {
    if (install && !g_keyboardHook && g_settings.screenshotVisible) {
        g_keyboardHook =
            SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardHookProc, g_instance, 0);
        if (!g_keyboardHook) {
            Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        }
    } else if (!install && g_keyboardHook) {
        // Never drop a held-back screenshot key.
        ReplayScreenshotKey();
        g_swallowUpVk = 0;
        UnhookWindowsHookEx(g_keyboardHook);
        g_keyboardHook = nullptr;
    }
}

void ShowLens(bool show) {
    if (show == g_active) {
        return;
    }
    if (show) {
        if (!BuildLens()) {
            return;
        }
        g_active = true;
        RenderFrame();
        ShowWindow(g_lensWnd, SW_SHOWNOACTIVATE);
        SetWindowPos(g_lensWnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        RegisterLensHotkeys(true);
        InstallKeyboardHook(true);
    } else {
        g_active = false;
        ShowWindow(g_lensWnd, SW_HIDE);
        Freeze(false, false);
        InstallKeyboardHook(false);
        RegisterLensHotkeys(false);
        FreeLens();  // Nothing is kept while idle.
    }
}

// Called after a setting changed at runtime.
void ApplyChange() {
    if (g_active) {
        Freeze(false, false);
        if (!BuildLens()) {
            ShowLens(false);
        }
    }
    UpdateTrayTip();
}

void SetZoom(int zoom) {
    g_settings.zoom = std::clamp(zoom, 110, 1600);
    Wh_SetIntValue(L"trayZoom", g_settings.zoom);
    ApplyChange();
}

void ShowTrayMenu() {
    const Settings& s = g_settings;
    HMENU menu = CreatePopupMenu();

    std::wstring toggle = g_active ? L"Hide lens" : L"Show lens";
    UINT mods, vk;
    if (ParseHotkey(s.hotkey, &mods, &vk)) {
        toggle += L"\t" + Trim(s.hotkey);
    }
    AppendMenu(menu, MF_STRING, kCmdToggle, toggle.c_str());
    SetMenuDefaultItem(menu, kCmdToggle, FALSE);
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);

    WCHAR label[64];

    HMENU radius = CreatePopupMenu();
    for (int i = 0; i < (int)ARRAYSIZE(kRadiusChoices); i++) {
        swprintf_s(label, L"%d px", kRadiusChoices[i]);
        AppendMenu(radius,
                   MF_STRING | (kRadiusChoices[i] == s.radius ? MF_CHECKED : 0),
                   kCmdRadiusBase + i, label);
    }
    swprintf_s(label, L"Radius (%d px)", s.radius);
    AppendMenu(menu, MF_POPUP, (UINT_PTR)radius, label);

    HMENU zoom = CreatePopupMenu();
    for (int i = 0; i < (int)ARRAYSIZE(kZoomChoices); i++) {
        swprintf_s(label, L"%.2gx", kZoomChoices[i] / 100.0);
        AppendMenu(zoom,
                   MF_STRING | (kZoomChoices[i] == s.zoom ? MF_CHECKED : 0),
                   kCmdZoomBase + i, label);
    }
    swprintf_s(label, L"Zoom (%.2gx)", s.zoom / 100.0);
    AppendMenu(menu, MF_POPUP, (UINT_PTR)zoom, label);

    HMENU refraction = CreatePopupMenu();
    for (int i = 0; i < (int)ARRAYSIZE(kRefractionChoices); i++) {
        AppendMenu(refraction,
                   MF_STRING | (kRefractionChoices[i].value == s.refraction
                                    ? MF_CHECKED
                                    : 0),
                   kCmdRefractionBase + i, kRefractionChoices[i].name);
    }
    AppendMenu(menu, MF_POPUP, (UINT_PTR)refraction, L"Refraction");

    HMENU chroma = CreatePopupMenu();
    for (int i = 0; i < (int)ARRAYSIZE(kChromaChoices); i++) {
        AppendMenu(
            chroma,
            MF_STRING | (kChromaChoices[i].value == s.chroma ? MF_CHECKED : 0),
            kCmdChromaBase + i, kChromaChoices[i].name);
    }
    AppendMenu(menu, MF_POPUP, (UINT_PTR)chroma, L"Color fringing");

    AppendMenu(menu, MF_STRING | (s.shine ? MF_CHECKED : 0), kCmdShine,
               L"Glass shine");
    AppendMenu(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(menu, MF_STRING, kCmdReset, L"Reset to mod settings");

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(g_msgWnd);
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON |
                                       TPM_NONOTIFY,
                             pt.x, pt.y, 0, g_msgWnd, nullptr);
    PostMessage(g_msgWnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (cmd == kCmdToggle) {
        ShowLens(!g_active);
    } else if (cmd == kCmdShine) {
        g_settings.shine = !g_settings.shine;
        Wh_SetIntValue(L"trayShine", g_settings.shine ? 1 : 0);
        ApplyChange();
    } else if (cmd == kCmdReset) {
        ClearTrayOverrides();
        LoadSettings();
        ApplyChange();
    } else if (cmd >= kCmdRadiusBase &&
               cmd < kCmdRadiusBase + (int)ARRAYSIZE(kRadiusChoices)) {
        g_settings.radius = kRadiusChoices[cmd - kCmdRadiusBase];
        Wh_SetIntValue(L"trayRadius", g_settings.radius);
        ApplyChange();
    } else if (cmd >= kCmdZoomBase &&
               cmd < kCmdZoomBase + (int)ARRAYSIZE(kZoomChoices)) {
        SetZoom(kZoomChoices[cmd - kCmdZoomBase]);
    } else if (cmd >= kCmdRefractionBase &&
               cmd < kCmdRefractionBase +
                         (int)ARRAYSIZE(kRefractionChoices)) {
        g_settings.refraction =
            kRefractionChoices[cmd - kCmdRefractionBase].value;
        Wh_SetIntValue(L"trayRefraction", g_settings.refraction);
        ApplyChange();
    } else if (cmd >= kCmdChromaBase &&
               cmd < kCmdChromaBase + (int)ARRAYSIZE(kChromaChoices)) {
        g_settings.chroma = kChromaChoices[cmd - kCmdChromaBase].value;
        Wh_SetIntValue(L"trayChroma", g_settings.chroma);
        ApplyChange();
    }
}

LRESULT CALLBACK MsgWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                            LPARAM lParam) {
    if (g_taskbarCreatedMsg && msg == g_taskbarCreatedMsg) {
        // Explorer restarted; the icon has to be added again.
        AddTrayIcon();
        return 0;
    }

    switch (msg) {
        case WM_HOTKEY:
            switch (wParam) {
                case kHotkeyToggle:
                    ShowLens(!g_active);
                    return 0;
                case kHotkeyZoomIn:
                    SetZoom((int)lroundf(g_settings.zoom * 1.25f));
                    return 0;
                case kHotkeyZoomOut:
                    SetZoom((int)lroundf(g_settings.zoom / 1.25f));
                    return 0;
                case kHotkeyFreeze:
                    Freeze(!g_frozenManual, true);
                    return 0;
            }
            break;

        case WM_TIMER:
            if (wParam == kTimerUnfreeze) {
                Freeze(false, false);
                return 0;
            }
            if (wParam == kTimerReplayKey) {
                ReplayScreenshotKey();
                return 0;
            }
            break;

        case kMsgTray:
            switch (LOWORD(lParam)) {
                case WM_LBUTTONUP:
                    ShowLens(!g_active);
                    return 0;
                case WM_RBUTTONUP:
                case WM_CONTEXTMENU:
                    ShowTrayMenu();
                    return 0;
            }
            return 0;

        case kMsgSettingsChanged: {
            bool wasActive = g_active;
            ShowLens(false);
            ClearTrayOverrides();
            LoadSettings();
            RegisterOneHotkey(kHotkeyToggle, g_settings.hotkey, L"toggle");
            AddTrayIcon();
            if (wasActive) {
                ShowLens(true);
            }
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK LensWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    if (msg == WM_NCHITTEST) {
        return HTTRANSPARENT;
    }
    if (msg == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThread(LPVOID) {
    // windhawk.exe is not per-monitor DPI aware; make this thread aware so
    // pointer, capture and window coordinates are all physical pixels.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    WNDCLASSEX wc{sizeof(wc)};
    wc.lpfnWndProc = MsgWndProc;
    wc.hInstance = g_instance;
    wc.lpszClassName = L"MagniscopeMsg";
    RegisterClassEx(&wc);

    WNDCLASSEX lc{sizeof(lc)};
    lc.lpfnWndProc = LensWndProc;
    lc.hInstance = g_instance;
    lc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    lc.lpszClassName = L"MagniscopeLens";
    RegisterClassEx(&lc);

    // A hidden top-level window (not message-only) so that it receives the
    // TaskbarCreated broadcast and can own the tray menu.
    g_msgWnd = CreateWindowEx(WS_EX_TOOLWINDOW, wc.lpszClassName,
                              L"Magniscope", WS_POPUP, 0, 0, 0, 0, nullptr,
                              nullptr, g_instance, nullptr);
    g_lensWnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE,
        lc.lpszClassName, L"Magniscope Lens", WS_POPUP, 0, 0, 1, 1, nullptr,
        nullptr, g_instance, nullptr);
    // Same as the lens, but capturable; only shown while frozen.
    g_snapWnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE,
        lc.lpszClassName, L"Magniscope Snapshot", WS_POPUP, 0, 0, 1, 1,
        nullptr, nullptr, g_instance, nullptr);

    if (!g_msgWnd || !g_lensWnd || !g_snapWnd) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        if (g_msgWnd) {
            DestroyWindow(g_msgWnd);
        }
        if (g_lensWnd) {
            DestroyWindow(g_lensWnd);
        }
        if (g_snapWnd) {
            DestroyWindow(g_snapWnd);
        }
        g_initOk = false;
        SetEvent(g_readyEvent);
        return 1;
    }

    if (!SetWindowDisplayAffinity(g_lensWnd, WDA_EXCLUDEFROMCAPTURE)) {
        // Without this the lens would magnify itself. Requires Windows 10
        // 2004 or newer.
        Wh_Log(L"SetWindowDisplayAffinity failed: %u", GetLastError());
    }

    g_taskbarCreatedMsg = RegisterWindowMessage(L"TaskbarCreated");
    ChangeWindowMessageFilterEx(g_msgWnd, g_taskbarCreatedMsg, MSGFLT_ALLOW,
                                nullptr);

    LoadSettings();
    RegisterOneHotkey(kHotkeyToggle, g_settings.hotkey, L"toggle");
    AddTrayIcon();

    g_initOk = true;
    SetEvent(g_readyEvent);

    // High resolution timer for a fixed frame rate (Windows 10 1803+); a
    // regular waitable timer only has ~15.6 ms resolution.
    HANDLE frameTimer = CreateWaitableTimerEx(
        nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_ALL_ACCESS);
    if (!frameTimer) {
        frameTimer = CreateWaitableTimer(nullptr, FALSE, nullptr);
    }
    LARGE_INTEGER qpcFreq;
    QueryPerformanceFrequency(&qpcFreq);
    LONGLONG nextFrame = 0;

    MSG msg;
    unsigned frame = 0;
    bool quit = false;
    while (!quit) {
        // While frozen nothing changes until the next message (unfreeze
        // hotkey or timer).
        if (!g_active || g_frozen) {
            BOOL r = GetMessage(&msg, nullptr, 0, 0);
            if (r <= 0) {
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            continue;
        }

        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        if (quit || !g_active) {
            continue;
        }

        const int fps = g_settings.frameRate;
        if (fps > 0 && frameTimer) {
            LARGE_INTEGER now;
            QueryPerformanceCounter(&now);
            const LONGLONG period = qpcFreq.QuadPart / fps;
            if (now.QuadPart < nextFrame) {
                // Sleep until the next frame is due, waking early for
                // messages (hotkeys, tray clicks).
                LARGE_INTEGER due;
                due.QuadPart =
                    -(LONGLONG)((nextFrame - now.QuadPart) * 10000000.0 /
                                qpcFreq.QuadPart);
                if (due.QuadPart < 0 &&
                    SetWaitableTimer(frameTimer, &due, 0, nullptr, nullptr,
                                     FALSE)) {
                    MsgWaitForMultipleObjects(1, &frameTimer, FALSE, INFINITE,
                                              QS_ALLINPUT);
                    continue;
                }
            }
            nextFrame += period;
            if (nextFrame < now.QuadPart) {
                nextFrame = now.QuadPart + period;
            }
        }

        if (GetTickCount64() < g_thawUntil) {
            // The snapshot window may still be on screen; don't capture it.
        } else {
            RenderFrame();
        }
        if (++frame % 120 == 0) {
            // Stay above windows that became topmost after us.
            SetWindowPos(g_lensWnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        if (fps <= 0 || !frameTimer) {
            // Pace to the display refresh.
            if (FAILED(DwmFlush())) {
                Sleep(8);
            }
        }
    }

    if (frameTimer) {
        CloseHandle(frameTimer);
    }

    ShowLens(false);
    RemoveTrayIcon();
    UnregisterHotKey(g_msgWnd, kHotkeyToggle);
    DestroyWindow(g_snapWnd);
    DestroyWindow(g_lensWnd);
    DestroyWindow(g_msgWnd);
    g_snapWnd = nullptr;
    g_lensWnd = nullptr;
    g_msgWnd = nullptr;
    UnregisterClass(lc.lpszClassName, g_instance);
    UnregisterClass(wc.lpszClassName, g_instance);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Tool mod callbacks

BOOL WhTool_ModInit() {
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      reinterpret_cast<LPCWSTR>(&WorkerThread), &g_instance);

    g_readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, INFINITE);
    if (!g_initOk) {
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_msgWnd) {
        PostMessage(g_msgWnd, kMsgSettingsChanged, 0, 0);
    }
}

void WhTool_ModUninit() {
    if (g_thread) {
        PostThreadMessage(g_threadId, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_thread, 5000) != WAIT_OBJECT_0) {
            Wh_Log(L"The worker thread did not exit in time");
        }
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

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
