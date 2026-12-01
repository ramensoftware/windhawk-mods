// ==WindhawkMod==
// @id              claude-usage-monitor
// @name            Claude Usage Monitor
// @description     Displays your Claude account usage directly on the Windows 11 taskbar, next to the Start button.
// @version         1.0.0
// @author          Ran
// @github          https://github.com/RanR112
// @license         MIT
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lgdi32 -luser32 -luiautomationcore -lshell32 -lgdiplus -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Claude Usage Monitor

Displays your Claude account usage directly on the Windows 11 taskbar, next to the Start button.

**! Important: This mod requires Claude Usage Monitor to be installed and configured first.** The Windhawk mod alone cannot collect or retrieve Claude usage data.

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

Displays Claude usage information directly on the Windows taskbar.

![Taskbar Indicator](https://i.imgur.com/DoPyqnq.png)

### Usage Popup

Provides detailed usage information for your configured accounts,
including session usage, weekly usage, and reset times.

![Usage Popup](https://i.imgur.com/4Y3zGtd.png)

### Additional Features

- Supports up to 16 Claude accounts.
- Displays up to 3 accounts in the taskbar indicator.
- Supports multiple visual themes.
- Opens the corresponding Claude account in its Chrome profile.

## Requirements

- Windows 11.
- [Claude Usage Monitor companion application](https://github.com/RanR112/multi-claude-usage-monitor) installed and configured.
- Chrome Extension and Claude Usage Bridge running correctly.
- Usage data files available in `%LOCALAPPDATA%\Claude Usage Monitor\`.
- For the Ping feature, enable **Enable Windhawk Ping integration** in the Chrome Extension settings.

## Settings

- **Theme** – Choose between Window Acrylic, Midnight Solid, Frosted Light, Claude Warm, Neon Cyber, and Mono Flat.
- **Dock left margin** – Adjust the horizontal position of the indicator relative to the left edge of the taskbar dock.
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
- DOCK_LEFT_MARGIN: 170
  $name: Dock left margin
  $description: Horizontal offset from the left edge of the taskbar dock, in DIPs.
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
#include <UIAutomation.h>
#include <ole2.h>
#include <strsafe.h>
#include <stdint.h>
#include <stdarg.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <gdiplus.h>
#include <dwmapi.h>

using namespace Gdiplus;

EXTERN_C const CLSID CLSID_CUIAutomation = {
    0xFF48DBA4, 0x60EF, 0x4201,
    { 0xAA, 0x87, 0x54, 0x10, 0x3E, 0xEF, 0x59, 0x4E }
};

// ------------------------------------------------------------
// Configuration
// ------------------------------------------------------------

static const wchar_t* kIndicatorClass = L"ClaudeUsageMonitorIndicator";
static const wchar_t* kPopupClass = L"ClaudeUsageMonitorPopup";

// Jumlah akun maksimum yang dibaca (account-1.json .. account-N.json).
static constexpr int MAX_ACCOUNTS = 16;
// Jumlah akun maksimum yang tampil di indikator taskbar. Sisanya hanya di popup.
static constexpr int INDICATOR_MAX_VISIBLE = 3;

// Susunan indikator: [logo] [A1 A2 A3] [...]
static constexpr int INDICATOR_WIDTH = 224;
static constexpr int INDICATOR_LOGO_AREA = 32; // lebar area logo di kiri
static constexpr int INDICATOR_DOTS_AREA = 28; // lebar area titik tiga di kanan
static constexpr int INDICATOR_HEIGHT = 30;
// Left edge of the dock = Taskbar.TaskbarFrame left margin set in Taskbar Styler
// (in DIPs, scaled by DPI at runtime). Keep in sync with Margin=120,0,$DockMargin,0
// Updated atomically when the Windhawk setting changes.
static volatile LONG g_dockLeftMargin = 170;
// Space between the dock's left edge and the indicator
static constexpr int DOCK_INNER_PAD = 25;
static constexpr int POPUP_WIDTH = 344;
static constexpr int POPUP_HEIGHT = 372;

static constexpr UINT POSITION_TIMER = 1001;
static constexpr UINT DATABASE_TIMER = 1002;
static constexpr UINT ZORDER_TIMER = 1003;
static constexpr UINT ANIM_TIMER = 1004;
static constexpr UINT POSITION_INTERVAL_MS = 1000;
static constexpr UINT DATABASE_INTERVAL_MS = 2000;
static constexpr UINT ZORDER_INTERVAL_MS = 200;
static constexpr UINT ANIM_INTERVAL_MS = 16; // ~60 fps

// ---- Pengaturan animasi (detik) ----
static constexpr float HOVER_DURATION = 0.16f;       // fade highlight hover indikator
static constexpr float PRESS_DURATION = 0.08f;       // efek tekan indikator
static constexpr float APPEAR_DURATION = 0.40f;      // indikator muncul (fade + slide)
static constexpr float POPUP_OPEN_DURATION = 0.24f;  // popup buka
static constexpr float POPUP_CLOSE_DURATION = 0.14f; // popup tutup
static constexpr float POPUP_SLIDE_DISTANCE = 14.0f; // jarak slide popup (px)
static constexpr float ROW_HOVER_DURATION = 0.15f;   // highlight baris di popup
static constexpr float VALUE_SMOOTH_RATE = 9.0f;     // makin besar makin cepat (bar/angka)
static constexpr float ROW_STAGGER_DELAY = 0.07f;    // jeda antar baris akun saat popup buka
static constexpr float POPUP_ENTRANCE_TOTAL = 0.90f; // setelah ini entrance dianggap selesai

static HWND g_indicatorWindow = nullptr;
static HWND g_popupWindow = nullptr;
static HANDLE g_uiThread = nullptr;
static HANDLE g_stopEvent = nullptr;
static ULONGLONG g_popupClosedTick = 0;
static ULONG_PTR g_gdiplusToken = 0;

// true while a fullscreen app/game is in front: indicator + popup are hidden
static bool g_hiddenForFullscreen = false;
// true once the Start button was found and the indicator got a real position
static bool g_hasPosition = false;
// true while the mouse is over the indicator (shows a faint background)
static bool g_indicatorHover = false;
// true while the left mouse button is held on the indicator
static bool g_indicatorPressed = false;

static IUIAutomation* g_automation = nullptr;

struct AccountUsage {
    int session;
    int weekly;
    long long sessionResetTime;
    long long weeklyResetTime;
    long long updatedAt;
    bool ready;
    bool hasData;
    bool present; // file account-N.json ada
    char email[96]; // chromeEmail: email akun Google yang login di profil Chrome
};

static AccountUsage g_accounts[MAX_ACCOUNTS] = {};
static int g_missCount[MAX_ACCOUNTS] = {};

// Daftar akun yang punya file (urut nomor), dipakai indikator & popup.
static int g_order[MAX_ACCOUNTS] = {};
static int g_visibleCount = 0;

// ------------------------------------------------------------
// State animasi
// ------------------------------------------------------------

static bool g_animRunning = false;
static ULONGLONG g_lastAnimTick = 0;

// Indikator
static float g_hoverT = 0.0f;     // 0..1
static float g_pressT = 0.0f;     // 0..1
static float g_appearT = 0.0f;    // 0..1
static float g_dispSession[MAX_ACCOUNTS] = {}; // nilai persen yang ditampilkan (bergerak mulus)

// Popup
static float g_popupT = 0.0f;       // 0 = tertutup, 1 = terbuka penuh
static bool g_popupClosing = false;
static float g_popupElapsed = 0.0f; // detik sejak popup dibuka (untuk stagger)
static float g_popupDispS[MAX_ACCOUNTS] = {}; // diindeks nomor slot akun
static float g_popupDispW[MAX_ACCOUNTS] = {};
static float g_rowHoverT[MAX_ACCOUNTS] = {};   // diindeks posisi baris
static int g_hoverLink = -1;                   // baris yang link "Account N"-nya di-hover
static float g_linkHoverT[MAX_ACCOUNTS] = {};  // animasi hover link, per baris
static float g_linkHitW[MAX_ACCOUNTS] = {};    // lebar area klik link (diisi saat menggambar)
static int g_hoverPing = -1;                   // baris yang ikon Ping-nya di-hover
static float g_pingHoverT[MAX_ACCOUNTS] = {};  // animasi hover ikon Ping, per baris
static float g_pingHitLeft[MAX_ACCOUNTS] = {}; // tepi kiri area klik Ping (diisi saat menggambar)

// Tooltip tombol open-link / Ping
static constexpr float TOOLTIP_DELAY = 0.45f; // detik hover sebelum tooltip muncul
static int g_tipWhich = 0;    // 0 = tidak ada, 1 = open-link, 2 = Ping
static int g_tipRow = -1;     // baris yang tooltip-nya aktif
static float g_tipWait = 0.0f;
static float g_tipT = 0.0f;   // 0..1 fade tooltip
static float g_scrollCur = 0.0f;    // offset scroll yang digambar (px)
static float g_scrollTarget = 0.0f; // offset scroll tujuan (px)
static float g_scrollShow = 0.0f;   // 0..1 visibilitas scrollbar (memudar)
static int g_mouseX = 0;
static int g_mouseY = 0;
static bool g_mouseIn = false;
static float g_closeHoverT = 0.0f;
static int g_hoverRow = -1;
static bool g_hoverClose = false;
static bool g_popupTracking = false;
static int g_popupBaseX = 0;
static int g_popupBaseY = 0;
static int g_popupSlideDir = 1;     // +1: popup di atas indikator (slide naik)

// Pengali alpha untuk semua gambar teks/isian (dipakai untuk fade per elemen)
static float g_alphaScale = 1.0f;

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

// Bergerak linear menuju target sebesar `step`.
static float Approach(float cur, float target, float step) {
    if (cur < target) return min(cur + step, target);
    return max(cur - step, target);
}

// Pergerakan eksponensial (cepat di awal, melambat di akhir). true = masih bergerak.
static bool SmoothTo(float& cur, float target, float dt, float rate) {
    float d = target - cur;
    if (fabsf(d) < 0.05f) {
        cur = target;
        return false;
    }
    cur += d * (1.0f - expf(-rate * dt));
    return true;
}

// Menyalakan timer animasi (aman dipanggil berulang). Timer berhenti sendiri
// saat semua animasi sudah selesai.
static void StartAnim() {
    if (g_animRunning || !g_indicatorWindow || !IsWindow(g_indicatorWindow)) return;
    g_lastAnimTick = GetTickCount64();
    if (SetTimer(g_indicatorWindow, ANIM_TIMER, ANIM_INTERVAL_MS, nullptr)) {
        g_animRunning = true;
    }
}

// ---- Layout baris akun & area scroll popup ----
static constexpr float ROW_TOP = 56.0f;
static constexpr float ROW_PITCH = 98.0f;
static constexpr float ROW_HEIGHT = 95.0f;
static bool g_dragging = false;
static bool g_dragMoved = false;
static int g_dragStartY = 0;
static float g_dragStartScroll = 0.0f;
static ULONGLONG g_lastHookTick = 0;
static int g_dbgRaw = 0;
static int g_dbgHookAny = 0, g_dbgInputAny = 0, g_dbgPtr = 0, g_dbgScrl = 0;
static UINT g_dbgLastW = 0, g_dbgLastF = 0;
// Area baris terlihat di popup: dari ROW_TOP sampai di atas teks status
static constexpr float VIEW_BOTTOM = (float)POPUP_HEIGHT - 30.0f;
static constexpr float VIEW_HEIGHT = VIEW_BOTTOM - ROW_TOP;
static constexpr float SCROLL_WHEEL_STEP = 60.0f; // px per notch roda mouse
static constexpr float SCROLL_KEY_STEP = 40.0f;
static constexpr float SCROLL_SMOOTH_RATE = 16.0f;
static constexpr float SCROLLBAR_FADE_SEC = 1.2f;

// Tinggi total isi daftar akun. Dengan 3 akun pas muat (tanpa scroll).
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

// Posisi baris (indeks daftar) di bawah koordinat y popup, atau -1.
static int RowAtY(int y) {
    if (y < ROW_TOP || y >= VIEW_BOTTOM) return -1;
    int k = (int)((y - ROW_TOP + g_scrollCur) / ROW_PITCH);
    return (k >= 0 && k < g_visibleCount) ? k : -1;
}

// Baris yang link "Account N"-nya ada di bawah koordinat (x, y) popup, atau -1.
static int LinkAt(int x, int y) {
    int k = RowAtY(y);
    if (k < 0) return -1;
    float top = ROW_TOP + k * ROW_PITCH - g_scrollCur;
    if (y < top + 6.0f || y > top + 32.0f) return -1;
    if (x < 22 || x > 22 + g_linkHitW[k]) return -1;
    return k;
}

// Baris yang ikon Ping-nya ada di bawah koordinat (x, y) popup, atau -1.
static int PingAt(int x, int y) {
    int k = RowAtY(y);
    if (k < 0) return -1;
    float top = ROW_TOP + k * ROW_PITCH - g_scrollCur;
    if (y < top + 6.0f || y > top + 32.0f) return -1;
    float left = g_pingHitLeft[k];
    if (left <= 0.0f) return -1; // belum pernah digambar
    if (x < left || x > left + 22.0f) return -1;
    return k;
}

// Logging trace dinonaktifkan pada versi rilis. Pemanggilan Trace dipertahankan
// sebagai no-op supaya bagian lain dari kode tidak perlu diubah.
static void Trace(const wchar_t* fmt, ...) {
    (void)fmt;
}

static wchar_t g_status[160] = L"Not read yet";

// Simpan status terakhir (tampil di popup) dan catat ke file kalau berubah.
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

    WCHAR base[MAX_PATH] = {};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", base, ARRAYSIZE(base))) {
        return;
    }

    WCHAR path[MAX_PATH] = {};
    StringCchPrintfW(path, ARRAYSIZE(path),
        L"%s\\Claude Usage Monitor\\mod.log", base);

    HANDLE file = CreateFileW(
        path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr
    );

    if (file == INVALID_HANDLE_VALUE) {
        return;
    }

    SYSTEMTIME st;
    GetLocalTime(&st);

    wchar_t line[256];
    StringCchPrintfW(line, ARRAYSIZE(line), L"%02d:%02d:%02d %s\r\n",
        st.wHour, st.wMinute, st.wSecond, buf);

    char utf8[1024];
    int n = WideCharToMultiByte(CP_UTF8, 0, line, -1,
        utf8, sizeof(utf8), nullptr, nullptr);

    if (n > 1) {
        DWORD written;
        WriteFile(file, utf8, n - 1, &written, nullptr);
    }

    CloseHandle(file);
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
        Trace(L"band: user32 tidak ada");
        return;
    }

    g_getWindowBand = (GetWindowBand_t)GetProcAddress(user32, "GetWindowBand");
    g_setWindowBand = (SetWindowBand_t)GetProcAddress(user32, "SetWindowBand");

    Trace(L"band: GetWindowBand=%p SetWindowBand=%p",
        (void*)g_getWindowBand, (void*)g_setWindowBand);
    SetStatus(L"Band API: get=%d set=%d",
        g_getWindowBand ? 1 : 0, g_setWindowBand ? 1 : 0);
}

// Samakan band window `target` dengan band taskbar. Aman dipanggil berulang.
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
        Trace(L"band: taskbar=%lu indikator=%lu", taskbarBand, myBand);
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
        Trace(L"band: SetWindowBand(%lu) ok=%d err=%lu sesudah=%lu",
            taskbarBand, ok ? 1 : 0, err, after);
    }
}

// ------------------------------------------------------------
// Tema (akrilik + Fluent), digambar dengan GDI+ ke layered window
// ------------------------------------------------------------

static void RenderIndicator();
static void RenderPopup();

// ---- Sistem tema ----
struct Theme {
    const wchar_t* id;       // harus sama dengan key di $options
    bool blur;               // blur akrilik DWM di belakang popup
    DWORD acrylicTint;       // AABBGGRR
    Color panelFill;         // isian popup (ARGB)
    int sheen;               // kilap atas (0 = mati)
    int rim;                 // alpha border popup
    Color glow;              // cahaya sudut kanan-bawah (alpha 0 = mati)
    int popupDiameter;       // diameter sudut popup (px)
    int indicatorDiameter;   // diameter sudut indikator (px)
    int cornerPref;          // DWM: 1 = persegi, 2 = bulat, 3 = bulat kecil
    Color indicatorIdle;     // latar indikator saat idle (alpha dipakai)
    int hoverAlpha;          // tambahan alpha latar indikator saat hover
    Color textPrimary, textSecondary, textDim;
    Color accent;            // warna aksen (link & logo cadangan)
    Color track;             // track bar progres
    Color sep;               // RGB pemisah / border / scrollbar
    Color hoverFill;         // RGB highlight hover
    Color usageLow, usageMid, usageHigh;
    float barRound;          // 1 = bar bulat penuh, 0 = persegi
};

static const Theme kThemes[] = {
    // 0. Window Acrylic - tema asli, nilai TIDAK diubah
    { L"windowsAcrylic", true, 0x1A2E1F18, Color(34, 14, 22, 38), 0, 46,
      Color(0, 217, 119, 87), 16, 20, 2,
      Color(2, 255, 255, 255), 20,
      Color(255, 255, 255, 255), Color(200, 255, 255, 255), Color(140, 255, 255, 255),
      Color(255, 217, 119, 87), Color(46, 255, 255, 255),
      Color(255, 255, 255, 255), Color(255, 255, 255, 255),
      Color(255, 76, 201, 130), Color(255, 245, 178, 56), Color(255, 239, 83, 80),
      1.0f },

    // 1. Midnight Solid - gelap pekat, tanpa blur, aksen biru
    { L"midnightSolid", false, 0, Color(238, 16, 18, 28), 10, 40,
      Color(0, 0, 0, 0), 16, 20, 2,
      Color(120, 16, 18, 28), 60,
      Color(255, 255, 255, 255), Color(190, 255, 255, 255), Color(130, 255, 255, 255),
      Color(255, 120, 160, 255), Color(60, 255, 255, 255),
      Color(255, 255, 255, 255), Color(255, 255, 255, 255),
      Color(255, 80, 200, 140), Color(255, 240, 185, 70), Color(255, 240, 90, 100),
      1.0f },

    // 2. Frosted Light - akrilik terang, teks gelap
    { L"frostedLight", true, 0x80F2F2F2, Color(40, 255, 255, 255), 70, 28,
      Color(0, 0, 0, 0), 16, 20, 2,
      Color(205, 245, 245, 247), 40,
      Color(255, 24, 24, 28), Color(200, 30, 30, 36), Color(150, 30, 30, 36),
      Color(255, 193, 84, 52), Color(40, 0, 0, 0),
      Color(255, 0, 0, 0), Color(255, 0, 0, 0),
      Color(255, 34, 150, 86), Color(255, 205, 130, 10), Color(255, 214, 50, 50),
      1.0f },

    // 3. Claude Warm - cokelat hangat + cahaya oranye
    { L"claudeWarm", true, 0x40121C2E, Color(60, 48, 26, 16), 14, 50,
      Color(34, 217, 119, 87), 16, 20, 2,
      Color(2, 255, 235, 220), 26,
      Color(255, 255, 244, 236), Color(205, 250, 225, 210), Color(150, 240, 210, 190),
      Color(255, 217, 119, 87), Color(50, 255, 225, 205),
      Color(255, 255, 220, 200), Color(255, 255, 200, 170),
      Color(255, 140, 204, 120), Color(255, 242, 176, 60), Color(255, 232, 86, 70),
      1.0f },

    // 4. Neon Cyber - ungu gelap, border cyan, aksen magenta, sudut tajam
    { L"neonCyber", true, 0x701A060C, Color(70, 10, 6, 24), 0, 110,
      Color(40, 255, 0, 200), 6, 6, 3,
      Color(70, 10, 6, 24), 60,
      Color(255, 235, 250, 255), Color(210, 160, 240, 255), Color(150, 120, 170, 200),
      Color(255, 255, 45, 200), Color(55, 0, 229, 255),
      Color(255, 0, 229, 255), Color(255, 0, 229, 255),
      Color(255, 0, 255, 170), Color(255, 255, 230, 0), Color(255, 255, 40, 120),
      0.3f },

    // 5. Mono Flat - hitam datar, sudut persegi, hampir tanpa warna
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
    PCWSTR s = Wh_GetStringSetting(L"THEME");
    if (s) {
        for (int i = 0; i < (int)ARRAYSIZE(kThemes); i++) {
            if (wcscmp(s, kThemes[i].id) == 0) { idx = i; break; }
        }
        Wh_FreeStringSetting(s);
    }
    return idx;
}

static void ApplyRoundedRegion(HWND hwnd, int width, int height, int diameter) {
    HRGN region = CreateRoundRectRgn(0, 0, width + 1, height + 1, diameter, diameter);
    if (!SetWindowRgn(hwnd, region, TRUE)) {
        DeleteObject(region);
    }
}

// SetWindowCompositionAttribute (undocumented) untuk blur akrilik di belakang window.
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
        Trace(L"blur: SetWindowCompositionAttribute tidak ada");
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
    Trace(L"blur: hwnd=%p ok=%d", (void*)hwnd, ok ? 1 : 0);
}

static void ApplyGlassShape(HWND hwnd, int w, int h) {
    const Theme& t = *g_theme;
    if (!t.blur) return;

    // Akrilik mengisi seluruh persegi window dan mengabaikan SetWindowRgn.
    // Solusinya: minta DWM membulatkan sudut window dan matikan border bawaan DWM.
    int cornerPref = t.cornerPref;
    HRESULT hr = DwmSetWindowAttribute(hwnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/,
        &cornerPref, sizeof(cornerPref));
    DWORD noBorder = 0xFFFFFFFE;   // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(hwnd, 34 /*DWMWA_BORDER_COLOR*/, &noBorder, sizeof(noBorder));

    // Windows 10 / build lama tidak mendukung atribut di atas: pakai region.
    if (FAILED(hr)) {
        ApplyRoundedRegion(hwnd, w, h, t.popupDiameter);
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

// Warna sesuai tingkat pemakaian, berpindah mulus antar level (rendah -> sedang -> tinggi).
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

// Menerapkan g_alphaScale ke sebuah warna.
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

// Font Windows 11 (Segoe UI Variable) dengan cadangan Segoe UI.
static const wchar_t* UiFontName() {
    static const wchar_t* name = nullptr;
    if (!name) {
        FontFamily test(L"Segoe UI Variable Text");
        name = test.IsAvailable() ? L"Segoe UI Variable Text" : L"Segoe UI";
    }
    return name;
}

// Cache font & format teks. Dengan animasi 60 fps, membuat Font/StringFormat baru
// di setiap DrawTxt terlalu boros, jadi dibuat sekali lalu dipakai ulang.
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
        // Cache penuh: ganti entri pertama (jarang terjadi)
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

// Harus dipanggil SEBELUM GdiplusShutdown.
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

// align: 0 = kiri, 1 = tengah, 2 = kanan (vertikal selalu tengah)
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
    RectF box;
    g.MeasureString(text, -1, GetCachedFont(size, bold),
        RectF(0, 0, 1000, 40), GetCachedFormat(0), &box);
    return box.Width;
}

// Permukaan Fluent: isian tint transparan + kilap tipis di atas (opsional cahaya hangat)
// + border 1px yang lebih terang di atas dan redup di bawah (stroke permukaan Win11).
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

    // Kilap lembut dari atas
    if (sheen > 0) {
        LinearGradientBrush b(
            PointF(r.X, r.Y), PointF(r.X, r.Y + r.Height),
            Color((BYTE)sheen, 255, 255, 255),
            Color(0, 255, 255, 255));
        g.FillRectangle(&b, r);
    }

    // Cahaya sudut kanan bawah (opsional, warna dari tema)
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

    // Border 1px: terang di atas, redup di bawah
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

// Bar progres: track tipis transparan, isi warna solid. Kebulatan mengikuti tema.
// `pct` berupa float supaya bisa digambar di nilai antara (animasi).
static void DrawBar(Graphics& g, float x, float y, float w, float h, float pct, const Color& color) {
    float rad = h * g_theme->barRound;
    FillRound(g, RectF(x, y, w, h), rad, g_theme->track);

    if (pct <= 0.05f) return;
    if (pct > 100.0f) pct = 100.0f;

    float fillWidth = max(h, w * pct / 100.0f);
    FillRound(g, RectF(x, y, fillWidth, h), rad, color);
}

// Menggambar lewat `paint` ke bitmap ARGB (premultiplied) lalu menampilkannya
// sebagai window layered. Window harus punya WS_EX_LAYERED.
// `dst`   : posisi window di layar (nullptr = biarkan posisi window apa adanya).
// `alpha` : opasitas seluruh window (0-255), dipakai untuk fade in/out.
static void RenderLayered(
    HWND hwnd, int w, int h, void (*paint)(Graphics&, int, int),
    const POINT* dst = nullptr, BYTE alpha = 255
) {
    if (!hwnd || !IsWindow(hwnd) || w <= 0 || h <= 0) return;

    HDC screen = GetDC(nullptr);
    if (!screen) return;
    HDC mem = CreateCompatibleDC(screen);

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h; // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);

    if (mem && dib && bits) {
        memset(bits, 0, (size_t)w * h * 4);
        HGDIOBJ old = SelectObject(mem, dib);

        {
            Bitmap bitmap(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            Graphics g(&bitmap);
            g.Clear(Color(0, 0, 0, 0));
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetTextRenderingHint(TextRenderingHintAntiAlias);
            g_alphaScale = 1.0f;
            paint(g, w, h);
            g_alphaScale = 1.0f;
        }

        POINT src = { 0, 0 };
        SIZE size = { w, h };
        POINT dstCopy = {};
        if (dst) dstCopy = *dst;
        BLENDFUNCTION blend = { AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA };
        UpdateLayeredWindow(hwnd, screen, dst ? &dstCopy : nullptr, &size,
            mem, &src, 0, &blend, ULW_ALPHA);

        SelectObject(mem, old);
    }

    if (dib) DeleteObject(dib);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// ------------------------------------------------------------
// Logo Claude (PNG transparan, disematkan di kode)
// ------------------------------------------------------------
// PNG 64x64, tanpa background (alpha 0 di luar bentuk logo), titik pusat burst
// sudah tepat di tengah gambar sehingga bisa diputar tanpa "goyang".
// Disematkan langsung karena mod Windhawk hanya satu file (tanpa resource).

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

// Decode PNG dari memori, lalu salin ke bitmap PARGB milik sendiri supaya
// stream sumber bisa langsung dilepas.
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
                g.Clear(Color(0, 0, 0, 0)); // pastikan latar benar-benar transparan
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

    stream->Release(); // melepas HGLOBAL juga (fDeleteOnRelease = TRUE)
    return out;
}

static Bitmap* GetLogo() {
    if (!g_logo && !g_logoTried) {
        g_logoTried = true;
        g_logo = LoadLogoBitmap();
        if (!g_logo) Trace(L"logo gagal dimuat");
    }
    return g_logo;
}

// Harus dipanggil SEBELUM GdiplusShutdown.
static void FreeLogo() {
    delete g_logo;
    g_logo = nullptr;
    g_logoTried = false;
}

// Menggambar logo berpusat di (cx, cy) dengan ukuran `size` px.
// angleDeg: rotasi (derajat), scale: pengali ukuran. Ikut g_alphaScale untuk fade.
static void DrawLogo(Graphics& g, float cx, float cy, float size, float angleDeg, float scale) {
    float s = size * scale;
    if (s <= 0.5f) return;

    Bitmap* logo = GetLogo();
    if (!logo) {
        // Cadangan bila decode gagal: titik aksen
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

// Membaca nilai string sederhana (tanpa escape unicode). false bila kosong/tidak ada.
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
        *reason = "object session tidak ada";
        return false;
    }
    if (!FindJsonObject(json, "weekly", &weeklyStart, &weeklyEnd)) {
        *reason = "object weekly tidak ada";
        return false;
    }

    double sessionPercentage = 0, weeklyPercentage = 0;
    double sessionReset = 0, weeklyReset = 0;

    if (!JsonGetNumber(sessionStart, sessionEnd, "percentage", &sessionPercentage)) {
        *reason = "session.percentage bukan angka";
        return false;
    }
    if (!JsonGetNumber(weeklyStart, weeklyEnd, "percentage", &weeklyPercentage)) {
        *reason = "weekly.percentage bukan angka";
        return false;
    }

    JsonGetNumber(sessionStart, sessionEnd, "resetTime", &sessionReset);
    JsonGetNumber(weeklyStart, weeklyEnd, "resetTime", &weeklyReset);

    if (sessionPercentage < 0 || sessionPercentage > 100 ||
        weeklyPercentage < 0 || weeklyPercentage > 100) {
        *reason = "percentage di luar 0-100";
        return false;
    }

    output->session = (int)(sessionPercentage + 0.5);
    output->weekly = (int)(weeklyPercentage + 0.5);
    output->sessionResetTime = (long long)sessionReset;
    output->weeklyResetTime = (long long)weeklyReset;
    output->ready = true;
    output->hasData = true;
    return true;
}

static char g_fileBuffer[65536];

// Membaca %LOCALAPPDATA%\\Claude Usage Monitor\\account-N.json (ditulis oleh bridge).
// Nama fungsi dipertahankan agar pemanggil di timer tidak berubah.
static bool RefreshUsageFromDatabase() {
    WCHAR localAppData[MAX_PATH] = {};
    DWORD length = GetEnvironmentVariableW(
        L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData));

    if (!length || length >= ARRAYSIZE(localAppData)) {
        SetStatus(L"LOCALAPPDATA was not found");
        return false;
    }

    bool changed = false;
    int found = 0;
    int parsed = 0;
    wchar_t lastError[96] = L"";

    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        WCHAR path[MAX_PATH] = {};
        StringCchPrintfW(path, ARRAYSIZE(path),
            L"%s\\Claude Usage Monitor\\account-%d.json", localAppData, i + 1);

        HANDLE file = CreateFileW(
            path, GENERIC_READ,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

        if (file == INVALID_HANDLE_VALUE) {
            // File hilang: akun dihapus dari daftar setelah 3x gagal berturut-turut
            // (toleransi bila bridge sedang menulis ulang file).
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
        if (!g_accounts[i].present) {
            g_accounts[i].present = true;
            changed = true;
        }

        DWORD size = GetFileSize(file, nullptr);
        DWORD bytesRead = 0;
        bool ok = size > 0 && size < sizeof(g_fileBuffer) &&
            ReadFile(file, g_fileBuffer, size, &bytesRead, nullptr) &&
            bytesRead == size;
        CloseHandle(file);

        if (!ok) {
            StringCchPrintfW(lastError, ARRAYSIZE(lastError),
                L"account-%d.json tidak terbaca", i + 1);
            continue;
        }

        g_fileBuffer[bytesRead] = '\0';

        AccountUsage newUsage = {};
        const char* reason = "";

        if (!ReadUsageFromSnapshot(g_fileBuffer, &newUsage, &reason)) {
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
        if (!old.hasData ||
            old.session != newUsage.session ||
            old.weekly != newUsage.weekly ||
            old.updatedAt != newUsage.updatedAt) {
            changed = true;
        }

        newUsage.present = true;
        g_accounts[i] = newUsage;
    }

    // Susun ulang daftar akun yang punya file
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

    if (changed) {
        // Nilai baru dianimasikan oleh timer animasi (bar & angka bergerak mulus).
        StartAnim();
    }

    return changed;
}

// ------------------------------------------------------------
// Waktu reset
// ------------------------------------------------------------

// Waktu sekarang dalam milidetik sejak 1970 (sama dengan resetTime dari ekstensi).
static long long NowMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);

    ULARGE_INTEGER value;
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;

    return (long long)((value.QuadPart - 116444736000000000ULL) / 10000ULL);
}

// Persentase efektif: jika waktu reset sudah lewat, pemakaian dianggap 0%.
static bool IsResetPassed(long long resetMs) {
    return resetMs > 0 && resetMs <= NowMs();
}

static int EffectiveSession(const AccountUsage& a) {
    return IsResetPassed(a.sessionResetTime) ? 0 : a.session;
}

static int EffectiveWeekly(const AccountUsage& a) {
    return IsResetPassed(a.weeklyResetTime) ? 0 : a.weekly;
}

// Contoh hasil: "2d 3h" (hari, jam), "1h 12m" (jam, menit), "35m", "<1m".
static void FormatRemaining(long long resetMs, wchar_t* out, size_t count) {
    if (resetMs <= 0) {
        StringCchCopyW(out, count, L"--");
        return;
    }

    long long diffMs = resetMs - NowMs();

    if (diffMs <= 0) {
        // Reset sudah lewat: kosongkan teks (pemakaian ditampilkan 0%)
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
// Buka claude.ai di profil Chrome yang sesuai
// ------------------------------------------------------------

// Mencari di "profile.info_cache" (Local State) folder profil yang user_name-nya
// (email akun Google yang login di Chrome) sama dengan `email`.
static bool FindProfileForEmail(
    const char* json, const char* email, char* outDir, size_t outCount
) {
    const char* os = nullptr;
    const char* oe = nullptr;
    if (!FindJsonObject(json, "info_cache", &os, &oe)) return false;

    const char* p = os + 1;
    while (p < oe) {
        if (*p != '"') { p++; continue; }

        // Nama kunci = nama folder profil ("Default", "Profile 1", ...)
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

        // Cari akhir objek profil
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

// Percent-encode string UTF-16 (via UTF-8) agar aman dipakai sebagai nilai
// parameter query URL. false bila input terlalu panjang / gagal dikonversi.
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

// Membuka claude.ai/new di profil Chrome yang cocok dengan chromeEmail akun.
// Bila email/profil tidak ditemukan, dibuka di profil Chrome terakhir yang aktif.
// ping = true: URL membawa pesan Ping (setting PING_MESSAGE, default "hi") dan
// penanda cum_ping=1 supaya Chrome extension mengatur model/effort. Pesan
// tidak pernah dikirim otomatis.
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

        PCWSTR configured = Wh_GetStringSetting(L"PING_MESSAGE");

        if (configured && configured[0]) {
            StringCchCopyW(message, ARRAYSIZE(message), configured);
        }

        if (configured) {
            Wh_FreeStringSetting(configured);
        }

        wchar_t encoded[6144] = {};

        if (!UrlEncodeWide(message, encoded, ARRAYSIZE(encoded))) {
            UrlEncodeWide(L"hi", encoded, ARRAYSIZE(encoded));
        }

        StringCchPrintfW(url, ARRAYSIZE(url),
            L"https://claude.ai/new?q=%s"
            L"&model=claude-haiku-5-5&cum_ping=1",
            encoded);
    }

    wchar_t params[7200] = {};

    if (matched) {
        StringCchPrintfW(params, ARRAYSIZE(params),
            L"--profile-directory=\"%s\" \"%s\"", profile, url);
    } else {
        StringCchPrintfW(params, ARRAYSIZE(params), L"\"%s\"", url);
    }

    Trace(L"buka claude: akun=%d cocok=%d ping=%d profil=[%s]",
        slot + 1, matched ? 1 : 0, ping ? 1 : 0, profile);

    HINSTANCE result = ShellExecuteW(nullptr, L"open", L"chrome.exe", params,
        nullptr, SW_SHOWNORMAL);
    if ((INT_PTR)result <= 32) {
        // Chrome tidak ditemukan: pakai browser default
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

// ---- Hook roda mouse ----
// WM_MOUSEWHEEL hanya dikirim ke window yang punya keyboard focus. Popup berada
// di band z-order taskbar sehingga SetForegroundWindow sering tidak memberi focus,
// dan roda mouse tidak pernah sampai ke PopupWndProc. Hook low-level ini
// menangkap roda mouse selama popup terbuka tanpa bergantung pada focus.
static void EnablePerMonitorDpi(); // forward declaration (didefinisikan di bawah)

static HHOOK g_mouseHook = nullptr;
static HANDLE g_hookThread = nullptr;
static DWORD g_hookThreadId = 0;

static constexpr UINT WM_POPUP_WHEEL = WM_APP + 1;

// Windows 11 Precision Touchpad API. API ini diekspor User32 berdasarkan ordinal
// 2689 (RegisterTouchpadCapableWindow), sehingga resolve secara dinamis agar
// kompatibel dengan toolchain/Windows SDK yang belum memiliki deklarasinya.
using RegisterTouchpadCapableWindow_t = BOOL(WINAPI*)(HWND, BOOL);
static RegisterTouchpadCapableWindow_t g_registerTouchpadWindow = nullptr;
static bool g_popupTouchpadRegistered = false;

static bool SetPopupTouchpadCapability(HWND hwnd, bool enable) {
    if (!g_registerTouchpadWindow) {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (user32) {
            g_registerTouchpadWindow =
                (RegisterTouchpadCapableWindow_t)GetProcAddress(
                    user32, MAKEINTRESOURCEA(2689));
        }
    }

    if (!g_registerTouchpadWindow || !hwnd || !IsWindow(hwnd)) {
        Trace(L"touchpad capability: API/window tidak tersedia");
        return false;
    }

    BOOL ok = g_registerTouchpadWindow(hwnd, enable ? TRUE : FALSE);
    DWORD err = ok ? 0 : GetLastError();
    Trace(L"touchpad capability: enable=%d ok=%d err=%lu",
        enable ? 1 : 0, ok ? 1 : 0, err);

    if (ok) g_popupTouchpadRegistered = enable;
    return ok != FALSE;
}
static int g_dbgHook = 0, g_dbgIn = 0, g_dbgMsg = 0, g_dbgNative = 0;

// Touchpad pointer memakai koordinat himetric relatif terhadap permukaan.
// ptPixelLocation tetap pada posisi kursor saat gesture dimulai, jadi tidak
// dapat dipakai untuk menghitung perpindahan jari.
using GetPointerTouchpadInfo_t = BOOL(WINAPI*)(UINT32, POINTER_TOUCH_INFO*);
static GetPointerTouchpadInfo_t g_getPointerTouchpadInfo = nullptr;

struct TouchpadPointerState {
    UINT32 id = 0;
    LONG lastHimetricY = 0;
    bool hasLast = false;
    bool active = false;
};
static TouchpadPointerState g_touchpadPointers[8] = {};
static constexpr float TOUCHPAD_SCROLL_SCALE = 0.30f;

static GetPointerTouchpadInfo_t ResolveGetPointerTouchpadInfo() {
    if (!g_getPointerTouchpadInfo) {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (user32) {
            // Ordinal 2691: GetPointerTouchpadInfo (Windows 11).
            g_getPointerTouchpadInfo = (GetPointerTouchpadInfo_t)
                GetProcAddress(user32, MAKEINTRESOURCEA(2691));
        }
    }
    return g_getPointerTouchpadInfo;
}

static TouchpadPointerState* FindTouchpadPointer(UINT32 id, bool create) {
    TouchpadPointerState* freeSlot = nullptr;
    for (auto& state : g_touchpadPointers) {
        if (state.active && state.id == id) return &state;
        if (!state.active && !freeSlot) freeSlot = &state;
    }
    if (create && freeSlot) {
        freeSlot->id = id;
        freeSlot->lastHimetricY = 0;
        freeSlot->hasLast = false;
        freeSlot->active = true;
        return freeSlot;
    }
    return nullptr;
}

static void ResetTouchpadPointer(UINT32 id) {
    if (auto* state = FindTouchpadPointer(id, false)) state->active = false;
}

static bool HandleTouchpadPointer(UINT message, WPARAM wParam) {
    const UINT32 id = (UINT32)(wParam & 0xFFFF);
    if (!id) return false;
    if (message == WM_POINTERUP) {
        const bool wasTracked = FindTouchpadPointer(id, false) != nullptr;
        ResetTouchpadPointer(id);
        return wasTracked;
    }

    auto getTouchpadInfo = ResolveGetPointerTouchpadInfo();
    if (!getTouchpadInfo) return false;

    POINTER_TOUCH_INFO touchInfo = {};
    if (!getTouchpadInfo(id, &touchInfo)) return false;

    // ptHimetricLocation berubah mengikuti kontak jari pada touchpad.
    const LONG currentY = touchInfo.pointerInfo.ptHimetricLocation.y;
    TouchpadPointerState* state = FindTouchpadPointer(id, true);
    if (!state) return true;

    if (message == WM_POINTERDOWN || !state->hasLast) {
        state->lastHimetricY = currentY;
        state->hasLast = true;
        Trace(L"TOUCHPAD begin id=%u hmY=%ld", id, currentY);
        return true;
    }

    if (message == WM_POINTERUPDATE) {
        const LONG deltaY = currentY - state->lastHimetricY;
        state->lastHimetricY = currentY;
        Trace(L"TOUCHPAD move id=%u hmY=%ld delta=%ld", id, currentY, deltaY);
        if (deltaY != 0 && !g_popupClosing && MaxScroll() > 0.0f) {
            // Setiap pointer menyumbang setengah delta agar dua jari dihitung
            // sebagai gerakan rata-rata, bukan dua kali lebih cepat.
            g_scrollTarget -= (float)deltaY * TOUCHPAD_SCROLL_SCALE * 0.5f;
            ClampScroll();
            g_scrollShow = 1.0f;
            StartAnim();
        }
    }
    return true;
}

// Satu pintu untuk semua sumber roda (mouse & touchpad). Delta kecil dari touchpad
// presisi tetap halus karena dihitung sebagai pecahan notch.
static void ApplyWheel(int delta) {
    if (g_popupClosing || MaxScroll() <= 0.0f) return;
    g_scrollTarget -= ((float)delta / (float)WHEEL_DELTA) * SCROLL_WHEEL_STEP;
    ClampScroll();
    g_scrollShow = 1.0f;
    StartAnim();
}

static LRESULT CALLBACK PopupMouseHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        g_dbgHookAny++;
        if (wParam != WM_MOUSEMOVE) g_dbgLastW = (UINT)wParam;
    }
    if (code == HC_ACTION && wParam == WM_MOUSEWHEEL) {
        g_dbgHook++;
        g_lastHookTick = GetTickCount64();
        if (g_popupWindow && IsWindow(g_popupWindow) && !g_popupClosing) {
            const MSLLHOOKSTRUCT* ms = (const MSLLHOOKSTRUCT*)lParam;
            POINT pt = {};
            GetCursorPos(&pt);
            RECT rc = {};
            GetWindowRect(g_popupWindow, &rc);
            if (PtInRect(&rc, pt)) {
                g_dbgIn++;
                PostMessageW(g_popupWindow, WM_POPUP_WHEEL,
                    (WPARAM)(int)(short)HIWORD(ms->mouseData), 0);
                return 1;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, code, wParam, lParam);
}

static DWORD WINAPI HookThreadProc(void* param) {
    HANDLE ready = (HANDLE)param;
    EnablePerMonitorDpi();

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // buat message queue

    HMODULE self = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        (LPCWSTR)&PopupMouseHook, &self);

    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, PopupMouseHook, self, 0);
    g_mouseHook = hook;
    Trace(L"hook thread: self=%p hook=%p err=%lu",
        (void*)self, (void*)hook, hook ? 0 : GetLastError());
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
    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, ready, 0, &g_hookThreadId);
    if (g_hookThread) WaitForSingleObject(ready, 1000);
    CloseHandle(ready);
}

static void RemovePopupMouseHook() {
    if (!g_hookThread) return;
    PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hookThread, 1000);
    CloseHandle(g_hookThread);
    g_hookThread = nullptr;
    g_hookThreadId = 0;
}

static void PaintPopupContent(Graphics& g, int w, int h) {
    // Radius sudut mengikuti DPI agar sama dengan pembulatan DWM
    UINT popupDpi = g_popupWindow ? GetDpiForWindow(g_popupWindow) : 96;
    if (!popupDpi) popupDpi = 96;
    float popupDiameter = g_theme->popupDiameter * (float)popupDpi / 96.0f;

    // Badan panel (tint transparan sesuai tema)
    DrawGlassPanel(g, RectF(0, 0, (REAL)w, (REAL)h), popupDiameter,
        g_theme->panelFill, g_theme->sheen, g_theme->rim,
        g_theme->glow.GetA() > 0);

    float el = g_popupElapsed;

    // ---- Header ----
    float headerP = EaseOutCubic(el / 0.25f);

    // Logo Claude: muncul dengan "pop" (overshoot) sambil berputar sedikit
    {
        float t = (el - 0.05f) / 0.40f;
        g_alphaScale = Clamp01(t * 2.5f);
        DrawLogo(g, 30.0f, 24.0f, 22.0f,
            -50.0f * (1.0f - EaseOutCubic(t)), max(EaseOutBack(t), 0.0f));
        g_alphaScale = 1.0f;
    }

    g_alphaScale = headerP;
    DrawTxt(g, L"Claude Usage", 48, 10, 200, 28, kTextPrimary, 14, true, 0);

    // Tombol tutup: lingkaran highlight saat hover + glyph X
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

    // Garis pemisah header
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

    // Baris akun digambar di dalam area scroll (dipotong di atas & bawah)
    g.SetClip(RectF(0.0f, ROW_TOP - 6.0f, (REAL)w, VIEW_BOTTOM - ROW_TOP + 6.0f));

    for (int k = 0; k < g_visibleCount; k++) {
        int slot = g_order[k];
        float top = ROW_TOP + k * ROW_PITCH - g_scrollCur;
        const AccountUsage& a = g_accounts[slot];

        // Baris di luar area terlihat tidak perlu digambar
        if (top + ROW_HEIGHT < ROW_TOP - 6.0f || top > VIEW_BOTTOM) continue;

        wchar_t accountName[24];
        StringCchPrintfW(accountName, ARRAYSIZE(accountName), L"Account %d", slot + 1);

        // Entrance bertahap: tiap baris fade + naik sedikit (stagger maks. 3 baris)
        int stagger = k < 3 ? k : 3;
        float p = EaseOutCubic((el - 0.06f - stagger * ROW_STAGGER_DELAY) / 0.30f);
        float offsetY = (1.0f - p) * 10.0f;

        g.TranslateTransform(0.0f, offsetY);
        g_alphaScale = p;

        // Highlight hover baris (seperti item list di Start menu)
        float rh = EaseOutCubic(g_rowHoverT[k]);
        if (rh > 0.01f) {
            FillRound(g, RectF(10.0f, top + 2.0f, (REAL)w - 20.0f, ROW_HEIGHT - 6.0f), 12,
                WithA(g_theme->hoverFill, (int)(16 * rh)));
        }

        // Tanpa kotak kartu: tiap akun dipisah garis tipis, seperti daftar di Start menu
        if (k < g_visibleCount - 1) {
            Pen sep(WithA(g_theme->sep, (int)(26 * p)), 1.0f);
            g.DrawLine(&sep, 20.0f, top + 95.0f, (REAL)w - 20.0f, top + 95.0f);
        }

        float left = 22.0f;
        float inner = (REAL)w - 44.0f;

        // Nama akun + ikon open-link. Bisa diklik: membuka claude.ai/new di profil
        // Chrome yang sesuai. Di sebelahnya ada ikon Ping (pesan siap kirim).
        {
            float lh = EaseOutCubic(g_linkHoverT[k]);
            Color linkColor = Lighten(kClaudeOrange, 0.25f);
            float nameW = MeasureTxtWidth(g, accountName, 14, true);
            g_linkHitW[k] = nameW + 26.0f;

            DrawTxt(g, accountName, left, top + 8, 160, 24,
                LerpColor(kTextPrimary, linkColor, lh), 14, true, 0);

            // Ikon: kotak terbuka di kanan-atas + panah diagonal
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

            // Tombol Ping: lingkaran dengan tanda seru.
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

            g.ResetTransform();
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

        // Persentase sesi (besar, berwarna, count-up)
        wchar_t big[16];
        StringCchPrintfW(big, ARRAYSIZE(big), L"%d%%", sessionShown);
        DrawTxt(g, big, left, top + 6, inner, 28, Lighten(sessionColor, 0.15f), 22, true, 2);

        // Baris sesi
        wchar_t line[64];
        DrawTxt(g, L"Session", left, top + 34, 90, 16, kTextSecondary, 12, false, 0);
        if (sessionReset[0]) {
            StringCchPrintfW(line, ARRAYSIZE(line), L"Resets in %s", sessionReset);
            DrawTxt(g, line, left, top + 34, inner, 16, kTextDim, 12, false, 2);
        }
        DrawBar(g, left, top + 52, inner, 4, sessionVal, sessionColor);

        // Baris mingguan
        StringCchPrintfW(line, ARRAYSIZE(line), L"Weekly  %d%%", weeklyShown);
        DrawTxt(g, line, left, top + 62, 140, 16, kTextSecondary, 12, false, 0);
        if (weeklyReset[0]) {
            StringCchPrintfW(line, ARRAYSIZE(line), L"Resets in %s", weeklyReset);
            DrawTxt(g, line, left, top + 62, inner, 16, kTextDim, 12, false, 2);
        }
        DrawBar(g, left, top + 80, inner, 4, weeklyVal, weeklyColor);

        g.ResetTransform();
        g_alphaScale = 1.0f;
    }

    g.ResetClip();

    // Tooltip untuk ikon open-link dan Ping (digambar di atas semua baris)
    if (g_tipWhich != 0 && g_tipT > 0.01f &&
        g_tipRow >= 0 && g_tipRow < g_visibleCount) {
        const wchar_t* tipText = (g_tipWhich == 2)
            ? L"Open Claude with a prepared message (Haiku 5.5, Low)"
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

        // Tooltip di ATAS ikon supaya tidak tertutup kursor.
        float by = rowTop - boxH + (1.0f - tp) * 4.0f;

        if (by > 4.0f && by + boxH < (float)h - 6.0f) {
            int lum = ((int)kTextPrimary.GetR() + (int)kTextPrimary.GetG() +
                       (int)kTextPrimary.GetB()) / 3;
            // Teks terang (tema gelap) -> latar gelap; teks gelap -> latar terang.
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

    // Scrollbar tipis di kanan (hanya bila daftar bisa di-scroll), memudar saat idle
    float maxScroll = MaxScroll();
    if (maxScroll > 0.0f && g_scrollShow > 0.01f) {
        float trackH = VIEW_HEIGHT - 8.0f;
        float thumbH = max(24.0f, trackH * VIEW_HEIGHT / ContentHeight());
        float thumbY = ROW_TOP + 4.0f + (trackH - thumbH) * (g_scrollCur / maxScroll);
        FillRound(g, RectF((REAL)w - 7.0f, thumbY, 3.0f, thumbH), 3.0f,
            WithA(g_theme->sep, (int)(90 * Clamp01(g_scrollShow))));
    }

    // Status di bawah
    g_alphaScale = EaseOutCubic((el - 0.30f) / 0.30f);
    DrawTxt(g, g_status, 16, (REAL)h - 26, (REAL)w - 32, 18, kTextDim, 11, false, 1);
    g_alphaScale = 1.0f;
}

static void RenderPopup() {
    if (!g_popupWindow || !IsWindow(g_popupWindow)) return;

    // EaseOutCubic dipakai di kedua arah: saat menutup otomatis terasa seperti ease-in.
    float p = EaseOutCubic(g_popupT);

    POINT pt = {
        g_popupBaseX,
        g_popupBaseY + (int)((1.0f - p) * POPUP_SLIDE_DISTANCE * g_popupSlideDir + 0.5f)
    };

    RenderLayered(g_popupWindow, POPUP_WIDTH, POPUP_HEIGHT, PaintPopupContent,
        &pt, (BYTE)(p * 255.0f + 0.5f));
}

// Menutup popup dengan animasi fade-out. Window baru dihancurkan oleh timer
// animasi setelah selesai memudar.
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
    {
        RAWINPUTDEVICE rid = { 0x01, 0x02, RIDEV_REMOVE, nullptr };
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    }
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
        int x = GET_X_LPARAM(lParam);
        int y = GET_Y_LPARAM(lParam);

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

    case WM_INPUT: {
        g_dbgInputAny++;
        UINT size = 0;
        GetRawInputData((HRAWINPUT)lParam, RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER));
        if (size > 0 && size <= 256) {
            BYTE buf[256];
            if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, buf, &size,
                    sizeof(RAWINPUTHEADER)) == size) {
                RAWINPUT* ri = (RAWINPUT*)buf;
                if (ri->header.dwType == RIM_TYPEMOUSE &&
                    ri->data.mouse.usButtonFlags != 0) {
                    g_dbgLastF = ri->data.mouse.usButtonFlags;
                }
                if (ri->header.dwType == RIM_TYPEMOUSE &&
                    (ri->data.mouse.usButtonFlags & RI_MOUSE_WHEEL)) {
                    g_dbgRaw++;
                    POINT pt = {};
                    GetCursorPos(&pt);
                    RECT rc = {};
                    GetWindowRect(hwnd, &rc);
                    // Lewati bila hook sudah menangani event yang sama
                    if (PtInRect(&rc, pt) && GetTickCount64() - g_lastHookTick > 100) {
                        ApplyWheel((int)(short)ri->data.mouse.usButtonData);
                    }
                }
            }
        }
        return DefWindowProcW(hwnd, message, wParam, lParam); // wajib untuk WM_INPUT
    }

    case WM_POPUP_WHEEL:
        g_dbgMsg++;
        ApplyWheel((int)(short)wParam);
        return 0;

    case WM_VSCROLL: {
        g_dbgScrl++;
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

    case WM_POINTERDOWN:
    case WM_POINTERUPDATE:
    case WM_POINTERUP:
        if (HandleTouchpadPointer(message, wParam)) {
            // Konsumsi semua pesan dalam stream touchpad yang kita proses agar
            // DefWindowProc tidak mengubahnya lagi menjadi mouse-wheel kedua.
            return 0;
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);

    case 0x024E: // WM_POINTERWHEEL (roda lewat pointer message, mis. touchpad presisi)
        g_dbgPtr++;
        ApplyWheel((int)GET_WHEEL_DELTA_WPARAM(wParam));
        return 0;

    case WM_MOUSEWHEEL:
        g_dbgNative++;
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
        if (wasDrag) return 0; // jangan anggap sebagai klik link/tombol tutup
        int x = GET_X_LPARAM(lParam);
        int y = GET_Y_LPARAM(lParam);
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
        g_dragStartY = GET_Y_LPARAM(lParam);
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
        // Sedang menutup? Balikkan animasinya (buka lagi dari posisi sekarang).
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

    // Jarak 12px dari taskbar, seperti flyout Windows 11
    int x = indicatorRect.left;
    int y = indicatorRect.top - POPUP_HEIGHT - 12;
    g_popupSlideDir = 1; // popup di atas indikator: slide naik dari bawah
    if (y < 0) {
        y = indicatorRect.bottom + 12;
        g_popupSlideDir = -1; // popup di bawah indikator: slide turun dari atas
    }

    // Jaga agar tidak keluar layar secara horizontal
    {
        HMONITOR mon = MonitorFromWindow(g_indicatorWindow, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            if (x + POPUP_WIDTH > mi.rcMonitor.right - 8) x = mi.rcMonitor.right - 8 - POPUP_WIDTH;
            if (x < mi.rcMonitor.left + 8) x = mi.rcMonitor.left + 8;
        }
    }

    g_popupBaseX = x;
    g_popupBaseY = y;

    // Reset state animasi popup: mulai dari 0 supaya bar terisi saat dibuka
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
        g_pingHoverT[i] = 0.0f;
        g_pingHitLeft[i] = 0.0f;
        g_popupDispS[i] = 0.0f;
        g_popupDispW[i] = 0.0f;
        g_rowHoverT[i] = 0.0f;
    }

    g_popupWindow = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
        kPopupClass, L"Claude Usage Monitor", WS_POPUP,
        x, y, POPUP_WIDTH, POPUP_HEIGHT,
        g_indicatorWindow, nullptr, GetModuleHandleW(nullptr), nullptr
    );

    if (!g_popupWindow) {
        SetStatus(L"Failed to create popup (%lu)", GetLastError());
        return;
    }

    memset(g_touchpadPointers, 0, sizeof(g_touchpadPointers));

    // Opt-in ke Windows Precision Touchpad: gesture scroll dua jari akan
    // diteruskan sebagai WM_POINTER ke popup ini.
    if (!SetPopupTouchpadCapability(g_popupWindow, true)) {
        Trace(L"touchpad capability gagal; fallback mouse-wheel tetap aktif");
    }

    ApplyGlassShape(g_popupWindow, POPUP_WIDTH, POPUP_HEIGHT);

    RAWINPUTDEVICE rid = { 0x01, 0x02, RIDEV_INPUTSINK, g_popupWindow };
    BOOL rok = RegisterRawInputDevices(&rid, 1, sizeof(rid));
    Trace(L"rawinput reg=%d err=%lu", rok ? 1 : 0, rok ? 0 : GetLastError());

    // Frame pertama digambar dengan alpha 0 (tak terlihat), lalu timer animasi
    // yang memunculkannya.
    RenderPopup();
    ShowWindow(g_popupWindow, SW_SHOWNORMAL);
    SyncBandWithTaskbar(g_popupWindow);
    SetForegroundWindow(g_popupWindow);
    SetFocus(g_popupWindow);
    InstallPopupMouseHook();
    StartAnim();
}


// ------------------------------------------------------------
// Start button lookup (UI Automation)
// ------------------------------------------------------------

static bool GetStartButtonRect(RECT* outputRect) {
    if (!outputRect || !g_automation) {
        return false;
    }

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar) {
        return false;
    }

    IUIAutomationElement* taskbarElement = nullptr;
    HRESULT hr = g_automation->ElementFromHandle(taskbar, &taskbarElement);
    if (FAILED(hr) || !taskbarElement) {
        return false;
    }

    VARIANT value;
    VariantInit(&value);
    value.vt = VT_BSTR;
    value.bstrVal = SysAllocString(L"StartButton");

    IUIAutomationCondition* condition = nullptr;
    hr = g_automation->CreatePropertyCondition(
        UIA_AutomationIdPropertyId, value, &condition);
    VariantClear(&value);

    if (FAILED(hr) || !condition) {
        taskbarElement->Release();
        return false;
    }

    IUIAutomationElement* startElement = nullptr;
    hr = taskbarElement->FindFirst((TreeScope)7, condition, &startElement);
    condition->Release();
    taskbarElement->Release();

    if (FAILED(hr) || !startElement) {
        return false;
    }

    RECT bounds = {};
    hr = startElement->get_CurrentBoundingRectangle(&bounds);
    startElement->Release();

    if (FAILED(hr) || bounds.right <= bounds.left || bounds.bottom <= bounds.top) {
        return false;
    }

    *outputRect = bounds;
    return true;
}

// ------------------------------------------------------------
// Fullscreen detection
// ------------------------------------------------------------

// Nama file exe dari proses pemilik window (kosong jika gagal).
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

// Window milik shell Windows (Start, Quick Settings, Notifikasi/Kalender, Search, dll)
// sering berukuran sama dengan monitor tetapi BUKAN aplikasi fullscreen.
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
        L"ApplicationFrameHost.exe",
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
    if (!fg || fg == g_indicatorWindow || fg == g_popupWindow) {
        return false;
    }
    if (!IsWindowVisible(fg) || IsIconic(fg)) {
        return false;
    }

    // Window UWP yang "cloaked" tampak visible tetapi sebenarnya tersembunyi
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(fg, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        cloaked) {
        return false;
    }

    // Shell windows (desktop, taskbar, panel-panel shell)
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

    // Window milik proses shell tidak dianggap aplikasi fullscreen
    if (IsShellProcessWindow(fg)) {
        return false;
    }

    // Hanya monitor yang menampung taskbar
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

    // Debounce: sembunyikan hanya jika fullscreen terdeteksi 2x berturut-turut,
    // supaya transisi singkat (animasi panel, dll) tidak membuat indikator berkedip.
    static int fullscreenStreak = 0;
    bool raw = IsForegroundFullscreen();
    fullscreenStreak = raw ? fullscreenStreak + 1 : 0;

    bool fullscreen = g_hiddenForFullscreen ? raw : (fullscreenStreak >= 2);

    // Diagnostik: catat setiap kali window foreground atau visibilitas indikator berubah.
    {
        static HWND lastFg = nullptr;
        static int lastVis = -1;
        static int lastHidden = -1;

        HWND fg = GetForegroundWindow();
        int vis = IsWindowVisible(g_indicatorWindow) ? 1 : 0;
        int hidden = fullscreen ? 1 : 0;

        if (fg != lastFg || vis != lastVis || hidden != lastHidden) {
            wchar_t cls[64] = {};
            wchar_t exe[64] = {};
            if (fg) {
                GetClassNameW(fg, cls, ARRAYSIZE(cls));
                GetWindowProcessName(fg, exe, ARRAYSIZE(exe));
            }
            Trace(L"fg cls=[%s] exe=[%s] raw=%d hidden=%d indicatorVisible=%d",
                cls, exe, raw ? 1 : 0, hidden, vis);
            lastFg = fg;
            lastVis = vis;
            lastHidden = hidden;
        }
    }

    if (fullscreen && !g_hiddenForFullscreen) {
        g_hiddenForFullscreen = true;
        g_appearT = 0.0f; // saat kembali, indikator akan fade-in lagi
        if (g_popupWindow && IsWindow(g_popupWindow)) {
            DestroyWindow(g_popupWindow);
        }
        ShowWindow(g_indicatorWindow, SW_HIDE);
    } else if (!fullscreen && g_hiddenForFullscreen) {
        g_hiddenForFullscreen = false;
        g_appearT = 0.0f;
        if (g_hasPosition) {
            RenderIndicator(); // frame transparan dulu supaya tidak "kedip" penuh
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

    static int lastX = INT_MIN;
    static int lastY = INT_MIN;

    // The Start button is looked up through UI Automation, which can fail
    // briefly (e.g. while the taskbar context menu is open). Keep using the
    // last known good position instead of jumping somewhere else.
    static RECT cachedStart = {};
    static bool haveCachedStart = false;

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect = {};

    if (!taskbar || !GetWindowRect(taskbar, &taskbarRect)) {
        return;
    }

    // The Start button is only used to find the vertical center, because it moves
    // sideways whenever apps open or close.
    RECT startRect = {};
    if (GetStartButtonRect(&startRect)) {
        cachedStart = startRect;
        haveCachedStart = true;
    } else if (haveCachedStart) {
        startRect = cachedStart;
    }

    int y;
    if (haveCachedStart) {
        y = startRect.top +
            ((startRect.bottom - startRect.top - INDICATOR_HEIGHT) / 2);
    } else {
        y = taskbarRect.top +
            ((taskbarRect.bottom - taskbarRect.top - INDICATOR_HEIGHT) / 2);
    }

    // Anchored to the left end of the dock, independent of the icons.
    UINT dpi = GetDpiForWindow(taskbar);
    if (!dpi) dpi = 96;
    int dockLeftMargin = (int)InterlockedCompareExchange(&g_dockLeftMargin, 0, 0);
    int x = taskbarRect.left + MulDiv(dockLeftMargin, dpi, 96) + DOCK_INNER_PAD;

    // Posisi pertama kali ditemukan: mulai animasi muncul (fade + slide)
    if (!g_hasPosition) {
        g_hasPosition = true;
        g_appearT = 0.0f;
        StartAnim();
    }

    if (x != lastX || y != lastY) {
        SetWindowPos(g_indicatorWindow, HWND_TOPMOST,
            x, y, INDICATOR_WIDTH, INDICATOR_HEIGHT,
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

    // Transformasi seluruh isi: slide masuk saat muncul + sedikit mengecil saat ditekan.
    // (urutan: translate(-pusat) -> scale -> translate(+pusat))
    float scale = 1.0f - 0.03f * press;
    g.TranslateTransform(w / 2.0f, h / 2.0f + (1.0f - appear) * 6.0f);
    g.ScaleTransform(scale, scale);
    g.TranslateTransform(-w / 2.0f, -h / 2.0f);

    // Latar mengikuti tema. Alpha minimal 2 supaya seluruh area tetap bisa
    // di-hover/diklik (piksel alpha 0 pada window layered tembus klik).
    int bgAlpha = (int)g_theme->indicatorIdle.GetA()
        + (int)((float)g_theme->hoverAlpha * hover) - (int)(8.0f * press);
    if (bgAlpha < 2) bgAlpha = 2;
    DrawGlassPanel(g, RectF(0, 0, (REAL)w, (REAL)h), (float)g_theme->indicatorDiameter,
        WithA(g_theme->indicatorIdle, bgAlpha), 0, (int)(40.0f * hover), false);

    // Area akun berada di antara logo (kiri) dan titik tiga (kanan)
    float accountsLeft = (REAL)INDICATOR_LOGO_AREA;
    float accountsWidth = (REAL)(w - INDICATOR_LOGO_AREA - INDICATOR_DOTS_AREA);
    // Maksimal 3 akun di indikator (sisanya hanya di popup). Tanpa akun: 1 kolom kosong.
    int cols = g_visibleCount > INDICATOR_MAX_VISIBLE ? INDICATOR_MAX_VISIBLE : g_visibleCount;
    if (cols < 1) cols = 1;
    float colWidth = accountsWidth / (float)cols;
    static const AccountUsage kNoAccount = {};

    // Pemisah vertikal yang memudar di ujung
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

    // ---- Logo Claude (kiri): tanpa rotasi, hanya sedikit membesar saat hover ----
    DrawLogo(g, 17.0f, h / 2.0f, 18.0f, 0.0f, 1.0f + 0.08f * hover);
    drawSeparator(accountsLeft - 2.0f);

    // Bar sedikit menebal saat hover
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
        float labelW = slot >= 9 ? 25.0f : 18.0f; // "A10" dst. butuh ruang lebih
        DrawTxt(g, label, x + 2, 2, labelW, 18, kTextSecondary, 10, false, 0);
        DrawTxt(g, pct, x + labelW, 2, colWidth - labelW - 2, 18, kTextPrimary, 12, true, 0);

        DrawBar(g, x + 8, (REAL)h - 9.0f - 0.5f * hover, colWidth - 16, barHeight, value, color);
    }

    // ---- Tiga titik horizontal (kanan): penanda masih ada akun lain di popup ----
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
    RenderLayered(g_indicatorWindow, INDICATOR_WIDTH, INDICATOR_HEIGHT,
        PaintIndicatorContent, nullptr, alpha);
}

// Satu langkah animasi (dipanggil ANIM_TIMER). Menggambar ulang indikator & popup,
// lalu mematikan timer sendiri kalau semuanya sudah diam.
static void AnimTick() {
    ULONGLONG now = GetTickCount64();
    float dt = (float)(now - g_lastAnimTick) / 1000.0f;
    g_lastAnimTick = now;
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f; // cegah lompatan besar bila thread sempat tertahan

    bool active = false;

    // ---- Indikator ----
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

        // Scroll halus menuju target + scrollbar memudar
        ClampScroll();
        if (SmoothTo(g_scrollCur, g_scrollTarget, dt, SCROLL_SMOOTH_RATE)) active = true;
        if (g_scrollShow > 0.0f) {
            if (g_scrollCur == g_scrollTarget) {
                g_scrollShow = max(0.0f, g_scrollShow - dt / SCROLLBAR_FADE_SEC);
            }
            if (g_scrollShow > 0.0f) active = true;
        }

        // Baris di bawah kursor ikut berubah saat isi bergeser karena scroll
        if (g_mouseIn && !g_popupClosing) {
            g_hoverRow = RowAtY(g_mouseY);
            g_hoverLink = LinkAt(g_mouseX, g_mouseY);
            g_hoverPing = PingAt(g_mouseX, g_mouseY);
            g_hoverClose = IsCloseHit(g_mouseX, g_mouseY);
        }

        // Tooltip: muncul setelah kursor diam sebentar di atas ikon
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

            // Bar baru mulai terisi saat barisnya sudah muncul (sinkron dengan stagger)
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

        // Selesai memudar -> hancurkan window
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
                // Sedang menutup: abaikan. Kalau terbuka: tutup dengan animasi.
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
            RefreshUsageFromDatabase();
            // Reset bisa lewat kapan saja (usage jadi 0%) dan hitung mundur di popup
            // ikut berubah, jadi minta satu putaran animasi/gambar ulang.
            StartAnim();
        } else if (wParam == ZORDER_TIMER) {
            if (!UpdateFullscreenState() && g_hasPosition) {
                // Ikuti band taskbar (berubah saat Start / Quick Settings dibuka),
                // lalu paksa topmost + tampil.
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
        // Popup dibuat ulang dengan tema baru saat dibuka lagi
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

static void EnablePerMonitorDpi() {
    using Fn = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        return;
    }

    auto setContext = (Fn)GetProcAddress(user32, "SetThreadDpiAwarenessContext");
    if (setContext) {
        setContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }
}

static void ReleaseUiResources() {
    if (g_automation) {
        g_automation->Release();
        g_automation = nullptr;
    }

    // Objek GDI+ (font/format) harus dibebaskan sebelum GdiplusShutdown
    FreeTextCache();
    FreeLogo();

    if (g_gdiplusToken) {
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }

    CoUninitialize();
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
    Trace(L"UiThread mulai");

    // explorer.exe bisa punya lebih dari satu proses. Hanya proses yang memiliki
    // taskbar (Shell_TrayWnd) yang boleh menampilkan indikator.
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
        Trace(L"bukan proses taskbar, thread selesai");
        return 0;
    }

    SetStatus(L"UI thread started (explorer)");
    EnablePerMonitorDpi();
    ResetAnimationState();

    HRESULT comResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(comResult)) {
        SetStatus(L"CoInitializeEx failed: 0x%08X", (unsigned)comResult);
        return 1;
    }

    Trace(L"COM ok");

    GdiplusStartupInput gdiplusInput;
    if (GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr) != Ok) {
        SetStatus(L"Failed to initialize GDI+");
        CoUninitialize();
        return 4;
    }

    Trace(L"GDI+ ok");

    HRESULT uiResult = CoCreateInstance(
        CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&g_automation));

    if (FAILED(uiResult) || !g_automation) {
        SetStatus(L"UI Automation failed: 0x%08X", (unsigned)uiResult);
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        CoUninitialize();
        return 2;
    }

    Trace(L"UIA ok");
    WNDCLASSEXW indicatorClass = {};
    indicatorClass.cbSize = sizeof(indicatorClass);
    indicatorClass.lpfnWndProc = IndicatorWndProc;
    indicatorClass.hInstance = GetModuleHandleW(nullptr);
    indicatorClass.lpszClassName = kIndicatorClass;
    indicatorClass.hCursor = LoadCursorW(nullptr, IDC_HAND);
    RegisterClassExW(&indicatorClass);

    WNDCLASSEXW popupClass = {};
    popupClass.cbSize = sizeof(popupClass);
    popupClass.lpfnWndProc = PopupWndProc;
    popupClass.hInstance = GetModuleHandleW(nullptr);
    popupClass.lpszClassName = kPopupClass;
    popupClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&popupClass);

    g_indicatorWindow = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kIndicatorClass, L"Claude Usage Monitor", WS_POPUP,
        0, 0, INDICATOR_WIDTH, INDICATOR_HEIGHT,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);

    if (!g_indicatorWindow) {
        SetStatus(L"Failed to create indicator (%lu)", GetLastError());
        UnregisterClassW(kIndicatorClass, GetModuleHandleW(nullptr));
        UnregisterClassW(kPopupClass, GetModuleHandleW(nullptr));
        ReleaseUiResources();
        return 3;
    }

    Trace(L"Indikator dibuat");
    RenderIndicator(); // alpha 0 dulu; fade-in dimulai setelah posisi ditemukan

    SetTimer(g_indicatorWindow, POSITION_TIMER, POSITION_INTERVAL_MS, nullptr);
    SetTimer(g_indicatorWindow, DATABASE_TIMER, DATABASE_INTERVAL_MS, nullptr);
    SetTimer(g_indicatorWindow, ZORDER_TIMER, ZORDER_INTERVAL_MS, nullptr);

    PositionIndicator();
    Trace(L"posisi awal selesai");

    MSG msg;
    bool running = true;

    while (running) {
        DWORD wait = MsgWaitForMultipleObjects(
            1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);

        if (wait == WAIT_OBJECT_0) {
            break;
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

    // Lepas hook mouse sebelum window dihancurkan
    RemovePopupMouseHook();

    if (g_popupWindow) {
        DestroyWindow(g_popupWindow);
        g_popupWindow = nullptr;
    }

    if (g_indicatorWindow) {
        KillTimer(g_indicatorWindow, POSITION_TIMER);
        KillTimer(g_indicatorWindow, DATABASE_TIMER);
        KillTimer(g_indicatorWindow, ZORDER_TIMER);
        KillTimer(g_indicatorWindow, ANIM_TIMER);
        g_animRunning = false;
        DestroyWindow(g_indicatorWindow);
        g_indicatorWindow = nullptr;
    }

    // Wajib di explorer.exe: class dan window harus bersih agar mod bisa
    // di-enable ulang tanpa restart explorer.
    UnregisterClassW(kIndicatorClass, GetModuleHandleW(nullptr));
    UnregisterClassW(kPopupClass, GetModuleHandleW(nullptr));

    ReleaseUiResources();
    return 0;
}

// ------------------------------------------------------------
// Windhawk mod callbacks (berjalan langsung di explorer.exe)
// ------------------------------------------------------------

BOOL Wh_ModInit() {
    Trace(L"Wh_ModInit (explorer)");

    InterlockedExchange(&g_dockLeftMargin, Wh_GetIntSetting(L"DOCK_LEFT_MARGIN"));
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
    InterlockedExchange(&g_dockLeftMargin, Wh_GetIntSetting(L"DOCK_LEFT_MARGIN"));
    InterlockedExchange(&g_themeIndex, ReadThemeSetting());
    if (g_indicatorWindow && IsWindow(g_indicatorWindow)) {
        PostMessageW(g_indicatorWindow, WM_APPLY_THEME, 0, 0);
    }
}

void Wh_ModUninit() {
    Trace(L"Wh_ModUninit");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 3000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}