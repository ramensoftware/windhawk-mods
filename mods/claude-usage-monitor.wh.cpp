// ==WindhawkMod==
// @id              claude-usage-monitor
// @name            Claude Usage Monitor
// @description     Shows Claude usage for up to 16 Claude accounts (Free, Pro or Max) on the Windows 11 taskbar, using data from its companion Chrome extension.
// @version         1.0.0
// @author          Ran
// @github          https://github.com/RanR112
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lgdi32 -luser32 -lshell32 -lgdiplus -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Claude Usage Monitor

Shows how much of your Claude usage quota is left, for up to 16 Claude accounts (Free, Pro or Max), directly on the Windows 11 taskbar.

**! Important: This mod requires Claude Usage Monitor to be installed and configured first.** The Windhawk mod alone cannot collect or retrieve Claude usage data. The companion Chrome extension reads the usage from Claude tabs that are already signed in (no extra sign-in), and the Claude Usage Bridge writes it to local files that this mod displays.

## Prerequisites

Before installing this mod, you must install and configure the companion application:

**[Claude Usage Monitor – GitHub Repository](https://github.com/RanR112/multi-claude-usage-monitor)**

Follow the installation instructions in the repository's README. The setup requires:

1. **Chrome Extension** – Install the extension using Chrome's Developer Mode and configure your Claude account profiles.
2. **Claude Usage Bridge** – Download and install the latest `ClaudeUsageBridge-Setup.exe` from the [GitHub Releases](https://github.com/RanR112/multi-claude-usage-monitor/releases) page.
3. **Extension Configuration** – Configure your Profile ID and make sure the extension is working correctly.
4. **Verify Data** – Ensure the companion application is generating usage data files in:

   `%LOCALAPPDATA%\Claude Usage Monitor\account-N.json`

   Where `N` represents the account number (1–16).

Once the companion application is installed and working, you can install this Windhawk mod.

## Features

Claude Usage Monitor provides a convenient way to monitor
multiple Claude accounts directly from the Windows taskbar.

### Taskbar Indicator

Shows the session and weekly usage of up to 3 accounts on the Windows taskbar.

![Taskbar Indicator](https://i.imgur.com/DoPyqnq.png)

The indicator is placed at the **Dock left margin** offset (in DIPs) from the left edge of the taskbar. It is not attached to the Start button: on a taskbar with the default centered alignment this leaves it in the empty area left of the icons, while on a left-aligned taskbar you may need to adjust the margin so it does not cover the Start, Search or app buttons.

### Usage Popup

Provides detailed usage information for your configured accounts,
including session usage, weekly usage, and reset times.

![Usage Popup](https://i.imgur.com/4Y3zGtd.png)

### Additional Features

- Supports Claude accounts on the Free, Pro and Max plans.
- Supports up to 16 Claude accounts, one Chrome profile per account.
- Displays up to 3 accounts in the taskbar indicator.
- Supports multiple visual themes.
- Opens the corresponding Claude account in its Chrome profile.
- Ping prepares a message in that account's profile (it is never sent automatically).

## Similar mods

The Windhawk catalog already has two taskbar mods that show Claude usage: [Taskbar AI Usage Quota](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-ai-quota.wh.cpp) and [Taskbar AI Usage](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-ai-usage.wh.cpp). This mod is a different tool, not a replacement:

- It is the taskbar display layer of [Claude Usage Monitor](https://github.com/RanR112/multi-claude-usage-monitor). It never signs in and makes no network requests. The companion Chrome extension reads the usage from Claude tabs that are already signed in, and the Claude Usage Bridge writes it to local files. That works for Free accounts too, and for up to 16 accounts (one Chrome profile per account).
- Each account is tied to a Chrome profile, so clicking an account opens claude.ai in that exact profile, and Ping prepares a message in that profile.
- It draws its own themed overlay above the taskbar instead of injecting elements into the taskbar's XAML tree.

If you want a mod that signs in to Claude on its own, or tiles integrated into the taskbar, one of the mods above is the better fit.

## Requirements

- Windows 11.
- [Claude Usage Monitor companion application](https://github.com/RanR112/multi-claude-usage-monitor) installed and configured.
- Chrome Extension and Claude Usage Bridge running correctly.
- Usage data files available in `%LOCALAPPDATA%\Claude Usage Monitor\`.
- For the Ping feature, enable **Enable Windhawk Ping integration** in the Chrome Extension settings.

## Settings

- **Theme** – Choose between Window Acrylic, Midnight Solid, Frosted Light, Claude Warm, Neon Cyber, and Mono Flat.
- **Dock left margin** – Horizontal offset of the indicator from the left edge of the taskbar, in DIPs. Defaults to `100`.
- **Ping message** – Customize the message prepared when clicking the Ping button. Defaults to `hi`.

## Installation

1. Make sure the companion application is installed and working.
2. Install this mod through Windhawk.
3. The usage indicator should appear on your Windows 11 taskbar.

If the indicator does not display any account information, verify that the companion application is running and that the required JSON files exist in the expected directory.

## Troubleshooting

**No usage data displayed?**
- Verify that the Chrome Extension is installed and configured.
- Check that Claude Usage Bridge is installed and working.
- Make sure the usage data files exist in `%LOCALAPPDATA%\Claude Usage Monitor\`.

**Ping button does not work?**
- Make sure the Chrome Extension is installed.
- Enable **Enable Windhawk Ping integration** in the extension settings.
- Verify that the corresponding Chrome profile is available.

## Links

- [GitHub Repository](https://github.com/RanR112/multi-claude-usage-monitor)
- [Download Latest Release](https://github.com/RanR112/multi-claude-usage-monitor/releases)
- [Report Issues](https://github.com/RanR112/multi-claude-usage-monitor/issues)

## Notes

This mod runs inside `explorer.exe` and reads locally generated usage data. It does not independently authenticate with Claude or retrieve usage information from Claude's servers.

Install and configure the companion application before using this mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- THEME: windowsAcrylic
  $name: Theme
  $description: Visual theme of the indicator and the popup.
  $options:
  - windowsAcrylic: Window Acrylic
  - midnightSolid: Midnight Solid
  - frostedLight: Frosted Light
  - claudeWarm: Claude Warm
  - neonCyber: Neon Cyber
  - monoFlat: Mono Flat
- DOCK_LEFT_MARGIN: 100
  $name: Dock left margin
  $description: Horizontal offset from the left edge of the taskbar, in DIPs. Adjust it if the indicator covers taskbar buttons on your layout.
- PING_MESSAGE: "hi"
  $name: Ping message
  $description: Message to prepare when clicking the Ping button.
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <algorithm>
using std::min;
using std::max;

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <ole2.h>
#include <strsafe.h>
#include <stdint.h>
#include <stdarg.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <atomic>
#include <gdiplus.h>
#include <dwmapi.h>
#include <windhawk_utils.h>

using namespace Gdiplus;

// ------------------------------------------------------------
// Configuration
// ------------------------------------------------------------

static const wchar_t* kIndicatorClass = L"ClaudeUsageMonitorIndicator";
static const wchar_t* kPopupClass = L"ClaudeUsageMonitorPopup";

// Maximum number of accounts read (account-1.json .. account-N.json).
static constexpr int MAX_ACCOUNTS = 16;
// Maximum number of accounts shown in the taskbar indicator. The rest only appear in the popup.
static constexpr int INDICATOR_MAX_VISIBLE = 3;

// Indicator layout: [logo] [A1 A2 A3] [...]
static constexpr int INDICATOR_WIDTH = 224;
static constexpr int INDICATOR_LOGO_AREA = 32; // logo area width on the left
static constexpr int INDICATOR_DOTS_AREA = 28; // overflow dots width on the right
static constexpr int INDICATOR_HEIGHT = 30;
// Horizontal offset of the indicator from the left edge of the taskbar, in DIPs.
// Updated atomically when the Windhawk setting changes.
static volatile LONG g_dockLeftMargin = 100;
static constexpr int POPUP_WIDTH = 344;
static constexpr int POPUP_HEIGHT = 372;

static constexpr UINT POSITION_TIMER = 1001;
static constexpr UINT DATABASE_TIMER = 1002;
static constexpr UINT ZORDER_TIMER = 1003;
static constexpr UINT ANIM_TIMER = 1004;
static constexpr UINT RETRY_TIMER = 1005;
static constexpr UINT DIR_CHANGE_TIMER = 1006;
static constexpr UINT POSITION_INTERVAL_MS = 1000;
// File changes are delivered by a change notification; this timer only refreshes
// the reset countdowns and retries the watcher if it could not be created.
static constexpr UINT DATABASE_INTERVAL_MS = 60000;
static constexpr UINT ZORDER_INTERVAL_MS = 200;
static constexpr UINT ANIM_INTERVAL_MS = 16; // ~60 fps
// The bridge writes several files in a row, so wait briefly before reading them.
static constexpr UINT DIR_CHANGE_DEBOUNCE_MS = 150;
// A file that is still being written can fail to parse; retry a few times.
static constexpr UINT RETRY_DELAY_MS = 500;
static constexpr int MAX_RETRIES = 3;

// ---- Animation timing (seconds) ----
static constexpr float HOVER_DURATION = 0.16f;       // indicator hover highlight fade
static constexpr float PRESS_DURATION = 0.08f;       // indicator press effect
static constexpr float APPEAR_DURATION = 0.40f;      // indicator appear (fade + slide)
static constexpr float POPUP_OPEN_DURATION = 0.24f;  // popup opening
static constexpr float POPUP_CLOSE_DURATION = 0.14f; // popup closing
static constexpr float POPUP_SLIDE_DISTANCE = 14.0f; // popup slide distance (DIPs)
static constexpr float ROW_HOVER_DURATION = 0.15f;   // popup row highlight
static constexpr float VALUE_SMOOTH_RATE = 9.0f;     // higher is faster (bars/numbers)
static constexpr float ROW_STAGGER_DELAY = 0.07f;    // delay between account rows when the popup opens
static constexpr float POPUP_ENTRANCE_TOTAL = 0.90f; // after this the entrance is considered done

static std::atomic<HWND> g_indicatorWindow{nullptr};
static std::atomic<HWND> g_popupWindow{nullptr};
static HANDLE g_uiThread = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_dirChange = nullptr;
static HMODULE g_modModule = nullptr;
static ULONGLONG g_popupClosedTick = 0;
static ULONG_PTR g_gdiplusToken = 0;

// true while a fullscreen app/game is in front: indicator + popup are hidden
static bool g_hiddenForFullscreen = false;
// true once the indicator got a real position for the first time
static bool g_hasPosition = false;
// true while the mouse is over the indicator (shows a faint background)
static bool g_indicatorHover = false;
// true while the left mouse button is held on the indicator
static bool g_indicatorPressed = false;

struct AccountUsage {
    int session;
    int weekly;
    long long sessionResetTime;
    long long weeklyResetTime;
    long long updatedAt;
    bool hasData;
    bool present; // account-N.json exists
    char email[96]; // chromeEmail: Google account signed in to the Chrome profile
};

static AccountUsage g_accounts[MAX_ACCOUNTS] = {};
static int g_missCount[MAX_ACCOUNTS] = {};

// Accounts that have a file, in account-number order; used by the indicator and the popup.
static int g_order[MAX_ACCOUNTS] = {};
static int g_visibleCount = 0;

// ------------------------------------------------------------
// Animation state
// ------------------------------------------------------------

static bool g_animRunning = false;
static ULONGLONG g_lastAnimTick = 0;

// Indicator
static float g_hoverT = 0.0f;     // 0..1
static float g_pressT = 0.0f;     // 0..1
static float g_appearT = 0.0f;    // 0..1
static float g_dispSession[MAX_ACCOUNTS] = {}; // displayed percentage (smoothly animated)

// Popup
static float g_popupT = 0.0f;       // 0 = closed, 1 = fully open
static std::atomic<bool> g_popupClosing{false};
static float g_popupElapsed = 0.0f; // seconds since the popup opened (for staggering)
static float g_popupDispS[MAX_ACCOUNTS] = {}; // indexed by account slot number
static float g_popupDispW[MAX_ACCOUNTS] = {};
static float g_rowHoverT[MAX_ACCOUNTS] = {};   // indexed by row position
static int g_hoverLink = -1;                   // row whose "Account N" link is hovered
static float g_linkHoverT[MAX_ACCOUNTS] = {};  // link hover animation, per row
static float g_linkHitW[MAX_ACCOUNTS] = {};    // clickable link width (filled while painting)
static int g_hoverPing = -1;                   // row whose Ping icon is hovered
static float g_pingHoverT[MAX_ACCOUNTS] = {};  // Ping icon hover animation, per row
static float g_pingHitLeft[MAX_ACCOUNTS] = {}; // left edge of the Ping click area (filled while painting)

// Open-link / Ping tooltip
static constexpr float TOOLTIP_DELAY = 0.45f; // seconds of hover before the tooltip appears
static int g_tipWhich = 0;    // 0 = none, 1 = open-link, 2 = Ping
static int g_tipRow = -1;     // row whose tooltip is active
static float g_tipWait = 0.0f;
static float g_tipT = 0.0f;   // 0..1 tooltip fade
static float g_scrollCur = 0.0f;    // drawn scroll offset (DIPs)
static float g_scrollTarget = 0.0f; // target scroll offset (DIPs)
static float g_scrollShow = 0.0f;   // 0..1 scrollbar visibility (fades out)
static int g_mouseX = 0;
static int g_mouseY = 0;
static bool g_mouseIn = false;
static float g_closeHoverT = 0.0f;
static int g_hoverRow = -1;
static bool g_hoverClose = false;
static bool g_popupTracking = false;
static int g_popupBaseX = 0;
static int g_popupBaseY = 0;
static int g_popupSlideDir = 1;     // +1: popup above the indicator (slides up)

// Alpha multiplier for all text/fill drawing (used for per-element fades)
static float g_alphaScale = 1.0f;

// Physical pixels per DIP, taken from the taskbar's DPI. All layout constants
// are in DIPs; RenderLayered applies this scale once.
static float g_uiScale = 1.0f;

static float GetDpiScale(HWND hwnd) {
    UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
    if (!dpi) dpi = 96;
    return (float)dpi / 96.0f;
}

static int Dip(int value) {
    return (int)lroundf((float)value * g_uiScale);
}

static int PxToDip(int value) {
    if (g_uiScale <= 0.0f) return value;
    return (int)lroundf((float)value / g_uiScale);
}

// ---- Helper easing ----
static float Clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }
static float Lerp(float a, float b, float t) { return a + (b - a) * t; }
static float EaseOutCubic(float t) { t = Clamp01(t); float u = 1.0f - t; return 1.0f - u * u * u; }
static float EaseOutBack(float t) {
    t = Clamp01(t);
    const float c1 = 1.70158f, c3 = c1 + 1.0f;
    float u = t - 1.0f;
    return 1.0f + c3 * u * u * u + c1 * u * u;
}

// Moves linearly toward the target by `step`.
static float Approach(float cur, float target, float step) {
    if (cur < target) return min(cur + step, target);
    return max(cur - step, target);
}

// Exponential movement (fast at first, slowing down). true = still moving.
static bool SmoothTo(float& cur, float target, float dt, float rate) {
    float d = target - cur;
    if (fabsf(d) < 0.05f) {
        cur = target;
        return false;
    }
    cur += d * (1.0f - expf(-rate * dt));
    return true;
}

// Starts the animation timer (safe to call repeatedly). The timer stops itself
// when every animation has finished.
static void StartAnim() {
    if (g_animRunning || !g_indicatorWindow || !IsWindow(g_indicatorWindow)) return;
    g_lastAnimTick = GetTickCount64();
    if (SetTimer(g_indicatorWindow, ANIM_TIMER, ANIM_INTERVAL_MS, nullptr)) {
        g_animRunning = true;
    }
}

// ---- Account row layout & popup scroll area ----
static constexpr float ROW_TOP = 56.0f;
static constexpr float ROW_PITCH = 98.0f;
static constexpr float ROW_HEIGHT = 95.0f;
static bool g_dragging = false;
static bool g_dragMoved = false;
static int g_dragStartY = 0;
static float g_dragStartScroll = 0.0f;
// Visible row area in the popup: from ROW_TOP to just above the status text
static constexpr float VIEW_BOTTOM = (float)POPUP_HEIGHT - 30.0f;
static constexpr float VIEW_HEIGHT = VIEW_BOTTOM - ROW_TOP;
static constexpr float SCROLL_WHEEL_STEP = 60.0f; // DIPs per mouse wheel notch
static constexpr float SCROLL_KEY_STEP = 40.0f;
static constexpr float SCROLL_SMOOTH_RATE = 16.0f;
static constexpr float SCROLLBAR_FADE_SEC = 1.2f;

// Total height of the account list. Three accounts fit without scrolling.
static float ContentHeight() {
    if (g_visibleCount <= 0) return 0.0f;
    return (g_visibleCount - 1) * ROW_PITCH + (ROW_HEIGHT - 6.0f);
}

static float MaxScroll() {
    float m = ContentHeight() - VIEW_HEIGHT;
    return m > 0.0f ? m : 0.0f;
}

static void ClampScroll() {
    float m = MaxScroll();
    if (g_scrollTarget > m) g_scrollTarget = m;
    if (g_scrollTarget < 0.0f) g_scrollTarget = 0.0f;
    if (g_scrollCur > m) g_scrollCur = m;
    if (g_scrollCur < 0.0f) g_scrollCur = 0.0f;
}

// List row index under popup coordinate y, or -1.
static int RowAtY(int y) {
    if (y < ROW_TOP || y >= VIEW_BOTTOM) return -1;
    int k = (int)((y - ROW_TOP + g_scrollCur) / ROW_PITCH);
    return (k >= 0 && k < g_visibleCount) ? k : -1;
}

// Row whose "Account N" link is under popup coordinate (x, y), or -1.
static int LinkAt(int x, int y) {
    int k = RowAtY(y);
    if (k < 0) return -1;
    float top = ROW_TOP + k * ROW_PITCH - g_scrollCur;
    if (y < top + 6.0f || y > top + 32.0f) return -1;
    if (x < 22 || x > 22 + g_linkHitW[k]) return -1;
    return k;
}

// Row whose Ping icon is under popup coordinate (x, y), or -1.
static int PingAt(int x, int y) {
    int k = RowAtY(y);
    if (k < 0) return -1;
    float top = ROW_TOP + k * ROW_PITCH - g_scrollCur;
    if (y < top + 6.0f || y > top + 32.0f) return -1;
    float left = g_pingHitLeft[k];
    if (left <= 0.0f) return -1; // never painted
    if (x < left || x > left + 22.0f) return -1;
    return k;
}

static wchar_t g_status[160] = L"Not read yet";

// Store the last status (shown in the popup) and log it when it changes.
// Windhawk owns the log; the mod does not write any file of its own.
static void SetStatus(const wchar_t* fmt, ...) {
    wchar_t buf[160];
    va_list args;
    va_start(args, fmt);
    StringCchVPrintfW(buf, ARRAYSIZE(buf), fmt, args);
    va_end(args);

    if (wcscmp(buf, g_status) == 0) {
        return;
    }

    StringCchCopyW(g_status, ARRAYSIZE(g_status), buf);
    Wh_Log(L"%s", buf);
}

// ------------------------------------------------------------
// Z-order band (undocumented user32 API)
// ------------------------------------------------------------

using GetWindowBand_t = BOOL(WINAPI*)(HWND, PDWORD);
using SetWindowBand_t = BOOL(WINAPI*)(HWND, HWND, DWORD);

static GetWindowBand_t g_getWindowBand = nullptr;
static SetWindowBand_t g_setWindowBand = nullptr;
static bool g_bandResolved = false;

static void ResolveBandApis() {
    if (g_bandResolved) return;
    g_bandResolved = true;

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        Wh_Log(L"band: user32 not found");
        return;
    }

    g_getWindowBand = (GetWindowBand_t)GetProcAddress(user32, "GetWindowBand");
    g_setWindowBand = (SetWindowBand_t)GetProcAddress(user32, "SetWindowBand");

    Wh_Log(L"band: GetWindowBand=%p SetWindowBand=%p",
        (void*)g_getWindowBand, (void*)g_setWindowBand);
}

// Matches the z-order band of `target` to the taskbar's. Safe to call repeatedly.
static void SyncBandWithTaskbar(HWND target) {
    if (!target || !IsWindow(target)) return;

    ResolveBandApis();
    if (!g_getWindowBand || !g_setWindowBand) return;

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar) return;

    DWORD taskbarBand = 0;
    DWORD myBand = 0;
    if (!g_getWindowBand(taskbar, &taskbarBand)) return;
    if (!g_getWindowBand(target, &myBand)) myBand = 0xFFFFFFFF;

    static DWORD lastTaskbarBand = 0xFFFFFFFE;
    static DWORD lastMyBand = 0xFFFFFFFE;
    if (taskbarBand != lastTaskbarBand || myBand != lastMyBand) {
        Wh_Log(L"band: taskbar=%lu indicator=%lu", taskbarBand, myBand);
        lastTaskbarBand = taskbarBand;
        lastMyBand = myBand;
    }

    if (myBand == taskbarBand) return;

    SetLastError(0);
    BOOL ok = g_setWindowBand(target, nullptr, taskbarBand);
    DWORD err = GetLastError();

    DWORD after = 0;
    g_getWindowBand(target, &after);

    static int failLogs = 0;
    if ((!ok || after != taskbarBand) && failLogs < 20) {
        failLogs++;
        Wh_Log(L"band: SetWindowBand(%lu) ok=%d err=%lu after=%lu",
            taskbarBand, ok ? 1 : 0, err, after);
    }
}

// ------------------------------------------------------------
// Theme (acrylic + Fluent), drawn with GDI+ into a layered window
// ------------------------------------------------------------

static void RenderIndicator();
static void RenderPopup();

// ---- Theme system ----
struct Theme {
    const wchar_t* id;       // must match the key in $options
    bool blur;               // DWM acrylic blur behind the popup
    DWORD acrylicTint;       // AABBGGRR
    Color panelFill;         // popup fill (ARGB)
    int sheen;               // top sheen (0 = off)
    int rim;                 // popup border alpha
    Color glow;              // bottom-right corner glow (alpha 0 = off)
    int popupDiameter;       // popup corner diameter (DIPs)
    int indicatorDiameter;   // indicator corner diameter (DIPs)
    int cornerPref;          // DWM: 1 = square, 2 = round, 3 = round small
    Color indicatorIdle;     // indicator background when idle (alpha is used)
    int hoverAlpha;          // extra indicator background alpha on hover
    Color textPrimary, textSecondary, textDim;
    Color accent;            // accent color (link & logo fallback)
    Color track;             // progress bar track
    Color sep;               // separator / border / scrollbar RGB
    Color hoverFill;         // hover highlight RGB
    Color usageLow, usageMid, usageHigh;
    float barRound;          // 1 = fully rounded bar, 0 = square
};

static const Theme kThemes[] = {
    // 0. Window Acrylic - the original theme, values unchanged
    { L"windowsAcrylic", true, 0x1A2E1F18, Color(34, 14, 22, 38), 0, 46,
      Color(0, 217, 119, 87), 16, 20, 2,
      Color(2, 255, 255, 255), 20,
      Color(255, 255, 255, 255), Color(200, 255, 255, 255), Color(140, 255, 255, 255),
      Color(255, 217, 119, 87), Color(46, 255, 255, 255),
      Color(255, 255, 255, 255), Color(255, 255, 255, 255),
      Color(255, 76, 201, 130), Color(255, 245, 178, 56), Color(255, 239, 83, 80),
      1.0f },

    // 1. Midnight Solid - deep dark, no blur, blue accent
    { L"midnightSolid", false, 0, Color(238, 16, 18, 28), 10, 40,
      Color(0, 0, 0, 0), 16, 20, 2,
      Color(120, 16, 18, 28), 60,
      Color(255, 255, 255, 255), Color(190, 255, 255, 255), Color(130, 255, 255, 255),
      Color(255, 120, 160, 255), Color(60, 255, 255, 255),
      Color(255, 255, 255, 255), Color(255, 255, 255, 255),
      Color(255, 80, 200, 140), Color(255, 240, 185, 70), Color(255, 240, 90, 100),
      1.0f },

    // 2. Frosted Light - light acrylic, dark text
    { L"frostedLight", true, 0x80F2F2F2, Color(40, 255, 255, 255), 70, 28,
      Color(0, 0, 0, 0), 16, 20, 2,
      Color(205, 245, 245, 247), 40,
      Color(255, 24, 24, 28), Color(200, 30, 30, 36), Color(150, 30, 30, 36),
      Color(255, 193, 84, 52), Color(40, 0, 0, 0),
      Color(255, 0, 0, 0), Color(255, 0, 0, 0),
      Color(255, 34, 150, 86), Color(255, 205, 130, 10), Color(255, 214, 50, 50),
      1.0f },

    // 3. Claude Warm - warm brown with an orange glow
    { L"claudeWarm", true, 0x40121C2E, Color(60, 48, 26, 16), 14, 50,
      Color(34, 217, 119, 87), 16, 20, 2,
      Color(2, 255, 235, 220), 26,
      Color(255, 255, 244, 236), Color(205, 250, 225, 210), Color(150, 240, 210, 190),
      Color(255, 217, 119, 87), Color(50, 255, 225, 205),
      Color(255, 255, 220, 200), Color(255, 255, 200, 170),
      Color(255, 140, 204, 120), Color(255, 242, 176, 60), Color(255, 232, 86, 70),
      1.0f },

    // 4. Neon Cyber - dark purple, cyan border, magenta accent, sharp corners
    { L"neonCyber", true, 0x701A060C, Color(70, 10, 6, 24), 0, 110,
      Color(40, 255, 0, 200), 6, 6, 3,
      Color(70, 10, 6, 24), 60,
      Color(255, 235, 250, 255), Color(210, 160, 240, 255), Color(150, 120, 170, 200),
      Color(255, 255, 45, 200), Color(55, 0, 229, 255),
      Color(255, 0, 229, 255), Color(255, 0, 229, 255),
      Color(255, 0, 255, 170), Color(255, 255, 230, 0), Color(255, 255, 40, 120),
      0.3f },

    // 5. Mono Flat - flat black, square corners, almost no color
    { L"monoFlat", false, 0, Color(250, 18, 18, 18), 0, 40,
      Color(0, 0, 0, 0), 0, 0, 1,
      Color(235, 18, 18, 18), 20,
      Color(255, 255, 255, 255), Color(200, 255, 255, 255), Color(130, 255, 255, 255),
      Color(255, 255, 255, 255), Color(70, 255, 255, 255),
      Color(255, 255, 255, 255), Color(255, 255, 255, 255),
      Color(255, 235, 235, 235), Color(255, 235, 235, 235), Color(255, 255, 110, 110),
      0.0f },
};

static volatile LONG g_themeIndex = 0;
static const Theme* g_theme = &kThemes[0];
static constexpr UINT WM_APPLY_THEME = WM_APP + 2;

#define kClaudeOrange   (g_theme->accent)
#define kTextPrimary    (g_theme->textPrimary)
#define kTextSecondary  (g_theme->textSecondary)
#define kTextDim        (g_theme->textDim)

static Color WithA(const Color& c, int a) {
    if (a < 0) a = 0;
    if (a > 255) a = 255;
    return Color((BYTE)a, c.GetR(), c.GetG(), c.GetB());
}

static int ReadThemeSetting() {
    int idx = 0;
    auto value = WindhawkUtils::StringSetting::make(L"THEME");
    for (int i = 0; i < (int)ARRAYSIZE(kThemes); i++) {
        if (wcscmp(value.get(), kThemes[i].id) == 0) {
            idx = i;
            break;
        }
    }
    return idx;
}

static void ApplyRoundedRegion(HWND hwnd, int width, int height, int diameter) {
    HRGN region = CreateRoundRectRgn(0, 0, width + 1, height + 1, diameter, diameter);
    if (!SetWindowRgn(hwnd, region, TRUE)) {
        DeleteObject(region);
    }
}

// SetWindowCompositionAttribute (undocumented) for acrylic blur behind a window.
struct GlassAccentPolicy {
    int accentState;
    int accentFlags;
    DWORD gradientColor; // AABBGGRR
    int animationId;
};

struct GlassCompositionData {
    int attribute;
    PVOID data;
    SIZE_T dataSize;
};

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, GlassCompositionData*);

// tint: AABBGGRR.
static void EnableGlassBlur(HWND hwnd, DWORD tint) {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) return;

    auto fn = (SetWindowCompositionAttribute_t)GetProcAddress(
        user32, "SetWindowCompositionAttribute");
    if (!fn) {
        Wh_Log(L"blur: SetWindowCompositionAttribute not available");
        return;
    }

    GlassAccentPolicy accent = {};
    accent.accentState = 4;            // ACCENT_ENABLE_ACRYLICBLURBEHIND
    accent.accentFlags = 0;
    accent.gradientColor = tint;

    GlassCompositionData data = {};
    data.attribute = 19;               // WCA_ACCENT_POLICY
    data.data = &accent;
    data.dataSize = sizeof(accent);

    BOOL ok = fn(hwnd, &data);
    Wh_Log(L"blur: hwnd=%p ok=%d", (void*)hwnd, ok ? 1 : 0);
}

static void ApplyGlassShape(HWND hwnd, int w, int h) {
    const Theme& t = *g_theme;
    if (!t.blur) return;

    // Acrylic fills the whole window rectangle and ignores SetWindowRgn, so ask
    // DWM to round the window corners and remove its default border instead.
    int cornerPref = t.cornerPref;
    HRESULT hr = DwmSetWindowAttribute(hwnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/,
        &cornerPref, sizeof(cornerPref));
    DWORD noBorder = 0xFFFFFFFE;   // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(hwnd, 34 /*DWMWA_BORDER_COLOR*/, &noBorder, sizeof(noBorder));

    // Older Windows builds do not support the attributes above: use a region.
    if (FAILED(hr)) {
        ApplyRoundedRegion(hwnd, w, h, Dip(t.popupDiameter));
    }
    EnableGlassBlur(hwnd, t.acrylicTint);
}

static Color LerpColor(const Color& a, const Color& b, float t) {
    t = Clamp01(t);
    return Color(
        (BYTE)Lerp((float)a.GetA(), (float)b.GetA(), t),
        (BYTE)Lerp((float)a.GetR(), (float)b.GetR(), t),
        (BYTE)Lerp((float)a.GetG(), (float)b.GetG(), t),
        (BYTE)Lerp((float)a.GetB(), (float)b.GetB(), t));
}

// Color by usage level, blending smoothly between levels (low -> medium -> high).
static Color UsageColorF(float pct) {
    const Color green = g_theme->usageLow;
    const Color amber = g_theme->usageMid;
    const Color red   = g_theme->usageHigh;

    if (pct <= 55.0f) return green;
    if (pct < 65.0f) return LerpColor(green, amber, (pct - 55.0f) / 10.0f);
    if (pct <= 80.0f) return amber;
    if (pct < 90.0f) return LerpColor(amber, red, (pct - 80.0f) / 10.0f);
    return red;
}

static Color Lighten(const Color& c, float amount) {
    auto up = [amount](int v) { return (BYTE)(v + (int)((255 - v) * amount)); };
    return Color(c.GetA(), up(c.GetR()), up(c.GetG()), up(c.GetB()));
}

// Applies g_alphaScale to a color.
static Color ScaleAlpha(const Color& c) {
    if (g_alphaScale >= 0.999f) return c;
    return Color((BYTE)(c.GetA() * Clamp01(g_alphaScale) + 0.5f),
        c.GetR(), c.GetG(), c.GetB());
}

static void BuildRoundPath(GraphicsPath& path, RectF r, float d) {
    d = min(d, min(r.Width, r.Height));
    if (d <= 0.5f) {
        path.AddRectangle(r);
        return;
    }
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    path.CloseFigure();
}

static void FillRound(Graphics& g, RectF r, float d, const Color& color) {
    GraphicsPath path;
    BuildRoundPath(path, r, d);
    SolidBrush brush(ScaleAlpha(color));
    g.FillPath(&brush, &path);
}

// Windows 11 font (Segoe UI Variable) with a Segoe UI fallback.
static const wchar_t* UiFontName() {
    static const wchar_t* name = nullptr;
    if (!name) {
        FontFamily test(L"Segoe UI Variable Text");
        name = test.IsAvailable() ? L"Segoe UI Variable Text" : L"Segoe UI";
    }
    return name;
}

// Font & text format cache. With 60 fps animation, creating a new Font/StringFormat
// in every DrawTxt call is too expensive, so they are created once and reused.
struct FontCacheEntry {
    float size;
    bool bold;
    Font* font;
};

static FontCacheEntry g_fontCache[16] = {};
static int g_fontCount = 0;
static FontFamily* g_fontFamily = nullptr;
static StringFormat* g_formats[3] = {};

static Font* GetCachedFont(float size, bool bold) {
    for (int i = 0; i < g_fontCount; i++) {
        if (g_fontCache[i].size == size && g_fontCache[i].bold == bold) {
            return g_fontCache[i].font;
        }
    }

    if (!g_fontFamily) {
        g_fontFamily = new FontFamily(UiFontName());
    }

    Font* font = new Font(g_fontFamily, size,
        bold ? FontStyleBold : FontStyleRegular, UnitPixel);

    if (g_fontCount < (int)ARRAYSIZE(g_fontCache)) {
        g_fontCache[g_fontCount++] = { size, bold, font };
    } else {
        // Cache full: replace the first entry (rare)
        delete g_fontCache[0].font;
        g_fontCache[0] = { size, bold, font };
    }
    return font;
}

static StringFormat* GetCachedFormat(int align) {
    if (align < 0 || align > 2) align = 0;
    if (!g_formats[align]) {
        StringFormat* format = new StringFormat(StringFormatFlagsNoWrap);
        format->SetAlignment(align == 0 ? StringAlignmentNear
            : align == 1 ? StringAlignmentCenter : StringAlignmentFar);
        format->SetLineAlignment(StringAlignmentCenter);
        format->SetTrimming(StringTrimmingNone);
        g_formats[align] = format;
    }
    return g_formats[align];
}

// Must be called BEFORE GdiplusShutdown.
static void FreeTextCache() {
    for (int i = 0; i < g_fontCount; i++) {
        delete g_fontCache[i].font;
        g_fontCache[i] = {};
    }
    g_fontCount = 0;

    for (auto& format : g_formats) {
        delete format;
        format = nullptr;
    }

    delete g_fontFamily;
    g_fontFamily = nullptr;
}

// align: 0 = left, 1 = center, 2 = right (vertical alignment is always centered)
static void DrawTxt(
    Graphics& g, const wchar_t* text, float x, float y, float w, float h,
    const Color& color, float size, bool bold, int align
) {
    Font* font = GetCachedFont(size, bold);
    StringFormat* format = GetCachedFormat(align);
    SolidBrush brush(ScaleAlpha(color));
    g.DrawString(text, -1, font, RectF(x, y, w, h), format, &brush);
}

static float MeasureTxtWidth(Graphics& g, const wchar_t* text, float size, bool bold) {
    // Measure without the DPI transform applied by RenderLayered, so the result
    // is always in DIPs and matches the coordinates used for layout.
    GraphicsState state = g.Save();
    g.ResetTransform();
    RectF box;
    g.MeasureString(text, -1, GetCachedFont(size, bold),
        RectF(0, 0, 1000, 40), GetCachedFormat(0), &box);
    g.Restore(state);
    return box.Width;
}

// Fluent surface: transparent tint fill + thin sheen on top (optional warm glow)
// + a 1px border that is brighter on top and dimmer at the bottom (Win11 strokes).
static void DrawGlassPanel(
    Graphics& g, RectF r, float d, const Color& tint,
    int sheen, int rim, bool warmGlow
) {
    GraphicsPath shape;
    BuildRoundPath(shape, r, d);

    SolidBrush tintBrush(tint);
    g.FillPath(&tintBrush, &shape);

    GraphicsState state = g.Save();
    g.SetClip(&shape, CombineModeIntersect);

    // Soft sheen from the top
    if (sheen > 0) {
        LinearGradientBrush b(
            PointF(r.X, r.Y), PointF(r.X, r.Y + r.Height),
            Color((BYTE)sheen, 255, 255, 255),
            Color(0, 255, 255, 255));
        g.FillRectangle(&b, r);
    }

    // Bottom-right corner glow (optional, color from the theme)
    if (warmGlow) {
        GraphicsPath glow;
        glow.AddEllipse(RectF(r.X + r.Width * 0.35f, r.Y + r.Height * 0.45f,
            r.Width * 0.9f, r.Height * 0.9f));
        PathGradientBrush pb(&glow);
        pb.SetCenterColor(g_theme->glow);
        Color edge(0, g_theme->glow.GetR(), g_theme->glow.GetG(), g_theme->glow.GetB());
        INT count = 1;
        pb.SetSurroundColors(&edge, &count);
        g.FillPath(&pb, &glow);
    }

    g.Restore(state);

    // 1px border: bright on top, dim at the bottom
    if (rim > 0) {
        const Color& rc = g_theme->sep;
        LinearGradientBrush rb(
            PointF(r.X, r.Y), PointF(r.X, r.Y + r.Height),
            WithA(rc, rim), WithA(rc, rim / 3));
        Pen pen(&rb, 1.0f);
        GraphicsPath rimPath;
        BuildRoundPath(rimPath,
            RectF(r.X + 0.5f, r.Y + 0.5f, r.Width - 1.0f, r.Height - 1.0f),
            max(d - 1.0f, 1.0f));
        g.DrawPath(&pen, &rimPath);
    }
}

// Progress bar: thin transparent track, solid colored fill. Rounding follows the theme.
// `pct` is a float so it can be drawn at intermediate values (animation).
static void DrawBar(Graphics& g, float x, float y, float w, float h, float pct, const Color& color) {
    float rad = h * g_theme->barRound;
    FillRound(g, RectF(x, y, w, h), rad, g_theme->track);

    if (pct <= 0.05f) return;
    if (pct > 100.0f) pct = 100.0f;

    float fillWidth = max(h, w * pct / 100.0f);
    FillRound(g, RectF(x, y, fillWidth, h), rad, color);
}

// Cached GDI surface for one layered window. Recreating the memory DC and the
// DIB section on every frame is unnecessary; only the size (DPI) changes.
struct LayeredSurface {
    HDC mem = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    void* bits = nullptr;
    int width = 0;
    int height = 0;

    bool Ensure(HDC screen, int w, int h) {
        if (mem && dib && width == w && height == h) return true;
        Release();

        mem = CreateCompatibleDC(screen);
        if (!mem) return false;

        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h; // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib || !bits) {
            Release();
            return false;
        }

        HGDIOBJ previous = SelectObject(mem, dib);
        oldBitmap = (previous && previous != HGDI_ERROR) ? previous : nullptr;
        width = w;
        height = h;
        return true;
    }

    void Release() {
        if (mem && oldBitmap) SelectObject(mem, oldBitmap);
        oldBitmap = nullptr;
        if (dib) DeleteObject(dib);
        dib = nullptr;
        bits = nullptr;
        if (mem) DeleteDC(mem);
        mem = nullptr;
        width = 0;
        height = 0;
    }
};

static LayeredSurface g_indicatorSurface;
static LayeredSurface g_popupSurface;

// Paints through `paint` into a pre-multiplied ARGB DIB and presents it as a
// layered window. The window must have WS_EX_LAYERED. `paint` receives DIP
// dimensions; a single transform scales all drawing to physical pixels.
// `dst` is the window position on screen (nullptr = keep the current position).
// `alpha` is the whole-window opacity (0-255), used for fade in/out.
static void RenderLayered(
    HWND hwnd, LayeredSurface& surface, int dipWidth, int dipHeight,
    void (*paint)(Graphics&, int, int),
    const POINT* dst = nullptr, BYTE alpha = 255
) {
    int w = Dip(dipWidth);
    int h = Dip(dipHeight);
    if (!hwnd || !IsWindow(hwnd) || w <= 0 || h <= 0) return;

    HDC screen = GetDC(nullptr);
    if (!screen) return;

    if (!surface.Ensure(screen, w, h)) {
        ReleaseDC(nullptr, screen);
        return;
    }

    memset(surface.bits, 0, (size_t)w * h * 4);

    {
        Bitmap bitmap(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)surface.bits);
        Graphics g(&bitmap);
        g.Clear(Color(0, 0, 0, 0));
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        g.ScaleTransform(g_uiScale, g_uiScale);
        g_alphaScale = 1.0f;
        paint(g, dipWidth, dipHeight);
        g_alphaScale = 1.0f;
    }

    POINT src = { 0, 0 };
    SIZE size = { w, h };
    POINT dstCopy = {};
    if (dst) dstCopy = *dst;
    BLENDFUNCTION blend = { AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA };
    UpdateLayeredWindow(hwnd, screen, dst ? &dstCopy : nullptr, &size,
        surface.mem, &src, 0, &blend, ULW_ALPHA);

    ReleaseDC(nullptr, screen);
}

// ------------------------------------------------------------
// Claude logo (transparent PNG embedded in the source)
// ------------------------------------------------------------
// 64x64 PNG, no background (alpha 0 outside the logo), with the burst center
// exactly in the middle so it can be rotated without wobbling. Embedded
// directly because a Windhawk mod is a single file (no resources).

static const unsigned char kClaudeLogoPng[] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
    0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x40, 0x08, 0x06, 0x00, 0x00, 0x00, 0xAA, 0x69, 0x71,
    0xDE, 0x00, 0x00, 0x0C, 0x22, 0x49, 0x44, 0x41, 0x54, 0x78, 0xDA, 0xD5, 0x9B, 0x7B, 0x94, 0x55,
    0x55, 0x1D, 0xC7, 0x3F, 0xE7, 0xDC, 0xC3, 0xCC, 0xF0, 0x48, 0x20, 0xC2, 0x20, 0x04, 0x29, 0x58,
    0x54, 0x80, 0xF9, 0x28, 0x79, 0x18, 0x06, 0xAD, 0x25, 0x68, 0x52, 0x5A, 0xF9, 0xA0, 0x42, 0x29,
    0x35, 0xC2, 0x95, 0xE9, 0x24, 0x82, 0x68, 0xA5, 0x95, 0x8B, 0x25, 0x26, 0x06, 0x58, 0xD9, 0xC3,
    0x96, 0xA2, 0xA9, 0xA5, 0x20, 0xBD, 0x68, 0x65, 0x19, 0xAB, 0x55, 0x42, 0xF9, 0xC0, 0x96, 0x24,
    0x84, 0x91, 0x99, 0x96, 0x28, 0x8D, 0xF2, 0x32, 0x66, 0x64, 0x98, 0x39, 0xE7, 0x9E, 0xFE, 0x98,
    0xEF, 0x8E, 0xDF, 0x6C, 0xCF, 0x99, 0x39, 0xF7, 0xDE, 0xC1, 0x45, 0x67, 0xAD, 0xB3, 0xEE, 0x5C,
    0xEE, 0x3E, 0x67, 0xEF, 0xFD, 0xFB, 0x7D, 0x7F, 0xDF, 0xDF, 0x6B, 0x13, 0x6C, 0x5B, 0x34, 0x8B,
    0x1E, 0xB8, 0x42, 0x7D, 0xA6, 0xBA, 0xFF, 0x6F, 0xAE, 0xB0, 0x07, 0xDE, 0x11, 0x00, 0x65, 0xDD,
    0x69, 0x8D, 0xEF, 0x0C, 0x7A, 0x68, 0x4D, 0x85, 0xAF, 0xA8, 0x07, 0x04, 0x58, 0x06, 0x46, 0x03,
    0xED, 0xC0, 0x4B, 0xC0, 0xFE, 0x2A, 0xDF, 0x55, 0x02, 0x12, 0x23, 0xC4, 0xF2, 0xE1, 0x8E, 0x80,
    0x92, 0x16, 0xF9, 0x0D, 0x60, 0x2B, 0xB0, 0x05, 0xF8, 0x2B, 0xF0, 0x35, 0x09, 0x36, 0xAC, 0x70,
    0x1D, 0x09, 0xF0, 0x06, 0xE0, 0x1D, 0x7A, 0x6F, 0x70, 0x38, 0x0B, 0xC0, 0x69, 0x6B, 0x36, 0x70,
    0xA9, 0x36, 0xDC, 0x0F, 0x18, 0x01, 0x5C, 0x09, 0x5C, 0xA8, 0x4D, 0x44, 0x15, 0xA0, 0xE8, 0x64,
    0xE0, 0x61, 0x60, 0x33, 0x70, 0x53, 0x0F, 0x98, 0xD3, 0x21, 0x13, 0x80, 0xD3, 0xD6, 0x48, 0xE0,
    0x3B, 0xC6, 0xF6, 0x53, 0x20, 0xD6, 0xF7, 0x46, 0x6D, 0x3E, 0x29, 0x60, 0xF3, 0x29, 0x30, 0x10,
    0x58, 0x0B, 0x8C, 0xD3, 0xFB, 0xAF, 0x30, 0x42, 0x2C, 0x1D, 0x6E, 0x02, 0x70, 0xD0, 0x1C, 0x2C,
    0xC8, 0x3A, 0xE2, 0x0A, 0x8C, 0xC6, 0xC7, 0x02, 0x33, 0xB4, 0xB9, 0xA8, 0x1B, 0x24, 0xA5, 0xC0,
    0xC7, 0x80, 0xFE, 0xE2, 0x11, 0x47, 0xA8, 0x73, 0x8C, 0x67, 0x39, 0xAC, 0x04, 0xE0, 0xC8, 0x69,
    0x1B, 0xD0, 0x64, 0xB4, 0x88, 0xB7, 0xE0, 0x46, 0x6F, 0x7C, 0xD6, 0xE5, 0xC6, 0x7E, 0xC4, 0x83,
    0x7C, 0x28, 0x3E, 0x29, 0xB2, 0xC6, 0x92, 0x84, 0x1C, 0x55, 0xB3, 0x9F, 0x6A, 0x04, 0x90, 0x6A,
    0xD2, 0xFF, 0x00, 0x4F, 0xE8, 0x7B, 0x39, 0x43, 0xAB, 0xA7, 0x00, 0xC7, 0x9B, 0xF1, 0x59, 0x57,
    0x22, 0x01, 0x0E, 0xD6, 0xA7, 0x25, 0xBE, 0x6D, 0x15, 0x70, 0x51, 0x6C, 0xCC, 0x2F, 0x78, 0x3D,
    0x48, 0xD0, 0x5D, 0xB7, 0xE4, 0x4C, 0x98, 0xE8, 0xDD, 0x8D, 0x5D, 0x40, 0xD8, 0x3D, 0xD7, 0x00,
    0x0C, 0xCA, 0x58, 0xD3, 0xD3, 0xDD, 0x98, 0x80, 0xDB, 0xFC, 0x54, 0xE0, 0x32, 0xDD, 0xC7, 0x57,
    0x4A, 0x9E, 0xD5, 0x0A, 0x20, 0xD1, 0x02, 0x7E, 0x01, 0xAC, 0x32, 0x8B, 0xF1, 0x51, 0x70, 0x8E,
    0x3C, 0x43, 0xB9, 0x8B, 0xB9, 0xFA, 0xC9, 0xFE, 0x7D, 0xAF, 0xF0, 0x6C, 0x17, 0x02, 0x70, 0x04,
    0x7B, 0x39, 0xF0, 0x3B, 0xE0, 0x66, 0xDD, 0x3F, 0xD3, 0xBB, 0xD2, 0xA2, 0x48, 0xA8, 0x05, 0x01,
    0x6E, 0x92, 0xCB, 0x81, 0x3D, 0x1E, 0x17, 0x04, 0x5A, 0x60, 0x1F, 0x60, 0x5E, 0x8E, 0x56, 0xDC,
    0x02, 0x07, 0x6A, 0x9C, 0xBD, 0x76, 0x03, 0xDB, 0x73, 0x04, 0x10, 0x09, 0xEE, 0x0B, 0x80, 0x65,
    0x12, 0x56, 0x0C, 0x1C, 0x00, 0x86, 0x03, 0x4B, 0x2B, 0xD9, 0x5B, 0x58, 0xE0, 0xB7, 0x40, 0x1A,
    0x0D, 0x33, 0xC8, 0x30, 0x04, 0x5E, 0x04, 0x16, 0x67, 0x44, 0x6F, 0x0E, 0x05, 0x17, 0x49, 0x2B,
    0x89, 0xA7, 0x15, 0x2B, 0x80, 0xC8, 0xCB, 0x23, 0xFE, 0x01, 0xBC, 0x92, 0x41, 0xB0, 0x6E, 0xF3,
    0x17, 0x6B, 0xA3, 0xB1, 0xF1, 0x3E, 0x75, 0x1A, 0x3B, 0x57, 0x91, 0x69, 0x52, 0x44, 0x08, 0x61,
    0x37, 0xC1, 0x89, 0xD3, 0x40, 0x92, 0xE3, 0x93, 0x9D, 0x10, 0x6E, 0x01, 0x9E, 0xF2, 0x9E, 0x73,
    0x39, 0xC2, 0x9B, 0x81, 0x0B, 0xBA, 0x20, 0xC3, 0x37, 0x9A, 0x77, 0xB9, 0xCD, 0x6E, 0x36, 0x42,
    0xF4, 0x37, 0x7F, 0x8E, 0xE2, 0x0F, 0x67, 0x86, 0x81, 0x87, 0x94, 0x67, 0x80, 0x17, 0x8A, 0xBA,
    0xD0, 0xB0, 0x8B, 0xCD, 0x9F, 0x06, 0xFC, 0x19, 0xF8, 0x03, 0xF0, 0x23, 0xE0, 0x5D, 0x39, 0x93,
    0x06, 0x82, 0xDF, 0x95, 0x19, 0x1A, 0x73, 0xDF, 0x17, 0x00, 0x47, 0x78, 0x28, 0x70, 0x9F, 0x47,
    0x66, 0xAC, 0x61, 0x53, 0x06, 0xE1, 0xC5, 0xC0, 0xFB, 0x80, 0xBB, 0x8C, 0xE0, 0x03, 0x4F, 0x19,
    0x01, 0xB0, 0x1E, 0x78, 0xD5, 0xA0, 0xAA, 0x22, 0x01, 0x84, 0x7A, 0x68, 0x22, 0xB0, 0x5A, 0x9B,
    0x3E, 0x49, 0x81, 0xCA, 0x7A, 0xE0, 0x3C, 0x43, 0x76, 0x61, 0x06, 0x21, 0x3E, 0xE0, 0x11, 0xA2,
    0x13, 0xE6, 0x30, 0xC1, 0x36, 0x0B, 0x05, 0x83, 0x8D, 0x30, 0xDD, 0x3B, 0x9F, 0xF4, 0x10, 0x96,
    0x00, 0x47, 0x03, 0xF7, 0x03, 0xF5, 0x9E, 0x00, 0xAD, 0xA6, 0x53, 0x60, 0x65, 0x25, 0x01, 0x54,
    0x9E, 0x00, 0xA6, 0x89, 0x9D, 0xDB, 0x0C, 0xC9, 0x1C, 0x21, 0xE9, 0xAF, 0x30, 0x89, 0x50, 0xE4,
    0x21, 0x61, 0x81, 0x9E, 0xF1, 0x09, 0x31, 0x05, 0xE6, 0xCB, 0xDE, 0x7D, 0x2E, 0x78, 0x8B, 0x27,
    0x80, 0x66, 0xE0, 0x6F, 0xE6, 0xD9, 0x40, 0xF6, 0xBD, 0x4A, 0xC2, 0xCA, 0xB2, 0xED, 0x44, 0x6B,
    0xB9, 0x1A, 0x78, 0x28, 0xC3, 0x2B, 0x15, 0x16, 0x80, 0x5B, 0xF4, 0x16, 0x03, 0xBD, 0xD0, 0xC0,
    0x29, 0x91, 0x6F, 0x5F, 0x27, 0x8D, 0xC4, 0xFA, 0xCD, 0x69, 0x6A, 0x2B, 0xF0, 0x6D, 0x8F, 0x0B,
    0x42, 0xC3, 0x05, 0x9F, 0x33, 0x28, 0x70, 0x73, 0x1D, 0x95, 0x61, 0xC3, 0x4D, 0x26, 0xC4, 0x4E,
    0x64, 0xF3, 0x13, 0x34, 0x9F, 0x8F, 0x20, 0xB7, 0x86, 0xFB, 0x4C, 0x26, 0x5A, 0x38, 0x95, 0x0E,
    0x73, 0x5C, 0xDB, 0x93, 0xD2, 0x84, 0xB3, 0x3D, 0xEB, 0x0D, 0x62, 0x05, 0x1F, 0x0F, 0x03, 0xA7,
    0xEA, 0xBB, 0xF5, 0x18, 0x8B, 0x81, 0x9D, 0x06, 0x4D, 0x16, 0x59, 0x8D, 0x0A, 0x7A, 0xAC, 0x76,
    0x86, 0x7A, 0x6B, 0xD8, 0xAA, 0xB1, 0x75, 0xCA, 0x0D, 0x2E, 0x55, 0x62, 0x14, 0x67, 0xE4, 0x15,
    0x4E, 0xF3, 0x5B, 0x80, 0x4F, 0x1B, 0x81, 0xA5, 0xD5, 0x0A, 0xC0, 0x69, 0xF2, 0x79, 0xE0, 0x7C,
    0xA0, 0xC5, 0xB0, 0xAF, 0x1F, 0x84, 0x0C, 0x05, 0x7E, 0x05, 0x5C, 0xA5, 0xE7, 0x12, 0x2D, 0x7A,
    0x17, 0x70, 0xBD, 0xF1, 0x02, 0xD6, 0x23, 0x0C, 0x02, 0x3E, 0x6F, 0x5C, 0x5E, 0x94, 0x41, 0x82,
    0x4F, 0x18, 0x62, 0x9D, 0x06, 0x2C, 0x37, 0x3C, 0x43, 0x06, 0xE9, 0x35, 0x03, 0xB3, 0xF4, 0x59,
    0x71, 0xF2, 0x14, 0x76, 0x11, 0xC6, 0xFE, 0x14, 0x98, 0x0C, 0x6C, 0x30, 0xB0, 0x2A, 0x7B, 0xC5,
    0x90, 0x14, 0x58, 0xA2, 0xB1, 0x43, 0xB5, 0xE8, 0x3A, 0xE0, 0xBB, 0x0A, 0x65, 0x7D, 0x53, 0x48,
    0x65, 0x06, 0x43, 0xF5, 0x77, 0x7F, 0x43, 0x82, 0x25, 0x0F, 0x01, 0xC3, 0xE4, 0x7D, 0x4A, 0x19,
    0x79, 0x82, 0x55, 0xD6, 0x67, 0xF4, 0x4C, 0x45, 0xD0, 0xEF, 0x2E, 0x0E, 0x70, 0x3E, 0x7F, 0x33,
    0xF0, 0x7E, 0xE0, 0x06, 0x8D, 0x0D, 0x0D, 0x1A, 0x42, 0x63, 0x83, 0x67, 0x02, 0x8F, 0xC8, 0x75,
    0xB6, 0xA9, 0x2C, 0x76, 0x6D, 0x4E, 0x74, 0x38, 0x40, 0x84, 0x98, 0x4A, 0xFB, 0xFD, 0x8C, 0x00,
    0xDA, 0x4D, 0x16, 0x78, 0x37, 0x30, 0x24, 0x87, 0xF4, 0x9C, 0x39, 0xDC, 0x2C, 0x21, 0xF9, 0x28,
    0xED, 0x91, 0x64, 0x28, 0x31, 0x36, 0x75, 0x35, 0x70, 0xBA, 0x4C, 0x23, 0x32, 0x76, 0x16, 0x98,
    0xC9, 0x47, 0xC8, 0x0D, 0x2E, 0xD6, 0x66, 0xEE, 0x05, 0x36, 0x7A, 0x8C, 0xEC, 0xC8, 0x6F, 0x9E,
    0xCC, 0x21, 0x02, 0x7A, 0x19, 0xCD, 0xBD, 0x20, 0x12, 0xBC, 0x4E, 0xF0, 0xCF, 0x22, 0x3D, 0x67,
    0xF7, 0x8F, 0xCA, 0xEB, 0x14, 0x66, 0xFC, 0x6A, 0x72, 0x81, 0xB2, 0xB1, 0xFB, 0x07, 0x4C, 0x7C,
    0xE0, 0x60, 0x19, 0x9B, 0xDF, 0x9D, 0x89, 0x7C, 0x51, 0x5E, 0x62, 0x84, 0xC2, 0x52, 0xBC, 0xE0,
    0xC7, 0xD5, 0xFE, 0xCE, 0x35, 0xA4, 0xE6, 0xDE, 0xB3, 0x11, 0xF8, 0x20, 0x70, 0x4D, 0x0E, 0xE9,
    0x39, 0xBB, 0x7F, 0x45, 0xE5, 0xB8, 0xB8, 0xD6, 0x52, 0x7C, 0x91, 0x84, 0x21, 0x35, 0x9A, 0xD8,
    0xA1, 0x85, 0x9F, 0xAF, 0x1C, 0x20, 0x32, 0x61, 0xB2, 0x35, 0x91, 0x69, 0xC0, 0xE3, 0x8A, 0x1D,
    0xEE, 0x35, 0x48, 0xB2, 0x71, 0xC1, 0x0C, 0xB9, 0x46, 0x6B, 0xFF, 0xD3, 0xC5, 0x27, 0xE4, 0x84,
    0xCD, 0x6E, 0x9E, 0xB9, 0x42, 0x4A, 0x77, 0x76, 0xEF, 0x5C, 0x69, 0x29, 0xAF, 0x60, 0x52, 0x49,
    0x36, 0x98, 0x18, 0x57, 0x78, 0x37, 0xF0, 0x1E, 0xE0, 0x1E, 0x13, 0x2B, 0xC4, 0x9E, 0x97, 0x18,
    0xAC, 0x54, 0x75, 0xAA, 0x37, 0x97, 0x0B, 0x61, 0x27, 0x03, 0x1F, 0xF6, 0x7E, 0x1B, 0x60, 0x36,
    0x1E, 0xE4, 0x40, 0xFF, 0x16, 0xA1, 0x30, 0xF2, 0x5C, 0x74, 0x98, 0x51, 0x1D, 0x4A, 0x8D, 0x87,
    0x8A, 0xB3, 0xD2, 0xF2, 0xA0, 0xCA, 0xCE, 0x90, 0xB5, 0xBB, 0x73, 0x55, 0xC5, 0x1D, 0x6E, 0x78,
    0x23, 0xA8, 0x24, 0x27, 0xCF, 0x08, 0xC4, 0x82, 0x1C, 0xE8, 0x6F, 0x07, 0xDE, 0x09, 0xB4, 0x7A,
    0xF9, 0x48, 0x1E, 0x07, 0xF4, 0x51, 0xA0, 0x35, 0x5A, 0x45, 0xDC, 0xDF, 0x8A, 0x64, 0xFF, 0x47,
    0xCE, 0xD5, 0x36, 0x46, 0x12, 0x23, 0xF5, 0x55, 0xD2, 0xF4, 0x52, 0x53, 0xC8, 0x8C, 0xBD, 0x64,
    0x24, 0xE8, 0xA6, 0xA6, 0x40, 0x81, 0x71, 0xA1, 0xB8, 0xA1, 0x25, 0x67, 0xCC, 0x70, 0x6D, 0x74,
    0xAC, 0x72, 0x98, 0xB7, 0x03, 0xA3, 0xE4, 0x49, 0xDC, 0x3E, 0x0F, 0xA8, 0x8F, 0xB1, 0xC8, 0xB9,
    0x68, 0x87, 0x80, 0xC0, 0x40, 0x26, 0xAB, 0xC0, 0x59, 0x09, 0x1A, 0x96, 0xC9, 0x87, 0x27, 0x19,
    0x19, 0x5B, 0x2D, 0xD5, 0xA7, 0x5F, 0x02, 0x33, 0x4D, 0x0A, 0x3D, 0x46, 0x66, 0x38, 0x51, 0x1B,
    0x1E, 0x05, 0xF4, 0xED, 0xE2, 0x1D, 0xED, 0x8A, 0x51, 0x5E, 0x52, 0x18, 0xDF, 0x06, 0x04, 0x91,
    0x81, 0x43, 0xD2, 0x05, 0x51, 0x06, 0x39, 0x1A, 0x4A, 0x8D, 0xDD, 0x07, 0x42, 0xC3, 0x06, 0x09,
    0x61, 0x96, 0xB7, 0x81, 0x6A, 0x2F, 0x37, 0xE7, 0x5E, 0x99, 0xDA, 0x64, 0x69, 0x77, 0x50, 0x0E,
    0x49, 0x96, 0x33, 0x52, 0xF2, 0xC8, 0xAC, 0x61, 0xB5, 0x36, 0x1F, 0x01, 0x71, 0x64, 0x60, 0x38,
    0x01, 0xD8, 0xA7, 0x89, 0x9A, 0x65, 0x67, 0x6D, 0x55, 0x44, 0x57, 0x2F, 0x2A, 0x7D, 0xFE, 0x35,
    0xF0, 0x75, 0x65, 0x80, 0x69, 0x0D, 0x48, 0x70, 0xA4, 0xF5, 0x89, 0x0C, 0xE1, 0x27, 0x39, 0xE3,
    0xB3, 0xC8, 0xFD, 0x19, 0x85, 0xD9, 0xCB, 0xAD, 0x8B, 0x8F, 0xB4, 0xC0, 0xFB, 0xE4, 0x82, 0x12,
    0x6D, 0x7C, 0xBF, 0xCA, 0xDE, 0xEE, 0xDE, 0xA7, 0xBA, 0xDF, 0x1E, 0xC5, 0xFA, 0x7B, 0xE4, 0x8B,
    0x5F, 0xD1, 0xEF, 0xCD, 0xFA, 0xF7, 0x5D, 0x2A, 0x46, 0xB4, 0x29, 0x2F, 0x5F, 0x03, 0x7C, 0x5F,
    0x55, 0x9C, 0x72, 0x8D, 0x35, 0xC8, 0x72, 0x86, 0x32, 0x82, 0x1C, 0x74, 0xED, 0x57, 0x59, 0x6D,
    0x93, 0x0A, 0x3A, 0x7F, 0x14, 0xF9, 0x1D, 0xF0, 0x63, 0x1C, 0xD7, 0xD3, 0x9B, 0x6A, 0xFC, 0x79,
    0x1F, 0xD9, 0xD2, 0x9B, 0x2A, 0x5C, 0x60, 0x9B, 0x04, 0xB5, 0x4B, 0xD9, 0xE0, 0x2E, 0xD5, 0xF6,
    0x9B, 0x7B, 0x88, 0x07, 0xD2, 0x9C, 0x0D, 0x27, 0xCA, 0x3B, 0xFE, 0x02, 0xFC, 0x49, 0x5A, 0x7E,
    0x4A, 0x51, 0x6B, 0x39, 0x83, 0xAF, 0x3A, 0x99, 0x48, 0xA4, 0x81, 0x17, 0xA9, 0xD8, 0x51, 0xA9,
    0xAD, 0x5A, 0x96, 0xAF, 0x93, 0x5D, 0x0E, 0x12, 0x41, 0x01, 0x7C, 0xA8, 0x00, 0xC3, 0x17, 0x75,
    0xBB, 0xEE, 0x6A, 0xD7, 0x06, 0x1F, 0x95, 0x66, 0x1F, 0x07, 0xFE, 0x2E, 0xE4, 0x92, 0x61, 0xFB,
    0xF6, 0xFC, 0x42, 0x92, 0x55, 0x5F, 0x0F, 0x14, 0xD8, 0xBC, 0x24, 0x82, 0x71, 0x3D, 0xBF, 0x23,
    0x84, 0x8E, 0xBE, 0x42, 0x45, 0x03, 0xD0, 0x5B, 0x9F, 0x75, 0x8A, 0xE1, 0x1D, 0xB9, 0x94, 0xE8,
    0xF9, 0x76, 0xB6, 0xD3, 0x78, 0x0B, 0xF0, 0x7B, 0x41, 0x79, 0x83, 0x34, 0xBC, 0xAF, 0x82, 0x08,
    0x36, 0x57, 0xFB, 0x18, 0x5F, 0x1D, 0x00, 0x0F, 0xEA, 0xCE, 0xBB, 0x22, 0x73, 0xD7, 0x4B, 0x10,
    0xF5, 0x12, 0x84, 0x7F, 0xD7, 0x2B, 0xAA, 0x43, 0x85, 0xCC, 0xC6, 0x1A, 0x38, 0xC0, 0xC5, 0xFB,
    0x47, 0xD1, 0xD1, 0x6E, 0x9B, 0x68, 0x78, 0xC6, 0x56, 0x93, 0x63, 0xC3, 0x4D, 0x7B, 0xF5, 0x77,
    0xB3, 0xF8, 0xA0, 0x35, 0x23, 0x14, 0x07, 0xAF, 0xA6, 0x97, 0x55, 0x62, 0x4E, 0xE9, 0xDC, 0xFA,
    0x76, 0x12, 0x6D, 0x2E, 0xB8, 0xF8, 0x61, 0x4A, 0x5A, 0xAA, 0x49, 0x56, 0xDC, 0x5A, 0xFA, 0x1B,
    0xFF, 0x5F, 0xC9, 0xD5, 0x2A, 0xF4, 0xEC, 0x15, 0x51, 0xAF, 0x51, 0xC9, 0x2C, 0xCE, 0x8B, 0x04,
    0x93, 0x82, 0x0B, 0xCA, 0xFB, 0x1E, 0x99, 0x78, 0x7B, 0x18, 0xB0, 0x10, 0xF8, 0xAC, 0x10, 0x91,
    0xD6, 0x60, 0x02, 0xDB, 0xF4, 0x39, 0x26, 0x03, 0x19, 0x89, 0x17, 0xAB, 0x04, 0x26, 0xA8, 0x6B,
    0xA0, 0x73, 0xDF, 0xF1, 0x78, 0x65, 0x9A, 0x67, 0xCA, 0xDC, 0x43, 0xA0, 0x1C, 0x55, 0x41, 0x78,
    0xFE, 0xF7, 0xD0, 0x78, 0x81, 0x06, 0x95, 0xBF, 0x17, 0x29, 0x04, 0x75, 0xA4, 0xD5, 0xCB, 0x90,
    0x51, 0x58, 0xE1, 0x7C, 0x3B, 0x15, 0x61, 0x0E, 0x53, 0x96, 0x39, 0x19, 0x38, 0x41, 0xD1, 0x5C,
    0x56, 0x8D, 0xB0, 0x6C, 0x84, 0x67, 0xE1, 0x1E, 0x03, 0x93, 0x80, 0xDB, 0x81, 0xB3, 0x9D, 0x09,
    0xD5, 0x72, 0x48, 0x2A, 0x34, 0xF9, 0x3D, 0xC0, 0x59, 0xC0, 0x97, 0x81, 0x63, 0xBC, 0x1C, 0xDF,
    0x21, 0xE0, 0x3A, 0x49, 0xFF, 0x38, 0x2F, 0x97, 0xA0, 0x9B, 0xEE, 0xD4, 0x7B, 0x81, 0x1F, 0x6B,
    0xF3, 0x1B, 0xF5, 0x5B, 0x6F, 0x3A, 0xCE, 0x12, 0x4D, 0x00, 0xA6, 0x28, 0x24, 0x1E, 0x9D, 0x23,
    0x90, 0xD4, 0x9B, 0x6B, 0xA6, 0xF2, 0x86, 0xA7, 0x81, 0xB0, 0xDA, 0x13, 0x22, 0x91, 0x71, 0x2B,
    0x27, 0x89, 0x3C, 0xEF, 0xD7, 0xE6, 0x13, 0x93, 0x0C, 0x45, 0x0A, 0x46, 0x8E, 0x11, 0x6F, 0xD8,
    0xEE, 0x52, 0x58, 0x50, 0xC8, 0x89, 0x88, 0xEF, 0x11, 0x53, 0x42, 0x6F, 0x95, 0x37, 0xF8, 0x9E,
    0x6A, 0x13, 0xE3, 0x75, 0xCF, 0x51, 0x3D, 0x72, 0x93, 0xC8, 0xAF, 0x64, 0x3C, 0x55, 0x24, 0xF2,
    0x5C, 0x0E, 0xFC, 0xCB, 0x21, 0xB2, 0xD2, 0x74, 0xD8, 0x26, 0x3E, 0xA3, 0x54, 0xFD, 0xF9, 0x94,
    0x87, 0x04, 0x57, 0xED, 0x6D, 0x53, 0x86, 0xF8, 0x25, 0xE0, 0xE3, 0xC0, 0x0F, 0x4D, 0x60, 0x52,
    0x56, 0xDC, 0x31, 0xA7, 0x40, 0xFA, 0xEC, 0x04, 0xDD, 0x4B, 0xD1, 0xDC, 0x19, 0xD2, 0x5E, 0x9D,
    0x81, 0x7B, 0x16, 0x7F, 0x8D, 0x04, 0xDE, 0x2D, 0xD8, 0x4F, 0x52, 0xA0, 0xB4, 0xCC, 0x34, 0x5D,
    0x2A, 0xAA, 0x07, 0xD8, 0x26, 0x45, 0x7F, 0x3A, 0x0E, 0x31, 0x35, 0x2A, 0x56, 0x48, 0xBD, 0x6A,
    0x31, 0xF2, 0xD9, 0xF3, 0x81, 0xC7, 0xE8, 0x38, 0xFD, 0xF5, 0x90, 0xB1, 0xCF, 0x5E, 0x4A, 0x6B,
    0x5F, 0x96, 0xB6, 0xE2, 0x8C, 0x0E, 0x53, 0xD6, 0xE5, 0xB8, 0x64, 0x87, 0x0A, 0x29, 0x8F, 0xE9,
    0x7B, 0xBB, 0x47, 0x7E, 0x74, 0x53, 0x20, 0xED, 0x54, 0x43, 0x0C, 0x0B, 0x6A, 0xDD, 0x49, 0x79,
    0xBA, 0x26, 0xBE, 0x86, 0x83, 0xCD, 0x4E, 0x3B, 0xAE, 0x45, 0x04, 0x38, 0x55, 0xE3, 0x86, 0xA8,
    0x6A, 0x8B, 0xD9, 0xFC, 0x13, 0x2A, 0x9C, 0x9E, 0x6E, 0x9E, 0xFB, 0x0D, 0x70, 0x47, 0x06, 0x92,
    0x50, 0x1A, 0xFC, 0xAA, 0x9E, 0x6D, 0x53, 0x49, 0x7D, 0x1D, 0xF0, 0x01, 0x6D, 0x3E, 0x32, 0x4A,
    0x88, 0xBD, 0xAA, 0x75, 0xC9, 0x04, 0x7B, 0x25, 0xAF, 0x34, 0x57, 0x48, 0x00, 0x4E, 0x5A, 0x0D,
    0xC0, 0x8D, 0xB2, 0xF5, 0x31, 0x26, 0x38, 0xB1, 0x09, 0xC9, 0x3A, 0xD9, 0xEA, 0x8D, 0x46, 0x1B,
    0x2B, 0xC5, 0xDE, 0xED, 0x46, 0x40, 0xB3, 0xF5, 0xFB, 0xDB, 0xCC, 0xF3, 0xCF, 0xD2, 0x71, 0xD0,
    0xA2, 0xD9, 0x98, 0x83, 0x43, 0x55, 0x93, 0x08, 0x70, 0xA7, 0x60, 0xDF, 0xA6, 0x48, 0xF5, 0xE7,
    0xC0, 0x27, 0x0D, 0x82, 0x82, 0x1C, 0xD3, 0x89, 0xE9, 0xDC, 0xE2, 0x2F, 0x5C, 0x13, 0x74, 0xD2,
    0x9A, 0xA4, 0x98, 0x7B, 0xA1, 0x89, 0xA9, 0x4B, 0xE6, 0x73, 0xAF, 0xDA, 0x57, 0xD3, 0x65, 0x67,
    0x0D, 0x9A, 0xF4, 0x5A, 0xF5, 0x09, 0x62, 0x23, 0x90, 0x46, 0xC5, 0xF1, 0x83, 0xBC, 0x96, 0x58,
    0xAB, 0xDE, 0x73, 0x83, 0x61, 0x7F, 0x27, 0xFC, 0x0B, 0xE4, 0xF2, 0x4E, 0x10, 0x07, 0x38, 0x21,
    0x94, 0x84, 0x9A, 0x2B, 0x4C, 0xD1, 0x36, 0xA8, 0xC6, 0x95, 0xE5, 0x69, 0xBE, 0x2C, 0x6D, 0xAD,
    0x57, 0x10, 0x11, 0x9B, 0xAA, 0x91, 0xD3, 0xFA, 0x5A, 0xE0, 0x44, 0xE0, 0x5B, 0xFA, 0xB7, 0x5E,
    0xDA, 0xCC, 0x69, 0x72, 0x89, 0xB6, 0x50, 0x7A, 0x17, 0x70, 0x9B, 0xDE, 0x31, 0x44, 0x69, 0xB8,
    0xFB, 0x7D, 0xBB, 0x9E, 0x5F, 0x21, 0x92, 0x0A, 0xE9, 0xDC, 0x1A, 0xBF, 0x43, 0x28, 0x3A, 0x59,
    0x48, 0xAB, 0x33, 0x81, 0xD0, 0x4D, 0xC0, 0x57, 0xCD, 0xFA, 0x7A, 0xE4, 0x94, 0x98, 0x83, 0xF7,
    0x65, 0x1A, 0xD3, 0xEA, 0x55, 0x77, 0x9A, 0xE8, 0x68, 0x58, 0x9E, 0xA1, 0x4C, 0xCC, 0x49, 0xBF,
    0x5D, 0xDA, 0xFA, 0x81, 0x57, 0x2D, 0xDA, 0x06, 0x5C, 0x62, 0xDC, 0xE7, 0x5B, 0xBD, 0xB6, 0x59,
    0x93, 0xC6, 0xB7, 0x48, 0xA3, 0xBE, 0x57, 0xE8, 0x0B, 0xDC, 0x29, 0x33, 0x98, 0xA9, 0x1A, 0x83,
    0x8B, 0x2F, 0xDA, 0x85, 0xB6, 0x15, 0x05, 0xE3, 0x8B, 0x8A, 0x04, 0x90, 0x9A, 0xB0, 0xD2, 0xF9,
    0xD3, 0x55, 0xD2, 0xFA, 0x4A, 0x53, 0x7D, 0x29, 0x9B, 0x94, 0xF8, 0x5E, 0x0E, 0xF6, 0xF1, 0x03,
    0xC1, 0xF5, 0x3C, 0x65, 0x70, 0xCE, 0x4B, 0x1C, 0xEB, 0xCD, 0xD3, 0xA4, 0xCF, 0x3A, 0x3A, 0x0E,
    0x5A, 0xAC, 0x31, 0x26, 0xE0, 0x3A, 0xD2, 0x33, 0xD4, 0x07, 0x6C, 0xD3, 0xE7, 0x35, 0xA6, 0xB3,
    0x74, 0x40, 0xE6, 0x75, 0xBB, 0xC9, 0x5D, 0x6A, 0x3A, 0x24, 0xE5, 0x24, 0x3F, 0x57, 0x26, 0xF0,
    0xA0, 0xA4, 0x7E, 0xB6, 0x6A, 0x7D, 0xCF, 0x7B, 0xDD, 0x20, 0xB7, 0xD8, 0x6F, 0x8A, 0x33, 0x62,
    0x63, 0x4A, 0x0B, 0x95, 0xB3, 0x47, 0xD2, 0x16, 0xF2, 0xCF, 0xD6, 0x6D, 0xBE, 0xEC, 0x95, 0xBF,
    0x2F, 0x55, 0x41, 0x25, 0x30, 0x89, 0x5A, 0x59, 0x04, 0x7B, 0xB4, 0xD6, 0xBD, 0x58, 0x24, 0xD8,
    0xA2, 0xEC, 0xB3, 0x55, 0x7C, 0xB1, 0xDA, 0xB4, 0xDB, 0x82, 0x6A, 0x05, 0xE0, 0xA0, 0xB9, 0x59,
    0xE9, 0xEC, 0xA9, 0x92, 0xFA, 0x1A, 0x63, 0x67, 0xB1, 0x97, 0x04, 0xCD, 0xD3, 0x18, 0x7B, 0x72,
    0x6B, 0x8D, 0xCA, 0xD0, 0x91, 0x17, 0x07, 0x8C, 0x37, 0xCF, 0x1E, 0x50, 0xEA, 0x8A, 0x11, 0xE6,
    0x0E, 0x99, 0x42, 0x68, 0x90, 0xE4, 0xBA, 0xC9, 0xEE, 0x80, 0x76, 0xBD, 0x4C, 0x6D, 0x0A, 0x1D,
    0x67, 0x99, 0x1A, 0x24, 0x84, 0xB3, 0xC4, 0x4D, 0x03, 0xC9, 0xEE, 0x2A, 0x57, 0xD4, 0x19, 0x0A,
    0x8D, 0x4D, 0x45, 0x19, 0x45, 0x05, 0x07, 0xCF, 0xC9, 0xD2, 0xBE, 0xED, 0x1E, 0xFD, 0x53, 0x02,
    0x09, 0x3D, 0x6D, 0x8C, 0x90, 0x16, 0x53, 0x93, 0x5A, 0xEF, 0xC9, 0x68, 0xC3, 0xDD, 0xA9, 0x18,
    0x20, 0x32, 0xA6, 0x90, 0xC8, 0xFF, 0x5F, 0x24, 0xC1, 0xD5, 0x2B, 0xEC, 0x9D, 0x22, 0x93, 0x6C,
    0x10, 0xCA, 0x66, 0x28, 0xF7, 0xE8, 0x36, 0xF9, 0x2A, 0xD2, 0x1C, 0xB5, 0x41, 0x46, 0x92, 0x91,
    0xAC, 0x1C, 0xA9, 0xA2, 0x6A, 0x2F, 0xB3, 0x89, 0xB2, 0xEC, 0x7E, 0xB7, 0xC9, 0x02, 0x9D, 0x00,
    0xC6, 0x69, 0xAC, 0x43, 0xD0, 0xEE, 0x8C, 0xFA, 0x82, 0x23, 0xC0, 0x4B, 0x94, 0xCB, 0x07, 0x74,
    0xFE, 0x9F, 0x24, 0xAE, 0x13, 0x75, 0x40, 0xEF, 0x6A, 0x16, 0x29, 0xCF, 0x33, 0x85, 0x92, 0x63,
    0x8B, 0xF4, 0x36, 0xAA, 0xAD, 0xD2, 0x5A, 0x68, 0xDD, 0xA3, 0xC5, 0xC4, 0x26, 0x0F, 0xB8, 0x8A,
    0x83, 0x07, 0x2B, 0x12, 0x8F, 0x57, 0x4E, 0xF0, 0xCC, 0x6C, 0xB7, 0x5F, 0xA4, 0x30, 0xA6, 0xF0,
    0x9C, 0x38, 0xC4, 0x37, 0x85, 0x01, 0x0A, 0xA3, 0x43, 0x0F, 0x75, 0xB7, 0xCA, 0x55, 0xFE, 0x04,
    0xF8, 0x4A, 0x2D, 0x24, 0x58, 0x34, 0x4B, 0x5B, 0xA2, 0x32, 0x95, 0xE5, 0x83, 0xE5, 0x4A, 0x82,
    0xFC, 0x43, 0x0B, 0x65, 0x4F, 0x00, 0x78, 0x04, 0x98, 0x77, 0x08, 0xE2, 0x56, 0x6D, 0x28, 0xF2,
    0xBC, 0xC2, 0xE9, 0xBA, 0x6D, 0xBC, 0x50, 0x52, 0xA8, 0xFD, 0x51, 0xF5, 0x01, 0xE9, 0xAE, 0xAF,
    0x51, 0x8D, 0x00, 0x9C, 0x2D, 0x9E, 0xA2, 0xB8, 0xDF, 0x6A, 0xFE, 0x36, 0x25, 0x41, 0xFE, 0xA1,
    0x85, 0xC0, 0x10, 0xE0, 0x38, 0x0F, 0x11, 0x4D, 0xDD, 0x98, 0x60, 0x20, 0x2E, 0x79, 0x81, 0xD7,
    0x9E, 0x60, 0x1D, 0xEB, 0xBD, 0x2B, 0x31, 0x39, 0x40, 0x78, 0x28, 0x11, 0x80, 0x09, 0x41, 0xDB,
    0xB4, 0xB1, 0x55, 0x74, 0x9C, 0xD4, 0x2A, 0xE5, 0xB4, 0xA7, 0x5C, 0x8A, 0x3A, 0x22, 0x47, 0x00,
    0x79, 0xA9, 0x70, 0xA8, 0x00, 0xE8, 0x42, 0x93, 0x2C, 0xB5, 0xEB, 0xFD, 0x23, 0xBB, 0x48, 0x9F,
    0xCB, 0x87, 0x4A, 0x00, 0xA9, 0x07, 0xD1, 0x3E, 0x74, 0x9C, 0x1E, 0x99, 0x6D, 0x34, 0x94, 0xE6,
    0xCC, 0x73, 0x9C, 0x81, 0xB2, 0xDB, 0xF0, 0xBF, 0x0B, 0x34, 0x45, 0x22, 0xC5, 0x22, 0x4B, 0x25,
    0xEC, 0xDE, 0x7A, 0xE7, 0x73, 0xB5, 0xD6, 0xDE, 0xA3, 0x2A, 0x05, 0x10, 0xA8, 0x98, 0x71, 0xB1,
    0x7A, 0x07, 0x8B, 0xBD, 0x5C, 0x21, 0xEF, 0x3A, 0x31, 0x23, 0xEF, 0x6F, 0x2A, 0xD8, 0x19, 0x0A,
    0x81, 0x2F, 0xC8, 0xE7, 0x8F, 0x57, 0x63, 0x64, 0x6D, 0x81, 0xFC, 0xFF, 0x90, 0x08, 0x00, 0xF9,
    0xEE, 0x25, 0x19, 0x76, 0x9E, 0xB7, 0x01, 0x54, 0xDF, 0xC3, 0x2B, 0x58, 0x36, 0x15, 0x70, 0x57,
    0xA9, 0x71, 0xAF, 0xF7, 0xF4, 0x64, 0xF7, 0xA5, 0x96, 0xA2, 0x68, 0xE0, 0x15, 0x46, 0xD3, 0x02,
    0x25, 0xF5, 0x56, 0x13, 0x3E, 0xBB, 0x3C, 0x62, 0x4F, 0x11, 0x7F, 0xED, 0xD5, 0x1E, 0xA0, 0xEB,
    0x96, 0x7E, 0xCD, 0xD9, 0x60, 0x51, 0x24, 0x24, 0x5E, 0x71, 0xA4, 0xAB, 0x79, 0x52, 0x65, 0x6C,
    0xA1, 0xEC, 0xB8, 0x24, 0x72, 0xDB, 0xCE, 0x6B, 0x8F, 0xD9, 0x77, 0xD7, 0xEE, 0x8A, 0x7B, 0x62,
    0xF3, 0xB5, 0x0A, 0xA0, 0xD2, 0xF6, 0x56, 0x28, 0x9B, 0x9D, 0xAF, 0xC6, 0xC4, 0x3A, 0xA5, 0xD3,
    0xBB, 0x2B, 0x10, 0x40, 0x8F, 0x5F, 0xD1, 0xEB, 0x38, 0x97, 0xE3, 0x87, 0xE5, 0xAA, 0x10, 0x37,
    0x15, 0xE0, 0x8E, 0x43, 0x7E, 0xFD, 0x17, 0x17, 0xDF, 0xF6, 0xAC, 0x94, 0x11, 0x25, 0x69, 0x00,
    0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60, 0x82,
};

static constexpr int LOGO_PX = 64;
static Bitmap* g_logo = nullptr;
static bool g_logoTried = false;

// Decode the PNG from memory, then copy it into an owned PARGB bitmap so the
// source stream can be released right away.
static Bitmap* LoadLogoBitmap() {
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, sizeof(kClaudeLogoPng));
    if (!mem) return nullptr;

    void* dst = GlobalLock(mem);
    if (!dst) {
        GlobalFree(mem);
        return nullptr;
    }
    memcpy(dst, kClaudeLogoPng, sizeof(kClaudeLogoPng));
    GlobalUnlock(mem);

    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(mem, TRUE, &stream)) || !stream) {
        GlobalFree(mem);
        return nullptr;
    }

    Bitmap* out = nullptr;
    {
        Bitmap src(stream);
        if (src.GetLastStatus() == Ok && src.GetWidth() > 0 && src.GetHeight() > 0) {
            out = new Bitmap(LOGO_PX, LOGO_PX, PixelFormat32bppPARGB);
            if (out->GetLastStatus() == Ok) {
                Graphics g(out);
                g.Clear(Color(0, 0, 0, 0)); // make sure the background is fully transparent
                g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
                g.SetPixelOffsetMode(PixelOffsetModeHalf);
                g.DrawImage(&src, RectF(0, 0, (REAL)LOGO_PX, (REAL)LOGO_PX),
                    0, 0, (REAL)src.GetWidth(), (REAL)src.GetHeight(), UnitPixel);
            } else {
                delete out;
                out = nullptr;
            }
        }
    }

    stream->Release(); // also releases the HGLOBAL (fDeleteOnRelease = TRUE)
    return out;
}

static Bitmap* GetLogo() {
    if (!g_logo && !g_logoTried) {
        g_logoTried = true;
        g_logo = LoadLogoBitmap();
        if (!g_logo) Wh_Log(L"logo failed to load");
    }
    return g_logo;
}

// Must be called BEFORE GdiplusShutdown.
static void FreeLogo() {
    delete g_logo;
    g_logo = nullptr;
    g_logoTried = false;
}

// Draws the logo centered at (cx, cy) with size `size` DIPs.
// angleDeg: rotation (degrees), scale: size multiplier. Follows g_alphaScale for fades.
static void DrawLogo(Graphics& g, float cx, float cy, float size, float angleDeg, float scale) {
    float s = size * scale;
    if (s <= 0.5f) return;

    Bitmap* logo = GetLogo();
    if (!logo) {
        // Fallback if decoding failed: accent dot
        FillRound(g, RectF(cx - s * 0.22f, cy - s * 0.22f, s * 0.44f, s * 0.44f),
            s * 0.44f, kClaudeOrange);
        return;
    }

    float a = Clamp01(g_alphaScale);
    ColorMatrix matrix = {{
        { 1, 0, 0, 0, 0 },
        { 0, 1, 0, 0, 0 },
        { 0, 0, 1, 0, 0 },
        { 0, 0, 0, a, 0 },
        { 0, 0, 0, 0, 1 },
    }};
    ImageAttributes attributes;
    attributes.SetColorMatrix(&matrix);

    GraphicsState state = g.Save();
    g.TranslateTransform(cx, cy);
    if (angleDeg != 0.0f) g.RotateTransform(angleDeg);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    g.DrawImage(logo, RectF(-s / 2, -s / 2, s, s), 0, 0,
        (REAL)LOGO_PX, (REAL)LOGO_PX, UnitPixel, &attributes);
    g.Restore(state);
}


// ------------------------------------------------------------
// Minimal JSON helpers
// ------------------------------------------------------------

static const char* SkipSpaces(const char* p) {
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
        p++;
    }
    return p;
}

static bool FindJsonObject(
    const char* json, const char* key,
    const char** objectStart, const char** objectEnd
) {
    char keyPattern[64];
    sprintf_s(keyPattern, sizeof(keyPattern), "\"%s\"", key);

    const char* search = json;

    while ((search = strstr(search, keyPattern)) != nullptr) {
        const char* position = search + strlen(keyPattern);
        search = position;

        position = SkipSpaces(position);
        if (*position != ':') {
            continue;
        }

        position = SkipSpaces(position + 1);
        if (*position != '{') {
            continue;
        }

        const char* start = position;
        int depth = 0;
        bool inString = false;
        bool escaped = false;

        for (; *position; position++) {
            char c = *position;

            if (inString) {
                if (escaped) escaped = false;
                else if (c == '\\') escaped = true;
                else if (c == '"') inString = false;
                continue;
            }

            if (c == '"') {
                inString = true;
            } else if (c == '{') {
                depth++;
            } else if (c == '}') {
                depth--;
                if (depth == 0) {
                    *objectStart = start;
                    *objectEnd = position;
                    return true;
                }
            }
        }

        return false;
    }

    return false;
}

static const char* FindJsonValue(const char* start, const char* end, const char* key) {
    char keyPattern[64];
    sprintf_s(keyPattern, sizeof(keyPattern), "\"%s\"", key);

    const char* position = strstr(start, keyPattern);
    if (!position || position >= end) {
        return nullptr;
    }

    position += strlen(keyPattern);
    position = SkipSpaces(position);

    if (*position != ':' || position >= end) {
        return nullptr;
    }

    position = SkipSpaces(position + 1);
    if (position >= end) {
        return nullptr;
    }

    return position;
}

// Reads a simple string value (no unicode escapes). false if missing/empty.
static bool JsonGetString(
    const char* start, const char* end, const char* key, char* out, size_t count
) {
    out[0] = '\0';
    const char* position = FindJsonValue(start, end, key);
    if (!position || *position != '"') return false;

    position++;
    size_t n = 0;
    while (position < end && *position && *position != '"') {
        if (*position == '\\') {
            position++;
            if (!*position) break;
        }
        if (n + 1 < count) out[n++] = *position;
        position++;
    }
    out[n] = '\0';
    return n > 0 && *position == '"';
}

static bool JsonGetNumber(const char* start, const char* end, const char* key, double* output) {
    const char* position = FindJsonValue(start, end, key);

    if (!position || *position == 'n' || *position == '\0') {
        return false;
    }

    char* numberEnd = nullptr;
    double value = strtod(position, &numberEnd);

    if (numberEnd == position || numberEnd > end) {
        return false;
    }

    *output = value;
    return true;
}

static bool ReadUsageFromSnapshot(
    const char* json, AccountUsage* output, const char** reason
) {
    const char* sessionStart = nullptr;
    const char* sessionEnd = nullptr;
    const char* weeklyStart = nullptr;
    const char* weeklyEnd = nullptr;

    if (!FindJsonObject(json, "session", &sessionStart, &sessionEnd)) {
        *reason = "missing session object";
        return false;
    }
    if (!FindJsonObject(json, "weekly", &weeklyStart, &weeklyEnd)) {
        *reason = "missing weekly object";
        return false;
    }

    double sessionPercentage = 0, weeklyPercentage = 0;
    double sessionReset = 0, weeklyReset = 0;

    if (!JsonGetNumber(sessionStart, sessionEnd, "percentage", &sessionPercentage)) {
        *reason = "session.percentage is not a number";
        return false;
    }
    if (!JsonGetNumber(weeklyStart, weeklyEnd, "percentage", &weeklyPercentage)) {
        *reason = "weekly.percentage is not a number";
        return false;
    }

    JsonGetNumber(sessionStart, sessionEnd, "resetTime", &sessionReset);
    JsonGetNumber(weeklyStart, weeklyEnd, "resetTime", &weeklyReset);

    if (sessionPercentage < 0 || sessionPercentage > 100 ||
        weeklyPercentage < 0 || weeklyPercentage > 100) {
        *reason = "percentage out of range 0-100";
        return false;
    }

    output->session = (int)(sessionPercentage + 0.5);
    output->weekly = (int)(weeklyPercentage + 0.5);
    output->sessionResetTime = (long long)sessionReset;
    output->weeklyResetTime = (long long)weeklyReset;
    output->hasData = true;
    return true;
}

// Large enough for one account snapshot; the bridge writes a few KB per file.
static char g_fileBuffer[128 * 1024];
// Consecutive refresh attempts made after a read/parse failure. Reset whenever a
// new file notification arrives, so a later write always gets fresh retries.
static int g_retryCount = 0;

static bool GetDataDirectory(wchar_t* out, size_t count) {
    WCHAR localAppData[MAX_PATH] = {};
    DWORD length = GetEnvironmentVariableW(
        L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData));
    if (!length || length >= ARRAYSIZE(localAppData)) return false;
    return SUCCEEDED(StringCchPrintfW(out, count,
        L"%s\\Claude Usage Monitor", localAppData));
}

// Watches the data directory instead of polling it. The bridge usually writes
// account-N.json files in quick succession, so notifications are coalesced by a
// short debounce timer before the UI thread reads the files. Returns nullptr if
// the directory does not exist yet; the database timer retries.
static HANDLE CreateDataDirectoryWatcher() {
    wchar_t dataDir[MAX_PATH] = {};
    if (!GetDataDirectory(dataDir, ARRAYSIZE(dataDir))) return nullptr;
    HANDLE change = FindFirstChangeNotificationW(
        dataDir, FALSE,
        FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE |
            FILE_NOTIFY_CHANGE_SIZE);
    if (change == INVALID_HANDLE_VALUE) return nullptr;
    return change;
}

// Reads %LOCALAPPDATA%\\Claude Usage Monitor\\account-N.json (written by the bridge).
static bool RefreshUsageFromDatabase() {
    WCHAR dataDir[MAX_PATH] = {};
    if (!GetDataDirectory(dataDir, ARRAYSIZE(dataDir))) {
        SetStatus(L"LOCALAPPDATA was not found");
        return false;
    }

    bool changed = false;
    bool needRetry = false;
    int found = 0;
    int parsed = 0;
    wchar_t lastError[96] = L"";

    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        WCHAR path[MAX_PATH] = {};
        StringCchPrintfW(path, ARRAYSIZE(path),
            L"%s\\account-%d.json", dataDir, i + 1);

        HANDLE file = CreateFileW(
            path, GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

        if (file == INVALID_HANDLE_VALUE) {
            // Missing file: drop the account after 3 consecutive failures (tolerates
            // the bridge rewriting the file).
            if (g_accounts[i].present && ++g_missCount[i] >= 3) {
                g_accounts[i] = {};
                g_dispSession[i] = 0.0f;
                g_missCount[i] = 0;
                changed = true;
            }
            continue;
        }

        g_missCount[i] = 0;
        found++;

        DWORD size = GetFileSize(file, nullptr);
        DWORD bytesRead = 0;
        bool ok = size > 0 && size < sizeof(g_fileBuffer) &&
            ReadFile(file, g_fileBuffer, size, &bytesRead, nullptr) &&
            bytesRead == size;
        CloseHandle(file);

        if (!ok) {
            // The bridge may still be writing this file; retry shortly instead of
            // showing an empty row or waiting for the next notification.
            needRetry = true;
            StringCchPrintfW(lastError, ARRAYSIZE(lastError),
                L"account-%d.json could not be read", i + 1);
            continue;
        }

        g_fileBuffer[bytesRead] = '\0';

        AccountUsage newUsage = {};
        const char* reason = "";

        if (!ReadUsageFromSnapshot(g_fileBuffer, &newUsage, &reason)) {
            // Could be a partially written snapshot (or a corrupt file). Retry a
            // few times; an account only becomes visible once it parses.
            needRetry = true;
            StringCchPrintfW(lastError, ARRAYSIZE(lastError),
                L"account-%d: %S", i + 1, reason);
            continue;
        }

        double lastUpdated = 0;
        if (JsonGetNumber(g_fileBuffer, g_fileBuffer + bytesRead,
                "lastUpdated", &lastUpdated)) {
            newUsage.updatedAt = (long long)lastUpdated;
        }

        JsonGetString(g_fileBuffer, g_fileBuffer + bytesRead, "chromeEmail",
            newUsage.email, sizeof(newUsage.email));

        parsed++;

        const AccountUsage& old = g_accounts[i];
        if (!old.present ||
            !old.hasData ||
            old.session != newUsage.session ||
            old.weekly != newUsage.weekly ||
            old.updatedAt != newUsage.updatedAt) {
            changed = true;
        }

        newUsage.present = true;
        g_accounts[i] = newUsage;
    }

    // Rebuild the list of accounts that have a file
    g_visibleCount = 0;
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (g_accounts[i].present) g_order[g_visibleCount++] = i;
    }
    ClampScroll();

    if (found == 0) {
        SetStatus(L"No account-N.json files found");
    } else if (parsed == 0) {
        SetStatus(L"%d file(s), parsing failed - %s", found, lastError);
    } else if (lastError[0]) {
        SetStatus(L"OK %d/%d accounts - %s", parsed, found, lastError);
    } else {
        SetStatus(L"OK: %d account(s) loaded", parsed);
    }

    // Retry shortly if a snapshot was unreadable or incomplete (the bridge may
    // still be writing it). The counter is reset on the next file notification,
    // and capped so a permanently corrupt file cannot cause a busy retry loop.
    HWND indicator = g_indicatorWindow;
    if (!needRetry) {
        g_retryCount = 0;
        if (indicator) KillTimer(indicator, RETRY_TIMER);
    } else if (g_retryCount < MAX_RETRIES) {
        g_retryCount++;
        if (indicator) SetTimer(indicator, RETRY_TIMER, RETRY_DELAY_MS, nullptr);
    } else if (indicator) {
        KillTimer(indicator, RETRY_TIMER);
    }

    if (changed) {
        // New values are animated by the animation timer (bars and numbers move smoothly).
        StartAnim();
    }

    return changed;
}

// ------------------------------------------------------------
// Reset time
// ------------------------------------------------------------

// Current time in milliseconds since 1970 (same unit as resetTime from the extension).
static long long NowMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);

    ULARGE_INTEGER value;
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;

    return (long long)((value.QuadPart - 116444736000000000ULL) / 10000ULL);
}

// Effective percentage: once the reset time has passed, usage is treated as 0%.
static bool IsResetPassed(long long resetMs) {
    return resetMs > 0 && resetMs <= NowMs();
}

static int EffectiveSession(const AccountUsage& a) {
    return IsResetPassed(a.sessionResetTime) ? 0 : a.session;
}

static int EffectiveWeekly(const AccountUsage& a) {
    return IsResetPassed(a.weeklyResetTime) ? 0 : a.weekly;
}

// Example output: "2d 3h" (days, hours), "1h 12m" (hours, minutes), "35m", "<1m".
static void FormatRemaining(long long resetMs, wchar_t* out, size_t count) {
    if (resetMs <= 0) {
        StringCchCopyW(out, count, L"--");
        return;
    }

    long long diffMs = resetMs - NowMs();

    if (diffMs <= 0) {
        // Reset already passed: clear the text (usage is shown as 0%)
        out[0] = L'\0';
        return;
    }

    long long seconds = diffMs / 1000;
    int days = (int)(seconds / 86400);
    int hours = (int)((seconds % 86400) / 3600);
    int minutes = (int)((seconds % 3600) / 60);

    if (days > 0) {
        StringCchPrintfW(out, count, L"%dd %dh", days, hours);
    } else if (hours > 0) {
        StringCchPrintfW(out, count, L"%dh %dm", hours, minutes);
    } else if (minutes > 0) {
        StringCchPrintfW(out, count, L"%dm", minutes);
    } else {
        StringCchCopyW(out, count, L"<1m");
    }
}

// ------------------------------------------------------------
// Open claude.ai in the matching Chrome profile
// ------------------------------------------------------------

// Looks in "profile.info_cache" (Local State) for the profile folder whose
// user_name (the Google account signed in to Chrome) matches `email`.
static bool FindProfileForEmail(
    const char* json, const char* email, char* outDir, size_t outCount
) {
    const char* os = nullptr;
    const char* oe = nullptr;
    if (!FindJsonObject(json, "info_cache", &os, &oe)) return false;

    const char* p = os + 1;
    while (p < oe) {
        if (*p != '"') { p++; continue; }

        // Key name = profile folder name ("Default", "Profile 1", ...)
        const char* ks = p + 1;
        const char* ke = ks;
        while (ke < oe && *ke != '"') {
            if (*ke == '\\') ke++;
            ke++;
        }
        if (ke >= oe) return false;

        p = SkipSpaces(ke + 1);
        if (*p != ':') continue;
        p = SkipSpaces(p + 1);
        if (*p != '{') continue;

        // Find the end of the profile object
        const char* q = p;
        int depth = 0;
        bool inString = false;
        bool escaped = false;
        for (; q < oe; q++) {
            char c = *q;
            if (inString) {
                if (escaped) escaped = false;
                else if (c == '\\') escaped = true;
                else if (c == '"') inString = false;
                continue;
            }
            if (c == '"') inString = true;
            else if (c == '{') depth++;
            else if (c == '}' && --depth == 0) break;
        }
        if (q >= oe) return false;

        char userName[128];
        if (JsonGetString(p, q, "user_name", userName, sizeof(userName)) &&
            _stricmp(userName, email) == 0) {
            size_t len = (size_t)(ke - ks);
            if (len == 0 || len + 1 > outCount) return false;
            memcpy(outDir, ks, len);
            outDir[len] = '\0';
            return true;
        }

        p = q + 1;
    }
    return false;
}

static bool LookupChromeProfile(const char* email, wchar_t* out, size_t count) {
    WCHAR base[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", base, ARRAYSIZE(base));
    if (!n || n >= ARRAYSIZE(base)) return false;

    WCHAR path[MAX_PATH] = {};
    StringCchPrintfW(path, ARRAYSIZE(path),
        L"%s\\Google\\Chrome\\User Data\\Local State", base);

    HANDLE file = CreateFileW(path, GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;

    DWORD size = GetFileSize(file, nullptr);
    if (size == 0 || size == INVALID_FILE_SIZE || size > 8u * 1024u * 1024u) {
        CloseHandle(file);
        return false;
    }

    char* buffer = (char*)malloc((size_t)size + 1);
    if (!buffer) {
        CloseHandle(file);
        return false;
    }

    DWORD bytesRead = 0;
    bool ok = ReadFile(file, buffer, size, &bytesRead, nullptr) && bytesRead > 0;
    CloseHandle(file);

    bool found = false;
    if (ok) {
        buffer[bytesRead] = '\0';
        char dir[64];
        if (FindProfileForEmail(buffer, email, dir, sizeof(dir))) {
            found = MultiByteToWideChar(CP_UTF8, 0, dir, -1, out, (int)count) > 0;
        }
    }

    free(buffer);
    return found;
}

// Percent-encode a UTF-16 string (via UTF-8) so it is safe as a URL query value.
// false if the input is too long / cannot be converted.
static bool UrlEncodeWide(
    const wchar_t* input,
    wchar_t* output,
    size_t outputCount
) {
    if (!input || !output || outputCount == 0) {
        return false;
    }

    char utf8[2048] = {};

    int byteCount = WideCharToMultiByte(
        CP_UTF8, 0, input, -1,
        utf8, ARRAYSIZE(utf8), nullptr, nullptr
    );

    if (byteCount <= 0) {
        return false;
    }

    const wchar_t hex[] = L"0123456789ABCDEF";
    size_t pos = 0;

    for (int i = 0; i < byteCount - 1; i++) {
        unsigned char c = (unsigned char)utf8[i];

        bool safe =
            (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~';

        size_t needed = safe ? 1 : 3;

        if (pos + needed >= outputCount) {
            return false;
        }

        if (safe) {
            output[pos++] = (wchar_t)c;
        } else {
            output[pos++] = L'%';
            output[pos++] = hex[c >> 4];
            output[pos++] = hex[c & 0x0F];
        }
    }

    output[pos] = L'\0';
    return true;
}

// Opens claude.ai/new in the Chrome profile that matches the account's chromeEmail.
// If the email/profile is not found, it opens in the last active Chrome profile.
// ping = true: the URL carries the Ping message (PING_MESSAGE setting, default "hi")
// and the cum_ping=1 marker so the Chrome extension configures model/effort. The
// message is never sent automatically.
static void OpenClaudeForAccount(int slot, bool ping = false) {
    if (slot < 0 || slot >= MAX_ACCOUNTS) return;

    wchar_t profile[64] = L"";
    bool matched = false;
    if (g_accounts[slot].email[0]) {
        matched = LookupChromeProfile(g_accounts[slot].email, profile, ARRAYSIZE(profile));
    }

    wchar_t url[7000] = L"https://claude.ai/new";

    if (ping) {
        wchar_t message[512] = L"hi";

        auto configured = WindhawkUtils::StringSetting::make(L"PING_MESSAGE");
        if (*configured.get()) {
            StringCchCopyW(message, ARRAYSIZE(message), configured.get());
        }

        wchar_t encoded[6144] = {};

        if (!UrlEncodeWide(message, encoded, ARRAYSIZE(encoded))) {
            UrlEncodeWide(L"hi", encoded, ARRAYSIZE(encoded));
        }

        StringCchPrintfW(url, ARRAYSIZE(url),
            L"https://claude.ai/new?q=%s&cum_ping=1",
            encoded);
    }

    wchar_t params[7200] = {};

    if (matched) {
        StringCchPrintfW(params, ARRAYSIZE(params),
            L"--profile-directory=\"%s\" \"%s\"", profile, url);
    } else {
        StringCchPrintfW(params, ARRAYSIZE(params), L"\"%s\"", url);
    }

    Wh_Log(L"open claude: account=%d matched=%d ping=%d profile=[%s]",
        slot + 1, matched ? 1 : 0, ping ? 1 : 0, profile);

    HINSTANCE result = ShellExecuteW(nullptr, L"open", L"chrome.exe", params,
        nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)result <= 32) {
        // Chrome not found: use the default browser
        ShellExecuteW(nullptr, L"open", url, nullptr,
            nullptr, SW_SHOWNORMAL);
    }
}

// ------------------------------------------------------------
// Popup window
// ------------------------------------------------------------

static bool IsCloseHit(int x, int y) {
    return x >= POPUP_WIDTH - 48 && x <= POPUP_WIDTH - 8 && y >= 6 && y <= 46;
}

// ---- Mouse wheel hook ----
// WM_MOUSEWHEEL is only delivered to the window with keyboard focus. The popup
// lives in the taskbar's z-order band, so SetForegroundWindow often does not give
// it focus and wheel events never reach PopupWndProc. This low-level hook catches
// the wheel while the popup is open, regardless of focus.
static HHOOK g_mouseHook = nullptr;
static HANDLE g_hookThread = nullptr;
static DWORD g_hookThreadId = 0;

static constexpr UINT WM_POPUP_WHEEL = WM_APP + 1;

// Single entry point for all wheel sources (mouse and touchpad). Small deltas
// from a precision touchpad stay smooth because they count as a wheel fraction.
static void ApplyWheel(int delta) {
    if (g_popupClosing || MaxScroll() <= 0.0f) return;
    g_scrollTarget -= ((float)delta / (float)WHEEL_DELTA) * SCROLL_WHEEL_STEP;
    ClampScroll();
    g_scrollShow = 1.0f;
    StartAnim();
}

static LRESULT CALLBACK PopupMouseHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == WM_MOUSEWHEEL) {
        HWND popup = g_popupWindow;
        if (popup && IsWindow(popup) && !g_popupClosing) {
            const MSLLHOOKSTRUCT* ms = (const MSLLHOOKSTRUCT*)lParam;
            POINT pt = {};
            GetCursorPos(&pt);
            RECT rc = {};
            GetWindowRect(popup, &rc);
            if (PtInRect(&rc, pt)) {
                PostMessageW(popup, WM_POPUP_WHEEL,
                    (WPARAM)(int)(short)HIWORD(ms->mouseData), 0);
                return 1;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, code, wParam, lParam);
}

static DWORD WINAPI HookThreadProc(void* param) {
    HANDLE ready = (HANDLE)param;

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // create the message queue

    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, PopupMouseHook, g_modModule, 0);
    g_mouseHook = hook;
    Wh_Log(L"hook thread: module=%p hook=%p err=%lu",
        (void*)g_modModule, (void*)hook, hook ? 0 : GetLastError());
    SetEvent(ready);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (hook) UnhookWindowsHookEx(hook);
    g_mouseHook = nullptr;
    return 0;
}

static void InstallPopupMouseHook() {
    if (g_hookThread) return;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return;
    g_hookThreadId = 0;
    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, ready, 0, &g_hookThreadId);
    // Wait for the thread to create its message queue: RemovePopupMouseHook relies
    // on PostThreadMessageW(WM_QUIT) landing in an existing queue.
    if (g_hookThread) WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
}

static void RemovePopupMouseHook() {
    if (!g_hookThread) return;

    if (g_hookThreadId) {
        if (!PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0)) {
            Wh_Log(L"hook thread: PostThreadMessageW(WM_QUIT) failed (%lu)",
                GetLastError());
        }
    }

    // The hook thread never waits on the UI thread, so an infinite wait cannot
    // deadlock. Returning before the thread exits would let Windhawk unload the
    // DLL while the hook is still running.
    WaitForSingleObject(g_hookThread, INFINITE);
    CloseHandle(g_hookThread);
    g_hookThread = nullptr;
    g_hookThreadId = 0;
}

static void PaintPopupContent(Graphics& g, int w, int h) {
    float popupDiameter = (float)g_theme->popupDiameter;

    // Panel body (transparent tint from the theme)
    DrawGlassPanel(g, RectF(0, 0, (REAL)w, (REAL)h), popupDiameter,
        g_theme->panelFill, g_theme->sheen, g_theme->rim,
        g_theme->glow.GetA() > 0);

    float el = g_popupElapsed;

    // ---- Header ----
    float headerP = EaseOutCubic(el / 0.25f);

    // Claude logo: appears with an overshoot "pop" and a slight rotation
    {
        float t = (el - 0.05f) / 0.40f;
        g_alphaScale = Clamp01(t * 2.5f);
        DrawLogo(g, 30.0f, 24.0f, 22.0f,
            -50.0f * (1.0f - EaseOutCubic(t)), max(EaseOutBack(t), 0.0f));
        g_alphaScale = 1.0f;
    }

    g_alphaScale = headerP;
    DrawTxt(g, L"Claude Usage", 48, 10, 200, 28, kTextPrimary, 14, true, 0);

    // Close button: highlight circle on hover + X glyph
    {
        float cx = w - 26.0f, cy = 24.0f, s = 4.5f;
        float ch = EaseOutCubic(g_closeHoverT);

        if (ch > 0.01f) {
            FillRound(g, RectF(cx - 14, cy - 14, 28, 28), 10,
                WithA(g_theme->hoverFill, (int)(30 * ch)));
        }

        Color xColor = LerpColor(kTextSecondary, kTextPrimary, ch);
        float scale = 1.0f + 0.12f * ch;
        s *= scale;
        Pen pen(ScaleAlpha(xColor), 1.3f);
        pen.SetStartCap(LineCapRound);
        pen.SetEndCap(LineCapRound);
        g.DrawLine(&pen, cx - s, cy - s, cx + s, cy + s);
        g.DrawLine(&pen, cx - s, cy + s, cx + s, cy - s);
    }

    // Header separator line
    {
        Pen sep(WithA(g_theme->sep, (int)(30 * headerP)), 1.0f);
        g.DrawLine(&sep, 16.0f, 47.0f, (REAL)w - 16.0f, 47.0f);
    }
    g_alphaScale = 1.0f;

    if (g_visibleCount == 0) {
        g_alphaScale = EaseOutCubic((el - 0.10f) / 0.30f);
        DrawTxt(g, L"No account data yet", 16, ROW_TOP + 20, (REAL)w - 32, 24,
            kTextDim, 13, false, 1);
        g_alphaScale = 1.0f;
    }

    // Account rows are drawn inside the scroll area (clipped at the top & bottom)
    g.SetClip(RectF(0.0f, ROW_TOP - 6.0f, (REAL)w, VIEW_BOTTOM - ROW_TOP + 6.0f));

    for (int k = 0; k < g_visibleCount; k++) {
        int slot = g_order[k];
        float top = ROW_TOP + k * ROW_PITCH - g_scrollCur;
        const AccountUsage& a = g_accounts[slot];

        // Rows fully outside the visible area do not need to be drawn
        if (top + ROW_HEIGHT < ROW_TOP - 6.0f || top > VIEW_BOTTOM) continue;

        wchar_t accountName[24];
        StringCchPrintfW(accountName, ARRAYSIZE(accountName), L"Account %d", slot + 1);

        // Staggered entrance: each row fades in and moves up slightly (max. 3 rows of stagger)
        int stagger = k < 3 ? k : 3;
        float p = EaseOutCubic((el - 0.06f - stagger * ROW_STAGGER_DELAY) / 0.30f);
        float offsetY = (1.0f - p) * 10.0f;

        // Save/Restore instead of ResetTransform: resetting would also drop the
        // DPI scale that RenderLayered installed before calling this function.
        GraphicsState rowState = g.Save();
        g.TranslateTransform(0.0f, offsetY);
        g_alphaScale = p;

        // Row hover highlight (like list items in the Start menu)
        float rh = EaseOutCubic(g_rowHoverT[k]);
        if (rh > 0.01f) {
            FillRound(g, RectF(10.0f, top + 2.0f, (REAL)w - 20.0f, ROW_HEIGHT - 6.0f), 12,
                WithA(g_theme->hoverFill, (int)(16 * rh)));
        }

        // No card box: accounts are separated by thin lines, like a Start menu list
        if (k < g_visibleCount - 1) {
            Pen sep(WithA(g_theme->sep, (int)(26 * p)), 1.0f);
            g.DrawLine(&sep, 20.0f, top + 95.0f, (REAL)w - 20.0f, top + 95.0f);
        }

        float left = 22.0f;
        float inner = (REAL)w - 44.0f;

        // Account name + open-link icon. Clickable: opens claude.ai/new in the
        // matching Chrome profile. The Ping icon (prepared message) is next to it.
        {
            float lh = EaseOutCubic(g_linkHoverT[k]);
            Color linkColor = Lighten(kClaudeOrange, 0.25f);
            float nameW = MeasureTxtWidth(g, accountName, 14, true);
            g_linkHitW[k] = nameW + 26.0f;

            DrawTxt(g, accountName, left, top + 8, 160, 24,
                LerpColor(kTextPrimary, linkColor, lh), 14, true, 0);

            // Icon: open square at the top-right + diagonal arrow
            float s = 4.5f + 0.4f * lh;
            float ix = left + nameW + 10.0f;
            float iy = top + 20.0f;
            Pen iconPen(ScaleAlpha(LerpColor(kTextDim, linkColor, lh)), 1.2f);
            iconPen.SetStartCap(LineCapRound);
            iconPen.SetEndCap(LineCapRound);
            iconPen.SetLineJoin(LineJoinRound);

            PointF box[5] = {
                PointF(ix + 0.5f, iy - s), PointF(ix - s, iy - s), PointF(ix - s, iy + s),
                PointF(ix + s, iy + s), PointF(ix + s, iy - 0.5f),
            };
            g.DrawLines(&iconPen, box, 5);

            PointF head[3] = {
                PointF(ix + 1.0f, iy - s - 1.0f), PointF(ix + s + 1.0f, iy - s - 1.0f),
                PointF(ix + s + 1.0f, iy - 1.0f),
            };
            g.DrawLines(&iconPen, head, 3);
            g.DrawLine(&iconPen, ix - 1.0f, iy + 1.0f, ix + s + 1.0f, iy - s - 1.0f);

            // Ping button: circle with an exclamation mark.
            {
                float ph = EaseOutCubic(g_pingHoverT[k]);

                float pcx = left + nameW + 41.0f;
                float pcy = top + 20.0f;
                float radius = 6.5f;

                g_pingHitLeft[k] = left + nameW + 29.0f;

                Color pingBase = LerpColor(
                    kTextDim,
                    Lighten(kClaudeOrange, 0.25f),
                    ph
                );

                Color pingColor = ScaleAlpha(pingBase);

                if (ph > 0.01f) {
                    FillRound(
                        g,
                        RectF(pcx - 11.0f, pcy - 11.0f, 22.0f, 22.0f),
                        8.0f,
                        WithA(g_theme->hoverFill, (int)(35 * ph))
                    );
                }

                Pen circlePen(pingColor, 1.3f);
                g.DrawEllipse(
                    &circlePen,
                    pcx - radius,
                    pcy - radius,
                    radius * 2.0f,
                    radius * 2.0f
                );

                Pen markPen(pingColor, 1.5f);
                markPen.SetStartCap(LineCapRound);
                markPen.SetEndCap(LineCapRound);

                g.DrawLine(
                    &markPen,
                    pcx,
                    pcy - 3.2f,
                    pcx,
                    pcy + 0.8f
                );

                SolidBrush dotBrush(pingColor);
                g.FillEllipse(
                    &dotBrush,
                    pcx - 0.8f,
                    pcy + 2.0f,
                    1.6f,
                    1.6f
                );
            }
        }

        if (!a.hasData) {
            DrawTxt(g, L"--", left, top + 8, inner, 24, kTextDim, 20, true, 2);
            DrawBar(g, left, top + 50, inner, 4, 0, kTextDim);
            DrawTxt(g, L"Waiting for account data...", left, top + 58, inner, 20,
                kTextDim, 12, false, 0);

            g.Restore(rowState);
            g_alphaScale = 1.0f;
            continue;
        }

        float sessionVal = g_popupDispS[slot];
        float weeklyVal = g_popupDispW[slot];
        int sessionShown = (int)(sessionVal + 0.5f);
        int weeklyShown = (int)(weeklyVal + 0.5f);
        Color sessionColor = UsageColorF(sessionVal);
        Color weeklyColor = UsageColorF(weeklyVal);

        wchar_t sessionReset[32];
        wchar_t weeklyReset[32];
        FormatRemaining(a.sessionResetTime, sessionReset, ARRAYSIZE(sessionReset));
        FormatRemaining(a.weeklyResetTime, weeklyReset, ARRAYSIZE(weeklyReset));

        // Session percentage (large, colored, count-up)
        wchar_t big[16];
        StringCchPrintfW(big, ARRAYSIZE(big), L"%d%%", sessionShown);
        DrawTxt(g, big, left, top + 6, inner, 28, Lighten(sessionColor, 0.15f), 22, true, 2);

        // Session row
        wchar_t line[64];
        DrawTxt(g, L"Session", left, top + 34, 90, 16, kTextSecondary, 12, false, 0);
        if (sessionReset[0]) {
            StringCchPrintfW(line, ARRAYSIZE(line), L"Resets in %s", sessionReset);
            DrawTxt(g, line, left, top + 34, inner, 16, kTextDim, 12, false, 2);
        }
        DrawBar(g, left, top + 52, inner, 4, sessionVal, sessionColor);

        // Weekly row
        StringCchPrintfW(line, ARRAYSIZE(line), L"Weekly  %d%%", weeklyShown);
        DrawTxt(g, line, left, top + 62, 140, 16, kTextSecondary, 12, false, 0);
        if (weeklyReset[0]) {
            StringCchPrintfW(line, ARRAYSIZE(line), L"Resets in %s", weeklyReset);
            DrawTxt(g, line, left, top + 62, inner, 16, kTextDim, 12, false, 2);
        }
        DrawBar(g, left, top + 80, inner, 4, weeklyVal, weeklyColor);

        g.Restore(rowState);
        g_alphaScale = 1.0f;
    }

    g.ResetClip();

    // Tooltip for the open-link and Ping icons (drawn above all rows)
    if (g_tipWhich != 0 && g_tipT > 0.01f &&
        g_tipRow >= 0 && g_tipRow < g_visibleCount) {
        const wchar_t* tipText = (g_tipWhich == 2)
            ? L"Open Claude with the prepared Ping message"
            : L"Open Claude in the matching Chrome profile";

        float tp = EaseOutCubic(g_tipT);
        float rowTop = ROW_TOP + g_tipRow * ROW_PITCH - g_scrollCur;
        float anchorX = (g_tipWhich == 2) ? g_pingHitLeft[g_tipRow] : 22.0f;

        float textW = MeasureTxtWidth(g, tipText, 11, false);
        float boxW = textW + 18.0f;
        float boxH = 22.0f;

        float bx = anchorX;
        if (bx + boxW > (float)w - 10.0f) bx = (float)w - 10.0f - boxW;
        if (bx < 10.0f) bx = 10.0f;

        // Tooltip ABOVE the icon so the cursor does not cover it.
        float by = rowTop - boxH + (1.0f - tp) * 4.0f;

        if (by > 4.0f && by + boxH < (float)h - 6.0f) {
            int lum = ((int)kTextPrimary.GetR() + (int)kTextPrimary.GetG() +
                       (int)kTextPrimary.GetB()) / 3;
            // Light text (dark theme) -> dark background; dark text -> light background.
            Color tipBg = lum > 128 ? Color(246, 30, 30, 36)
                                    : Color(248, 250, 250, 252);

            g_alphaScale = tp;

            FillRound(g, RectF(bx, by, boxW, boxH), 8.0f, tipBg);

            GraphicsPath tipPath;
            BuildRoundPath(tipPath,
                RectF(bx + 0.5f, by + 0.5f, boxW - 1.0f, boxH - 1.0f), 8.0f);
            Pen tipPen(ScaleAlpha(WithA(g_theme->sep, 70)), 1.0f);
            g.DrawPath(&tipPen, &tipPath);

            DrawTxt(g, tipText, bx + 9.0f, by, boxW - 18.0f, boxH,
                kTextPrimary, 11, false, 0);

            g_alphaScale = 1.0f;
        }
    }

    // Thin scrollbar on the right (only when the list can scroll), fading when idle
    float maxScroll = MaxScroll();
    if (maxScroll > 0.0f && g_scrollShow > 0.01f) {
        float trackH = VIEW_HEIGHT - 8.0f;
        float thumbH = max(24.0f, trackH * VIEW_HEIGHT / ContentHeight());
        float thumbY = ROW_TOP + 4.0f + (trackH - thumbH) * (g_scrollCur / maxScroll);
        FillRound(g, RectF((REAL)w - 7.0f, thumbY, 3.0f, thumbH), 3.0f,
            WithA(g_theme->sep, (int)(90 * Clamp01(g_scrollShow))));
    }

    // Status at the bottom
    g_alphaScale = EaseOutCubic((el - 0.30f) / 0.30f);
    DrawTxt(g, g_status, 16, (REAL)h - 26, (REAL)w - 32, 18, kTextDim, 11, false, 1);
    g_alphaScale = 1.0f;
}

static void RenderPopup() {
    if (!g_popupWindow || !IsWindow(g_popupWindow)) return;

    // EaseOutCubic works in both directions: when closing it feels like an ease-in.
    float p = EaseOutCubic(g_popupT);

    POINT pt = {
        g_popupBaseX,
        g_popupBaseY + (int)((1.0f - p) * POPUP_SLIDE_DISTANCE * g_uiScale *
            g_popupSlideDir + 0.5f)
    };

    RenderLayered(g_popupWindow, g_popupSurface, POPUP_WIDTH, POPUP_HEIGHT,
        PaintPopupContent, &pt, (BYTE)(p * 255.0f + 0.5f));
}

// Closes the popup with a fade-out animation. The window is destroyed by the
// animation timer once the fade has finished.
static void RequestClosePopup() {
    if (!g_popupWindow || !IsWindow(g_popupWindow) || g_popupClosing) return;
    g_popupClosing = true;
    g_hoverRow = -1;
    g_hoverLink = -1;
    g_hoverPing = -1;
    g_hoverClose = false;
    StartAnim();
}

static LRESULT CALLBACK PopupWndProc(
    HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam
) {
    switch (message) {
    case WM_ERASEBKGND:
        return 1;

    case WM_ACTIVATE:
        if (LOWORD(wParam) == WA_INACTIVE) {
            RequestClosePopup();
        }
        return 0;

    case WM_CLOSE:
        RequestClosePopup();
        return 0;

    case WM_DESTROY:
        RemovePopupMouseHook();
        if (g_popupWindow == hwnd) {
            g_popupWindow = nullptr;
        }
        g_popupClosing = false;
        g_popupTracking = false;
        g_mouseIn = false;
        g_hoverRow = -1;
        g_hoverLink = -1;
        g_hoverPing = -1;
        g_hoverClose = false;
        g_popupClosedTick = GetTickCount64();
        if (g_indicatorWindow && !g_hiddenForFullscreen) {
            SetWindowPos(g_indicatorWindow, HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        return 0;

    case WM_MOUSEMOVE: {
        // Window messages carry physical pixels; the layout and hit tests use DIPs.
        int x = PxToDip(GET_X_LPARAM(lParam));
        int y = PxToDip(GET_Y_LPARAM(lParam));

        if (g_dragging && (wParam & MK_LBUTTON)) {
            int dy = y - g_dragStartY;
            if (abs(dy) > 4) g_dragMoved = true;
            if (g_dragMoved && MaxScroll() > 0.0f) {
                g_scrollTarget = g_dragStartScroll - (float)dy;
                ClampScroll();
                g_scrollShow = 1.0f;
                StartAnim();
            }
        }

        if (!g_popupTracking) {
            TRACKMOUSEEVENT track = { sizeof(track), TME_LEAVE, hwnd, 0 };
            if (TrackMouseEvent(&track)) g_popupTracking = true;
        }

        g_mouseX = x;
        g_mouseY = y;
        g_mouseIn = true;

        if (!g_popupClosing) {
            g_hoverRow = RowAtY(y);
            g_hoverLink = LinkAt(x, y);
            g_hoverPing = PingAt(x, y);
            g_hoverClose = IsCloseHit(x, y);
            StartAnim();
        }
        return 0;
    }

    case WM_SETCURSOR:
        if (LOWORD(lParam) == HTCLIENT &&
            (g_hoverLink >= 0 || g_hoverPing >= 0) &&
            !g_popupClosing) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
        break;

    case WM_POPUP_WHEEL:
        ApplyWheel((int)(short)wParam);
        return 0;

    case WM_VSCROLL: {
        float step = 0.0f;
        switch (LOWORD(wParam)) {
        case SB_LINEUP:   step = -SCROLL_KEY_STEP; break;
        case SB_LINEDOWN: step = SCROLL_KEY_STEP; break;
        case SB_PAGEUP:   step = -VIEW_HEIGHT * 0.9f; break;
        case SB_PAGEDOWN: step = VIEW_HEIGHT * 0.9f; break;
        }
        if (step != 0.0f && !g_popupClosing && MaxScroll() > 0.0f) {
            g_scrollTarget += step;
            ClampScroll();
            g_scrollShow = 1.0f;
            StartAnim();
        }
        return 0;
    }

    case 0x024E: // WM_POINTERWHEEL (wheel delivered through pointer messages)
        ApplyWheel((int)GET_WHEEL_DELTA_WPARAM(wParam));
        return 0;

    case WM_MOUSEWHEEL:
        ApplyWheel((int)GET_WHEEL_DELTA_WPARAM(wParam));
        return 0;

    case WM_MOUSELEAVE:
        g_mouseIn = false;
        g_popupTracking = false;
        g_hoverRow = -1;
        g_hoverLink = -1;
        g_hoverPing = -1;
        g_hoverClose = false;
        StartAnim();
        return 0;

    case WM_LBUTTONUP: {
        bool wasDrag = g_dragMoved;
        g_dragging = false;
        g_dragMoved = false;
        if (GetCapture() == hwnd) ReleaseCapture();
        if (wasDrag) return 0; // do not treat it as a link/close click
        int x = PxToDip(GET_X_LPARAM(lParam));
        int y = PxToDip(GET_Y_LPARAM(lParam));
        if (IsCloseHit(x, y)) {
            RequestClosePopup();
        } else if (!g_popupClosing) {
            int ping = PingAt(x, y);

            if (ping >= 0 && ping < g_visibleCount) {
                OpenClaudeForAccount(g_order[ping], true);
                RequestClosePopup();
            } else {
                int link = LinkAt(x, y);

                if (link >= 0 && link < g_visibleCount) {
                    OpenClaudeForAccount(g_order[link]);
                    RequestClosePopup();
                }
            }
        }
        return 0;
    }

    case WM_LBUTTONDOWN:
        g_dragging = true;
        g_dragMoved = false;
        g_dragStartY = PxToDip(GET_Y_LPARAM(lParam));
        g_dragStartScroll = g_scrollTarget;
        SetFocus(hwnd);
        SetCapture(hwnd);
        return 0;

    case WM_CAPTURECHANGED:
        g_dragging = false;
        return 0;

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            RequestClosePopup();
            return 0;
        }
        if (!g_popupClosing && MaxScroll() > 0.0f) {
            bool handled = true;
            switch (wParam) {
            case VK_DOWN:  g_scrollTarget += SCROLL_KEY_STEP; break;
            case VK_UP:    g_scrollTarget -= SCROLL_KEY_STEP; break;
            case VK_NEXT:  g_scrollTarget += VIEW_HEIGHT * 0.9f; break;
            case VK_PRIOR: g_scrollTarget -= VIEW_HEIGHT * 0.9f; break;
            case VK_HOME:  g_scrollTarget = 0.0f; break;
            case VK_END:   g_scrollTarget = MaxScroll(); break;
            default: handled = false; break;
            }
            if (handled) {
                ClampScroll();
                g_scrollShow = 1.0f;
                StartAnim();
                return 0;
            }
        }
        break;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static void ShowPopup() {
    if (g_popupWindow && IsWindow(g_popupWindow)) {
        // Closing? Reverse the animation (reopen from the current position).
        g_popupClosing = false;
        ShowWindow(g_popupWindow, SW_SHOWNORMAL);
        SetForegroundWindow(g_popupWindow);
        SetFocus(g_popupWindow);
        InstallPopupMouseHook();
        StartAnim();
        return;
    }

    RECT indicatorRect = {};
    GetWindowRect(g_indicatorWindow, &indicatorRect);

    int popupW = Dip(POPUP_WIDTH);
    int popupH = Dip(POPUP_HEIGHT);
    int gap = Dip(12); // 12 DIPs from the taskbar, like a Windows 11 flyout

    int x = indicatorRect.left;
    int y = indicatorRect.top - popupH - gap;
    g_popupSlideDir = 1; // popup above the indicator: slides up from below
    if (y < 0) {
        y = indicatorRect.bottom + gap;
        g_popupSlideDir = -1; // popup below the indicator: slides down from above
    }

    // Keep it on screen horizontally
    {
        HMONITOR mon = MonitorFromWindow(g_indicatorWindow, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            int margin = Dip(8);
            if (x + popupW > mi.rcMonitor.right - margin) {
                x = mi.rcMonitor.right - margin - popupW;
            }
            if (x < mi.rcMonitor.left + margin) x = mi.rcMonitor.left + margin;
        }
    }

    g_popupBaseX = x;
    g_popupBaseY = y;

    // Reset popup animation state: start at 0 so the bars fill in when it opens
    g_popupT = 0.0f;
    g_popupClosing = false;
    g_popupElapsed = 0.0f;
    g_closeHoverT = 0.0f;
    g_hoverRow = -1;
    g_hoverClose = false;
    g_popupTracking = false;
    g_mouseIn = false;
    g_hoverLink = -1;
    g_hoverPing = -1;
    g_tipWhich = 0;
    g_tipRow = -1;
    g_tipWait = 0.0f;
    g_tipT = 0.0f;
    g_scrollCur = 0.0f;
    g_scrollTarget = 0.0f;
    g_scrollShow = MaxScroll() > 0.0f ? 1.0f : 0.0f;
    g_dragging = false;
    g_dragMoved = false;
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        g_linkHoverT[i] = 0.0f;
        g_linkHitW[i] = 0.0f;
        g_pingHoverT[i] = 0.0f;
        g_pingHitLeft[i] = 0.0f;
        g_popupDispS[i] = 0.0f;
        g_popupDispW[i] = 0.0f;
        g_rowHoverT[i] = 0.0f;
    }

    g_popupWindow = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
        kPopupClass, L"Claude Usage Monitor", WS_POPUP,
        x, y, popupW, popupH,
        g_indicatorWindow, nullptr, g_modModule, nullptr
    );

    if (!g_popupWindow) {
        SetStatus(L"Failed to create popup (%lu)", GetLastError());
        return;
    }

    ApplyGlassShape(g_popupWindow, popupW, popupH);

    // The first frame is drawn with alpha 0 (invisible); the animation timer reveals it.
    RenderPopup();
    ShowWindow(g_popupWindow, SW_SHOWNORMAL);
    SyncBandWithTaskbar(g_popupWindow);
    SetForegroundWindow(g_popupWindow);
    SetFocus(g_popupWindow);
    InstallPopupMouseHook();
    StartAnim();
}


// ------------------------------------------------------------
// Fullscreen detection
// ------------------------------------------------------------

// Executable file name of the process that owns the window (empty on failure).
static void GetWindowProcessName(HWND hwnd, wchar_t* out, size_t count) {
    out[0] = L'\0';

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return;

    wchar_t path[MAX_PATH] = {};
    DWORD size = ARRAYSIZE(path);
    bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != 0;
    CloseHandle(process);
    if (!ok) return;

    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    StringCchCopyW(out, count, name);
}

// Windows shell windows (Start, Quick Settings, notification/calendar, Search,
// ...) are often the same size as the monitor but are NOT fullscreen apps.
static bool IsShellProcessWindow(HWND hwnd) {
    wchar_t name[MAX_PATH] = {};
    GetWindowProcessName(hwnd, name, ARRAYSIZE(name));
    if (!name[0]) return false;

    static const wchar_t* kShellProcesses[] = {
        L"explorer.exe",
        L"StartMenuExperienceHost.exe",
        L"SearchHost.exe",
        L"SearchApp.exe",
        L"ShellExperienceHost.exe",
        L"ShellHost.exe",
        L"TextInputHost.exe",
        L"LockApp.exe",
        L"SystemSettings.exe",
        L"dwm.exe",
    };

    for (const wchar_t* shellName : kShellProcesses) {
        if (_wcsicmp(name, shellName) == 0) return true;
    }
    return false;
}

static bool IsForegroundFullscreen() {
    // D3D exclusive fullscreen / presentation mode
    QUERY_USER_NOTIFICATION_STATE state;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
        (state == QUNS_RUNNING_D3D_FULL_SCREEN ||
         state == QUNS_PRESENTATION_MODE)) {
        return true;
    }

    HWND fg = GetForegroundWindow();
    HWND indicator = g_indicatorWindow;
    HWND popup = g_popupWindow;
    if (!fg || fg == indicator || fg == popup) {
        return false;
    }
    if (!IsWindowVisible(fg) || IsIconic(fg)) {
        return false;
    }

    // UWP windows that are "cloaked" look visible but are actually hidden
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(fg, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        cloaked) {
        return false;
    }

    // Shell windows (desktop, taskbar, shell panels)
    wchar_t cls[96] = {};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    static const wchar_t* kIgnoredClasses[] = {
        L"Progman",
        L"WorkerW",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow",
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow",
        L"ForegroundStaging",
        L"MultitaskingViewFrame",
        L"TaskSwitcherWnd",
        L"Windows.UI.Composition.DesktopWindowContentBridge",
        L"ControlCenterWindow",
    };
    for (const wchar_t* ignored : kIgnoredClasses) {
        if (wcscmp(cls, ignored) == 0) return false;
    }

    // Windows owned by shell processes are not treated as fullscreen apps
    if (IsShellProcessWindow(fg)) {
        return false;
    }

    // Only the monitor that hosts the taskbar
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    HMONITOR taskbarMonitor = taskbar
        ? MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY)
        : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    HMONITOR fgMonitor = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    if (fgMonitor != taskbarMonitor) {
        return false;
    }

    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    RECT wr = {};
    if (!GetMonitorInfoW(fgMonitor, &mi) || !GetWindowRect(fg, &wr)) {
        return false;
    }

    // A maximized window stops at the work area; fullscreen covers the whole monitor
    return wr.left <= mi.rcMonitor.left && wr.top <= mi.rcMonitor.top &&
           wr.right >= mi.rcMonitor.right && wr.bottom >= mi.rcMonitor.bottom;
}

// Returns true if the indicator should stay hidden right now.
static bool UpdateFullscreenState() {
    if (!g_indicatorWindow || !IsWindow(g_indicatorWindow)) {
        return false;
    }

    // Debounce: hide only after fullscreen is detected twice in a row, so short
    // transitions (panel animations, ...) do not make the indicator flicker.
    static int fullscreenStreak = 0;
    bool raw = IsForegroundFullscreen();
    fullscreenStreak = raw ? fullscreenStreak + 1 : 0;

    bool fullscreen = g_hiddenForFullscreen ? raw : (fullscreenStreak >= 2);

    if (fullscreen && !g_hiddenForFullscreen) {
        g_hiddenForFullscreen = true;
        g_appearT = 0.0f; // fade in again when it comes back
        if (g_popupWindow && IsWindow(g_popupWindow)) {
            DestroyWindow(g_popupWindow);
        }
        ShowWindow(g_indicatorWindow, SW_HIDE);
    } else if (!fullscreen && g_hiddenForFullscreen) {
        g_hiddenForFullscreen = false;
        g_appearT = 0.0f;
        if (g_hasPosition) {
            RenderIndicator(); // transparent frame first, so it does not flash fully opaque
            SetWindowPos(g_indicatorWindow, HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            StartAnim();
        }
    }

    return g_hiddenForFullscreen;
}

static void PositionIndicator() {
    if (!g_indicatorWindow || !IsWindow(g_indicatorWindow)) {
        return;
    }

    if (UpdateFullscreenState()) {
        return;
    }

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect = {};
    if (!taskbar || !GetWindowRect(taskbar, &taskbarRect)) {
        return;
    }

    static int lastX = INT_MIN;
    static int lastY = INT_MIN;

    // All layout constants are DIPs; the taskbar DPI is the reference. On a DPI
    // change (or a move to another monitor) recreate the surfaces and the popup
    // at the new physical size.
    float scale = GetDpiScale(taskbar);
    if (fabsf(scale - g_uiScale) > 0.001f) {
        g_uiScale = scale;
        g_indicatorSurface.Release();
        g_popupSurface.Release();
        if (g_popupWindow && IsWindow(g_popupWindow)) {
            DestroyWindow(g_popupWindow);
        }
        g_hasPosition = false;
        lastX = INT_MIN;
        lastY = INT_MIN;
    }

    // Vertical center of the taskbar. The Start button uses the same center, so
    // this matches it within a few pixels without UI Automation.
    int taskbarHeight = taskbarRect.bottom - taskbarRect.top;
    int heightPx = Dip(INDICATOR_HEIGHT);
    int y = taskbarRect.top + (taskbarHeight - heightPx) / 2;

    int marginDip = (int)InterlockedCompareExchange(&g_dockLeftMargin, 0, 0);
    if (marginDip < 0) marginDip = 0;
    if (marginDip > 4000) marginDip = 4000;

    int x = taskbarRect.left + Dip(marginDip);

    // First time a position is known: start the appear animation (fade + slide).
    if (!g_hasPosition) {
        g_hasPosition = true;
        g_appearT = 0.0f;
        StartAnim();
    }

    if (x != lastX || y != lastY) {
        SetWindowPos(g_indicatorWindow, HWND_TOPMOST,
            x, y, Dip(INDICATOR_WIDTH), heightPx,
            SWP_NOACTIVATE | SWP_SHOWWINDOW);
        lastX = x;
        lastY = y;
    } else {
        SetWindowPos(g_indicatorWindow, HWND_TOPMOST, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }

    SyncBandWithTaskbar(g_indicatorWindow);
}

// ------------------------------------------------------------
// Indicator window
// ------------------------------------------------------------

static void PaintIndicatorContent(Graphics& g, int w, int h) {
    float hover = EaseOutCubic(g_hoverT);
    float press = Clamp01(g_pressT);
    float appear = EaseOutCubic(g_appearT);

    // Transform the whole content: slide in on appear + shrink slightly on press.
    // (order: translate(-center) -> scale -> translate(+center))
    float scale = 1.0f - 0.03f * press;
    g.TranslateTransform(w / 2.0f, h / 2.0f + (1.0f - appear) * 6.0f);
    g.ScaleTransform(scale, scale);
    g.TranslateTransform(-w / 2.0f, -h / 2.0f);

    // Background follows the theme. Alpha of at least 2 keeps the whole area
    // hoverable/clickable (alpha-0 pixels of a layered window are click-through).
    int bgAlpha = (int)g_theme->indicatorIdle.GetA()
        + (int)((float)g_theme->hoverAlpha * hover) - (int)(8.0f * press);
    if (bgAlpha < 2) bgAlpha = 2;
    DrawGlassPanel(g, RectF(0, 0, (REAL)w, (REAL)h), (float)g_theme->indicatorDiameter,
        WithA(g_theme->indicatorIdle, bgAlpha), 0, (int)(40.0f * hover), false);

    // The account area sits between the logo (left) and the dots (right)
    float accountsLeft = (REAL)INDICATOR_LOGO_AREA;
    float accountsWidth = (REAL)(w - INDICATOR_LOGO_AREA - INDICATOR_DOTS_AREA);
    // At most 3 accounts in the indicator (the rest only in the popup). With no account: 1 empty column.
    int cols = g_visibleCount > INDICATOR_MAX_VISIBLE ? INDICATOR_MAX_VISIBLE : g_visibleCount;
    if (cols < 1) cols = 1;
    float colWidth = accountsWidth / (float)cols;
    static const AccountUsage kNoAccount = {};

    // Vertical separator that fades out at both ends
    auto drawSeparator = [&](float sx) {
        const Color& s = g_theme->sep;
        LinearGradientBrush sepBrush(
            PointF(sx, 6.0f), PointF(sx, (REAL)h - 6.0f),
            WithA(s, 0), WithA(s, 0));
        Color sc[3] = { WithA(s, 0), WithA(s, 50), WithA(s, 0) };
        REAL pos[3] = { 0.0f, 0.5f, 1.0f };
        sepBrush.SetInterpolationColors(sc, pos, 3);
        Pen sep(&sepBrush, 1.0f);
        g.DrawLine(&sep, sx, 6.0f, sx, (REAL)h - 6.0f);
    };

    // ---- Claude logo (left): no rotation, just a small grow on hover ----
    DrawLogo(g, 17.0f, h / 2.0f, 18.0f, 0.0f, 1.0f + 0.08f * hover);
    drawSeparator(accountsLeft - 2.0f);

    // The bar thickens slightly on hover
    float barHeight = 3.0f + hover;

    for (int i = 0; i < cols; i++) {
        float x = accountsLeft + i * colWidth;
        int slot = i < g_visibleCount ? g_order[i] : -1;
        const AccountUsage& a = slot >= 0 ? g_accounts[slot] : kNoAccount;

        if (i > 0) drawSeparator(x);

        float value = a.hasData ? g_dispSession[slot] : 0.0f;
        Color color = a.hasData ? UsageColorF(value) : kTextDim;
        if (a.hasData) color = Lighten(color, 0.12f * hover);

        wchar_t pct[16];
        if (a.hasData) StringCchPrintfW(pct, ARRAYSIZE(pct), L"%d%%", (int)(value + 0.5f));
        else StringCchCopyW(pct, ARRAYSIZE(pct), L"--");

        wchar_t label[8];
        StringCchPrintfW(label, ARRAYSIZE(label), L"A%d", slot >= 0 ? slot + 1 : 1);
        float labelW = slot >= 9 ? 25.0f : 18.0f; // "A10" and up need more room
        DrawTxt(g, label, x + 2, 2, labelW, 18, kTextSecondary, 10, false, 0);
        DrawTxt(g, pct, x + labelW, 2, colWidth - labelW - 2, 18, kTextPrimary, 12, true, 0);

        DrawBar(g, x + 8, (REAL)h - 9.0f - 0.5f * hover, colWidth - 16, barHeight, value, color);
    }

    // ---- Horizontal three dots (right): more accounts exist in the popup ----
    drawSeparator((REAL)(w - INDICATOR_DOTS_AREA));
    {
        float cx = (REAL)w - INDICATOR_DOTS_AREA / 2.0f - 1.0f;
        float cy = h / 2.0f;
        float spacing = 6.0f;
        float diameter = 3.0f + 0.6f * hover;
        Color dotColor = LerpColor(kTextDim, kTextPrimary, hover);

        for (int k = -1; k <= 1; k++) {
            FillRound(g, RectF(cx + k * spacing - diameter / 2,
                cy - diameter / 2, diameter, diameter), diameter, dotColor);
        }
    }

    g.ResetTransform();
}

static void RenderIndicator() {
    BYTE alpha = (BYTE)(EaseOutCubic(g_appearT) * 255.0f + 0.5f);
    RenderLayered(g_indicatorWindow, g_indicatorSurface, INDICATOR_WIDTH, INDICATOR_HEIGHT,
        PaintIndicatorContent, nullptr, alpha);
}

// One animation step (called by ANIM_TIMER). Redraws the indicator and popup,
// then stops the timer itself once everything has settled.
static void AnimTick() {
    ULONGLONG now = GetTickCount64();
    float dt = (float)(now - g_lastAnimTick) / 1000.0f;
    g_lastAnimTick = now;
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f; // avoid a big jump if the thread was stalled

    bool active = false;

    // ---- Indicator ----
    g_hoverT = Approach(g_hoverT, g_indicatorHover ? 1.0f : 0.0f, dt / HOVER_DURATION);
    if (g_hoverT != (g_indicatorHover ? 1.0f : 0.0f)) active = true;

    g_pressT = Approach(g_pressT, g_indicatorPressed ? 1.0f : 0.0f, dt / PRESS_DURATION);
    if (g_pressT != (g_indicatorPressed ? 1.0f : 0.0f)) active = true;

    if (!g_hiddenForFullscreen && g_hasPosition) {
        g_appearT = Approach(g_appearT, 1.0f, dt / APPEAR_DURATION);
        if (g_appearT < 1.0f) active = true;
    }

    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        const AccountUsage& a = g_accounts[i];
        float target = a.hasData ? (float)EffectiveSession(a) : 0.0f;
        if (SmoothTo(g_dispSession[i], target, dt, VALUE_SMOOTH_RATE)) active = true;
    }

    if (!g_hiddenForFullscreen) {
        RenderIndicator();
    }

    // ---- Popup ----
    if (g_popupWindow && IsWindow(g_popupWindow)) {
        float target = g_popupClosing ? 0.0f : 1.0f;
        float duration = g_popupClosing ? POPUP_CLOSE_DURATION : POPUP_OPEN_DURATION;
        g_popupT = Approach(g_popupT, target, dt / duration);
        if (g_popupT != target) active = true;

        if (!g_popupClosing) {
            g_popupElapsed += dt;
            if (g_popupElapsed < POPUP_ENTRANCE_TOTAL) active = true;
        }

        // Smooth scroll toward the target + fading scrollbar
        ClampScroll();
        if (SmoothTo(g_scrollCur, g_scrollTarget, dt, SCROLL_SMOOTH_RATE)) active = true;
        if (g_scrollShow > 0.0f) {
            if (g_scrollCur == g_scrollTarget) {
                g_scrollShow = max(0.0f, g_scrollShow - dt / SCROLLBAR_FADE_SEC);
            }
            if (g_scrollShow > 0.0f) active = true;
        }

        // The row under the cursor changes when the content scrolls
        if (g_mouseIn && !g_popupClosing) {
            g_hoverRow = RowAtY(g_mouseY);
            g_hoverLink = LinkAt(g_mouseX, g_mouseY);
            g_hoverPing = PingAt(g_mouseX, g_mouseY);
            g_hoverClose = IsCloseHit(g_mouseX, g_mouseY);
        }

        // Tooltip: appears after the cursor rests on the icon for a moment
        {
            int tipWhich = 0;
            int tipRow = -1;

            if (!g_popupClosing && !g_dragMoved) {
                if (g_hoverPing >= 0) {
                    tipWhich = 2;
                    tipRow = g_hoverPing;
                } else if (g_hoverLink >= 0) {
                    tipWhich = 1;
                    tipRow = g_hoverLink;
                }
            }

            if (tipWhich != g_tipWhich || tipRow != g_tipRow) {
                g_tipWhich = tipWhich;
                g_tipRow = tipRow;
                g_tipWait = 0.0f;
                g_tipT = 0.0f;
            }

            if (g_tipWhich != 0) {
                g_tipWait += dt;
                if (g_tipWait >= TOOLTIP_DELAY) {
                    g_tipT = Approach(g_tipT, 1.0f, dt / 0.12f);
                }
                if (g_tipT < 1.0f) active = true;
            }
        }

        for (int k = 0; k < g_visibleCount; k++) {
            int slot = g_order[k];
            const AccountUsage& a = g_accounts[slot];

            // Bars only start filling once their row has appeared (synced with the stagger)
            int stagger = k < 3 ? k : 3;
            bool barsOn = g_popupElapsed > 0.10f + stagger * ROW_STAGGER_DELAY;
            float ts = (a.hasData && barsOn) ? (float)EffectiveSession(a) : 0.0f;
            float tw = (a.hasData && barsOn) ? (float)EffectiveWeekly(a) : 0.0f;
            if (SmoothTo(g_popupDispS[slot], ts, dt, VALUE_SMOOTH_RATE)) active = true;
            if (SmoothTo(g_popupDispW[slot], tw, dt, VALUE_SMOOTH_RATE)) active = true;

            float rowTarget = (!g_popupClosing && g_hoverRow == k) ? 1.0f : 0.0f;
            g_rowHoverT[k] = Approach(g_rowHoverT[k], rowTarget, dt / ROW_HOVER_DURATION);
            if (g_rowHoverT[k] != rowTarget) active = true;

            float linkTarget = (!g_popupClosing && g_hoverLink == k) ? 1.0f : 0.0f;
            g_linkHoverT[k] = Approach(g_linkHoverT[k], linkTarget, dt / ROW_HOVER_DURATION);
            if (g_linkHoverT[k] != linkTarget) active = true;

            float pingTarget =
                (!g_popupClosing && g_hoverPing == k) ? 1.0f : 0.0f;
            g_pingHoverT[k] = Approach(
                g_pingHoverT[k],
                pingTarget,
                dt / ROW_HOVER_DURATION
            );
            if (g_pingHoverT[k] != pingTarget) active = true;
        }

        float closeTarget = (!g_popupClosing && g_hoverClose) ? 1.0f : 0.0f;
        g_closeHoverT = Approach(g_closeHoverT, closeTarget, dt / ROW_HOVER_DURATION);
        if (g_closeHoverT != closeTarget) active = true;

        RenderPopup();

        // Fade finished -> destroy the window
        if (g_popupClosing && g_popupT <= 0.0f) {
            DestroyWindow(g_popupWindow);
        }
    }

    if (!active) {
        KillTimer(g_indicatorWindow, ANIM_TIMER);
        g_animRunning = false;
    }
}

static LRESULT CALLBACK IndicatorWndProc(
    HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam
) {
    switch (message) {
    case WM_LBUTTONDOWN:
        g_indicatorPressed = true;
        SetCapture(hwnd);
        StartAnim();
        return 0;

    case WM_LBUTTONUP: {
        bool wasPressed = g_indicatorPressed;
        g_indicatorPressed = false;
        if (GetCapture() == hwnd) ReleaseCapture();

        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        RECT client = {};
        GetClientRect(hwnd, &client);
        bool inside = PtInRect(&client, pt) != 0;
        if (!inside) g_indicatorHover = false;
        StartAnim();

        if (wasPressed && inside) {
            if (g_popupWindow && IsWindow(g_popupWindow)) {
                // Closing: ignore. Open: close with an animation.
                RequestClosePopup();
            } else if (GetTickCount64() - g_popupClosedTick > 400) {
                ShowPopup();
            }
        }
        return 0;
    }

    case WM_CAPTURECHANGED:
        g_indicatorPressed = false;
        StartAnim();
        return 0;

    case WM_MOUSEMOVE:
        if (!g_indicatorHover) {
            g_indicatorHover = true;
            TRACKMOUSEEVENT track = { sizeof(track), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&track);
            StartAnim();
        }
        return 0;

    case WM_MOUSELEAVE:
        g_indicatorHover = false;
        StartAnim();
        return 0;

    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;

    case WM_TIMER:
        if (wParam == ANIM_TIMER) {
            AnimTick();
        } else if (wParam == POSITION_TIMER) {
            PositionIndicator();
        } else if (wParam == DATABASE_TIMER) {
            // Retry the watcher if it could not be created earlier (the directory
            // may not have existed yet).
            if (!g_dirChange) {
                g_dirChange = CreateDataDirectoryWatcher();
            }
            g_retryCount = 0;
            RefreshUsageFromDatabase();
            // A reset can pass at any time (usage becomes 0%) and the countdown in
            // the popup changes, so request one animation/repaint pass.
            StartAnim();
        } else if (wParam == RETRY_TIMER) {
            KillTimer(hwnd, RETRY_TIMER);
            RefreshUsageFromDatabase();
            StartAnim();
        } else if (wParam == DIR_CHANGE_TIMER) {
            // Debounce elapsed: the bridge has finished its burst of writes.
            KillTimer(hwnd, DIR_CHANGE_TIMER);
            g_retryCount = 0;
            RefreshUsageFromDatabase();
            StartAnim();
        } else if (wParam == ZORDER_TIMER) {
            if (!UpdateFullscreenState() && g_hasPosition) {
                // Follow the taskbar's band (it changes when Start / Quick Settings
                // opens), then force topmost + visible.
                SyncBandWithTaskbar(hwnd);
                SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
                if (g_popupWindow && IsWindow(g_popupWindow)) {
                    SyncBandWithTaskbar(g_popupWindow);
                }
            }
        }
        return 0;

    case WM_APPLY_THEME: {
        LONG idx = InterlockedCompareExchange(&g_themeIndex, 0, 0);
        if (idx < 0 || idx >= (LONG)ARRAYSIZE(kThemes)) idx = 0;
        g_theme = &kThemes[idx];
        // The popup is recreated with the new theme the next time it opens
        if (g_popupWindow && IsWindow(g_popupWindow)) {
            DestroyWindow(g_popupWindow);
        }
        if (!g_hiddenForFullscreen) RenderIndicator();
        StartAnim();
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}


// ------------------------------------------------------------
// UI thread
// ------------------------------------------------------------

static void ReleaseUiResources() {
    g_indicatorSurface.Release();
    g_popupSurface.Release();

    // GDI+ objects (fonts/formats) must be freed before GdiplusShutdown
    FreeTextCache();
    FreeLogo();

    if (g_gdiplusToken) {
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
}

// Registers a window class, replacing a stale registration left behind by a
// previous mod instance (for example after a crash).
static ATOM RegisterClassChecked(WNDCLASSEXW& wc) {
    ATOM atom = RegisterClassExW(&wc);
    if (!atom && GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        atom = RegisterClassExW(&wc);
    }
    return atom;
}

static void ResetAnimationState() {
    g_animRunning = false;
    g_lastAnimTick = 0;
    g_hoverT = g_pressT = g_appearT = 0.0f;
    g_indicatorHover = false;
    g_indicatorPressed = false;
    g_popupT = 0.0f;
    g_popupClosing = false;
    g_popupElapsed = 0.0f;
    g_closeHoverT = 0.0f;
    g_hoverRow = -1;
    g_hoverLink = -1;
    g_hoverPing = -1;
    g_tipWhich = 0;
    g_tipRow = -1;
    g_tipWait = 0.0f;
    g_tipT = 0.0f;
    g_hoverClose = false;
    g_popupTracking = false;
    g_mouseIn = false;
    g_scrollCur = g_scrollTarget = g_scrollShow = 0.0f;
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        g_dispSession[i] = 0.0f;
        g_popupDispS[i] = 0.0f;
        g_popupDispW[i] = 0.0f;
        g_rowHoverT[i] = 0.0f;
        g_linkHoverT[i] = 0.0f;
        g_pingHoverT[i] = 0.0f;
        g_pingHitLeft[i] = 0.0f;
    }
}

static DWORD WINAPI UiThreadProc(void*) {
    Wh_Log(L"UI thread started (explorer, pid=%lu)", GetCurrentProcessId());

    // explorer.exe can have more than one process. Only the process that owns the
    // taskbar (Shell_TrayWnd) may display the indicator.
    HWND taskbarParent = nullptr;
    bool ownsTaskbar = false;
    for (int i = 0; i < 300; i++) {
        taskbarParent = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (taskbarParent) {
            DWORD pid = 0;
            GetWindowThreadProcessId(taskbarParent, &pid);
            ownsTaskbar = (pid == GetCurrentProcessId());
            break;
        }
        if (WaitForSingleObject(g_stopEvent, 100) == WAIT_OBJECT_0) {
            return 0;
        }
    }

    if (!ownsTaskbar) {
        Wh_Log(L"not the taskbar process, thread ends");
        return 0;
    }

    ResetAnimationState();
    g_uiScale = GetDpiScale(taskbarParent);

    GdiplusStartupInput gdiplusInput;
    if (GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr) != Ok) {
        SetStatus(L"Failed to initialize GDI+");
        return 4;
    }

    WNDCLASSEXW indicatorClass = {};
    indicatorClass.cbSize = sizeof(indicatorClass);
    indicatorClass.lpfnWndProc = IndicatorWndProc;
    indicatorClass.hInstance = g_modModule;
    indicatorClass.lpszClassName = kIndicatorClass;
    indicatorClass.hCursor = LoadCursorW(nullptr, IDC_HAND);
    if (!RegisterClassChecked(indicatorClass)) {
        SetStatus(L"Failed to register indicator class (%lu)", GetLastError());
        ReleaseUiResources();
        return 5;
    }

    WNDCLASSEXW popupClass = {};
    popupClass.cbSize = sizeof(popupClass);
    popupClass.lpfnWndProc = PopupWndProc;
    popupClass.hInstance = g_modModule;
    popupClass.lpszClassName = kPopupClass;
    popupClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassChecked(popupClass)) {
        SetStatus(L"Failed to register popup class (%lu)", GetLastError());
        UnregisterClassW(kIndicatorClass, g_modModule);
        ReleaseUiResources();
        return 5;
    }

    g_indicatorWindow = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kIndicatorClass, L"Claude Usage Monitor", WS_POPUP,
        0, 0, Dip(INDICATOR_WIDTH), Dip(INDICATOR_HEIGHT),
        nullptr, nullptr, g_modModule, nullptr);

    if (!g_indicatorWindow) {
        SetStatus(L"Failed to create indicator (%lu)", GetLastError());
        UnregisterClassW(kIndicatorClass, g_modModule);
        UnregisterClassW(kPopupClass, g_modModule);
        ReleaseUiResources();
        return 3;
    }

    RenderIndicator(); // alpha 0 first; the fade-in starts once a position is known

    SetTimer(g_indicatorWindow, POSITION_TIMER, POSITION_INTERVAL_MS, nullptr);
    SetTimer(g_indicatorWindow, DATABASE_TIMER, DATABASE_INTERVAL_MS, nullptr);
    SetTimer(g_indicatorWindow, ZORDER_TIMER, ZORDER_INTERVAL_MS, nullptr);

    PositionIndicator();
    g_dirChange = CreateDataDirectoryWatcher();
    if (!g_dirChange) {
        Wh_Log(L"data directory watcher could not be created (%lu)", GetLastError());
    }

    // Load the snapshots immediately instead of waiting for the first file
    // notification or the 60 s fallback timer.
    RefreshUsageFromDatabase();
    StartAnim();

    MSG msg;
    bool running = true;

    while (running) {
        HANDLE handles[2] = { g_stopEvent, g_dirChange };
        DWORD count = g_dirChange ? 2 : 1;
        DWORD wait = MsgWaitForMultipleObjects(
            count, handles, FALSE, INFINITE, QS_ALLINPUT);

        if (wait == WAIT_FAILED) {
            Wh_Log(L"message loop wait failed (%lu)", GetLastError());
            break;
        }

        if (wait == WAIT_OBJECT_0) {
            break;
        }

        // A file in the data directory changed (account written or removed).
        // Coalesce the bridge's burst of writes: reading immediately can catch a
        // half-written file, and the next notification may not arrive.
        if (g_dirChange && wait == WAIT_OBJECT_0 + 1) {
            if (!FindNextChangeNotification(g_dirChange)) {
                FindCloseChangeNotification(g_dirChange);
                g_dirChange = nullptr;
            }
            SetTimer(g_indicatorWindow, DIR_CHANGE_TIMER,
                DIR_CHANGE_DEBOUNCE_MS, nullptr);
            continue;
        }

        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    // Release the mouse hook before the windows are destroyed
    RemovePopupMouseHook();

    if (g_dirChange) {
        FindCloseChangeNotification(g_dirChange);
        g_dirChange = nullptr;
    }

    if (g_popupWindow) {
        DestroyWindow(g_popupWindow);
        g_popupWindow = nullptr;
    }

    if (g_indicatorWindow) {
        KillTimer(g_indicatorWindow, POSITION_TIMER);
        KillTimer(g_indicatorWindow, DATABASE_TIMER);
        KillTimer(g_indicatorWindow, ZORDER_TIMER);
        KillTimer(g_indicatorWindow, ANIM_TIMER);
        KillTimer(g_indicatorWindow, RETRY_TIMER);
        KillTimer(g_indicatorWindow, DIR_CHANGE_TIMER);
        g_animRunning = false;
        DestroyWindow(g_indicatorWindow);
        g_indicatorWindow = nullptr;
    }

    // Required in explorer.exe: the classes and windows must be cleaned up so the
    // mod can be enabled again without restarting explorer.
    UnregisterClassW(kIndicatorClass, g_modModule);
    UnregisterClassW(kPopupClass, g_modModule);

    ReleaseUiResources();
    return 0;
}

// ------------------------------------------------------------
// Windhawk mod callbacks (run directly inside explorer.exe)
// ------------------------------------------------------------

static int ReadDockLeftMargin() {
    int margin = Wh_GetIntSetting(L"DOCK_LEFT_MARGIN");
    if (margin < 0) margin = 0;
    if (margin > 4000) margin = 4000;
    return margin;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Wh_ModInit (explorer)");

    // The mod's own HMODULE is needed to register classes and to install the
    // hook. GetModuleHandleW(nullptr) would return explorer.exe.
    g_modModule = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        (LPCWSTR)&Wh_ModInit, &g_modModule);
    if (!g_modModule) {
        Wh_Log(L"failed to resolve the mod module (%lu)", GetLastError());
        return FALSE;
    }

    InterlockedExchange(&g_dockLeftMargin, ReadDockLeftMargin());
    InterlockedExchange(&g_themeIndex, ReadThemeSetting());
    g_theme = &kThemes[g_themeIndex];

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }

    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    if (!g_uiThread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    InterlockedExchange(&g_dockLeftMargin, ReadDockLeftMargin());
    InterlockedExchange(&g_themeIndex, ReadThemeSetting());
    if (g_indicatorWindow && IsWindow(g_indicatorWindow)) {
        PostMessageW(g_indicatorWindow, WM_APPLY_THEME, 0, 0);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Wh_ModUninit");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    // The UI thread only waits on g_stopEvent and message queues, so an infinite
    // wait cannot deadlock. Returning early would let Windhawk unload the DLL
    // while our windows and hook still exist.
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
