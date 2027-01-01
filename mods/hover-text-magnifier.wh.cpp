// ==WindhawkMod==
// @id              hover-text-magnifier
// @name            Hover Text Magnifier (macOS-style)
// @description     On-cursor hover bubble with large text via UI Automation; optional pixel magnifier fallback.
// @version         1.3.5
// @author          Math Shamenson
// @github          https://github.com/insane66613
// @license         MIT
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -lgdi32 -luxtheme -lole32 -loleaut32 -luuid -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
![Hover Text Magnifier](https://i.imgur.com/6f3FTJ6.png)

**Hover Text Magnifier** is a powerful accessibility tool designed to make reading small text effortless, especially on large displays, TVs, or high-DPI monitors where you might sit at a distance.

Inspired by the macOS feature, it displays a high-contrast, large-text bubble for whatever is under your mouse cursor. Unlike standard magnifiers that zoom the entire screen and require constant panning, this tool intelligently extracts the *text itself* and renders it clearly in a dedicated overlay.

## Why use this?
*   **Distance Reading:** Perfect for using a TV as a monitor from the couch. Read file names, menu items, and terminal commands without squinting or leaning forward.
*   **Focus, Don't Zoom:** Magnifying the whole screen can be disorienting. This keeps your context visible while making the specific target readable.
*   **Reclaim Caps Lock:** Make the most underutilized key on your keyboard useful again! Use Caps Lock as a toggle switch to turn text magnification on/off instantly—turning wasted keyboard real estate into a productivity tool.

## Features
*   **Smart Text Extraction:** Uses UI Automation to grab text from buttons, menus, and documents.
*   **Seamless Fallback:** If text isn't available (like in an image), it automatically switches to a pixel magnifier.
*   **Dynamic Sizing:** The bubble expands to fit single words or full paragraphs.
*   **Customizable:** Build for your eyes—choose from High Contrast, Dark, Sepia, or Light themes. Customizable fonts and sizes.
*   **Trigger Modes:** Hold Ctrl (default), toggle with Caps Lock (blocks original Caps Lock function when active), add multiple custom shortcut entries (single keys or modifier+key combos), or set Trigger key to **Custom shortcuts only** to disable the default trigger and rely solely on your custom shortcuts.

## Usage
*   **Default:** Hold **Ctrl** and hover over any text to see it magnified.
*   **Toggle:** Go to settings and set Trigger Key to **CapsLock**. Tap CapsLock to toggle the magnifier on/off permanently.
*   **Additional shortcuts:** Add one or more extra hold-to-show shortcuts in **Additional custom shortcuts** (for example: `F8`, `F9`, `Ctrl+Shift+F9`, or `Ctrl+Alt+F10`). To disable Ctrl and rely only on this list, set **Trigger key** to **Custom shortcuts only**. These shortcuts are checked with `GetAsyncKeyState`, which does not block or consume keys—so the key presses still reach the active app. Empty or invalid entries are ignored. Side-specific modifier names (such as `LCtrl`/`RCtrl`) match either side, and `CapsLock` in this list acts as hold-to-show without blocking OS Caps Lock (use **Trigger key: CapsLock** for toggle/block mode).

## Administrator applications (Windhawk 2.0)
Windhawk 2.0 selects its UIAccess helper host for this mod, enabling accessibility
features in elevated application windows without running the mod as administrator.
Windhawk 1.7.3 retains its normal-user tool host; it cannot inspect elevated
applications. In portable Windhawk 2.0, UIAccess requires the daemon to run
elevated; otherwise the helper falls back to a normal-user host. Neither host
can inspect the secure UAC desktop.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mode: auto
  $name: Mode
  $description: auto=text first (UIA) then optional magnifier fallback.
  $options:
    - auto: Auto (Text then Magnifier fallback)
    - text: Text only
    - magnifier: Magnifier only

- textUnit: paragraph
  $name: Text capture mode
  $options:
    - word: Word (Single word)
    - line: Line (Single line)
    - paragraph: Paragraph (Game changing for reading!)

- triggerKey: ctrl
  $name: Trigger key
  $description: Hold key to show (or toggle with CapsLock).
  $options:
    - none: Always on
    - ctrl: Hold Ctrl
    - alt: Hold Alt
    - shift: Hold Shift
    - win: Hold Win
    - capslock: Toggle CapsLock (Prevents default CapsLock behavior)
    - custom: Custom shortcuts only

- customShortcuts: [""]
  $name: Additional custom shortcuts
  $description: >-
    Optional hold-to-show shortcuts used alongside Trigger key (or alone when
    Trigger key is set to Custom shortcuts only). Supports single keys (e.g.,
    F8, F9) or modifier+key combos (e.g., Ctrl+Shift+F9, Ctrl+Alt+F10).
    Modifiers: Ctrl, Alt, Shift, Win (side-specific names like LCtrl/RCtrl
    match either side). Keys are polled with GetAsyncKeyState and are not
    blocked or consumed, so they still reach the active app. CapsLock here acts
    as hold-to-show without blocking OS CapsLock; use Trigger key: CapsLock for
    toggle/block mode. Empty or invalid entries are ignored.

- colorTheme: dark
  $name: Color Theme
  $options:
    - dark: Dark Mode (Dark Gray BG, White Text)
    - light: Light Mode (White BG, Black Text)
    - high_contrast_black: High Contrast Black
    - high_contrast_white: High Contrast White
    - sepia: Sepia / Soft Reading
    - custom: Custom (Use Advanced Settings)

- bubbleSize: medium
  $name: Bubble Size (Max Dimensions)
  $options:
    - small: Small (Compact)
    - medium: Medium (Standard)
    - large: Large (Long paragraphs)
    - huge: Huge (Full screen width)

- fontStyle: modern
  $name: Font Style
  $options:
    - modern: Modern (Segoe UI)
    - classic: Classic (Arial/Tahoma)
    - serif: Serif (Georgia)
    - monospace: Code (Consolas)

- fontSizePreset: medium
  $name: Text Size
  $options:
    - small: Small
    - medium: Medium
    - large: Large
    - extra_large: Extra Large

- zoomLevel: "250"
  $name: Magnifier Zoom Level
  $options:
    - "150": 150%
    - "200": 200%
    - "250": 250%
    - "300": 300%
    - "350": 350%
    - "400": 400%
    - "500": 500%

- textOpacity: 100
  $name: Text Opacity (%)
  $description: 0 = fully transparent, 100 = fully opaque

- magnifierOpacity: 100
  $name: Magnifier Opacity (%)
  $description: 0 = fully transparent, 100 = fully opaque

- customFontName: Segoe UI
  $name: Custom Font Name
- customTextColor: "0xF5F5F5"
  $name: Custom Text Color
  $description: Use hex (#RRGGBB or 0xRRGGBB) or RGB (255,255,255)
  $options:
    - "0xFFFFFF": White
    - "0xF5F5F5": Soft White
    - "0xE6E6E6": Light Gray
    - "0xC0C0C0": Silver
    - "0x000000": Black
    - "0xFFD700": Gold
    - "0x00FFFF": Cyan
    - "0x00FF00": Green
    - "0xFF0000": Red
    - "0x1E90FF": Dodger Blue
- customBackgroundColor: "0x141414"
  $name: Custom Background Color
  $description: Use hex (#RRGGBB or 0xRRGGBB) or RGB (255,255,255)
  $options:
    - "0x141414": Dark Gray
    - "0x000000": Black
    - "0x1E1E1E": Charcoal
    - "0x2D2D2D": Slate
    - "0x3A3A3A": Steel
    - "0xFFFFFF": White
    - "0xF4ECD8": Sepia
    - "0x0B1D39": Midnight Blue
    - "0x003B2F": Deep Green
    - "0x2B0B3F": Deep Purple
- customBorderColor: "0x5A5A5A"
  $name: Custom Border Color
  $description: Use hex (#RRGGBB or 0xRRGGBB) or RGB (255,255,255)
  $options:
    - "0x5A5A5A": Medium Gray
    - "0x000000": Black
    - "0xFFFFFF": White
    - "0xCCCCCC": Light Gray
    - "0xFFD700": Gold
    - "0x00FFFF": Cyan
    - "0x00FF00": Green
    - "0xFF0000": Red
    - "0x1E90FF": Dodger Blue
    - "0x8A2BE2": Blue Violet
- customTextSize: 26
  $name: Custom Text Size (pt)

- hideWhenNoText: false
  $name: Hide bubble when no text is found
- fallbackToMagnifier: true
  $name: Fallback to magnifier
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <commctrl.h>   // ensures HIMAGELIST exists for uxtheme.h
#include <uxtheme.h>
#include <shellapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <UIAutomation.h>
#include <objbase.h>
#include <oleauto.h>

#include <atomic>
#include <cstdint>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cwctype>


static constexpr wchar_t kHostClassName[] = L"WH_HoverTextMagnifierHost";

typedef struct {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} MAGRECTANGLE;

typedef BOOL (WINAPI *PFNMAGINIT)(void);
typedef BOOL (WINAPI *PFNMAGUNINIT)(void);
typedef BOOL (WINAPI *PFNMAGSETWINDOWSOURCE)(HWND hwnd, MAGRECTANGLE rect);
typedef BOOL (WINAPI *PFNMAGSETWINDOWTRANSFORM)(HWND hwnd, float *matrix);
typedef BOOL (WINAPI *PFNMAGSETWINDOWFILTERLIST)(HWND hwnd, DWORD dwFilterMode, int count, HWND *pHWND);

static constexpr DWORD MW_FILTERMODE_EXCLUDE = 0;

static PFNMAGINIT                 pfnMagInit = nullptr;
static PFNMAGUNINIT               pfnMagUninit = nullptr;
static PFNMAGSETWINDOWSOURCE      pfnMagSetWindowSource = nullptr;
static PFNMAGSETWINDOWTRANSFORM   pfnMagSetWindowTransform = nullptr;
static PFNMAGSETWINDOWFILTERLIST  pfnMagSetWindowFilterList = nullptr;

enum class TriggerKey { None, Ctrl, Alt, Shift, Win, CapsLock, Custom };
enum class Mode { Auto, TextOnly, MagnifierOnly };
enum class HoverTextUnit { Word, Line, Paragraph }; // avoid UIA TextUnit name collision
enum class TextAlign { Left, Center, Right };

struct ShortcutCombo {
    bool reqCtrl = false;
    bool reqAlt = false;
    bool reqShift = false;
    bool reqWin = false;
    UINT vk = 0; // 0 when modifier-only combo (e.g., "Ctrl+Alt")
};

struct AppSettings {
    TriggerKey triggerKey = TriggerKey::Ctrl;
    std::vector<ShortcutCombo> customShortcuts;
    Mode mode = Mode::Auto;
    HoverTextUnit textUnit = HoverTextUnit::Word;

    bool hideWhenNoText = false;
    bool fallbackToMagnifier = true;

    int zoomPercent = 250;

    int bubbleWidth = 520;
    int bubbleHeight = 160;
    int offsetX = 24;
    int offsetY = 24;

    int cornerRadius = 16;
    int borderWidth = 1;
    int textPointSize = 26;
    std::wstring fontName = L"Segoe UI";
    int fontWeight = 600;
    int textColor = 0xF5F5F5;
    TextAlign textAlign = TextAlign::Left;
    int maxLines = 4;
    bool textShadow = true;
    int shadowOffsetX = 1;
    int shadowOffsetY = 1;
    int shadowColor = 0x000000;
    int outlineWidth = 0;
    int outlineColor = 0x000000;
    int backgroundColor = 0x141414;
    int borderColor = 0x5A5A5A;
    int padding = 18;

    int updateIntervalMs = 16;
    int uiaQueryMinIntervalMs = 60;
    int maxTextLen = 220;

    int textOpacityPercent = 100;
    int magnifierOpacityPercent = 100;
};

struct UiaRequest {
    POINT pt{0, 0};
    HoverTextUnit textUnit = HoverTextUnit::Word;
    int maxTextLen = 220;
    uint64_t seq = 0;
    uint64_t settingsGeneration = 0;
    ULONGLONG tick = 0;
    HWND targetWindow = nullptr;
};

enum class UiaProtection { Unknown, Protected, NonProtected };

struct UiaResult {
    POINT pt{0, 0};
    std::wstring text;
    bool valid = false;
    UiaProtection protection = UiaProtection::Unknown;
    uint64_t seq = 0;
    uint64_t settingsGeneration = 0;
    ULONGLONG tick = 0;
    ULONGLONG requestTick = 0;
    HWND targetWindow = nullptr;
};

static bool IsMatchingUiaResult(const UiaResult& result, POINT cursor,
                                HWND targetWindow, uint64_t generation,
                                ULONGLONG nowTick) {
    if (!result.seq || !targetWindow || result.targetWindow != targetWindow ||
        result.settingsGeneration != generation ||
        nowTick < result.tick || nowTick < result.requestTick ||
        nowTick - result.tick > 750 ||
        nowTick - result.requestTick > 2000) {
        return false;
    }
    // Any cursor movement can cross an adjacent control, including a password
    // field. Never reuse UIA text at an unvalidated position.
    return result.pt.x == cursor.x && result.pt.y == cursor.y;
}

struct RuntimeState {
    std::atomic<bool> running{false};
    std::atomic<bool> stopRequested{false};
    std::atomic<bool> workerFinished{true};
    std::thread worker;
    std::thread uiaThread;
    
    // Shared state between Worker and UIA Thread
    std::mutex uiaMutex;
    std::condition_variable uiaCv;
    bool uiaThreadShouldExit = false;
    bool uiaWorkAvailable = false;
    bool uiaRequestInFlight = false;
    UiaRequest uiaRequest;
    UiaResult uiaResult;
    std::atomic<uint64_t> uiaNextSeq{0};
    std::atomic<uint64_t> settingsGeneration{0};

    DWORD threadId = 0;

    HHOOK hKeyboardHook = nullptr;
    std::atomic<bool> capsLockToggleState{false};
    std::atomic<bool> capsLockKeyDown{false};

    HWND hwndHost = nullptr;
    HWND hwndMag = nullptr;
    HMODULE hostClassModule = nullptr;

    HMODULE hMagnification = nullptr;
    bool magReady = false;
    bool magFilterConfigured = false;

    // uia is now owned by uiaThread, do not access from worker thread!
    IUIAutomation* uia = nullptr;
    bool uiaReady = false; // UIA thread only
    std::atomic<bool> uiaOperational{false}; // published to display thread
    bool comInitedHere = false;

    POINT lastCursor{ -1, -1 };
    ULONGLONG lastUiaQueryTick = 0;

    bool visible = false;
    bool showingText = false;
    bool showingMag = false;
    std::wstring currentText;

    // Debounce for text loss to prevent flicker
    ULONGLONG lastValidTextTick = 0;
    ULONGLONG lastModeChangeTick = 0;

    float dpiScale = 1.0f;
    int effectiveBubbleWidth = 520;
    int effectiveBubbleHeight = 160;
    int effectiveOffsetX = 24;
    int effectiveOffsetY = 24;
    int effectiveCornerRadius = 16;
    int effectiveBorderWidth = 1;
    int effectivePadding = 18;

    // Last committed window state
    RECT lastWindowRect = { 0, 0, 0, 0 };
    // Cached Region state to prevent flicker
    int lastRgnW = 0;
    int lastRgnH = 0;
    int lastRgnRadius = -1;

    // Cached Layout
    std::wstring cachedFittedText;
    std::wstring lastFittedTextSource;
    int lastFittedWidth = 0;
    int lastFittedHeight = 0;

    // Cached GDI objects
    HFONT hFont = nullptr;
    HBRUSH hBgBrush = nullptr;
    HPEN hBorderPen = nullptr;

    AppSettings cfg;
};

// Only safe for this dedicated tool process: Wh_ModUninit exits the process.
// Prevent destruction of joinable std::threads if a UIA provider never returns.
[[clang::no_destroy]] static RuntimeState g;

static void UiaWorkerThread();

static UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
static UINT WM_APP_EXIT_THREAD     = WM_APP + 2;

static int ClampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static int RoundToInt(float v) {
    return static_cast<int>(std::round(v));
}

static UINT GetTextAlignFlags() {
    switch (g.cfg.textAlign) {
        case TextAlign::Center: return DT_CENTER;
        case TextAlign::Right:  return DT_RIGHT;
        default:                return DT_LEFT;
    }
}

static std::wstring FitTextToHeight(HDC hdc, const std::wstring& text, int maxWidth, int maxHeight, UINT flags) {
    if (text.empty()) return text;

    RECT rc{ 0, 0, maxWidth, maxHeight };
    RECT calc = rc;
    DrawTextW(hdc, text.c_str(), (int)text.size(), &calc, flags | DT_WORDBREAK | DT_CALCRECT | DT_NOPREFIX);
    if (calc.bottom <= maxHeight) return text;

    std::wstring ell = L"…";
    int lo = 0;
    int hi = (int)text.size();
    std::wstring best = ell;

    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        std::wstring candidate = text.substr(0, mid);
        candidate += ell;

        calc = rc;
        DrawTextW(hdc, candidate.c_str(), (int)candidate.size(), &calc, flags | DT_WORDBREAK | DT_CALCRECT | DT_NOPREFIX);

        if (calc.bottom <= maxHeight) {
            best = candidate;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    return best;
}

static COLORREF ColorFromRGBInt(int rgb) {

    int r = (rgb >> 16) & 0xFF;
    int g = (rgb >> 8) & 0xFF;
    int b = rgb & 0xFF;
    return RGB(r, g, b);
}

static BYTE OpacityPercentToByte(int percent) {
    int p = ClampInt(percent, 0, 100);
    return (BYTE)RoundToInt((float)p * 255.0f / 100.0f);
}

static void ApplyOpacityForMode(bool showText, bool showMag) {
    if (!g.hwndHost) return;

    int percent = g.cfg.textOpacityPercent;
    if (showMag && !showText) {
        percent = g.cfg.magnifierOpacityPercent;
    }

    SetLayeredWindowAttributes(g.hwndHost, 0, OpacityPercentToByte(percent), LWA_ALPHA);
}

static bool TryParseColorSetting(PCWSTR source, int& outColor) {
    if (!source) return false;
    std::wstring text(source);
    const auto nonSpace = [](wchar_t c) { return !iswspace(c); };
    text.erase(text.begin(), std::find_if(text.begin(), text.end(), nonSpace));
    text.erase(std::find_if(text.rbegin(), text.rend(), nonSpace).base(),
               text.end());
    if (text.empty()) return false;

    const bool wrappedRgb = _wcsnicmp(text.c_str(), L"rgb(", 4) == 0;
    if (wrappedRgb || text.find(L',') != std::wstring::npos ||
        text.find_first_of(L" \t") != std::wstring::npos) {
        if (wrappedRgb && text.back() != L')') return false;
        const std::wstring values = wrappedRgb ?
            text.substr(4, text.size() - 5) : text;
        int r = -1, g = -1, b = -1;
        wchar_t extra = 0;
        const bool commas = values.find(L',') != std::wstring::npos;
        const int count = commas ?
            swscanf_s(values.c_str(), L" %d , %d , %d %c",
                      &r, &g, &b, &extra, 1) :
            swscanf_s(values.c_str(), L" %d %d %d %c",
                      &r, &g, &b, &extra, 1);
        if (count != 3 ||
            r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            return false;
        }
        outColor = (r << 16) | (g << 8) | b;
        return true;
    }

    const wchar_t* digits = text.c_str();
    int base = 10;
    if (*digits == L'#') { ++digits; base = 16; }
    else if (_wcsnicmp(digits, L"0x", 2) == 0) {
        digits += 2;
        base = 16;
    } else if (text.find_first_of(L"ABCDEFabcdef") != std::wstring::npos &&
               std::all_of(text.begin(), text.end(),
                           [](wchar_t c) { return iswxdigit(c) != 0; })) {
        base = 16; // Preserve legacy unprefixed hex with A-F letters.
    }
    if (!*digits) return false;
    wchar_t* endPtr = nullptr;
    unsigned long value = wcstoul(digits, &endPtr, base);
    if (endPtr == digits || *endPtr != L'\0' || value > 0xFFFFFFUL ||
        (base == 10 && !std::all_of(text.begin(), text.end(),
                       [](wchar_t c) { return iswdigit(c) != 0; }))) {
        return false;
    }
    outColor = (int)value;
    return true;
}

static void FreeGraphicsResources() {
    if (g.hFont) { DeleteObject(g.hFont); g.hFont = nullptr; }
    if (g.hBgBrush) { DeleteObject(g.hBgBrush); g.hBgBrush = nullptr; }
    if (g.hBorderPen) { DeleteObject(g.hBorderPen); g.hBorderPen = nullptr; }
}

static void UpdateGraphicsResources() {
    FreeGraphicsResources();
    g.lastFittedTextSource.clear();

    LOGFONTW lf{};
    lf.lfHeight = -RoundToInt(g.cfg.textPointSize * g.dpiScale * 96.0f / 72.0f); // Approximate point-to-pixel
    lf.lfWeight = g.cfg.fontWeight;
    lstrcpynW(lf.lfFaceName, g.cfg.fontName.c_str(), LF_FACESIZE);
    lf.lfQuality = CLEARTYPE_QUALITY;
    g.hFont = CreateFontIndirectW(&lf);

    g.hBgBrush = CreateSolidBrush(ColorFromRGBInt(g.cfg.backgroundColor));

    if (g.effectiveBorderWidth > 0) {
        g.hBorderPen = CreatePen(PS_SOLID, g.effectiveBorderWidth, ColorFromRGBInt(g.cfg.borderColor));
    }
}


static float GetDpiScaleForPoint(POINT pt) {
    typedef HRESULT(WINAPI* GetDpiForMonitor_t)(HMONITOR, int, UINT*, UINT*);
    static GetDpiForMonitor_t pGetDpiForMonitor = []() -> GetDpiForMonitor_t {
        HMODULE hShcore = GetModuleHandleW(L"Shcore.dll");
        if (!hShcore) {
            hShcore = LoadLibraryExW(L"Shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        if (!hShcore) return nullptr;
        return (GetDpiForMonitor_t)GetProcAddress(hShcore, "GetDpiForMonitor");
    }();

    const int MDT_EFFECTIVE_DPI = 0;
    HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (pGetDpiForMonitor && hm) {
        UINT dpiX = 0, dpiY = 0;
        if (SUCCEEDED(pGetDpiForMonitor(hm, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX > 0) {
            return (float)dpiX / 96.0f;
        }
    }

    HDC hdc = GetDC(nullptr);
    int dpi = hdc ? GetDeviceCaps(hdc, LOGPIXELSX) : 96;
    if (hdc) ReleaseDC(nullptr, hdc);
    if (dpi <= 0) dpi = 96;
    return (float)dpi / 96.0f;
}

static void UpdateEffectiveSizing(POINT pt) {
    float newScale = GetDpiScaleForPoint(pt);
    bool scaleChanged = (std::abs(newScale - g.dpiScale) > 0.001f);
    g.dpiScale = newScale;

    g.effectiveBubbleWidth = std::max(1, RoundToInt(g.cfg.bubbleWidth * g.dpiScale));
    g.effectiveBubbleHeight = std::max(1, RoundToInt(g.cfg.bubbleHeight * g.dpiScale));
    g.effectiveOffsetX = RoundToInt(g.cfg.offsetX * g.dpiScale);
    g.effectiveOffsetY = RoundToInt(g.cfg.offsetY * g.dpiScale);
    g.effectiveCornerRadius = std::max(0, RoundToInt(g.cfg.cornerRadius * g.dpiScale));
    g.effectiveBorderWidth = std::max(0, RoundToInt(g.cfg.borderWidth * g.dpiScale));
    g.effectivePadding = std::max(1, RoundToInt(g.cfg.padding * g.dpiScale));

    // If scale changed or resources are missing (first run), recreate them
    if (scaleChanged || !g.hFont) {
        UpdateGraphicsResources();
    }
}


static std::wstring TrimAndCollapse(const std::wstring& in) {
    std::wstring s = in;
    for (auto& ch : s) {
        if (ch == L'\r' || ch == L'\n' || ch == L'\t') ch = L' ';
    }
    while (!s.empty() && s.front() == L' ') s.erase(s.begin());
    while (!s.empty() && s.back() == L' ')  s.pop_back();

    std::wstring out;
    out.reserve(s.size());
    bool prevSpace = false;
    for (wchar_t c : s) {
        bool space = (c == L' ');
        if (space) {
            if (!prevSpace) out.push_back(L' ');
        } else {
            out.push_back(c);
        }
        prevSpace = space;
    }
    return out;
}

static void EnsureCapsLockOff() {
    if ((GetKeyState(VK_CAPITAL) & 0x1) == 0) return;

    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CAPITAL;

    inputs[1] = inputs[0];
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(2, inputs, sizeof(INPUT));
}

static std::wstring TrimAndLower(const std::wstring& in) {
    const auto nonSpace = [](wchar_t c) { return !iswspace(c); };
    auto start = std::find_if(in.begin(), in.end(), nonSpace);
    auto end = std::find_if(in.rbegin(), in.rend(), nonSpace).base();
    if (start >= end) return L"";
    std::wstring out(start, end);
    for (auto& ch : out) ch = static_cast<wchar_t>(towlower(ch));
    return out;
}

static bool TryParseKeyToken(const std::wstring& token, UINT& outVk) {
    if (token.empty()) return false;

    if (token.size() == 1) {
        wchar_t c = token[0];
        if (c >= L'a' && c <= L'z') {
            outVk = static_cast<UINT>(L'A' + (c - L'a'));
            return true;
        }
        if (c >= L'0' && c <= L'9') {
            outVk = static_cast<UINT>(c);
            return true;
        }
    }

    if (token.size() >= 2 && token[0] == L'f') {
        bool allDigits = std::all_of(token.begin() + 1, token.end(),
                                     [](wchar_t c) { return c >= L'0' && c <= L'9'; });
        if (allDigits) {
            int fNum = _wtoi(token.c_str() + 1);
            if (fNum >= 1 && fNum <= 24) {
                outVk = static_cast<UINT>(VK_F1 + (fNum - 1));
                return true;
            }
        }
    }

    if (token.size() == 4 && token.compare(0, 3, L"num") == 0 &&
        token[3] >= L'0' && token[3] <= L'9') {
        outVk = static_cast<UINT>(VK_NUMPAD0 + (token[3] - L'0'));
        return true;
    }

    static const struct {
        const wchar_t* name;
        UINT vk;
    } kNamedKeys[] = {
        { L"capslock", VK_CAPITAL }, { L"caps", VK_CAPITAL },
        { L"space", VK_SPACE }, { L"spacebar", VK_SPACE },
        { L"tab", VK_TAB },
        { L"enter", VK_RETURN }, { L"return", VK_RETURN },
        { L"esc", VK_ESCAPE }, { L"escape", VK_ESCAPE },
        { L"backspace", VK_BACK }, { L"bs", VK_BACK }, { L"back", VK_BACK },
        { L"delete", VK_DELETE }, { L"del", VK_DELETE },
        { L"insert", VK_INSERT }, { L"ins", VK_INSERT },
        { L"home", VK_HOME }, { L"end", VK_END },
        { L"pageup", VK_PRIOR }, { L"pgup", VK_PRIOR },
        { L"pagedown", VK_NEXT }, { L"pgdn", VK_NEXT },
        { L"up", VK_UP }, { L"down", VK_DOWN },
        { L"left", VK_LEFT }, { L"right", VK_RIGHT },
        { L"pause", VK_PAUSE }, { L"scrolllock", VK_SCROLL },
        { L"numlock", VK_NUMLOCK },
        { L"printscreen", VK_SNAPSHOT }, { L"prtsc", VK_SNAPSHOT },
        { L"apps", VK_APPS }, { L"context", VK_APPS },
        { L"tilde", VK_OEM_3 }, { L"grave", VK_OEM_3 }, { L"backtick", VK_OEM_3 },
        { L"minus", VK_OEM_MINUS }, { L"plus", VK_OEM_PLUS },
        { L"equals", VK_OEM_PLUS }, { L"equal", VK_OEM_PLUS },
        { L"comma", VK_OEM_COMMA }, { L"period", VK_OEM_PERIOD }, { L"dot", VK_OEM_PERIOD },
        { L"slash", VK_OEM_2 }, { L"backslash", VK_OEM_5 },
        { L"semicolon", VK_OEM_1 }, { L"quote", VK_OEM_7 },
        { L"lbracket", VK_OEM_4 }, { L"rbracket", VK_OEM_6 },
        { L"numadd", VK_ADD }, { L"numsub", VK_SUBTRACT },
        { L"nummul", VK_MULTIPLY }, { L"numdiv", VK_DIVIDE },
        { L"numdec", VK_DECIMAL },
        { L"xbutton1", VK_XBUTTON1 }, { L"mouse4", VK_XBUTTON1 },
        { L"xbutton2", VK_XBUTTON2 }, { L"mouse5", VK_XBUTTON2 },
        { L"mbutton", VK_MBUTTON }, { L"middle", VK_MBUTTON },
    };

    for (const auto& entry : kNamedKeys) {
        if (token == entry.name) {
            outVk = entry.vk;
            return true;
        }
    }
    return false;
}

static bool TryParseShortcut(PCWSTR raw, ShortcutCombo& out) {
    out = ShortcutCombo{};
    if (!*raw) return false;
    std::wstring trimmed = TrimAndLower(raw);
    if (trimmed.empty()) return false;

    size_t pos = 0;
    while (pos <= trimmed.size()) {
        size_t plusPos = trimmed.find(L'+', pos);
        std::wstring part = (plusPos == std::wstring::npos)
            ? trimmed.substr(pos)
            : trimmed.substr(pos, plusPos - pos);
        std::wstring tok = TrimAndLower(part);
        if (tok.empty()) return false; // reject leading/trailing/consecutive '+'

        if (tok == L"ctrl" || tok == L"control" || tok == L"lctrl" || tok == L"rctrl") {
            out.reqCtrl = true;
        } else if (tok == L"alt" || tok == L"menu" || tok == L"lalt" || tok == L"ralt") {
            out.reqAlt = true;
        } else if (tok == L"shift" || tok == L"lshift" || tok == L"rshift") {
            out.reqShift = true;
        } else if (tok == L"win" || tok == L"windows" || tok == L"lwin" ||
                   tok == L"rwin" || tok == L"super" || tok == L"meta") {
            out.reqWin = true;
        } else {
            if (out.vk != 0) return false; // only one non-modifier key per combo
            UINT parsedVk = 0;
            if (!TryParseKeyToken(tok, parsedVk)) return false;
            out.vk = parsedVk;
        }

        if (plusPos == std::wstring::npos) break;
        pos = plusPos + 1;
    }

    return out.vk != 0 || out.reqCtrl || out.reqAlt || out.reqShift || out.reqWin;
}

static bool IsShortcutDown(const ShortcutCombo& sc) {
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    if (sc.reqCtrl && !(down(VK_LCONTROL) || down(VK_RCONTROL))) return false;
    if (sc.reqAlt && !(down(VK_LMENU) || down(VK_RMENU))) return false;
    if (sc.reqShift && !(down(VK_LSHIFT) || down(VK_RSHIFT))) return false;
    if (sc.reqWin && !(down(VK_LWIN) || down(VK_RWIN))) return false;
    if (sc.vk != 0) {
        return down(static_cast<int>(sc.vk));
    }
    return sc.reqCtrl || sc.reqAlt || sc.reqShift || sc.reqWin;
}

static bool IsTriggerDown(TriggerKey k) {
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    switch (k) {
        case TriggerKey::None:     return true;
        case TriggerKey::Ctrl:     return down(VK_LCONTROL) || down(VK_RCONTROL);
        case TriggerKey::Alt:      return down(VK_LMENU) || down(VK_RMENU);
        case TriggerKey::Shift:    return down(VK_LSHIFT) || down(VK_RSHIFT);
        case TriggerKey::Win:      return down(VK_LWIN) || down(VK_RWIN);
        case TriggerKey::CapsLock: return g.capsLockToggleState;
        case TriggerKey::Custom:   return false;
        default: return false;
    }
}

static bool IsAnyTriggerDown() {
    if (IsTriggerDown(g.cfg.triggerKey)) return true;
    for (const auto& sc : g.cfg.customShortcuts) {
        if (IsShortcutDown(sc)) return true;
    }
    return false;
}

static void LoadSettings() {
    auto trig = WindhawkUtils::StringSetting::make(L"triggerKey");
    auto mode = WindhawkUtils::StringSetting::make(L"mode");
    auto unit = WindhawkUtils::StringSetting::make(L"textUnit");

    if (wcscmp(trig, L"none") == 0) g.cfg.triggerKey = TriggerKey::None;
    else if (wcscmp(trig, L"alt") == 0) g.cfg.triggerKey = TriggerKey::Alt;
    else if (wcscmp(trig, L"shift") == 0) g.cfg.triggerKey = TriggerKey::Shift;
    else if (wcscmp(trig, L"win") == 0) g.cfg.triggerKey = TriggerKey::Win;
    else if (wcscmp(trig, L"capslock") == 0) g.cfg.triggerKey = TriggerKey::CapsLock;
    else if (wcscmp(trig, L"custom") == 0) g.cfg.triggerKey = TriggerKey::Custom;
    else g.cfg.triggerKey = TriggerKey::Ctrl;

    if (g.cfg.triggerKey != TriggerKey::CapsLock) {
        g.capsLockToggleState = false;
        g.capsLockKeyDown = false;
    }

    // --- Additional custom shortcuts (array) ---
    g.cfg.customShortcuts.clear();
    static constexpr int kMaxCustomShortcuts = 64;
    for (int i = 0; i < kMaxCustomShortcuts; ++i) {
        auto entry = WindhawkUtils::StringSetting::make(L"customShortcuts[%d]", i);
        if (*entry) {
            ShortcutCombo parsed{};
            if (TryParseShortcut(entry, parsed)) {
                g.cfg.customShortcuts.push_back(parsed);
            } else if (!TrimAndLower(entry.get()).empty()) {
                Wh_Log(L"Ignoring invalid customShortcuts[%d]: %s", i, entry.get());
            }
        }
    }

    if (wcscmp(mode, L"text") == 0) g.cfg.mode = Mode::TextOnly;
    else if (wcscmp(mode, L"magnifier") == 0) g.cfg.mode = Mode::MagnifierOnly;
    else g.cfg.mode = Mode::Auto;

    if (wcscmp(unit, L"line") == 0) g.cfg.textUnit = HoverTextUnit::Line;
    else if (wcscmp(unit, L"paragraph") == 0) g.cfg.textUnit = HoverTextUnit::Paragraph;
    else g.cfg.textUnit = HoverTextUnit::Word;

    // --- Font Style Presets ---
    auto fStyle = WindhawkUtils::StringSetting::make(L"fontStyle");
    if (wcscmp(fStyle, L"monospace") == 0) g.cfg.fontName = L"Consolas";
    else if (wcscmp(fStyle, L"serif") == 0) g.cfg.fontName = L"Georgia";
    else if (wcscmp(fStyle, L"classic") == 0) g.cfg.fontName = L"Arial";
    else g.cfg.fontName = L"Segoe UI"; // modern/default

    // --- Size Preset ---
    auto fSize = WindhawkUtils::StringSetting::make(L"fontSizePreset");
    int sizePt = 26;
    if (wcscmp(fSize, L"small") == 0) sizePt = 18;
    else if (wcscmp(fSize, L"large") == 0) sizePt = 32;
    else if (wcscmp(fSize, L"extra_large") == 0) sizePt = 42;
    else sizePt = 24; // medium
    g.cfg.textPointSize = sizePt;

    // --- Bubble Size Preset ---
    auto bSize = WindhawkUtils::StringSetting::make(L"bubbleSize");
    if (wcscmp(bSize, L"small") == 0) {
        g.cfg.bubbleWidth = 300; g.cfg.bubbleHeight = 160; g.cfg.maxLines = 10; g.cfg.maxTextLen = 500;
    } else if (wcscmp(bSize, L"large") == 0) {
        g.cfg.bubbleWidth = 800; g.cfg.bubbleHeight = 400; g.cfg.maxLines = 40; g.cfg.maxTextLen = 2000;
    } else if (wcscmp(bSize, L"huge") == 0) {
        g.cfg.bubbleWidth = 1400; g.cfg.bubbleHeight = 800; g.cfg.maxLines = 80; g.cfg.maxTextLen = 4000;
    } else { // medium
        g.cfg.bubbleWidth = 500; g.cfg.bubbleHeight = 250; g.cfg.maxLines = 20; g.cfg.maxTextLen = 1000;
    }

    // --- Zoom Preset ---
    // String options are required by Windhawk; migrate saved integer values.
    auto zoomSetting = WindhawkUtils::StringSetting::make(L"zoomLevel");
    wchar_t* zoomEnd = nullptr;
    long selectedZoom = wcstol(zoomSetting.get(), &zoomEnd, 10);
    if (zoomEnd == zoomSetting.get() || *zoomEnd != L'\0' ||
        selectedZoom <= 0 || selectedZoom > 500) {
        selectedZoom = Wh_GetIntSetting(L"zoomLevel");
    }
    if (selectedZoom < 150 || selectedZoom > 500) selectedZoom = 250;
    g.cfg.zoomPercent = static_cast<int>(selectedZoom);

    // --- Color Theme Presets ---
    auto theme = WindhawkUtils::StringSetting::make(L"colorTheme");

    // Default Dark
    g.cfg.backgroundColor = 0x141414;
    g.cfg.textColor = 0xF5F5F5;
    g.cfg.borderColor = 0x5A5A5A;
    g.cfg.shadowColor = 0x000000;
    g.cfg.borderWidth = 1;
    g.cfg.textShadow = true;

    if (wcscmp(theme, L"light") == 0) {
        g.cfg.backgroundColor = 0xFFFFFF;
        g.cfg.textColor = 0x000000;
        g.cfg.borderColor = 0xCCCCCC;
        g.cfg.shadowColor = 0xAAAAAA;
    } else if (wcscmp(theme, L"high_contrast_black") == 0) {
        g.cfg.backgroundColor = 0x000000;
        g.cfg.textColor = 0xFFFFFF;
        g.cfg.borderColor = 0xFFFFFF;
        g.cfg.borderWidth = 2;
        g.cfg.textShadow = false;
    } else if (wcscmp(theme, L"high_contrast_white") == 0) {
        g.cfg.backgroundColor = 0xFFFFFF;
        g.cfg.textColor = 0x000000;
        g.cfg.borderColor = 0x000000;
        g.cfg.borderWidth = 2;
        g.cfg.textShadow = false;
    } else if (wcscmp(theme, L"sepia") == 0) {
        g.cfg.backgroundColor = 0xF4ECD8;
        g.cfg.textColor = 0x5F4B32;
        g.cfg.borderColor = 0xD4C4A8;
        g.cfg.shadowColor = 0xD4C4A8;
    } else if (wcscmp(theme, L"custom") == 0) {
        // Read advanced custom settings overrides
        auto cFont = WindhawkUtils::StringSetting::make(L"customFontName");
        if (*cFont) g.cfg.fontName = cFont.get();

        int cSize = Wh_GetIntSetting(L"customTextSize");
        if (cSize > 0) g.cfg.textPointSize = ClampInt(cSize, 5, 200);

        auto cTextColor = WindhawkUtils::StringSetting::make(L"customTextColor");
        auto cBackgroundColor = WindhawkUtils::StringSetting::make(L"customBackgroundColor");
        auto cBorderColor = WindhawkUtils::StringSetting::make(L"customBorderColor");

        int parsedColor = 0;
        if (TryParseColorSetting(cTextColor, parsedColor)) {
            g.cfg.textColor = parsedColor;
        }

        if (TryParseColorSetting(cBackgroundColor, parsedColor)) {
            g.cfg.backgroundColor = parsedColor;
        }

        if (TryParseColorSetting(cBorderColor, parsedColor)) {
            g.cfg.borderColor = parsedColor;
        }
    }

    g.cfg.hideWhenNoText = Wh_GetIntSetting(L"hideWhenNoText") != 0;
    g.cfg.fallbackToMagnifier = Wh_GetIntSetting(L"fallbackToMagnifier") != 0;

    g.cfg.textOpacityPercent = ClampInt(Wh_GetIntSetting(L"textOpacity"), 0, 100);
    g.cfg.magnifierOpacityPercent = ClampInt(Wh_GetIntSetting(L"magnifierOpacity"), 0, 100);
    g.cfg.cornerRadius = 16;
    g.cfg.padding = 18;
    g.cfg.offsetX = 24; g.cfg.offsetY = 24;

    g.cfg.updateIntervalMs      = 16; // Fixed 60fps
    g.cfg.uiaQueryMinIntervalMs = 60; // Fixed sensible default

    /*
    Wh_Log(L"Settings Loaded: Trigger=%d, Mode=%d, Theme=%s, Zoom=%d",
        (int)g.cfg.triggerKey, (int)g.cfg.mode, theme.get(), g.cfg.zoomPercent);
    */
    // Refresh graphics resources since settings (colors/fonts) changed
    // We need a valid DPI scale; if not set yet, guess 1.0 or wait until first paint.
    // Ideally we update them on TickUpdate/sizing, but fonts/colors only change here.
    // Re-creating them in UpdateEffectiveSizing would be too frequent.
    // Let's assume standard DPI for initial load, or rely on UpdateEffectiveSizing calling us?
    // Actually, UpdateEffectiveSizing changes sizes, which affects font size.
    // So we should just flag them dirty or update them when sizing changes.
    g.settingsGeneration.fetch_add(1, std::memory_order_relaxed);
    // Don't carry text, visibility, or debounce state across a settings change.
    g.currentText.clear();
    g.showingText = false;
    g.showingMag = false;
    g.lastValidTextTick = 0;
    g.lastModeChangeTick = 0;
    if (g.hwndHost) ShowWindow(g.hwndHost, SW_HIDE);
    g.visible = false;
    g.lastWindowRect = { 0, 0, 0, 0 };
    g.lastRgnW = 0;
    g.lastRgnH = 0;
    g.lastRgnRadius = -1;
    g.lastFittedTextSource.clear();
    g.cachedFittedText.clear();
    g.effectiveBorderWidth = std::max(0, RoundToInt(g.cfg.borderWidth * g.dpiScale));
    UpdateGraphicsResources();
}

static LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT* p = (KBDLLHOOKSTRUCT*)lParam;
        if (p->flags & LLKHF_INJECTED) {
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        }
        if (g.cfg.triggerKey == TriggerKey::CapsLock && p->vkCode == VK_CAPITAL) {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                bool wasDown = g.capsLockKeyDown.exchange(true);
                if (!wasDown) {
                    g.capsLockToggleState = !g.capsLockToggleState;
                    EnsureCapsLockOff();
                    // Log toggle state for debugging
                    // Wh_Log(L"CapsLock Toggled: %s", g.capsLockToggleState ? L"ON" : L"OFF");
                }
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                g.capsLockKeyDown = false;
            }
            return 1; // Block the key
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static void InstallHooks() {
    if (!g.hKeyboardHook) {
        HMODULE hMod = nullptr;
        GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            (LPCWSTR)&LowLevelKeyboardProc,
            &hMod
        );

        g.hKeyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, hMod, 0);
        if (!g.hKeyboardHook) {
            Wh_Log(L"Failed to install keyboard hook. CapsLock toggle will not work.");
        }
    }
}

static void UninstallHooks() {
    if (g.hKeyboardHook) {
        UnhookWindowsHookEx(g.hKeyboardHook);
        g.hKeyboardHook = nullptr;
    }
}

static bool InitMagnification() {
    g.hMagnification = LoadLibraryExW(L"Magnification.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g.hMagnification) return false;

    pfnMagInit = (PFNMAGINIT)GetProcAddress(g.hMagnification, "MagInitialize");
    pfnMagUninit = (PFNMAGUNINIT)GetProcAddress(g.hMagnification, "MagUninitialize");
    pfnMagSetWindowSource = (PFNMAGSETWINDOWSOURCE)GetProcAddress(g.hMagnification, "MagSetWindowSource");
    pfnMagSetWindowTransform = (PFNMAGSETWINDOWTRANSFORM)GetProcAddress(g.hMagnification, "MagSetWindowTransform");
    pfnMagSetWindowFilterList = (PFNMAGSETWINDOWFILTERLIST)GetProcAddress(g.hMagnification, "MagSetWindowFilterList");

    if (!pfnMagInit || !pfnMagUninit || !pfnMagSetWindowSource || !pfnMagSetWindowTransform) {
        FreeLibrary(g.hMagnification);
        g.hMagnification = nullptr;
        return false;
    }

    if (!pfnMagInit()) {
        FreeLibrary(g.hMagnification);
        g.hMagnification = nullptr;
        return false;
    }

    g.magReady = true;
    return true;
}

static void UninitMagnification() {
    if (g.magReady && pfnMagUninit) pfnMagUninit();
    g.magReady = false;

    if (g.hMagnification) {
        FreeLibrary(g.hMagnification);
        g.hMagnification = nullptr;
    }
}

static bool InitUIA() {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (SUCCEEDED(hr)) {
        g.comInitedHere = true;
    } else {
        // An STA or other incompatible apartment is not a valid UIA worker.
        Wh_Log(L"UIA MTA initialization failed: 0x%08X", (unsigned)hr);
        g.uiaReady = false;
        g.uia = nullptr;
        return false;
    }

    // CUIAutomation8 implements IUIAutomation2; the legacy CUIAutomation
    // class does not. The timeout interface below is mandatory.
    hr = CoCreateInstance(CLSID_CUIAutomation8, nullptr, CLSCTX_INPROC_SERVER,
                          IID_IUIAutomation, (void**)&g.uia);
    if (FAILED(hr) || !g.uia) {
        g.uiaReady = false;
        g.uia = nullptr;
        if (g.comInitedHere) {
            CoUninitialize();
            g.comInitedHere = false;
        }
        return false;
    }

    // These timeouts bound individual UIA provider operations, NOT the entire
    // extraction or shutdown. Disable text extraction if unavailable.
    IUIAutomation2* uia2 = nullptr;
    const HRESULT queryHr = g.uia->QueryInterface(IID_IUIAutomation2,
                                                  (void**)&uia2);
    HRESULT connectionHr = E_NOINTERFACE;
    HRESULT transactionHr = E_NOINTERFACE;
    if (SUCCEEDED(queryHr) && uia2) {
        connectionHr = uia2->put_ConnectionTimeout(1000);
        transactionHr = uia2->put_TransactionTimeout(1000);
        uia2->Release();
    }
    const bool uiaTimeoutsConfigured = SUCCEEDED(queryHr) &&
        SUCCEEDED(connectionHr) && SUCCEEDED(transactionHr);
    if (!uiaTimeoutsConfigured) {
        Wh_Log(L"UIA timeouts unavailable (QI=0x%08X, conn=0x%08X, txn=0x%08X); text disabled",
               (unsigned)queryHr, (unsigned)connectionHr, (unsigned)transactionHr);
        g.uia->Release();
        g.uia = nullptr;
        if (g.comInitedHere) {
            CoUninitialize();
            g.comInitedHere = false;
        }
        g.uiaReady = false;
        return false;
    }

    g.uiaReady = true;
    return true;
}

static void UninitUIA() {
    if (g.uia) {
        g.uia->Release();
        g.uia = nullptr;
    }
    g.uiaReady = false;

    if (g.comInitedHere) {
        CoUninitialize();
        g.comInitedHere = false;
    }
}

static bool TryExtractTextAtPoint(const UiaRequest& request, std::wstring& outText,
                                  UiaProtection& protection) {
    outText.clear();
    protection = UiaProtection::Unknown;
    if (!g.uiaReady || !g.uia) return false;

    const POINT pt = request.pt;
    const int maxTextLen = std::max(1, request.maxTextLen);
    // Cooperative deadline only: it cannot interrupt a blocked COM operation.
    const auto shouldStop = [&]() {
        return g.stopRequested.load(std::memory_order_acquire) ||
               GetTickCount64() - request.tick >= 1800;
    };
    if (shouldStop()) return false;

    IUIAutomationElement* el = nullptr;
    HRESULT hr = g.uia->ElementFromPoint(pt, &el);
    if (FAILED(hr) || !el) return false;

    // Do not read UIA value, text, or name from password controls.
    // Use ignoreDefaultValue=TRUE so an unsupported property isn't accepted
    // as an explicit FALSE.
    VARIANT password{};
    const HRESULT passwordHr = el->GetCurrentPropertyValueEx(
        UIA_IsPasswordPropertyId, TRUE, &password);
    if (SUCCEEDED(passwordHr) && password.vt == VT_BOOL) {
        if (password.boolVal == VARIANT_TRUE) {
            protection = UiaProtection::Protected;
        } else if (password.boolVal == VARIANT_FALSE) {
            protection = UiaProtection::NonProtected;
        }
    }
    VariantClear(&password);

    if (protection != UiaProtection::NonProtected || shouldStop()) {
        el->Release();
        return false;
    }

    auto pickUnit = [&request]() -> TextUnit {
        switch (request.textUnit) {
            case HoverTextUnit::Line:      return TextUnit_Line;
            case HoverTextUnit::Paragraph: return TextUnit_Paragraph;
            default:                       return TextUnit_Word;
        }
    };

    IUIAutomationTextPattern2* tp2 = nullptr;
    hr = el->GetCurrentPatternAs(UIA_TextPattern2Id, IID_IUIAutomationTextPattern2, (void**)&tp2);
    if (SUCCEEDED(hr) && tp2) {
        IUIAutomationTextRange* range = nullptr;
        hr = tp2->RangeFromPoint(pt, &range);
        if (SUCCEEDED(hr) && range) {
            range->ExpandToEnclosingUnit(pickUnit());
            BSTR b = nullptr;
            range->GetText(maxTextLen, &b);
            if (b) { outText.assign(b, SysStringLen(b)); SysFreeString(b); }
            range->Release();
        }
        tp2->Release();
        outText = TrimAndCollapse(outText);
        if (!outText.empty()) {
            const bool accepted = !shouldStop();
            if (!accepted) outText.clear();
            el->Release();
            return accepted;
        }
    }

    if (shouldStop()) { el->Release(); return false; }
    IUIAutomationTextPattern* tp = nullptr;
    hr = el->GetCurrentPatternAs(UIA_TextPatternId, IID_IUIAutomationTextPattern, (void**)&tp);
    if (SUCCEEDED(hr) && tp) {
        IUIAutomationTextRange* range = nullptr;
        hr = tp->RangeFromPoint(pt, &range);
        if (SUCCEEDED(hr) && range) {
            range->ExpandToEnclosingUnit(pickUnit());
            BSTR b = nullptr;
            range->GetText(maxTextLen, &b);
            if (b) { outText.assign(b, SysStringLen(b)); SysFreeString(b); }
            range->Release();
        }
        tp->Release();
        outText = TrimAndCollapse(outText);
        if (!outText.empty()) {
            const bool accepted = !shouldStop();
            if (!accepted) outText.clear();
            el->Release();
            return accepted;
        }
    }

    if (shouldStop()) { el->Release(); return false; }
    IUIAutomationValuePattern* vp = nullptr;
    hr = el->GetCurrentPatternAs(UIA_ValuePatternId, IID_IUIAutomationValuePattern, (void**)&vp);
    if (SUCCEEDED(hr) && vp) {
        BSTR b = nullptr;
        vp->get_CurrentValue(&b);
        if (b) { outText.assign(b, SysStringLen(b)); SysFreeString(b); }
        vp->Release();
        outText = TrimAndCollapse(outText);
        if ((int)outText.size() > maxTextLen) outText.resize(maxTextLen);
        if (!outText.empty()) {
            const bool accepted = !shouldStop();
            if (!accepted) outText.clear();
            el->Release();
            return accepted;
        }
    }

    if (shouldStop()) { el->Release(); return false; }
    BSTR name = nullptr;
    el->get_CurrentName(&name);
    if (name) { outText.assign(name, SysStringLen(name)); SysFreeString(name); }
    el->Release();
    outText = TrimAndCollapse(outText);
    if ((int)outText.size() > maxTextLen) outText.resize(maxTextLen);
    if (shouldStop()) outText.clear();
    return !outText.empty();
}

static RECT GetWorkAreaForPoint(POINT pt) {
    RECT work{};
    HMONITOR hm = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (hm && GetMonitorInfo(hm, &mi)) {
        work = mi.rcWork;
    } else {
        SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0);
    }
    return work;
}

static void ApplyRoundedRegion(HWND hwnd, int w, int h, int radius) {
    if (w == g.lastRgnW && h == g.lastRgnH && radius == g.lastRgnRadius) {
        return;
    }
    g.lastRgnW = w;
    g.lastRgnH = h;
    g.lastRgnRadius = radius;

    if (radius <= 0) {
        SetWindowRgn(hwnd, nullptr, TRUE);
        return;
    }
    // Only update if dimensions changed? SetWindowRgn already optimizes?
    // Actually, calling SetWindowRgn repeatedly might cause flicker.
    // Ideally we track the last applied RGN size. 
    // For now we'll assume the caller (TickUpdate) handles preventing redundant layout updates.
    HRGN rgn = CreateRoundRectRgn(0, 0, w + 1, h + 1, radius * 2, radius * 2);
    if (!SetWindowRgn(hwnd, rgn, TRUE)) {
        DeleteObject(rgn);
    }
}

static SIZE MeasureContentSize(const std::wstring& text, int maxW, int maxH) {
    SIZE sz{ std::max(100, g.effectiveCornerRadius * 2 + 20), std::max(40, g.effectiveCornerRadius * 2 + 20) };
    
    if (text.empty() || !g.hFont) return sz;

    HDC hdc = CreateCompatibleDC(nullptr);
    if (!hdc) return sz;

    HGDIOBJ oldFont = SelectObject(hdc, g.hFont);
    
    // 1. Measure single line height for maxLines calc
    RECT rcCalc = {0,0,0,0};
    DrawTextW(hdc, L"Ay", -1, &rcCalc, DT_CALCRECT | DT_NOPREFIX);
    int lineHeight = rcCalc.bottom - rcCalc.top;
    
    // 2. Measure full text block with wrapping
    int availW = std::max(1, maxW - g.effectivePadding * 2);
    rcCalc = {0, 0, availW, 0};
    DrawTextW(hdc, text.c_str(), (int)text.size(), &rcCalc, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);

    int textW = rcCalc.right - rcCalc.left;
    int textH = rcCalc.bottom - rcCalc.top;

    // 3. Constrain height by maxLines
    if (g.cfg.maxLines > 0) {
        int maxTextH = g.cfg.maxLines * lineHeight;
        if (textH > maxTextH) textH = maxTextH;
    }

    SelectObject(hdc, oldFont);
    DeleteDC(hdc);

    sz.cx = textW + g.effectivePadding * 2;
    sz.cy = textH + g.effectivePadding * 2;

    int minDim = g.effectiveCornerRadius * 2;
    if (sz.cx < minDim) sz.cx = minDim;
    if (sz.cy < minDim) sz.cy = minDim;

    if (sz.cx > maxW) sz.cx = maxW;
    if (sz.cy > maxH) sz.cy = maxH;

    return sz;
}

static void EnsureVisibility(bool show) {
    if (!g.hwndHost) return;
    if (show && !g.visible) {
        ShowWindow(g.hwndHost, SW_SHOWNOACTIVATE);
        g.visible = true;
    } else if (!show) {
        if (g.visible) ShowWindow(g.hwndHost, SW_HIDE);
        g.visible = false;
        g.showingText = false;
        g.showingMag = false;
        g.currentText.clear();
        // Force a repaint when the overlay becomes visible again.
        g.lastWindowRect = { 0, 0, 0, 0 };
    }
}

static void PositionBubbleNearCursor(HWND hwnd, POINT pt, int w, int h) {
    RECT work = GetWorkAreaForPoint(pt);
    int workL = (int)work.left, workT = (int)work.top, workR = (int)work.right, workB = (int)work.bottom;

    int x = pt.x + g.effectiveOffsetX;
    int y = pt.y + g.effectiveOffsetY;

    if (x + w > workR) x = pt.x - g.effectiveOffsetX - w;
    if (y + h > workB) y = pt.y - g.effectiveOffsetY - h;

    x = std::max(workL, std::min(x, workR - w));
    y = std::max(workT, std::min(y, workB - h));

    RECT newRect = { x, y, x + w, y + h };
    if (newRect.left == g.lastWindowRect.left &&
        newRect.top == g.lastWindowRect.top &&
        newRect.right == g.lastWindowRect.right &&
        newRect.bottom == g.lastWindowRect.bottom) 
    {
        // Position and size haven't changed.
        return;
    }

    g.lastWindowRect = newRect;

    // Use SWP_NOREDRAW to prevent flicker, we'll invalidate manually
    SetWindowPos(hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_NOREDRAW);
    InvalidateRect(hwnd, nullptr, FALSE);
    UpdateWindow(hwnd);
}

// Preserve source dimensions when the cursor approaches screen edges, including
// on monitors positioned left or above the primary display.
static MAGRECTANGLE ClampedMagnifierSource(POINT pt, int requestedW,
                                          int requestedH, const RECT& bounds) {
    const int monitorW = std::max(1L, bounds.right - bounds.left);
    const int monitorH = std::max(1L, bounds.bottom - bounds.top);
    const int srcW = std::clamp(requestedW, 1, monitorW);
    const int srcH = std::clamp(requestedH, 1, monitorH);
    const int left = std::clamp(pt.x - srcW / 2,
                                bounds.left, bounds.right - srcW);
    const int top = std::clamp(pt.y - srcH / 2,
                               bounds.top, bounds.bottom - srcH);
    return { left, top, left + srcW, top + srcH };
}

static void UpdateMagnifierSource(HWND hwndMag, POINT pt, int w, int h) {
    if (!g.magReady || !hwndMag) return;

    float zoom = (float)g.cfg.zoomPercent / 100.0f;
    if (zoom < 1.0f) zoom = 1.0f;

    int srcW = RoundToInt((float)w / zoom);
    int srcH = RoundToInt((float)h / zoom);

    // Capture must include taskbars; work-area bounds are only for placement.
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) return;
    MAGRECTANGLE src = ClampedMagnifierSource(pt, srcW, srcH,
                                               monitorInfo.rcMonitor);
    pfnMagSetWindowSource(hwndMag, src);

    float m[9] = { zoom,0,0, 0,zoom,0, 0,0,1 };
    pfnMagSetWindowTransform(hwndMag, m);

    InvalidateRect(hwndMag, nullptr, FALSE);
    UpdateWindow(hwndMag);
}

static LRESULT CALLBACK HostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT; // click-through
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT rc;
            GetClientRect(hwnd, &rc);

            if (g.hBgBrush) {
                FillRect(hdc, &rc, g.hBgBrush);
            }

            if (g.effectiveBorderWidth > 0 && g.hBorderPen) {
                HGDIOBJ oldPen = SelectObject(hdc, g.hBorderPen);
                HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));

                int inset = g.effectiveBorderWidth / 2;
                RoundRect(
                    hdc,
                    inset, inset,
                    (rc.right - rc.left) - inset,
                    (rc.bottom - rc.top) - inset,
                    g.effectiveCornerRadius * 2,
                    g.effectiveCornerRadius * 2
                );

                SelectObject(hdc, oldBrush);
                SelectObject(hdc, oldPen);
            }

            if (g.showingText && g.hFont) {
                HGDIOBJ oldFont = SelectObject(hdc, g.hFont);
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, ColorFromRGBInt(g.cfg.textColor));

                RECT tr = rc;
                tr.left   += g.effectivePadding;
                tr.top    += g.effectivePadding;
                tr.right  -= g.effectivePadding;
                tr.bottom -= g.effectivePadding;

                RECT rcCalc = { 0, 0, 0, 0 };
                DrawTextW(hdc, L"Ay", -1, &rcCalc, DT_CALCRECT | DT_NOPREFIX);
                int lineHeight = rcCalc.bottom - rcCalc.top;
                int availHeight = std::max(1, (int)(tr.bottom - tr.top));
                int maxHeight = g.cfg.maxLines > 0
                    ? std::max(1, g.cfg.maxLines * lineHeight)
                    : availHeight;
                int targetHeight = std::min(availHeight, maxHeight);
                int targetWidth = std::max(1, (int)(tr.right - tr.left));
                std::wstring text;

                if (g.currentText == g.lastFittedTextSource && 
                    targetWidth == g.lastFittedWidth &&
                    targetHeight == g.lastFittedHeight &&
                    !g.lastFittedTextSource.empty()) 
                {
                    text = g.cachedFittedText;
                } else {
                    text = FitTextToHeight(
                        hdc,
                        g.currentText,
                        targetWidth,
                        targetHeight,
                        GetTextAlignFlags()
                    );
                    g.lastFittedTextSource = g.currentText;
                    g.lastFittedWidth = targetWidth;
                    g.lastFittedHeight = targetHeight;
                    g.cachedFittedText = text;
                }

                UINT alignFlags = GetTextAlignFlags();

                if (g.cfg.outlineWidth > 0) {
                    SetTextColor(hdc, ColorFromRGBInt(g.cfg.outlineColor));
                    int ow = g.cfg.outlineWidth;
                    for (int dy = -ow; dy <= ow; ++dy) {
                        for (int dx = -ow; dx <= ow; ++dx) {
                            if (dx == 0 && dy == 0) continue;
                            RECT trO = tr;
                            OffsetRect(&trO, dx, dy);
                            DrawTextW(hdc, text.c_str(), -1, &trO,
                                      DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | alignFlags);
                        }
                    }
                }

                if (g.cfg.textShadow) {
                    SetTextColor(hdc, ColorFromRGBInt(g.cfg.shadowColor));
                    RECT trS = tr;
                    OffsetRect(&trS, g.cfg.shadowOffsetX, g.cfg.shadowOffsetY);
                    DrawTextW(hdc, text.c_str(), -1, &trS,
                              DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | alignFlags);
                }

                SetTextColor(hdc, ColorFromRGBInt(g.cfg.textColor));
                DrawTextW(hdc, text.c_str(), -1, &tr,
                          DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | alignFlags);

                SelectObject(hdc, oldFont);
            }

            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static void UiaWorkerThread() {
    // Wh_Log(L"UiaWorkerThread: Started");

    // Separate COM init for this thread
    const bool initialized = InitUIA();
    g.uiaOperational.store(initialized, std::memory_order_release);
    if (!initialized) {
        Wh_Log(L"UiaWorkerThread: InitUIA failed; text queries disabled.");
        // Keep the worker available for shutdown without futile query traffic.
    }

    while (!g.stopRequested.load(std::memory_order_acquire)) {
        UiaRequest request{};
        {
            std::unique_lock<std::mutex> lock(g.uiaMutex);
            g.uiaCv.wait(lock, []{
                return g.stopRequested.load(std::memory_order_acquire) ||
                       g.uiaThreadShouldExit ||
                       g.uiaWorkAvailable;
            });

            if (g.stopRequested.load(std::memory_order_acquire) || g.uiaThreadShouldExit) break;

            request = g.uiaRequest;
            g.uiaWorkAvailable = false;
        }

        std::wstring text;
        UiaProtection protection = UiaProtection::Unknown;
        bool success = TryExtractTextAtPoint(request, text, protection);
        const ULONGLONG finishedTick = GetTickCount64();
        // Final acceptance gate includes all cleanup and COM release costs.
        // This cannot interrupt blocked COM operations, only discard late data.
        if (finishedTick < request.tick ||
            finishedTick - request.tick >= 1800 ||
            g.stopRequested.load(std::memory_order_acquire)) {
            success = false;
            text.clear();
            // A late result may still deny display, but must not authorize it.
            if (protection == UiaProtection::NonProtected) {
                protection = UiaProtection::Unknown;
            }
        }

        UiaResult result{};
        result.pt = request.pt;
        result.targetWindow = request.targetWindow;
        result.requestTick = request.tick;
        result.text = success ? text : L"";
        result.valid = success;
        result.protection = protection;
        result.seq = request.seq;
        result.settingsGeneration = request.settingsGeneration;
        result.tick = GetTickCount64();

        {
            std::lock_guard<std::mutex> lock(g.uiaMutex);
            if (result.seq >= g.uiaResult.seq) {
                g.uiaResult = result;
            }
            g.uiaRequestInFlight = false;
        }
    }

    g.uiaOperational.store(false, std::memory_order_release);
    UninitUIA();
    // Wh_Log(L"UiaWorkerThread: Exited");
}

static bool CreateWindows() {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = HostWndProc;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                             GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                             (LPCWSTR)&HostWndProc, &wc.hInstance)) {
        return false;
    }
    wc.lpszClassName = kHostClassName;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Host window class registration failed: %u", GetLastError());
        return false;
    }
    g.hostClassModule = wc.hInstance;

    DWORD ex = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT;
    DWORD style = WS_POPUP;

    g.hwndHost = CreateWindowExW(
        ex, kHostClassName, L"HoverTextHost",
        style,
        0, 0, 10, 10,
        nullptr, nullptr, wc.hInstance, nullptr
    );
    if (!g.hwndHost) {
        UnregisterClassW(kHostClassName, wc.hInstance);
        g.hostClassModule = nullptr;
        return false;
    }

    ApplyOpacityForMode(true, false);

    if (g.magReady) {
        g.hwndMag = CreateWindowExW(
            WS_EX_TRANSPARENT,
            L"Magnifier",
            L"HoverTextMagnifier",
            WS_CHILD,
            0, 0, 10, 10,
            g.hwndHost,
            nullptr,
            wc.hInstance,
            nullptr
        );
    } else {
        g.hwndMag = nullptr;
    }

    if (g.hwndMag) {
        SetWindowTheme(g.hwndMag, L"", L"");
        ShowWindow(g.hwndMag, SW_HIDE);
    }

    ShowWindow(g.hwndHost, SW_HIDE);
    g.visible = false;
    return true;
}

static void DestroyWindows() {
    if (g.hwndMag) {
        DestroyWindow(g.hwndMag);
        g.hwndMag = nullptr;
    }
    if (g.hwndHost) {
        DestroyWindow(g.hwndHost);
        g.hwndHost = nullptr;
    }
    if (g.hostClassModule) {
        UnregisterClassW(kHostClassName, g.hostClassModule);
        g.hostClassModule = nullptr;
    }
}

static void TickUpdate() {
    if (!g.hwndHost) return;

    bool triggerDown = IsAnyTriggerDown();
    ULONGLONG nowTick = GetTickCount64();

    if (!triggerDown) {
        EnsureVisibility(false);
        return;
    }

    POINT pt;
    if (!GetCursorPos(&pt)) {
        EnsureVisibility(false);
        return;
    }

    UpdateEffectiveSizing(pt);
    const HWND targetWindow = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    int w = g.effectiveBubbleWidth;
    int h = g.effectiveBubbleHeight;

    // PositionBubbleNearCursor was here, moved down for dynamic sizing

    const bool wantText = (g.cfg.mode == Mode::TextOnly || g.cfg.mode == Mode::Auto);
    const bool wantMag  = (g.cfg.mode == Mode::MagnifierOnly || g.cfg.mode == Mode::Auto);

    bool haveText = false;
    bool freshNegative = false;
    bool nonProtectedAtCursor = false;
    std::wstring text;

    if (wantText) {
        // Compare against the last requested location, not the previous tick.
        // This promptly queries the final resting position after movement stops.
        bool queryPositionChanged = false;
        {
            std::lock_guard<std::mutex> lock(g.uiaMutex);
            queryPositionChanged =
                g.uiaRequest.targetWindow != targetWindow ||
                g.uiaRequest.pt.x != pt.x ||
                g.uiaRequest.pt.y != pt.y;
        }
        const ULONGLONG queryIntervalMs = queryPositionChanged ?
            (ULONGLONG)g.cfg.uiaQueryMinIntervalMs : 300;
        if (g.uiaOperational.load(std::memory_order_acquire) &&
            nowTick - g.lastUiaQueryTick >= queryIntervalMs) {
            bool dispatch = false;
            {
                std::lock_guard<std::mutex> lock(g.uiaMutex);
                if (!g.uiaRequestInFlight && !g.uiaWorkAvailable) {
                    const uint64_t requestSeq =
                        g.uiaNextSeq.fetch_add(1, std::memory_order_relaxed) + 1;
                    g.uiaRequest = UiaRequest{
                        pt,
                        g.cfg.textUnit,
                        g.cfg.maxTextLen,
                        requestSeq,
                        g.settingsGeneration.load(std::memory_order_relaxed),
                        nowTick,
                        targetWindow
                    };
                    g.uiaWorkAvailable = true;
                    g.uiaRequestInFlight = true;
                    g.lastUiaQueryTick = nowTick;
                    dispatch = true;
                }
            }
            if (dispatch) g.uiaCv.notify_one();
        }

        // Retrieve latest result
        {
            std::lock_guard<std::mutex> lock(g.uiaMutex);
            const UiaResult result = g.uiaResult;
            const bool resultAtCursor = IsMatchingUiaResult(
                result, pt, targetWindow,
                g.settingsGeneration.load(std::memory_order_relaxed), nowTick);
            nonProtectedAtCursor =
                resultAtCursor &&
                result.protection == UiaProtection::NonProtected;
            // A matching recent negative remains valid while a refresh is in
            // flight; otherwise placeholders blink every polling interval.
            freshNegative = nonProtectedAtCursor && !result.valid;
            if (nonProtectedAtCursor && result.valid) {
                text = result.text;
                haveText = true;
                g.lastValidTextTick = nowTick;
            }
        }

        // Protected, unclassified, and stale/unmatched targets are hard-stop
        // states. Never let mode hysteresis or fallback timers authorize display.
        if (!nonProtectedAtCursor) {
            EnsureVisibility(false);
            return;
        }
    }

    g.lastCursor = pt;

    bool showText = false;
    bool showMag = false;

    if (g.cfg.mode == Mode::TextOnly) {
        showText = haveText;
        if (!haveText && freshNegative && !g.cfg.hideWhenNoText) {
            text = L"(no text detected)";
            showText = true;
        }
    } else if (g.cfg.mode == Mode::MagnifierOnly) {
        showMag = (g.magReady && g.hwndMag != nullptr);
    } else { // Auto
        // Show a verified result immediately; the old 120 ms stability delay
        // made the bubble vanish after UIA had already returned useful text.
        if (haveText) {
            showText = true;
        } else if (freshNegative && g.cfg.fallbackToMagnifier && wantMag &&
                   g.magReady && g.hwndMag &&
                   (nowTick - g.lastValidTextTick >= 500)) {
            showMag = true;
        } else {
            if (g.cfg.hideWhenNoText || !freshNegative) {
                EnsureVisibility(false);
                return;
            }
            text = L"(no text detected)";
            showText = true;
        }
    }

    // Resolve the transition before sizing, positioning, or showing the host.
    // Otherwise a rejected transition briefly applies the wrong bubble size.
    bool wantModeChange = (showText != g.showingText) || (showMag != g.showingMag);
    if (wantModeChange && g.visible && (showText || showMag) &&
        (nowTick - g.lastModeChangeTick < 250) &&
        (!g.showingText || haveText)) {
        // A missing or stale result must always be allowed to hide text.
        showText = g.showingText;
        showMag = g.showingMag;
        if (showText) {
            text = g.currentText;
        }
    } else if (wantModeChange) {
        g.lastModeChangeTick = nowTick;
    }

    if (showText || showMag) {
        const RECT work = GetWorkAreaForPoint(pt);
        const int availableW = std::max(1L, work.right - work.left);
        const int availableH = std::max(1L, work.bottom - work.top);
        w = std::min(w, availableW);
        h = std::min(h, availableH);
        if (showText) {
            const SIZE measured = MeasureContentSize(text, w, h);
            w = std::clamp(static_cast<int>(measured.cx), 1, availableW);
            h = std::clamp(static_cast<int>(measured.cy), 1, availableH);
        }
        PositionBubbleNearCursor(g.hwndHost, pt, w, h);
        ApplyRoundedRegion(g.hwndHost, w, h, g.effectiveCornerRadius);
        EnsureVisibility(true);
    }

    bool modeChanged = (showText != g.showingText) || (showMag != g.showingMag);
    bool textChanged = showText && (text != g.currentText);

    g.showingText = showText;
    g.showingMag = showMag;

    if (modeChanged) {
        ApplyOpacityForMode(showText, showMag);
    }

    if (showText) {
        g.currentText = text;
        if (g.hwndMag) ShowWindow(g.hwndMag, SW_HIDE);
        g.magFilterConfigured = false;
        if (textChanged || modeChanged) {
            InvalidateRect(g.hwndHost, nullptr, FALSE);
            UpdateWindow(g.hwndHost);
            // Wh_Log(L"Showing Text: %s", text.substr(0, std::min<size_t>(text.size(), 30)).c_str());
        }
    } else if (showMag) {
        ShowWindow(g.hwndMag, SW_SHOWNA);
        SetWindowPos(g.hwndMag, nullptr, 0, 0, w, h, SWP_NOZORDER | SWP_NOACTIVATE);

        if (pfnMagSetWindowFilterList && !g.magFilterConfigured) {
            HWND exclude[] = { g.hwndHost, g.hwndMag };
            g.magFilterConfigured = pfnMagSetWindowFilterList(g.hwndMag, MW_FILTERMODE_EXCLUDE, 2, exclude) != FALSE;
        }

        UpdateMagnifierSource(g.hwndMag, pt, w, h);
        if (modeChanged) {
            InvalidateRect(g.hwndHost, nullptr, FALSE);
            UpdateWindow(g.hwndHost);
            Wh_Log(L"Showing Magnifier");
        }
    } else {
        EnsureVisibility(false);
    }
}

static void WorkerThread() {
    g.workerFinished.store(false, std::memory_order_release);
    // WhTool_ModInit is the sole lifecycle reset; never erase an uninit request.
    // g.threadId = GetCurrentThreadId();
    // Wh_Log(L"WorkerThread: Started. ThreadId=%u", g.threadId);

    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // ensure queue exists
    // Shutdown may have been requested before the worker's queue existed.
    if (g.stopRequested.load(std::memory_order_acquire)) {
        g.workerFinished.store(true, std::memory_order_release);
        return;
    }

    LoadSettings();
    if (g.stopRequested.load(std::memory_order_acquire)) {
        g.workerFinished.store(true, std::memory_order_release);
        return;
    }

    // Use LL Hook if CapsLock needed
    if (g.cfg.triggerKey == TriggerKey::CapsLock) {
        InstallHooks();
        EnsureCapsLockOff();
    } else {
        UninstallHooks();
    }
    
    // InitUIA moved to UiaWorkerThread

    if (!InitMagnification()) {
        Wh_Log(L"WorkerThread: InitMagnification failed. Magnifier mode will not work.");
    }
    if (g.stopRequested.load(std::memory_order_acquire)) {
        UninstallHooks();
        UninitMagnification();
        g.workerFinished.store(true, std::memory_order_release);
        return;
    }

    if (!CreateWindows()) {
        Wh_Log(L"WorkerThread: CreateWindows failed. Exiting.");
        // g.running = false;
        UninstallHooks();
        UninitMagnification();
        g.workerFinished.store(true, std::memory_order_release);
        return;
    }
    // Wh_Log(L"WorkerThread: Window created. HWNDHost=%p", g.hwndHost);

    if (!g.stopRequested.load(std::memory_order_acquire)) {
        g.running = true;
        // Start separate UIA/Text thread only if shutdown wasn't requested.
        g.uiaThread = std::thread(UiaWorkerThread);
    }

    while (g.running && !g.stopRequested.load(std::memory_order_acquire)) {
        DWORD waitMs = (DWORD)g.cfg.updateIntervalMs;
        if (!IsAnyTriggerDown()) {
            waitMs = 100; // Low-overhead idle mode.
        } else if (g.showingText) {
            POINT p{};
            if (GetCursorPos(&p) && p.x == g.lastCursor.x &&
                p.y == g.lastCursor.y) {
                waitMs = 50; // Text display needs no 60-FPS repaint.
            }
        }
        MsgWaitForMultipleObjectsEx(
            0, nullptr,
            waitMs,
            QS_ALLINPUT,
            MWMO_INPUTAVAILABLE
        );

        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT || msg.message == WM_APP_EXIT_THREAD) {
                g.stopRequested.store(true, std::memory_order_release);
                g.running = false;
                break;
            }
            if (msg.message == WM_APP_RELOAD_SETTINGS) {
                LoadSettings();
                if (g.cfg.triggerKey == TriggerKey::CapsLock) InstallHooks(); else UninstallHooks();
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (!g.running) break;
        TickUpdate();
    }

    EnsureVisibility(false);
    DestroyWindows();

    UninstallHooks();

    // Signal UIA thread to exit
    {
        std::lock_guard<std::mutex> lock(g.uiaMutex);
        g.uiaThreadShouldExit = true;
        g.uiaWorkAvailable = false;
    }
    g.uiaCv.notify_all();

    if (g.uiaThread.joinable()) {
        g.uiaThread.join();
    }

    FreeGraphicsResources();
    UninitMagnification();
    // UIA uninit moved to thread
    // UninitUIA();

    g.running = false;
    g.workerFinished.store(true, std::memory_order_release);
}



BOOL WhTool_ModInit() {
    g.stopRequested.store(false, std::memory_order_release);
    g.workerFinished.store(false, std::memory_order_release);

    g.worker = std::thread(WorkerThread);
    g.threadId = GetThreadId((HANDLE)g.worker.native_handle());
    return TRUE;
}

void WhTool_ModUninit() {
    g.stopRequested.store(true, std::memory_order_release);

    {
        std::lock_guard<std::mutex> lock(g.uiaMutex);
        g.uiaThreadShouldExit = true;
        g.uiaWorkAvailable = false;
    }
    g.uiaCv.notify_all();

    if (g.threadId != 0 &&
        !PostThreadMessage(g.threadId, WM_APP_EXIT_THREAD, 0, 0)) {
        // Queue may not exist yet; the atomic stop flag still guarantees exit.
        Wh_Log(L"Worker exit message not posted: %u", GetLastError());
    }

    if (g.worker.joinable()) {
        const ULONGLONG start = GetTickCount64();
        while (!g.workerFinished.load(std::memory_order_acquire) &&
               GetTickCount64() - start < 5000) {
            Sleep(10);
        }

        if (g.workerFinished.load(std::memory_order_acquire)) {
            g.worker.join();
        } else {
            Wh_Log(L"WorkerThread did not report clean shutdown; detaching because the tool process is exiting.");
            g.worker.detach();
        }
    }

    g.threadId = 0;
    g.running = false;
}

void WhTool_ModSettingsChanged() {
    if (g.threadId != 0) {
        PostThreadMessage(g.threadId, WM_APP_RELOAD_SETTINGS, 0, 0);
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

