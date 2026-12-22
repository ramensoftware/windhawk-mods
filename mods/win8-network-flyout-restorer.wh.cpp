// ==WindhawkMod==
// @id             win8-network-flyout-restorer2
// @name           Windows 8 Network Flyout Recreation
// @description    This mod recreates the Windows 8/8.1 network flyout: it recreates and restores, when possible, the original one
// @version        2.0.0
// @author         babamohammed
// @github         https://github.com/babamohammed2022
// @include        explorer.exe
// @include        RetroBar.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lgdi32 -ldwmapi -luxtheme -lole32 -lshell32 -luser32 -lcomctl32 -liphlpapi -lwlanapi -luuid -lshlwapi -ladvapi32 -lmsimg32
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Windows 8 Network Flyout Recreation

This mod recreates the Windows 8/8.1 network flyout and restores, when possible, the original one on Windows 10 and Windows 11.
It displays available Wi-Fi networks and supports connecting, disconnecting,
Ethernet, privacy mode, and several interface languages.

![Screenshot](https://raw.githubusercontent.com/babamohammed2022/babamohammed2022/main/win81network.png)

## Modes
- **Automatic** (default): tries native restoration on supported older builds when the required files are present, and otherwise uses the recreation. Native restoration is best effort and is not guaranteed to work even when the files exist.
- **Recreation**: shows a Windows 8/8.1-style flyout.
- **Native restoration**: on supported x64 Windows 10 builds (17763+) and Windows 11 through 23H2, requests the system's native legacy flyout when the necessary components are present. This is best effort and makes no permanent registry changes. On Windows 11 24H2 and later, restoration is retired because restoring removed components is unreliable; recreation is used instead. Unsupported builds and missing components also fall back to recreation. This mode does not download DLLs.

## Recreated layouts
The recreation defaults to **Windows 8.1**; choose **Windows 8** in Flyout style to use the compact layout. Native restoration uses the system flyout and does not follow this setting. The Windows 8.1 Wi-Fi switch controls the software radio state of all enumerated WLAN adapters/PHYs. Hardware radio switches, airplane mode, administrator policy, drivers and permissions can prevent a change. Mixed or unavailable state is shown as unknown rather than guessed. The airplane-mode switch uses an undocumented Windows service and is experimental.

## Requirements
- Windows 10 or Windows 11; on Windows 11, a Windows 10-style taskbar such as ExplorerPatcher may be required for tray interception.
- A visible network icon in the main notification area. RetroBar with Explorer as the shell is also supported in recreation mode.
- Optionally enable **Ctrl+H** to open the recreated flyout. This shortcut and recreation appearance settings do not apply to native restoration.

The recreation supports the languages listed in the Language setting. Automatic language detection falls back to English when the Windows UI language is not supported. Windows-owned dialogs and pages, driver-provided adapter names, network names and technical terms such as Wi-Fi and Ethernet are not translated by this mod. Windhawk's settings descriptions and diagnostic logs remain in English.

In recreation mode, Explorer calls that open `ms-availablenetworks:` through ShellExecuteW or ShellExecuteExW can be redirected to the flyout (for example, with StartAllBack). As in the Windows 7 mod, the URI is recognised in the file or parameters and the flyout is toggled. This is best effort, depends on the call path and the interception setting, and does not cover WinRT activation or calls made in other processes. Taskbar mods can instead use the existing Win7 companion IPC protocol.

Network and Sharing Center remains unchanged. Disable other network flyout mods to avoid conflicts. This custom recreation uses the ID `win8-network-flyout-restorer`, the same as the published Windows 8 Network Flyout Restorer, and cannot be installed alongside it under that ID. Its implementation and settings are different; old settings may not migrate.

SSID display uses strict UTF-8 when valid; otherwise each byte is displayed using its U+00xx value. NUL is shown as U+2400 and other controls as U+FFFD. This is a display convention, not encoding detection or a lossless representation. Raw SSID bytes remain in use for network matching and connection. If WLAN notification registration fails, the error is logged; periodic refresh, if enabled, can update the list, but notification-dependent connection results may be delayed or time out.

At unload the WLAN callback must be stopped before its state or the mod is destroyed. If both documented unregister and close operations fail, unload waits and retries rather than risking execution in an unloaded DLL; restarting Explorer may be needed if this error persists.

## Credits
- AdmXP8: original Windows 8x Network Flyout Recreation.
- babamohammed2022: Windows 8 Network Flyout Restorer; native-mode registry-hook inspiration.
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- flyoutMode: auto
  $name: Flyout mode
  $description: This setting selects the flyout mode. Automatic tries native restoration on supported x64 Windows 10 build 17763+ and Windows 11 through 23H2, falling back to recreation when the version or components are unsupported. On 24H2+ it uses recreation. Native restoration is best effort, not guaranteed. Changing mode reloads the mod.
  $options:
    - auto: Automatic (recommended)
    - recreation: Recreation
    - native: Native restoration (older builds only)
- flyoutStyle: win81
  $name: Flyout style
  $description: This setting selects the recreated layout. Windows 8.1 uses left-aligned icons, a Wi-Fi radio switch and connection status below the name. Windows 8 preserves the compact layout. Native restoration does not use this setting.
  $options:
    - win81: Windows 8.1 (default)
    - win8: Windows 8
- theme: light
  $name: Theme (classic controls)
  $description: This setting selects the light or dark palette for classic controls and menus in the recreation. The Charms pane uses its separate background color setting. High Contrast uses system colors.
  $options:
    - light: Light (default)
    - dark: Dark
- language: auto
  $name: Language
  $description: This setting determines the user interface language. It follows the system language by default.
  $options:
    - auto: Auto-detect
    - en: English
    - it: Italiano
    - es: Español
    - fr: Français
    - ru: Русский
    - de: Deutsch
    - pt: Português
    - pl: Polski
    - nl: Nederlands
    - ro: Română
    - tr: Türkçe
- interceptNativeFlyout: true
  $name: Intercept system network flyout
  $description: This setting enables interception of the system network flyout. When the network icon in the tray is clicked, it shows this classic flyout instead of the Windows one. In recreation mode it also redirects supported Explorer ShellExecute calls for the ms-availablenetworks URI. Tray interception requires the Windows 10 taskbar (native on Win10, or via ExplorerPatcher on Win11).
- privacyMode: false
  $name: Privacy mode
  $description: This setting enables privacy mode. It hides real network names so all networks are shown as "Network 1", "Network 2", etc.
- refreshInterval: 3000
  $name: Auto-refresh interval (milliseconds)
  $description: This setting controls how often the network list is automatically refreshed. Set it to 0 to disable auto-refresh. The minimum is 1000 ms if enabled.
- enableHotkey: false
  $name: Enable Ctrl+H hotkey
  $description: This setting enables the Ctrl+H hotkey. It can be pressed from anywhere to toggle the network flyout. It is disabled by default to avoid conflicts with browser and editor shortcuts.
- charmsBackgroundColor: default
  $name: Background color (Charms pane)
  $description: This setting controls the background color of the Charms-style "Networks" pane. "Default" keeps the classic purple/blue, "Windows accent color" follows the accent color from Settings > Personalization, and "Custom color" uses the hex code entered below.
  $options:
    - default: Default (Purple)
    - accent: Windows accent color
    - custom: Custom color
- charmsCustomColor: ""
  $name: Custom background color (Hex)
  $description: This setting controls the color used when "Background color" is set to "Custom color". Enter a hex color code such as "#0078D7" or "0078D7".
- charmsTextIndent: 0
  $name: Text indent (Charms pane)
  $description: This setting adds space in pixels between the left edge of the Charms-style pane and the first character of the texts. Toggles, the Connect/Cancel buttons and the Wi-Fi signal icons keep their usual position, so they never get pushed off the pane.
- charmsTitleIndent: 0
  $name: Title indent (Charms pane)
  $description: This setting controls the "Networks" title's own left spacing in pixels, separate from "Text indent" (which controls all the other texts). This lets the title sit at a different distance from the pane's left edge than the rest.
- charmsButtonsAlign: right
  $name: Connect/Disconnect buttons alignment (Charms pane)
  $description: This setting controls where the Connect, Disconnect and Cancel buttons sit inside an expanded network row. "Right" keeps the Windows 8 placement at the pane's right edge; "Left" moves them to the left side, under the network name.
  $options:
    - right: Right (Windows 8)
    - left: Left
- useRoundedCorners: false
  $name: Account for rounded tray corners
  $description: This setting adjusts positioning for taskbars with rounded corners.
- useNetworkLocationIcons: false
  $name: Detect network location (legacy)
  $description: This setting enables detection of the network category. This recreation does not display the old location icons.
- charmsWifiIconOffsetY: 0
  $name: Wi-Fi icon vertical offset
  $description: This setting adjusts the Wi-Fi icon vertically by the specified number of pixels.
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <windowsx.h>
#include <iphlpapi.h>
#include <ipifcons.h>
#include <wlanapi.h>
#include <objbase.h>
#include <uxtheme.h>
#include <dwmapi.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <strsafe.h>
#include <shellapi.h>
#include <commctrl.h>
#include <windhawk_api.h>
#include <netlistmgr.h>
#include <windhawk_utils.h>
#include <process.h>
#include <math.h>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <type_traits>
#include <stdlib.h>
#include <cwctype>
#include <atomic>

// Rate-limit repetitive diagnostics without skipping the operation itself.
static bool ShouldLogPeriodic(std::atomic<ULONGLONG>& last, ULONGLONG intervalMs) {
    const ULONGLONG now = GetTickCount64() + 1;
    ULONGLONG seen = last.load(std::memory_order_relaxed);
    while (!seen || (now >= seen && now - seen >= intervalMs)) {
        if (last.compare_exchange_weak(seen, now, std::memory_order_relaxed)) return true;
    }
    return false;
}
#define MOD_LOG_PERIODIC(ms, ...) do { \
    static std::atomic<ULONGLONG> lastLogged{0}; \
    if (ShouldLogPeriodic(lastLogged, (ms))) Wh_Log(__VA_ARGS__); \
} while (0)

// Use the mod's own module as the HINSTANCE for every RegisterClass /
// UnregisterClass / CreateWindowEx call in this file, instead of the host
// EXE's (GetModuleHandle(NULL)). A class is keyed by (name, hInstance) and
// Windows does not remove the registration when the mod DLL is unmapped, so
// registering against the EXE's long-lived hInstance leaves a registration
// that survives across loads/unloads while its lpfnWndProc still points into
// the (now unmapped or relocated) old mod image. Using the mod's own,
// per-load HINSTANCE makes a leftover registration harmless, since the next
// load gets a different hInstance and therefore a distinct class.
extern "C" IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)

// =========================================================
// Dark context menu support (right-click menu only)
#define WINDOW_WIDTH_BASE        300
#define WINDOW_HEIGHT_BASE       405
#define HEADER_HEIGHT_BASE       105
#define FOOTER_HEIGHT_BASE       60
#define ROW_HEIGHT_NORMAL_BASE   30
#define ROW_HEIGHT_EXPANDED_BASE 74

static UINT g_dpi = 96;
static int  WINDOW_WIDTH        = WINDOW_WIDTH_BASE;
static int  WINDOW_HEIGHT       = WINDOW_HEIGHT_BASE;

// Full-height Windows 8 Charms "Networks" pane.
#define CHARMS_PANEL_WIDTH_BASE  346

// --- Charms pane layout & typography ---------------------------------------
// Every size/spacing knob of the Charms-style pane, gathered in one place.
// Values are pixels at 96 DPI (100% scaling); ScaleDpi() multiplies them on
// higher DPI settings. Tune freely - nothing else in the file needs edits.
// Font sizes:
#define CHARMS_FONT_TITLE_SIZE     29  // "Networks" heading
#define CHARMS_FONT_SECTION_SIZE   21  // "Airplane mode" / "Connections" / "Wi-Fi"
#define CHARMS_FONT_BODY_SIZE      15  // rows: On/Off, network names, Connected
#define CHARMS_FONT_LINK_SIZE      15  // "View Connection Settings" link
// Font family & weight per element. WEIGHT is a plain NUMBER - type any
// value to tune thickness exactly: 100 Thin, 200 ExtraLight, 300 Light,
// 400 Normal, 500 Medium, 600 SemiBold, 700 Bold (anything in between works).
#define CHARMS_FONT_TITLE_FAMILY   L"Segoe UI Semilight"
#define CHARMS_FONT_TITLE_WEIGHT   100
#define CHARMS_FONT_SECTION_FAMILY L"Segoe UI Semilight"
#define CHARMS_FONT_SECTION_WEIGHT 400
#define CHARMS_FONT_BODY_FAMILY    L"Segoe UI"
#define CHARMS_FONT_BODY_WEIGHT    400
#define CHARMS_FONT_BODY_BOLD_WEIGHT 600
#define CHARMS_FONT_LINK_FAMILY    L"Segoe UI Semilight"
#define CHARMS_FONT_LINK_WEIGHT    100
// Vertical layout (top to bottom), measured from the original Windows 8
// Charms "Networks" flyout capture:
#define CHARMS_TOP_Y               34  // title distance from the pane top
#define CHARMS_GAP_TITLE_LINK      62  // title -> link
#define CHARMS_GAP_LINK_SECTION    46  // link -> "Airplane mode" header
#define CHARMS_GAP_SECTION_ROWS    40  // any section header -> its first row
#define CHARMS_GAP_ROW_SECTION     69  // airplane row -> "Connections" header
#define CHARMS_ROW_CONNECTED_H     50  // connected-network row height
#define CHARMS_GAP_TOGGLE_LIST     59  // Wi-Fi toggle row -> network list
#define CHARMS_ROW_NETWORK_H       46  // per-network row height
// Toggle switch (Windows 8 style, measured from the reference capture):
#define CHARMS_TOGGLE_W            50  // total width (12 thumb + 38 track)
#define CHARMS_TOGGLE_H            19  // total height
// Password entry block (expanded secured network) - size it freely:
#define CHARMS_PW_LABEL_GAP        24  // "Enter the network security key" -> field
#define CHARMS_PW_EDIT_H           30  // field height
#define CHARMS_PW_EDIT_W            0  // field width; 0 = pane width minus margins
#define CHARMS_PW_FIELD_GAP         6  // field -> buttons gap
#define CHARMS_PW_LABEL_SIZE       15  // "Enter the network security key" size
// Expanded row controls (password field block / "Connect automatically" /
// Connect-Cancel-Disconnect buttons). Raise these to scale the whole block up:
#define CHARMS_EXP_CHECKBOX_SIZE   21  // white "Connect automatically" box
#define CHARMS_EXP_TEXT_SIZE       16  // "Connect automatically" label size
#define CHARMS_EXP_ROW_H           34  // vertical space the checkbox row takes
#define CHARMS_EXP_BTN_W          110  // Connect / Cancel / Disconnect width
#define CHARMS_EXP_BTN_H           32  // ...and height
#define CHARMS_EXP_BTN_LEFT_SHIFT  20  // px to nudge the whole button row left
#define CHARMS_EXP_BTN_TEXT_SIZE   15  // button label size
// Semibold text for network status and actions.
#define CHARMS_FONT_LIGHT_FAMILY L"Segoe UI"
#define CHARMS_FONT_LIGHT_WEIGHT 600
// Hover/selection band around network rows (the frame drawn when the mouse
// is over a row). Raise these to make the band taller:
#define CHARMS_ROW_HOVER_TOP      8  // band extends this far above the row text
#define CHARMS_ROW_HOVER_BOTTOM   8  // ...and this far below it
#define CHARMS_ETH_ICON_SIZE     34  // glyph height in px
#define CHARMS_ETH_ICON_GAP      10  // gap between glyph and the texts
// Connected status text colour.
#define CHARMS_CONNECTED_COLOR   RGB(255,255,255)
// Independent font of the "Connected" labels (size/family/weight):
#define CHARMS_FONT_CONNECTED_SIZE   15
#define CHARMS_FONT_CONNECTED_FAMILY L"Segoe UI Semilight"
#define CHARMS_FONT_CONNECTED_WEIGHT 300
// Independent font of the "Connected" label inside the Wi-Fi list
// (the Ethernet-row one uses CHARMS_FONT_CONNECTED_* above):
#define CHARMS_FONT_CONNECTEDWIFI_SIZE   15
#define CHARMS_FONT_CONNECTEDWIFI_FAMILY L"Segoe UI"
#define CHARMS_FONT_CONNECTEDWIFI_WEIGHT 600
// Wi-Fi signal bars icon size (right side of each network row):
#define CHARMS_SIGNAL_BAR_W     3  // one bar width
#define CHARMS_SIGNAL_BAR_GAP   1  // gap between bars
#define CHARMS_SIGNAL_STEP      3  // height step per level
#define CHARMS_SIGNAL_H        15  // tallest bar (= 4 x STEP)
#define CHARMS_WIFI_ICON_SIZE    32
#define CHARMS_WIFI_ICON_GAP     10
#define CHARMS_WIFI_ICON_DY      -4   // base vertical nudge of the glyph vs the name
// Right-anchored elements can be pushed LEFT away from the right margin
// by these many pixels (0 = flush at the margin, like Windows 8):
#define CHARMS_RIGHT_SHIFT_TOGGLE    0  // both On/Off toggle switches
#define CHARMS_RIGHT_SHIFT_SIGNAL    0  // signal bars (+ the Connected label)
#define CHARMS_CONN_RIGHT_SHIFT      0  // + moves the "Connected" label to the right
// Unlit Wi-Fi signal bars. With CHARMS_SIGNAL_DIM_FROM_PANE = 1 the color is
// derived from the pane color (CHARMS_SIGNAL_DIM_PERCENT lighter) so it
// matches any background. Set it to 0 to use your own fixed RGB color from
// CHARMS_SIGNAL_DIM_COLOR instead.
#define CHARMS_SIGNAL_DIM_FROM_PANE  1
#define CHARMS_SIGNAL_DIM_PERCENT    45
#define CHARMS_SIGNAL_DIM_COLOR      RGB(110,165,225)
// Horizontal layout:
#define CHARMS_MARGIN_X            40  // left/right padding of the texts
#define CHARMS_TITLE_MARGIN_X      40  // separate left padding of the title
#define CHARMS_BG_COLOR          RGB(31,0,104)
#define CHARMS_KEY_COLOR         RGB(255,0,255)
static COLORREF g_CharmsColorKey = CHARMS_KEY_COLOR;
static COLORREF CharmsPaneBg(void);

// Full-height pane slide animation.
#define CHARMS_SLIDE_IN_MS       475
#define CHARMS_SLIDE_OUT_MS      500
// "Networks" title: own right-to-left slide on top of the pane while entering.
#define CHARMS_TITLE_IN_MS           900
#define CHARMS_TITLE_OUT_MS          600
#define CHARMS_TITLE_OFFSET_BASE     250
// All other labels: longer right-to-left path than the title while entering.
#define CHARMS_CONTENT_IN_MS         1050
#define CHARMS_CONTENT_OUT_MS        600
#define CHARMS_CONTENT_DELAY_IN_MS   0
#define CHARMS_CONTENT_OFFSET_BASE   260
// Ease-out deceleration strength ("how soft/slow the end settles") used by
// every Charms layer (pane, title, content), enter and exit alike. The curve
// is a normalized exponential decay (1-e^(-k*t)) / (1-e^(-k)):
//   higher k = snappier start, longer/softer decelerating tail at the end;
//   lower k  = gentler, more linear motion.
#define CHARMS_EASE_OUT_DECEL    8.0f
// Render settle threshold (pixels). The exponential tail crawls a few tenths
// of a pixel per frame; on integer-pixel GDI that can only surface as
// irregular 1px micro-steps - the visible "vibration" at the end of the open
// animation. When less than this much travel remains, we settle immediately.
// The deceleration curve and all timings stay 100% untouched: only the final
// sub-pixel residue (never perceivable in the Windows 8 original either) is
// skipped, so the text lands with one soft, clean settle instead of ticking.
#define CHARMS_TAIL_SNAP_PX      0.6f
// Original Windows 8 enter: the texts quick-fade from ~50% opacity.
#define CHARMS_TEXT_FADE_MS      280  // enter fade duration
#define CHARMS_TEXT_FADE_FROM    20   // starting opacity percent
// Back-arrow circle shown left of the "Networks" title while the
// password field is open (Windows 8 key-entry page look). Clicking it
// collapses the expanded row, like the real back button:
#define CHARMS_BACKARROW_SIZE         31  // drawn diameter at 100% scaling
#define CHARMS_BACKARROW_GAP          10  // gap between arrow and title
// Windows 8 key-entry page (Connect on an unsaved network): vertical gaps
// Password page spacing.
#define CHARMS_PWPAGE_GAP_NAME_LABEL  48  // network name -> key label
#define CHARMS_PWPAGE_GAP_EDIT_BTN    24  // field -> Next/Cancel buttons
#define CHARMS_PW_REVEAL_SIZE         20
// Broadcast to top-level windows when the DWM colorization (accent) color
// changes. Not present in every SDK header, so guard the definition.
#ifndef WM_DWMCOLORIZATIONCOLORCHANGED
#define WM_DWMCOLORIZATIONCOLORCHANGED 0x0320
#endif
#define CHARMS_ANIM_TIMER_ID     1003
#define CHARMS_FINISH_TIMER_ID   1004
#define CHARMS_CLICKAWAY_TIMER_ID 1005
#define CHARMS_ANIM_INTERVAL_MS  16
#define CHARMS_ANIM_NONE         0
#define CHARMS_ANIM_IN           1
#define CHARMS_ANIM_OUT          2
static int      g_CharmsAnimState      = CHARMS_ANIM_NONE;
static void CharmsSetPasswordReveal(bool show);
static BOOL     g_CharmsPwPage         = FALSE; // Win8 key-entry page replaces the list
static int      g_CharmsPwPageRow      = -1;
static int      g_CharmsDockX          = 0;
static int      g_CharmsDockY          = 0;
static int      g_CharmsDockW          = 0;
static int      g_CharmsDockH          = 0;
static RECT     g_CharmsMonitorRect    = {0};
static int      g_CharmsAnimFromX      = 0;
static int      g_CharmsAnimToX        = 0;
static int      g_CharmsAnimCurX       = 0;
static int      g_CharmsAnimDurationMs = 0;
static LONGLONG g_CharmsAnimStartQpc   = 0;
static LONGLONG g_CharmsAnimQpcFreq    = 0;
static UINT_PTR g_CharmsAnimTimer      = 0;
static BOOL     g_CharmsBlockAnim      = FALSE;
static BOOL     g_CharmsRefreshWhenIdle = FALSE;
static BOOL     g_CharmsLBtnSawDown    = FALSE;
static HANDLE   g_CharmsVsyncThread    = NULL;
static volatile LONG g_CharmsVsyncGen  = 0;
static volatile LONG g_CharmsTickPosted = 0;
static UINT     g_CharmsRefreshPeriodMs = 16;
static int      g_CharmsContentOffsetX = 0;
static HDC      g_hdcCharmsContentLayer = NULL;
static HBITMAP  g_hbmCharmsContentLayer = NULL;
static HDC      g_hdcCharmsTitleLayer   = NULL;
static HBITMAP  g_hbmCharmsTitleLayer   = NULL;
static int      g_charmsLayerW = 0, g_charmsLayerH = 0;
static int      g_CharmsLayerMode = 0;  // 0 full, 1 content w/o title, 2 title only
static COLORREF g_CharmsFadeTextColor = RGB(255,255,255);
static HDC      g_hdcCharmsTitleMask = NULL;
static HBITMAP  g_hbmCharmsTitleMask = NULL;
static HDC      g_hdcCharmsScratch   = NULL;
static HBITMAP  g_hbmCharmsScratch   = NULL;
static int      g_CharmsPaneOffsetX    = 0;
static int      g_CharmsContentFrom    = 0;
static int      g_CharmsContentTo      = 0;
static int      g_CharmsContentDurationMs = 0;
static int      g_CharmsContentDelayMs    = 0;
static int      g_CharmsTitleOffsetX    = 0;
static int      g_CharmsTitleFrom       = 0;
static int      g_CharmsTitleTo         = 0;
static int      g_CharmsTitleDurationMs = 0;
static int      g_CharmsTitleDelayMs    = 0;

static void ShowFlyoutVisual(HWND hwnd);
static void RequestAirplaneState(BOOL toggle);
static void RequestWifiRadio(BOOL toggle);
static void HideFlyoutVisual(HWND hwnd);
static void CharmsAnimStop(HWND hwnd, BOOL hideWindow);
static BOOL IsFlyoutOpenForToggle(void);
static int  HEADER_HEIGHT       = HEADER_HEIGHT_BASE;
static int  FOOTER_HEIGHT       = FOOTER_HEIGHT_BASE;
static int  LIST_Y_START        = HEADER_HEIGHT_BASE + 1;
static int  LIST_Y_END          = WINDOW_HEIGHT_BASE - FOOTER_HEIGHT_BASE;
static int  WIFI_LABEL_Y        = HEADER_HEIGHT_BASE - 24;
static int  ROW_HEIGHT_NORMAL   = ROW_HEIGHT_NORMAL_BASE;
static int  ROW_HEIGHT_EXPANDED = ROW_HEIGHT_EXPANDED_BASE;

static inline int ScaleDpi(int valueAt96dpi) {
    return MulDiv(valueAt96dpi, (int)g_dpi, 96);
}
typedef struct {
    WCHAR profileName[33];
    GUID interfaceGuid;
} WlanProfileDialogContext;
static HANDLE g_hProfileDialogThread = NULL;
// Shared by InitRefreshButtonRect (hit-testing) and the paint handler
// (drawing), so the two can't drift apart the way two copies of this
// expression could.
static inline int GetRefreshButtonLeftOffset() {
    return (WINDOW_WIDTH * 7) / 1000;
}

// Define settings early so they are available to RecalcDpiMetrics and UI helpers
struct ModSettings {
    BOOL interceptNativeFlyout;
    BOOL styleWin8; // FALSE = Windows 8.1
    BOOL privacyMode;
    int  refreshInterval;
    int  language;
    BOOL enableHotkey;
    BOOL useRoundedCorners;
    BOOL useNetworkLocationIcons;  // Enable legacy network-category detection
    int  theme;          // 0=light, 1=dark
    int  charmsBackgroundMode;  // 0=default purple, 1=Windows accent, 2=custom
    COLORREF charmsCustomColor; // used when charmsBackgroundMode == 2
    int  charmsTextIndent;      // extra left indent for the texts, in px (right-side controls unaffected)
    int  charmsWifiIconOffsetY; // px, +down/-up, for the Win10 MDL2 Wi-Fi glyph
    int  charmsButtonsLeft;     // 0 = buttons right (Win8), 1 = left under the name
    int  charmsTitleIndent;     // separate left indent for the "Networks" title, in px
} g_Settings = {};

// Parses a hex color entered in the mod settings ("#RRGGBB", "RRGGBB",
// "#RGB" or "RGB"). Returns the fallback when the input is empty/invalid.
static COLORREF CharmsParseHexColor(const wchar_t* text, COLORREF fallback) {
    if (!text) return fallback;
    auto isSpace = [](wchar_t c) { return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n' || c == L'\v' || c == L'\f'; };
    while (isSpace(*text)) ++text;
    if (*text == L'#') ++text;
    unsigned value = 0, digits = 0;
    while (*text && !isSpace(*text)) {
        wchar_t c = *text++;
        unsigned nibble;
        if (c >= L'0' && c <= L'9') nibble = c - L'0';
        else if (c >= L'a' && c <= L'f') nibble = c - L'a' + 10;
        else if (c >= L'A' && c <= L'F') nibble = c - L'A' + 10;
        else return fallback;
        if (++digits > 6) return fallback;
        value = (value << 4) | nibble;
    }
    while (isSpace(*text)) ++text;
    if (*text || (digits != 3 && digits != 6)) return fallback;
    if (digits == 3)
        return RGB(((value >> 8) & 15) * 17, ((value >> 4) & 15) * 17,
                   (value & 15) * 17);
    return RGB((value >> 16) & 255, (value >> 8) & 255, value & 255);
}

void LoadSettings() {
    WindhawkUtils::StringSetting flyoutStyle = WindhawkUtils::StringSetting::make(L"flyoutStyle");
    BOOL raw_styleWin8 = (_wcsicmp(flyoutStyle.get(), L"win8") == 0);
    int raw_intercept  = Wh_GetIntSetting(L"interceptNativeFlyout");
    int raw_privacy    = Wh_GetIntSetting(L"privacyMode");
    int raw_refresh    = Wh_GetIntSetting(L"refreshInterval");
    WindhawkUtils::StringSetting lang = WindhawkUtils::StringSetting::make(L"language");
    int raw_language = 0;
    if (_wcsicmp(lang.get(), L"en") == 0)      raw_language = 1;
    else if (_wcsicmp(lang.get(), L"it") == 0) raw_language = 2;
    else if (_wcsicmp(lang.get(), L"es") == 0) raw_language = 3;
    else if (_wcsicmp(lang.get(), L"fr") == 0) raw_language = 4;
    else if (_wcsicmp(lang.get(), L"ru") == 0) raw_language = 5;
    else if (_wcsicmp(lang.get(), L"de") == 0) raw_language = 6;
    else if (_wcsicmp(lang.get(), L"pt") == 0) raw_language = 7;
    else if (_wcsicmp(lang.get(), L"pl") == 0) raw_language = 8;
    else if (_wcsicmp(lang.get(), L"nl") == 0) raw_language = 9;
    else if (_wcsicmp(lang.get(), L"ro") == 0) raw_language = 10;
    else if (_wcsicmp(lang.get(), L"tr") == 0) raw_language = 11;

    int raw_enableHotkey = Wh_GetIntSetting(L"enableHotkey");
    int raw_roundedCorners = Wh_GetIntSetting(L"useRoundedCorners");
    int raw_netLocIcons = Wh_GetIntSetting(L"useNetworkLocationIcons");
    WindhawkUtils::StringSetting bgMode =
        WindhawkUtils::StringSetting::make(L"charmsBackgroundColor");
    int raw_bgMode = 0;  // 0=default purple
    if (_wcsicmp(bgMode.get(), L"accent") == 0)      raw_bgMode = 1;
    else if (_wcsicmp(bgMode.get(), L"custom") == 0) raw_bgMode = 2;
    WindhawkUtils::StringSetting customColor =
        WindhawkUtils::StringSetting::make(L"charmsCustomColor");
    COLORREF raw_customColor = CharmsParseHexColor(customColor.get(), CHARMS_BG_COLOR);
    int raw_indent = Wh_GetIntSetting(L"charmsTextIndent");
    if (raw_indent < 0)   raw_indent = 0;
    if (raw_indent > 400) raw_indent = 400;
    int raw_titleIndent = Wh_GetIntSetting(L"charmsTitleIndent");
    if (raw_titleIndent < 0)   raw_titleIndent = 0;
    if (raw_titleIndent > 400) raw_titleIndent = 400;
    int raw_wifiOffY = Wh_GetIntSetting(L"charmsWifiIconOffsetY");
    if (raw_wifiOffY < -60) raw_wifiOffY = -60;
    if (raw_wifiOffY >  60) raw_wifiOffY =  60;
    WindhawkUtils::StringSetting btnAlign = WindhawkUtils::StringSetting::make(L"charmsButtonsAlign");
    int raw_btnLeft = (_wcsicmp(btnAlign.get(), L"left") == 0) ? 1 : 0;
    WindhawkUtils::StringSetting theme = WindhawkUtils::StringSetting::make(L"theme");
    int raw_theme = (_wcsicmp(theme.get(), L"dark") == 0) ? 1 : 0;
    
    g_Settings.styleWin8                 = raw_styleWin8;
    g_Settings.interceptNativeFlyout     = raw_intercept   != 0;
    g_Settings.privacyMode              = raw_privacy     != 0;
    g_Settings.refreshInterval           = raw_refresh;
    g_Settings.language                 = raw_language;
    g_Settings.enableHotkey             = raw_enableHotkey != 0;
    g_Settings.useRoundedCorners        = raw_roundedCorners != 0;
    g_Settings.useNetworkLocationIcons  = raw_netLocIcons != 0;
    g_Settings.theme                    = raw_theme;
    g_Settings.charmsBackgroundMode     = raw_bgMode;
    g_Settings.charmsCustomColor        = raw_customColor;
    g_Settings.charmsTextIndent         = raw_indent;
    g_Settings.charmsTitleIndent        = raw_titleIndent;
    g_Settings.charmsWifiIconOffsetY    = raw_wifiOffY;
    g_Settings.charmsButtonsLeft          = raw_btnLeft;

    if (g_Settings.refreshInterval > 0 && g_Settings.refreshInterval < 1000) {
        g_Settings.refreshInterval = 1000;
    }
}

// ----------------------------------------------------------------------------
// High Contrast support
// When a High Contrast theme is active, the flyout abandons its custom
// light/dark palettes and follows the system colors, matching the behaviour
// of the classic old interface and the Action Center Recreation mod.
// The state is cached with a short TTL so the paint path does not pay a
// SystemParametersInfo call on every redraw. A dedicated WM_SETTINGCHANGE/
// SPI_SETHIGHCONTRAST handler force-refreshes the cache and invalidates
// any open flyout, so switching into/out of High Contrast is immediate.
// ----------------------------------------------------------------------------
static bool g_cachedHighContrast = false;
static DWORD g_lastHCCheckTick = 0;

static bool IsHighContrastActive() {
    DWORD now = GetTickCount();
    if (now - g_lastHCCheckTick > 2000) {
        HIGHCONTRASTW hc = { sizeof(hc) };
        g_cachedHighContrast =
            (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
             (hc.dwFlags & HCF_HIGHCONTRASTON)) != 0;
        g_lastHCCheckTick = now;
    }
    return g_cachedHighContrast;
}

// Forces an immediate, non-cached re-check of High Contrast state.
static void RefreshHighContrastNow() {
    HIGHCONTRASTW hc = { sizeof(hc) };
    g_cachedHighContrast =
        (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
         (hc.dwFlags & HCF_HIGHCONTRASTON)) != 0;
    g_lastHCCheckTick = GetTickCount();
}

// Global network count defined early for RecalcDpiMetrics
int g_NetworkCount = 0;

void InitGlobalFonts();
void FreeGlobalFonts();
static void CharmsFreeSlideLayers(void);
void InitRefreshButtonRect(void);
void RecalcArrowRect();
void ApplyNativeControlsTheme();

void FreeSystemIcons();
static int GetNetworkCountSafe();
static BOOL GetNetworkIconScreenRect(RECT* outRect);
static UINT GetDpiForScreenRect(const RECT* rc);

// Forward-declared so RecalcDpiMetrics() can re-bind fonts on the Connect
// button/checkbox after InitGlobalFonts() recreates them; defined later
// alongside the rest of the flyout child-window state.
extern HWND g_hWndButtonConnect;
extern HWND g_hWndCheckboxConnect;
extern HFONT g_hFontButton;
extern HFONT g_hFontCheckbox;
extern HWND g_hWndCharmsPwEdit;
extern HWND g_hWndCharmsConnectBtn;
extern HWND g_hWndCharmsCancelBtn;
extern HFONT g_hFontNormal;
extern HFONT g_hFontCharmsNormal;
extern HFONT g_hFontCharmsExpanded;
extern HFONT g_hFontCharmsExpandedBtn;

// TRUE while at least one wireless (WLAN) adapter is present. RefreshWifiData()
// keeps it in sync with WlanEnumInterfaces; the Charms pane uses it to show the
// Airplane mode / Wi-Fi sections only when a radio actually exists, and the
// Connections section only while Ethernet is connected - exactly like the
// original Windows 8 Charms "Networks" flyout.
BOOL g_CharmsHasWifiAdapter = FALSE;

void RecalcDpiMetrics(UINT dpi) {
    g_dpi = dpi ? dpi : 96;
    WINDOW_WIDTH        = ScaleDpi(WINDOW_WIDTH_BASE);
    
    BOOL showWifiList = (GetNetworkCountSafe() > 0);
    int targetHeaderHeightBase = showWifiList ? HEADER_HEIGHT_BASE : 76;
    int targetWindowHeightBase = showWifiList ? WINDOW_HEIGHT_BASE : (targetHeaderHeightBase + FOOTER_HEIGHT_BASE);
    
    WINDOW_HEIGHT       = ScaleDpi(targetWindowHeightBase);
    HEADER_HEIGHT       = ScaleDpi(targetHeaderHeightBase);
    FOOTER_HEIGHT       = ScaleDpi(FOOTER_HEIGHT_BASE);
    LIST_Y_START        = HEADER_HEIGHT + 1;
    LIST_Y_END          = WINDOW_HEIGHT - FOOTER_HEIGHT;
    WIFI_LABEL_Y        = HEADER_HEIGHT - ScaleDpi(24);
    ROW_HEIGHT_NORMAL   = ScaleDpi(ROW_HEIGHT_NORMAL_BASE);
    ROW_HEIGHT_EXPANDED = ScaleDpi(ROW_HEIGHT_EXPANDED_BASE);

    // Cached icons/bitmaps (Home/Public/Work, chevrons, refresh, signal bars,
    // etc.) were decoded at the DPI in effect on first use and never freed
    // until unload, so moving the flyout to a monitor with a different DPI
    // left them stretched/blurry. Free the caches so any remaining icons can
    // be recreated at the new DPI on their next use.
    FreeSystemIcons();

    InitGlobalFonts();
    CharmsFreeSlideLayers();  // sizes/fonts changed - layers rebuilt on next slide
    // InitGlobalFonts() starts with FreeGlobalFonts(), deleting the previous
    // g_hFontButton/g_hFontCheckbox handles. g_hWndButtonConnect and
    // g_hWndCheckboxConnect were only ever WM_SETFONT'd once, at WM_CREATE,
    // so without re-sending it here they keep drawing with now-deleted GDI
    // font handles after any DPI change - including the very first show,
    // since ToggleFlyoutWindow() calls RecalcDpiMetrics() again once the
    // tray icon's monitor DPI is known, after the children already exist.
    if (g_hWndButtonConnect && IsWindow(g_hWndButtonConnect))
        SendMessageW(g_hWndButtonConnect, WM_SETFONT, (WPARAM)g_hFontButton, TRUE);
    if (g_hWndCheckboxConnect && IsWindow(g_hWndCheckboxConnect))
        SendMessageW(g_hWndCheckboxConnect, WM_SETFONT, (WPARAM)g_hFontCheckbox, TRUE);
    if (g_hWndCharmsPwEdit && IsWindow(g_hWndCharmsPwEdit))
        SendMessageW(g_hWndCharmsPwEdit, WM_SETFONT,
                     (WPARAM)(g_hFontCharmsNormal ? g_hFontCharmsNormal : g_hFontNormal), TRUE);
    if (g_hWndCharmsConnectBtn && IsWindow(g_hWndCharmsConnectBtn))
        SendMessageW(g_hWndCharmsConnectBtn, WM_SETFONT,
                     (WPARAM)(g_hFontCharmsExpandedBtn ? g_hFontCharmsExpandedBtn : g_hFontButton), TRUE);
    if (g_hWndCharmsCancelBtn && IsWindow(g_hWndCharmsCancelBtn))
        SendMessageW(g_hWndCharmsCancelBtn, WM_SETFONT,
                     (WPARAM)(g_hFontCharmsExpandedBtn ? g_hFontCharmsExpandedBtn : g_hFontButton), TRUE);
    InitRefreshButtonRect();
    RecalcArrowRect();
}

#define IDC_CONN_BUTTON     1002
#define IDC_AUTO_CHECKBOX   1003
#define HOTKEY_ID           9001
#define WM_REFRESH_DATA     (WM_USER + 100)
#define WM_SAFE_CLOSE       (WM_USER + 101)
#define WM_SHOW_FLYOUT      (WM_USER + 102)
#define WM_ASYNC_CONNECT_COMPLETE (WM_USER + 105)
#define WM_TOGGLE_FLYOUT_REQUEST (WM_USER + 111)
// wParam values carried by WM_TOGGLE_FLYOUT_REQUEST. A value of 0 keeps the
// historical blind "toggle" behaviour (used by the hotkey and the Explorer
// path); the explicit show/hide values are used by the RetroBar path, which
// captures the flyout's real visibility on its own (WPF/UI) thread at click
// time and posts a concrete open or close command. That makes two rapid
// physical clicks deterministic (open, then close) regardless of how long the
// first open's WLAN/COM work takes, because the decision is never a
// read-then-toggle race on the flyout thread.
#define FLYOUT_CMD_TOGGLE 0
#define FLYOUT_CMD_SHOW   1
#define FLYOUT_CMD_HIDE   2
#define WM_UPDATE_REFRESH_TIMER  (WM_USER + 112)
#define WM_UPDATE_HOTKEY       (WM_USER + 113)
#define WM_AIRPLANE_STATE      (WM_USER + 116)
#define WM_WIFI_RADIO_STATE    (WM_USER + 117)
#define AIRPLANE_POLL_TIMER 1020
#define WM_CHARMS_ANIM_TICK    (WM_USER + 114)
#define WM_CHARMS_FINISH_OPEN  (WM_USER + 115)

static UINT g_uTaskbarCreated = 0;
static DWORD g_dwFlyoutOwnerThreadId = 0;
static volatile LONG g_uriDispatchThreadId = 0;
// All async-connect threads that may still be running (the current one plus
// any superseded by a rapid reconnect), guarded by g_Ctx.csLock. Previously a
// superseded thread's handle was handed off to a short-lived "reaper" thread
// that waited and closed it, with only the most recent reaper tracked for
// SafeCleanup() to join. With three connects in flight (A -> B -> C), the
// reaper waiting on A got its handle closed and untracked as soon as the
// reaper for B was created, leaving it able to still be running mod-image
// code when Wh_ModUninit returned. Tracking the connect-thread handles
// directly - and joining every one of them in SafeCleanup() - removes the
// reaper thread and that gap entirely.
static std::vector<HANDLE> g_connectThreads;

// Track per-load class registrations so the first RegisterClassW of a load is
// required to succeed (a leftover class from a previous load bails out of that
// feature rather than creating windows on a stale class), while later calls
// in the same load skip re-registering.
static bool g_flyoutClassRegistered = false;

#define IDM_CONNECT         2001
#define IDM_DISCONNECT      2002
#define IDM_STATUS          2003
#define IDM_PROPERTIES      2004
#define IDM_TRAY_TROUBLESHOOT      5001
#define IDM_TRAY_NETWORK_SETTINGS  5002

#define CLICK_DEBOUNCE_MS 600
#define CONNECTION_TIMEOUT_MS 18000
#define DISCONNECTION_TIMEOUT_MS 4000
#define WLAN_REASON_CODE_INVALID_PROFILE    0x00038001  // 229377

// Network location state.
// Network location category values (from netlistmgr.h enum NLM_NETWORK_CATEGORY).
// NLM_NETWORK_CATEGORY_PUBLIC       = 0  -> Public Network  (bench icon, ID_1)
// NLM_NETWORK_CATEGORY_PRIVATE      = 1  -> Home Network    (house icon, ID_0)
// NLM_NETWORK_CATEGORY_DOMAIN_AUTHENTICATED = 2  -> Work Network    (buildings icon, ID_2)
// NOTE: Do NOT use #define here; netlistmgr.h already provides the enum type.
// Using #define would shadow the enum members with int literals and break compilation.

// Cached HICONs for the three network-location icons
static HICON g_hIconNetLocHome   = NULL;  // ID_0 - house
static HICON g_hIconNetLocPublic = NULL;  // ID_1 - bench
static HICON g_hIconNetLocWork   = NULL;  // ID_2 - buildings

// Current detected network location category for the active connection
static int g_CurrentNetworkCategory = -1;  // -1 = unknown/not connected
static int g_LastReliableNetworkCategory = -1;
static DWORD g_LastReliableNetworkCategoryTick = 0;

// Cached handles.
static HICON g_hIconChevronUp      = NULL;
static HICON g_hIconChevronUpHL    = NULL;
static HICON g_hIconChevronDown    = NULL;
static HICON g_hIconChevronDownHL  = NULL;
static BOOL  g_chevronsLoaded      = FALSE;

// Forward declaration (full definition is later in the file)







static HICON g_hIconRefreshNormal = NULL;
static HICON g_hIconRefreshHover  = NULL;
static INetworkListManager* g_pNLM = NULL;

// -------------------------------------------------------
// Connection state
// -------------------------------------------------------
typedef enum {
    CONN_STATE_IDLE = 0,
    CONN_STATE_CONNECTING,
    CONN_STATE_CONNECTED,
    CONN_STATE_DISCONNECTING,
    CONN_STATE_ERROR
} ConnectionState;

// =========================================================
// Dark context menu support (right-click only; light theme untouched).
// =========================================================
namespace DarkContextMenu {
enum class AppMode {
    Default,
    AllowDark,
    ForceDark,
    ForceLight,
    Max
};

using FlushMenuThemes_T     = void(WINAPI*)();
using SetPreferredAppMode_T = AppMode(WINAPI*)(AppMode);
using AllowDarkModeForWindow_T = bool(WINAPI*)(HWND, bool);
static HMODULE g_hUxtheme = NULL;
static FlushMenuThemes_T     pFlushMenuThemes    = nullptr;
static SetPreferredAppMode_T pSetPreferredAppMode = nullptr;
static AllowDarkModeForWindow_T pAllowDarkModeForWindow = nullptr;

// Opts a specific control (e.g. a tooltip) into dark rendering. Unlike
// SetWindowTheme(hwnd, L"DarkMode_Explorer", ...) alone, which several common
// controls (tooltips included) silently ignore, this - followed by
// WM_THEMECHANGED - is what actually makes such controls pick up the dark
// variant. Safe to call even if the private API wasn't resolved.
void AllowDarkModeForWindow(HWND hwnd, bool allow) {
    if (pAllowDarkModeForWindow)
        pAllowDarkModeForWindow(hwnd, allow);
}

static AppMode g_initialAppMode = AppMode::Default;

void Apply(BOOL dark) {
    if (!g_hUxtheme || !pSetPreferredAppMode || !pFlushMenuThemes) return;
    pSetPreferredAppMode(dark ? AppMode::ForceDark : AppMode::Default);
    pFlushMenuThemes();
}

// Puts the process-wide preferred app mode back to whatever it was before
// this mod touched it (g_initialAppMode), instead of Apply(FALSE)'s hardcoded
// Default - which would stomp AllowDark/ForceDark set by other mods for the
// rest of explorer.exe. Use this (not Apply()) anywhere the menu is only
// being reverted to its pre-mod state, e.g. after a context menu closes.
void Restore() {
    if (!g_hUxtheme || !pSetPreferredAppMode || !pFlushMenuThemes) return;
    pSetPreferredAppMode(g_initialAppMode);
    pFlushMenuThemes();
}

void Init() {
    g_hUxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_hUxtheme) {
        pSetPreferredAppMode = (SetPreferredAppMode_T)GetProcAddress(g_hUxtheme, MAKEINTRESOURCEA(135));
        pFlushMenuThemes     = (FlushMenuThemes_T)GetProcAddress(g_hUxtheme, MAKEINTRESOURCEA(136));
        pAllowDarkModeForWindow = (AllowDarkModeForWindow_T)GetProcAddress(g_hUxtheme, MAKEINTRESOURCEA(133));
        // Save the current app mode so Uninit can restore it instead of
        // blindly resetting to Default (which would overwrite other mods'
        // dark-mode settings like AllowDark/ForceDark).
        if (pSetPreferredAppMode) {
            // Call with Default to get the previous mode returned, then restore it
            g_initialAppMode = pSetPreferredAppMode(AppMode::Default);
            pSetPreferredAppMode(g_initialAppMode);
        }
    }
}

void Uninit() {
    // Restore the original app mode instead of forcing Default.
    // Use pSetPreferredAppMode directly (not Apply()) so we restore
    // the exact mode that was active before the mod loaded, rather
    // than the mod's light-theme default.
    if (pSetPreferredAppMode) {
        pSetPreferredAppMode(g_initialAppMode);
        if (pFlushMenuThemes) pFlushMenuThemes();
    }
    if (g_hUxtheme) {
        FreeLibrary(g_hUxtheme);
        g_hUxtheme = nullptr;
    }
    pSetPreferredAppMode = nullptr;
    pFlushMenuThemes = nullptr;
    pAllowDarkModeForWindow = nullptr;
}
} // namespace DarkContextMenu

// -------------------------------------------------------
// Theme color helper functions
// When High Contrast is active, all colors are taken from the system palette
// so the flyout follows the user's chosen HC scheme (HC#1 white-on-black,
// HC#2 black-on-white, etc.) without any custom override.
// -------------------------------------------------------
COLORREF GetHeaderBgColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOW);
    return (g_Settings.theme == 1) ? RGB(20, 20, 20) : RGB(255, 255, 255);
}

COLORREF GetContentBgColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOW);
    return (g_Settings.theme == 1) ? RGB(20, 20, 20) : RGB(255, 255, 255);
}

COLORREF GetFooterBgColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_BTNFACE);
    return (g_Settings.theme == 1) ? RGB(30, 30, 30) : RGB(241, 245, 253);
}

COLORREF GetTextColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOWTEXT);
    return (g_Settings.theme == 1) ? RGB(100, 200, 255) : RGB(0, 0, 0);
}

COLORREF GetSecondaryTextColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOWTEXT);
    return (g_Settings.theme == 1) ? RGB(255, 255, 255) : RGB(110, 110, 110);
}

COLORREF GetLinkColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_HOTLIGHT);
    return (g_Settings.theme == 1) ? RGB(100, 200, 255) : RGB(14, 75, 184);
}

COLORREF GetRowSelectedColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_HIGHLIGHT);
    return (g_Settings.theme == 1) ? RGB(40, 40, 50) : RGB(228, 241, 252);
}

COLORREF GetRowHoverColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_HIGHLIGHT);
    return (g_Settings.theme == 1) ? RGB(35, 35, 45) : RGB(242, 247, 253);
}

COLORREF GetRowSelectedBorderColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOWFRAME);
    return (g_Settings.theme == 1) ? RGB(60, 80, 120) : RGB(174, 212, 243);
}

COLORREF GetRowHoverBorderColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOWFRAME);
    return (g_Settings.theme == 1) ? RGB(50, 70, 100) : RGB(216, 231, 248);
}

COLORREF GetNetworkNameColor() {
    if (IsHighContrastActive()) return GetSysColor(COLOR_WINDOWTEXT);
    return (g_Settings.theme == 1) ? RGB(100, 200, 255) : RGB(14, 75, 184);
}

// -------------------------------------------------------
// Structures
// -------------------------------------------------------
typedef struct {
    HWND     hWndFlyout;
    HANDLE   hWlanClient;
    HANDLE   hHotkeyThread;
    DWORD    dwHotkeyThreadId;
    volatile LONG refCount;
    volatile LONG isUninitializing;
    CRITICAL_SECTION csLock;
} ModContext;

typedef struct {
    WCHAR ssid[33];
    DOT11_SSID rawSsid;
    WCHAR profileName[WLAN_MAX_NAME_LENGTH];
    BOOL  isSecured;
    ULONG signalQuality;
    GUID  interfaceGuid;
    DOT11_BSS_TYPE dot11BssType;
    BOOL  hasProfile;
    BOOL  hasInternetAccess;
    DOT11_AUTH_ALGORITHM authAlgorithm;
    DOT11_CIPHER_ALGORITHM cipherAlgorithm;
    DOT11_MAC_ADDRESS bssid;
    BOOL  hasBssid;
    int   displaySuffix;
    ConnectionState connState;
    DWORD operationStartTime;  
} WifiNetworkItem;

typedef struct {
    HWND hWndNotify;
    GUID interfaceGuid;
    WCHAR ssid[33];
    DOT11_SSID rawSsid;
    WCHAR profileName[WLAN_MAX_NAME_LENGTH];
    WCHAR password[65];
    BOOL hasProfile;
    BOOL isSecured;     
    DOT11_BSS_TYPE dot11BssType;
    DOT11_AUTH_ALGORITHM authAlgorithm;
    DOT11_CIPHER_ALGORITHM cipherAlgorithm;
    DOT11_MAC_ADDRESS bssid;
    BOOL hasBssid;
    // Captured on the flyout (UI) thread in AskForPasswordAndConnect, where
    // g_hWndCheckboxConnect is guaranteed to still be alive. Reading the
    // checkbox from the worker thread instead (via a blocking, untimed
    // cross-thread SendMessageW while holding g_hConnectMutex) would return
    // 0/FALSE if the flyout had already been closed/destroyed by the time the
    // worker got here (g_hWndCheckboxConnect is cleared in WM_DESTROY), and
    // could stall unload if the UI thread is gone or not pumping.
    BOOL autoConnect;
} AsyncConnectContext;

// -------------------------------------------------------
// Windows version detection
// -------------------------------------------------------
// Defined next to InstallTrayInterceptionInternal(), its primary use site;
// forward-declared here (and reused by FindPrimaryTrayToolbar() further
// down) because DetectWindowsVersion() runs very early during Wh_ModInit
// and its diagnostic log benefits from the same RetroBar/ManagedShell
// detection. See the definition's comment for the full rationale.
static BOOL IsWindowOwnedByCurrentProcess(HWND hWnd);
// Enumerates to the Shell_TrayWnd owned by the current process, skipping
// same-named decoy windows created by shell replacements (RetroBar).
// Defined near InstallTrayInterceptionInternal(); forward-declared because
// FindPrimaryTrayToolbar() (which uses it) lives earlier in the file.
static HWND FindCurrentProcessTrayWnd();

static bool g_isWin11 = false;
static void DetectWindowsVersion() {
    OSVERSIONINFOEXW osvi = {};
    osvi.dwOSVersionInfoSize = sizeof(osvi);
    using RtlGetVersion_t = NTSTATUS(WINAPI*)(OSVERSIONINFOEXW*);
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (hNtdll) {
        auto fn = (RtlGetVersion_t)GetProcAddress(hNtdll, "RtlGetVersion");
        if (fn) fn(&osvi);
    }
    g_isWin11 = (osvi.dwMajorVersion == 10 && osvi.dwMinorVersion == 0 && osvi.dwBuildNumber >= 22000);
    Wh_Log(L"Detected %s (build %lu.%lu.%lu)", 
           g_isWin11 ? L"Windows 11" : L"Windows 10",
           osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber);
    if (g_isWin11) {
        HWND hTray    = FindWindowW(L"Shell_TrayWnd", NULL);
        HWND hNotify  = hTray   ? FindWindowExW(hTray,   NULL, L"TrayNotifyWnd",   NULL) : NULL;
        HWND hSysPager= hNotify ? FindWindowExW(hNotify, NULL, L"SysPager",        NULL) : NULL;
        HWND hToolbar = hSysPager? FindWindowExW(hSysPager,NULL,L"ToolbarWindow32", NULL) : NULL;
        if (hToolbar) {
            int btnCount = (int)SendMessageW(hToolbar, TB_BUTTONCOUNT, 0, 0);
            Wh_Log(L"Win11: Win10 legacy taskbar detected (ToolbarWindow32 found, %d buttons)", btnCount);
        } else if (hSysPager) {
            Wh_Log(L"Win11: SysPager found but no ToolbarWindow32 - partial legacy taskbar");
        } else if (hNotify) {
            Wh_Log(L"Win11: TrayNotifyWnd found but no SysPager - modern taskbar only");
        } else if (hTray && !IsWindowOwnedByCurrentProcess(hTray)) {
            // ManagedShell-based shell replacements (e.g. RetroBar) create
            // their own hidden window using the same "Shell_TrayWnd" class
            // name; distinguish that from a real (if unusual) Explorer state
            // purely for log clarity, no behavior change either way.
            Wh_Log(L"Win11: Shell_TrayWnd found but owned by another process "
                   L"(likely RetroBar or another shell replacement) - not Explorer's taskbar");
        } else if (hTray) {
            Wh_Log(L"Win11: Shell_TrayWnd found but no TrayNotifyWnd - unusual configuration");
        } else {
            Wh_Log(L"Win11: Shell_TrayWnd not found - taskbar not ready yet");
        }
        // Plain literal is enough here; this is purely an informational log
        // line, not a path used to load anything.
        static const WCHAR* kEpPniduiPath = L"C:\\Program Files\\ExplorerPatcher\\pnidui.dll";
        if (GetFileAttributesW(kEpPniduiPath) != INVALID_FILE_ATTRIBUTES) {
            Wh_Log(L"ExplorerPatcher detected: pnidui.dll found");
        } else {
            Wh_Log(L"ExplorerPatcher not detected");
        }
        WCHAR sysPniduiPath[MAX_PATH];
        GetSystemDirectoryW(sysPniduiPath, ARRAYSIZE(sysPniduiPath));
        StringCchCatW(sysPniduiPath, ARRAYSIZE(sysPniduiPath), L"\\pnidui.dll");
        if (GetFileAttributesW(sysPniduiPath) != INVALID_FILE_ATTRIBUTES) {
            Wh_Log(L"System pnidui.dll found");
        } else {
            Wh_Log(L"System pnidui.dll NOT found (Win11 24H2+ native)");
        }
    }
}

// -------------------------------------------------------
// Global variables
// -------------------------------------------------------
static ModContext g_Ctx        = {0};
static BOOL       g_Initialized = FALSE;
static BOOL       g_IsExplorerHost = FALSE;
// TRUE when the mod is loaded inside RetroBar.exe. RetroBar renders the
// notification area itself (WPF) instead of using Explorer's
// ToolbarWindow32, so it cannot be subclassed; see the RetroBarTray
// namespace below for the SendNotifyMessageW-based interception.
static BOOL       g_IsRetroBarHost = FALSE;
HWND g_hWndFlyout          = NULL;
HWND g_hWndButtonConnect   = NULL;
HWND g_hWndCheckboxConnect = NULL;
BOOL g_bListExpanded       = TRUE;
HFONT g_hFontButton        = NULL;
int g_ButtonConnectIsOwnerDraw = -1;

// Theme brushes cached by FlyoutWndProc's WM_CTLCOLOR*
// handlers. These used to be function-local statics: since they live in the
// mod image, each CreateSolidBrush() they made was leaked into explorer.exe
// for the rest of the session on every disable/re-enable or update, because
// nothing ever freed them. Hoisted to file scope so FreeCachedThemeBrushes()
// (called from Wh_ModUninit) can delete them all in one place.
static HBRUSH g_hBrPwdHideStaticDark   = NULL;
static HBRUSH g_hBrPwdHideStaticLight  = NULL;
static HBRUSH g_hBrPwdCheckboxStatic   = NULL;
static HBRUSH g_hBrPwdCheckboxStaticDark = NULL;
static HBRUSH g_hBrPwdLabelStatic      = NULL;
static HBRUSH g_hBrPwdEdit             = NULL;
static HBRUSH g_hBrPwdCheckboxBtn      = NULL;
static HBRUSH g_hBrPwdHideBtnDark      = NULL;
static HBRUSH g_hBrPwdHideBtnLight     = NULL;
static HBRUSH g_hBrPwdOkCancelBtn      = NULL;
// The password dialog's font: created once per dialog instance in WM_CREATE
// and shared by every control in it via WM_SETFONT, but never deleted -
// tracked here so WM_DESTROY can free it per-dialog instead of leaking one
// font handle per password prompt.

static HBRUSH g_hBrFlyoutCheckboxStatic     = NULL;
static COLORREF g_lastFlyoutChkBg           = (COLORREF)-1;
static HBRUSH g_hBrFlyoutCheckboxStaticDark = NULL;
static COLORREF g_lastFlyoutChkBgDark       = (COLORREF)-1;
static HBRUSH g_hBrFlyoutLabelStatic        = NULL;
static COLORREF g_lastFlyoutLabelBg         = (COLORREF)-1;
static HBRUSH g_hBrFlyoutCheckboxBtn        = NULL;
static COLORREF g_lastFlyoutChkBtnBg        = (COLORREF)-1;
static HBRUSH g_hBrFlyoutCheckboxBtnDark    = NULL;
static COLORREF g_lastFlyoutChkBtnBgDark    = (COLORREF)-1;

// Deletes every theme brush cached above and resets their "last color" state.
// Called once from Wh_ModUninit(); safe to call on brushes that were never
// created (DeleteObject(NULL) style guards below skip those).
static void FreeCachedThemeBrushes() {
    HBRUSH* brushes[] = {
        &g_hBrPwdHideStaticDark, &g_hBrPwdHideStaticLight, &g_hBrPwdCheckboxStatic,
        &g_hBrPwdCheckboxStaticDark, &g_hBrPwdLabelStatic, &g_hBrPwdEdit,
        &g_hBrPwdCheckboxBtn, &g_hBrPwdHideBtnDark, &g_hBrPwdHideBtnLight,
        &g_hBrPwdOkCancelBtn, &g_hBrFlyoutCheckboxStatic, &g_hBrFlyoutCheckboxStaticDark,
        &g_hBrFlyoutLabelStatic, &g_hBrFlyoutCheckboxBtn, &g_hBrFlyoutCheckboxBtnDark,
    };
    for (HBRUSH* pb : brushes) {
        if (*pb) { DeleteObject(*pb); *pb = NULL; }
    }
    g_lastFlyoutChkBg = g_lastFlyoutChkBgDark = g_lastFlyoutLabelBg =
        g_lastFlyoutChkBtnBg = g_lastFlyoutChkBtnBgDark = (COLORREF)-1;
}

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_TRANSITIONS_FORCEDISABLED
#define DWMWA_TRANSITIONS_FORCEDISABLED 3
#endif

static BOOL g_IsHoveringConnectButton = FALSE;

void ApplyNativeControlsTheme() {
    // In High Contrast mode, use "" (empty string) as the theme name so
    // native controls fall back to the system color palette instead of
    // picking up the visual-styles dark/light theme.
    BOOL hc = IsHighContrastActive();
    LPCWSTR themeName = hc ? L"" : ((g_Settings.theme == 1) ? L"DarkMode_Explorer" : L"Explorer");
    
    if (g_hWndFlyout && IsWindow(g_hWndFlyout)) {
        SetWindowTheme(g_hWndFlyout, themeName, NULL);
        BOOL useDark = hc ? FALSE : (g_Settings.theme == 1);
        DwmSetWindowAttribute(g_hWndFlyout, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark, sizeof(useDark));
        SetWindowPos(g_hWndFlyout, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED|SWP_NOACTIVATE);
    }
    
    if (g_hWndCheckboxConnect && IsWindow(g_hWndCheckboxConnect))
        SetWindowTheme(g_hWndCheckboxConnect, themeName, NULL);
    if (g_hWndButtonConnect && IsWindow(g_hWndButtonConnect)) {
        SetWindowTheme(g_hWndButtonConnect, hc ? L"" : ((g_Settings.theme == 1) ? L"DarkMode_Explorer" : L"Explorer"), NULL);
    }
}

HFONT g_hFontNormal    = NULL;
HFONT g_hFontBold      = NULL;
HFONT g_hFontUnderline = NULL;
HFONT g_hFontCheckbox  = NULL;
HFONT g_hFontArrow     = NULL;
static HFONT g_hFontCharmsTitle   = NULL;
static HFONT g_hFontCharmsSection = NULL;
// Non-ClearType twins used only while the Charms pane is actively sliding.
// ClearType's LCD sub-pixel fringing is tuned for static text; animating it
// with 1px GDI steps makes the fringe colors flicker frame to frame, which
// reads as the text "trembling" - most visible during the long, slow tail
// of the ease-out. Grayscale-AA text has no color fringe to flicker, so it
// stays visually smooth at low speed. Swap back to the crisp ClearType
// fonts the moment the slide finishes.
static HFONT g_hFontCharmsTitleAA   = NULL;
static HFONT g_hFontCharmsSectionAA = NULL;
HFONT g_hFontCharmsNormal    = NULL;
HFONT g_hFontCharmsExpanded    = NULL;  // "Connect automatically" label
HFONT g_hFontCharmsExpandedBtn = NULL;  // Connect/Cancel/Disconnect labels
HFONT g_hFontCharmsLight       = NULL;  // connected name / "Connected" labels
HFONT g_hFontCharmsLightAA       = NULL;  // AA twin used while sliding
HFONT g_hFontCharmsConnectedAA   = NULL;  // AA twin used while sliding
HFONT g_hFontCharmsConnectedWifiAA = NULL;  // AA twin used while sliding
HFONT g_hFontCharmsPwLabel     = NULL;  // "Enter the network security key"
HFONT g_hFontCharmsConnected   = NULL;  // dedicated "Connected" label font
HFONT g_hFontCharmsConnectedWifi = NULL;  // "Connected" label font (Wi-Fi list)
static HFONT g_hFontCharmsBold      = NULL;
static HFONT g_hFontCharmsNormalAA  = NULL;
static HFONT g_hFontCharmsBoldAA    = NULL;
// Dedicated fonts for the "View Connection Settings" link so its size and
// family can be tuned independently of the body text (see CreateGlobalFonts).
static HFONT g_hFontCharmsLink      = NULL;
static HFONT g_hFontCharmsLinkAA    = NULL;
WifiNetworkItem g_NetworkList[50];

BOOL g_IsHoveringLink         = FALSE;
BOOL g_IsHoveringRefresh      = FALSE;
BOOL g_IsHoveringArrow        = FALSE;
int  g_ScrollPos              = 0;
int  g_SelectedRowIndex       = -1;
int  g_HoveredRowIndex        = -1;
int  g_KeyboardSelectedIndex  = -1;
int  g_ContextMenuTargetIndex = -1;
RECT g_rcRefreshButton = { 0 };
RECT g_rcArrowButton   = { 0 };
RECT g_rcCheckboxLabel = { 0 };
BOOL g_bShowCheckboxLabel = FALSE;
HICON g_hIconDisconnected = NULL;
HICON g_hIconAvailable = NULL;

int   g_PendingConnectIndex = -1;
HWND  g_hTooltip = NULL;
UINT_PTR g_RefreshTimer = 0;
UINT_PTR g_TimeoutTimer = 0;
// Persistent off-screen buffer for WM_PAINT, recreated only when the size
// changes (normally never, since the flyout has a fixed WINDOW_WIDTH/HEIGHT).
// Avoids a CreateCompatibleDC/CreateCompatibleBitmap pair on every repaint.
static HDC     g_hdcMemPaint = NULL;
static HBITMAP g_hbmMemPaint = NULL;
static int     g_memPaintWidth  = 0;
static int     g_memPaintHeight = 0;
HWND G_hSubclassedToolbar = nullptr;
static BYTE* g_pniduiBase = NULL;
static BYTE* g_pniduiEnd  = NULL;
// RAII deleter for HANDLE, used below for the connect mutex.
struct HandleDeleter {
    void operator()(HANDLE h) const {
        if (h && h != INVALID_HANDLE_VALUE) CloseHandle(h);
    }
};
using WinHandle = std::unique_ptr<std::remove_pointer<HANDLE>::type, HandleDeleter>;

// Small COM smart pointer for API out-parameters.  Keep ownership explicit for
// globals that deliberately outlive a scope; local COM interfaces should use
// this type so every early return and failed intermediate call releases them.
template <typename T>
class ComPtr {
public:
    ComPtr() noexcept = default;
    explicit ComPtr(T* value) noexcept : value_(value) {}
    ~ComPtr() { reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& other) noexcept : value_(other.detach()) {}
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) reset(other.detach());
        return *this;
    }
    T* get() const noexcept { return value_; }
    T** put() noexcept { reset(); return &value_; }
    T* detach() noexcept { T* value = value_; value_ = nullptr; return value; }
    void reset(T* value = nullptr) noexcept {
        if (value_) value_->Release();
        value_ = value;
    }
    T* operator->() const noexcept { return value_; }
    explicit operator bool() const noexcept { return value_ != nullptr; }
private:
    T* value_ = nullptr;
};

struct WlanMemoryDeleter {
    void operator()(void* value) const noexcept { if (value) WlanFreeMemory(value); }
};
template <typename T>
using WlanMemoryPtr = std::unique_ptr<T, WlanMemoryDeleter>;

// ----------------------------------------------------------------------------
// Small RAII helpers
// ----------------------------------------------------------------------------

// CRITICAL_SECTION guard with an explicit unlock() for the spots where the
// lock must be dropped before continuing (e.g. before ShowWindow, whose
// activation change must not run under the lock). Using the guard means the
// many early-return paths in ToggleFlyoutWindow can no longer forget to
// leave the lock, and the lock is released even if an exception unwinds.
struct CsGuard {
    CRITICAL_SECTION& cs_;
    BOOL owned_;
    explicit CsGuard(CRITICAL_SECTION& cs) : cs_(cs), owned_(TRUE) {
        EnterCriticalSection(&cs_);
    }
    ~CsGuard() {
        if (owned_) LeaveCriticalSection(&cs_);
    }
    CsGuard(const CsGuard&) = delete;
    CsGuard& operator=(const CsGuard&) = delete;
    void unlock() {
        if (owned_) {
            LeaveCriticalSection(&cs_);
            owned_ = FALSE;
        }
    }
};

// GetDC/ReleaseDC guard.
struct DcGuard {
    HWND hwnd_ = NULL;
    HDC hdc_ = NULL;
    explicit DcGuard(HWND hwnd) : hwnd_(hwnd), hdc_(GetDC(hwnd)) {}
    ~DcGuard() {
        if (hdc_) ReleaseDC(hwnd_, hdc_);
    }
    DcGuard(const DcGuard&) = delete;
    DcGuard& operator=(const DcGuard&) = delete;
    operator HDC() const { return hdc_; }
};

static WinHandle g_hConnectMutex;
static HMODULE g_hGdiPlus = NULL;
static ULONG_PTR g_gdiplusToken = 0;
static void* g_pBitmapNetLocHome   = NULL;  // GDI+ cache for bicubic draw
static void* g_pBitmapNetLocPublic = NULL;
static void* g_pBitmapNetLocWork   = NULL;

// Ethernet status variables
static BOOL  g_EthernetConnected = FALSE;
static WCHAR g_EthernetNetworkName[64] = {0};
static BOOL  g_EthernetHasInternet = FALSE;
static GUID  g_EthernetAdapterGuid = {0};
static BOOL  g_HasEthernetAdapterGuid = FALSE;

struct NetworkStateSnapshot {
    int networkCount;
    WifiNetworkItem networks[50];
    BOOL ethernetConnected;
    BOOL hasWifiAdapter;
    WCHAR ethernetNetworkName[64];
    BOOL ethernetHasInternet;
    GUID ethernetAdapterGuid;
    BOOL hasEthernetAdapterGuid;
    int currentNetworkCategory;
    int lastReliableNetworkCategory;
    DWORD lastReliableNetworkCategoryTick;
};

static void CaptureNetworkState(NetworkStateSnapshot* snapshot) {
    if (!snapshot)
        return;

    ZeroMemory(snapshot, sizeof(*snapshot));
    snapshot->currentNetworkCategory = -1;
    snapshot->lastReliableNetworkCategory = -1;

    EnterCriticalSection(&g_Ctx.csLock);
    int count = g_NetworkCount;
    if (count < 0)
        count = 0;
    if (count > (int)ARRAYSIZE(snapshot->networks))
        count = (int)ARRAYSIZE(snapshot->networks);

    snapshot->networkCount = count;
    if (count > 0)
        CopyMemory(snapshot->networks, g_NetworkList,
                   sizeof(WifiNetworkItem) * count);
    snapshot->ethernetConnected = g_EthernetConnected;
    snapshot->hasWifiAdapter = g_CharmsHasWifiAdapter;
    StringCchCopyW(snapshot->ethernetNetworkName,
                   ARRAYSIZE(snapshot->ethernetNetworkName),
                   g_EthernetNetworkName);
    snapshot->ethernetHasInternet = g_EthernetHasInternet;
    snapshot->ethernetAdapterGuid = g_EthernetAdapterGuid;
    snapshot->hasEthernetAdapterGuid = g_HasEthernetAdapterGuid;
    snapshot->currentNetworkCategory = g_CurrentNetworkCategory;
    snapshot->lastReliableNetworkCategory = g_LastReliableNetworkCategory;
    snapshot->lastReliableNetworkCategoryTick = g_LastReliableNetworkCategoryTick;
    LeaveCriticalSection(&g_Ctx.csLock);
}

static int GetNetworkCountSafe() {
    int count = 0;
    EnterCriticalSection(&g_Ctx.csLock);
    count = g_NetworkCount;
    LeaveCriticalSection(&g_Ctx.csLock);
    return count;
}




typedef int (WINAPI *GdipCreateBitmapFromHICONFunc)(HICON, void**);
typedef int (WINAPI *GdipSetInterpolationModeFunc)(void*, int);
typedef int (WINAPI *GdipDrawImageRectIFunc)(void*, void*, int, int, int, int);
typedef int (WINAPI *GdipDeleteGraphicsFunc)(void*);
typedef int (WINAPI *GdipCreateBitmapFromScan0Func)(int, int, int, int, const void*, void**);
typedef int (WINAPI *GdipGetImageGraphicsContextFunc)(void*, void**);
typedef int (WINAPI *GdipSetPixelOffsetModeFunc)(void*, int);
typedef int (WINAPI *GdipGraphicsClearFunc)(void*, unsigned int);
typedef int (WINAPI *GdipCreateHBITMAPFromBitmapFunc)(void*, HBITMAP*, unsigned int);
typedef int (WINAPI *GdipDisposeImageFunc)(void*);
typedef int (WINAPI *GdipCreateBitmapFromStreamFunc)(IStream*, void**);
typedef int (WINAPI *GdipCreateHICONFromBitmapFunc)(void*, HICON*);

static GdipCreateBitmapFromHICONFunc pGdipCreateBitmapFromHICON = NULL;
static GdipSetInterpolationModeFunc pGdipSetInterpolationMode = NULL;
static GdipDrawImageRectIFunc pGdipDrawImageRectI = NULL;
static GdipDeleteGraphicsFunc pGdipDeleteGraphics = NULL;
static GdipCreateBitmapFromScan0Func pGdipCreateBitmapFromScan0 = NULL;
static GdipGetImageGraphicsContextFunc pGdipGetImageGraphicsContext = NULL;
static GdipSetPixelOffsetModeFunc pGdipSetPixelOffsetMode = NULL;
static GdipGraphicsClearFunc pGdipGraphicsClear = NULL;
static GdipCreateHBITMAPFromBitmapFunc pGdipCreateHBITMAPFromBitmap = NULL;
static GdipDisposeImageFunc pGdipDisposeImage = NULL;
static GdipCreateBitmapFromStreamFunc pGdipCreateBitmapFromStream = NULL;
static GdipCreateHICONFromBitmapFunc pGdipCreateHICONFromBitmap = NULL;

static BOOL g_inPasswordPrompt = FALSE;
LRESULT CALLBACK ToolbarWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR uIdSubclass);
static WCHAR g_TooltipBuffer[1024] = {0};
// -------------------------------------------------------
// Localization
// -------------------------------------------------------
typedef enum {
    STR_CURRENT_CONNECTED,
    STR_INTERNET_ACCESS,
    STR_WIFI_HEADER,
    STR_CONNECTED_TEXT,
    STR_OPEN_SHARING_CENTER,
    STR_BTN_CONNECT,
    STR_BTN_DISCONNECT,
    STR_CTX_CONNECT,
    STR_CTX_DISCONNECT,
    STR_CTX_STATUS,
    STR_CTX_PROPERTIES,
    STR_NO_CONNECTIONS,
    STR_CONNECTIONS_AVAILABLE,
    STR_CHK_CONNECT_AUTO,
    STR_PWD_TITLE,
    STR_PWD_INSTRUCTIONS,
    STR_PWD_LABEL,
    STR_PWD_HIDE_CHARS,
    STR_PWD_OK,
    STR_PWD_CANCEL,
    STR_PWD_FAILED_TITLE,
    STR_PWD_FAILED_WRONG,
    STR_PWD_CONNECTION_FAILED,
    STR_NETWORK_PRIVACY_FMT,
    STR_SECURITY_TYPE,
    STR_SIGNAL_STRENGTH,
    STR_RADIO_TYPE,
    STR_SIG_EXCELLENT,
    STR_SIG_GOOD,
    STR_SIG_FAIR,
    STR_SIG_POOR,
    STR_SIG_NONE,
    STR_CONNECTING,
    STR_DISCONNECTING,
    STR_STATUS_CONNECTED,
    STR_STATUS_CONNECTING,
    STR_STATUS_NOT_CONNECTED,
    STR_ERROR_TITLE,
    STR_PROFILE_SAVE_FAILED,
    STR_CONNECTION_ERROR,
    STR_TIMEOUT_ERROR,
    STR_CONNECTION_TIMEOUT_MSG,
    STR_PWD_EMPTY,
    STR_TRAY_TROUBLESHOOT,
    STR_TRAY_NETWORK_SETTINGS,
    STR_HIDDEN_NETWORK,
    STR_HIDDEN_PROFILE_REQUIRED,
    STR_ENTERPRISE_PROFILE_REQUIRED,
    STR_SECURITY_OPEN,
    STR_SECURITY_SECURED,
    STR_REVEAL_PASSWORD_NAME,
    STR_WIFI_RADIO_ERROR,
    STR_COUNT
} LocaleStringId;

typedef struct {
    LANGID langId;
    const WCHAR* strings[STR_COUNT];
} LocalePack;

static const LocalePack g_Locales[] = {
    { 0x0409, {
        L"Currently connected to:",
        L"Internet access",
        L"Wireless Network Connection",
        L"Connected",
        L"Open Network and Sharing Center",
        L"Connect",
        L"Disconnect",
        L"Connect",
        L"Disconnect",
        L"Status",
        L"Properties",
        L"Not connected",
        L"Connections are available",
        L"Connect automatically",
        L"Connect to a Network",
        L"Type the network security key",
        L"Security key:",
        L"Hide characters",
        L"OK",
        L"Cancel",
        L"Connection Failed",
        L"The network security key isn't correct. Please try again.",
        L"Failed to connect to %s",
        L"Network %d",
        L"Security type:",
        L"Signal strength:",
        L"Radio type:",
        L"Excellent",
        L"Good",
        L"Fair",
        L"Poor",
        L"No signal",
        L"Connecting...",
        L"Disconnecting...",
        L"Status: Connected",
        L"Status: Connecting...",
        L"Status: Not connected",
        L"Error",
        L"Unable to save network profile (code: %lu)",
        L"Connection error (code: %lu)",
        L"Connection timed out",
        L"The connection attempt timed out. The network may be out of range.",
        L"Please enter a network security key.",
        L"Troubleshoot problems",
        L"Open Network and Sharing Center",
        L"Hidden network",
        L"This hidden network needs a saved Windows profile.",
        L"Configure this enterprise network in Windows Settings first.",
        L"Open",
        L"Secured",
        L"Show password (press and hold)",
        L"Could not change all Wi-Fi radios. Check the hardware switch, permissions and Windows settings.",
    }},
    { 0x0410, {
        L"Attualmente connesso a:",
        L"Accesso a Internet",
        L"Connessione rete wireless",
        L"Connesso",
        L"Apri Centro connessioni di rete e condivisione",
        L"Connetti",
        L"Disconnetti",
        L"Connetti",
        L"Disconnetti",
        L"Stato",
        L"Propriet\u00E0",
        L"Non connesso",
        L"Connessioni disponibili",
        L"Connetti automaticamente",
        L"Connetti a una rete",
        L"Digitare la chiave di sicurezza di rete",
        L"Chiave di sicurezza:",
        L"Nascondi caratteri",
        L"OK",
        L"Annulla",
        L"Impossibile connettersi",
        L"La chiave di sicurezza di rete non \u00E8 corretta. Riprova.",
        L"Connessione a %s fallita",
        L"Rete %d",
        L"Tipo di sicurezza:",
        L"Potenza segnale:",
        L"Tipo di radio:",
        L"Eccellente",
        L"Buona",
        L"Sufficiente",
        L"Scarsa",
        L"Nessun segnale",
        L"Connessione in corso...",
        L"Disconnessione in corso...",
        L"Stato: Connesso",
        L"Stato: Connessione in corso...",
        L"Stato: Non connesso",
        L"Errore",
        L"Impossibile salvare il profilo di rete (codice: %lu)",
        L"Errore di connessione (codice: %lu)",
        L"Timeout durante la connessione",
        L"Il tentativo di connessione \u00E8 scaduto. La rete potrebbe essere fuori portata.",
        L"Inserire una chiave di sicurezza di rete.",
        L"Risoluzione problemi",
        L"Apri Centro connessioni di rete e condivisione",
        L"Rete nascosta",
        L"Questa rete nascosta richiede un profilo Windows salvato.",
        L"Configura prima questa rete aziendale nelle Impostazioni di Windows.",
        L"Aperta",
        L"Protetta",
        L"Mostra password (tieni premuto)",
        L"Impossibile modificare tutte le radio Wi-Fi. Verifica il blocco hardware, i permessi e le impostazioni di Windows.",
    }},
    { 0x040A, {
        L"Conectado actualmente a:",
        L"Acceso a Internet",
        L"Conexi\u00F3n de red inal\u00E1mbrica",
        L"Conectado",
        L"Abrir el Centro de redes y recursos compartidos",
        L"Conectar",
        L"Desconectar",
        L"Conectar",
        L"Desconectar",
        L"Estado",
        L"Propiedades",
        L"No conectado",
        L"Hay conexiones disponibles",
        L"Conectar autom\u00E1ticamente",
        L"Conectarse a una red",
        L"Escriba la clave de seguridad de red",
        L"Clave de seguridad:",
        L"Ocultar caracteres",
        L"Aceptar",
        L"Cancelar",
        L"Error de conexi\u00F3n",
        L"La clave de seguridad de red no es correcta. Vuelva a intentarlo.",
        L"No se pudo conectar a %s",
        L"Red %d",
        L"Tipo de seguridad:",
        L"Intensidad de la se\u00F1al:",
        L"Tipo de radio:",
        L"Excelente",
        L"Buena",
        L"Aceptable",
        L"Baja",
        L"Sin se\u00F1al",
        L"Conectando...",
        L"Desconectando...",
        L"Estado: Conectado",
        L"Estado: Conectando...",
        L"Estado: No conectado",
        L"Error",
        L"No se pudo guardar el perfil de red (c\u00F3digo: %lu)",
        L"Error de conexi\u00F3n (c\u00F3digo: %lu)",
        L"Tiempo de conexi\u00F3n agotado",
        L"Se agot\u00F3 el tiempo de espera de la conexi\u00F3n. Puede que la red est\u00E9 fuera de alcance.",
        L"Escriba una clave de seguridad de red.",
        L"Solucionar problemas",
        L"Abrir el Centro de redes y recursos compartidos",
        L"Red oculta",
        L"Esta red oculta requiere un perfil de Windows guardado.",
        L"Configura primero esta red empresarial en Configuración de Windows.",
        L"Abierta",
        L"Protegida",
        L"Mostrar contraseña (mantener pulsado)",
        L"No se pudieron cambiar todas las radios Wi-Fi. Comprueba el interruptor físico, los permisos y la configuración de Windows.",
    }},
    { 0x040C, {
        L"Connect\u00E9 actuellement \u00E0 :",
        L"Acc\u00E8s Internet",
        L"Connexion r\u00E9seau sans fil",
        L"Connect\u00E9",
        L"Ouvrir le Centre R\u00E9seau et partage",
        L"Connecter",
        L"D\u00E9connecter",
        L"Connecter",
        L"D\u00E9connecter",
        L"\u00C9tat",
        L"Propri\u00E9t\u00E9s",
        L"Non connect\u00E9",
        L"Des connexions sont disponibles",
        L"Connexion automatique",
        L"Se connecter \u00E0 un r\u00E9seau",
        L"Entrez la cl\u00E9 de s\u00E9curit\u00E9 r\u00E9seau",
        L"Cl\u00E9 de s\u00E9curit\u00E9 :",
        L"Masquer les caract\u00E8res",
        L"OK",
        L"Annuler",
        L"\u00C9chec de la connexion",
        L"La cl\u00E9 de s\u00E9curit\u00E9 r\u00E9seau est incorrecte. Veuillez r\u00E9essayer.",
        L"Impossible de se connecter \u00E0 %s",
        L"R\u00E9seau %d",
        L"Type de s\u00E9curit\u00E9 :",
        L"Intensit\u00E9 du signal :",
        L"Type de r\u00E9seau radio :",
        L"Excellent",
        L"Bon",
        L"Correct",
        L"Faible",
        L"Aucun signal",
        L"Connexion en cours...",
        L"D\u00E9connexion en cours...",
        L"\u00C9tat : Connect\u00E9",
        L"\u00C9tat : Connexion en cours...",
        L"\u00C9tat : Non connect\u00E9",
        L"Erreur",
        L"Impossible d'enregistrer le profil r\u00E9seau (code : %lu)",
        L"Erreur de connexion (code : %lu)",
        L"D\u00E9lai de connexion d\u00E9pass\u00E9",
        L"La tentative de connexion a expir\u00E9. Le r\u00E9seau est peut-\u00EAtre hors de port\u00E9e.",
        L"Veuillez entrer une cl\u00E9 de s\u00E9curit\u00E9 r\u00E9seau.",
        L"R\u00E9soudre les probl\u00E8mes",
        L"Ouvrir le Centre R\u00E9seau et partage",
        L"Réseau masqué",
        L"Ce réseau masqué nécessite un profil Windows enregistré.",
        L"Configurez d’abord ce réseau d’entreprise dans les paramètres Windows.",
        L"Ouvert",
        L"Sécurisé",
        L"Afficher le mot de passe (maintenir appuyé)",
        L"Impossible de modifier toutes les radios Wi-Fi. Vérifiez l’interrupteur matériel, les autorisations et les paramètres Windows.",
    }},
    { 0x0419, {
        L"\u0422\u0435\u043A\u0443\u0449\u0435\u0435 \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u0435:",
        L"\u0414\u043E\u0441\u0442\u0443\u043F \u0432 \u0418\u043D\u0442\u0435\u0440\u043D\u0435\u0442",
        L"\u0411\u0435\u0441\u043F\u0440\u043E\u0432\u043E\u0434\u043D\u0430\u044F \u0441\u0435\u0442\u044C",
        L"\u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u043E",
        L"\u0426\u0435\u043D\u0442\u0440 \u0441\u0435\u0442\u0435\u0439 \u0438 \u043E\u0431\u0449\u0435\u0433\u043E \u0434\u043E\u0441\u0442\u0443\u043F\u0430",
        L"\u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0438\u0442\u044C",
        L"\u041E\u0442\u043A\u043B\u044E\u0447\u0438\u0442\u044C",
        L"\u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0438\u0442\u044C",
        L"\u041E\u0442\u043A\u043B\u044E\u0447\u0438\u0442\u044C",
        L"\u0421\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435",
        L"\u0421\u0432\u043E\u0439\u0441\u0442\u0432\u0430",
        L"\u041D\u0435 \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u043E",
        L"\u0414\u043E\u0441\u0442\u0443\u043F\u043D\u044B\u0435 \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u044F",
        L"\u0410\u0432\u0442\u043E\u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u0435",
        L"\u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0438\u0442\u044C\u0441\u044F \u043A \u0441\u0435\u0442\u0438",
        L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u043A\u043B\u044E\u0447 \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438",
        L"\u041A\u043B\u044E\u0447 \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438:",
        L"\u0421\u043A\u0440\u044B\u0442\u044C \u0441\u0438\u043C\u0432\u043E\u043B\u044B",
        L"\u041E\u041A",
        L"\u041E\u0442\u043C\u0435\u043D\u0430",
        L"\u041E\u0448\u0438\u0431\u043A\u0430 \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u044F",
        L"\u041D\u0435\u0432\u0435\u0440\u043D\u044B\u0439 \u043A\u043B\u044E\u0447. \u041F\u043E\u043F\u0440\u043E\u0431\u0443\u0439\u0442\u0435 \u0435\u0449\u0435 \u0440\u0430\u0437.",
        L"\u041D\u0435 \u0443\u0434\u0430\u043B\u043E\u0441\u044C \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0438\u0442\u044C\u0441\u044F \u043A %s",
        L"\u0421\u0435\u0442\u044C %d",
        L"\u0422\u0438\u043F \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438:",
        L"\u0423\u0440\u043E\u0432\u0435\u043D\u044C \u0441\u0438\u0433\u043D\u0430\u043B\u0430:",
        L"\u0422\u0438\u043F \u0440\u0430\u0434\u0438\u043E:",
        L"\u041E\u0442\u043B\u0438\u0447\u043D\u044B\u0439",
        L"\u0425\u043E\u0440\u043E\u0448\u0438\u0439",
        L"\u0421\u0440\u0435\u0434\u043D\u0438\u0439",
        L"\u0421\u043B\u0430\u0431\u044B\u0439",
        L"\u041D\u0435\u0442 \u0441\u0438\u0433\u043D\u0430\u043B\u0430",
        L"\u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u0435...",
        L"\u041E\u0442\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u0435...",
        L"\u0421\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435: \u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u043E",
        L"\u0421\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435: \u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u0435...",
        L"\u0421\u043E\u0441\u0442\u043E\u044F\u043D\u0438\u0435: \u041D\u0435 \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u043E",
        L"\u041E\u0448\u0438\u0431\u043A\u0430",
        L"\u041E\u0448\u0438\u0431\u043A\u0430 \u0441\u043E\u0445\u0440\u0430\u043D\u0435\u043D\u0438\u044F \u043F\u0440\u043E\u0444\u0438\u043B\u044F (\u043A\u043E\u0434: %lu)",
        L"\u041E\u0448\u0438\u0431\u043A\u0430 \u043F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u044F (\u043A\u043E\u0434: %lu)",
        L"\u0412\u0440\u0435\u043C\u044F \u043E\u0436\u0438\u0434\u0430\u043D\u0438\u044F \u0438\u0441\u0442\u0435\u043A\u043B\u043E",
        L"\u041F\u043E\u0434\u043A\u043B\u044E\u0447\u0435\u043D\u0438\u0435 \u043D\u0435 \u0443\u0434\u0430\u043B\u043E\u0441\u044C. \u0421\u0435\u0442\u044C \u0432\u043D\u0435 \u0437\u043E\u043D\u044B \u0434\u0435\u0439\u0441\u0442\u0432\u0438\u044F.",
        L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u043A\u043B\u044E\u0447 \u0431\u0435\u0437\u043E\u043F\u0430\u0441\u043D\u043E\u0441\u0442\u0438.",
        L"\u0423\u0441\u0442\u0440\u0430\u043D\u0435\u043D\u0438\u0435 \u043D\u0435\u043F\u043E\u043B\u0430\u0434\u043E\u043A",
        L"\u0426\u0435\u043D\u0442\u0440 \u0441\u0435\u0442\u0435\u0439 \u0438 \u043E\u0431\u0449\u0435\u0433\u043E \u0434\u043E\u0441\u0442\u0443\u043F\u0430",
        L"Скрытая сеть",
        L"Для этой скрытой сети требуется сохранённый профиль Windows.",
        L"Сначала настройте эту корпоративную сеть в параметрах Windows.",
        L"Открытая",
        L"Защищённая",
        L"Показать пароль (нажмите и удерживайте)",
        L"Не удалось изменить состояние всех радиомодулей Wi-Fi. Проверьте аппаратный переключатель, разрешения и параметры Windows.",
    }},
    { 0x0407, {
        L"Verbunden mit:",
        L"Internetzugriff",
        L"WLAN-Verbindung",
        L"Verbunden",
        L"Netzwerkcenter \u00F6ffnen",
        L"Verbinden",
        L"Trennen",
        L"Verbinden",
        L"Trennen",
        L"Status",
        L"Eigenschaften",
        L"Nicht verbunden",
        L"Verbindungen verf\u00FCgbar",
        L"Automatisch verbinden",
        L"Netzwerk verbinden",
        L"Sicherheitsschl\u00FCssel eingeben:",
        L"Schl\u00FCssel:",
        L"Verstecken",
        L"OK",
        L"Abbrechen",
        L"Fehler",
        L"Falscher Schl\u00FCssel. Versuche neu.",
        L"Verbindung zu %s fehlgeschlagen",
        L"Netzwerk %d",
        L"Sicherheit:",
        L"Signal:",
        L"Funktyp:",
        L"Exzellent",
        L"Gut",
        L"Mittel",
        L"Schwach",
        L"Kein Signal",
        L"Verbinde...",
        L"Trenne...",
        L"Status: Verbunden",
        L"Status: Verbinde...",
        L"Status: Nicht verbunden",
        L"Fehler",
        L"Profil speichern fehlgeschlagen (Code: %lu)",
        L"Verbindungsfehler (Code: %lu)",
        L"Zeit\u00FCberschreitung",
        L"Verbindungsversuch abgebrochen. Netzwerk au\u00DFer Reichweite.",
        L"Bitte Sicherheitsschl\u00FCssel eingeben.",
        L"Problembehandlung",
        L"Netzwerkcenter \u00F6ffnen",
        L"Ausgeblendetes Netzwerk",
        L"Für dieses ausgeblendete Netzwerk ist ein gespeichertes Windows-Profil erforderlich.",
        L"Richten Sie dieses Unternehmensnetzwerk zuerst in den Windows-Einstellungen ein.",
        L"Offen",
        L"Gesichert",
        L"Kennwort anzeigen (gedrückt halten)",
        L"Nicht alle WLAN-Funkmodule konnten geändert werden. Überprüfen Sie den Hardware-Schalter, die Berechtigungen und die Windows-Einstellungen.",
    }},
    { 0x0816, {
        L"Ligado a:",
        L"Acesso \u00E0 Internet",
        L"Rede Wi-Fi",
        L"Ligado",
        L"Abrir Centro de Rede",
        L"Ligar",
        L"Desligar",
        L"Ligar",
        L"Desligar",
        L"Estado",
        L"Propriedades",
        L"N\u00E3o ligado",
        L"Liga\u00E7\u00F5es dispon\u00EDveis",
        L"Ligar automaticamente",
        L"Ligar \u00E0 Rede",
        L"Digite a chave de seguran\u00E7a:",
        L"Chave:",
        L"Ocultar",
        L"OK",
        L"Cancelar",
        L"Falha",
        L"Chave errada. Tente novamente.",
        L"Falha ao ligar a %s",
        L"Rede %d",
        L"Seguran\u00E7a:",
        L"Sinal:",
        L"Tipo r\u00E1dio:",
        L"Excelente",
        L"Bom",
        L"Razo\u00E1vel",
        L"Fraco",
        L"Sem sinal",
        L"A ligar...",
        L"A desligar...",
        L"Estado: Ligado",
        L"Estado: A ligar...",
        L"Estado: N\u00E3o ligado",
        L"Erro",
        L"Falha ao guardar perfil (C\u00F3digo: %lu)",
        L"Erro de liga\u00E7\u00E3o (C\u00F3digo: %lu)",
        L"Tempo excedido",
        L"Tentativa expirou. Rede fora de alcance.",
        L"Insira a chave de seguran\u00E7a.",
        L"Resolver problemas",
        L"Abrir Centro de Rede",
        L"Rede oculta",
        L"Esta rede oculta requer um perfil do Windows guardado.",
        L"Configure primeiro esta rede empresarial nas Definições do Windows.",
        L"Aberta",
        L"Protegida",
        L"Mostrar palavra-passe (manter premido)",
        L"Não foi possível alterar todos os rádios Wi-Fi. Verifique o interruptor físico, as permissões e as definições do Windows.",
    }},
    { 0x0415, {
        L"Obecnie połączono z:",
        L"Dostęp do Internetu",
        L"Sieć bezprzewodowa",
        L"Połączono",
        L"Otwórz Centrum sieci i udostępniania",
        L"Połącz",
        L"Rozłącz",
        L"Połącz",
        L"Rozłącz",
        L"Stan",
        L"Właściwości",
        L"Brak połączenia",
        L"Dostępne połączenia",
        L"Połącz automatycznie",
        L"Połącz z siecią",
        L"Wprowadź klucz zabezpieczeń sieci",
        L"Klucz zabezpieczeń:",
        L"Ukryj znaki",
        L"OK",
        L"Anuluj",
        L"Błąd połączenia",
        L"Klucz zabezpieczeń jest nieprawidłowy. Spróbuj ponownie.",
        L"Nie udało się połączyć z %s",
        L"Sieć %d",
        L"Typ zabezpieczeń:",
        L"Siła sygnału:",
        L"Typ radia:",
        L"Doskonały",
        L"Dobry",
        L"Przeciętny",
        L"Słaby",
        L"Brak sygnału",
        L"Łączenie...",
        L"Rozłączanie...",
        L"Stan: Połączono",
        L"Stan: Łączenie...",
        L"Stan: Brak połączenia",
        L"Błąd",
        L"Błąd zapisu profilu sieci (kod: %lu)",
        L"Błąd połączenia (kod: %lu)",
        L"Przekroczono limit czasu",
        L"Próba połączenia wygasła. Sieć może być poza zasięgiem.",
        L"Wprowadź klucz zabezpieczeń sieci.",
        L"Rozwiązywanie problemów",
        L"Otwórz Centrum sieci i udostępniania",
        L"Sieć ukryta",
        L"Ta ukryta sieć wymaga zapisanego profilu systemu Windows.",
        L"Najpierw skonfiguruj tę sieć firmową w ustawieniach systemu Windows.",
        L"Otwarta",
        L"Zabezpieczona",
        L"Pokaż hasło (naciśnij i przytrzymaj)",
        L"Nie można zmienić stanu wszystkich modułów Wi-Fi. Sprawdź przełącznik sprzętowy, uprawnienia i ustawienia systemu Windows.",
    }},
    { 0x0413, {
        L"Momenteel verbonden met:",
        L"Internettoegang",
        L"Draadloze netwerkverbinding",
        L"Verbonden",
        L"Netwerkcentrum openen",
        L"Verbinden",
        L"Verbreken",
        L"Verbinden",
        L"Verbreken",
        L"Status",
        L"Eigenschappen",
        L"Niet verbonden",
        L"Verbindingen beschikbaar",
        L"Automatisch verbinden",
        L"Verbinding maken met een netwerk",
        L"Voer de netwerkbeveiligingssleutel in",
        L"Beveiligingssleutel:",
        L"Tekens verbergen",
        L"OK",
        L"Annuleren",
        L"Verbindingsfout",
        L"De beveiligingssleutel is onjuist. Probeer opnieuw.",
        L"Verbinding met %s mislukt",
        L"Netwerk %d",
        L"Beveiligingstype:",
        L"Signaalsterkte:",
        L"Radiotype:",
        L"Uitstekend",
        L"Goed",
        L"Redelijk",
        L"Zwak",
        L"Geen signaal",
        L"Verbinden...",
        L"Verbreken...",
        L"Status: Verbonden",
        L"Status: Verbinden...",
        L"Status: Niet verbonden",
        L"Fout",
        L"Netwerkprofiel opslaan mislukt (code: %lu)",
        L"Verbindingsfout (code: %lu)",
        L"Time-out",
        L"Verbindingspoging verlopen. Netwerk mogelijk buiten bereik.",
        L"Voer een netwerkbeveiligingssleutel in.",
        L"Problemen oplossen",
        L"Netwerkcentrum openen",
        L"Verborgen netwerk",
        L"Voor dit verborgen netwerk is een opgeslagen Windows-profiel nodig.",
        L"Configureer dit bedrijfsnetwerk eerst in Windows-instellingen.",
        L"Open",
        L"Beveiligd",
        L"Wachtwoord weergeven (ingedrukt houden)",
        L"Niet alle Wi-Fi-radio’s konden worden gewijzigd. Controleer de hardwareschakelaar, machtigingen en Windows-instellingen.",
    }},
    { 0x0418, {
        L"Conectat în prezent la:",
        L"Acces la Internet",
        L"Conexiune rețea fără fir",
        L"Conectat",
        L"Deschide Centrul de rețea și partajare",
        L"Conectare",
        L"Deconectare",
        L"Conectare",
        L"Deconectare",
        L"Stare",
        L"Proprietăți",
        L"Neconectat",
        L"Conexiuni disponibile",
        L"Conectare automată",
        L"Conectare la o rețea",
        L"Introduceți cheia de securitate a rețelei",
        L"Cheie de securitate:",
        L"Ascundere caractere",
        L"OK",
        L"Anulare",
        L"Eroare de conectare",
        L"Cheia de securitate este incorectă. Reîncercați.",
        L"Conectare la %s eșuată",
        L"Rețea %d",
        L"Tip securitate:",
        L"Putere semnal:",
        L"Tip radio:",
        L"Excelent",
        L"Bun",
        L"Mediu",
        L"Slab",
        L"Fără semnal",
        L"Conectare...",
        L"Deconectare...",
        L"Stare: Conectat",
        L"Stare: Conectare...",
        L"Stare: Neconectat",
        L"Eroare",
        L"Salvare profil rețea eșuată (cod: %lu)",
        L"Eroare de conectare (cod: %lu)",
        L"Depășire timp",
        L"Încercarea de conectare a expirat. Rețeaua poate fi în afara razei.",
        L"Introduceți o cheie de securitate a rețelei.",
        L"Remediere probleme",
        L"Deschide Centrul de rețea și partajare",
        L"Rețea ascunsă",
        L"Această rețea ascunsă necesită un profil Windows salvat.",
        L"Configurați mai întâi această rețea de întreprindere în Setările Windows.",
        L"Deschisă",
        L"Securizată",
        L"Afișează parola (țineți apăsat)",
        L"Nu s-a putut modifica starea tuturor modulelor Wi-Fi. Verificați comutatorul hardware, permisiunile și setările Windows.",
    }},
    { 0x041F, {
        L"Şu anda bağlı:",
        L"İnternet erişimi",
        L"Kablosuz Ağ Bağlantısı",
        L"Bağlandı",
        L"Ağ ve Paylaşım Merkezini Aç",
        L"Bağlan",
        L"Bağlantıyı Kes",
        L"Bağlan",
        L"Bağlantıyı Kes",
        L"Durum",
        L"\u00D6zellikler",
        L"Bağlı değil",
        L"Bağlantılar kullanılabilir",
        L"Otomatik bağlan",
        L"Bir Ağa Bağlan",
        L"Ağ güvenlik anahtarını girin",
        L"Güvenlik anahtarı:",
        L"Karakterleri gizle",
        L"Tamam",
        L"İptal",
        L"Bağlantı Başarısız",
        L"Ağ güvenlik anahtarı doğru değil. Lütfen tekrar deneyin.",
        L"%s ağına bağlanılamadı",
        L"Ağ %d",
        L"Güvenlik türü:",
        L"Sinyal gücü:",
        L"Radyo türü:",
        L"Mükemmel",
        L"İyi",
        L"Orta",
        L"Zayıf",
        L"Sinyal yok",
        L"Bağlanıyor...",
        L"Bağlantı kesiliyor...",
        L"Durum: Bağlandı",
        L"Durum: Bağlanıyor...",
        L"Durum: Bağlı değil",
        L"Hata",
        L"Ağ profili kaydedilemedi (kod: %lu)",
        L"Bağlantı hatası (kod: %lu)",
        L"Bağlantı zaman aşımına uğradı",
        L"Bağlantı denemesi zaman aşımına uğradı. Ağ, kapsama alanı dışında olabilir.",
        L"Lütfen bir ağ güvenlik anahtarı girin.",
        L"Sorunları gider",
        L"Ağ ve Paylaşım Merkezini Aç",
        L"Gizli ağ",
        L"Bu gizli ağ için kayıtlı bir Windows profili gereklidir.",
        L"Önce bu kurumsal ağı Windows Ayarları üzerinden yapılandırın.",
        L"Açık",
        L"Güvenli",
        L"Parolayı göster (basılı tutun)",
        L"Tüm Wi-Fi radyoları değiştirilemedi. Donanım anahtarını, izinleri ve Windows ayarlarını kontrol edin.",
    }},
};

static const LocalePack* g_CurrentLocalePack = &g_Locales[0];
#define LOC(id) (g_CurrentLocalePack->strings[id])

// Strings specific to the full-height Windows 8 pane. The rest of its labels
// use the shared locale pack, so auto-detection and manual selection agree.
struct CharmsStrings {
    LANGID language;
    const WCHAR *networks, *connectionSettings, *airplane, *connections;
    const WCHAR *on, *off, *next;
};
static const CharmsStrings g_CharmsStrings[] = {
    {0x0409, L"Networks", L"View Connection Settings", L"Airplane mode", L"Connections", L"On", L"Off", L"Next"},
    {0x0410, L"Reti", L"Visualizza impostazioni di connessione", L"Modalità aereo", L"Connessioni", L"Attivato", L"Disattivato", L"Avanti"},
    {0x040A, L"Redes", L"Ver configuración de conexión", L"Modo avión", L"Conexiones", L"Activado", L"Desactivado", L"Siguiente"},
    {0x040C, L"Réseaux", L"Afficher les paramètres de connexion", L"Mode avion", L"Connexions", L"Activé", L"Désactivé", L"Suivant"},
    {0x0419, L"Сети", L"Просмотр параметров подключения", L"Режим в самолёте", L"Подключения", L"Вкл.", L"Выкл.", L"Далее"},
    {0x0407, L"Netzwerke", L"Verbindungseinstellungen anzeigen", L"Flugzeugmodus", L"Verbindungen", L"Ein", L"Aus", L"Weiter"},
    {0x0816, L"Redes", L"Ver definições de ligação", L"Modo de avião", L"Ligações", L"Ligado", L"Desligado", L"Seguinte"},
    {0x0415, L"Sieci", L"Wyświetl ustawienia połączenia", L"Tryb samolotowy", L"Połączenia", L"Włączone", L"Wyłączone", L"Dalej"},
    {0x0413, L"Netwerken", L"Verbindingsinstellingen weergeven", L"Vliegtuigstand", L"Verbindingen", L"Aan", L"Uit", L"Volgende"},
    {0x0418, L"Rețele", L"Vizualizați setările conexiunii", L"Mod avion", L"Conexiuni", L"Activat", L"Dezactivat", L"Înainte"},
    {0x041F, L"Ağlar", L"Bağlantı ayarlarını görüntüle", L"Uçak modu", L"Bağlantılar", L"Açık", L"Kapalı", L"İleri"},
};
static_assert(ARRAYSIZE(g_CharmsStrings) == ARRAYSIZE(g_Locales), "Each supported locale needs Charms strings");
static const CharmsStrings& CurrentCharmsStrings() {
    for (const auto& strings : g_CharmsStrings) {
        if (PRIMARYLANGID(strings.language) == PRIMARYLANGID(g_CurrentLocalePack->langId))
            return strings;
    }
    return g_CharmsStrings[0];
}

static const LocalePack* FindLocalePack(LANGID langId) {
    LANGID primaryLang = PRIMARYLANGID(langId);
    const size_t count = ARRAYSIZE(g_Locales);
    for (size_t i = 0; i < count; ++i) {
        if (g_Locales[i].langId == langId) return &g_Locales[i];
    }
    for (size_t i = 0; i < count; ++i) {
        if (PRIMARYLANGID(g_Locales[i].langId) == primaryLang) return &g_Locales[i];
    }
    return &g_Locales[0];
}

void DetermineLocale() {
    switch (g_Settings.language) {
        case 1: g_CurrentLocalePack = FindLocalePack(0x0409); break;
        case 2: g_CurrentLocalePack = FindLocalePack(0x0410); break;
        case 3: g_CurrentLocalePack = FindLocalePack(0x040A); break;
        case 4: g_CurrentLocalePack = FindLocalePack(0x040C); break;
        case 5: g_CurrentLocalePack = FindLocalePack(0x0419); break;
        case 6: g_CurrentLocalePack = FindLocalePack(0x0407); break;
        case 7: g_CurrentLocalePack = FindLocalePack(0x0816); break;
        case 8: g_CurrentLocalePack = FindLocalePack(0x0415); break;
        case 9: g_CurrentLocalePack = FindLocalePack(0x0413); break;
        case 10: g_CurrentLocalePack = FindLocalePack(0x0418); break;
        case 11: g_CurrentLocalePack = FindLocalePack(0x041F); break;
        default: {
            LANGID userLangId = GetUserDefaultUILanguage();
            g_CurrentLocalePack = FindLocalePack(userLangId);
        } break;
    }
}

static const WCHAR* SignalQualityToString(ULONG quality) {
    if (quality > 80) return LOC(STR_SIG_EXCELLENT);
    if (quality > 60) return LOC(STR_SIG_GOOD);
    if (quality > 40) return LOC(STR_SIG_FAIR);
    if (quality > 20) return LOC(STR_SIG_POOR);
    return LOC(STR_SIG_NONE);
}

// -------------------------------------------------------
// Prototypes
// -------------------------------------------------------
static bool IsExplorerProcess();
void BuildWlanProfileXml(const WifiNetworkItem* item, const WCHAR* password, BOOL autoConnect, WCHAR* outXml, size_t outSize);
static BOOL XmlTagEqualsCI(const WCHAR* xml, const WCHAR* tagName, const WCHAR* expectedValue);
static BOOL ProfileSecurityMatches(const WCHAR* profileXml, DOT11_AUTH_ALGORITHM authAlgorithm, DOT11_CIPHER_ALGORITHM cipherAlgorithm);
LRESULT CALLBACK ToolbarWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR uIdSubclass);
void RefreshWifiData(HANDLE hClient);
void UpdateLayoutGeometry(int scrollbarOffset = 0);
void ConnectToNetwork(int index, const WCHAR* inlinePassword = NULL);
void DisconnectFromNetwork(int index);
void CheckConnectionTimeouts(void);
BOOL SafeToAccessUI(void);
void SafeCleanup(void);
void ToggleFlyoutWindow(void);
void ShowFlyoutWindow(void);
void HideFlyoutWindow(void);
void InitTooltip(HWND hwnd);
void UpdateTooltipForRow(HWND hwnd, int index);
BOOL GetRowRect(int index, RECT* rcRow);
BOOL InstallTrayInterception(void);
void RemoveTrayInterception(void);
void InitRefreshButtonRect(void);
void SetKeyboardFocus(int index);
void ClearKeyboardFocus(void);
BOOL IsInternetConnected(void);
static BOOL AskForPasswordAndConnect(int index, const WCHAR* inlinePassword = NULL);
static int GetTotalListHeight(void);  
static void LogSsidSafe(const WCHAR* prefix, const WCHAR* ssid);

static void LogSsidSafe(const WCHAR* prefix, const WCHAR* ssid) {
    if (!ssid || ssid[0] == L'\0') {
        Wh_Log(L"%s <empty>", prefix);
        return;
    }
    WCHAR safe[33] = {0};
    if (lstrlenW(ssid) <= 3) {
        StringCchPrintfW(safe, ARRAYSIZE(safe), L"%s", ssid);
    } else {
        StringCchPrintfW(safe, ARRAYSIZE(safe), L"%.3s***", ssid);
    }
    Wh_Log(L"%s %s", prefix, safe);
}





static BOOL InitGdiPlusRendering();





// -------------------------------------------------------
// Internet check
// -------------------------------------------------------
BOOL IsInternetConnected() {
    // A local NLM instance avoids sharing a COM pointer across apartments.
    INetworkListManager* pNLM = NULL;
    if (FAILED(CoCreateInstance(CLSID_NetworkListManager, NULL, CLSCTX_INPROC_SERVER,
                                IID_INetworkListManager, (void**)&pNLM)) || !pNLM)
        return FALSE;
    NLM_CONNECTIVITY connectivity;
    HRESULT hr = pNLM->GetConnectivity(&connectivity);
    pNLM->Release();
    if (FAILED(hr)) return FALSE;
    return (connectivity & NLM_CONNECTIVITY_IPV4_INTERNET) ||
           (connectivity & NLM_CONNECTIVITY_IPV6_INTERNET);
}



// -------------------------------------------------------
// Network Location Category Detection
// Detects whether the active network is Home, Public, or Work.
// Robustness goals:
//  1) Never let an unrelated connected/VPN/domain network override the icon.
//  2) Prefer the exact adapter used by the flyout header (Ethernet first,
//     otherwise the connected Wi-Fi interface).
//  3) Fall back to the NetworkList registry profile name, then to a safe
//     public-first scan of connected NLM networks.
// -------------------------------------------------------
static BOOL IsVirtualOrNonEthernetAdapter(const IP_ADAPTER_ADDRESSES* adapter);
static void SafeSysFreeString(BSTR bstr);
static BOOL IsZeroGuidValue(const GUID* guid);

// Fetched once per fallback scan (rather than once per connection examined)
// to avoid a repeated 15 KB alloc + GetAdaptersAddresses enumeration.
struct AdapterIgnoreTable {
    PIP_ADAPTER_ADDRESSES pAddresses;
};

static BOOL AdapterIgnoreTable_Init(AdapterIgnoreTable* table) {
    table->pAddresses = NULL;
    ULONG outBufLen = 15000;
    PIP_ADAPTER_ADDRESSES pAddresses = (PIP_ADAPTER_ADDRESSES)malloc(outBufLen);
    if (!pAddresses) return FALSE;

    ULONG res = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER,
                                     NULL, pAddresses, &outBufLen);
    if (res == ERROR_BUFFER_OVERFLOW) {
        free(pAddresses);
        pAddresses = (PIP_ADAPTER_ADDRESSES)malloc(outBufLen);
        if (!pAddresses) return FALSE;
        res = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER,
                                   NULL, pAddresses, &outBufLen);
    }
    if (res != NO_ERROR) {
        free(pAddresses);
        return FALSE;
    }
    table->pAddresses = pAddresses;
    return TRUE;
}

static void AdapterIgnoreTable_Free(AdapterIgnoreTable* table) {
    if (table && table->pAddresses) {
        free(table->pAddresses);
        table->pAddresses = NULL;
    }
}

static BOOL AdapterIgnoreTable_IsIgnored(const AdapterIgnoreTable* table, const GUID* adapterGuid) {
    if (!table || !table->pAddresses || IsZeroGuidValue(adapterGuid)) return FALSE;
    for (PIP_ADAPTER_ADDRESSES pCurr = table->pAddresses; pCurr != NULL; pCurr = pCurr->Next) {
        GUID parsedAdapterGuid = {0};
        BOOL haveParsedGuid = FALSE;
        if (pCurr->AdapterName && pCurr->AdapterName[0] != '\0') {
            WCHAR wAdapterName[128];
            int convRes = MultiByteToWideChar(CP_ACP, 0, pCurr->AdapterName, -1,
                                               wAdapterName, ARRAYSIZE(wAdapterName));
            if (convRes > 0 && SUCCEEDED(IIDFromString(wAdapterName, &parsedAdapterGuid))) {
                haveParsedGuid = TRUE;
            }
        }
        if (haveParsedGuid && IsEqualGUID(parsedAdapterGuid, *adapterGuid)) {
            return IsVirtualOrNonEthernetAdapter(pCurr);
        }
    }
    return FALSE;
}

static BOOL IsZeroGuidValue(const GUID* guid) {
    static const GUID zeroGuid = {0};
    return !guid || IsEqualGUID(*guid, zeroGuid);
}

static BOOL IsValidNetworkCategoryValue(int category) {
    return category == (int)NLM_NETWORK_CATEGORY_PUBLIC ||
           category == (int)NLM_NETWORK_CATEGORY_PRIVATE ||
           category == (int)NLM_NETWORK_CATEGORY_DOMAIN_AUTHENTICATED;
}

static BOOL ConnectivityIsActive(NLM_CONNECTIVITY connectivity) {
    return connectivity != NLM_CONNECTIVITY_DISCONNECTED;
}

static int StabilizeNetworkCategoryResult(int detectedCategory) {
    DWORD now = GetTickCount();
    int result = -1;

    EnterCriticalSection(&g_Ctx.csLock);
    if (IsValidNetworkCategoryValue(detectedCategory)) {
        g_LastReliableNetworkCategory = detectedCategory;
        g_LastReliableNetworkCategoryTick = now;
        result = detectedCategory;
    } else if (IsValidNetworkCategoryValue(g_LastReliableNetworkCategory) &&
               now - g_LastReliableNetworkCategoryTick < 30000) {
        // Avoid a one-refresh flicker to the generic icon if NLM/registry is
        // temporarily unavailable while the network stack is settling.
        result = g_LastReliableNetworkCategory;
    }
    LeaveCriticalSection(&g_Ctx.csLock);
    return result;
}

static BOOL TryGetCategoryForAdapter(INetworkListManager* pNLM,
                                     const GUID* adapterGuid,
                                     int* outCategory,
                                     LPCWSTR reason) {
    if (!pNLM || IsZeroGuidValue(adapterGuid) || !outCategory) return FALSE;

    ComPtr<IEnumNetworks> networks;
    if (FAILED(pNLM->GetNetworks(NLM_ENUM_NETWORK_CONNECTED, networks.put())) || !networks)
        return FALSE;

    BOOL found = FALSE;
    ULONG fetched = 0;
    ComPtr<INetwork> network;
    while (!found && networks->Next(1, network.put(), &fetched) == S_OK && network) {
        NLM_NETWORK_CATEGORY category;
        if (SUCCEEDED(network->GetCategory(&category)) &&
            IsValidNetworkCategoryValue((int)category)) {
            ComPtr<IEnumNetworkConnections> connections;
            if (SUCCEEDED(network->GetNetworkConnections(connections.put())) && connections) {
                ULONG fetchedConn = 0;
                ComPtr<INetworkConnection> connection;
                while (!found && connections->Next(1, connection.put(), &fetchedConn) == S_OK && connection) {
                    GUID connAdapterId = {0};
                    if (SUCCEEDED(connection->GetAdapterId(&connAdapterId)) &&
                        IsEqualGUID(connAdapterId, *adapterGuid)) {
                        NLM_CONNECTIVITY connConnectivity = NLM_CONNECTIVITY_DISCONNECTED;
                        HRESULT hrConn = connection->GetConnectivity(&connConnectivity);
                        if (FAILED(hrConn) || ConnectivityIsActive(connConnectivity)) {
                            *outCategory = (int)category;
                            found = TRUE;
                            MOD_LOG_PERIODIC(60000, L"Network category exact adapter match (%s): %d",
                                   reason ? reason : L"unknown", *outCategory);
                        }
                    }
                }
            }
        }
    }
    return found;
}

// Robust join that removes name matching entirely: given the exact adapter
// GUID used by the flyout header, find its INetwork via the matching
// INetworkConnection::GetAdapterId(), then read that network's own GUID via
// INetwork::GetNetworkId() and look up NetworkList\Profiles\{that GUID}
// directly (the Profiles subkey names ARE the network GUIDs). This yields
// the exact Category for the exact network - profile *names* aren't unique
// (a machine that has seen several networks named "Network"/"Network 2" can
// have stale profiles whose name collides with the current NLM friendly
// name, and the first name match would win), so this avoids that ambiguity
// while keeping the same "registry wins over NLM" property as the name-based
// path below. Checking Ethernet before Wi-Fi here (see call site) also fixes
// the case where the Ethernet name-based registry lookup misses and the
// Wi-Fi lookup would otherwise run first, potentially showing the Wi-Fi
// network's icon even though the header displays the Ethernet connection.
static BOOL TryGetCategoryFromRegistryProfileGuid(const GUID* profileGuid, int* outCategory) {
    if (!profileGuid || IsZeroGuidValue(profileGuid) || !outCategory) return FALSE;

    LPOLESTR guidStr = NULL;
    if (FAILED(StringFromCLSID(*profileGuid, &guidStr)) || !guidStr) return FALSE;

    WCHAR keyPath[256];
    StringCchPrintfW(keyPath, ARRAYSIZE(keyPath),
                     L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\NetworkList\\Profiles\\%s",
                     guidStr);
    CoTaskMemFree(guidStr);

    HKEY hProfile = NULL;
    LONG openRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, keyPath, 0, KEY_READ | KEY_WOW64_64KEY, &hProfile);
    if (openRes != ERROR_SUCCESS) {
        openRes = RegOpenKeyExW(HKEY_LOCAL_MACHINE, keyPath, 0, KEY_READ, &hProfile);
    }
    if (openRes != ERROR_SUCCESS || !hProfile) return FALSE;

    DWORD category = 0;
    DWORD categorySize = sizeof(category);
    DWORD type = 0;
    BOOL found = FALSE;
    if (RegQueryValueExW(hProfile, L"Category", NULL, &type,
                         (LPBYTE)&category, &categorySize) == ERROR_SUCCESS &&
        type == REG_DWORD && IsValidNetworkCategoryValue((int)category)) {
        *outCategory = (int)category;
        found = TRUE;
        MOD_LOG_PERIODIC(60000, L"Network category registry profile GUID join: %d", *outCategory);
    }
    RegCloseKey(hProfile);
    return found;
}

static BOOL TryGetCategoryByAdapterProfileGuid(INetworkListManager* pNLM,
                                               const GUID* adapterGuid,
                                               int* outCategory,
                                               LPCWSTR reason) {
    if (!pNLM || IsZeroGuidValue(adapterGuid) || !outCategory) return FALSE;

    IEnumNetworks* pEnum = NULL;
    if (FAILED(pNLM->GetNetworks(NLM_ENUM_NETWORK_CONNECTED, &pEnum)) || !pEnum)
        return FALSE;

    BOOL found = FALSE;
    INetwork* pNet = NULL;
    ULONG fetched = 0;
    while (!found && pEnum->Next(1, &pNet, &fetched) == S_OK && pNet) {
        BOOL adapterMatched = FALSE;
        IEnumNetworkConnections* pEnumConn = NULL;
        if (SUCCEEDED(pNet->GetNetworkConnections(&pEnumConn)) && pEnumConn) {
            INetworkConnection* pConn = NULL;
            ULONG fetchedConn = 0;
            while (!adapterMatched && pEnumConn->Next(1, &pConn, &fetchedConn) == S_OK && pConn) {
                GUID connAdapterId = {0};
                if (SUCCEEDED(pConn->GetAdapterId(&connAdapterId)) &&
                    IsEqualGUID(connAdapterId, *adapterGuid)) {
                    adapterMatched = TRUE;
                }
                pConn->Release();
            }
            pEnumConn->Release();
        }

        if (adapterMatched) {
            GUID networkId = {0};
            if (SUCCEEDED(pNet->GetNetworkId(&networkId)) &&
                TryGetCategoryFromRegistryProfileGuid(&networkId, outCategory)) {
                found = TRUE;
                MOD_LOG_PERIODIC(60000, L"Network category exact GUID join (%s): %d",
                       reason ? reason : L"unknown", *outCategory);
            } else {
                // Keep the lookup exact even if the registry profile key is not
                // readable or has not been created yet. Falling through to the
                // profile-name registry scan here can pick a stale same-named
                // Public profile (common names such as "Network"/"Network 2"),
                // which is what made Home/Private and Domain/Work networks keep
                // the Public bench icon. The INetwork object is already matched
                // to the active adapter, so its category is the safer fallback.
                NLM_NETWORK_CATEGORY category;
                if (SUCCEEDED(pNet->GetCategory(&category)) &&
                    IsValidNetworkCategoryValue((int)category)) {
                    *outCategory = (int)category;
                    found = TRUE;
                    MOD_LOG_PERIODIC(60000, L"Network category exact adapter NLM fallback (%s): %d",
                           reason ? reason : L"unknown", *outCategory);
                }
            }
        }
        pNet->Release();
    }
    pEnum->Release();
    return found;
}

static BOOL TryGetCategoryFromRegistryProfileName(LPCWSTR profileName, int* outCategory) {
    if (!profileName || profileName[0] == L'\0' || !outCategory) return FALSE;

    HKEY hProfiles = NULL;
    LONG openRes = RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\NetworkList\\Profiles",
        0, KEY_READ | KEY_WOW64_64KEY, &hProfiles);
    if (openRes != ERROR_SUCCESS) {
        openRes = RegOpenKeyExW(
            HKEY_LOCAL_MACHINE,
            L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\NetworkList\\Profiles",
            0, KEY_READ, &hProfiles);
    }
    if (openRes != ERROR_SUCCESS || !hProfiles) return FALSE;

    BOOL found = FALSE;
    for (DWORD index = 0; !found; index++) {
        WCHAR subKeyName[128];
        DWORD subKeyLen = ARRAYSIZE(subKeyName);
        if (RegEnumKeyExW(hProfiles, index, subKeyName, &subKeyLen, NULL, NULL, NULL, NULL) != ERROR_SUCCESS)
            break;

        HKEY hProfile = NULL;
        if (RegOpenKeyExW(hProfiles, subKeyName, 0, KEY_READ, &hProfile) != ERROR_SUCCESS)
            continue;

        WCHAR storedName[256];
        DWORD storedNameSize = sizeof(storedName);
        DWORD type = 0;
        // RegGetValueW (unlike RegQueryValueExW) guarantees the returned
        // REG_SZ buffer is null-terminated, which _wcsicmp below relies on.
        if (RegGetValueW(hProfile, NULL, L"ProfileName",
                        RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, &type,
                        (LPBYTE)storedName, &storedNameSize) == ERROR_SUCCESS &&
            _wcsicmp(storedName, profileName) == 0) {
            DWORD category = 0;
            DWORD categorySize = sizeof(category);
            type = 0;
            if (RegQueryValueExW(hProfile, L"Category", NULL, &type,
                                 (LPBYTE)&category, &categorySize) == ERROR_SUCCESS &&
                type == REG_DWORD && IsValidNetworkCategoryValue((int)category)) {
                *outCategory = (int)category;
                found = TRUE;
                MOD_LOG_PERIODIC(60000, L"Network category registry profile match '%s': %d", profileName, *outCategory);
            }
        }
        RegCloseKey(hProfile);
    }

    RegCloseKey(hProfiles);
    return found;
}

static BOOL TryGetCategoryByNlmName(INetworkListManager* pNLM, LPCWSTR networkName, int* outCategory) {
    if (!pNLM || !networkName || networkName[0] == L'\0' || !outCategory) return FALSE;

    IEnumNetworks* pEnum = NULL;
    if (FAILED(pNLM->GetNetworks(NLM_ENUM_NETWORK_CONNECTED, &pEnum)) || !pEnum)
        return FALSE;

    BOOL found = FALSE;
    INetwork* pNet = NULL;
    ULONG fetched = 0;
    while (!found && pEnum->Next(1, &pNet, &fetched) == S_OK && pNet) {
        BSTR bstrName = NULL;
        if (SUCCEEDED(pNet->GetName(&bstrName)) && bstrName) {
            if (_wcsicmp(bstrName, networkName) == 0) {
                NLM_NETWORK_CATEGORY category;
                if (SUCCEEDED(pNet->GetCategory(&category)) &&
                    IsValidNetworkCategoryValue((int)category)) {
                    *outCategory = (int)category;
                    found = TRUE;
                    MOD_LOG_PERIODIC(60000, L"Network category NLM name match '%s': %d", networkName, *outCategory);
                }
            }
            SafeSysFreeString(bstrName);
        }
        pNet->Release();
    }
    pEnum->Release();
    return found;
}

static BOOL NetworkHasUsableNonIgnoredConnection(INetwork* pNet, const AdapterIgnoreTable* ignoreTable) {
    if (!pNet) return FALSE;

    IEnumNetworkConnections* pEnumConn = NULL;
    if (FAILED(pNet->GetNetworkConnections(&pEnumConn)) || !pEnumConn) {
        // If NLM doesn't expose connections, don't discard the network.
        return TRUE;
    }

    BOOL hasUsable = FALSE;
    INetworkConnection* pConn = NULL;
    ULONG fetchedConn = 0;
    while (!hasUsable && pEnumConn->Next(1, &pConn, &fetchedConn) == S_OK && pConn) {
        NLM_CONNECTIVITY connConnectivity = NLM_CONNECTIVITY_DISCONNECTED;
        HRESULT hrConn = pConn->GetConnectivity(&connConnectivity);
        if (FAILED(hrConn) || ConnectivityIsActive(connConnectivity)) {
            GUID connAdapterId = {0};
            if (FAILED(pConn->GetAdapterId(&connAdapterId)) ||
                !AdapterIgnoreTable_IsIgnored(ignoreTable, &connAdapterId)) {
                hasUsable = TRUE;
            }
        }
        pConn->Release();
    }
    pEnumConn->Release();
    return hasUsable;
}

static BOOL TryGetCategoryBySafeFallbackScan(INetworkListManager* pNLM, int* outCategory) {
    if (!pNLM || !outCategory) return FALSE;

    BOOL sawPublic = FALSE;
    BOOL sawPrivate = FALSE;
    BOOL sawDomain = FALSE;
    int firstInternetCategory = -1;
    int firstActiveCategory = -1;

    IEnumNetworks* pEnum = NULL;
    if (FAILED(pNLM->GetNetworks(NLM_ENUM_NETWORK_CONNECTED, &pEnum)) || !pEnum)
        return FALSE;

    // Fetch the adapter table once for this whole scan instead of once per
    // connection examined - GetAdaptersAddresses is a ~15 KB alloc + kernel
    // enumeration each time.
    AdapterIgnoreTable ignoreTable;
    AdapterIgnoreTable_Init(&ignoreTable);

    INetwork* pNet = NULL;
    ULONG fetched = 0;
    while (pEnum->Next(1, &pNet, &fetched) == S_OK && pNet) {
        NLM_NETWORK_CATEGORY category;
        NLM_CONNECTIVITY connectivity = NLM_CONNECTIVITY_DISCONNECTED;
        BOOL usable = NetworkHasUsableNonIgnoredConnection(pNet, &ignoreTable);
        if (usable &&
            SUCCEEDED(pNet->GetCategory(&category)) &&
            IsValidNetworkCategoryValue((int)category) &&
            SUCCEEDED(pNet->GetConnectivity(&connectivity)) &&
            ConnectivityIsActive(connectivity)) {
            int cat = (int)category;
            if (firstActiveCategory == -1) firstActiveCategory = cat;
            if ((connectivity & (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET)) &&
                firstInternetCategory == -1) {
                firstInternetCategory = cat;
            }
            if (cat == (int)NLM_NETWORK_CATEGORY_PUBLIC) sawPublic = TRUE;
            else if (cat == (int)NLM_NETWORK_CATEGORY_PRIVATE) sawPrivate = TRUE;
            else if (cat == (int)NLM_NETWORK_CATEGORY_DOMAIN_AUTHENTICATED) sawDomain = TRUE;
        }
        pNet->Release();
    }
    pEnum->Release();
    AdapterIgnoreTable_Free(&ignoreTable);

    // Safe order for fallback: Public must never be overridden by a separate
    // domain/VPN/work network. Exact adapter matching above still allows a real
    // domain-authenticated active adapter to show the Work icon.
    if (sawPublic) *outCategory = (int)NLM_NETWORK_CATEGORY_PUBLIC;
    else if (sawPrivate) *outCategory = (int)NLM_NETWORK_CATEGORY_PRIVATE;
    else if (sawDomain) *outCategory = (int)NLM_NETWORK_CATEGORY_DOMAIN_AUTHENTICATED;
    else if (firstInternetCategory != -1) *outCategory = firstInternetCategory;
    else if (firstActiveCategory != -1) *outCategory = firstActiveCategory;
    else return FALSE;

    MOD_LOG_PERIODIC(60000, L"Network category safe fallback scan: %d", *outCategory);
    return TRUE;
}

static int DetectNetworkLocationCategory() {
    INetworkListManager* pNLM = g_pNLM;
    if (!pNLM) {
        CoCreateInstance(CLSID_NetworkListManager, NULL, CLSCTX_INPROC_SERVER,
                         IID_INetworkListManager, (void**)&pNLM);
        if (pNLM && !g_pNLM) g_pNLM = pNLM;
    }

    NetworkStateSnapshot state;
    CaptureNetworkState(&state);

    int detected = -1;

    if (pNLM && state.ethernetConnected && state.hasEthernetAdapterGuid &&
        TryGetCategoryByAdapterProfileGuid(pNLM, &state.ethernetAdapterGuid, &detected, L"Ethernet")) {
        return StabilizeNetworkCategoryResult(detected);
    }
    if (pNLM && !state.ethernetConnected) {
        for (int i = 0; i < state.networkCount; i++) {
            if (state.networks[i].connState == CONN_STATE_CONNECTED &&
                TryGetCategoryByAdapterProfileGuid(pNLM, &state.networks[i].interfaceGuid, &detected, L"Wi-Fi")) {
                return StabilizeNetworkCategoryResult(detected);
            }
        }
    }

    if (state.ethernetConnected &&
        TryGetCategoryFromRegistryProfileName(state.ethernetNetworkName, &detected)) {
        return StabilizeNetworkCategoryResult(detected);
    }

    for (int i = 0; i < state.networkCount; i++) {
        if (state.networks[i].connState == CONN_STATE_CONNECTED &&
            TryGetCategoryFromRegistryProfileName(state.networks[i].ssid, &detected)) {
            return StabilizeNetworkCategoryResult(detected);
        }
    }

    if (pNLM && state.ethernetConnected && state.hasEthernetAdapterGuid &&
        TryGetCategoryForAdapter(pNLM, &state.ethernetAdapterGuid, &detected, L"Ethernet")) {
        return StabilizeNetworkCategoryResult(detected);
    }

    if (pNLM && !state.ethernetConnected) {
        for (int i = 0; i < state.networkCount; i++) {
            if (state.networks[i].connState == CONN_STATE_CONNECTED &&
                TryGetCategoryForAdapter(pNLM, &state.networks[i].interfaceGuid, &detected, L"Wi-Fi")) {
                return StabilizeNetworkCategoryResult(detected);
            }
        }
    }

    if (pNLM && state.ethernetConnected &&
        TryGetCategoryByNlmName(pNLM, state.ethernetNetworkName, &detected)) {
        return StabilizeNetworkCategoryResult(detected);
    }

    if (pNLM) {
        for (int i = 0; i < state.networkCount; i++) {
            if (state.networks[i].connState == CONN_STATE_CONNECTED &&
                TryGetCategoryByNlmName(pNLM, state.networks[i].ssid, &detected)) {
                return StabilizeNetworkCategoryResult(detected);
            }
        }

        if (TryGetCategoryBySafeFallbackScan(pNLM, &detected)) {
            return StabilizeNetworkCategoryResult(detected);
        }
    }

    Wh_Log(L"Network category detection failed; using stable fallback if available");
    return StabilizeNetworkCategoryResult(-1);
}

// Shared flyout network category state (not a Control Panel hook).
static void PublishNetworkLocationCategory(int category, BOOL allowClear) {
    if (!IsValidNetworkCategoryValue(category) && !allowClear) return;
    EnterCriticalSection(&g_Ctx.csLock);
    g_CurrentNetworkCategory = IsValidNetworkCategoryValue(category) ? category : -1;
    LeaveCriticalSection(&g_Ctx.csLock);
}

void SetKeyboardFocus(int index) {
    NetworkStateSnapshot state;
    CaptureNetworkState(&state);
    if (index < -1 || index >= state.networkCount) return;
    ClearKeyboardFocus();
    g_KeyboardSelectedIndex = index;
    if (index >= 0 && g_bListExpanded) {
        g_SelectedRowIndex = index;
        UpdateLayoutGeometry();
    }
    if (SafeToAccessUI() && g_hWndFlyout)
        InvalidateRect(g_hWndFlyout, NULL, TRUE);
}

void ClearKeyboardFocus() {
    g_KeyboardSelectedIndex = -1;
}

void DrawFocusRectangle(HDC hdc, const RECT* rcRow) {
    RECT rcFocus = *rcRow;
    rcFocus.left += 8;
    rcFocus.right -= 8;
    rcFocus.top += 2;
    rcFocus.bottom -= 2;
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rcFocus.left, rcFocus.top, rcFocus.right, rcFocus.bottom);
    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBrush);
    DeleteObject(hPen);
}

void InitRefreshButtonRect(void) {
    // Keep hit-testing in lockstep with the paint-path geometry below.
    const int buttonWidth = ScaleDpi(21);
    const int totalListHeight = GetTotalListHeight();
    const int availableHeight = LIST_Y_END - LIST_Y_START;
    const BOOL hasScrollbar = (totalListHeight > availableHeight);
    const int scrollbarOffset = hasScrollbar ? ScaleDpi(13) : 0;
    const int roundedCornersOffset = g_Settings.useRoundedCorners ? (WINDOW_WIDTH * 2) / 100 : 0;
    // With a scrollbar, apply the requested compensation, 1% left of the prior 4% position.
    const int scrollbarShift = hasScrollbar ? ((WINDOW_WIDTH * 3) / 100)
                                             : (((WINDOW_WIDTH * 4) / 100) - ((WINDOW_WIDTH * 13) / 1000));
    const int refreshLeftOffset = GetRefreshButtonLeftOffset();
    int right = WINDOW_WIDTH - ScaleDpi(19) - scrollbarOffset - roundedCornersOffset +
                scrollbarShift - refreshLeftOffset;
    if (right > WINDOW_WIDTH)
        right = WINDOW_WIDTH;

    g_rcRefreshButton.left   = right - buttonWidth;
    g_rcRefreshButton.top    = ScaleDpi(2);
    g_rcRefreshButton.right  = right;
    g_rcRefreshButton.bottom = ScaleDpi(24);
}

// -------------------------------------------------------
// SSID display helper
// -------------------------------------------------------
static void FormatDisplaySSID(const WifiNetworkItem& item, int displayIndex,
                              WCHAR* buf, int bufLen) {
    if (!buf || bufLen <= 0)
        return;
    if (g_Settings.privacyMode) {
        StringCchPrintfW(buf, bufLen, LOC(STR_NETWORK_PRIVACY_FMT), displayIndex + 1);
        return;
    }
    int suffix = item.displaySuffix;
    if (suffix >= 2) {
        StringCchPrintfW(buf, bufLen, L"%s %d", item.ssid, suffix);
    } else {
        StringCchCopyW(buf, bufLen, item.ssid);
    }
}


// -------------------------------------------------------
// Icons and resources
// -------------------------------------------------------
static BOOL InitGdiPlusRendering() {
    if (g_hGdiPlus) return TRUE;
    g_hGdiPlus = LoadLibraryExW(L"gdiplus.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_hGdiPlus) {
        Wh_Log(L"GDI+: failed to load gdiplus.dll");
        return FALSE;
    }
    pGdipCreateBitmapFromHICON = (GdipCreateBitmapFromHICONFunc)GetProcAddress(g_hGdiPlus, "GdipCreateBitmapFromHICON");
    pGdipSetInterpolationMode = (GdipSetInterpolationModeFunc)GetProcAddress(g_hGdiPlus, "GdipSetInterpolationMode");
    pGdipDrawImageRectI = (GdipDrawImageRectIFunc)GetProcAddress(g_hGdiPlus, "GdipDrawImageRectI");
    pGdipDeleteGraphics = (GdipDeleteGraphicsFunc)GetProcAddress(g_hGdiPlus, "GdipDeleteGraphics");
    pGdipCreateBitmapFromScan0 = (GdipCreateBitmapFromScan0Func)GetProcAddress(g_hGdiPlus, "GdipCreateBitmapFromScan0");
    pGdipGetImageGraphicsContext = (GdipGetImageGraphicsContextFunc)GetProcAddress(g_hGdiPlus, "GdipGetImageGraphicsContext");
    pGdipSetPixelOffsetMode = (GdipSetPixelOffsetModeFunc)GetProcAddress(g_hGdiPlus, "GdipSetPixelOffsetMode");
    pGdipGraphicsClear = (GdipGraphicsClearFunc)GetProcAddress(g_hGdiPlus, "GdipGraphicsClear");
    pGdipCreateHBITMAPFromBitmap = (GdipCreateHBITMAPFromBitmapFunc)GetProcAddress(g_hGdiPlus, "GdipCreateHBITMAPFromBitmap");
    pGdipDisposeImage = (GdipDisposeImageFunc)GetProcAddress(g_hGdiPlus, "GdipDisposeImage");
    pGdipCreateBitmapFromStream = (GdipCreateBitmapFromStreamFunc)GetProcAddress(g_hGdiPlus, "GdipCreateBitmapFromStream");
    pGdipCreateHICONFromBitmap = (GdipCreateHICONFromBitmapFunc)GetProcAddress(g_hGdiPlus, "GdipCreateHICONFromBitmap");
    if (!pGdipCreateBitmapFromHICON || !pGdipSetInterpolationMode || !pGdipDrawImageRectI ||
        !pGdipDeleteGraphics || !pGdipCreateBitmapFromScan0 || !pGdipGetImageGraphicsContext ||
        !pGdipSetPixelOffsetMode || !pGdipGraphicsClear || !pGdipCreateHBITMAPFromBitmap ||
        !pGdipDisposeImage || !pGdipCreateBitmapFromStream || !pGdipCreateHICONFromBitmap) {
        Wh_Log(L"GDI+: missing function pointers");
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
        return FALSE;
    }
    typedef int (WINAPI *GdiplusStartupFunc)(ULONG_PTR*, const void*, void*);
    GdiplusStartupFunc pStartup = (GdiplusStartupFunc)GetProcAddress(g_hGdiPlus, "GdiplusStartup");
    if (!pStartup) {
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
        return FALSE;
    }
    struct { DWORD Version; void* Callback; BOOL SuppressBackground; BOOL SuppressExternal; } si = {1, NULL, FALSE, FALSE};
    if (pStartup(&g_gdiplusToken, &si, NULL) != 0) {
        Wh_Log(L"GDI+: GdiplusStartup failed");
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
        return FALSE;
    }
    Wh_Log(L"GDI+: initialized successfully");
    return TRUE;
}

// Shared by ShutdownGdiPlusRendering() and FreeSystemIcons(), which
// previously duplicated this exact sequence and could drift out of sync.
static void DisposeGdiPlusBitmapCaches() {
    if (!g_hGdiPlus || !pGdipDisposeImage)
        return;
    // Free network location icon bitmap caches
    if (g_pBitmapNetLocHome)   { pGdipDisposeImage(g_pBitmapNetLocHome);   g_pBitmapNetLocHome = NULL; }
    if (g_pBitmapNetLocPublic) { pGdipDisposeImage(g_pBitmapNetLocPublic); g_pBitmapNetLocPublic = NULL; }
    if (g_pBitmapNetLocWork)   { pGdipDisposeImage(g_pBitmapNetLocWork);   g_pBitmapNetLocWork = NULL; }
}

static void ShutdownGdiPlusRendering() {
    DisposeGdiPlusBitmapCaches();
    if (g_hGdiPlus) {
        typedef void (WINAPI *GdiplusShutdownFunc)(ULONG_PTR);
        GdiplusShutdownFunc pShutdown = (GdiplusShutdownFunc)GetProcAddress(g_hGdiPlus, "GdiplusShutdown");
        if (pShutdown && g_gdiplusToken) pShutdown(g_gdiplusToken);
        FreeLibrary(g_hGdiPlus);
        g_hGdiPlus = NULL;
        g_gdiplusToken = 0;
    }
}

void FreeSystemIcons() {
    EnterCriticalSection(&g_Ctx.csLock);
    // Free network location icons
    if (g_hIconNetLocHome)   { DestroyIcon(g_hIconNetLocHome);   g_hIconNetLocHome = NULL; }
    if (g_hIconNetLocPublic) { DestroyIcon(g_hIconNetLocPublic); g_hIconNetLocPublic = NULL; }
    if (g_hIconNetLocWork)   { DestroyIcon(g_hIconNetLocWork);   g_hIconNetLocWork = NULL; }
    // Free chevron arrow icons
    if (g_hIconChevronUp)     { DestroyIcon(g_hIconChevronUp);     g_hIconChevronUp = NULL; }
    if (g_hIconChevronUpHL)   { DestroyIcon(g_hIconChevronUpHL);   g_hIconChevronUpHL = NULL; }
    if (g_hIconChevronDown)   { DestroyIcon(g_hIconChevronDown);   g_hIconChevronDown = NULL; }
    if (g_hIconChevronDownHL) { DestroyIcon(g_hIconChevronDownHL); g_hIconChevronDownHL = NULL; }
    g_chevronsLoaded = FALSE;
    DisposeGdiPlusBitmapCaches();
    if (g_hIconRefreshNormal) { DestroyIcon(g_hIconRefreshNormal); g_hIconRefreshNormal = NULL; }
    if (g_hIconRefreshHover)  { DestroyIcon(g_hIconRefreshHover);  g_hIconRefreshHover = NULL; }
    if (g_hIconDisconnected) { DestroyIcon(g_hIconDisconnected); g_hIconDisconnected = NULL; }
    if (g_hIconAvailable) { DestroyIcon(g_hIconAvailable); g_hIconAvailable = NULL; }
    LeaveCriticalSection(&g_Ctx.csLock);
}

void InitGlobalFonts() {
    FreeGlobalFonts(); 
    int sizeNormal = -ScaleDpi(12);
    int sizeSmall  = -ScaleDpi(11);
    g_hFontNormal    = CreateFontW(sizeNormal,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI");
    g_hFontBold      = CreateFontW(sizeNormal,0,0,0,FW_BOLD,  0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI");
    g_hFontUnderline = CreateFontW(sizeNormal,0,0,0,FW_NORMAL,0,1,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI");
    g_hFontButton    = CreateFontW(sizeNormal,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI Light");
    g_hFontCheckbox  = CreateFontW(sizeSmall,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI Light");
    g_hFontArrow     = CreateFontW(sizeSmall,0,0,0,FW_NORMAL,0,0,0,SYMBOL_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Marlett");
    // Charms pane fonts - sizes come from the CHARMS_FONT_* defines at the
    // top of the file.
    //
    // Weight "Thin": GDI only exposes the four basic faces of each family, so
    // the plain "Segoe UI" family has no Thin face for GDI. The thin look is
    // obtained by requesting the "Segoe UI Light" family with FW_THIN - the
    // thinnest Segoe face GDI can select on Windows 10/11. The body-bold
    // twin asks for FW_SEMIBOLD inside that family so connected network
    // names still stand out against the thin body text.
    //
    // The same font objects are used during motion and while settled.
    g_hFontCharmsTitle   = CreateFontW(-ScaleDpi(CHARMS_FONT_TITLE_SIZE),0,0,0,CHARMS_FONT_TITLE_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_TITLE_FAMILY);
    g_hFontCharmsSection = CreateFontW(-ScaleDpi(CHARMS_FONT_SECTION_SIZE),0,0,0,CHARMS_FONT_SECTION_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_SECTION_FAMILY);
    g_hFontCharmsNormal  = CreateFontW(-ScaleDpi(CHARMS_FONT_BODY_SIZE),0,0,0,CHARMS_FONT_BODY_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_BODY_FAMILY);
    g_hFontCharmsBold    = CreateFontW(-ScaleDpi(CHARMS_FONT_BODY_SIZE),0,0,0,CHARMS_FONT_BODY_BOLD_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_BODY_FAMILY);
    // Same metrics as the variants above - kept as separate objects only so
    // the slide/settle swap (see DrawCharmsStyleFlyout) stays a no-op visually.
    g_hFontCharmsTitleAA   = CreateFontW(-ScaleDpi(CHARMS_FONT_TITLE_SIZE),0,0,0,CHARMS_FONT_TITLE_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_TITLE_FAMILY);
    g_hFontCharmsSectionAA = CreateFontW(-ScaleDpi(CHARMS_FONT_SECTION_SIZE),0,0,0,CHARMS_FONT_SECTION_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_SECTION_FAMILY);
    g_hFontCharmsNormalAA  = CreateFontW(-ScaleDpi(CHARMS_FONT_BODY_SIZE),0,0,0,CHARMS_FONT_BODY_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_BODY_FAMILY);
    g_hFontCharmsBoldAA    = CreateFontW(-ScaleDpi(CHARMS_FONT_BODY_SIZE),0,0,0,CHARMS_FONT_BODY_BOLD_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_BODY_FAMILY);
    // "View Connection Settings" link font.
    g_hFontCharmsLink   = CreateFontW(-ScaleDpi(CHARMS_FONT_LINK_SIZE),0,0,0,CHARMS_FONT_LINK_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_LINK_FAMILY);
    g_hFontCharmsLinkAA = CreateFontW(-ScaleDpi(CHARMS_FONT_LINK_SIZE),0,0,0,CHARMS_FONT_LINK_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_LINK_FAMILY);
    // Expanded-row fonts (checkbox label + owner-drawn button labels).
    g_hFontCharmsExpanded    = CreateFontW(-ScaleDpi(CHARMS_EXP_TEXT_SIZE),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI");
    g_hFontCharmsExpandedBtn = CreateFontW(-ScaleDpi(CHARMS_EXP_BTN_TEXT_SIZE),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,L"Segoe UI");
    // Fonts for connection status.
    g_hFontCharmsConnected = CreateFontW(-ScaleDpi(CHARMS_FONT_CONNECTED_SIZE),0,0,0,CHARMS_FONT_CONNECTED_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_CONNECTED_FAMILY);
    g_hFontCharmsConnectedWifi = CreateFontW(-ScaleDpi(CHARMS_FONT_CONNECTEDWIFI_SIZE),0,0,0,CHARMS_FONT_CONNECTEDWIFI_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_CONNECTEDWIFI_FAMILY);
    // Light twin of the body font for the connected name / "Connected".
    g_hFontCharmsLight = CreateFontW(-ScaleDpi(CHARMS_FONT_BODY_SIZE),0,0,0,CHARMS_FONT_LIGHT_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_LIGHT_FAMILY);
    g_hFontCharmsLightAA = CreateFontW(-ScaleDpi(CHARMS_FONT_BODY_SIZE),0,0,0,CHARMS_FONT_LIGHT_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_LIGHT_FAMILY);
    g_hFontCharmsConnectedAA = CreateFontW(-ScaleDpi(CHARMS_FONT_CONNECTED_SIZE),0,0,0,CHARMS_FONT_CONNECTED_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_CONNECTED_FAMILY);
    g_hFontCharmsConnectedWifiAA = CreateFontW(-ScaleDpi(CHARMS_FONT_CONNECTEDWIFI_SIZE),0,0,0,CHARMS_FONT_CONNECTEDWIFI_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_CONNECTEDWIFI_FAMILY);
    g_hFontCharmsPwLabel = CreateFontW(-ScaleDpi(CHARMS_PW_LABEL_SIZE),0,0,0,CHARMS_FONT_BODY_WEIGHT,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,CHARMS_FONT_BODY_FAMILY);
}

void FreeGlobalFonts() {
    if (g_hFontNormal)    { DeleteObject(g_hFontNormal);    g_hFontNormal    = NULL; }
    if (g_hFontBold)      { DeleteObject(g_hFontBold);      g_hFontBold      = NULL; }
    if (g_hFontUnderline) { DeleteObject(g_hFontUnderline); g_hFontUnderline = NULL; }
    if (g_hFontButton)    { DeleteObject(g_hFontButton);    g_hFontButton    = NULL; }
    if (g_hFontCheckbox)  { DeleteObject(g_hFontCheckbox);  g_hFontCheckbox  = NULL; }
    if (g_hFontArrow)     { DeleteObject(g_hFontArrow);     g_hFontArrow     = NULL; }
    if (g_hFontCharmsTitle)   { DeleteObject(g_hFontCharmsTitle);   g_hFontCharmsTitle   = NULL; }
    if (g_hFontCharmsSection) { DeleteObject(g_hFontCharmsSection); g_hFontCharmsSection = NULL; }
    if (g_hFontCharmsTitleAA)   { DeleteObject(g_hFontCharmsTitleAA);   g_hFontCharmsTitleAA   = NULL; }
    if (g_hFontCharmsSectionAA) { DeleteObject(g_hFontCharmsSectionAA); g_hFontCharmsSectionAA = NULL; }
    if (g_hFontCharmsNormal)    { DeleteObject(g_hFontCharmsNormal);    g_hFontCharmsNormal    = NULL; }
    if (g_hFontCharmsBold)      { DeleteObject(g_hFontCharmsBold);      g_hFontCharmsBold      = NULL; }
    if (g_hFontCharmsNormalAA)  { DeleteObject(g_hFontCharmsNormalAA);  g_hFontCharmsNormalAA  = NULL; }
    if (g_hFontCharmsBoldAA)    { DeleteObject(g_hFontCharmsBoldAA);    g_hFontCharmsBoldAA    = NULL; }
    if (g_hFontCharmsLink)      { DeleteObject(g_hFontCharmsLink);      g_hFontCharmsLink      = NULL; }
    if (g_hFontCharmsLinkAA)    { DeleteObject(g_hFontCharmsLinkAA);    g_hFontCharmsLinkAA    = NULL; }
    if (g_hFontCharmsExpanded)    { DeleteObject(g_hFontCharmsExpanded);    g_hFontCharmsExpanded    = NULL; }
    if (g_hFontCharmsExpandedBtn) { DeleteObject(g_hFontCharmsExpandedBtn); g_hFontCharmsExpandedBtn = NULL; }
    if (g_hFontCharmsLight)       { DeleteObject(g_hFontCharmsLight);       g_hFontCharmsLight       = NULL; }
    if (g_hFontCharmsLightAA)       { DeleteObject(g_hFontCharmsLightAA);       g_hFontCharmsLightAA       = NULL; }
    if (g_hFontCharmsConnectedAA)   { DeleteObject(g_hFontCharmsConnectedAA);   g_hFontCharmsConnectedAA   = NULL; }
    if (g_hFontCharmsConnectedWifiAA) { DeleteObject(g_hFontCharmsConnectedWifiAA); g_hFontCharmsConnectedWifiAA = NULL; }
    if (g_hFontCharmsPwLabel)     { DeleteObject(g_hFontCharmsPwLabel);     g_hFontCharmsPwLabel     = NULL; }
    if (g_hFontCharmsConnected)   { DeleteObject(g_hFontCharmsConnected);   g_hFontCharmsConnected   = NULL; }
    if (g_hFontCharmsConnectedWifi) { DeleteObject(g_hFontCharmsConnectedWifi); g_hFontCharmsConnectedWifi = NULL; }
}

BOOL SafeToAccessUI() {
    return (g_Ctx.refCount > 0 && !g_Ctx.isUninitializing && g_hWndFlyout && IsWindow(g_hWndFlyout));
}


static LONGLONG CharmsQpcNow() {
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return c.QuadPart;
}

static float CharmsEase(float t, BOOL easeOut) {
    if (t <= 0.f) return 0.f;
    if (t >= 1.f) return 1.f;
    if (easeOut) {
        // Normalized exponential decay: (1-e^(-k*t)) / (1-e^(-k)).
        // Frame-tracking a real Windows 8 recording shows BOTH enter and exit
        // open with a very fast movement (a third of the travel in the first
        // ~5% of the time) and then decelerate through a long tail - the last
        // pixels visibly crawl for hundreds of ms. A cubic ease-out reaches
        // the destination too abruptly and kills that floaty settle.
        // CHARMS_EASE_OUT_DECEL (k) is the single knob that sets how strongly
        // the curve brakes toward the end; the normalization guarantees the
        // layer still lands exactly on its destination at t = 1.
        const float k = CHARMS_EASE_OUT_DECEL;
        const float num = 1.f - expf(-k * t);
        const float den = 1.f - expf(-k);
        return num / den;
    }
    // Cubic ease-in: t^3 (kept for callers that still want an accelerating
    // curve; unused by the pane/title/content Charms motion as of this fix).
    return t * t * t;
}

static int CharmsEaseOffset(double elapsedMs, int from, int to, int durMs, int delayMs,
                            BOOL easeOut, BOOL* done) {
    if (durMs <= 0) { if (done) *done = TRUE; return to; }
    double e = elapsedMs - (double)delayMs;
    float t = (float)(e / (double)durMs);
    BOOL d = (t >= 1.f);
    if (t < 0.f) t = 0.f;
    if (t > 1.f) t = 1.f;
    float ee = CharmsEase(t, easeOut);
    float dist = (float)(to - from) * ee;
    // Sub-pixel tail settle (see CHARMS_TAIL_SNAP_PX): the curve is untouched,
    // we just stop rendering the final fraction of a pixel that GDI could only
    // display as 1px micro-steps (perceived as vibration).
    if (fabsf((float)(to - from) - dist) < CHARMS_TAIL_SNAP_PX)
        dist = (float)(to - from);
    int v = from + (int)(dist + (dist >= 0.f ? 0.5f : -0.5f));
    if (d) v = to;
    if (done) *done = d;
    return v;
}

static void CharmsLayerPrepare(BOOL slidingIn, BOOL reversing, int liveOffset, int extra,
                               int fullDur, int delayIn,
                               int* from, int* to, int* dur, int* delay) {
    int dest = slidingIn ? 0 : extra;
    int start = reversing ? liveOffset : (slidingIn ? extra : 0);
    int remain = start - dest;
    if (remain < 0) remain = -remain;
    int span = extra >= 0 ? extra : -extra;
    if (span < 1) span = 1;
    int d = 0, del = 0;
    if (remain > 0) {
        d = (int)((long long)fullDur * remain / span);
        if (d < 80) d = 80;
        if (d > fullDur) d = fullDur;
        if (slidingIn && !reversing && delayIn)
            del = delayIn;
        if (del && d < fullDur)
            del = (int)((long long)del * d / fullDur);
    }
    *from = start; *to = dest; *dur = d; *delay = del;
}

static UINT CharmsMonitorRefreshHz(HWND hwnd) {
    MONITORINFOEXW mi;
    ZeroMemory(&mi, sizeof(mi));
    mi.cbSize = sizeof(mi);
    HMONITOR hMon = NULL;
    if (hwnd && IsWindow(hwnd))
        hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!hMon && g_CharmsDockW > 0) {
        RECT rc = { g_CharmsDockX, g_CharmsDockY,
                    g_CharmsDockX + g_CharmsDockW, g_CharmsDockY + g_CharmsDockH };
        hMon = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);
    }
    DEVMODEW dm;
    ZeroMemory(&dm, sizeof(dm));
    dm.dmSize = sizeof(dm);
    if (hMon && GetMonitorInfoW(hMon, (MONITORINFO*)&mi)) {
        if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)
            && dm.dmDisplayFrequency >= 20 && dm.dmDisplayFrequency <= 360)
            return (UINT)dm.dmDisplayFrequency;
    }
    ZeroMemory(&dm, sizeof(dm));
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsW(NULL, ENUM_CURRENT_SETTINGS, &dm)
        && dm.dmDisplayFrequency >= 20 && dm.dmDisplayFrequency <= 360)
        return (UINT)dm.dmDisplayFrequency;
    return 60;
}

static void CharmsEnsurePaintBuffer(HWND hwnd) {
    if (g_hdcMemPaint && g_memPaintWidth == WINDOW_WIDTH && g_memPaintHeight == WINDOW_HEIGHT)
        return;
    HDC hdcRef = (hwnd && IsWindow(hwnd)) ? GetDC(hwnd) : GetDC(NULL);
    if (!hdcRef) return;
    if (g_hdcMemPaint) { DeleteDC(g_hdcMemPaint); g_hdcMemPaint = NULL; }
    if (g_hbmMemPaint) { DeleteObject(g_hbmMemPaint); g_hbmMemPaint = NULL; }
    g_hdcMemPaint = CreateCompatibleDC(hdcRef);
    g_hbmMemPaint = CreateCompatibleBitmap(hdcRef, WINDOW_WIDTH, WINDOW_HEIGHT);
    g_memPaintWidth  = WINDOW_WIDTH;
    g_memPaintHeight = WINDOW_HEIGHT;
    if (hwnd && IsWindow(hwnd)) ReleaseDC(hwnd, hdcRef);
    else ReleaseDC(NULL, hdcRef);
}

static DWORD WINAPI CharmsVsyncThreadProc(LPVOID param) {
    const LONG gen = (LONG)(LONG_PTR)param;

    // Pace one tick per display frame of the monitor the flyout lives on, so
    // the animation always runs at the display's own refresh rate
    // (60/120/144/... Hz) instead of a fixed interval. DwmFlush() locks the
    // thread to the DWM vsync when it works; when it fails - or when it keeps
    // returning at only half the monitor rate (some VMs / basic display
    // drivers pace it at ~30 on a 60Hz screen, and the old Sleep() fallback
    // rounded 16/17ms up to the 15.6ms system timer quantum, i.e. ~31ms,
    // which also landed at ~30fps) - the thread switches to a QPC deadline
    // loop calibrated to the frequency EnumDisplaySettings reports.
    UINT hz = CharmsMonitorRefreshHz(g_hWndFlyout);
    if (hz < 20) hz = 60;
    if (hz > 480) hz = 480;
    LARGE_INTEGER qf;
    QueryPerformanceFrequency(&qf);
    const LONGLONG periodQpc  = qf.QuadPart / (LONGLONG)hz;
    const LONGLONG spinWindow = qf.QuadPart * 3 / 2000;   // 1.5ms spin window

    // Raise the system timer resolution for the lifetime of the animation so
    // the Sleep() below wakes at ~1ms instead of the 15.6ms default quantum.
    typedef UINT (WINAPI *TimePeriodFunc)(UINT);
    HMODULE hWinmm = LoadLibraryW(L"winmm.dll");
    TimePeriodFunc beginPeriod = hWinmm ? (TimePeriodFunc)GetProcAddress(hWinmm, "timeBeginPeriod") : NULL;
    TimePeriodFunc endPeriod   = hWinmm ? (TimePeriodFunc)GetProcAddress(hWinmm, "timeEndPeriod") : NULL;
    BOOL hiRes = (beginPeriod && endPeriod && beginPeriod(1) == 0);

    BOOL useDwm = TRUE;
    LONG slowStreak = 0;
    LONGLONG lastPace = 0;
    LONGLONG nextDeadline = 0;

    while (InterlockedCompareExchange(&g_CharmsVsyncGen, gen, gen) == gen) {
        if (useDwm) {
            HRESULT hr = DwmFlush();
            LONGLONG now = CharmsQpcNow();
            if (SUCCEEDED(hr)) {
                if (lastPace) {
                    // DWM should wake us once per display frame. If it keeps
                    // taking ~2 frames in a row (e.g. 30Hz pacing on a 60Hz
                    // monitor), stop trusting it and pace from the monitor
                    // frequency instead.
                    if (now - lastPace > periodQpc + periodQpc / 2) {
                        if (++slowStreak >= 3) {
                            useDwm = FALSE;
                            nextDeadline = now;
                        }
                    } else {
                        slowStreak = 0;
                    }
                }
                lastPace = now;
            } else {
                useDwm = FALSE;
                nextDeadline = now;
            }
        } else {
            nextDeadline += periodQpc;
            LONGLONG now = CharmsQpcNow();
            if (nextDeadline <= now)          // fell behind (preemption): drop
                nextDeadline = now + periodQpc; // missed frames, never burst
            if (hiRes) {
                while ((nextDeadline - CharmsQpcNow()) > spinWindow)
                    Sleep(1);
            }
            while (CharmsQpcNow() < nextDeadline)
                YieldProcessor();
        }
        if (InterlockedCompareExchange(&g_CharmsVsyncGen, gen, gen) != gen)
            break;
        HWND hwnd = g_hWndFlyout;
        if (!hwnd)
            break;
        if (InterlockedCompareExchange(&g_CharmsTickPosted, 1, 0) == 0) {
            if (!PostMessageW(hwnd, WM_CHARMS_ANIM_TICK, 0, 0))
                InterlockedExchange(&g_CharmsTickPosted, 0);
        }
    }
    if (hiRes) endPeriod(1);
    if (hWinmm) FreeLibrary(hWinmm);
    return 0;
}

static void CharmsVsyncStop(void) {
    InterlockedIncrement(&g_CharmsVsyncGen);
    HANDLE old = g_CharmsVsyncThread;
    g_CharmsVsyncThread = NULL;
    if (old) {
        // A detached pacing thread can otherwise execute inside an unloaded
        // mod DLL. It never waits on the UI thread, so joining is safe here.
        WaitForSingleObject(old, INFINITE);
        CloseHandle(old);
    }
}

static BOOL CharmsVsyncStart(HWND hwnd) {
    CharmsVsyncStop();
    InterlockedExchange(&g_CharmsTickPosted, 0);
    UINT hz = CharmsMonitorRefreshHz(hwnd);
    if (hz < 20) hz = 60;
    g_CharmsRefreshPeriodMs = (UINT)((1000u + hz / 2u) / hz);
    if (g_CharmsRefreshPeriodMs < 3) g_CharmsRefreshPeriodMs = 3;
    LONG gen = InterlockedIncrement(&g_CharmsVsyncGen);
    HANDLE h = CreateThread(NULL, 0, CharmsVsyncThreadProc, (LPVOID)(LONG_PTR)gen, 0, NULL);
    g_CharmsVsyncThread = h;
    return h != NULL;
}

// Clip the moving pane to the target monitor so a multi-monitor setup
// doesn't briefly show the HWND on the display to the right.


static void CharmsEnsureLayered(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (!(ex & WS_EX_LAYERED))
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex | WS_EX_LAYERED);
    // Pick a different transparent key if the user selected magenta.
    g_CharmsColorKey = CharmsPaneBg() == CHARMS_KEY_COLOR ? RGB(1,254,0) : CHARMS_KEY_COLOR;
    SetLayeredWindowAttributes(hwnd, g_CharmsColorKey, 255, LWA_COLORKEY);
}

static void CharmsApplyFrame(HWND hwnd, int x) {
    if (!hwnd || !IsWindow(hwnd)) return;
    g_CharmsAnimCurX = x;
    int px = x - g_CharmsDockX;
    if (px < 0) px = 0;
    if (px > g_CharmsDockW) px = g_CharmsDockW;
    g_CharmsPaneOffsetX = px;
    if (g_CharmsDockW > 0) {
        RECT rc = {};
        GetWindowRect(hwnd, &rc);
        if (rc.left != g_CharmsDockX || rc.top != g_CharmsDockY
            || (rc.right - rc.left) != g_CharmsDockW
            || (rc.bottom - rc.top) != g_CharmsDockH) {
            SetWindowPos(hwnd, HWND_TOPMOST, g_CharmsDockX, g_CharmsDockY,
                         g_CharmsDockW, g_CharmsDockH,
                         SWP_NOACTIVATE | SWP_NOSENDCHANGING | SWP_NOREDRAW);
        }
    }
}

static void CharmsAnimStop(HWND hwnd, BOOL hideWindow) {
    if (g_CharmsAnimTimer && hwnd && IsWindow(hwnd))
        KillTimer(hwnd, CHARMS_ANIM_TIMER_ID);
    g_CharmsAnimTimer = 0;
    CharmsVsyncStop();
    g_CharmsAnimState = CHARMS_ANIM_NONE;
    g_CharmsContentOffsetX = 0;
    g_CharmsPaneOffsetX = 0;
    g_CharmsContentFrom = g_CharmsContentTo = 0;
    g_CharmsContentDurationMs = g_CharmsContentDelayMs = 0;
    g_CharmsTitleOffsetX = 0;
    g_CharmsTitleFrom = g_CharmsTitleTo = 0;
    g_CharmsTitleDurationMs = g_CharmsTitleDelayMs = 0;
    if (hwnd && IsWindow(hwnd)) {
        if (hideWindow) {
            KillTimer(hwnd, CHARMS_FINISH_TIMER_ID);
            KillTimer(hwnd, CHARMS_CLICKAWAY_TIMER_ID);
            g_CharmsRefreshWhenIdle = FALSE;
            ShowWindow(hwnd, SW_HIDE);
            if (g_RefreshTimer) { KillTimer(hwnd, g_RefreshTimer); g_RefreshTimer = 0; }
        } else {
            g_CharmsAnimCurX = g_CharmsDockX;
            g_CharmsPaneOffsetX = 0;
            SetTimer(hwnd, CHARMS_FINISH_TIMER_ID, 400, NULL);
        }
    }
}

static void CharmsAnimTick(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || g_CharmsAnimState == CHARMS_ANIM_NONE)
        return;
    if (g_CharmsAnimQpcFreq <= 0 || g_CharmsAnimDurationMs <= 0) {
        CharmsAnimStop(hwnd, g_CharmsAnimState == CHARMS_ANIM_OUT);
        return;
    }
    double elapsedMs = (double)(CharmsQpcNow() - g_CharmsAnimStartQpc) * 1000.0
                       / (double)g_CharmsAnimQpcFreq;

    // Blue pane (HWND) motion.
    float tPane = (g_CharmsAnimDurationMs > 0)
                  ? (float)(elapsedMs / (double)g_CharmsAnimDurationMs)
                  : 1.f;
    BOOL paneDone = (tPane >= 1.f);
    if (tPane < 0.f) tPane = 0.f;
    if (tPane > 1.f) tPane = 1.f;
    // Both directions decelerate to a stop (exponential ease-out) - measured
    // from a native Windows 8 recording, the exit is NOT a fast
    // accelerate-away; it slows down and settles exactly like the enter does.
    float ePane = CharmsEase(tPane, /*easeOut=*/TRUE);
    float distP = (float)(g_CharmsAnimToX - g_CharmsAnimFromX) * ePane;
    // Same sub-pixel tail settle as the text layers (CHARMS_TAIL_SNAP_PX):
    // the pane's final fraction of a pixel would only tick on integer GDI.
    if (fabsf((float)(g_CharmsAnimToX - g_CharmsAnimFromX) - distP) < CHARMS_TAIL_SNAP_PX)
        distP = (float)(g_CharmsAnimToX - g_CharmsAnimFromX);
    int x = g_CharmsAnimFromX + (int)(distP + (distP >= 0.f ? 0.5f : -0.5f));
    if (paneDone) x = g_CharmsAnimToX;
    if (x != g_CharmsAnimCurX)
        CharmsApplyFrame(hwnd, x);

    BOOL easeOut = TRUE;
    BOOL contentDone = TRUE;
    g_CharmsContentOffsetX = CharmsEaseOffset(elapsedMs, g_CharmsContentFrom, g_CharmsContentTo,
        g_CharmsContentDurationMs, g_CharmsContentDelayMs, easeOut, &contentDone);
    BOOL titleDone = TRUE;
    g_CharmsTitleOffsetX = CharmsEaseOffset(elapsedMs, g_CharmsTitleFrom, g_CharmsTitleTo,
        g_CharmsTitleDurationMs, g_CharmsTitleDelayMs, easeOut, &titleDone);

    RedrawWindow(hwnd, NULL, NULL, RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);

    if (paneDone && contentDone && titleDone) {
        BOOL hide = (g_CharmsAnimState == CHARMS_ANIM_OUT);
        CharmsAnimStop(hwnd, hide);
    }
}

static void CharmsAnimStart(HWND hwnd, BOOL slidingIn) {
    if (!hwnd || !IsWindow(hwnd))
        return;
    if (g_CharmsBlockAnim)
        return;
    BOOL animations = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0) && !animations) {
        CharmsAnimStop(hwnd, !slidingIn);
        if (slidingIn) {
            CharmsEnsureLayered(hwnd);
            CharmsApplyFrame(hwnd, g_CharmsDockX);
            ShowWindow(hwnd, SW_SHOW);
            g_CharmsLBtnSawDown = TRUE;
            SetTimer(hwnd, CHARMS_CLICKAWAY_TIMER_ID, 50, NULL);
            SetForegroundWindow(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return;
    }
    if (g_CharmsDockW <= 0 || g_CharmsDockH <= 0) {
        if (slidingIn) ShowWindow(hwnd, SW_SHOW);
        else {
            ShowWindow(hwnd, SW_HIDE);
            if (g_RefreshTimer) { KillTimer(hwnd, g_RefreshTimer); g_RefreshTimer = 0; }
        }
        return;
    }

    int destX = slidingIn ? g_CharmsDockX : (g_CharmsDockX + g_CharmsDockW);
    BOOL visible = IsWindowVisible(hwnd);

    int newState = slidingIn ? CHARMS_ANIM_IN : CHARMS_ANIM_OUT;

    if (g_CharmsAnimState == CHARMS_ANIM_NONE) {
        if (slidingIn && visible)
            return;
        if (!slidingIn && !visible)
            return;
    } else if (g_CharmsAnimState == newState) {
        return;
    }

    // Logical pane X, not GetWindowRect: the HWND stays docked.
    int startX;
    if (g_CharmsAnimState != CHARMS_ANIM_NONE)
        startX = g_CharmsAnimCurX;
    else if (visible)
        startX = g_CharmsDockX;
    else
        startX = g_CharmsDockX + g_CharmsDockW;

    if (startX == destX) {
        CharmsAnimStop(hwnd, !slidingIn);
        if (slidingIn) {
            CharmsApplyFrame(hwnd, destX);
            ShowWindow(hwnd, SW_SHOW);
        }
        return;
    }

    int fullTravel = g_CharmsDockW > 0 ? g_CharmsDockW : 1;
    int remain = startX - destX;
    if (remain < 0) remain = -remain;
    int fullDuration = slidingIn ? CHARMS_SLIDE_IN_MS : CHARMS_SLIDE_OUT_MS;
    // Reverse-scale the remaining distance so interrupting a slide feels
    // like the original Win8 compositor reversing the same motion.
    int duration = (int)((long long)fullDuration * remain / fullTravel);
    if (duration < 80) duration = 80;
    if (duration > fullDuration) duration = fullDuration;

    if (g_CharmsAnimQpcFreq <= 0) {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        g_CharmsAnimQpcFreq = f.QuadPart;
        if (g_CharmsAnimQpcFreq <= 0) g_CharmsAnimQpcFreq = 1;
    }

    BOOL reversing = (g_CharmsAnimState != CHARMS_ANIM_NONE);
    // Positive extra = enter from the right of the pane (right-to-left).
    // The recording shows the labels sliding on their own ONLY while the pane
    // enters; while exiting they stay glued to the pane (constant relative
    // offset), so the exit extra travel is 0 and the pane's slide carries them.
    int extraTitle = 0;
    int extra = 0;
    if (slidingIn) {
        extraTitle = ScaleDpi(CHARMS_TITLE_OFFSET_BASE);
        if (extraTitle < 1) extraTitle = 1;
        extra = ScaleDpi(CHARMS_CONTENT_OFFSET_BASE);
        if (extra < 1) extra = 1;
    }

    g_CharmsAnimFromX      = startX;
    g_CharmsAnimToX        = destX;
    g_CharmsAnimDurationMs = duration;
    g_CharmsAnimState      = newState;
    CharmsLayerPrepare(slidingIn, reversing, g_CharmsTitleOffsetX, extraTitle,
        slidingIn ? CHARMS_TITLE_IN_MS : CHARMS_TITLE_OUT_MS, 0,
        &g_CharmsTitleFrom, &g_CharmsTitleTo,
        &g_CharmsTitleDurationMs, &g_CharmsTitleDelayMs);
    g_CharmsTitleOffsetX = g_CharmsTitleFrom;
    CharmsLayerPrepare(slidingIn, reversing, g_CharmsContentOffsetX, extra,
        slidingIn ? CHARMS_CONTENT_IN_MS : CHARMS_CONTENT_OUT_MS,
        CHARMS_CONTENT_DELAY_IN_MS,
        &g_CharmsContentFrom, &g_CharmsContentTo,
        &g_CharmsContentDurationMs, &g_CharmsContentDelayMs);
    g_CharmsContentOffsetX = g_CharmsContentFrom;

    if (!slidingIn && g_RefreshTimer) {
        KillTimer(hwnd, g_RefreshTimer);
        g_RefreshTimer = 0;
    }

    CharmsEnsureLayered(hwnd);
    CharmsEnsurePaintBuffer(hwnd);

    UINT hz = CharmsMonitorRefreshHz(hwnd);
    if (hz < 20) hz = 60;
    g_CharmsRefreshPeriodMs = (UINT)((1000u + hz / 2u) / hz);
    // Start one refresh late so the first painted frame already has a
    // sliver of the pane on-screen instead of a fully off-screen blank.
    g_CharmsAnimStartQpc = CharmsQpcNow()
        - (g_CharmsAnimQpcFreq * (LONGLONG)g_CharmsRefreshPeriodMs / 1000);

    // Park at the start frame before the window becomes visible so the
    // first painted pixels are already off-screen / clipped.
    CharmsApplyFrame(hwnd, startX);
    if (slidingIn && !visible)
        ShowWindow(hwnd, SW_SHOW);

    if (g_CharmsAnimTimer) {
        KillTimer(hwnd, CHARMS_ANIM_TIMER_ID);
        g_CharmsAnimTimer = 0;
    }
    // Drive ticks from DWM vsync (PostMessage) so Explorer's coalesced
    // WM_TIMER cannot drop us to ~15 frames. Fall back to a 1ms timer.
    if (!CharmsVsyncStart(hwnd)) {
        g_CharmsAnimTimer = SetTimer(hwnd, CHARMS_ANIM_TIMER_ID, 1, NULL);
    } else {
        g_CharmsAnimTimer = 1;
    }
    CharmsAnimTick(hwnd);
    if (slidingIn) {
        g_CharmsLBtnSawDown = TRUE; // ignore the tray click that opened us
        SetTimer(hwnd, CHARMS_CLICKAWAY_TIMER_ID, 50, NULL);
        SetForegroundWindow(hwnd);
    }
}

static BOOL IsFlyoutOpenForToggle(void) {
    if (!g_hWndFlyout || !IsWindow(g_hWndFlyout))
        return FALSE;
    // A slide-out in progress is treated as "closing", so a second click
    // reverses it back open (same as the original Charms pane).
    if (g_CharmsAnimState == CHARMS_ANIM_OUT)
        return FALSE;
    return IsWindowVisible(g_hWndFlyout);
}

static void ShowFlyoutVisual(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    RequestAirplaneState(FALSE);
    if (!g_Settings.styleWin8) RequestWifiRadio(FALSE);
    SetTimer(hwnd, AIRPLANE_POLL_TIMER, 5000, NULL);
    {
        CharmsSetPasswordReveal(false); g_CharmsPwPage = FALSE; g_CharmsPwPageRow = -1;
        CharmsAnimStart(hwnd, TRUE);
        return;
    }
    ShowWindow(hwnd, SW_SHOW);
}

static void HideFlyoutVisual(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    CharmsSetPasswordReveal(false);
    {
        CharmsAnimStart(hwnd, FALSE);
        return;
    }
    ShowWindow(hwnd, SW_HIDE);
}

void PositionWindowNearTray(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;

    // Dock a full-height panel to the right edge of the monitor, like the
    // Windows 8 Charms "Networks" pane. The Edge UI slide is driven by
    // CharmsAnimStart(); this only publishes the dock rect (and snaps there
    // if the pane is already fully open).
    {
        RECT rcIcon = {};
        BOOL haveIcon = GetNetworkIconScreenRect(&rcIcon);
        HMONITOR hMon = NULL;
        if (haveIcon)
            hMon = MonitorFromRect(&rcIcon, MONITOR_DEFAULTTONEAREST);
        if (!hMon)
            hMon = MonitorFromWindow(FindWindowW(L"Shell_TrayWnd", NULL), MONITOR_DEFAULTTONEAREST);

        MONITORINFO mi = { sizeof(mi) };
        RECT rcMon;
        if (hMon && GetMonitorInfoW(hMon, &mi))
            rcMon = mi.rcMonitor;
        else if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcMon, 0)) {
            rcMon.left = 0; rcMon.top = 0;
            rcMon.right = GetSystemMetrics(SM_CXSCREEN);
            rcMon.bottom = GetSystemMetrics(SM_CYSCREEN);
        }

        int panelW = ScaleDpi(CHARMS_PANEL_WIDTH_BASE);
        int panelH = rcMon.bottom - rcMon.top;
        WINDOW_WIDTH  = panelW;
        WINDOW_HEIGHT = panelH;

        int x = rcMon.right - panelW;
        int y = rcMon.top;
        g_CharmsDockX = x;
        g_CharmsDockY = y;
        g_CharmsDockW = panelW;
        g_CharmsDockH = panelH;
        g_CharmsMonitorRect = rcMon;

        if (g_CharmsAnimState != CHARMS_ANIM_NONE) {
            // Keep the running slide aimed at the (possibly updated) dock.
            g_CharmsAnimToX = (g_CharmsAnimState == CHARMS_ANIM_IN)
                              ? g_CharmsDockX
                              : (g_CharmsDockX + g_CharmsDockW);
            return;
        }

        // Always sit on the dock. The slide is a clip+draw offset, so
        // parking off-screen is unnecessary (and Win10 yanks it back).
        if (g_CharmsAnimState == CHARMS_ANIM_NONE)
            g_CharmsAnimCurX = IsWindowVisible(hwnd) ? x : (x + panelW);
        SetWindowPos(hwnd, HWND_TOPMOST, x, y, panelW, panelH,
                     SWP_NOACTIVATE | SWP_NOREDRAW);
        return;
    }

}


// -------------------------------------------------------
// Fallback flags for IP Helper & NLM in case SDK headers lack them
// -------------------------------------------------------
#ifndef GAA_FLAG_SKIP_UNICAST
#define GAA_FLAG_SKIP_UNICAST 0x0001
#endif
#ifndef GAA_FLAG_SKIP_ANYCAST
#define GAA_FLAG_SKIP_ANYCAST 0x0002
#endif
#ifndef GAA_FLAG_SKIP_MULTICAST
#define GAA_FLAG_SKIP_MULTICAST 0x0004
#endif
#ifndef GAA_FLAG_SKIP_DNS_SERVER
#define GAA_FLAG_SKIP_DNS_SERVER 0x0008
#endif
#ifndef IF_TYPE_ETHERNET_CSMACD
#define IF_TYPE_ETHERNET_CSMACD 6
#endif
#ifndef IF_TYPE_FASTETHER
#define IF_TYPE_FASTETHER 62
#endif
#ifndef IF_TYPE_GIGABITETHERNET
#define IF_TYPE_GIGABITETHERNET 117
#endif
#ifndef NLM_ENUM_NETWORK_CONNECTED
#define NLM_ENUM_NETWORK_CONNECTED ((NLM_ENUM_NETWORK)1)
#endif

// -------------------------------------------------------
// WLAN data refresh
// -------------------------------------------------------
static GUID g_WlanInterfaceGuids[16];
static int  g_WlanInterfaceCount = 0;

struct ProfileMatchCacheEntry {
    GUID adapter; std::wstring name; DOT11_AUTH_ALGORITHM auth;
    DOT11_CIPHER_ALGORITHM cipher; BOOL matches; ULONGLONG timestamp; LONG generation;
};
static std::vector<ProfileMatchCacheEntry> g_profileMatchCache;
static volatile LONG g_profileCacheGeneration = 0;

// Display is necessarily a convention: an SSID is bytes, not a declared
// encoding. Strict UTF-8 first; invalid input maps each byte to U+00xx.
// The connection/matching path always keeps DOT11_SSID unchanged.
static void FormatRawSsid(const DOT11_SSID& raw, WCHAR (&display)[33]) {
    size_t len = raw.uSSIDLength < 32 ? raw.uSSIDLength : 32;
    if (!len) {
        StringCchCopyW(display, ARRAYSIZE(display), LOC(STR_HIDDEN_NETWORK));
        return;
    }
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
        reinterpret_cast<LPCCH>(raw.ucSSID), static_cast<int>(len), display, 32);
    if (!count) {
        count = static_cast<int>(len);
        for (int i = 0; i < count; ++i) display[i] = raw.ucSSID[i];
    }
    for (int i = 0; i < count; ++i) {
        if (display[i] == 0) display[i] = 0x2400;
        else if (display[i] < 0x20 || (display[i] >= 0x7f && display[i] <= 0x9f))
            display[i] = 0xfffd;
    }
    display[count] = L'\0';
}

void RefreshWifiData(HANDLE hClient) {
    if (!hClient) return;
    static DWORD lastValidRefresh = 0;
    DWORD now = GetTickCount();
    PWLAN_INTERFACE_INFO_LIST pIfList = NULL;
    if (WlanEnumInterfaces(hClient, NULL, &pIfList) != ERROR_SUCCESS) return;
    
    int localWlanIfCount = 0;
    GUID localWlanIfGuids[16];
    if (pIfList) {
        for (DWORD i = 0; i < pIfList->dwNumberOfItems && localWlanIfCount < 16; i++) {
            localWlanIfGuids[localWlanIfCount++] = pIfList->InterfaceInfo[i].InterfaceGuid;
        }
    }
    EnterCriticalSection(&g_Ctx.csLock);
    g_WlanInterfaceCount = localWlanIfCount;
    for (int i = 0; i < localWlanIfCount; i++)
        g_WlanInterfaceGuids[i] = localWlanIfGuids[i];
    g_CharmsHasWifiAdapter = (localWlanIfCount > 0) ? TRUE : FALSE;
    LeaveCriticalSection(&g_Ctx.csLock);
    WifiNetworkItem tempList[50];
    int tempCount = 0;
    ZeroMemory(tempList, sizeof(tempList));
    for (DWORD i = 0; pIfList && i < pIfList->dwNumberOfItems; i++) {
        WLAN_INTERFACE_INFO IfInfo = pIfList->InterfaceInfo[i];
        PWLAN_AVAILABLE_NETWORK_LIST pBssList  = NULL;
        PWLAN_PROFILE_INFO_LIST      pProfList = NULL;
        WlanGetProfileList(hClient, &IfInfo.InterfaceGuid, NULL, &pProfList);
        if (WlanGetAvailableNetworkList(hClient, &IfInfo.InterfaceGuid,
                WLAN_AVAILABLE_NETWORK_INCLUDE_ALL_MANUAL_HIDDEN_PROFILES,
                NULL, &pBssList) == ERROR_SUCCESS) {
            for (DWORD j = 0; j < pBssList->dwNumberOfItems && tempCount < 50; j++) {
                WLAN_AVAILABLE_NETWORK network = pBssList->Network[j];
                FormatRawSsid(network.dot11Ssid, tempList[tempCount].ssid);
                BOOL duplicate = FALSE;
                int sameSsidVariants = 0;
                for (int d = 0; d < tempCount; d++) {
                    const DOT11_SSID& previous = tempList[d].rawSsid;
                    const DOT11_SSID& current = network.dot11Ssid;
                    BOOL sameSsid = IsEqualGUID(tempList[d].interfaceGuid, IfInfo.InterfaceGuid) &&
                        current.uSSIDLength <= 32 && previous.uSSIDLength == current.uSSIDLength &&
                        memcmp(previous.ucSSID, current.ucSSID, current.uSSIDLength) == 0;
                    if (!sameSsid) continue;
                    BOOL sameSecurity =
                        (tempList[d].isSecured == (BOOL)network.bSecurityEnabled) &&
                        (tempList[d].dot11BssType == network.dot11BssType) &&
                        (tempList[d].authAlgorithm == network.dot11DefaultAuthAlgorithm) &&
                        (tempList[d].cipherAlgorithm == network.dot11DefaultCipherAlgorithm);
                    if (sameSecurity) {
                        if (network.wlanSignalQuality > tempList[d].signalQuality)
                            tempList[d].signalQuality = network.wlanSignalQuality;
                        if (network.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED)
                            tempList[d].connState = CONN_STATE_CONNECTED;
                        duplicate = TRUE;
                        break;
                    }
                    sameSsidVariants++;
                }
                if (duplicate) continue;
                tempList[tempCount].rawSsid = network.dot11Ssid;
                tempList[tempCount].isSecured = network.bSecurityEnabled;
                tempList[tempCount].signalQuality = network.wlanSignalQuality;
                tempList[tempCount].interfaceGuid = IfInfo.InterfaceGuid;
                tempList[tempCount].dot11BssType = network.dot11BssType;
                tempList[tempCount].hasProfile = FALSE;
                tempList[tempCount].hasInternetAccess = FALSE;
                tempList[tempCount].connState = (network.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) ? CONN_STATE_CONNECTED : CONN_STATE_IDLE;
                tempList[tempCount].operationStartTime = 0;
                tempList[tempCount].authAlgorithm = network.dot11DefaultAuthAlgorithm;
                tempList[tempCount].cipherAlgorithm = network.dot11DefaultCipherAlgorithm;
                tempList[tempCount].displaySuffix = (sameSsidVariants > 0) ? (sameSsidVariants + 1) : 0;
                tempList[tempCount].hasBssid = FALSE;
                ZeroMemory(tempList[tempCount].bssid, sizeof(tempList[tempCount].bssid));
                // WLAN AutoConfig chooses the access point when connecting.
                if (pProfList) {
                    for (DWORD p = 0; p < pProfList->dwNumberOfItems; p++) {
                        const WCHAR* expectedProfile = (network.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE) && network.strProfileName[0]
                            ? network.strProfileName : tempList[tempCount].ssid;
                        if (wcscmp(pProfList->ProfileInfo[p].strProfileName, expectedProfile) != 0)
                            continue;
                        LONG generation = InterlockedCompareExchange(&g_profileCacheGeneration, 0, 0);
                        ULONGLONG now64 = GetTickCount64();
                        BOOL found = FALSE;
                        for (const auto& cached : g_profileMatchCache) {
                            if (cached.generation == generation && now64 - cached.timestamp < 10000 &&
                                IsEqualGUID(cached.adapter, IfInfo.InterfaceGuid) && cached.name == expectedProfile &&
                                cached.auth == tempList[tempCount].authAlgorithm && cached.cipher == tempList[tempCount].cipherAlgorithm) {
                                tempList[tempCount].hasProfile = cached.matches; found = TRUE; break;
                            }
                        }
                        if (!found) {
                            LPWSTR pProfileXml = NULL; DWORD flags = 0;
                            if (WlanGetProfile(hClient, &IfInfo.InterfaceGuid, expectedProfile,
                                               NULL, &pProfileXml, &flags, NULL) == ERROR_SUCCESS && pProfileXml) {
                                BOOL matches = ProfileSecurityMatches(pProfileXml, tempList[tempCount].authAlgorithm,
                                                                     tempList[tempCount].cipherAlgorithm);
                                WlanFreeMemory(pProfileXml);
                                tempList[tempCount].hasProfile = matches;
                                if (g_profileMatchCache.size() >= 64) g_profileMatchCache.erase(g_profileMatchCache.begin());
                                g_profileMatchCache.push_back({IfInfo.InterfaceGuid, expectedProfile,
                                    tempList[tempCount].authAlgorithm, tempList[tempCount].cipherAlgorithm,
                                    matches, now64, generation});
                            }
                        }
                        if (tempList[tempCount].hasProfile)
                            StringCchCopyW(tempList[tempCount].profileName, ARRAYSIZE(tempList[tempCount].profileName), expectedProfile);
                        break;
                    }
                }
                if (tempList[tempCount].connState == CONN_STATE_CONNECTED && tempCount > 0) {
                    WifiNetworkItem tmp;
                    CopyMemory(&tmp, &tempList[0], sizeof(WifiNetworkItem));
                    CopyMemory(&tempList[0], &tempList[tempCount], sizeof(WifiNetworkItem));
                    CopyMemory(&tempList[tempCount], &tmp, sizeof(WifiNetworkItem));
                }
                tempCount++;
            }
            WlanFreeMemory(pBssList);
        }
        if (pProfList) WlanFreeMemory(pProfList);
    }
    WlanFreeMemory(pIfList);
    {
        bool seenConnectedForInterface[64] = {false};
        GUID seenGuids[64];
        int seenCount = 0;
        for (int t = 0; t < tempCount; t++) {
            if (tempList[t].connState != CONN_STATE_CONNECTED) continue;
            int guidIndex = -1;
            for (int g = 0; g < seenCount; g++) {
                if (IsEqualGUID(seenGuids[g], tempList[t].interfaceGuid)) {
                    guidIndex = g;
                    break;
                }
            }
            if (guidIndex == -1 && seenCount < 64) {
                seenGuids[seenCount] = tempList[t].interfaceGuid;
                guidIndex = seenCount;
                seenConnectedForInterface[seenCount] = false;
                seenCount++;
            }
            if (guidIndex >= 0) {
                if (seenConnectedForInterface[guidIndex]) {
                    tempList[t].connState = CONN_STATE_IDLE;
                } else {
                    seenConnectedForInterface[guidIndex] = true;
                }
            }
        }
    }
    BOOL hasInternet = FALSE;
    if (tempCount > 0 && tempList[0].connState == CONN_STATE_CONNECTED) {
        hasInternet = IsInternetConnected();
    }

    EnterCriticalSection(&g_Ctx.csLock);
    if (tempCount > 0 && tempCount <= 50) {
        WCHAR pendingSsid[33] = {0};
        BOOL hadPending = (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount);
        if (hadPending) {
            StringCchCopyW(pendingSsid, ARRAYSIZE(pendingSsid), g_NetworkList[g_PendingConnectIndex].ssid);
            Wh_Log(L"RefreshWifiData: preserving pending state - SSID='%s', index=%d, hasProfile=%d, connState=%d", 
                   pendingSsid, g_PendingConnectIndex, 
                   g_NetworkList[g_PendingConnectIndex].hasProfile,
                   g_NetworkList[g_PendingConnectIndex].connState);
        }
        for (int t = 0; t < tempCount; t++) {
            for (int e = 0; e < g_NetworkCount; e++) {
                if (wcscmp(tempList[t].ssid, g_NetworkList[e].ssid) == 0) {
                    if (g_NetworkList[e].connState == CONN_STATE_CONNECTING ||
                        g_NetworkList[e].connState == CONN_STATE_DISCONNECTING ||
                        g_NetworkList[e].connState == CONN_STATE_ERROR) {
                        tempList[t].connState = g_NetworkList[e].connState;
                        tempList[t].operationStartTime = g_NetworkList[e].operationStartTime;
                    }
                    break;
                }
            }
        }
        CopyMemory(g_NetworkList, tempList, sizeof(WifiNetworkItem) * tempCount);
        g_NetworkCount = tempCount;
        if (hadPending) {
            int newIndex = -1;
            for (int n = 0; n < g_NetworkCount; n++) {
                if (wcscmp(g_NetworkList[n].ssid, pendingSsid) == 0) { newIndex = n; break; }
            }
            if (newIndex >= 0) {
                g_PendingConnectIndex = newIndex;
                Wh_Log(L"RefreshWifiData: updated g_PendingConnectIndex from %d to %d", 
                       (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount) ? g_PendingConnectIndex : -1, 
                       newIndex);
            } else {
                Wh_Log(L"RefreshWifiData: pending SSID '%s' no longer in list, clearing g_PendingConnectIndex", pendingSsid);
                g_PendingConnectIndex = -1;
            }
        }
    } else if (tempCount == 0) {
        if (now - lastValidRefresh > 30000) {
            MOD_LOG_PERIODIC(60000, L"RefreshWifiData: no networks for 30s, clearing all state");
            ZeroMemory(g_NetworkList, sizeof(g_NetworkList));
            g_NetworkCount = 0;
            g_PendingConnectIndex = -1;
        }
    }
    if (tempCount > 0) {
        lastValidRefresh = now;
    }
    // This write belongs inside the lock, like the rest of the list update
    // above: g_NetworkList is shared with the flyout thread, and writing to
    // it after LeaveCriticalSection raced with any concurrent reader.
    if (g_NetworkCount > 0 && g_NetworkList[0].connState == CONN_STATE_CONNECTED) {
        g_NetworkList[0].hasInternetAccess = hasInternet;
    }
    int loggedNetworkCount = g_NetworkCount;
    BOOL loggedConnected = loggedNetworkCount > 0 &&
                           g_NetworkList[0].connState == CONN_STATE_CONNECTED;
    int loggedPendingIndex = g_PendingConnectIndex;
    LeaveCriticalSection(&g_Ctx.csLock);
    // Emit on summary changes and at most once a minute while unchanged.
    static std::atomic<LONGLONG> lastSummary{-1};
    static std::atomic<ULONGLONG> lastSummaryLog{0};
    LONGLONG summary = ((LONGLONG)loggedNetworkCount << 16) |
                       ((LONGLONG)(loggedConnected ? 1 : 0) << 8) |
                       (loggedPendingIndex + 1);
    bool changed = lastSummary.exchange(summary, std::memory_order_relaxed) != summary;
    bool periodic = ShouldLogPeriodic(lastSummaryLog, 60000);
    if (changed || periodic)
        Wh_Log(L"Refresh complete: %d network(s) found, connected: %s, g_PendingConnectIndex=%d",
               loggedNetworkCount, loggedConnected ? L"yes" : L"no", loggedPendingIndex);
}

// -------------------------------------------------------
// Ethernet detection & dynamic window sizing
// -------------------------------------------------------
typedef void (WINAPI *SysFreeStringFunc)(BSTR);
static SysFreeStringFunc pSysFreeString = NULL;

static void SafeSysFreeString(BSTR bstr) {
    if (!bstr) return;
    if (!pSysFreeString) {
        HMODULE hOleAut32 = GetModuleHandleW(L"oleaut32.dll");
        if (!hOleAut32) hOleAut32 = LoadLibraryExW(L"oleaut32.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hOleAut32) {
            pSysFreeString = (SysFreeStringFunc)GetProcAddress(hOleAut32, "SysFreeString");
        }
    }
    if (pSysFreeString) {
        pSysFreeString(bstr);
    }
}

static BOOL ContainsKeywordCI(LPCWSTR str, LPCWSTR keyword) {
    if (!str || !keyword) return FALSE;
    int strLen = lstrlenW(str);
    int kwLen = lstrlenW(keyword);
    if (kwLen > strLen || kwLen == 0) return FALSE;
    for (int i = 0; i <= strLen - kwLen; i++) {
        BOOL match = TRUE;
        for (int j = 0; j < kwLen; j++) {
            if (towlower(str[i + j]) != towlower(keyword[j])) {
                match = FALSE;
                break;
            }
        }
        if (match) return TRUE;
    }
    return FALSE;
}

static BOOL IsEthernetIfType(ULONG ifType) {
    return ifType == IF_TYPE_ETHERNET_CSMACD ||
           ifType == IF_TYPE_FASTETHER ||
           ifType == IF_TYPE_GIGABITETHERNET;
}

static BOOL IsVirtualOrNonEthernetAdapter(const IP_ADAPTER_ADDRESSES* adapter) {
    if (!adapter) return FALSE;

    if (!IsEthernetIfType(adapter->IfType))
        return TRUE;

    // Prefer language-independent interface metadata. Adapter descriptions and
    // friendly names can come from localized driver INFs, so generic English
    // words such as "virtual", "wireless" or "miniport" are not reliable as
    // the primary classifier. GetIfEntry2 exposes the NDIS media/access type
    // and whether Windows considers the interface a filter rather than the
    // underlying network adapter.
    MIB_IF_ROW2 row = {};
    row.InterfaceLuid = adapter->Luid;
    DWORD rowResult = GetIfEntry2(&row);
    if (rowResult != NO_ERROR && adapter->IfIndex) {
        ZeroMemory(&row, sizeof(row));
        row.InterfaceIndex = adapter->IfIndex;
        rowResult = GetIfEntry2(&row);
    }

    if (rowResult == NO_ERROR) {
        if (!IsEthernetIfType(row.Type))
            return TRUE;

        // NET_IF_ACCESS_BROADCAST == 2. Ethernet is a broadcast medium;
        // loopback, point-to-point and tunnel-style interfaces are not.
        if ((int)row.AccessType != 2)
            return TRUE;

        // NdisMedium802_3 == 0. Anything else is not classic Ethernet.
        if ((int)row.MediaType != 0)
            return TRUE;

        // Exclude clearly wireless physical media using stable NDIS enum
        // values: WirelessLan=1, WirelessWan=8, Native802_11=9, Bluetooth=10.
        int physicalMedium = (int)row.PhysicalMediumType;
        if (physicalMedium == 1 || physicalMedium == 8 ||
            physicalMedium == 9 || physicalMedium == 10)
            return TRUE;

        // Do not require HardwareInterface here. Some real adapters/drivers do
        // not report it consistently, and rejecting them makes Ethernet appear
        // disconnected, which in turn leaves the location icon on the Public
        // fallback. Filter interfaces, however, are not the underlying network
        // adapter and should not drive the Ethernet state.
        if (row.InterfaceAndOperStatusFlags.FilterInterface)
            return TRUE;
    }

    // Last-resort fallback for well-known invariant driver/protocol names.
    // Avoid localized generic English words here; the GetIfEntry2 checks above
    // are the primary language-independent filter.
    const WCHAR* desc = adapter->Description;
    const WCHAR* name = adapter->FriendlyName;
    const WCHAR* ignoreKeywords[] = {
        L"vmware", L"virtualbox", L"hyper-v", L"vethernet",
        L"loopback", L"npcap", L"tap-", L"wsl", L"bluetooth",
        L"wireguard", L"tailscale", L"openvpn", L"warp",
        L"wi-fi direct", L"802.11"
    };
    for (size_t i = 0; i < ARRAYSIZE(ignoreKeywords); i++) {
        if (ContainsKeywordCI(desc, ignoreKeywords[i]) ||
            ContainsKeywordCI(name, ignoreKeywords[i]))
            return TRUE;
    }
    return FALSE;
}

void UpdateEthernetStatus() {
    // Gather data without holding the lock, then publish shared state under it.
    BOOL  localConnected = FALSE;
    WCHAR localNetworkName[64] = L"";
    BOOL  localHasInternet = FALSE;
    GUID  localAdapterGuid = {0};
    BOOL  localHasAdapterGuid = FALSE;

    // 1. Find physical operational Ethernet adapter GUID via GetAdaptersAddresses
    BOOL foundPhysicalEthernet = FALSE;
    GUID physicalEthernetGuid = {0};
    BOOL physicalEthernetGuidReliable = FALSE;
    WCHAR fallbackName[64] = L"Ethernet";
    
    ULONG outBufLen = 15000;
    PIP_ADAPTER_ADDRESSES pAddresses = (PIP_ADAPTER_ADDRESSES)malloc(outBufLen);
    if (pAddresses) {
        ULONG res = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, NULL, pAddresses, &outBufLen);
        if (res == ERROR_BUFFER_OVERFLOW) {
            free(pAddresses);
            pAddresses = (PIP_ADAPTER_ADDRESSES)malloc(outBufLen);
            if (pAddresses) {
                res = GetAdaptersAddresses(AF_UNSPEC, GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, NULL, pAddresses, &outBufLen);
            }
        }
        if (res == NO_ERROR && pAddresses) {
            for (PIP_ADAPTER_ADDRESSES pCurr = pAddresses; pCurr != NULL; pCurr = pCurr->Next) {
                if (IsEthernetIfType(pCurr->IfType) &&
                    pCurr->OperStatus == IfOperStatusUp &&
                    pCurr->FirstUnicastAddress != NULL) {
                    
                    // AdapterName contains the interface/device GUID; NetworkGuid
                    // is an unrelated NLM network identifier and cannot be compared
                    // to WLAN_INTERFACE_INFO::InterfaceGuid.
                    GUID parsedAdapterGuid = {0};
                    BOOL haveParsedGuid = FALSE;
                    if (pCurr->AdapterName && pCurr->AdapterName[0] != '\0') {
                        WCHAR wAdapterName[128];
                        int convRes = MultiByteToWideChar(CP_ACP, 0, pCurr->AdapterName, -1,
                                                           wAdapterName, ARRAYSIZE(wAdapterName));
                        haveParsedGuid = convRes > 0 &&
                            SUCCEEDED(IIDFromString(wAdapterName, &parsedAdapterGuid));
                    }
                    BOOL isWifiGuid = FALSE;
                    EnterCriticalSection(&g_Ctx.csLock);
                    for (int w = 0; haveParsedGuid && w < g_WlanInterfaceCount; w++) {
                        if (IsEqualGUID(parsedAdapterGuid, g_WlanInterfaceGuids[w])) {
                            isWifiGuid = TRUE;
                            break;
                        }
                    }
                    LeaveCriticalSection(&g_Ctx.csLock);
                    if (isWifiGuid) continue;
                    if (IsVirtualOrNonEthernetAdapter(pCurr))
                        continue;

                    foundPhysicalEthernet = TRUE;
                    physicalEthernetGuid = haveParsedGuid ? parsedAdapterGuid : pCurr->NetworkGuid;
                    physicalEthernetGuidReliable = haveParsedGuid;
                    if (pCurr->FriendlyName && pCurr->FriendlyName[0] != L'\0') {
                        StringCchCopyW(fallbackName, ARRAYSIZE(fallbackName), pCurr->FriendlyName);
                    }
                    break;
                }
            }
        }
        if (pAddresses) free(pAddresses);
    }

    if (!foundPhysicalEthernet) {
        // No real physical Ethernet cable connected! Publish the
        // "disconnected" reset under the lock too, so a reader never
        // observes a half-reset state.
        EnterCriticalSection(&g_Ctx.csLock);
        g_EthernetConnected = FALSE;
        g_EthernetNetworkName[0] = L'\0';
        g_EthernetHasInternet = FALSE;
        ZeroMemory(&g_EthernetAdapterGuid, sizeof(g_EthernetAdapterGuid));
        g_HasEthernetAdapterGuid = FALSE;
        LeaveCriticalSection(&g_Ctx.csLock);
        return;
    }

    localConnected = TRUE;
    localHasInternet = IsInternetConnected();
    if (physicalEthernetGuidReliable && !IsZeroGuidValue(&physicalEthernetGuid)) {
        localAdapterGuid = physicalEthernetGuid;
        localHasAdapterGuid = TRUE;
    }
    StringCchCopyW(localNetworkName, ARRAYSIZE(localNetworkName), fallbackName);

    // 2. Query COM INetworkListManager to get the exact friendly network name (e.g. "Rete 2")
    if (!g_pNLM) {
        CoCreateInstance(CLSID_NetworkListManager, NULL, CLSCTX_INPROC_SERVER,
                         IID_INetworkListManager, (void**)&g_pNLM);
    }
    INetworkListManager* pNLM = g_pNLM;

    if (pNLM) {
        IEnumNetworks* pEnum = NULL;
        if (SUCCEEDED(pNLM->GetNetworks(NLM_ENUM_NETWORK_CONNECTED, &pEnum)) && pEnum) {
            INetwork* pNet = NULL;
            ULONG fetched = 0;
            BOOL matchedNlm = FALSE;
            while (pEnum->Next(1, &pNet, &fetched) == S_OK && pNet) {
                IEnumNetworkConnections* pEnumConn = NULL;
                if (SUCCEEDED(pNet->GetNetworkConnections(&pEnumConn)) && pEnumConn) {
                    INetworkConnection* pConn = NULL;
                    ULONG fetchedConn = 0;
                    while (pEnumConn->Next(1, &pConn, &fetchedConn) == S_OK && pConn) {
                        GUID connAdapterId = {0};
                        if (SUCCEEDED(pConn->GetAdapterId(&connAdapterId))) {
                            if (IsEqualGUID(connAdapterId, physicalEthernetGuid)) {
                                BSTR bstrName = NULL;
                                if (SUCCEEDED(pNet->GetName(&bstrName)) && bstrName) {
                                    StringCchCopyW(localNetworkName, ARRAYSIZE(localNetworkName), bstrName);
                                    SafeSysFreeString(bstrName);
                                    matchedNlm = TRUE;
                                }
                                NLM_CONNECTIVITY conn = NLM_CONNECTIVITY_DISCONNECTED;
                                pNet->GetConnectivity(&conn);
                                localHasInternet = (conn & (NLM_CONNECTIVITY_IPV4_INTERNET | NLM_CONNECTIVITY_IPV6_INTERNET)) != 0;
                            }
                        }
                        pConn->Release();
                        if (matchedNlm) break;
                    }
                    pEnumConn->Release();
                }
                pNet->Release();
                if (matchedNlm) break;
            }
            pEnum->Release();
        }
    }

    EnterCriticalSection(&g_Ctx.csLock);
    g_EthernetConnected = localConnected;
    StringCchCopyW(g_EthernetNetworkName, ARRAYSIZE(g_EthernetNetworkName), localNetworkName);
    g_EthernetHasInternet = localHasInternet;
    g_EthernetAdapterGuid = localAdapterGuid;
    g_HasEthernetAdapterGuid = localHasAdapterGuid;
    LeaveCriticalSection(&g_Ctx.csLock);
}

void UpdateFlyoutWindowSize(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    
    BOOL showWifiList = (GetNetworkCountSafe() > 0);
    int targetHeaderHeightBase = showWifiList ? HEADER_HEIGHT_BASE : 76;
    int targetWindowHeightBase = showWifiList ? WINDOW_HEIGHT_BASE : (targetHeaderHeightBase + FOOTER_HEIGHT_BASE);
    
    int newHeight = ScaleDpi(targetWindowHeightBase);
    int newHeader = ScaleDpi(targetHeaderHeightBase);
    
    if (newHeight != WINDOW_HEIGHT || newHeader != HEADER_HEIGHT) {
        WINDOW_HEIGHT = newHeight;
        HEADER_HEIGHT = newHeader;
        LIST_Y_START  = HEADER_HEIGHT + 1;
        LIST_Y_END    = WINDOW_HEIGHT - FOOTER_HEIGHT;
        WIFI_LABEL_Y  = HEADER_HEIGHT - ScaleDpi(24);
        
        InitRefreshButtonRect();
        RecalcArrowRect();
        PositionWindowNearTray(hwnd);
    }
}

void RefreshNetworkData(BOOL forceDetection = FALSE) {
    if (g_Ctx.hWlanClient) {
        RefreshWifiData(g_Ctx.hWlanClient);
    } else {
        EnterCriticalSection(&g_Ctx.csLock);
        g_NetworkCount = 0;
        LeaveCriticalSection(&g_Ctx.csLock);
    }
    UpdateEthernetStatus();
    
    // Detect network location category (Home / Public / Work).
    // Skip the COM query entirely when the feature is disabled, and also
    // while the flyout isn't visible: the result is only consumed at paint
    // time, so running the registry enumeration (and, on a name-match miss,
    // up to four NLM/COM calls plus a GetAdaptersAddresses pass) on every
    // auto-refresh tick while hidden would be wasted work. ToggleFlyoutWindow()
    // already calls RefreshNetworkData() when the flyout opens, so gating on
    // visibility here is safe. forceDetection bypasses this gate for the
    // one-off priming calls at mod startup and after a settings change, so
    // the category is already known (instead of falling back to the generic
    // PC icon) the first time the flyout is actually shown.
    NetworkStateSnapshot state;
    CaptureNetworkState(&state);
    BOOL isAnyConnected = (state.ethernetConnected ||
                           (state.networkCount > 0 &&
                            state.networks[0].connState == CONN_STATE_CONNECTED));
    BOOL flyoutVisible = forceDetection ||
                         (g_hWndFlyout && IsWindow(g_hWndFlyout) && IsWindowVisible(g_hWndFlyout));
    if (isAnyConnected && g_Settings.useNetworkLocationIcons && flyoutVisible) {
        int category = DetectNetworkLocationCategory();
        PublishNetworkLocationCategory(category, TRUE);
    } else if (!isAnyConnected || !g_Settings.useNetworkLocationIcons) {
        // Don't wipe the reliable fallback just because the connection is
        // momentarily settling (e.g. during a reconnect). While the flyout is
        // merely hidden, g_CurrentNetworkCategory is left untouched below so
        // the first paint after reopening doesn't flash the generic icon.
        PublishNetworkLocationCategory(-1, TRUE);
    }
    
    if (g_hWndFlyout && IsWindow(g_hWndFlyout)) {
        UpdateFlyoutWindowSize(g_hWndFlyout);
    }
}

// -------------------------------------------------------
void BuildWlanProfileXml(const WifiNetworkItem* item, const WCHAR* password, BOOL autoConnect, WCHAR* outXml, size_t outSize) {
    WCHAR escapedSsid[256] = {0};
    WCHAR escapedPwd[512] = {0};
    WCHAR ssidHex[65] = {0};
    static const WCHAR digits[] = L"0123456789ABCDEF";
    for (ULONG i = 0; i < item->rawSsid.uSSIDLength && i < 32; ++i) {
        BYTE b = item->rawSsid.ucSSID[i]; ssidHex[2*i] = digits[b >> 4]; ssidHex[2*i+1] = digits[b & 15];
    }
    BOOL is64Hex = password && wcslen(password) == 64;
    for (int i = 0; is64Hex && i < 64; ++i)
        is64Hex = (password[i] >= L'0' && password[i] <= L'9') ||
                  (password[i] >= L'a' && password[i] <= L'f') ||
                  (password[i] >= L'A' && password[i] <= L'F');
    
    auto EscapeXml = [](const WCHAR* src, WCHAR* dst, size_t dstSize) {
        size_t d = 0;
        for (size_t i = 0; src[i] && d < dstSize - 6; i++) {
            if (d + 6 >= dstSize) break;
            switch (src[i]) {
                case L'&': StringCchCatW(dst, dstSize, L"&amp;"); d += 5; break;
                case L'<': StringCchCatW(dst, dstSize, L"&lt;"); d += 4; break;
                case L'>': StringCchCatW(dst, dstSize, L"&gt;"); d += 4; break;
                case L'\"': StringCchCatW(dst, dstSize, L"&quot;"); d += 6; break;
                case L'\'': StringCchCatW(dst, dstSize, L"&apos;"); d += 6; break;
                default: dst[d++] = src[i]; dst[d] = L'\0'; break;
            }
        }
    };
    EscapeXml(item->ssid, escapedSsid, ARRAYSIZE(escapedSsid));
    if (password) {
        EscapeXml(password, escapedPwd, ARRAYSIZE(escapedPwd));
    }
    const WCHAR* connMode = autoConnect ? L"auto" : L"manual";
    const WCHAR* authStr = L"open";
    const WCHAR* encStr  = L"none";
    switch (item->authAlgorithm) {
        case DOT11_AUTH_ALGO_80211_OPEN:   authStr = L"open";    break;
        case DOT11_AUTH_ALGO_80211_SHARED_KEY: authStr = L"shared"; break;
        case DOT11_AUTH_ALGO_WPA:          authStr = L"WPA";     break;
        case DOT11_AUTH_ALGO_WPA_PSK:      authStr = L"WPAPSK";  break;
        case DOT11_AUTH_ALGO_WPA3:         authStr = L"WPA3";    break;
        case DOT11_AUTH_ALGO_WPA3_SAE:     authStr = L"WPA3SAE"; break;
        case DOT11_AUTH_ALGO_RSNA:         authStr = L"WPA2";    break;
        case DOT11_AUTH_ALGO_RSNA_PSK:     authStr = L"WPA2PSK"; break;
        default:                           authStr = L"WPA2PSK"; break;
    }
    switch (item->cipherAlgorithm) {
        case DOT11_CIPHER_ALGO_NONE:       encStr = L"none"; break;
        case DOT11_CIPHER_ALGO_WEP:        encStr = L"WEP";  break;
        case DOT11_CIPHER_ALGO_WEP40:      encStr = L"WEP";  break;
        case DOT11_CIPHER_ALGO_WEP104:     encStr = L"WEP";  break;
        case DOT11_CIPHER_ALGO_TKIP:       encStr = L"TKIP"; break;
        case DOT11_CIPHER_ALGO_CCMP:       encStr = L"AES";  break;
        case DOT11_CIPHER_ALGO_WPA_USE_GROUP: encStr = L"TKIP"; break;
        default:                           encStr = L"AES";  break;
    }
    BOOL isEnterprise = (item->authAlgorithm == DOT11_AUTH_ALGO_WPA ||
                         item->authAlgorithm == DOT11_AUTH_ALGO_WPA3 ||
                         item->authAlgorithm == DOT11_AUTH_ALGO_RSNA);
    if (item->isSecured) {
        if (!isEnterprise) {
            StringCchPrintfW(outXml, outSize,
                L"<?xml version=\"1.0\"?>"
                L"<WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">"
                L"<name>%s</name>"
                L"<SSIDConfig><SSID><hex>%s</hex></SSID></SSIDConfig>"
                L"<connectionType>ESS</connectionType>"
                L"<connectionMode>%s</connectionMode>"
                L"<MSM><security>"
                L"<authEncryption><authentication>%s</authentication><encryption>%s</encryption><useOneX>false</useOneX></authEncryption>"
                L"<sharedKey><keyType>%s</keyType><protected>false</protected><keyMaterial>%s</keyMaterial></sharedKey>"
                L"</security></MSM></WLANProfile>",
                escapedSsid, ssidHex, connMode, 
                authStr, encStr, (is64Hex || wcscmp(encStr, L"WEP") == 0) ? L"networkKey" : L"passPhrase", escapedPwd);
        } else {
            StringCchPrintfW(outXml, outSize,
                L"<?xml version=\"1.0\"?>"
                L"<WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">"
                L"<name>%s</name>"
                L"<SSIDConfig><SSID><hex>%s</hex></SSID></SSIDConfig>"
                L"<connectionType>ESS</connectionType>"
                L"<connectionMode>%s</connectionMode>"
                L"<MSM><security>"
                L"<authEncryption><authentication>%s</authentication><encryption>%s</encryption><useOneX>true</useOneX>"
                L"</security></MSM></WLANProfile>",
                escapedSsid, ssidHex, connMode, 
                authStr, encStr);
        }
    } else {
        StringCchPrintfW(outXml, outSize,
            L"<?xml version=\"1.0\"?>"
            L"<WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">"
            L"<name>%s</name>"
            L"<SSIDConfig><SSID><hex>%s</hex></SSID></SSIDConfig>"
            L"<connectionType>ESS</connectionType>"
            L"<connectionMode>%s</connectionMode>"
            L"<MSM><security><authEncryption><authentication>open</authentication><encryption>none</encryption><useOneX>false</useOneX></authEncryption></security></MSM></WLANProfile>",
            escapedSsid, ssidHex, connMode);
    }
    // escapedPwd holds the plaintext passphrase in clear XML-escaped form;
    // wipe it before returning since callers only see outXml.
    SecureZeroMemory(escapedPwd, sizeof(escapedPwd));
}

static BOOL XmlTagEqualsCI(const WCHAR* xml, const WCHAR* tagName, const WCHAR* expectedValue) {
    if (!xml || !tagName || !expectedValue) return FALSE;
    WCHAR openTag[64] = {0};
    StringCchPrintfW(openTag, ARRAYSIZE(openTag), L"<%s>", tagName);
    const WCHAR* start = wcsstr(xml, openTag);
    if (!start) return FALSE;
    start += lstrlenW(openTag);
    WCHAR closeTag[64] = {0};
    StringCchPrintfW(closeTag, ARRAYSIZE(closeTag), L"</%s>", tagName);
    const WCHAR* end = wcsstr(start, closeTag);
    if (!end || end < start) return FALSE;
    size_t len = (size_t)(end - start);
    if (len == 0 || len >= 64) return FALSE;
    WCHAR value[64] = {0};
    StringCchCopyNW(value, ARRAYSIZE(value), start, len);
    return (_wcsicmp(value, expectedValue) == 0);
}

static BOOL ProfileSecurityMatches(const WCHAR* profileXml,
                                    DOT11_AUTH_ALGORITHM authAlgorithm,
                                    DOT11_CIPHER_ALGORITHM cipherAlgorithm) {
    if (!profileXml) return FALSE;
    const WCHAR* expectedAuth = L"open";
    switch (authAlgorithm) {
        case DOT11_AUTH_ALGO_80211_OPEN:       expectedAuth = L"open";    break;
        case DOT11_AUTH_ALGO_80211_SHARED_KEY: expectedAuth = L"shared";  break;
        case DOT11_AUTH_ALGO_WPA:              expectedAuth = L"WPA";     break;
        case DOT11_AUTH_ALGO_WPA_PSK:          expectedAuth = L"WPAPSK";  break;
        case DOT11_AUTH_ALGO_WPA3:             expectedAuth = L"WPA3";    break;
        case DOT11_AUTH_ALGO_WPA3_SAE:         expectedAuth = L"WPA3SAE"; break;
        case DOT11_AUTH_ALGO_RSNA:             expectedAuth = L"WPA2";    break;
        case DOT11_AUTH_ALGO_RSNA_PSK:         expectedAuth = L"WPA2PSK"; break;
        default:                               expectedAuth = L"WPA2PSK"; break;
    }
    const WCHAR* expectedEnc = L"none";
    switch (cipherAlgorithm) {
        case DOT11_CIPHER_ALGO_NONE:          expectedEnc = L"none"; break;
        case DOT11_CIPHER_ALGO_WEP:           expectedEnc = L"WEP";  break;
        case DOT11_CIPHER_ALGO_WEP40:         expectedEnc = L"WEP";  break;
        case DOT11_CIPHER_ALGO_WEP104:        expectedEnc = L"WEP";  break;
        case DOT11_CIPHER_ALGO_TKIP:          expectedEnc = L"TKIP"; break;
        case DOT11_CIPHER_ALGO_CCMP:          expectedEnc = L"AES";  break;
        case DOT11_CIPHER_ALGO_WPA_USE_GROUP: expectedEnc = L"TKIP"; break;
        default:                              expectedEnc = L"AES";  break;
    }
    if (authAlgorithm == DOT11_AUTH_ALGO_80211_OPEN) {
        return XmlTagEqualsCI(profileXml, L"authentication", L"open");
    }
    BOOL authMatches = XmlTagEqualsCI(profileXml, L"authentication", expectedAuth);
    BOOL encMatches  = XmlTagEqualsCI(profileXml, L"encryption", expectedEnc);
    return authMatches && encMatches;
}

static unsigned int __stdcall AsyncConnectThreadProc(void* pParam) {
    AsyncConnectContext* rawCtx = (AsyncConnectContext*)pParam;
    if (!rawCtx) return 1;
    AsyncConnectContext* ctx = rawCtx;

    // RAII: the password is wiped and the context freed on EVERY exit
    // path (the old code repeated the manual cleanup three times and a
    // missed path would leak the plaintext password in memory).
    struct CtxGuard {
        AsyncConnectContext* ctx_;
        explicit CtxGuard(AsyncConnectContext* c) : ctx_(c) {}
        ~CtxGuard() {
            SecureZeroMemory(ctx_->password, sizeof(ctx_->password));
            free(ctx_);
        }
    } ctxGuard(ctx);

    // RAII: always release the connect mutex once acquired.
    struct MutexGuard {
        HANDLE h_;
        explicit MutexGuard(HANDLE h) : h_(h) {}
        ~MutexGuard() { if (h_) ReleaseMutex(h_); }
    } mutexGuard(NULL);

    DWORD waitResult = WaitForSingleObject(g_hConnectMutex.get(), 10000);
    if (waitResult != WAIT_OBJECT_0) {
        Wh_Log(L"AsyncConnectThreadProc: Could not acquire mutex (timeout or error %lu)", waitResult);
        if (ctx->hWndNotify) {
            PostMessageW(ctx->hWndNotify, WM_ASYNC_CONNECT_COMPLETE, 0, (LPARAM)ERROR_TIMEOUT);
        }
        return 1;
    }
    mutexGuard.h_ = g_hConnectMutex.get();

    try {  // worker must not leak exceptions into the thread start

    DWORD dwResult = ERROR_SUCCESS;
    DWORD dwReason = 0;
    
    if (!ctx->hasProfile) {
        WCHAR xmlProfile[4096] = {0};
        // Captured on the UI thread in AskForPasswordAndConnect - see the
        // comment on AsyncConnectContext::autoConnect. Do NOT read
        // g_hWndCheckboxConnect here: this runs on the worker thread while
        // holding g_hConnectMutex, and a blocking, untimed cross-thread
        // SendMessageW into a UI thread that may already be gone (or not
        // pumping) risks an unload stall, and silently yields FALSE if the
        // flyout was closed before we got here.
        BOOL autoConn = ctx->autoConnect;

        WifiNetworkItem tempItem = {{0}};
        StringCchCopyW(tempItem.ssid, ARRAYSIZE(tempItem.ssid), ctx->ssid);
        tempItem.rawSsid = ctx->rawSsid;
        tempItem.isSecured = ctx->isSecured;
        tempItem.authAlgorithm = ctx->authAlgorithm;
        tempItem.cipherAlgorithm = ctx->cipherAlgorithm;
        BuildWlanProfileXml(&tempItem, ctx->password, autoConn, xmlProfile, ARRAYSIZE(xmlProfile));
        
        dwResult = WlanSetProfile(g_Ctx.hWlanClient, &ctx->interfaceGuid, 
            WLAN_PROFILE_USER, xmlProfile, NULL, FALSE, NULL, &dwReason);
        
        LogSsidSafe(L"WlanSetProfile for", ctx->ssid);
        Wh_Log(L"  returned: %lu (reason: %lu)", dwResult, dwReason);
        
        if (dwResult != ERROR_SUCCESS) {
            SecureZeroMemory(xmlProfile, sizeof(xmlProfile));
            if (ctx->hWndNotify) {
                PostMessageW(ctx->hWndNotify, WM_ASYNC_CONNECT_COMPLETE, 0, (LPARAM)dwResult);
            }
            return 1;
        }
        ctx->hasProfile = TRUE; 
        // xmlProfile holds the profile's <keyMaterial> in clear text; wipe
        // it now that WlanSetProfile has consumed it, same as the early
        // return above.
        SecureZeroMemory(xmlProfile, sizeof(xmlProfile));
    }
    
    WLAN_CONNECTION_PARAMETERS params;
    ZeroMemory(&params, sizeof(params));
    params.wlanConnectionMode = wlan_connection_mode_profile;
    params.strProfile = ctx->profileName[0] ? ctx->profileName : ctx->ssid;
    params.dot11BssType = ctx->dot11BssType;
    params.dwFlags = 0;
    DOT11_BSSID_LIST bssidList;
    if (ctx->hasBssid) {
        ZeroMemory(&bssidList, sizeof(bssidList));
        bssidList.Header.Type = NDIS_OBJECT_TYPE_DEFAULT;
        bssidList.Header.Revision = DOT11_BSSID_LIST_REVISION_1;
        bssidList.Header.Size = sizeof(bssidList);
        bssidList.uNumOfEntries = 1;
        bssidList.uTotalNumOfEntries = 1;
        CopyMemory(bssidList.BSSIDs[0], ctx->bssid, sizeof(DOT11_MAC_ADDRESS));
        params.pDesiredBssidList = &bssidList;
    }
    
    dwResult = WlanConnect(g_Ctx.hWlanClient, &ctx->interfaceGuid, &params, NULL);
    LogSsidSafe(L"WlanConnect for", ctx->ssid);
    Wh_Log(L"  returned: %lu (0x%08X), targeted BSSID: %s", dwResult, dwResult, ctx->hasBssid ? L"yes" : L"no (system choice)");
    
    if (ctx->hWndNotify) {
        if (dwResult != ERROR_SUCCESS)
            PostMessageW(ctx->hWndNotify, WM_ASYNC_CONNECT_COMPLETE, 0, (LPARAM)dwResult);
        // A successful WlanConnect only queues a request. Keep "connecting"
        // until wlan_notification_acm_connection_complete confirms it.
    }
    
    } catch (...) {
        // report failure instead of letting the exception kill the
        // thread with the mutex held; guards above still clean everything up.
        Wh_Log(L"AsyncConnectThreadProc: unexpected exception during connect");
        if (ctx->hWndNotify) {
            PostMessageW(ctx->hWndNotify, WM_ASYNC_CONNECT_COMPLETE, 0, (LPARAM)ERROR_GEN_FAILURE);
        }
        return 1;
    }
    return 0;
}

static BOOL g_CharmsAutoConnect = TRUE;

static BOOL AskForPasswordAndConnect(int index, const WCHAR* inlinePassword) {
    if (!g_Ctx.hWlanClient) return FALSE;

    WifiNetworkItem item = {};
    BOOL haveItem = FALSE;
    EnterCriticalSection(&g_Ctx.csLock);
    if (index >= 0 && index < g_NetworkCount) {
        item = g_NetworkList[index];
        haveItem = TRUE;
        if (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount &&
            g_PendingConnectIndex != index) {
            g_NetworkList[g_PendingConnectIndex].connState = CONN_STATE_IDLE;
            g_NetworkList[g_PendingConnectIndex].operationStartTime = 0;
            Wh_Log(L"Previous pending connection %d reset", g_PendingConnectIndex);
        }
    }
    LeaveCriticalSection(&g_Ctx.csLock);
    if (!haveItem) return FALSE;
    if (!item.hasProfile && item.rawSsid.uSSIDLength == 0) {
        MessageBoxW(g_hWndFlyout, LOC(STR_HIDDEN_PROFILE_REQUIRED), LOC(STR_ERROR_TITLE), MB_OK | MB_ICONWARNING);
        return FALSE;
    }
    if (!item.hasProfile && item.isSecured &&
        (item.authAlgorithm == DOT11_AUTH_ALGO_WPA || item.authAlgorithm == DOT11_AUTH_ALGO_RSNA || item.authAlgorithm == DOT11_AUTH_ALGO_WPA3)) {
        MessageBoxW(g_hWndFlyout, LOC(STR_ENTERPRISE_PROFILE_REQUIRED), LOC(STR_ERROR_TITLE), MB_OK | MB_ICONWARNING);
        return FALSE;
    }
    
    AsyncConnectContext* ctx = (AsyncConnectContext*)calloc(1, sizeof(AsyncConnectContext));
    if (!ctx) {
        EnterCriticalSection(&g_Ctx.csLock);
        g_PendingConnectIndex = -1;
        LeaveCriticalSection(&g_Ctx.csLock);
        return FALSE;
    }
    ZeroMemory(ctx, sizeof(AsyncConnectContext));
    ctx->hWndNotify = g_hWndFlyout;
    ctx->interfaceGuid = item.interfaceGuid;
    ctx->rawSsid = item.rawSsid;
    StringCchCopyW(ctx->profileName, ARRAYSIZE(ctx->profileName), item.profileName);
    ctx->dot11BssType = item.dot11BssType;
    ctx->hasProfile = item.hasProfile;
    ctx->isSecured = item.isSecured;
    ctx->authAlgorithm = item.authAlgorithm;
    ctx->cipherAlgorithm = item.cipherAlgorithm;
    StringCchCopyW(ctx->ssid, ARRAYSIZE(ctx->ssid), item.ssid);
    ctx->hasBssid = item.hasBssid;
    if (item.hasBssid) {
        CopyMemory(ctx->bssid, item.bssid, sizeof(DOT11_MAC_ADDRESS));
    }
    // Capture the "Connect automatically" checkbox state here, on the
    // flyout's UI thread, where g_hWndCheckboxConnect is guaranteed to still
    // be alive - see the comment on AsyncConnectContext::autoConnect.
    ctx->autoConnect = g_CharmsAutoConnect;
    BOOL needsPassword = (item.isSecured && !item.hasProfile);
    if (needsPassword) {
        WCHAR password[65] = {0};
        if (inlinePassword) {
            // Password already collected inline in the Charms
            // panel (see IDC_CHARMS_CONNECT_BUTTON) - skip the popup prompt.
            StringCchCopyW(password, ARRAYSIZE(password), inlinePassword);
        } else {
            LogSsidSafe(L"No inline password supplied for", ctx->ssid);
            g_PendingConnectIndex = -1;
            SecureZeroMemory(password, sizeof(password));
            SecureZeroMemory(ctx->password, sizeof(ctx->password));
            free(ctx);
            return FALSE;
        }
        StringCchCopyW(ctx->password, ARRAYSIZE(ctx->password), password);
        BOOL isEmpty = TRUE;
        for (int i = 0; i < 64 && password[i]; i++) {
            if (password[i] != L' ' && password[i] != L'\t') {
                isEmpty = FALSE;
                break;
            }
        }
        if (isEmpty) {
            LogSsidSafe(L"Empty password provided for", ctx->ssid);
            MessageBoxW(g_hWndFlyout, LOC(STR_PWD_EMPTY), LOC(STR_ERROR_TITLE), MB_OK | MB_ICONWARNING);
            g_PendingConnectIndex = -1;
            SecureZeroMemory(password, sizeof(password));
            SecureZeroMemory(ctx->password, sizeof(ctx->password));
            free(ctx);
            return FALSE;
        }
        SecureZeroMemory(password, sizeof(password));
    } else {
        ctx->password[0] = L'\0';
    }
    
    // The password dialog is modal; refresh may have rebuilt the list while
    // it was open. Re-resolve the original row before publishing state.
    EnterCriticalSection(&g_Ctx.csLock);
    int resolvedIndex = -1;
    for (int i = 0; i < g_NetworkCount; ++i) {
        if (IsEqualGUID(g_NetworkList[i].interfaceGuid, ctx->interfaceGuid) &&
            wcscmp(g_NetworkList[i].ssid, ctx->ssid) == 0) {
            resolvedIndex = i;
            break;
        }
    }
    if (resolvedIndex >= 0) {
        g_NetworkList[resolvedIndex].connState = CONN_STATE_CONNECTING;
        g_NetworkList[resolvedIndex].operationStartTime = GetTickCount();
        g_PendingConnectIndex = resolvedIndex;
    }
    LeaveCriticalSection(&g_Ctx.csLock);
    if (resolvedIndex < 0) {
        SecureZeroMemory(ctx->password, sizeof(ctx->password));
        free(ctx);
        return FALSE;
    }
    
    Wh_Log(L"AskForPasswordAndConnect: set g_PendingConnectIndex=%d, SSID=%s, hasProfile=%d", 
           resolvedIndex, ctx->ssid, ctx->hasProfile);
    
    if (!g_TimeoutTimer && g_hWndFlyout && IsWindow(g_hWndFlyout)) {
        g_TimeoutTimer = SetTimer(g_hWndFlyout, 1002, 5000, NULL);
        Wh_Log(L"Timeout timer started (id=%llu)", (unsigned long long)g_TimeoutTimer);
    } else if (!g_hWndFlyout || !IsWindow(g_hWndFlyout)) {
        Wh_Log(L"WARNING: Could not start timeout timer - flyout not ready");
    }
    UpdateLayoutGeometry();
    if (g_hWndFlyout) InvalidateRect(g_hWndFlyout, NULL, TRUE);
    
    HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AsyncConnectThreadProc, ctx, 0, NULL);
    if (!hThread) {
        Wh_Log(L"Failed to create async connect thread");
        EnterCriticalSection(&g_Ctx.csLock);
        if (resolvedIndex >= 0 && resolvedIndex < g_NetworkCount) {
            g_NetworkList[resolvedIndex].connState = CONN_STATE_IDLE;
            g_NetworkList[resolvedIndex].operationStartTime = 0;
        }
        if (g_PendingConnectIndex == resolvedIndex)
            g_PendingConnectIndex = -1;
        LeaveCriticalSection(&g_Ctx.csLock);
        SecureZeroMemory(ctx->password, sizeof(ctx->password));
        free(ctx);
        return FALSE;
    }
    // Don't block the flyout's UI thread waiting for a previous WlanConnect
    // to finish (it can still be in flight on rapid reconnects to a second
    // network). Rather than spawning a reaper thread to consume the old
    // handle - which left earlier reapers untracked and able to outlive
    // Wh_ModUninit on a third overlapping connect - just keep every
    // in-flight connect thread's handle around so SafeCleanup() can join
    // them all at unload. Opportunistically drop handles for threads that
    // have already finished so the list doesn't grow without bound across
    // many reconnects.
    {
        EnterCriticalSection(&g_Ctx.csLock);
        g_connectThreads.erase(
            std::remove_if(g_connectThreads.begin(), g_connectThreads.end(),
                [](HANDLE h) {
                    if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0) return false;
                    CloseHandle(h);
                    return true;
                }),
            g_connectThreads.end());
        g_connectThreads.push_back(hThread);
        LeaveCriticalSection(&g_Ctx.csLock);
    }
    return TRUE;
}

void ConnectToNetwork(int index, const WCHAR* inlinePassword) {
    if (!g_Ctx.hWlanClient) return;

    WifiNetworkItem item = {};
    BOOL haveItem = FALSE;
    BOOL shouldDisconnect = FALSE;
    BOOL alreadyConnecting = FALSE;
    EnterCriticalSection(&g_Ctx.csLock);
    if (index >= 0 && index < g_NetworkCount) {
        haveItem = TRUE;
        item = g_NetworkList[index];
        if (item.connState == CONN_STATE_CONNECTED) {
            shouldDisconnect = TRUE;
        } else if (item.connState == CONN_STATE_CONNECTING) {
            alreadyConnecting = TRUE;
        } else {
            for (int i = 0; i < g_NetworkCount; i++) {
                if (i != index && (g_NetworkList[i].connState == CONN_STATE_CONNECTING ||
                                   g_NetworkList[i].connState == CONN_STATE_ERROR)) {
                    g_NetworkList[i].connState = CONN_STATE_IDLE;
                    g_NetworkList[i].operationStartTime = 0;
                }
            }
        }
    }
    LeaveCriticalSection(&g_Ctx.csLock);

    if (!haveItem)
        return;
    if (shouldDisconnect) {
        DisconnectFromNetwork(index);
        return;
    }
    if (alreadyConnecting) {
        LogSsidSafe(L"Already connecting to, ignoring", item.ssid);
        return;
    }
    AskForPasswordAndConnect(index, inlinePassword);
}

void DisconnectFromNetwork(int index) {
    if (!g_Ctx.hWlanClient) return;

    WifiNetworkItem item = {};
    BOOL canDisconnect = FALSE;
    EnterCriticalSection(&g_Ctx.csLock);
    if (index >= 0 && index < g_NetworkCount) {
        item = g_NetworkList[index];
        canDisconnect = (item.connState == CONN_STATE_CONNECTED ||
                         item.connState == CONN_STATE_CONNECTING);
        if (canDisconnect) {
            for (int i = 0; i < g_NetworkCount; i++) {
                if (i != index && (g_NetworkList[i].connState == CONN_STATE_CONNECTING ||
                                   g_NetworkList[i].connState == CONN_STATE_ERROR)) {
                    g_NetworkList[i].connState = CONN_STATE_IDLE;
                    g_NetworkList[i].operationStartTime = 0;
                }
            }
            g_NetworkList[index].connState = CONN_STATE_DISCONNECTING;
            g_NetworkList[index].operationStartTime = GetTickCount();
            g_PendingConnectIndex = index;
        }
    }
    LeaveCriticalSection(&g_Ctx.csLock);
    if (!canDisconnect)
        return;

    if (!g_TimeoutTimer && g_hWndFlyout && IsWindow(g_hWndFlyout)) {
        g_TimeoutTimer = SetTimer(g_hWndFlyout, 1002, 1000, NULL);
    }
    UpdateLayoutGeometry();
    if (g_hWndFlyout) InvalidateRect(g_hWndFlyout, NULL, TRUE);

    DWORD res = WlanDisconnect(g_Ctx.hWlanClient, &item.interfaceGuid, NULL);
    if (res != ERROR_SUCCESS) {
        Wh_Log(L"WlanDisconnect failed: %lu", res);
        EnterCriticalSection(&g_Ctx.csLock);
        int resolvedIndex = -1;
        for (int i = 0; i < g_NetworkCount; ++i) {
            if (IsEqualGUID(g_NetworkList[i].interfaceGuid, item.interfaceGuid) &&
                wcscmp(g_NetworkList[i].ssid, item.ssid) == 0) {
                resolvedIndex = i;
                break;
            }
        }
        if (resolvedIndex >= 0) {
            g_NetworkList[resolvedIndex].connState = CONN_STATE_ERROR;
            g_NetworkList[resolvedIndex].operationStartTime = 0;
            if (g_PendingConnectIndex == index)
                g_PendingConnectIndex = -1;
        }
        LeaveCriticalSection(&g_Ctx.csLock);
        UpdateLayoutGeometry();
        if (g_hWndFlyout) InvalidateRect(g_hWndFlyout, NULL, TRUE);
    } else {
        LogSsidSafe(L"WlanDisconnect request successful for", item.ssid);
    }
}

void CheckConnectionTimeouts() {
    if (!g_Ctx.hWlanClient) return;

    BOOL doRefresh = FALSE;
    BOOL doTimeoutMsg = FALSE;
    BOOL doInvalidate = FALSE;

    EnterCriticalSection(&g_Ctx.csLock);
    if (g_PendingConnectIndex < 0 || g_PendingConnectIndex >= g_NetworkCount) {
        if (g_TimeoutTimer && g_hWndFlyout) {
            KillTimer(g_hWndFlyout, g_TimeoutTimer);
            g_TimeoutTimer = 0;
        }
        LeaveCriticalSection(&g_Ctx.csLock);
        return;
    }
    WifiNetworkItem* item = &g_NetworkList[g_PendingConnectIndex];
    if (item->operationStartTime == 0) {
        LeaveCriticalSection(&g_Ctx.csLock);
        return;
    }
    if (item->connState == CONN_STATE_CONNECTED) {
        LogSsidSafe(L"Timeout check: already connected, clearing pending", item->ssid);
        item->operationStartTime = 0;
        g_PendingConnectIndex = -1;
        if (g_TimeoutTimer && g_hWndFlyout) {
            KillTimer(g_hWndFlyout, g_TimeoutTimer);
            g_TimeoutTimer = 0;
        }
        LeaveCriticalSection(&g_Ctx.csLock);
        return;
    }
    if (item->connState == CONN_STATE_ERROR) {
        LogSsidSafe(L"Timeout check: connection already errored, clearing pending", item->ssid);
        item->operationStartTime = 0;
        g_PendingConnectIndex = -1;
        if (g_TimeoutTimer && g_hWndFlyout) {
            KillTimer(g_hWndFlyout, g_TimeoutTimer);
            g_TimeoutTimer = 0;
        }
        doInvalidate = TRUE;
        LeaveCriticalSection(&g_Ctx.csLock);
        if (doInvalidate && g_hWndFlyout && IsWindow(g_hWndFlyout)) {
            InvalidateRect(g_hWndFlyout, NULL, TRUE);
            UpdateLayoutGeometry();
        }
        return;
    }
    DWORD now = GetTickCount();
    if (item->connState == CONN_STATE_DISCONNECTING) {
        if ((now - item->operationStartTime) > DISCONNECTION_TIMEOUT_MS) {
            LogSsidSafe(L"Disconnection timeout (no notification received), assuming success for", item->ssid);
            item->connState = CONN_STATE_IDLE;
            item->operationStartTime = 0;
            g_PendingConnectIndex = -1;
            if (g_TimeoutTimer && g_hWndFlyout) {
                KillTimer(g_hWndFlyout, g_TimeoutTimer);
                g_TimeoutTimer = 0;
            }
            doRefresh = TRUE;
        }
        LeaveCriticalSection(&g_Ctx.csLock);
        if (doRefresh && g_hWndFlyout && IsWindow(g_hWndFlyout)) {
            RefreshNetworkData();
            InvalidateRect(g_hWndFlyout, NULL, TRUE);
            UpdateLayoutGeometry();
        }
        return;
    }
    if ((now - item->operationStartTime) > CONNECTION_TIMEOUT_MS) {
        LogSsidSafe(L"Timeout for", item->ssid);
        Wh_Log(L"  (state=%d)", item->connState);
        item->connState = CONN_STATE_ERROR;
        item->operationStartTime = 0;
        g_PendingConnectIndex = -1;
        if (g_TimeoutTimer && g_hWndFlyout) {
            KillTimer(g_hWndFlyout, g_TimeoutTimer);
            g_TimeoutTimer = 0;
        }
        doTimeoutMsg = TRUE;
    }
    LeaveCriticalSection(&g_Ctx.csLock);
    if (doTimeoutMsg && g_hWndFlyout && IsWindow(g_hWndFlyout)) {
        MessageBoxW(g_hWndFlyout, LOC(STR_CONNECTION_TIMEOUT_MSG), 
                   LOC(STR_TIMEOUT_ERROR), MB_OK | MB_ICONWARNING);
        InvalidateRect(g_hWndFlyout, NULL, TRUE);
        UpdateLayoutGeometry();
    }
}

// Enum-based live refresh removed. Using INetworkListManagerEvents instead.

// Diagnostic counter supplements, but cannot replace, the wlanapi rundown
// barrier: a callback might have been dispatched but not entered yet.
static volatile LONG g_wlanCallbacksInFlight = 0;
struct WlanCallbackGuard {
    WlanCallbackGuard() { InterlockedIncrement(&g_wlanCallbacksInFlight); }
    ~WlanCallbackGuard() { InterlockedDecrement(&g_wlanCallbacksInFlight); }
};

void WINAPI WlanNotificationCallback(PWLAN_NOTIFICATION_DATA data, PVOID context) {
    WlanCallbackGuard inFlight;
    ModContext* ctx = (ModContext*)context;
    if (!ctx || InterlockedCompareExchange(&ctx->isUninitializing, 0, 0) || !data) return;
    if (data->NotificationSource != WLAN_NOTIFICATION_SOURCE_ACM) return;
    InterlockedIncrement(&g_profileCacheGeneration);
    HWND hFlyout = g_hWndFlyout;
    EnterCriticalSection(&ctx->csLock);
    // Teardown may have started while this callback waited for the lock.
    if (InterlockedCompareExchange(&ctx->isUninitializing, 0, 0)) {
        LeaveCriticalSection(&ctx->csLock);
        return;
    }
    switch (data->NotificationCode) {
        case wlan_notification_acm_connection_start:
            Wh_Log(L"WLAN: Connection Start");
            break;
        case wlan_notification_acm_connection_complete: {
            if (!data->pData || data->dwDataSize < sizeof(WLAN_CONNECTION_NOTIFICATION_DATA))
                break;
            PWLAN_CONNECTION_NOTIFICATION_DATA connData = 
                (PWLAN_CONNECTION_NOTIFICATION_DATA)data->pData;
            Wh_Log(L"WLAN: Connection Complete - Profile: %s, ReasonCode: %lu (0x%08X)", 
                   connData->strProfileName, connData->wlanReasonCode, connData->wlanReasonCode);
            bool matchesPending = false;
            if (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount) {
                const WifiNetworkItem& pending = g_NetworkList[g_PendingConnectIndex];
                const DOT11_SSID& got = connData->dot11Ssid;
                matchesPending = IsEqualGUID(data->InterfaceGuid, pending.interfaceGuid) &&
                    got.uSSIDLength <= 32 && got.uSSIDLength == pending.rawSsid.uSSIDLength &&
                    memcmp(got.ucSSID, pending.rawSsid.ucSSID, got.uSSIDLength) == 0;
            }
            if (matchesPending && hFlyout && IsWindow(hFlyout))
                PostMessageW(hFlyout, WM_ASYNC_CONNECT_COMPLETE,
                    (connData->wlanReasonCode == ERROR_SUCCESS) ? 1 : 0, (LPARAM)connData->wlanReasonCode);
            // refresh now handled by INetworkListManagerEvents
            break;
        }
        case wlan_notification_acm_connection_attempt_fail: {
            if (!data->pData || data->dwDataSize < sizeof(WLAN_CONNECTION_NOTIFICATION_DATA))
                break;
            PWLAN_CONNECTION_NOTIFICATION_DATA connData = 
                (PWLAN_CONNECTION_NOTIFICATION_DATA)data->pData;
            Wh_Log(L"WLAN: Connection Attempt Failed (intermediate), Reason: %lu", 
                   connData->wlanReasonCode);
            break;
        }
        case wlan_notification_acm_disconnected: {
            if (!data->pData || data->dwDataSize < sizeof(WLAN_CONNECTION_NOTIFICATION_DATA))
                break;
            PWLAN_CONNECTION_NOTIFICATION_DATA discData = 
                (PWLAN_CONNECTION_NOTIFICATION_DATA)data->pData;
            Wh_Log(L"WLAN: Disconnected (reason: %lu), g_PendingConnectIndex=%d", 
                   discData->wlanReasonCode, g_PendingConnectIndex);
            // A disconnect from another adapter, or the previous connection
            // going down while a new connection is pending, is not completion
            // of the current request and must not cancel its timeout.
            bool matchingDisconnect = false;
            if (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount) {
                const WifiNetworkItem& pending = g_NetworkList[g_PendingConnectIndex];
                matchingDisconnect = pending.connState == CONN_STATE_DISCONNECTING &&
                    IsEqualGUID(data->InterfaceGuid, pending.interfaceGuid);
            }
            if (matchingDisconnect && hFlyout && IsWindow(hFlyout))
                PostMessageW(hFlyout, WM_ASYNC_CONNECT_COMPLETE, 0, (LPARAM)ERROR_SUCCESS);
            break;
        }
        case wlan_notification_acm_scan_complete:
            MOD_LOG_PERIODIC(60000, L"WLAN: Scan complete");
            break;
        case wlan_notification_acm_scan_fail: {
            DWORD scanFailReason = (data->pData && data->dwDataSize >= sizeof(DWORD))
                ? *(DWORD*)data->pData : 0;
            Wh_Log(L"WLAN: Scan failed, reason: %lu", scanFailReason);
            break;
        }
    }
    LeaveCriticalSection(&ctx->csLock);
    // Live refresh now handled by INetworkListManagerEvents connectivity callback
    if (hFlyout && IsWindow(hFlyout)) PostMessageW(hFlyout, WM_REFRESH_DATA, 0, 0);
}

#define TOOLTIP_FADE_TIMER_ID  9100
#define TOOLTIP_FADE_STEP      40    
#define TOOLTIP_FADE_INTERVAL  20    
static BYTE  g_ttAlpha     = 255;
static BOOL  g_ttFading    = FALSE;

static LRESULT CALLBACK TooltipSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == WM_SHOWWINDOW && wParam) {
        g_ttAlpha  = 0;
        g_ttFading = TRUE;
        SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
        SetTimer(hWnd, TOOLTIP_FADE_TIMER_ID, TOOLTIP_FADE_INTERVAL, NULL);
    }
    if (uMsg == WM_TIMER && wParam == TOOLTIP_FADE_TIMER_ID) {
        if (g_ttAlpha < (BYTE)(255 - TOOLTIP_FADE_STEP)) {
            g_ttAlpha = (BYTE)(g_ttAlpha + TOOLTIP_FADE_STEP);
            SetLayeredWindowAttributes(hWnd, 0, g_ttAlpha, LWA_ALPHA);
        } else {
            KillTimer(hWnd, TOOLTIP_FADE_TIMER_ID);
            g_ttAlpha  = 255;
            g_ttFading = FALSE;
            SetLayeredWindowAttributes(hWnd, 0, 255, LWA_ALPHA);
        }
        return 0;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void InitTooltip(HWND hwnd) {
    if (g_hTooltip) return;
    g_hTooltip = CreateWindowEx(WS_EX_TOPMOST | WS_EX_LAYERED, TOOLTIPS_CLASS, NULL,
        WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        hwnd, NULL, GetModuleHandle(NULL), NULL);
    SetLayeredWindowAttributes(g_hTooltip, 0, 255, LWA_ALPHA);
    WindhawkUtils::SetWindowSubclassFromAnyThread(g_hTooltip, TooltipSubclassProc, 0);
    SendMessage(g_hTooltip, TTM_SETMAXTIPWIDTH,   0, 300);
    SendMessage(g_hTooltip, TTM_SETDELAYTIME, TTDT_AUTOPOP, 10000);
    SendMessage(g_hTooltip, TTM_SETDELAYTIME, TTDT_INITIAL, 400);
    SendMessage(g_hTooltip, TTM_SETDELAYTIME, TTDT_RESHOW,  200);
    if (g_Settings.theme == 1) {
        SendMessage(g_hTooltip, TTM_SETTIPBKCOLOR,   (WPARAM)RGB(30, 30, 30),   0);
        SendMessage(g_hTooltip, TTM_SETTIPTEXTCOLOR, (WPARAM)RGB(100, 200, 255), 0);
        DarkContextMenu::AllowDarkModeForWindow(g_hTooltip, true);
        SetWindowTheme(g_hTooltip, L"DarkMode_Explorer", NULL);
        SendMessageW(g_hTooltip, WM_THEMECHANGED, 0, 0);
    }
}

// Track the last tooltip uId so we can delete just that one instead of all 50
static UINT_PTR g_lastTooltipId = 0;

void UpdateTooltipForRow(HWND hwnd, int index) {
    if (!g_hTooltip) InitTooltip(hwnd);
    // Delete only the previously registered tool instead of all 50
    if (g_lastTooltipId) {
        TOOLINFOW ti = {0};
        ti.cbSize = sizeof(TOOLINFOW);
        ti.hwnd   = hwnd;
        ti.uId    = g_lastTooltipId;
        SendMessage(g_hTooltip, TTM_DELTOOL, 0, (LPARAM)&ti);
        g_lastTooltipId = 0;
    }
    WifiNetworkItem item = {};
    EnterCriticalSection(&g_Ctx.csLock);
    BOOL haveItem = (index >= 0 && index < g_NetworkCount);
    if (haveItem)
        item = g_NetworkList[index];
    LeaveCriticalSection(&g_Ctx.csLock);
    if (!haveItem) return;

    WCHAR ssidBuf[33];
    FormatDisplaySSID(item, index, ssidBuf, ARRAYSIZE(ssidBuf));
    const WCHAR* statusText;
    switch (item.connState) {
        case CONN_STATE_CONNECTED:     statusText = LOC(STR_STATUS_CONNECTED); break;
        case CONN_STATE_CONNECTING:    statusText = LOC(STR_STATUS_CONNECTING); break;
        case CONN_STATE_DISCONNECTING: statusText = LOC(STR_DISCONNECTING); break;
        default:                       statusText = LOC(STR_STATUS_NOT_CONNECTED); break;
    }
    StringCchPrintfW(g_TooltipBuffer, 1024,
        L"SSID: %s\n%s %s\n%s %s\n%s",
        ssidBuf,
        LOC(STR_SIGNAL_STRENGTH), SignalQualityToString(item.signalQuality),
        LOC(STR_SECURITY_TYPE), item.isSecured ? LOC(STR_SECURITY_SECURED) : LOC(STR_SECURITY_OPEN),
        statusText);
    RECT rcRow;
    if (!GetRowRect(index, &rcRow)) return;
    TOOLINFOW ti = {0};
    ti.cbSize   = sizeof(TOOLINFOW);
    ti.uFlags   = TTF_SUBCLASS;
    ti.hwnd     = hwnd;
    ti.uId      = (UINT_PTR)(index + 1);
    ti.lpszText = g_TooltipBuffer;
    ti.rect     = rcRow;
    SendMessage(g_hTooltip, TTM_ADDTOOL, 0, (LPARAM)&ti);
    g_lastTooltipId = (UINT_PTR)(index + 1);
}

static int GetTotalListHeightForCount(int networkCount) {
    int h = 0;
    for (int i = 0; i < networkCount; i++)
        h += (i == g_SelectedRowIndex) ? ROW_HEIGHT_EXPANDED : ROW_HEIGHT_NORMAL;
    return h;
}

static int GetTotalListHeight() {
    NetworkStateSnapshot state;
    CaptureNetworkState(&state);
    return GetTotalListHeightForCount(state.networkCount);
}

static void ClampScrollPos() {
    int totalHeight = GetTotalListHeight();
    int visibleHeight = LIST_Y_END - LIST_Y_START;
    int maxScroll = (totalHeight > visibleHeight) ? (totalHeight - visibleHeight) : 0;
    if (g_ScrollPos > maxScroll) g_ScrollPos = maxScroll;
    if (g_ScrollPos < 0) g_ScrollPos = 0;
}

static BOOL GetRowRectForCount(int index, int networkCount, RECT* rcRow) {
    BOOL showWifiList = (networkCount > 0);
    if (!showWifiList || index < 0 || index >= networkCount || !g_bListExpanded) return FALSE;
    int y = LIST_Y_START;
    for (int i = 0; i < index; i++)
        y += (i == g_SelectedRowIndex) ? ROW_HEIGHT_EXPANDED : ROW_HEIGHT_NORMAL;
    y -= g_ScrollPos;
    int rowHeight = (index == g_SelectedRowIndex) ? ROW_HEIGHT_EXPANDED : ROW_HEIGHT_NORMAL;
    if (y + rowHeight <= LIST_Y_START) return FALSE;
    if (y >= LIST_Y_END) return FALSE;
    rcRow->left   = ScaleDpi(10);
    rcRow->top    = y;
    rcRow->right  = WINDOW_WIDTH - ScaleDpi(10);
    int bottom = y + rowHeight;
    if (bottom > LIST_Y_END) bottom = LIST_Y_END;
    rcRow->bottom = bottom;
    return TRUE;
}

BOOL GetRowRect(int index, RECT* rcRow) {
    NetworkStateSnapshot state;
    CaptureNetworkState(&state);
    return GetRowRectForCount(index, state.networkCount, rcRow);
}

int HitTestRows(int x, int y) {
    NetworkStateSnapshot state;
    CaptureNetworkState(&state);
    BOOL showWifiList = (state.networkCount > 0);
    if (!showWifiList) return -1;
    for (int i = 0; i < state.networkCount; i++) {
        RECT rc;
        if (GetRowRectForCount(i, state.networkCount, &rc) && x>=rc.left && x<=rc.right && y>=rc.top && y<=rc.bottom) return i;
    }
    return -1;
}

typedef struct {
    int  buttonCount;
    int  networkId;
    BOOL valid;
} ToolbarScanCache;

static ToolbarScanCache g_ToolbarCache = {0, -1, FALSE};
// g_ToolbarCache is read/modify/written from both the taskbar thread
// (IsCachedNetworkButton, via ToolbarWndProc) and the flyout/hotkey thread
// (QueryToolbarNetworkIconRect -> EnsureToolbarCache). Guard every access so
// the flyout thread can never observe valid==TRUE with a stale networkId,
// and so the two threads never redundantly run DetectNetworkButtonId's full
// discovery scan concurrently. Initialized unconditionally in Wh_ModInit
// (before the tray subclass or the hotkey thread exist), same as
// g_retrobarAnchorLock, so no "is initialized" guard is needed here.
static CRITICAL_SECTION g_toolbarCacheLock;
static void InvalidateToolbarCache() {
    EnterCriticalSection(&g_toolbarCacheLock);
    g_ToolbarCache.valid = FALSE;
    LeaveCriticalSection(&g_toolbarCacheLock);
}

// Click-vs-drag tracking for the tray network icon.
// Never SetCapture on the tray toolbar: that freezes Explorer's taskbar.
// A click is swallowed so the native flyout does not open. A drag past the
// system threshold is handed to Explorer by replaying LBUTTONDOWN through
// DefSubclassProc (not through our subclass), so icon reorder works.
static POINT s_iconLBtnDownPt = {};
static BOOL  s_iconLBtnDown = FALSE;
static BOOL  s_iconDragging = FALSE;
static HWND  s_iconDragToolbar = NULL;
static BOOL  s_flyoutWasVisibleOnDown = FALSE;
static RECT  s_lastNetworkIconScreenRect = {};
static BOOL  s_haveLastNetworkIconRect = FALSE;

static void ResetNetworkIconDragState() {
    s_iconLBtnDown = FALSE;
    s_iconDragging = FALSE;
    s_iconDragToolbar = NULL;
}

// --- Double-click gesture lock -------------------------------------
// Windows delivers the second press of a double-click as WM_LBUTTONDBLCLK,
// and the pointer can drift a few pixels between the two presses, so the
// second press can hit-test onto a NEIGHBOURING tray icon (e.g. the Action
// Center flag). If that press leaks through to Explorer, the shell routes it
// and its button-up to whichever icon is under the pointer, and the wrong
// flyout opens (Action Center instead of the network flyout). To prevent
// that, remember every click we swallowed on the network icon; a following
// press within the system double-click window of that click belongs to THIS
// gesture even if it hit-tests elsewhere, so it is claimed and swallowed
// together with its button-up.
static DWORD s_lastNetworkClickTick = 0;
static POINT s_lastNetworkClickPt = {};

static BOOL IsWithinDoubleClickOfLastNetworkClick(POINT pt) {
    if (!s_lastNetworkClickTick) return FALSE;
    DWORD dwDoubleClick = GetDoubleClickTime();
    DWORD dwWindow = (dwDoubleClick > CLICK_DEBOUNCE_MS) ? dwDoubleClick
                                                         : (DWORD)CLICK_DEBOUNCE_MS;
    DWORD now = GetTickCount();
    if (now - s_lastNetworkClickTick > dwWindow) return FALSE;
    // Windows' own double-click rect is SM_CXDOUBLECLK wide, anchored to the
    // first press; add the drag threshold as slack so a press that clearly
    // started as a system double-click but slipped off the icon edge is still
    // claimed. This stays far smaller than a tray icon, so a deliberate click
    // on a neighbouring icon is never stolen.
    int slackX = GetSystemMetrics(SM_CXDOUBLECLK) / 2 + GetSystemMetrics(SM_CXDRAG);
    int slackY = GetSystemMetrics(SM_CYDOUBLECLK) / 2 + GetSystemMetrics(SM_CYDRAG);
    return (abs(pt.x - s_lastNetworkClickPt.x) <= slackX &&
            abs(pt.y - s_lastNetworkClickPt.y) <= slackY);
}

static HWND FindPrimaryTrayToolbar() {
    if (G_hSubclassedToolbar && IsWindow(G_hSubclassedToolbar))
        return G_hSubclassedToolbar;
    // Inside RetroBar.exe there is no Explorer toolbar in this process; the
    // flyout is anchored from the click point instead (see RetroBarTray).
    if (g_IsRetroBarHost) return NULL;
    // FindWindowW may return RetroBar's same-named decoy window; enumerate
    // to the Shell_TrayWnd owned by THIS (explorer) process.
    HWND hTray = FindCurrentProcessTrayWnd();
    if (!hTray) return NULL;
    HWND hNotify   = FindWindowExW(hTray,    NULL, L"TrayNotifyWnd",    NULL);
    HWND hSysPager = hNotify ? FindWindowExW(hNotify, NULL, L"SysPager", NULL) : NULL;
    return hSysPager ? FindWindowExW(hSysPager, NULL, L"ToolbarWindow32", NULL) : NULL;
}

static void DetectNetworkButtonId(HWND hToolbar, int* outButtonId);

static void EnsureToolbarCache(HWND hToolbar) {
    if (!hToolbar) return;
    DWORD_PTR countResult = 0;
    if (!SendMessageTimeoutW(hToolbar, TB_BUTTONCOUNT, 0, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &countResult))
        return;
    int currentCount = (int)countResult;
    // The lock is only used to READ the validity flag and to PUBLISH the
    // result. DetectNetworkButtonId() issues ~2 x buttonCount cross-thread
    // SendMessageTimeoutW calls to the taskbar thread, and that same thread
    // reaches this function via ToolbarWndProc -> IsCachedNetworkButton on
    // every tray mouse message. Running the scan under the lock made the
    // taskbar thread block in EnterCriticalSection while the flyout/hotkey
    // thread was sending to it: every send then burned its full 200 ms
    // timeout (~4-5 s of frozen taskbar with a dozen tray icons). Two
    // threads racing here can at worst both scan; they compute the same
    // answer, and that is far cheaper than stalling the taskbar.
    bool needScan;
    {
        CsGuard g(g_toolbarCacheLock);
        needScan = !g_ToolbarCache.valid ||
                   currentCount != g_ToolbarCache.buttonCount;
    }
    if (!needScan) return;

    int detectedId = -1;
    DetectNetworkButtonId(hToolbar, &detectedId);   // no lock held

    CsGuard g(g_toolbarCacheLock);
    g_ToolbarCache.networkId   = detectedId;
    g_ToolbarCache.buttonCount = currentCount;
    g_ToolbarCache.valid       = (detectedId != -1);
}

static BOOL QueryToolbarNetworkIconRect(HWND hToolbar, RECT* outRect) {
    if (!hToolbar || !outRect) return FALSE;
    EnsureToolbarCache(hToolbar);
    int networkId;
    EnterCriticalSection(&g_toolbarCacheLock);
    networkId = g_ToolbarCache.networkId;
    LeaveCriticalSection(&g_toolbarCacheLock);
    if (networkId == -1) return FALSE;
    // PositionWindowNearTray can run on the hotkey thread. Don't use a
    // blocking SendMessage here: if the toolbar thread is waiting on us
    // we would deadlock explorer.exe.
    DWORD_PTR idx = (DWORD_PTR)-1;
    if (!SendMessageTimeoutW(hToolbar, TB_COMMANDTOINDEX, (WPARAM)networkId, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &idx) || (int)idx < 0)
        return FALSE;
    RECT rc = {};
    DWORD_PTR gotRect = 0;
    if (!SendMessageTimeoutW(hToolbar, TB_GETITEMRECT, idx, (LPARAM)&rc,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &gotRect) || !gotRect)
        return FALSE;
    if (IsRectEmpty(&rc)) return FALSE;
    MapWindowPoints(hToolbar, NULL, (POINT*)&rc, 2);
    *outRect = rc;
    // Resolved only here (the flyout/hotkey-thread caller of this function),
    // so publish it under the same lock for the taskbar-thread reader below
    // rather than a bare unsynchronized write.
    EnterCriticalSection(&g_toolbarCacheLock);
    s_lastNetworkIconScreenRect = rc;
    s_haveLastNetworkIconRect = TRUE;
    LeaveCriticalSection(&g_toolbarCacheLock);
    return TRUE;
}

// ---------------------------------------------------------------------------
// Explorer -> RetroBar network icon publication
// ---------------------------------------------------------------------------
// The Explorer instance of the mod already knows the network notify icon's
// owner window and callback message in-process (IsNetworkButton() reads the
// toolbar's TRAYDATA directly through TBBUTTON.dwData). Instead of having the
// RetroBar instance rediscover the same data cross-process - which needed an
// OpenProcess(PROCESS_VM_WRITE) handle on explorer.exe, VirtualAllocEx and
// ReadProcessMemory, all of which AV/EDR products flag - the Explorer instance
// answers a registered query message on an invisible top-level window (see
// CreateTrayInfoWindow - it must be a real top-level window, not
// HWND_MESSAGE, so it can also receive the broadcast TaskbarCreated message),
// and the RetroBar instance simply asks (see RetroBarTray::QueryExplorerForNetworkIcon).
// wParam selects the field, the answer is the LRESULT (0 = unknown / no
// network icon in this explorer.exe).
// Compatibility identifiers used by companion taskbar mods; the UI remains Windows 8-style.
static const PCWSTR kTrayInfoClassName = L"Win7NetFlyout_TrayInfoWnd";
static UINT g_uQueryNetworkIconMsg = 0;
static HWND g_hTrayInfoWnd = NULL;           // hotkey thread of the Explorer host
static bool g_trayInfoClassRegistered = false;
enum TrayInfoField : WPARAM {
    TRAYINFO_HWND         = 0,
    TRAYINFO_CALLBACK_MSG = 1,
    TRAYINFO_UID          = 2,
    TRAYINFO_VERSION      = 3,
};

static UINT GetQueryNetworkIconMessage() {
    if (!g_uQueryNetworkIconMsg)
        g_uQueryNetworkIconMsg = RegisterWindowMessageW(L"Win7NetFlyout_QueryNetworkIcon");
    return g_uQueryNetworkIconMsg;
}

// Layout of the per-icon data Explorer's notification toolbar stores in
// TBBUTTON.dwData (the same layout ManagedShell/RetroBar rely on). Only read
// in-process, by the Explorer host.
#pragma pack(push, 8)
struct TrayItemData {
    HWND  hwnd;
    UINT  uID;
    UINT  uCallbackMessage;
    DWORD dwState;
    DWORD uVersion;
    HICON hIcon;
};
#pragma pack(pop)

// Explorer host only. Resolves the network notify icon's TRAYDATA from the
// cached network button. Every toolbar access is a bounded
// SendMessageTimeoutW, and no lock is held across them.
static BOOL QueryNetworkTrayItemData(TrayItemData* out) {
    ZeroMemory(out, sizeof(*out));
    HWND hToolbar = FindPrimaryTrayToolbar();
    if (!hToolbar) return FALSE;
    EnsureToolbarCache(hToolbar);
    int networkId;
    {
        CsGuard g(g_toolbarCacheLock);
        networkId = g_ToolbarCache.valid ? g_ToolbarCache.networkId : -1;
    }
    if (networkId == -1) return FALSE;
    DWORD_PTR idx = (DWORD_PTR)-1;
    if (!SendMessageTimeoutW(hToolbar, TB_COMMANDTOINDEX, (WPARAM)networkId, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &idx) || (int)idx < 0)
        return FALSE;
    TBBUTTON tb{};
    DWORD_PTR got = 0;
    if (!SendMessageTimeoutW(hToolbar, TB_GETBUTTON, idx, (LPARAM)&tb,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &got) || !got || !tb.dwData)
        return FALSE;
    const TrayItemData* data = reinterpret_cast<const TrayItemData*>(tb.dwData);
    if (!data->hwnd || !IsWindow(data->hwnd)) return FALSE;
    *out = *data;
    return TRUE;
}

static LRESULT CALLBACK TrayInfoWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == g_uQueryNetworkIconMsg && g_uQueryNetworkIconMsg) {
        TrayItemData data;
        if (!QueryNetworkTrayItemData(&data)) return 0;
        switch (wParam) {
            case TRAYINFO_HWND:         return (LRESULT)(ULONG_PTR)data.hwnd;
            case TRAYINFO_CALLBACK_MSG: return (LRESULT)data.uCallbackMessage;
            case TRAYINFO_UID:          return (LRESULT)data.uID;
            case TRAYINFO_VERSION:      return (LRESULT)data.uVersion;
        }
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

// Created on the Explorer host's hotkey thread (it owns a message loop and
// outlives every tray-interception state), destroyed by the same thread on
// its way out; the class is unregistered in Wh_ModUninit after the thread
// has been joined.
static void CreateTrayInfoWindow() {
    if (g_hTrayInfoWnd) return;
    HINSTANCE hInst = HINST_THISCOMPONENT;
    if (!g_trayInfoClassRegistered) {
        WNDCLASSW wc = {0};
        wc.lpfnWndProc   = TrayInfoWndProc;
        wc.hInstance     = hInst;
        wc.lpszClassName = kTrayInfoClassName;
        if (!RegisterClassW(&wc)) {
            Wh_Log(L"TrayInfo: RegisterClassW failed (%lu)", GetLastError());
            return;
        }
        g_trayInfoClassRegistered = true;
    }
    UINT queryMsg = GetQueryNetworkIconMessage();
    // Note: this window is intentionally a real (never-shown) top-level
    // window - WS_POPUP with WS_EX_TOOLWINDOW to keep it out of the taskbar
    // and alt-tab - rather than an HWND_MESSAGE window. HWND_MESSAGE windows
    // never receive HWND_BROADCAST messages (documented behavior), and
    // TaskbarCreated is broadcast; before the flyout has ever been opened,
    // this window is the hotkey thread's only window, so with HWND_MESSAGE
    // the thread could never observe TaskbarCreated and would fail to
    // reinstall tray interception after an in-process taskbar recreation
    // (ExplorerPatcher settings changes, a taskbar restart, tray churn).
    g_hTrayInfoWnd = CreateWindowExW(WS_EX_TOOLWINDOW, kTrayInfoClassName, L"",
                                     WS_POPUP, 0, 0, 0, 0,
                                     NULL, NULL, hInst, NULL);
    if (!g_hTrayInfoWnd) {
        Wh_Log(L"TrayInfo: CreateWindowExW failed (%lu)", GetLastError());
        return;
    }
    Wh_Log(L"[NETWORK-IPC] Win7 companion host created pid=%lu tid=%lu", GetCurrentProcessId(), GetCurrentThreadId());
    // UIPI blocks registered messages from a lower-integrity sender; let a
    // non-elevated RetroBar query an elevated explorer.exe as well. The same
    // applies to TaskbarCreated itself when this host can be elevated
    // relative to whatever (re)created the taskbar.
    if (queryMsg)
        ChangeWindowMessageFilterEx(g_hTrayInfoWnd, queryMsg, MSGFLT_ALLOW, NULL);
    UINT taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
    if (taskbarCreatedMsg)
        ChangeWindowMessageFilterEx(g_hTrayInfoWnd, taskbarCreatedMsg, MSGFLT_ALLOW, NULL);
}

static void DestroyTrayInfoWindow() {
    if (g_hTrayInfoWnd) {
        DestroyWindow(g_hTrayInfoWnd);
        g_hTrayInfoWnd = NULL;
    }
}

// Anchor rect captured by the RetroBar SendNotifyMessageW hook (the click
// point on the RetroBar-drawn icon). RetroBar has no ToolbarWindow32 in this
// process, so GetNetworkIconScreenRect() uses this instead; see the
// RetroBarTray namespace.
static RECT  s_retrobarNetworkAnchor = {};
static BOOL  s_haveRetrobarAnchor = FALSE;
static CRITICAL_SECTION g_retrobarAnchorLock;
static BOOL  g_retrobarAnchorLockInit = FALSE;

void SetRetroBarNetworkAnchor(POINT clickPt) {
    // g_retrobarAnchorLock is initialized unconditionally in Wh_ModInit.
    // A small rect centered on the click point is enough for
    // PositionWindowNearTray: it only needs a representative point and the
    // monitor to resolve the correct taskbar edge and DPI.
    const int half = ScaleDpi(8);
    EnterCriticalSection(&g_retrobarAnchorLock);
    s_retrobarNetworkAnchor.left   = clickPt.x - half;
    s_retrobarNetworkAnchor.right  = clickPt.x + half;
    s_retrobarNetworkAnchor.top    = clickPt.y - half;
    s_retrobarNetworkAnchor.bottom = clickPt.y + half;
    s_haveRetrobarAnchor = TRUE;
    LeaveCriticalSection(&g_retrobarAnchorLock);
}

static BOOL GetRetroBarNetworkAnchorRect(RECT* outRect) {
    if (!outRect || !g_IsRetroBarHost || !s_haveRetrobarAnchor) return FALSE;
    EnterCriticalSection(&g_retrobarAnchorLock);
    *outRect = s_retrobarNetworkAnchor;
    BOOL valid = s_haveRetrobarAnchor && !IsRectEmpty(&s_retrobarNetworkAnchor);
    LeaveCriticalSection(&g_retrobarAnchorLock);
    return valid;
}

static BOOL GetNetworkIconScreenRect(RECT* outRect) {
    if (!outRect) return FALSE;
    SetRectEmpty(outRect);
    // RetroBar: prefer the anchor captured from the actual icon click.
    if (g_IsRetroBarHost && GetRetroBarNetworkAnchorRect(outRect))
        return TRUE;
    HWND hToolbar = FindPrimaryTrayToolbar();
    if (hToolbar && QueryToolbarNetworkIconRect(hToolbar, outRect))
        return TRUE;
    EnterCriticalSection(&g_toolbarCacheLock);
    BOOL haveRect = s_haveLastNetworkIconRect;
    RECT cachedRect = s_lastNetworkIconScreenRect;
    LeaveCriticalSection(&g_toolbarCacheLock);
    if (haveRect) {
        *outRect = cachedRect;
        return TRUE;
    }
    // RetroBar fallback (e.g. flyout opened via the hotkey before any click):
    // keep using the last known anchor rather than the corner default.
    if (g_IsRetroBarHost && GetRetroBarNetworkAnchorRect(outRect))
        return TRUE;
    return FALSE;
}

static UINT GetDpiForScreenRect(const RECT* rc) {
    if (!rc) return 96;
    HMONITOR hMon = MonitorFromRect(rc, MONITOR_DEFAULTTONEAREST);
    using GetDpiForMonitor_t = HRESULT (WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static GetDpiForMonitor_t pGetDpiForMonitor = nullptr;
    static bool tried = false;
    if (!tried) {
        tried = true;
        HMODULE hShcore = GetModuleHandleW(L"shcore.dll");
        if (!hShcore)
            hShcore = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hShcore)
            pGetDpiForMonitor = (GetDpiForMonitor_t)GetProcAddress(hShcore, "GetDpiForMonitor");
    }
    if (pGetDpiForMonitor && hMon) {
        UINT dpiX = 96, dpiY = 96;
        if (SUCCEEDED(pGetDpiForMonitor(hMon, 0 /* MDT_EFFECTIVE_DPI */, &dpiX, &dpiY)) && dpiX >= 96)
            return dpiX;
    }
    return 96;
}

static bool InitPniduiInfo() {
    if (g_pniduiBase) return true;

    // Bare-name lookup: matches pnidui.dll regardless of where it was loaded
    // from (AppData, ProgramData, mod folder, System32, or native on Win10),
    // so there's no need to also probe the ExplorerPatcher install path
    // first - GetModuleHandleW matches by base name, not by the directory
    // the module actually loaded from.
    HMODULE hPnidui = GetModuleHandleW(L"pnidui.dll");
    if (hPnidui) {
        Wh_Log(L"pnidui.dll found via simple name lookup");
        goto found;
    }

    // Continue retrying the lookup; avoid repeating the same diagnostic.
    MOD_LOG_PERIODIC(60000, L"pnidui.dll not loaded; legacy icon detection unavailable");
    return false;

found:
    // Get module information (base address and size)
    MODULEINFO mi{};
    if (!GetModuleInformation(GetCurrentProcess(), hPnidui, &mi, sizeof(mi))) {
        Wh_Log(L"GetModuleInformation failed for pnidui.dll (error: %lu)", GetLastError());
        return false;
    }
    
    g_pniduiBase = (BYTE*)mi.lpBaseOfDll;
    g_pniduiEnd  = g_pniduiBase + mi.SizeOfImage;
    Wh_Log(L"pnidui.dll loaded at %p-%p (size: %lu bytes)", 
           g_pniduiBase, g_pniduiEnd, mi.SizeOfImage);
    
    return true;
}

static BOOL IsNetworkButton(HWND hToolbar, int buttonIndex) {
    if (buttonIndex < 0 || !g_pniduiBase) return FALSE;
    TBBUTTON tb{};
    DWORD_PTR got = 0;
    if (!SendMessageTimeoutW(hToolbar, TB_GETBUTTON, (WPARAM)buttonIndex, (LPARAM)&tb,
                              SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &got) || !got) {
        return FALSE;
    }
    if (!tb.dwData) return FALSE;
    HWND hIconWnd = *(HWND*)tb.dwData;
    if (!hIconWnd || !IsWindow(hIconWnd)) return FALSE;
    WCHAR className[256]{};
    if (!GetClassNameW(hIconWnd, className, ARRAYSIZE(className))) return FALSE;
    if (wcsncmp(className, L"ATL:", 4) != 0) return FALSE;
    const WCHAR* hexPart = className + 4;
    ULONG_PTR addr = 0;
    while (*hexPart) {
        WCHAR c = *hexPart;
        int digit = 0;
        if      (c >= L'0' && c <= L'9') digit = c - L'0';
        else if (c >= L'A' && c <= L'F') digit = 10 + (c - L'A');
        else if (c >= L'a' && c <= L'f') digit = 10 + (c - L'a');
        else break;
        addr = (addr << 4) | digit;
        hexPart++;
    }
    return (addr >= (ULONG_PTR)g_pniduiBase && addr < (ULONG_PTR)g_pniduiEnd);
}

void RecalcArrowRect() {
    int labelMidY = WIFI_LABEL_Y + (HEADER_HEIGHT - WIFI_LABEL_Y) / 2;
    int btnH = ScaleDpi(16), btnW = ScaleDpi(16);
    int totalHeight = GetTotalListHeight();
    int visibleHeight = LIST_Y_END - LIST_Y_START;
    int scrollbarOffset = (totalHeight > visibleHeight) ? ScaleDpi(15) : 0;
    int margineDestroFreccia = ScaleDpi(20) + scrollbarOffset;
    g_rcArrowButton.right  = WINDOW_WIDTH - margineDestroFreccia;
    g_rcArrowButton.left   = g_rcArrowButton.right - btnW;
    g_rcArrowButton.top    = labelMidY - btnH/2;
    g_rcArrowButton.bottom = labelMidY + btnH/2;
}

void UpdateLayoutGeometry(int) { /* Controls are laid out during paint. */ }

static BOOL BringProfileDialogToForeground() {
    if (!g_hProfileDialogThread)
        return FALSE;

    DWORD tid = GetThreadId(g_hProfileDialogThread);
    if (!tid)
        return FALSE;

    struct EnumData {
        HWND hwnd;
    } data = {};

    EnumThreadWindows(tid, [](HWND h, LPARAM lp) WINAPI -> BOOL {
        EnumData* data = reinterpret_cast<EnumData*>(lp);
        if (!IsWindowVisible(h))
            return TRUE;

        data->hwnd = h;
        return FALSE;
    }, reinterpret_cast<LPARAM>(&data));

    if (!data.hwnd)
        return FALSE;

    if (IsIconic(data.hwnd))
        ShowWindow(data.hwnd, SW_RESTORE);
    else
        ShowWindow(data.hwnd, SW_SHOWNORMAL);

    BringWindowToTop(data.hwnd);
    SetForegroundWindow(data.hwnd);

    FLASHWINFO flashInfo = { sizeof(flashInfo) };
    flashInfo.hwnd = data.hwnd;
    flashInfo.dwFlags = FLASHW_CAPTION | FLASHW_TRAY;
    flashInfo.uCount = 3;
    FlashWindowEx(&flashInfo);

    return TRUE;
}

static DWORD WINAPI WlanProfileDialogThreadProc(LPVOID lpParam) {
    std::unique_ptr<WlanProfileDialogContext> context(
        static_cast<WlanProfileDialogContext*>(lpParam));

    if (!context)
        return ERROR_INVALID_PARAMETER;

    typedef DWORD (WINAPI *WlanUIEditProfile_t)(
        DWORD dwClientVersion,
        LPCWSTR wstrProfileName,
        GUID* pInterfaceGuid,
        HWND hWnd,
        DWORD wlStartPage,
        PVOID pReserved,
        DWORD* pdwReasonCode);

    HMODULE hWlanUi = LoadLibraryExW(
        L"wlanui.dll",
        nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32);

    if (!hWlanUi)
        return GetLastError();

    WlanUIEditProfile_t editProfile =
        reinterpret_cast<WlanUIEditProfile_t>(
            GetProcAddress(hWlanUi, "WlanUIEditProfile"));

    DWORD result = ERROR_PROC_NOT_FOUND;

    if (editProfile) {
        DWORD reasonCode = 0;

        // This opens the native Wireless Network Properties dialog for the
        // saved Wi-Fi profile itself. Do not replace this with the Network
        // Connections shell "properties" verb: that opens the adapter/connection
        // properties on many systems, which is a fidelity regression from the
        // intended older behavior and from the documented Native Network
        // Menus feature.
        result = editProfile(
            1,
            context->profileName,
            &context->interfaceGuid,
            nullptr,
            0,
            nullptr,
            &reasonCode);
    }

    FreeLibrary(hWlanUi);
    return result;
}
// Keep WlanUIEditProfile as the primary implementation for the
// "Properties" command on saved Wi-Fi profiles.
//
// This is intentional. There are two different native Windows dialogs that
// are easy to confuse:
//
// 1. The Network Connections shell "properties" verb, invoked through
//    shell:::{7007ACC7-3202-11D1-AAD2-00805FC1270E}\::{adapter-guid}
//    with lpVerb = "properties". On many systems this opens the adapter or
//    connection properties page. That is useful as a fallback, but it is not
//    the same UI that older systems showed for a saved Wi-Fi network profile.
//
// 2. WlanUIEditProfile from wlanui.dll. This opens the native Wireless
//    Network Properties dialog for the saved Wi-Fi profile itself, including
//    the profile-specific wireless/security settings. This is the dialog the
//    old-style flyout is expected to open when the user right-clicks a
//    saved Wi-Fi network and chooses "Properties".
//
// Replacing WlanUIEditProfile with the shell "properties" verb makes the code
// simpler from a teardown/threading point of view, but it changes the visible
// behavior: "Properties" starts opening the network adapter properties instead
// of the saved wireless profile properties. That is a fidelity regression from
// the intended older behavior and from the documented "Native Network
// Menus" feature in this mod's README.
//
// Therefore the order here is deliberate:
// - First try WlanUIEditProfile for saved Wi-Fi profiles.
// - Only if that path is unavailable or cannot be started, fall back to the
//   Network Connections shell verb.
// - If even that fails, fall back to opening the Network Connections folder.
//
// The WlanUIEditProfile dialog is still native Windows UI. The mod does not
// implement or fake the property sheet; it only asks wlanui.dll to show the
// same profile editor that Windows provides. The worker thread is used only so
// the flyout's UI thread is not blocked by a modal native dialog. Cleanup code
// must account for that thread, but removing this path entirely would trade a
// lifecycle concern for a user-visible behavior regression.
void ShowContextMenu(HWND hwnd, int itemIndex, POINT pt) {
    WifiNetworkItem menuItem = {};
    EnterCriticalSection(&g_Ctx.csLock);
    if (itemIndex < 0 || itemIndex >= g_NetworkCount) {
        LeaveCriticalSection(&g_Ctx.csLock);
        return;
    }
    menuItem = g_NetworkList[itemIndex];
    LeaveCriticalSection(&g_Ctx.csLock);

    GUID targetGuid = menuItem.interfaceGuid;
    WCHAR targetSsid[33] = {0};
    StringCchCopyW(targetSsid, ARRAYSIZE(targetSsid), menuItem.ssid);

    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) return;
    if (menuItem.connState == CONN_STATE_CONNECTED) {
        AppendMenuW(hMenu, MF_STRING, IDM_DISCONNECT, LOC(STR_CTX_DISCONNECT));
        AppendMenuW(hMenu, MF_STRING, IDM_STATUS,     LOC(STR_CTX_STATUS));
    } else if (menuItem.connState == CONN_STATE_CONNECTING) {
        AppendMenuW(hMenu, MF_STRING | MF_GRAYED, IDM_CONNECT, LOC(STR_CONNECTING));
    } else {
        AppendMenuW(hMenu, MF_STRING, IDM_CONNECT, LOC(STR_CTX_CONNECT));
    }
    if (menuItem.hasProfile) {
        AppendMenuW(hMenu, MF_STRING, IDM_PROPERTIES, LOC(STR_CTX_PROPERTIES));
    }
    if (g_Settings.theme == 1) {
        DarkContextMenu::Apply(TRUE);
    }
    int cmd = TrackPopupMenu(hMenu, TPM_LEFTALIGN|TPM_RIGHTBUTTON|TPM_RETURNCMD, pt.x, pt.y, 0, hwnd, NULL);
    if (g_Settings.theme == 1) {
        DarkContextMenu::Restore();
    }
    if (cmd > 0) {
        WifiNetworkItem targetItem = {};
        int targetIndex = -1;
        EnterCriticalSection(&g_Ctx.csLock);
        g_ContextMenuTargetIndex = -1;
        for (int i = 0; i < g_NetworkCount; ++i) {
            if (IsEqualGUID(g_NetworkList[i].interfaceGuid, targetGuid) &&
                wcscmp(g_NetworkList[i].ssid, targetSsid) == 0) {
                targetIndex = i;
                targetItem = g_NetworkList[i];
                g_ContextMenuTargetIndex = i;
                break;
            }
        }
        LeaveCriticalSection(&g_Ctx.csLock);
        if (targetIndex < 0) {
            DestroyMenu(hMenu);
            return;
        }

        switch (cmd) {
        case IDM_CONNECT:
            ConnectToNetwork(targetIndex);
            break;
        case IDM_DISCONNECT:
            DisconnectFromNetwork(targetIndex);
            break;
        case IDM_STATUS:
case IDM_PROPERTIES:
{
    BOOL launched = FALSE;

    // For saved Wi-Fi profiles, "Properties" should open the native
    // Wireless Network Properties dialog for the profile itself, not the
    // adapter properties page. Routing IDM_PROPERTIES directly through the
    // Network Connections shell PIDL opens the adapter/connection properties
    // on many systems, which is a fidelity regression from the intended
    // old-style behavior and from the documented "Native Network Menus"
    // feature. Keep WlanUIEditProfile as the first choice, and use the shell
    // verb path only as a safe fallback for unsupported cases.
    if (cmd == IDM_PROPERTIES && targetItem.hasProfile &&
        !IsEqualGUID(targetItem.interfaceGuid, GUID_NULL)) {
        if (g_hProfileDialogThread &&
            WaitForSingleObject(g_hProfileDialogThread, 0) == WAIT_OBJECT_0) {
            CloseHandle(g_hProfileDialogThread);
            g_hProfileDialogThread = NULL;
        }

        if (!g_hProfileDialogThread) {
            std::unique_ptr<WlanProfileDialogContext> context(
                new WlanProfileDialogContext{});

            StringCchCopyW(
                context->profileName,
                ARRAYSIZE(context->profileName),
                targetItem.ssid);

            context->interfaceGuid = targetItem.interfaceGuid;

            WlanProfileDialogContext* rawContext = context.release();

            HANDLE thread = CreateThread(
                NULL,
                0,
                WlanProfileDialogThreadProc,
                rawContext,
                0,
                NULL);

            if (thread) {
                g_hProfileDialogThread = thread;
                launched = TRUE;
            } else {
                delete rawContext;
            }
        } else {
            // A profile-properties dialog is already open. Do not fall through
            // to adapter properties, because that would show a different UI for
            // the same "Properties" command. Bring/flash the existing dialog so
            // the command gives visible feedback instead of appearing to do
            // nothing.
            if (!BringProfileDialogToForeground()) {
                Wh_Log(L"Properties dialog already open, but no visible dialog window was found");
            }
            launched = TRUE;
        }
    }

    if (!launched && !IsEqualGUID(targetItem.interfaceGuid, GUID_NULL)) {
        WCHAR szGuid[64] = {0};

        if (StringFromGUID2(
                targetItem.interfaceGuid,
                szGuid,
                ARRAYSIZE(szGuid)) > 0) {
            std::wstring path =
                L"shell:::{7007ACC7-3202-11D1-AAD2-00805FC1270E}\\::" +
                std::wstring(szGuid);

            LPITEMIDLIST pidl = nullptr;

            if (SUCCEEDED(SHParseDisplayName(
                    path.c_str(),
                    nullptr,
                    &pidl,
                    0,
                    nullptr)) && pidl) {
                SHELLEXECUTEINFOW sei = { sizeof(sei) };

                sei.fMask =
                    SEE_MASK_INVOKEIDLIST |
                    SEE_MASK_IDLIST |
                    SEE_MASK_FLAG_NO_UI;

                sei.hwnd = hwnd;
                sei.lpIDList = pidl;
                sei.nShow = SW_SHOWNORMAL;

                sei.lpVerb =
                    (cmd == IDM_STATUS) ? L"status" : L"properties";

                launched = ShellExecuteExW(&sei);

                if (!launched) {
                    sei.lpVerb = L"properties";
                    launched = ShellExecuteExW(&sei);
                }

                CoTaskMemFree(pidl);
            }
        }
    }

    if (!launched) {
        ShellExecuteW(
            hwnd,
            L"open",
            L"shell:::{7007ACC7-3202-11D1-AAD2-00805FC1270E}",
            NULL,
            NULL,
            SW_SHOWNORMAL);
    }

    HideFlyoutVisual(hwnd);
}
break;
        }
    }
    DestroyMenu(hMenu);
}



void EnsureRowVisible(int index) {
    int networkCount = GetNetworkCountSafe();
    BOOL showWifiList = (networkCount > 0);
    if (!showWifiList || index < 0 || index >= networkCount) return;
    int visibleHeight = LIST_Y_END - LIST_Y_START;
    int totalHeight = GetTotalListHeight();
    int maxScroll = (totalHeight > visibleHeight) ? (totalHeight - visibleHeight) : 0;
    int y = LIST_Y_START;
    for (int i = 0; i < index; i++)
        y += (i == g_SelectedRowIndex) ? ROW_HEIGHT_EXPANDED : ROW_HEIGHT_NORMAL;
    int rowHeight = (index == g_SelectedRowIndex) ? ROW_HEIGHT_EXPANDED : ROW_HEIGHT_NORMAL;
    int rowTopRel = y - g_ScrollPos;
    int rowBottomRel = rowTopRel + rowHeight;
    if (rowBottomRel > visibleHeight) {
        g_ScrollPos += (rowBottomRel - visibleHeight);
    } else if (rowTopRel < 0) {
        g_ScrollPos += rowTopRel;
    }
    if (totalHeight > visibleHeight) {
        if (g_ScrollPos < maxScroll && rowBottomRel <= visibleHeight) {
            int lastRowBottomAbs = totalHeight;
            int lastRowBottomRel = lastRowBottomAbs - g_ScrollPos;
            if (lastRowBottomRel < visibleHeight) {
                int needed = visibleHeight - lastRowBottomRel;
                int newScroll = g_ScrollPos + needed;
                if (newScroll > maxScroll) newScroll = maxScroll;
                int newRowTopRel = y - newScroll;
                if (newRowTopRel >= 0) {
                    g_ScrollPos = newScroll;
                }
            }
        }
    }
    if (g_ScrollPos > maxScroll) g_ScrollPos = maxScroll;
    if (g_ScrollPos < 0) g_ScrollPos = 0;
    SetScrollPos(g_hWndFlyout, SB_VERT, g_ScrollPos, TRUE);
}

// -------------------------------------------------------
// Flyout Window Procedure
// -------------------------------------------------------
// -------------------------------------------------------
// Windows 8-style Networks pane.
// Reuses the mod's existing WLAN/ethernet data (CaptureNetworkState) - only
// the drawing changes, not how the network list is gathered.
// -------------------------------------------------------
// -------------------------------------------------------
// Hit-test state for the pane. Populated by
// DrawCharmsStyleFlyout() every paint, consumed by the WM_LBUTTONDOWN /
// WM_MOUSEMOVE handlers below, since the Charms layout's geometry has
// nothing to do with the Legacy layout's LIST_Y_START/HitTestRows() metrics.
// -------------------------------------------------------
#define IDC_CHARMS_CONNECT_BUTTON 1101
#define IDC_CHARMS_PW_EDIT        1102
#define IDC_CHARMS_CANCEL_BUTTON  1103
#define IDC_CHARMS_REVEAL_BUTTON  1104

static RECT g_rcCharmsLink             = {0,0,0,0};
static RECT g_rcCharmsAirplaneToggle   = {0,0,0,0};
static RECT g_rcCharmsWifiToggle       = {0,0,0,0};
static RECT g_rcCharmsRows[50]         = {};
static int  g_CharmsRowIndex[50]       = {};
static int  g_CharmsScrollFirst        = 0;
static int  g_CharmsScrollMax          = 0;
static RECT g_rcCharmsBackArrow        = {};
static int  g_CharmsRowCount           = 0;
static int  g_CharmsHoveredRow         = -1;
static int  g_CharmsExpandedRow        = -1;  // row currently showing the inline password box
// -1 = unavailable or not yet queried, 0 = off, 1 = on.
static volatile LONG g_airplaneState = -1;
static volatile LONG g_airplaneBusy = 0;
// -1 unknown/mixed; 0 all PHY radios off; 1 all PHY radios on.
static volatile LONG g_wifiRadioState = -1;
static volatile LONG g_wifiRadioBusy = 0;
static RECT g_rcCharmsAutoConnect      = {0,0,0,0};

// The system-wide airplane switch is exposed by an undocumented COM service.
// Run calls off the UI thread and disable the switch when the service fails.
struct AirplaneRadioManager : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsRMSupported(DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetUIRadioInstances(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSystemRadioState(BOOL*, int*, DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetSystemRadioState(BOOL) = 0;
};
static const GUID kRadioManagerClass = {0x581333f6,0x28db,0x41be,{0xbc,0x7a,0xff,0x20,0x1f,0x12,0xf3,0xf6}};
static const GUID kRadioManagerInterface = {0xdb3afbfb,0x08e6,0x46c6,{0xaa,0x70,0xbf,0x9a,0x34,0xc3,0x0a,0xb7}};
static unsigned __stdcall AirplaneStateWorker(void* param) {
    bool toggle = param != nullptr;
    LONG state = -1;
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (SUCCEEDED(hr)) {
        AirplaneRadioManager* manager = nullptr;
        HRESULT result = CoCreateInstance(kRadioManagerClass, NULL, CLSCTX_LOCAL_SERVER,
                                           kRadioManagerInterface, (void**)&manager);
        if (SUCCEEDED(result) && manager) {
            BOOL enabled = FALSE; int extra = 0; DWORD reason = 0;
            result = manager->GetSystemRadioState(&enabled, &extra, &reason);
            if (SUCCEEDED(result) && toggle) {
                result = manager->SetSystemRadioState(!enabled);
                if (SUCCEEDED(result))
                    result = manager->GetSystemRadioState(&enabled, &extra, &reason);
            }
            if (SUCCEEDED(result)) state = enabled ? 0 : 1;
            manager->Release();
        }
        if (FAILED(result)) MOD_LOG_PERIODIC(60000, L"Airplane mode service unavailable (0x%08lx)", (unsigned long)result);
        CoUninitialize();
    }
    InterlockedExchange(&g_airplaneState, state);
    InterlockedExchange(&g_airplaneBusy, 0);
    HWND hwnd = g_hWndFlyout;
    if (!g_Ctx.isUninitializing && hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_AIRPLANE_STATE, 0, 0);
    return 0;
}
static void RequestAirplaneState(BOOL toggle) {
    if (g_Ctx.isUninitializing || InterlockedCompareExchange(&g_airplaneBusy, 1, 0)) return;
    HANDLE thread = (HANDLE)_beginthreadex(NULL, 0, AirplaneStateWorker,
                                            toggle ? (void*)1 : nullptr, 0, NULL);
    if (!thread) { InterlockedExchange(&g_airplaneBusy, 0); return; }
    EnterCriticalSection(&g_Ctx.csLock);
    g_connectThreads.erase(std::remove_if(g_connectThreads.begin(), g_connectThreads.end(),
        [](HANDLE h) { if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0) return false;
                       CloseHandle(h); return true; }), g_connectThreads.end());
    g_connectThreads.push_back(thread);
    LeaveCriticalSection(&g_Ctx.csLock);
}

// WLAN software radio control. Query every adapter/PHY before changing any;
// report unknown on partial errors or mixed states instead of inventing state.
struct WifiPhy { GUID adapter; WLAN_PHY_RADIO_STATE state; };
static DWORD QueryWifiRadios(HANDLE client, std::vector<WifiPhy>& phys, LONG* state) {
    *state = -1; phys.clear();
    PWLAN_INTERFACE_INFO_LIST interfaces = nullptr;
    DWORD err = WlanEnumInterfaces(client, nullptr, &interfaces);
    if (err != ERROR_SUCCESS) return err;
    bool sawOn = false, sawOff = false;
    if (!interfaces || !interfaces->dwNumberOfItems) err = ERROR_NOT_FOUND;
    for (DWORD i = 0; err == ERROR_SUCCESS && i < interfaces->dwNumberOfItems; ++i) {
        DWORD size = 0; PWLAN_RADIO_STATE radio = nullptr;
        err = WlanQueryInterface(client, &interfaces->InterfaceInfo[i].InterfaceGuid,
            wlan_intf_opcode_radio_state, nullptr, &size, (PVOID*)&radio, nullptr);
        if (err == ERROR_SUCCESS) {
            if (!radio || size < FIELD_OFFSET(WLAN_RADIO_STATE, PhyRadioState) ||
                radio->dwNumberOfPhys == 0 || radio->dwNumberOfPhys > WLAN_MAX_PHY_INDEX ||
                size < FIELD_OFFSET(WLAN_RADIO_STATE, PhyRadioState) +
                       radio->dwNumberOfPhys * sizeof(WLAN_PHY_RADIO_STATE)) {
                err = ERROR_INVALID_DATA;
            } else for (DWORD j = 0; j < radio->dwNumberOfPhys; ++j) {
                auto phy = radio->PhyRadioState[j];
                if (phy.dot11SoftwareRadioState == dot11_radio_state_unknown ||
                    phy.dot11HardwareRadioState == dot11_radio_state_unknown) { err = ERROR_INVALID_DATA; break; }
                bool on = phy.dot11SoftwareRadioState == dot11_radio_state_on &&
                          phy.dot11HardwareRadioState == dot11_radio_state_on;
                sawOn |= on; sawOff |= !on;
                phys.push_back({ interfaces->InterfaceInfo[i].InterfaceGuid, phy });
            }
        }
        if (radio) WlanFreeMemory(radio);
    }
    if (interfaces) WlanFreeMemory(interfaces);
    if (err == ERROR_SUCCESS && !phys.empty() && sawOn != sawOff) *state = sawOn ? 1 : 0;
    return err;
}
static unsigned __stdcall WifiRadioWorker(void* param) {
    bool toggle = param != nullptr;
    DWORD version = 0, err = ERROR_SUCCESS;
    LONG state = -1;
    HANDLE client = nullptr;
    std::vector<WifiPhy> phys;
    err = WlanOpenHandle(2, nullptr, &version, &client);
    if (err == ERROR_SUCCESS) {
        err = QueryWifiRadios(client, phys, &state);
        if (toggle && err == ERROR_SUCCESS && state < 0) err = ERROR_INVALID_STATE;
        if (toggle && err == ERROR_SUCCESS) {
            LONG target = state ? 0 : 1;
            for (auto& phy : phys) {
                phy.state.dot11SoftwareRadioState = target ? dot11_radio_state_on : dot11_radio_state_off;
                DWORD e = WlanSetInterface(client, &phy.adapter, wlan_intf_opcode_radio_state,
                                           sizeof(phy.state), &phy.state, nullptr);
                if (e != ERROR_SUCCESS && err == ERROR_SUCCESS) err = e;
            }
            LONG actual = -1;
            DWORD queryErr = ERROR_SUCCESS;
            // State changes can be asynchronous; wait briefly for confirmation.
            for (int attempt = 0; attempt < 8; ++attempt) {
                queryErr = QueryWifiRadios(client, phys, &actual);
                if (queryErr != ERROR_SUCCESS || actual == target) break;
                Sleep(250);
            }
            state = actual;
            if (queryErr != ERROR_SUCCESS && err == ERROR_SUCCESS) err = queryErr;
            if (err == ERROR_SUCCESS && actual != target) err = ERROR_INVALID_STATE;
        }
        WlanCloseHandle(client, nullptr);
    }
    InterlockedExchange(&g_wifiRadioState, state);
    InterlockedExchange(&g_wifiRadioBusy, 0);
    HWND hwnd = g_hWndFlyout;
    if (!g_Ctx.isUninitializing && hwnd && IsWindow(hwnd))
        PostMessageW(hwnd, WM_WIFI_RADIO_STATE, toggle ? err : ERROR_SUCCESS, toggle ? 1 : 0);
    return 0;
}
static void RequestWifiRadio(BOOL toggle) {
    if (g_Ctx.isUninitializing || InterlockedCompareExchange(&g_wifiRadioBusy, 1, 0)) return;
    HANDLE thread = (HANDLE)_beginthreadex(nullptr, 0, WifiRadioWorker, toggle ? (void*)1 : nullptr, 0, nullptr);
    if (!thread) { InterlockedExchange(&g_wifiRadioBusy, 0); return; }
    EnterCriticalSection(&g_Ctx.csLock);
    g_connectThreads.erase(std::remove_if(g_connectThreads.begin(), g_connectThreads.end(),
        [](HANDLE h) { if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0) return false;
                       CloseHandle(h); return true; }), g_connectThreads.end());
    g_connectThreads.push_back(thread);
    LeaveCriticalSection(&g_Ctx.csLock);
}

static BOOL g_CharmsExpandedConnected  = FALSE;  // expanded row is the active connection
HWND g_hWndCharmsPwEdit         = NULL;
static HWND g_hWndCharmsReveal = NULL;
static bool g_passwordRevealed = false;
static WCHAR g_passwordMask = L'\x25cf';
HWND g_hWndCharmsConnectBtn     = NULL;
HWND g_hWndCharmsCancelBtn      = NULL;
static BOOL g_CharmsConnectHover       = FALSE;
static BOOL g_CharmsCancelHover        = FALSE;
static BOOL g_CharmsHoverAirplaneToggle = FALSE;
static BOOL g_CharmsHoverWifiToggle     = FALSE;
static BOOL g_CharmsHoverAutoConnect    = FALSE;
static BOOL g_CharmsHoverBackArrow      = FALSE;
static HBRUSH g_hBrCharmsPwEdit        = NULL;

// Interruptible, elapsed-time based hover/press transitions. Painting remains
// GDI double buffered; the timer is active only while a transition is live.
#define CHARMS_UI_MOTION_TIMER 1010
struct CharmsUiTransition { double from, target; ULONGLONG started; bool initialized; };
static CharmsUiTransition g_uiRowHover[50] = {};
static CharmsUiTransition g_uiLinkHover = {};
static CharmsUiTransition g_uiToggleAir = {};
static CharmsUiTransition g_uiToggleAirHover = {};
static CharmsUiTransition g_uiToggleWifi = {};
static CharmsUiTransition g_uiToggleWifiHover = {};
static CharmsUiTransition g_uiCheckHover = {}, g_uiBackHover = {};
static CharmsUiTransition g_uiButtonHover[2] = {}, g_uiButtonPress[2] = {};
static ULONGLONG g_uiMotionUntil = 0;
static double CharmsUiValue(CharmsUiTransition& a, double target, HWND parent) {
    const ULONGLONG now = GetTickCount64();
    static BOOL animations = TRUE;
    static ULONGLONG checked = 0;
    if (!checked || now - checked >= 500) {
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
        checked = now ? now : 1;
    }
    if (!a.initialized || !animations) {
        a.from = a.target = target; a.started = now; a.initialized = true;
        return target;
    }
    double t = (double)(now - a.started) / 160.0;
    if (t > 1.0) t = 1.0;
    t = t * t * (3.0 - 2.0 * t);
    double value = a.from + (a.target - a.from) * t;
    if (a.target != target) {
        a.from = value; a.target = target; a.started = now;
        if (parent && IsWindow(parent)) {
            g_uiMotionUntil = now + 160;
            SetTimer(parent, CHARMS_UI_MOTION_TIMER, 16, NULL);
        }
    }
    return value;
}

// --- Windows accent color ---------------------------------------------------
// Windows 8 painted its Charms bar with the user's personalization accent
// color. When "Follow accent color" is enabled we do the same. Primary
// source is DwmGetColorizationColor (the documented DWM API, the same route
// other mods use successfully); the Explorer\Accent registry value and the
// undocumented uxtheme immersive color APIs remain as fallbacks. The result
// is cached; the cache is dropped on WM_SETTINGCHANGE /
// WM_DWMCOLORIZATIONCOLORCHANGED and when the mod's settings are changed.
typedef int   (WINAPI* CharmsGetColorSetPrefProc)(BOOL forceCheckRegistry,
                                                  BOOL skipCheckOnFail);
typedef UINT  (WINAPI* CharmsGetColorTypeFromNameProc)(LPCWSTR name);
typedef DWORD (WINAPI* CharmsGetColorFromSetProc)(UINT colorSet, UINT colorType,
                                                  BOOL ignoreHighContrast,
                                                  DWORD reserved);

static COLORREF g_CharmsAccentColor  = CHARMS_BG_COLOR;
static BOOL     g_CharmsAccentCached = FALSE;

static BOOL CharmsQueryAccentColor(COLORREF* outColor) {
    // 1) DWM colorization color: the documented API, returns the accent as
    //    0xAARRGGBB.
    DWORD colorization = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaque))) {
        *outColor = RGB((colorization >> 16) & 0xFF,
                        (colorization >> 8) & 0xFF,
                        colorization & 0xFF);
        return TRUE;
    }
    // 2) Registry fallback. The DWORD is stored little-endian as 0xAABBGGRR
    //    (a COLORREF with alpha in the top byte) - use it directly.
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
            0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD value = 0, size = sizeof(value);
        LONG result = RegQueryValueExW(hKey, L"AccentColorMenu", NULL, NULL,
                                       (LPBYTE)&value, &size);
        RegCloseKey(hKey);
        if (result == ERROR_SUCCESS && size == sizeof(value) && value != 0) {
            *outColor = value & 0x00FFFFFF;
            return TRUE;
        }
    }
    // 3) Last resort: the immersive color set (what the shell itself queries).
    HMODULE hUxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (hUxtheme) {
        CharmsGetColorSetPrefProc pPref =
            (CharmsGetColorSetPrefProc)(void*)GetProcAddress(
                hUxtheme, MAKEINTRESOURCEA(98));
        CharmsGetColorTypeFromNameProc pType =
            (CharmsGetColorTypeFromNameProc)(void*)GetProcAddress(
                hUxtheme, MAKEINTRESOURCEA(96));
        CharmsGetColorFromSetProc pColor =
            (CharmsGetColorFromSetProc)(void*)GetProcAddress(
                hUxtheme, MAKEINTRESOURCEA(95));
        if (pPref && pType && pColor) {
            int colorSet = pPref(FALSE, FALSE);
            if (colorSet >= 0) {
                UINT colorType = pType(L"ImmersiveStartBackground");
                if (colorType != 0xFFFFFFFFu) {
                    DWORD abgr = pColor((UINT)colorSet, colorType, FALSE, 0);
                    if (abgr != 0) {  // returned as 0xAABBGGRR
                        *outColor = abgr & 0x00FFFFFF;
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// The pane colour currently in effect, based on the "Background color"
// setting: 0 = the classic purple, 1 = the Windows accent color (cached,
// see CharmsQueryAccentColor), 2 = the user's custom hex color. Every
// Charms surface (background, hover bands, toggle track, buttons) derives
// from this so the whole pane stays one colour family.
static COLORREF CharmsPaneBg(void) {
    switch (g_Settings.charmsBackgroundMode) {
        case 1: {  // Windows accent color
            if (!g_CharmsAccentCached) {
                COLORREF accent = CHARMS_BG_COLOR;
                if (CharmsQueryAccentColor(&accent))
                    g_CharmsAccentColor = accent;
                else
                    g_CharmsAccentColor = CHARMS_BG_COLOR;
                g_CharmsAccentCached = TRUE;
            }
            return g_CharmsAccentColor;
        }
        case 2:  // Custom color
            return g_Settings.charmsCustomColor;
        default:  // Default (Purple)
            return CHARMS_BG_COLOR;
    }
}

// Drop the cached accent so it is re-queried (WM_SETTINGCHANGE broadcasts
// accent changes; also used when this mod's own settings are reloaded).
static void CharmsAccentColorInvalidate(void) {
    g_CharmsAccentCached = FALSE;
}

// GDI has no alpha for solid fills, so a "slightly transparent white" is
// pre-blended against whatever the pane colour currently is. Keeping this a
// computation on CHARMS_BG_COLOR (instead of a hardcoded RGB) means the
// button still matches if the pane colour is ever changed.
static COLORREF CharmsBlendWhite(COLORREF bg, int whitePercent) {
    if (whitePercent < 0)   whitePercent = 0;
    if (whitePercent > 100) whitePercent = 100;
    int r = GetRValue(bg), g = GetGValue(bg), b = GetBValue(bg);
    r += ((255 - r) * whitePercent) / 100;
    g += ((255 - g) * whitePercent) / 100;
    b += ((255 - b) * whitePercent) / 100;
    return RGB(r, g, b);
}

// Lighten a color by fixed per-channel amounts (saturating at 255). Used to
// derive the Windows 8 toggle shades (light ring / inner fills) from whatever
// the pane color currently is, so the toggle follows accent/custom colors.
static COLORREF CharmsLighten(COLORREF c, int dr, int dg, int db) {
    int r = GetRValue(c) + dr; if (r > 255) r = 255;
    int g = GetGValue(c) + dg; if (g > 255) g = 255;
    int b = GetBValue(c) + db; if (b > 255) b = 255;
    return RGB(r, g, b);
}

static void DrawCharmsToggle(HDC hdc, int x, int y, BOOL on, BOOL hover,
                             CharmsUiTransition& motion, CharmsUiTransition& hoverMotion) {
    // Pixel-exact Windows 8 toggle (values at 96 DPI): a 12x19 white thumb
    // plus a 38x19 track built from a 2px light ring, a 1px pane-colored gap
    // and an inner fill that hugs the thumb side. Thumb left = OFF, right = ON.
    int w = ScaleDpi(CHARMS_TOGGLE_W), h = ScaleDpi(CHARMS_TOGGLE_H);
    int thumbW = ScaleDpi(12);
    COLORREF bg    = CharmsPaneBg();
    COLORREF ring  = CharmsLighten(bg, 9, 26, 42);
    COLORREF inner = on ? CharmsLighten(bg, 0, 10, 0)
                        : CharmsLighten(bg, 26, 27, 29);
    // Hover = a slightly lighter toggle, instead of a pointer cursor.
    double hoverAmount = CharmsUiValue(hoverMotion, hover ? 1.0 : 0.0, g_hWndFlyout);
    ring = CharmsBlendWhite(ring, (int)(20 * hoverAmount + 0.5));
    inner = CharmsBlendWhite(inner, (int)(20 * hoverAmount + 0.5));

    RECT rcTrack;
    if (on) SetRect(&rcTrack, x, y, x + w - thumbW, y + h);   // thumb on right
    else    SetRect(&rcTrack, x + thumbW, y, x + w, y + h);   // thumb on left

    // 1) light ring over the whole track
    HBRUSH hBrRing = CreateSolidBrush(ring);
    FillRect(hdc, &rcTrack, hBrRing);
    DeleteObject(hBrRing);
    // 2) 1px pane-colored gap inside the 2px ring
    RECT rcGap = rcTrack;
    InflateRect(&rcGap, -ScaleDpi(2), -ScaleDpi(2));
    HBRUSH hBrGap = CreateSolidBrush(bg);
    FillRect(hdc, &rcGap, hBrGap);
    DeleteObject(hBrGap);
    // 3) inner fill: 3px inside on top/bottom/far side, flush at the thumb
    RECT rcIn = rcGap;
    InflateRect(&rcIn, -ScaleDpi(1), -ScaleDpi(1));
    if (on) rcIn.right = rcTrack.right; else rcIn.left = rcTrack.left;
    HBRUSH hBrIn = CreateSolidBrush(inner);
    FillRect(hdc, &rcIn, hBrIn);
    DeleteObject(hBrIn);
    // 4) white thumb, full height
    RECT rcThumb;
    double position = CharmsUiValue(motion, on ? 1.0 : 0.0, g_hWndFlyout);
    int thumbX = x + (int)((w - thumbW) * position + 0.5);
    SetRect(&rcThumb, thumbX, y, thumbX + thumbW, y + h);
    HBRUSH hBrThumb = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdc, &rcThumb, hBrThumb);
    DeleteObject(hBrThumb);
}

static void DrawCharmsCheckbox(HDC hdc, int x, int y, BOOL checked, BOOL hover) {
    int box = ScaleDpi(CHARMS_EXP_CHECKBOX_SIZE);
    RECT rc = { x, y, x + box, y + box };
    double amount = CharmsUiValue(g_uiCheckHover, hover ? 1.0 : 0.0, g_hWndFlyout);
    HBRUSH border = CreateSolidBrush(RGB(255,255,255));
    if (checked) {
        HBRUSH fill = CreateSolidBrush(RGB(210,210,220));
        FillRect(hdc, &rc, fill); DeleteObject(fill);
        int width = std::max(2, ScaleDpi(2));
        HPEN pen = CreatePen(PS_SOLID, width, RGB(24,20,36));
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        POINT pts[] = {{x + box/5, y + box/2}, {x + box*2/5, y + box*7/10},
                       {x + box*4/5, y + box*3/10}};
        Polyline(hdc, pts, ARRAYSIZE(pts));
        SelectObject(hdc, oldPen); DeleteObject(pen);
    } else {
        if (amount > 0.001) {
            HBRUSH fill = CreateSolidBrush(CharmsBlendWhite(CharmsPaneBg(), (int)(10 * amount + 0.5)));
            FillRect(hdc, &rc, fill); DeleteObject(fill);
        }
        FrameRect(hdc, &rc, border);
    }
    DeleteObject(border);
}

static void DrawCharmsSignalIcon(HDC hdc, int x, int y, ULONG signalQuality) {
    y += ScaleDpi(g_Settings.charmsWifiIconOffsetY);
    // Five stepped bars as in the Windows 8.1 reference.
    int barW = ScaleDpi(CHARMS_SIGNAL_BAR_W), gap = ScaleDpi(CHARMS_SIGNAL_BAR_GAP), baseY = y + ScaleDpi(CHARMS_SIGNAL_H);
    int bars = signalQuality == 0 ? 0 :
               (signalQuality >= 80) ? 5 : (signalQuality >= 60) ? 4 :
               (signalQuality >= 40) ? 3 : (signalQuality >= 20) ? 2 : 1;
    // Lit bars are white; unlit ("empty") bars come from the defines above:
    // either derived from the pane color or a fixed RGB of your choosing.
    COLORREF dimColor = (CHARMS_SIGNAL_DIM_FROM_PANE != 0)
        ? CharmsBlendWhite(CharmsPaneBg(), CHARMS_SIGNAL_DIM_PERCENT)
        : CHARMS_SIGNAL_DIM_COLOR;
    for (int i = 0; i < 5; i++) {
        int barH = ScaleDpi(CHARMS_SIGNAL_STEP) * (i + 1);
        BOOL lit = (i < bars);
        HBRUSH hBr = CreateSolidBrush(lit ? g_CharmsFadeTextColor : dimColor);
        RECT rc = { x + i * (barW + gap), baseY - barH, x + i * (barW + gap) + barW, baseY };
        FillRect(hdc, &rc, hBr);
        DeleteObject(hBr);
    }
}

// Larger five-bar signal glyph used in the Windows 8.1 layout.
static void DrawCharmsSignal81(HDC hdc, int x, int y, ULONG quality) {
    y += ScaleDpi(g_Settings.charmsWifiIconOffsetY);
    int lit = quality == 0 ? 0 : quality >= 80 ? 5 : quality >= 60 ? 4 : quality >= 40 ? 3 : quality >= 20 ? 2 : 1;
    COLORREF dim = CHARMS_SIGNAL_DIM_FROM_PANE ? CharmsBlendWhite(CharmsPaneBg(), CHARMS_SIGNAL_DIM_PERCENT) : CHARMS_SIGNAL_DIM_COLOR;
    int width = ScaleDpi(4), gap = ScaleDpi(1), bottom = y + ScaleDpi(20);
    for (int i = 0; i < 5; ++i) {
        int height = ScaleDpi((i + 1) * 4);
        HBRUSH brush = CreateSolidBrush(i < lit ? g_CharmsFadeTextColor : dim);
        RECT rc = {x + i * (width + gap), bottom - height, x + i * (width + gap) + width, bottom};
        FillRect(hdc, &rc, brush); DeleteObject(brush);
    }
}

static COLORREF CharmsMixColor(COLORREF a, COLORREF b, int pctB) {
    if (pctB <= 0) return a;
    if (pctB >= 100) return b;
    int r = GetRValue(a) + (GetRValue(b) - GetRValue(a)) * pctB / 100;
    int g = GetGValue(a) + (GetGValue(b) - GetGValue(a)) * pctB / 100;
    int bl = GetBValue(a) + (GetBValue(b) - GetBValue(a)) * pctB / 100;
    return RGB(r, g, bl);
}
// Child buttons swallow WM_MOUSEMOVE, so the parent never sees the hover.
// This tiny subclass tracks it on the button itself and keeps the arrow
// cursor (hover feedback = the lighter DRAWITEM fill, not a pointer).
static LRESULT CALLBACK CharmsButtonSubclassProc(HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRef) {
    BOOL* ph = (BOOL*)dwRef;
    switch (uMsg) {
    case WM_ERASEBKGND:
        // Owner-drawn buttons paint their whole client in WM_DRAWITEM. Do not
        // let the native BUTTON erase with a light brush before that paint.
        return 1;
    case WM_MOUSEMOVE:
        if (ph && !*ph) { *ph = TRUE; InvalidateRect(hWnd, NULL, FALSE); }
        SetCursor(LoadCursor(NULL, IDC_ARROW));
        { TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, hWnd, 0 };
          TrackMouseEvent(&tme); }
        break;
    case WM_MOUSELEAVE:
        if (ph && *ph) { *ph = FALSE; InvalidateRect(hWnd, NULL, FALSE); }
        break;
    case WM_NCDESTROY:
        RemoveWindowSubclass(hWnd, CharmsButtonSubclassProc, uIdSubclass);
        break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Optional GDI+ line drawing; all native objects are released before return.
struct CharmsGdiPlus {
    typedef int (WINAPI *CreateGraphics)(HDC, void**);
    typedef int (WINAPI *DeleteObjectFn)(void*);
    typedef int (WINAPI *CreatePenFn)(DWORD, float, int, void**);
    typedef int (WINAPI *DrawLineFn)(void*, void*, int, int, int, int);
    typedef int (WINAPI *DrawEllipseFn)(void*, void*, int, int, int, int);
    typedef int (WINAPI *SetModeFn)(void*, int);
    void* graphics = nullptr;
    void* pen = nullptr;
    DeleteObjectFn deleteGraphics = nullptr, deletePen = nullptr;
    DrawLineFn line = nullptr;
    DrawEllipseFn ellipse = nullptr;
    CharmsGdiPlus(HDC dc, DWORD color, float width) {
        if (!g_hGdiPlus || !g_gdiplusToken) return;
        auto create = (CreateGraphics)GetProcAddress(g_hGdiPlus, "GdipCreateFromHDC");
        auto makePen = (CreatePenFn)GetProcAddress(g_hGdiPlus, "GdipCreatePen1");
        deleteGraphics = (DeleteObjectFn)GetProcAddress(g_hGdiPlus, "GdipDeleteGraphics");
        deletePen = (DeleteObjectFn)GetProcAddress(g_hGdiPlus, "GdipDeletePen");
        line = (DrawLineFn)GetProcAddress(g_hGdiPlus, "GdipDrawLineI");
        ellipse = (DrawEllipseFn)GetProcAddress(g_hGdiPlus, "GdipDrawEllipseI");
        auto smooth = (SetModeFn)GetProcAddress(g_hGdiPlus, "GdipSetSmoothingMode");
        if (!create || !makePen || !deleteGraphics || !deletePen || !line || !ellipse || !smooth) return;
        if (create(dc, &graphics) != 0 || !graphics) return;
        if (makePen(color, width, 2, &pen) != 0 || !pen) return;
        smooth(graphics, 4);
    }
    ~CharmsGdiPlus() {
        if (pen && deletePen) deletePen(pen);
        if (graphics && deleteGraphics) deleteGraphics(graphics);
    }
    CharmsGdiPlus(const CharmsGdiPlus&) = delete;
    CharmsGdiPlus& operator=(const CharmsGdiPlus&) = delete;
    bool ready() const { return graphics && pen && line && ellipse; }
};


// Wine can rasterize small GDI+ strokes without the requested smoothing.
// Generate a cached coverage mask and composite premultiplied pixels instead.
static bool CharmsIsWine() {
    static const bool wine = GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "wine_get_version") != NULL;
    return wine;
}
static double CharmsSegmentDistance(double x, double y, double ax, double ay, double bx, double by) {
    double dx = bx - ax, dy = by - ay, length = dx * dx + dy * dy;
    double t = length ? ((x - ax) * dx + (y - ay) * dy) / length : 0;
    t = std::max(0.0, std::min(1.0, t));
    double px = x - ax - t * dx, py = y - ay - t * dy;
    return sqrt(px * px + py * py);
}
static bool CharmsDrawWineGlyph(HDC target, int left, int top, int width, int height, bool back) {
    if (!target || width < 2 || height < 2 || width > 512 || height > 512) return false;
    struct Mask { int w = 0, h = 0; std::vector<BYTE> pixels; };
    // Painting runs on the flyout UI thread.
    static Mask masks[2];
    Mask& mask = masks[back ? 1 : 0];
    if (mask.w != width || mask.h != height) {
        std::vector<BYTE> pixels((size_t)width * height);
        constexpr int grid = 4;
        for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) {
            int covered = 0;
            for (int sy = 0; sy < grid; ++sy) for (int sx = 0; sx < grid; ++sx) {
                double u = (x + (sx + 0.5) / grid) / width;
                double v = (y + (sy + 0.5) / grid) / height;
                bool hit;
                if (back) {
                    double dx = u - .5, dy = v - .5;
                    double circle = sqrt(dx * dx + dy * dy);
                    hit = fabs(circle - .455) < .028 ||
                          CharmsSegmentDistance(u,v,.30,.50,.70,.50) < .027 ||
                          CharmsSegmentDistance(u,v,.30,.50,.47,.33) < .027 ||
                          CharmsSegmentDistance(u,v,.30,.50,.47,.67) < .027;
                } else {
                    // Two smooth arcs and a filled pupil, rather than a tiny hexagon.
                    double ex = (u - .5) / .42, ey = (v - .5) / .31;
                    double limit = 1.0 - ex * ex;
                    double arc = fabs(fabs(ey) - limit);
                    hit = (fabs(ex) <= 1.0 && limit >= 0 && arc < .14) ||
                          ((u-.5)*(u-.5) + (v-.5)*(v-.5) < .075*.075);
                }
                if (hit) ++covered;
            }
            pixels[(size_t)y * width + x] = (BYTE)((covered * 255 + 8) / 16);
        }
        mask.pixels.swap(pixels); mask.w = width; mask.h = height;
    }
    BITMAPINFO info = {}; info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width; info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1; info.bmiHeader.biBitCount = 32; info.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    struct TempBitmap {
        HDC dc = NULL; HBITMAP bitmap = NULL; HGDIOBJ old = NULL;
        ~TempBitmap() {
            if (dc && old && old != HGDI_ERROR) SelectObject(dc, old);
            if (bitmap) DeleteObject(bitmap);
            if (dc) DeleteDC(dc);
        }
    } temp;
    temp.dc = CreateCompatibleDC(target);
    temp.bitmap = CreateDIBSection(target, &info, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!temp.dc || !temp.bitmap || !bits) return false;
    temp.old = SelectObject(temp.dc, temp.bitmap);
    if (!temp.old || temp.old == HGDI_ERROR) return false;
    DWORD* dst = (DWORD*)bits;
    for (size_t i = 0; i < mask.pixels.size(); ++i) {
        DWORD a = mask.pixels[i], color = back ? a : (a * 32 + 127) / 255;
        dst[i] = (a << 24) | (color << 16) | (color << 8) | color;
    }
    BLENDFUNCTION blend = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    return AlphaBlend(target, left, top, width, height, temp.dc, 0, 0, width, height, blend) != FALSE;
}

static BOOL CharmsDrawBackArrow(HDC hdc, int x, int y, int size) {
    if (CharmsIsWine() && CharmsDrawWineGlyph(hdc, x, y, size, size, true)) return TRUE;
    const int mid = y + size / 2, left = x + size * 3 / 10;
    const int right = x + size * 7 / 10, tip = size * 17 / 100;
    { CharmsGdiPlus gp(hdc, 0xffffffff, (float)std::max(1, ScaleDpi(2)));
    if (gp.ready()) {
        int inset = std::max(1, ScaleDpi(1));
        gp.ellipse(gp.graphics, gp.pen, x + inset, y + inset, size - 2 * inset, size - 2 * inset);
        gp.line(gp.graphics, gp.pen, left, mid, right, mid);
        gp.line(gp.graphics, gp.pen, left, mid, left + tip, mid - tip);
        gp.line(gp.graphics, gp.pen, left, mid, left + tip, mid + tip);
        return TRUE;
    } }
    HPEN pen = CreatePen(PS_SOLID, std::max(1, ScaleDpi(2)), RGB(255,255,255));
    if (!pen) return FALSE;
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
    Ellipse(hdc, x, y, x + size, y + size);
    POINT arrow[] = {{left + tip, mid - tip}, {left, mid}, {left + tip, mid + tip}};
    Polyline(hdc, arrow, ARRAYSIZE(arrow));
    MoveToEx(hdc, left, mid, NULL); LineTo(hdc, right, mid);
    SelectObject(hdc, oldBrush); SelectObject(hdc, oldPen); DeleteObject(pen);
    return TRUE;
}

// A configured machine or user policy disables reveal. Unexpected registry
// errors fail closed; a missing policy means that reveal is allowed.
static bool CharmsRevealAllowed() {
    const wchar_t* path = L"Software\\Policies\\Microsoft\\Windows\\CredUI";
    HKEY roots[] = { HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER };
    for (HKEY root : roots) {
        DWORD value = 0, size = sizeof(value), type = 0;
        LSTATUS rc = RegGetValueW(root, path, L"DisablePasswordReveal", RRF_RT_REG_DWORD,
                                 &type, &value, &size);
        if (rc == ERROR_SUCCESS && value) return false;
        if (rc != ERROR_SUCCESS && rc != ERROR_FILE_NOT_FOUND && rc != ERROR_PATH_NOT_FOUND)
            return false;
    }
    return true;
}
static void CharmsSetPasswordReveal(bool show) {
    if (!g_hWndCharmsPwEdit || !IsWindow(g_hWndCharmsPwEdit)) {
        g_passwordRevealed = false; return;
    }
    if (show && (!g_CharmsPwPage || !CharmsRevealAllowed() ||
                 GetWindowTextLengthW(g_hWndCharmsPwEdit) == 0)) show = false;
    if (g_passwordRevealed == show) return;
    if (show) {
        LRESULT mask = SendMessageW(g_hWndCharmsPwEdit, EM_GETPASSWORDCHAR, 0, 0);
        if (mask) g_passwordMask = (WCHAR)mask;
    }
    SendMessageW(g_hWndCharmsPwEdit, EM_SETPASSWORDCHAR, show ? 0 : g_passwordMask, 0);
    g_passwordRevealed = show;
    InvalidateRect(g_hWndCharmsPwEdit, NULL, TRUE);
    if (g_hWndCharmsReveal) InvalidateRect(g_hWndCharmsReveal, NULL, TRUE);
}
static LRESULT CALLBACK CharmsRevealSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                             UINT_PTR id, DWORD_PTR) {
    switch (msg) {
    case WM_LBUTTONDOWN:
        SetFocus(hwnd); SetCapture(hwnd); CharmsSetPasswordReveal(true); return 0;
    case WM_LBUTTONUP:
        CharmsSetPasswordReveal(false);
        if (GetCapture() == hwnd) ReleaseCapture();
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_SPACE || wp == VK_RETURN) { CharmsSetPasswordReveal(true); return 0; }
        break;
    case WM_KEYUP:
        if (wp == VK_SPACE || wp == VK_RETURN) { CharmsSetPasswordReveal(false); return 0; }
        break;
    case WM_CAPTURECHANGED: case WM_CANCELMODE: case WM_KILLFOCUS: case WM_ENABLE:
        CharmsSetPasswordReveal(false); break;
    case WM_NCDESTROY:
        CharmsSetPasswordReveal(false); RemoveWindowSubclass(hwnd, CharmsRevealSubclass, id); break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}
static void CharmsDrawEye(HDC hdc, const RECT& r) {
    int glyphW = std::min((int)(r.right-r.left), ScaleDpi(24));
    int glyphH = std::min((int)(r.bottom-r.top), ScaleDpi(18));
    if (CharmsIsWine() && CharmsDrawWineGlyph(hdc, (r.left+r.right-glyphW)/2,
            (r.top+r.bottom-glyphH)/2, glyphW, glyphH, false)) return;
    int cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2;
    int w = ScaleDpi(8), h = ScaleDpi(4), pupil = std::max(1, ScaleDpi(2));
    { CharmsGdiPlus gp(hdc, 0xff202020, (float)std::max(1, ScaleDpi(1)));
    if (gp.ready()) {
        gp.line(gp.graphics, gp.pen, cx-w, cy, cx-w/2, cy-h);
        gp.line(gp.graphics, gp.pen, cx-w/2, cy-h, cx+w/2, cy-h);
        gp.line(gp.graphics, gp.pen, cx+w/2, cy-h, cx+w, cy);
        gp.line(gp.graphics, gp.pen, cx+w, cy, cx+w/2, cy+h);
        gp.line(gp.graphics, gp.pen, cx+w/2, cy+h, cx-w/2, cy+h);
        gp.line(gp.graphics, gp.pen, cx-w/2, cy+h, cx-w, cy);
        gp.ellipse(gp.graphics, gp.pen, cx-pupil, cy-pupil, 2*pupil, 2*pupil);
        return;
    } }
    {
        HPEN pen = CreatePen(PS_SOLID, std::max(1, ScaleDpi(1)), RGB(32,32,32));
        if (!pen) return;
        HGDIOBJ old = SelectObject(hdc, pen), brush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
        POINT p[] = {{cx-w,cy},{cx-w/2,cy-h},{cx+w/2,cy-h},{cx+w,cy},
                     {cx+w/2,cy+h},{cx-w/2,cy+h},{cx-w,cy}};
        Polyline(hdc,p,ARRAYSIZE(p)); Ellipse(hdc,cx-pupil,cy-pupil,cx+pupil,cy+pupil);
        SelectObject(hdc,brush); SelectObject(hdc,old); DeleteObject(pen);
    }
}

static void CharmsLeavePasswordPage(HWND hwnd) {
    CharmsSetPasswordReveal(false);
    g_CharmsPwPage = FALSE; g_CharmsPwPageRow = -1;
    if (g_hWndCharmsPwEdit) {
        SetWindowTextW(g_hWndCharmsPwEdit, L"");
        ShowWindow(g_hWndCharmsPwEdit, SW_HIDE);
    }
    if (g_hWndCharmsReveal) ShowWindow(g_hWndCharmsReveal, SW_HIDE);
    if (hwnd && IsWindow(hwnd)) { SetFocus(hwnd); InvalidateRect(hwnd, NULL, TRUE); }
}

// Avoid sending redundant layout, visibility and text messages during paint.
static BOOL CharmsMoveWindow(HWND child, int x, int y, int w, int h, BOOL redraw) {
    RECT rc = {}; HWND parent = GetParent(child);
    if (parent && GetWindowRect(child, &rc)) {
        MapWindowPoints(HWND_DESKTOP, parent, (POINT*)&rc, 2);
        if (rc.left == x && rc.top == y && rc.right - rc.left == w && rc.bottom - rc.top == h)
            return TRUE;
    }
    return MoveWindow(child, x, y, w, h, redraw);
}
static BOOL CharmsShowWindow(HWND child, int command) {
    bool visible = (GetWindowLongPtrW(child, GWL_STYLE) & WS_VISIBLE) != 0;
    if (visible == (command != SW_HIDE)) return TRUE;
    ShowWindow(child, command); return TRUE;
}
static BOOL CharmsSetWindowText(HWND child, const WCHAR* value) {
    WCHAR current[256] = {};
    GetWindowTextW(child, current, ARRAYSIZE(current));
    return wcscmp(current, value) == 0 ? TRUE : SetWindowTextW(child, value);
}

static void DrawCharmsStyleFlyout(HWND hwnd, HDC hdc, int panelW, int panelH) {
    // Refresh accessible child-window names on the UI thread when the
    // language changes, including for an already-created password page.
    if (g_hWndCharmsReveal) CharmsSetWindowText(g_hWndCharmsReveal, LOC(STR_REVEAL_PASSWORD_NAME));
    if (g_hWndCharmsCancelBtn) CharmsSetWindowText(g_hWndCharmsCancelBtn, LOC(STR_PWD_CANCEL));
    RECT rcAll = { 0, 0, panelW, panelH };
    HBRUSH hBrKey = CreateSolidBrush(g_CharmsColorKey);
    FillRect(hdc, &rcAll, hBrKey);
    DeleteObject(hBrKey);
    int px = g_CharmsPaneOffsetX;
    if (px < 0) px = 0;
    if (px < panelW && g_CharmsLayerMode != 2) {
        RECT rcBlue = { px, 0, panelW, panelH };
        HBRUSH hBrBg = CreateSolidBrush(CharmsPaneBg());
        FillRect(hdc, &rcBlue, hBrBg);
        DeleteObject(hBrBg);
    }

    // HWND stays docked; the left of the client is color-keyed (click-through)
    // so the blue edge can slide without SetWindowRgn (which hitchs DWM).
    const int ox = g_CharmsContentOffsetX + g_CharmsPaneOffsetX;
    const int oxTitle = g_CharmsTitleOffsetX + g_CharmsPaneOffsetX;

    IntersectClipRect(hdc, px, 0, panelW, panelH);

    SetBkMode(hdc, TRANSPARENT);
    // Use identical glyph rasterization and colors during and after motion.
    const COLORREF colText = RGB(255,255,255);
    const COLORREF colConn = CHARMS_CONNECTED_COLOR;
    g_CharmsFadeTextColor = colText;
    SetTextColor(hdc, colText);
    HFONT hFontTitle = g_hFontCharmsTitle ? g_hFontCharmsTitle : g_hFontBold;
    HFONT hFontSection = g_hFontCharmsSection ? g_hFontCharmsSection : g_hFontBold;
    HFONT hFontBody = g_hFontCharmsNormal ? g_hFontCharmsNormal : g_hFontNormal;
    HFONT hFontBodyBold = g_hFontCharmsBold ? g_hFontCharmsBold : g_hFontBold;
    HFONT hFontLink = g_hFontCharmsLink ? g_hFontCharmsLink : g_hFontNormal;
    HFONT hFontLight = g_hFontCharmsLight ? g_hFontCharmsLight : hFontBody;
    HFONT hFontConn = g_hFontCharmsConnected ? g_hFontCharmsConnected : hFontLight;
    HFONT hFontConnWifi = g_hFontCharmsConnectedWifi ? g_hFontCharmsConnectedWifi : hFontConn;
    int margin = ScaleDpi(CHARMS_MARGIN_X);
    int curY = ScaleDpi(CHARMS_TOP_Y);
    // Extra left indent for the texts ("Text indent" setting). Only the text
    // column moves: the right-anchored toggles, buttons and signal icons are
    // computed from panelW - margin and intentionally stay in place.
    // The "Networks" title has its own, separate indent ("Title indent").
    int indentX = ScaleDpi(g_Settings.charmsTextIndent);
    int titleIndentX = ScaleDpi(g_Settings.charmsTitleIndent);
    int cx = margin + ox + indentX;
    int cxTitle = ScaleDpi(CHARMS_TITLE_MARGIN_X) + oxTitle + titleIndentX;

    // Windows 8 shows a circled back arrow left of "Networks" while the
    // key-entry page is open; clicking it collapses the expanded row.
    NetworkStateSnapshot paintState;
    CaptureNetworkState(&paintState);
    BOOL showBackArrow = g_CharmsPwPage;

    const auto& charmsText = CurrentCharmsStrings();
    SIZE titleSz;
    SelectObject(hdc, hFontTitle);
    GetTextExtentPoint32W(hdc, charmsText.networks, lstrlenW(charmsText.networks), &titleSz);
    int arrowSz = ScaleDpi(CHARMS_BACKARROW_SIZE);
    int arrowY  = curY + (titleSz.cy - arrowSz) / 2;
    int titleX  = cxTitle;
    SetRectEmpty(&g_rcCharmsBackArrow);
    if (showBackArrow) {
        double backHover = CharmsUiValue(g_uiBackHover, g_CharmsHoverBackArrow ? 1.0 : 0.0, hwnd);
        if (backHover > 0.001) {
            // Round highlight, same shape as the circled arrow itself.
            HRGN hRgn = CreateEllipticRgn(cxTitle - ScaleDpi(3), arrowY - ScaleDpi(3),
                                          cxTitle + arrowSz + ScaleDpi(3),
                                          arrowY + arrowSz + ScaleDpi(3));
            HBRUSH hBrH = CreateSolidBrush(CharmsBlendWhite(CharmsPaneBg(), (int)(14 * backHover + 0.5)));
            FillRgn(hdc, hRgn, hBrH);
            DeleteObject(hBrH);
            DeleteObject(hRgn);
        }
        if (CharmsDrawBackArrow(hdc, cxTitle, arrowY, arrowSz)) {
            titleX = cxTitle + arrowSz + ScaleDpi(CHARMS_BACKARROW_GAP);
            SetRect(&g_rcCharmsBackArrow, cxTitle - ScaleDpi(4), arrowY - ScaleDpi(4),
                    cxTitle + arrowSz + ScaleDpi(4), arrowY + arrowSz + ScaleDpi(4));
        }
    }
    if (g_CharmsLayerMode != 1) {
        TextOutW(hdc, titleX, curY, charmsText.networks, lstrlenW(charmsText.networks));
    }
    curY += ScaleDpi(CHARMS_GAP_TITLE_LINK);
    if (g_CharmsLayerMode == 2) { SelectClipRgn(hdc, NULL); return; }

    // Windows 8 key-entry page: while a password is being typed the whole
    // list is replaced by this page. It appears and disappears instantly -
    // the only animation anywhere is the pane enter (title + back arrow).
    if (g_CharmsPwPage && g_CharmsPwPageRow >= 0 &&
        g_CharmsPwPageRow < paintState.networkCount) {
        const auto& pgNw = paintState.networks[g_CharmsPwPageRow];
        WCHAR pgName[64] = {0};
        FormatDisplaySSID(pgNw, g_CharmsPwPageRow, pgName, ARRAYSIZE(pgName));
        SelectObject(hdc, hFontBodyBold);
        SetTextColor(hdc, colText);
        RECT name = { cxTitle, curY, panelW - margin - ScaleDpi(32) + ox,
                      curY + ScaleDpi(24) };
        DrawTextW(hdc, pgName, -1, &name, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        DrawCharmsSignalIcon(hdc,
            panelW - margin - ScaleDpi(5 * CHARMS_SIGNAL_BAR_W + 4 * CHARMS_SIGNAL_BAR_GAP + CHARMS_RIGHT_SHIFT_SIGNAL) + ox,
            curY, pgNw.signalQuality);
        curY += ScaleDpi(CHARMS_PWPAGE_GAP_NAME_LABEL);

        SelectObject(hdc, g_hFontCharmsPwLabel ? g_hFontCharmsPwLabel : hFontBody);
        SetTextColor(hdc, colText);
        const wchar_t* pwLabel = LOC(STR_PWD_INSTRUCTIONS);
        TextOutW(hdc, cxTitle, curY, pwLabel, lstrlenW(pwLabel));
        curY += ScaleDpi(CHARMS_PW_LABEL_GAP);

        int editH = ScaleDpi(CHARMS_PW_EDIT_H);
        int editX = cxTitle;
        // Right edge stops at the pane margin, like a normal Win8 box.
        int editW = (CHARMS_PW_EDIT_W > 0) ? ScaleDpi(CHARMS_PW_EDIT_W)
                                           : (panelW - margin + ox - editX);
        int editY = curY;
        RECT field = { editX, editY, editX + editW, editY + editH };
        FillRect(hdc, &field, (HBRUSH)GetStockObject(WHITE_BRUSH));
        bool allowReveal = CharmsRevealAllowed();
        int revealW = allowReveal ? std::min(editH, ScaleDpi(30)) : 0;
        if (!allowReveal) CharmsSetPasswordReveal(false);
        if (g_hWndCharmsPwEdit) {
            int lineH = ScaleDpi(16);
            { DcGuard dc(g_hWndCharmsPwEdit);
              if ((HDC)dc) {
                  HFONT font = (HFONT)SendMessageW(g_hWndCharmsPwEdit, WM_GETFONT, 0, 0);
                  HGDIOBJ old = font ? SelectObject(dc, font) : NULL;
                  TEXTMETRICW tm = {};
                  if (GetTextMetricsW(dc, &tm)) lineH = tm.tmHeight;
                  if (old) SelectObject(dc, old);
              }
            }
            int actualH = std::min(editH, lineH + ScaleDpi(2));
            int pad = std::max(0, (editH - actualH) / 2);
            int inset = ScaleDpi(6);
            CharmsMoveWindow(g_hWndCharmsPwEdit, editX + inset, editY + pad,
                             std::max(1, editW - revealW - inset * 2), actualH, TRUE);
            SendMessageW(g_hWndCharmsPwEdit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, 0);
            CharmsShowWindow(g_hWndCharmsPwEdit, SW_SHOW);
            EnableWindow(g_hWndCharmsPwEdit, TRUE);
        }
        if (g_hWndCharmsReveal) {
            CharmsMoveWindow(g_hWndCharmsReveal, editX + editW - revealW, editY,
                             revealW, editH, TRUE);
            CharmsShowWindow(g_hWndCharmsReveal, allowReveal ? SW_SHOW : SW_HIDE);
        }
        curY = editY + editH + ScaleDpi(CHARMS_PWPAGE_GAP_EDIT_BTN);

        // Next + Cancel, right-aligned as a pair (Windows 8 key page).
        int btnW = ScaleDpi(CHARMS_EXP_BTN_W), btnH = ScaleDpi(CHARMS_EXP_BTN_H);
        int cancelX = panelW - margin - btnW + ox;
        if (g_hWndCharmsCancelBtn) {
            CharmsMoveWindow(g_hWndCharmsCancelBtn, cancelX, curY, btnW, btnH, TRUE);
            CharmsShowWindow(g_hWndCharmsCancelBtn, SW_SHOW);
        }
        if (g_hWndCharmsConnectBtn) {
            CharmsSetWindowText(g_hWndCharmsConnectBtn, charmsText.next);
            CharmsMoveWindow(g_hWndCharmsConnectBtn, cancelX - btnW - ScaleDpi(8),
                       curY, btnW, btnH, TRUE);
            CharmsShowWindow(g_hWndCharmsConnectBtn, SW_SHOW);
        }
        g_CharmsRowCount = 0;
        SetRectEmpty(&g_rcCharmsAutoConnect);
        SetRectEmpty(&g_rcCharmsWifiToggle);
        SetRectEmpty(&g_rcCharmsAirplaneToggle);
        SetRectEmpty(&g_rcCharmsLink);
        SelectClipRgn(hdc, NULL);
        return;
    }

    CharmsSetPasswordReveal(false);
    if (g_hWndCharmsReveal) CharmsShowWindow(g_hWndCharmsReveal, SW_HIDE);

    // Link: the hover state is a full-width lighter band (like every other
    // hit target in the pane), not an underline. The rect is measured from
    // the actual text extent so the click area matches what's drawn.
    SelectObject(hdc, hFontLink);
    const wchar_t* linkText = charmsText.connectionSettings;
    SIZE linkSz; GetTextExtentPoint32W(hdc, linkText, lstrlenW(linkText), &linkSz);
    int linkPadY = ScaleDpi(14);
    double linkHover = CharmsUiValue(g_uiLinkHover, g_IsHoveringLink ? 1.0 : 0.0, hwnd);
    if (linkHover > 0.001) {
        RECT rcLinkHi = { ox, curY - linkPadY, panelW + ox, curY + linkSz.cy + linkPadY };
        HBRUSH hBrLinkHi = CreateSolidBrush(CharmsBlendWhite(CharmsPaneBg(), (int)(16 * linkHover + 0.5)));
        FillRect(hdc, &rcLinkHi, hBrLinkHi);
        DeleteObject(hBrLinkHi);
    }
    RECT linkRect = { cx, curY, panelW - margin + ox, curY + linkSz.cy + ScaleDpi(2) };
    DrawTextW(hdc, linkText, -1, &linkRect, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SetRect(&g_rcCharmsLink, ox, curY - linkPadY, panelW + ox, curY + linkSz.cy + linkPadY);
    curY += ScaleDpi(CHARMS_GAP_LINK_SECTION);

    // Section visibility mirrors the original Windows 8 Charms "Networks"
    // pane: the Airplane mode + Wi-Fi sections exist only while a wireless
    // adapter is present; the Connections section (showing "Ethernet") exists
    // only while Ethernet is connected. With both present everything shows,
    // exactly as before. Hit rects of hidden sections are emptied so stale
    // rectangles can never receive clicks/hovers.
    BOOL showWifiSections = paintState.hasWifiAdapter;
    BOOL showConnections  = paintState.ethernetConnected;
    BOOL style81 = !g_Settings.styleWin8;

    // Airplane mode section
    if (showWifiSections) {
        SelectObject(hdc, hFontSection);
        TextOutW(hdc, cx, curY, charmsText.airplane, lstrlenW(charmsText.airplane));
        curY += ScaleDpi(CHARMS_GAP_SECTION_ROWS);
        SelectObject(hdc, hFontLight);
        LONG airState = InterlockedCompareExchange(&g_airplaneState, 0, 0);
        BOOL pending = InterlockedCompareExchange(&g_airplaneBusy, 0, 0) != 0;
        const WCHAR* airplaneState = airState < 0 ? L"—" : (airState ? charmsText.on : charmsText.off);
        TextOutW(hdc, cx, curY + ScaleDpi(3), airplaneState, lstrlenW(airplaneState));
        if (airState >= 0) {
            int tx = panelW - margin - ScaleDpi(CHARMS_TOGGLE_W + CHARMS_RIGHT_SHIFT_TOGGLE) + ox, ty = curY;
            DrawCharmsToggle(hdc, tx, ty, airState != 0, g_CharmsHoverAirplaneToggle, g_uiToggleAir, g_uiToggleAirHover);
            if (!pending) SetRect(&g_rcCharmsAirplaneToggle, tx, ty,
                    tx + ScaleDpi(CHARMS_TOGGLE_W), ty + ScaleDpi(CHARMS_TOGGLE_H));
            else SetRectEmpty(&g_rcCharmsAirplaneToggle);
        } else SetRectEmpty(&g_rcCharmsAirplaneToggle);
        curY += ScaleDpi(CHARMS_GAP_ROW_SECTION);
    } else {
        SetRectEmpty(&g_rcCharmsAirplaneToggle);
    }

    // Connections section (Ethernet only, like Windows 8)
    if (showConnections) {
        SelectObject(hdc, hFontSection);
        TextOutW(hdc, cx, curY, charmsText.connections, lstrlenW(charmsText.connections));
        curY += ScaleDpi(CHARMS_GAP_SECTION_ROWS);

        WCHAR displayName[64] = {0};
        StringCchCopyW(displayName, ARRAYSIZE(displayName), paintState.ethernetNetworkName);
        if (displayName[0] == L'\0')
            StringCchCopyW(displayName, ARRAYSIZE(displayName), L"Ethernet");
        int iconX = style81 ? cx : panelW - margin + ox - ScaleDpi(20);
        int iconY = curY + ScaleDpi(2);
        if (style81) {
            // Vector reconstruction of the Windows 8.1-style wired network
            // symbol: monitor/stand with a cable and small plug on the left.
            // Not an extracted Microsoft glyph. Filled, DPI-scaled strokes
            // avoid private-use font fallback differences on Wine.
            HBRUSH ink = CreateSolidBrush(colText);
            if (ink) {
                auto bar = [&](int l, int t, int r, int b) {
                    RECT rc = {iconX + ScaleDpi(l), iconY + ScaleDpi(t),
                               iconX + ScaleDpi(r), iconY + ScaleDpi(b)};
                    if (rc.right <= rc.left) rc.right = rc.left + 1;
                    if (rc.bottom <= rc.top) rc.bottom = rc.top + 1;
                    FillRect(hdc, &rc, ink);
                };
                // Plug, wire, outlined display and its pedestal.
                bar(0, 0, 5, 1); bar(0, 0, 1, 7); bar(4, 0, 5, 7);
                bar(0, 6, 5, 7); bar(2, 2, 3, 5); bar(2, 7, 3, 20);
                bar(7, 0, 26, 1); bar(7, 0, 8, 14); bar(25, 0, 26, 14);
                bar(7, 13, 26, 14); bar(16, 14, 17, 19); bar(11, 19, 22, 20);
                DeleteObject(ink);
            }
        } else {
            HPEN pen = CreatePen(PS_SOLID, std::max(1, ScaleDpi(1)), colText);
            if (pen) {
                HGDIOBJ oldPen = SelectObject(hdc, pen);
                HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));
                Rectangle(hdc, iconX, iconY, iconX + ScaleDpi(18), iconY + ScaleDpi(12));
                MoveToEx(hdc, iconX + ScaleDpi(9), iconY + ScaleDpi(12), NULL);
                LineTo(hdc, iconX + ScaleDpi(9), iconY + ScaleDpi(16));
                MoveToEx(hdc, iconX + ScaleDpi(5), iconY + ScaleDpi(16), NULL);
                LineTo(hdc, iconX + ScaleDpi(14), iconY + ScaleDpi(16));
                SelectObject(hdc, oldBrush); SelectObject(hdc, oldPen); DeleteObject(pen);
            }
        }
        SelectObject(hdc, hFontConn);
        SIZE status = {};
        const WCHAR* connected = LOC(STR_CONNECTED_TEXT);
        GetTextExtentPoint32W(hdc, connected, lstrlenW(connected), &status);
        int ethNameX = style81 ? cx + ScaleDpi(36) : cx;
        int statusX = style81 ? ethNameX : iconX - ScaleDpi(10) - status.cx;
        SetTextColor(hdc, style81 ? CharmsBlendWhite(CharmsPaneBg(), 65) : colConn);
        TextOutW(hdc, statusX, curY + (style81 ? ScaleDpi(19) : 0), connected, lstrlenW(connected));
        SelectObject(hdc, hFontBody);
        SetTextColor(hdc, colText);
        RECT rcName = {ethNameX, curY, style81 ? panelW - margin + ox : std::max(cx, statusX - ScaleDpi(10)), curY + ScaleDpi(24)};
        DrawTextW(hdc, displayName, -1, &rcName, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        curY += ScaleDpi(style81 ? 62 : CHARMS_ROW_CONNECTED_H);
    }

    // Wi-Fi section
    if (showWifiSections) {
        SelectObject(hdc, hFontSection);
        TextOutW(hdc, cx, curY, L"Wi-Fi", 5);
        curY += ScaleDpi(CHARMS_GAP_SECTION_ROWS);
        SetRectEmpty(&g_rcCharmsWifiToggle);
        if (style81) {
            LONG state = InterlockedCompareExchange(&g_wifiRadioState, 0, 0);
            BOOL pending = InterlockedCompareExchange(&g_wifiRadioBusy, 0, 0) != 0;
            SelectObject(hdc, hFontLight);
            const WCHAR* label = state < 0 ? L"—" : (state ? charmsText.on : charmsText.off);
            TextOutW(hdc, cx, curY + ScaleDpi(3), label, lstrlenW(label));
            if (state >= 0) {
                int tx = panelW - margin - ScaleDpi(CHARMS_TOGGLE_W + CHARMS_RIGHT_SHIFT_TOGGLE) + ox;
                DrawCharmsToggle(hdc, tx, curY, state != 0, g_CharmsHoverWifiToggle, g_uiToggleWifi, g_uiToggleWifiHover);
                if (!pending) SetRect(&g_rcCharmsWifiToggle, tx, curY,
                    tx + ScaleDpi(CHARMS_TOGGLE_W), curY + ScaleDpi(CHARMS_TOGGLE_H));
            }
            curY += ScaleDpi(CHARMS_GAP_TOGGLE_LIST);
        }
    } else {
        SetRectEmpty(&g_rcCharmsWifiToggle);
    }

    // Network list. This is the ONLY place row rects/count are (re)computed,
    // so hit-testing in WM_LBUTTONDOWN/WM_MOUSEMOVE always matches what was
    // last drawn - no separate "layout" copy to drift out of sync.
    int rowCount = 0;
    BOOL placedInlineControls = FALSE;
    g_CharmsExpandedConnected = FALSE;
    SetRectEmpty(&g_rcCharmsAutoConnect);
    int rowHeight = ScaleDpi(style81 ? 64 : CHARMS_ROW_NETWORK_H);
    int visibleRows = rowHeight > 0 ? (panelH - curY) / rowHeight : 1;
    if (visibleRows < 1) visibleRows = 1;
    g_CharmsScrollMax = paintState.networkCount > visibleRows ? paintState.networkCount - visibleRows : 0;
    if (g_CharmsScrollFirst > g_CharmsScrollMax) g_CharmsScrollFirst = g_CharmsScrollMax;
    if (g_CharmsScrollFirst < 0) g_CharmsScrollFirst = 0;
    for (int i = g_CharmsScrollFirst; showWifiSections && (!style81 || InterlockedCompareExchange(&g_wifiRadioState, 0, 0) != 0) && i < paintState.networkCount; i++) {
        if (curY + rowHeight > panelH) break;  // don't draw past the panel
        WCHAR displayName[64] = {0};
        FormatDisplaySSID(paintState.networks[i], i, displayName, ARRAYSIZE(displayName));

        BOOL isExpanded  = (i == g_CharmsExpandedRow);
        BOOL isConnected = (paintState.networks[i].connState == CONN_STATE_CONNECTED);
        BOOL needsPassword = (paintState.networks[i].isSecured &&
                              !paintState.networks[i].hasProfile && !isConnected);

        int rowTop = curY - ScaleDpi(CHARMS_ROW_HOVER_TOP);
        // The band spans the FULL row pitch so consecutive rows' highlight
        // bands touch each other with no dark seam, like Windows 8.
        int blockH = rowHeight;
        if (isExpanded) {
            // Height of the whole expanded block, so the highlight band can
            // be painted in one piece behind it (Windows 8 highlights the
            // row AND its expanded content as a single selection). The band
            // must reach past the buttons, hence the full row pitch plus the
            // expanded content plus the button row.
            blockH = ScaleDpi(CHARMS_ROW_HOVER_TOP) + rowHeight;
            if (!paintState.networks[i].hasProfile && !isConnected)
                blockH += ScaleDpi(CHARMS_EXP_ROW_H);

            blockH += ScaleDpi(CHARMS_EXP_BTN_H) + ScaleDpi(CHARMS_ROW_HOVER_BOTTOM); // buttons + pad
        }

        // Hover and selection use the same translucent-white blend as the
        // buttons, so every hit target in the pane reads as one family
        // instead of the old hardcoded blue.
        double rowHover = CharmsUiValue(g_uiRowHover[i], i == g_CharmsHoveredRow ? 1.0 : 0.0, hwnd);
        if (isExpanded || rowHover > 0.001) {
            RECT rcHi = { ox, rowTop, panelW + ox, rowTop + blockH };
            HBRUSH hBrHi = CreateSolidBrush(
                CharmsBlendWhite(CharmsPaneBg(), isExpanded ? 14 : (int)(10 * rowHover + 0.5)));
            FillRect(hdc, &rcHi, hBrHi);
            DeleteObject(hBrHi);
        }

        // Windows 8.1 places the signal bars left and the status beneath the name.
        int barsX = style81 ? cx : panelW - margin - ScaleDpi(5 * CHARMS_SIGNAL_BAR_W + 4 * CHARMS_SIGNAL_BAR_GAP + CHARMS_RIGHT_SHIFT_SIGNAL) + ox;
        int nameX = style81 ? cx + ScaleDpi(36) : cx;
        int nameRight = style81 ? panelW - margin + ox : barsX - ScaleDpi(10);
        SelectObject(hdc, style81 ? hFontBody : (isConnected ? hFontLight : hFontBody));
        SetTextColor(hdc, colText);
        if (isConnected && !style81) {
            SelectObject(hdc, hFontConnWifi);
            SIZE statusSize = {};
            GetTextExtentPoint32W(hdc, LOC(STR_CONNECTED_TEXT), lstrlenW(LOC(STR_CONNECTED_TEXT)), &statusSize);
            nameRight -= statusSize.cx + ScaleDpi(10);
            SelectObject(hdc, hFontLight);
        }
        RECT nameRect = { nameX, curY, std::max(nameX, nameRight), curY + ScaleDpi(24) };
        DrawTextW(hdc, displayName, -1, &nameRect, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        if (style81) DrawCharmsSignal81(hdc, barsX, curY + ScaleDpi(3), paintState.networks[i].signalQuality);
        else DrawCharmsSignalIcon(hdc, barsX, curY, paintState.networks[i].signalQuality);
        if (isConnected) {
            const wchar_t* connText = LOC(STR_CONNECTED_TEXT);
            SelectObject(hdc, style81 ? hFontConn : hFontConnWifi);
            SIZE connSz = {};
            GetTextExtentPoint32W(hdc, connText, lstrlenW(connText), &connSz);
            SetTextColor(hdc, style81 ? CharmsBlendWhite(CharmsPaneBg(), 65) : colConn);
            TextOutW(hdc, style81 ? nameX : barsX - ScaleDpi(10) - connSz.cx + ScaleDpi(CHARMS_CONN_RIGHT_SHIFT),
                     curY + (style81 ? ScaleDpi(19) : 0), connText, lstrlenW(connText));
            SetTextColor(hdc, colText);
        }

        // Hit rect matches the drawn band exactly, so hovering anywhere
        // inside the visible frame keeps the highlight (full row pitch).
        if (rowCount >= (int)ARRAYSIZE(g_rcCharmsRows)) break;
        SetRect(&g_rcCharmsRows[rowCount], ox, rowTop, panelW + ox, rowTop + blockH);
        g_CharmsRowIndex[rowCount] = i;
        rowCount++;
        curY += rowHeight;

        if (isExpanded) {
            g_CharmsExpandedConnected = isConnected;

            if (g_hWndCharmsPwEdit && !g_CharmsPwPage) CharmsShowWindow(g_hWndCharmsPwEdit, SW_HIDE);
            // Auto-connect is applied when a new profile is created.
            if (!paintState.networks[i].hasProfile && !isConnected) {

                // "Connect automatically" - custom drawn rather than a child
                // control, so it can sit on the color-keyed layered pane
                // without a theme fighting the Metro look.
                int chkX = cx + ScaleDpi(6);
                int chkY = curY + ScaleDpi(2);
                DrawCharmsCheckbox(hdc, chkX, chkY, g_CharmsAutoConnect, g_CharmsHoverAutoConnect);
                HFONT hFontExp = g_hFontCharmsExpanded ? g_hFontCharmsExpanded : hFontBody;
                SelectObject(hdc, hFontExp);
                SetTextColor(hdc, colText);
                const wchar_t* chkText = LOC(STR_CHK_CONNECT_AUTO);
                SIZE chkSz;
                GetTextExtentPoint32W(hdc, chkText, lstrlenW(chkText), &chkSz);
                int labelX = chkX + ScaleDpi(CHARMS_EXP_CHECKBOX_SIZE + 8);
                int labelRight = std::max(labelX, panelW - margin + ox);
                RECT labelRect = { labelX, curY, labelRight, curY + ScaleDpi(24) };
                DrawTextW(hdc, chkText, -1, &labelRect, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
                SetRect(&g_rcCharmsAutoConnect, chkX, chkY,
                        std::min(labelRight, labelX + (int)chkSz.cx),
                        chkY + ScaleDpi(CHARMS_EXP_CHECKBOX_SIZE));
                curY += ScaleDpi(CHARMS_EXP_ROW_H);
            }

            // Buttons right-aligned at the pane margin, as in Windows 8, or
            // left-aligned under the name when the alignment setting says so.
            // Cancel is only offered while a key is being typed - for a
            // saved network the row itself toggles closed again.
            int btnW = ScaleDpi(CHARMS_EXP_BTN_W), btnH = ScaleDpi(CHARMS_EXP_BTN_H);
            int btnX = (g_Settings.charmsButtonsLeft ? cx : panelW - margin - btnW + ox)
                       - ScaleDpi(CHARMS_EXP_BTN_LEFT_SHIFT);
            if (g_hWndCharmsConnectBtn) {
                CharmsSetWindowText(g_hWndCharmsConnectBtn,
                               isConnected ? LOC(STR_BTN_DISCONNECT) : LOC(STR_BTN_CONNECT));
                CharmsMoveWindow(g_hWndCharmsConnectBtn, btnX, curY, btnW, btnH, TRUE);
                CharmsShowWindow(g_hWndCharmsConnectBtn, SW_SHOW);
            }
            if (g_hWndCharmsCancelBtn) {
                if (needsPassword) {
                    CharmsMoveWindow(g_hWndCharmsCancelBtn,
                               g_Settings.charmsButtonsLeft
                                   ? btnX + btnW + ScaleDpi(8)
                                   : btnX - btnW - ScaleDpi(8),
                               curY, btnW, btnH, TRUE);
                    CharmsShowWindow(g_hWndCharmsCancelBtn, SW_SHOW);
                } else {
                    CharmsShowWindow(g_hWndCharmsCancelBtn, SW_HIDE);
                }
            }
            curY += btnH + ScaleDpi(16);
            placedInlineControls = TRUE;
        }
    }
    g_CharmsRowCount = rowCount;

    if (!placedInlineControls) {
        if (g_hWndCharmsPwEdit)     CharmsShowWindow(g_hWndCharmsPwEdit, SW_HIDE);
        if (g_hWndCharmsConnectBtn) CharmsShowWindow(g_hWndCharmsConnectBtn, SW_HIDE);
        if (g_hWndCharmsCancelBtn)  CharmsShowWindow(g_hWndCharmsCancelBtn, SW_HIDE);
    }

    SelectClipRgn(hdc, NULL);
}

static void CharmsFreeSlideLayers(void) {
    if (g_hbmCharmsContentLayer) { DeleteObject(g_hbmCharmsContentLayer); g_hbmCharmsContentLayer = NULL; }
    if (g_hdcCharmsContentLayer) { DeleteDC(g_hdcCharmsContentLayer);     g_hdcCharmsContentLayer = NULL; }
    if (g_hbmCharmsTitleLayer)   { DeleteObject(g_hbmCharmsTitleLayer);   g_hbmCharmsTitleLayer   = NULL; }
    if (g_hdcCharmsTitleLayer)   { DeleteDC(g_hdcCharmsTitleLayer);       g_hdcCharmsTitleLayer   = NULL; }
    if (g_hbmCharmsTitleMask) { DeleteObject(g_hbmCharmsTitleMask); g_hbmCharmsTitleMask = NULL; }
    if (g_hdcCharmsTitleMask) { DeleteDC(g_hdcCharmsTitleMask);     g_hdcCharmsTitleMask = NULL; }
    if (g_hbmCharmsScratch)   { DeleteObject(g_hbmCharmsScratch);   g_hbmCharmsScratch   = NULL; }
    if (g_hdcCharmsScratch)   { DeleteDC(g_hdcCharmsScratch);       g_hdcCharmsScratch   = NULL; }
    g_charmsLayerW = g_charmsLayerH = 0;
}

// Renders the settled pane once into two offscreen bitmaps (content + title).
// While sliding, WM_PAINT only TRANSLATES these bitmaps, so the ClearType
// pixels are never re-rendered mid-motion - the text stays exactly as sharp
// as the settled pane (this is what DWM-style composition does).


LRESULT CALLBACK FlyoutWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_NCHITTEST: {
        LRESULT r = DefWindowProc(hwnd, uMsg, wParam, lParam);
        switch (r) {
            case HTTOP: case HTTOPLEFT: case HTTOPRIGHT:
            case HTBOTTOM: case HTBOTTOMLEFT: case HTBOTTOMRIGHT:
            case HTLEFT: case HTRIGHT:
                return HTBORDER;
            default: return r;
        }
    }
    case WM_WINDOWPOSCHANGING: {
        // Keep the Charms pane full-height on the target monitor. During a
        // slide, pin X to the animation frame so Win10/11 window-arranging
        // cannot yank an off-screen start position back onto the work area.
        if (g_CharmsDockW > 0) {
            WINDOWPOS* wp = (WINDOWPOS*)lParam;
            if (wp) {
                wp->x  = g_CharmsDockX;
                wp->y  = g_CharmsDockY;
                wp->cx = g_CharmsDockW;
                wp->cy = g_CharmsDockH;
                wp->flags &= ~(SWP_NOSIZE | SWP_NOMOVE);
            }
        }
        break;
    }
    case WM_DPICHANGED: {
        UINT dpi = LOWORD(wParam);
        if (dpi && dpi != g_dpi) {
            RecalcDpiMetrics(dpi);
            if (g_hWndCharmsPwEdit && IsWindow(g_hWndCharmsPwEdit))
                SendMessageW(g_hWndCharmsPwEdit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                             MAKELPARAM(ScaleDpi(6), ScaleDpi(6)));
            RecalcArrowRect();
            if (hwnd == g_hWndFlyout) PositionWindowNearTray(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    }
    case WM_CREATE: {
        HMENU hSysMenu = GetSystemMenu(hwnd, FALSE);
        if (hSysMenu) RemoveMenu(hSysMenu, SC_CLOSE, MF_BYCOMMAND);
        

        {
            BOOL disableTransitions = TRUE;
            DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED,
                                  &disableTransitions, sizeof(disableTransitions));
        }
        
        // Inline password entry for the Charms-style layout -
        // a real child edit control positioned under the clicked row by
        // DrawCharmsStyleFlyout(), instead of AskForPasswordAndConnect's
        // separate popup dialog.
        // No WS_EX_CLIENTEDGE: Windows 8's Charms pane used a flat white
        // field, not a 3D sunken one. The white fill itself comes from the
        // WM_CTLCOLOREDIT handler below.
        g_hWndCharmsPwEdit = CreateWindowExW(0, WC_EDITW, L"",
            WS_CHILD | ES_PASSWORD | ES_AUTOHSCROLL,
            0,0,0,0, hwnd, (HMENU)IDC_CHARMS_PW_EDIT, GetModuleHandle(NULL), NULL);
        SendMessageW(g_hWndCharmsPwEdit, WM_SETFONT,
                     (WPARAM)(g_hFontCharmsNormal ? g_hFontCharmsNormal : g_hFontNormal), TRUE);
        SendMessageW(g_hWndCharmsPwEdit, EM_SETMARGINS,
                     EC_LEFTMARGIN | EC_RIGHTMARGIN,
                     MAKELPARAM(ScaleDpi(6), ScaleDpi(6)));

        g_hWndCharmsReveal = CreateWindowExW(0, WC_BUTTONW, LOC(STR_REVEAL_PASSWORD_NAME),
            WS_CHILD | WS_TABSTOP | BS_OWNERDRAW, 0,0,0,0, hwnd,
            (HMENU)IDC_CHARMS_REVEAL_BUTTON, GetModuleHandle(NULL), NULL);
        if (g_hWndCharmsReveal)
            SetWindowSubclass(g_hWndCharmsReveal, CharmsRevealSubclass, 0, 0);

        // Owner-drawn so it can be painted in the Charms style (white
        // border, translucent-white fill); see the WM_DRAWITEM branch for
        // IDC_CHARMS_CONNECT_BUTTON in FlyoutWndProc.
        g_hWndCharmsConnectBtn = CreateWindowExW(0, WC_BUTTONW, LOC(STR_BTN_CONNECT),
            WS_CHILD | BS_OWNERDRAW,
            0,0,0,0, hwnd, (HMENU)IDC_CHARMS_CONNECT_BUTTON, GetModuleHandle(NULL), NULL);
        SendMessageW(g_hWndCharmsConnectBtn, WM_SETFONT,
                     (WPARAM)(g_hFontCharmsExpandedBtn ? g_hFontCharmsExpandedBtn : g_hFontButton), TRUE);

        g_hWndCharmsCancelBtn = CreateWindowExW(0, WC_BUTTONW, LOC(STR_PWD_CANCEL),
            WS_CHILD | BS_OWNERDRAW,
            0,0,0,0, hwnd, (HMENU)IDC_CHARMS_CANCEL_BUTTON, GetModuleHandle(NULL), NULL);
        SendMessageW(g_hWndCharmsCancelBtn, WM_SETFONT,
                     (WPARAM)(g_hFontCharmsExpandedBtn ? g_hFontCharmsExpandedBtn : g_hFontButton), TRUE);
        SetWindowSubclass(g_hWndCharmsConnectBtn, CharmsButtonSubclassProc, 0,
                          (DWORD_PTR)&g_CharmsConnectHover);
        SetWindowSubclass(g_hWndCharmsCancelBtn, CharmsButtonSubclassProc, 1,
                          (DWORD_PTR)&g_CharmsCancelHover);
        
        ApplyNativeControlsTheme();
        RecalcArrowRect();
        InterlockedIncrement(&g_Ctx.refCount);
        InitTooltip(hwnd);
        
        if (g_Settings.refreshInterval > 0) {
            g_RefreshTimer = SetTimer(hwnd, 1000, g_Settings.refreshInterval, NULL);
        }
        break;
    }
    case WM_AIRPLANE_STATE:
        InvalidateRect(hwnd, NULL, FALSE);
        break;
    case WM_WIFI_RADIO_STATE:
        if (InterlockedCompareExchange(&g_wifiRadioState, 0, 0) == 0) {
            g_CharmsExpandedRow = -1;
            CharmsSetPasswordReveal(false); g_CharmsPwPage = FALSE;
            g_CharmsPwPageRow = -1;
        }
        InvalidateRect(hwnd, NULL, FALSE);
        if (lParam && wParam != ERROR_SUCCESS) {
            MessageBoxW(hwnd, LOC(STR_WIFI_RADIO_ERROR), L"Wi-Fi", MB_OK | MB_ICONWARNING);
        }
        if (lParam) PostMessageW(hwnd, WM_REFRESH_DATA, TRUE, 0);
        break;
    case WM_TIMER:
        if (wParam == CHARMS_UI_MOTION_TIMER) {
            if (GetTickCount64() >= g_uiMotionUntil) KillTimer(hwnd, CHARMS_UI_MOTION_TIMER);
            InvalidateRect(hwnd, NULL, FALSE);
            if (g_hWndCharmsConnectBtn) InvalidateRect(g_hWndCharmsConnectBtn, NULL, FALSE);
            if (g_hWndCharmsCancelBtn) InvalidateRect(g_hWndCharmsCancelBtn, NULL, FALSE);
        } else if (wParam == AIRPLANE_POLL_TIMER) {
            if (IsWindowVisible(hwnd)) {
                RequestAirplaneState(FALSE);
                if (!g_Settings.styleWin8) RequestWifiRadio(FALSE);
            }
        } else if (wParam == 1000) {
            RefreshNetworkData();
            ClampScrollPos();
            UpdateLayoutGeometry();
            InvalidateRect(hwnd, NULL, FALSE);
        } else if (wParam == 1002) {
            CheckConnectionTimeouts();
            UpdateLayoutGeometry();
            InvalidateRect(hwnd, NULL, FALSE);
        } else if (wParam == CHARMS_ANIM_TIMER_ID) {
            InterlockedExchange(&g_CharmsTickPosted, 0);
            CharmsAnimTick(hwnd);
        } else if (wParam == CHARMS_FINISH_TIMER_ID) {
            KillTimer(hwnd, CHARMS_FINISH_TIMER_ID);
            if (g_CharmsAnimState != CHARMS_ANIM_NONE)
                break;
            if (g_CharmsRefreshWhenIdle) {
                g_CharmsRefreshWhenIdle = FALSE;
                PostMessageW(hwnd, WM_REFRESH_DATA, TRUE, 0);
            }
        } else if (wParam == CHARMS_CLICKAWAY_TIMER_ID) {
            if (g_CharmsAnimState == CHARMS_ANIM_OUT)
                break;
            SHORT down = GetAsyncKeyState(VK_LBUTTON);
            if (!(down & 0x8000)) {
                g_CharmsLBtnSawDown = FALSE;
                break;
            }
            if (g_CharmsLBtnSawDown)
                break;
            g_CharmsLBtnSawDown = TRUE;
            POINT pt;
            GetCursorPos(&pt);
            HWND hit = WindowFromPoint(pt);
            if (hit && (hit == hwnd || IsChild(hwnd, hit)))
                break;
            HWND tray = FindWindowW(L"Shell_TrayWnd", NULL);
            if (tray && hit && (hit == tray || IsChild(tray, hit)))
                break;
            HWND overflow = FindWindowW(L"NotifyIconOverflowWindow", NULL);
            if (overflow && hit && (hit == overflow || IsChild(overflow, hit)))
                break;
            HideFlyoutVisual(hwnd);
        }
        break;
    case WM_CHARMS_ANIM_TICK:
        InterlockedExchange(&g_CharmsTickPosted, 0);
        CharmsAnimTick(hwnd);
        break;
    case WM_SHOW_FLYOUT:
        ShowFlyoutVisual(hwnd);
        SetForegroundWindow(hwnd);
        if (!g_RefreshTimer && g_Settings.refreshInterval > 0) {
            g_RefreshTimer = SetTimer(hwnd, 1000, g_Settings.refreshInterval, NULL);
        }
        PostMessageW(hwnd, WM_REFRESH_DATA, TRUE, 0);
        break;
    case WM_REFRESH_DATA: {
        // Don't stall the slide: WLAN/NLM work on this thread used to hitch
        // every open. Queue it until the pane is idle.
        if (g_CharmsAnimState != CHARMS_ANIM_NONE) {
            g_CharmsRefreshWhenIdle = TRUE;
            break;
        }
        RefreshNetworkData(/*forceDetection=*/(BOOL)wParam);
        ClampScrollPos();
        UpdateLayoutGeometry();
        InvalidateRect(hwnd, NULL, FALSE);
        break;
    }
    case WM_ASYNC_CONNECT_COMPLETE: {
        BOOL opSuccess = (BOOL)wParam;
        DWORD errorCode = (DWORD)lParam;
        Wh_Log(L"Async connect/disconnect complete: success=%d, error=%lu (0x%08X)",
               opSuccess, errorCode, errorCode);
        if (!opSuccess && errorCode == ERROR_SUCCESS) {
            WCHAR disconnectedSsid[33] = {0};
            BOOL loggedDisconnect = FALSE;
            EnterCriticalSection(&g_Ctx.csLock);
            if (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount) {
                WifiNetworkItem* item = &g_NetworkList[g_PendingConnectIndex];
                if (item->connState == CONN_STATE_DISCONNECTING) {
                    StringCchCopyW(disconnectedSsid, ARRAYSIZE(disconnectedSsid), item->ssid);
                    item->connState = CONN_STATE_IDLE;
                    item->operationStartTime = 0;
                    g_PendingConnectIndex = -1;
                    loggedDisconnect = TRUE;
                }
            }
            int pendingIndex = g_PendingConnectIndex;
            for (int i = 0; i < g_NetworkCount; i++) {
                if (i == pendingIndex) continue;
                if (g_NetworkList[i].connState == CONN_STATE_DISCONNECTING ||
                    g_NetworkList[i].connState == CONN_STATE_CONNECTED) {
                    g_NetworkList[i].connState = CONN_STATE_IDLE;
                    g_NetworkList[i].operationStartTime = 0;
                }
            }
            LeaveCriticalSection(&g_Ctx.csLock);
            if (loggedDisconnect)
                LogSsidSafe(L"Disconnection confirmed by notification for", disconnectedSsid);
            if (g_TimeoutTimer) { KillTimer(hwnd, g_TimeoutTimer); g_TimeoutTimer = 0; }
            RefreshNetworkData();
            UpdateLayoutGeometry();
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        if (opSuccess) {
            EnterCriticalSection(&g_Ctx.csLock);
            if (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount) {
                g_NetworkList[g_PendingConnectIndex].connState = CONN_STATE_CONNECTED;
                g_NetworkList[g_PendingConnectIndex].operationStartTime = 0;
                g_PendingConnectIndex = -1;
            }
            LeaveCriticalSection(&g_Ctx.csLock);
            if (g_TimeoutTimer) {
                KillTimer(hwnd, g_TimeoutTimer);
                g_TimeoutTimer = 0;
            }
            // Windows handles the "Set Network Location" prompt natively for
            // new networks and writes the category to the registry.  We just
            // re-detect on the next refresh and show the correct icon.
        } else {
            static const DWORD authFailureCodes[] = {
                0x00038001,
                0x00038002,
                0x00028001,
                0x00028002,
                0x00030001,
            };
            BOOL isAuthFailure = FALSE;
            for (size_t i = 0; i < ARRAYSIZE(authFailureCodes); i++) {
                if (errorCode == authFailureCodes[i]) {
                    isAuthFailure = TRUE;
                    break;
                }
            }

            WCHAR failedSsid[33] = {0};
            BOOL havePendingItem = FALSE;
            BOOL hadProfile = FALSE;
            EnterCriticalSection(&g_Ctx.csLock);
            if (g_PendingConnectIndex >= 0 && g_PendingConnectIndex < g_NetworkCount) {
                WifiNetworkItem* item = &g_NetworkList[g_PendingConnectIndex];
                StringCchCopyW(failedSsid, ARRAYSIZE(failedSsid), item->ssid);
                hadProfile = item->hasProfile;
                if (isAuthFailure && item->hasProfile)
                    item->hasProfile = FALSE;
                item->connState = CONN_STATE_ERROR;
                item->operationStartTime = 0;
                g_PendingConnectIndex = -1;
                havePendingItem = TRUE;
            }
            LeaveCriticalSection(&g_Ctx.csLock);

            if (havePendingItem) {
                if (isAuthFailure && hadProfile) {
                    Wh_Log(L"Auth failure for '%s' (code 0x%08X) - saved password likely wrong, resetting profile",
                           failedSsid, errorCode);
                    MessageBoxW(hwnd, LOC(STR_PWD_FAILED_WRONG), LOC(STR_PWD_FAILED_TITLE),
                               MB_OK | MB_ICONERROR);
                } else if (isAuthFailure && !hadProfile) {
                    Wh_Log(L"Auth failure for '%s' (code 0x%08X) - user-entered password was wrong",
                           failedSsid, errorCode);
                    MessageBoxW(hwnd, LOC(STR_PWD_FAILED_WRONG), LOC(STR_PWD_FAILED_TITLE),
                               MB_OK | MB_ICONERROR);
                } else {
                    Wh_Log(L"Non-auth failure for '%s' (code 0x%08X) - keeping profile intact",
                           failedSsid, errorCode);
                    WCHAR errMsg[256];
                    StringCchPrintfW(errMsg, ARRAYSIZE(errMsg),
                                   LOC(STR_CONNECTION_ERROR), errorCode);
                    MessageBoxW(hwnd, errMsg, LOC(STR_ERROR_TITLE), MB_OK | MB_ICONWARNING);
                }
            }
            if (g_TimeoutTimer) {
                KillTimer(hwnd, g_TimeoutTimer);
                g_TimeoutTimer = 0;
            }
        }
        RefreshNetworkData();
        UpdateLayoutGeometry();
        InvalidateRect(hwnd, NULL, TRUE);
        break;
    }
    case WM_GETDLGCODE:
        return DLGC_WANTARROWS | DLGC_WANTCHARS;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) { HideFlyoutVisual(hwnd); return 0; }
        break;
    case WM_MOUSEWHEEL: {
        if (!g_CharmsPwPage) {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA;
            if (delta) {
                int next = g_CharmsScrollFirst - delta * 3;
                if (next < 0) next = 0;
                if (next > g_CharmsScrollMax) next = g_CharmsScrollMax;
                if (next != g_CharmsScrollFirst) {
                    g_CharmsScrollFirst = next;
                    g_CharmsExpandedRow = -1;
                    g_CharmsHoveredRow = -1;
                    InvalidateRect(hwnd, NULL, FALSE);
                }
            }
            break;
        }
        break;
    }
    case WM_ERASEBKGND:
        // WM_PAINT always covers the whole client. Filling here (especially
        // with the class's COLOR_WINDOW brush on ShowWindow) is what made
        // the Charms pane flash white/lag on open.
        return 1;
    case WM_PAINT: {
        if (!SafeToAccessUI()) break;
        PAINTSTRUCT ps;
        HDC hdcReal = BeginPaint(hwnd, &ps);
        if (!hdcReal) break;  // BeginPaint failed, nothing to paint
        // the whole frame is painted under try/catch. A C++ exception
        // in any drawing helper (std::bad_alloc etc.) must never unwind
        // through Explorer's message dispatch: log it, skip the frame, and
        // still pair BeginPaint with EndPaint below.
        try {
        if (!g_hdcMemPaint || g_memPaintWidth != WINDOW_WIDTH || g_memPaintHeight != WINDOW_HEIGHT) {
            if (g_hdcMemPaint) { DeleteDC(g_hdcMemPaint); g_hdcMemPaint = NULL; }
            if (g_hbmMemPaint) { DeleteObject(g_hbmMemPaint); g_hbmMemPaint = NULL; }
            g_hdcMemPaint = CreateCompatibleDC(hdcReal);
            g_hbmMemPaint = CreateCompatibleBitmap(hdcReal, WINDOW_WIDTH, WINDOW_HEIGHT);
            g_memPaintWidth  = WINDOW_WIDTH;
            g_memPaintHeight = WINDOW_HEIGHT;
        }
        HDC     hdc     = g_hdcMemPaint;
        if (!hdc || !g_hbmMemPaint) {
            EndPaint(hwnd, &ps);
            break;
        }
        struct SelectionGuard {
            HDC dc; HGDIOBJ old;
            SelectionGuard(HDC d, HGDIOBJ o) : dc(d), old(SelectObject(d, o)) {}
            ~SelectionGuard() { if (old && old != HGDI_ERROR) SelectObject(dc, old); }
        } selection(hdc, g_hbmMemPaint);

        {
            DrawCharmsStyleFlyout(hwnd, hdc, WINDOW_WIDTH, WINDOW_HEIGHT);
            BitBlt(hdcReal, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, hdc, 0, 0, SRCCOPY);
            EndPaint(hwnd, &ps);
            break;
        }

        } catch (...) {
            // The selected paint bitmap is restored by the scope guard.
            Wh_Log(L"FlyoutWndProc: exception during WM_PAINT, frame skipped");
        }
        EndPaint(hwnd, &ps);
        break;
    }
    case WM_DRAWITEM: {
        LPDRAWITEMSTRUCT pdis = (LPDRAWITEMSTRUCT)lParam;
        if (!pdis) break;

        if (pdis->CtlID == IDC_CHARMS_REVEAL_BUTTON) {
            HBRUSH background = (HBRUSH)GetStockObject(WHITE_BRUSH);
            FillRect(pdis->hDC, &pdis->rcItem, background);
            CharmsDrawEye(pdis->hDC, pdis->rcItem);
            if (pdis->itemState & ODS_FOCUS) DrawFocusRect(pdis->hDC, &pdis->rcItem);
            return TRUE;
        }

        // Charms-style Connect button: 2px white border, a translucent-white
        // fill blended against the pane colour, white label. Without this
        // branch the BS_OWNERDRAW button paints nothing at all, which is why
        // it showed up as a plain empty rectangle.
        if (pdis->CtlID == IDC_CHARMS_CONNECT_BUTTON ||
            pdis->CtlID == IDC_CHARMS_CANCEL_BUTTON) {
            BOOL isPressed  = (pdis->itemState & ODS_SELECTED) != 0;
            BOOL isDisabled = (pdis->itemState & ODS_DISABLED) != 0;
            BOOL hoverFlag  = (pdis->CtlID == IDC_CHARMS_CANCEL_BUTTON)
                              ? g_CharmsCancelHover : g_CharmsConnectHover;
            BOOL isHover    = hoverFlag && !isPressed && !isDisabled;

            HDC  hdcBtn = pdis->hDC;
            RECT rc = pdis->rcItem;
            int  w = rc.right - rc.left, h = rc.bottom - rc.top;
            if (w <= 0 || h <= 0) break;

            COLORREF bg = CharmsPaneBg();
            int uiIndex = pdis->CtlID == IDC_CHARMS_CANCEL_BUTTON ? 1 : 0;
            double hoverAmount = CharmsUiValue(g_uiButtonHover[uiIndex], isHover ? 1.0 : 0.0, hwnd);
            double pressAmount = CharmsUiValue(g_uiButtonPress[uiIndex], isPressed ? 1.0 : 0.0, hwnd);
            COLORREF normalFill = isDisabled ? CharmsBlendWhite(bg, 6)
                : CharmsBlendWhite(bg, 14 + (int)(16 * hoverAmount + 0.5));
            COLORREF fill = CharmsMixColor(normalFill, RGB(255,255,255), (int)(pressAmount * 100 + 0.5));
            COLORREF text = isDisabled ? CharmsBlendWhite(bg, 55)
                : CharmsMixColor(RGB(255,255,255), bg, (int)(pressAmount * 100 + 0.5));
            COLORREF border = isDisabled ? CharmsBlendWhite(bg, 55) : RGB(255,255,255);

            RECT rcLocal = { 0, 0, w, h };
            HDC hdcMem = CreateCompatibleDC(hdcBtn);
            HBITMAP hBmp = CreateCompatibleBitmap(hdcBtn, w, h);
            HBITMAP hOldBmp = (HBITMAP)SelectObject(hdcMem, hBmp);

            HBRUSH hBrFill = CreateSolidBrush(fill);
            FillRect(hdcMem, &rcLocal, hBrFill);
            DeleteObject(hBrFill);

            // 2px border drawn as two inset frames, so it stays crisp at
            // every DPI (a 2px pen would straddle the edge).
            HBRUSH hBrBorder = CreateSolidBrush(border);
            RECT rcInner = rcLocal;
            int borderPx = ScaleDpi(2);
            if (borderPx < 1) borderPx = 1;
            for (int i = 0; i < borderPx && rcInner.right > rcInner.left && rcInner.bottom > rcInner.top; ++i) {
                FrameRect(hdcMem, &rcInner, hBrBorder);
                InflateRect(&rcInner, -1, -1);
            }
            DeleteObject(hBrBorder);

            WCHAR szText[64] = {0};
            int textLen = GetWindowTextW(pdis->hwndItem, szText, ARRAYSIZE(szText));
            SetBkMode(hdcMem, TRANSPARENT);
            SetTextColor(hdcMem, text);
            HFONT hBtnFont = (HFONT)SendMessageW(pdis->hwndItem, WM_GETFONT, 0, 0);
            HFONT hOldFont = (HFONT)SelectObject(hdcMem, hBtnFont ? hBtnFont : g_hFontNormal);
            DrawTextW(hdcMem, szText, textLen, &rcLocal,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            SelectObject(hdcMem, hOldFont);

            BitBlt(hdcBtn, rc.left, rc.top, w, h, hdcMem, 0, 0, SRCCOPY);
            SelectObject(hdcMem, hOldBmp);
            DeleteObject(hBmp);
            DeleteDC(hdcMem);
            return TRUE; // WM_DRAWITEM was fully handled.
        }

        break;
    }
    case WM_CTLCOLOREDIT: {
        // Charms password field: a solid white box with dark text, matching
        // the Windows 8 pane. Cached brush so the edit control can repaint on
        // every keystroke without leaking a GDI object each time.
        if ((HWND)lParam == g_hWndCharmsPwEdit) {
            HDC hdc = (HDC)wParam;
            SetBkColor(hdc, RGB(255,255,255));
            SetTextColor(hdc, RGB(0,0,0));
            SetBkMode(hdc, OPAQUE);
            if (!g_hBrCharmsPwEdit)
                g_hBrCharmsPwEdit = CreateSolidBrush(RGB(255,255,255));
            return (INT_PTR)g_hBrCharmsPwEdit;
        }
        return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }
    case WM_MOUSEMOVE: {
        int mx = LOWORD(lParam), my = HIWORD(lParam);
        POINT pt = {mx,my};

        {
            BOOL wasLink = g_IsHoveringLink;
            int  wasRow  = g_CharmsHoveredRow;
            BOOL wasAir  = g_CharmsHoverAirplaneToggle;
            BOOL wasWif  = g_CharmsHoverWifiToggle;
            BOOL wasAuto = g_CharmsHoverAutoConnect;
            BOOL wasBack = g_CharmsHoverBackArrow;
            g_IsHoveringLink = PtInRect(&g_rcCharmsLink, pt) != 0;
            g_CharmsHoverAirplaneToggle = PtInRect(&g_rcCharmsAirplaneToggle, pt) != 0;
            g_CharmsHoverWifiToggle     = PtInRect(&g_rcCharmsWifiToggle, pt) != 0;
            g_CharmsHoverAutoConnect    = PtInRect(&g_rcCharmsAutoConnect, pt) != 0;
            g_CharmsHoverBackArrow      = PtInRect(&g_rcCharmsBackArrow, pt) != 0;
            int newRow = -1;
            for (int i = 0; i < g_CharmsRowCount; i++) {
                if (PtInRect(&g_rcCharmsRows[i], pt)) { newRow = g_CharmsRowIndex[i]; break; }
            }
            g_CharmsHoveredRow = newRow;
            POINT ptScreen = pt;
            ClientToScreen(hwnd, &ptScreen);
            auto hoverOf = [&](HWND h) -> BOOL {
                RECT rcBtn;
                if (!h || !IsWindow(h) || !IsWindowVisible(h)) return FALSE;
                return GetWindowRect(h, &rcBtn) && PtInRect(&rcBtn, ptScreen);
            };
            BOOL wasBtnHover = g_CharmsConnectHover;
            BOOL wasCancelHover = g_CharmsCancelHover;
            g_CharmsConnectHover = hoverOf(g_hWndCharmsConnectBtn);
            g_CharmsCancelHover  = hoverOf(g_hWndCharmsCancelBtn);
            if (wasBtnHover != g_CharmsConnectHover)
                InvalidateRect(g_hWndCharmsConnectBtn, NULL, FALSE);
            if (wasCancelHover != g_CharmsCancelHover)
                InvalidateRect(g_hWndCharmsCancelBtn, NULL, FALSE);
            // No pointer cursor anywhere in the pane: hover feedback is a
            // lighter tint on the control itself, Windows 8 style.
            SetCursor(LoadCursor(NULL, IDC_ARROW));
            if (wasLink != g_IsHoveringLink || wasRow != g_CharmsHoveredRow ||
                wasAir  != g_CharmsHoverAirplaneToggle ||
                wasWif  != g_CharmsHoverWifiToggle ||
                wasAuto != g_CharmsHoverAutoConnect ||
                wasBack != g_CharmsHoverBackArrow) {
                InvalidateRect(hwnd, NULL, FALSE);
                TRACKMOUSEEVENT tme = {sizeof(TRACKMOUSEEVENT),TME_LEAVE,hwnd,0};
                TrackMouseEvent(&tme);
            }
            break;
        }

        break;
    }
    case WM_MOUSELEAVE:
        g_IsHoveringLink = g_IsHoveringRefresh = g_IsHoveringArrow = FALSE;
        g_IsHoveringConnectButton = FALSE;
        g_HoveredRowIndex = -1;
        g_CharmsHoveredRow = -1;
        if (g_CharmsHoverAirplaneToggle || g_CharmsHoverWifiToggle ||
            g_CharmsHoverAutoConnect) {
            g_CharmsHoverAirplaneToggle = FALSE;
            g_CharmsHoverWifiToggle     = FALSE;
            g_CharmsHoverAutoConnect    = FALSE;
            InvalidateRect(hwnd, NULL, FALSE);
        }
        if (g_CharmsHoverBackArrow) {
            g_CharmsHoverBackArrow = FALSE;
            InvalidateRect(hwnd, NULL, FALSE);
        }
        if (g_CharmsConnectHover) {
            g_CharmsConnectHover = FALSE;
            if (g_hWndCharmsConnectBtn && IsWindow(g_hWndCharmsConnectBtn))
                InvalidateRect(g_hWndCharmsConnectBtn, NULL, FALSE);
        }
        if (g_CharmsCancelHover) {
            g_CharmsCancelHover = FALSE;
            if (g_hWndCharmsCancelBtn && IsWindow(g_hWndCharmsCancelBtn))
                InvalidateRect(g_hWndCharmsCancelBtn, NULL, FALSE);
        }
        UpdateTooltipForRow(hwnd, -1);
        SetCursor(LoadCursor(NULL,IDC_ARROW));
        InvalidateRect(hwnd,NULL,FALSE);
        break;
    case WM_LBUTTONDOWN: {
        // Win8 ignored interaction on the Networks pane while it was
        // sliding back out; clicks would otherwise fire connect/link
        // actions on a panel the user already dismissed.
        if (g_CharmsAnimState == CHARMS_ANIM_OUT)
            break;
        int lx = LOWORD(lParam), ly = HIWORD(lParam);
        POINT pt = {lx,ly};

        {
            if (PtInRect(&g_rcCharmsBackArrow, pt)) {
                if (g_CharmsPwPage) {
                    CharmsLeavePasswordPage(hwnd);
                } else {
                    g_CharmsExpandedRow = -1;
                }
                InvalidateRect(hwnd, NULL, TRUE);
                break;
            }
            if (PtInRect(&g_rcCharmsLink, pt)) {
                HINSTANCE opened = ShellExecuteW(NULL, L"open", L"ms-settings:network", NULL, NULL, SW_SHOWNORMAL);
                if ((INT_PTR)opened <= 32)
                    ShellExecuteW(NULL, L"open", L"control.exe", L"/name Microsoft.NetworkAndSharingCenter", NULL, SW_SHOWNORMAL);
                HideFlyoutVisual(hwnd);
                break;
            }
            if (PtInRect(&g_rcCharmsAirplaneToggle, pt)) {
                RequestAirplaneState(TRUE);
                InvalidateRect(hwnd, NULL, FALSE);
                break;
            }
            if (PtInRect(&g_rcCharmsWifiToggle, pt)) {
                RequestWifiRadio(TRUE);
                InvalidateRect(hwnd, NULL, FALSE);
                break;
            }
            if (PtInRect(&g_rcCharmsAutoConnect, pt)) {
                g_CharmsAutoConnect = !g_CharmsAutoConnect;
                InvalidateRect(hwnd, NULL, FALSE);
                break;
            }
            int rowHit = -1;
            for (int i = 0; i < g_CharmsRowCount; i++) {
                if (PtInRect(&g_rcCharmsRows[i], pt)) { rowHit = g_CharmsRowIndex[i]; break; }
            }
            if (rowHit != -1) {
                NetworkStateSnapshot snap;
                CaptureNetworkState(&snap);
                if (rowHit < snap.networkCount) {
                    // A connected network expands too, showing a Disconnect
                    // button - clicking the row no longer drops the
                    // connection outright, which was easy to trigger by
                    // accident and had no confirmation step.
                    if (g_CharmsExpandedRow == rowHit) {
                        g_CharmsExpandedRow = -1;  // second click collapses
                    } else {
                        g_CharmsExpandedRow = rowHit;
                        g_CharmsAutoConnect = TRUE;
                        if (g_hWndCharmsPwEdit) SetWindowTextW(g_hWndCharmsPwEdit, L"");
                    }
                    InvalidateRect(hwnd, NULL, FALSE);
                }
            } else if (!g_CharmsPwPage && g_CharmsExpandedRow != -1) {
                g_CharmsExpandedRow = -1;
                InvalidateRect(hwnd, NULL, FALSE);
            }
            break;
        }

        break;
    }
    case WM_COMMAND: {
        int wid = LOWORD(wParam);
        if (wid == IDC_CHARMS_CANCEL_BUTTON) {
            if (g_CharmsPwPage) {
                CharmsLeavePasswordPage(hwnd);
                break;
            }
            g_CharmsExpandedRow = -1;
            if (g_hWndCharmsPwEdit) SetWindowTextW(g_hWndCharmsPwEdit, L"");
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        if (wid == IDC_CHARMS_CONNECT_BUTTON && g_CharmsExpandedRow != -1) {
            if (g_CharmsPwPage) {
                // "Next" on the key page: connect with the typed key.
                WCHAR pwBuf[65] = {0};
                if (g_hWndCharmsPwEdit) GetWindowTextW(g_hWndCharmsPwEdit, pwBuf, ARRAYSIZE(pwBuf));
                if (!pwBuf[0]) {
                    MessageBoxW(hwnd, LOC(STR_PWD_EMPTY), LOC(STR_ERROR_TITLE), MB_OK | MB_ICONWARNING);
                    SecureZeroMemory(pwBuf, sizeof(pwBuf));
                    break;
                }
                ConnectToNetwork(g_CharmsPwPageRow, pwBuf);
                if (g_hWndCharmsPwEdit) SetWindowTextW(g_hWndCharmsPwEdit, L"");
                SecureZeroMemory(pwBuf, sizeof(pwBuf));
                CharmsSetPasswordReveal(false); g_CharmsPwPage = FALSE;
                g_CharmsPwPageRow = -1;
                g_CharmsExpandedRow = -1;
                InvalidateRect(hwnd, NULL, TRUE);
                break;
            }
            if (g_CharmsExpandedConnected) {
                DisconnectFromNetwork(g_CharmsExpandedRow);
            } else {
                // Unsaved secured network: Connect opens the Windows 8 style
                // key-entry page instead of connecting right away.
                NetworkStateSnapshot cmdState;
                CaptureNetworkState(&cmdState);
                if (g_CharmsExpandedRow < cmdState.networkCount) {
                    const auto& cn = cmdState.networks[g_CharmsExpandedRow];
                    if (cn.isSecured && !cn.hasProfile &&
                        cn.connState != CONN_STATE_CONNECTED) {
                        g_CharmsPwPage = TRUE;
                        g_CharmsPwPageRow = g_CharmsExpandedRow;
                        if (g_hWndCharmsPwEdit) {
                            SetWindowTextW(g_hWndCharmsPwEdit, L"");
                            ShowWindow(g_hWndCharmsPwEdit, SW_SHOW);
                            SetFocus(g_hWndCharmsPwEdit);
                        }
                        InvalidateRect(hwnd, NULL, TRUE);
                        break;
                    }
                }
                WCHAR pwBuf[65] = {0};
                if (g_hWndCharmsPwEdit) GetWindowTextW(g_hWndCharmsPwEdit, pwBuf, ARRAYSIZE(pwBuf));
                ConnectToNetwork(g_CharmsExpandedRow, pwBuf[0] ? pwBuf : NULL);
                SecureZeroMemory(pwBuf, sizeof(pwBuf));
            }
            g_CharmsExpandedRow = -1;
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        if (wid == IDC_CONN_BUTTON && g_SelectedRowIndex != -1) {
            ConnectToNetwork(g_SelectedRowIndex);
            break;
        }
        break;
    }
    case WM_DWMCOLORIZATIONCOLORCHANGED:
        // The accent colorization color changed: drop the cached accent and
        // repaint an open Charms pane so it follows the new color.
        CharmsAccentColorInvalidate();
        CharmsEnsureLayered(hwnd);
        if (g_Settings.charmsBackgroundMode == 1 && IsWindowVisible(hwnd))
            InvalidateRect(hwnd, NULL, FALSE);
        break;
    case WM_SETTINGCHANGE:
        // The accent color may have just changed (personalization broadcasts
        // WM_SETTINGCHANGE): drop the cached accent and repaint so an open
        // Charms pane picks up the new color immediately.
        CharmsAccentColorInvalidate();
        CharmsEnsureLayered(hwnd);
        if (g_Settings.charmsBackgroundMode == 1 && IsWindowVisible(hwnd))
            InvalidateRect(hwnd, NULL, FALSE);
        // High Contrast toggled while the flyout is open (e.g. Left Alt +
        // Left Shift + Print Screen). Force-refresh the HC cache and
        // repaint immediately so the new system palette takes effect
        // without waiting for the 2 s TTL to expire on the next timer tick.
        if (wParam == SPI_SETHIGHCONTRAST) {
            RefreshHighContrastNow();
            InvalidateRect(hwnd, NULL, TRUE);
        }
        break;
    case WM_MOUSEACTIVATE:
        return MA_ACTIVATE;
    case WM_ACTIVATE:
        if (LOWORD(wParam) == WA_INACTIVE) {
            CharmsSetPasswordReveal(false);
            if (!g_inPasswordPrompt && !g_CharmsBlockAnim) {
                ClearKeyboardFocus();
                HideFlyoutVisual(hwnd);
                // Instant (Legacy) hide kills the refresh timer here. The
                // Charms slide-out path already stops it at animation start
                // / completion, so this is a no-op while a slide is running.
                if (g_CharmsAnimState == CHARMS_ANIM_NONE && g_RefreshTimer) {
                    KillTimer(hwnd, g_RefreshTimer); g_RefreshTimer = 0;
                }
            }
        }
        break;
    case WM_CANCELMODE:
        CharmsSetPasswordReveal(false);
        break;
    case WM_SAFE_CLOSE:
        CharmsSetPasswordReveal(false);
        // Instant teardown: never start a slide from the WA_INACTIVE that
        // DestroyWindow is about to generate.
        g_CharmsBlockAnim = TRUE;
        CharmsAnimStop(hwnd, FALSE);
        DestroyWindow(hwnd);
        break;
    case WM_CLOSE:
        CharmsSetPasswordReveal(false);
        HideFlyoutVisual(hwnd);
        return 0;
    case WM_DESTROY:
        CharmsSetPasswordReveal(false);
        KillTimer(hwnd, AIRPLANE_POLL_TIMER);
        KillTimer(hwnd, CHARMS_UI_MOTION_TIMER);
        if (g_CharmsAnimTimer) { KillTimer(hwnd, CHARMS_ANIM_TIMER_ID); g_CharmsAnimTimer = 0; }
        KillTimer(hwnd, CHARMS_FINISH_TIMER_ID);
        KillTimer(hwnd, CHARMS_CLICKAWAY_TIMER_ID);
        CharmsVsyncStop();
        g_CharmsAnimState = CHARMS_ANIM_NONE;
        g_CharmsBlockAnim = FALSE;
        if (g_RefreshTimer) { KillTimer(hwnd, g_RefreshTimer); g_RefreshTimer = 0; }
        if (g_TimeoutTimer) { KillTimer(hwnd, g_TimeoutTimer); g_TimeoutTimer = 0; }
        if (g_hdcMemPaint) { DeleteDC(g_hdcMemPaint); g_hdcMemPaint = NULL; }
        if (g_hbmMemPaint) { DeleteObject(g_hbmMemPaint); g_hbmMemPaint = NULL; }
        g_memPaintWidth = g_memPaintHeight = 0;
        InterlockedDecrement(&g_Ctx.refCount);
        if (g_hTooltip) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_hTooltip, TooltipSubclassProc);
            DestroyWindow(g_hTooltip);
            g_hTooltip = NULL;
        }
        g_hWndFlyout = g_hWndButtonConnect = g_hWndCheckboxConnect = NULL;
        g_hWndCharmsPwEdit = g_hWndCharmsConnectBtn = g_hWndCharmsCancelBtn = NULL;
        g_hWndCharmsReveal = NULL; g_passwordRevealed = false;
        g_CharmsExpandedRow = g_CharmsHoveredRow = -1;
        g_CharmsConnectHover = g_CharmsCancelHover = FALSE;
        if (g_hBrCharmsPwEdit) { DeleteObject(g_hBrCharmsPwEdit); g_hBrCharmsPwEdit = NULL; }
        break;
    }
    return DefWindowProcW(hwnd,uMsg,wParam,lParam);
}

// =====================================================================
// Network icon detection via pnidui.dll & toolbar subclassing
// =====================================================================
static void DetectNetworkButtonId(HWND hToolbar, int* outButtonId) {
    // pnidui.dll can arrive after Explorer's toolbar; retry until cached.
    InitPniduiInfo();
    *outButtonId = -1;
    DWORD_PTR countResult = 0;
    if (!SendMessageTimeoutW(hToolbar, TB_BUTTONCOUNT, 0, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &countResult))
        return;
    int count = (int)countResult;
    Wh_Log(L"[Discovery] Toolbar has %d buttons", count);
    for (int i = 0; i < count; i++) {
        TBBUTTON tb{};
        DWORD_PTR gotButton = 0;
        if (!SendMessageTimeoutW(hToolbar, TB_GETBUTTON, (WPARAM)i, (LPARAM)&tb,
                                 SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &gotButton) || !gotButton)
            continue;
        if (tb.fsState & TBSTATE_HIDDEN) continue;
        if (tb.fsStyle & TBSTYLE_SEP) continue;
        if (IsNetworkButton(hToolbar, i)) {
            *outButtonId = tb.idCommand;
            WCHAR text[128] = {0};
            DWORD_PTR gotText = 0;
            SendMessageTimeoutW(hToolbar, TB_GETBUTTONTEXT, tb.idCommand, (LPARAM)text,
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &gotText);
            Wh_Log(L"[Discovery] Network found: btn[%d] id=%d text='%s'", i, tb.idCommand, text);
            return;
        }
    }
    Wh_Log(L"[Discovery] Network button NOT found via pnidui.dll range");
}

static BOOL IsCachedNetworkButton(HWND hToolbar, int btnIdx) {
    if (btnIdx < 0) return FALSE;
    TBBUTTON tb = {0};
    if (!SendMessageW(hToolbar, TB_GETBUTTON, (WPARAM)btnIdx, (LPARAM)&tb))
        return FALSE;
    EnsureToolbarCache(hToolbar);
    EnterCriticalSection(&g_toolbarCacheLock);
    BOOL match = (g_ToolbarCache.networkId != -1 && tb.idCommand == g_ToolbarCache.networkId);
    LeaveCriticalSection(&g_toolbarCacheLock);
    return match;
}

static void HandleNetworkIconClick() {
    static DWORD lastClickTime = 0;
    DWORD currentTime = GetTickCount();
    if (currentTime - lastClickTime <= CLICK_DEBOUNCE_MS)
        return;
    lastClickTime = currentTime;
    if (s_flyoutWasVisibleOnDown) {
        if (g_hWndFlyout && IsWindow(g_hWndFlyout))
            HideFlyoutVisual(g_hWndFlyout);
        ClearKeyboardFocus();
        return;
    }
    // Never run ToggleFlyoutWindow on the tray/UI thread: WLAN/COM work
    // there freezes the taskbar. Always bounce to the hotkey/flyout thread.
    DWORD tid = g_dwFlyoutOwnerThreadId ? g_dwFlyoutOwnerThreadId : g_Ctx.dwHotkeyThreadId;
    if (tid)
        PostThreadMessageW(tid, WM_TOGGLE_FLYOUT_REQUEST, 0, 0);
    else {
        // this fallback runs on the tray/UI thread; guard it so an
        // exception can never unwind into Explorer's window procedure.
        try {
            ToggleFlyoutWindow();
        } catch (...) {
            Wh_Log(L"HandleNetworkIconClick: exception while toggling flyout, ignored");
        }
    }
}

LRESULT CALLBACK ToolbarWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR uIdSubclass) {
    if (g_Settings.interceptNativeFlyout) {
      // nothing in this subclass may throw into Explorer's window
      // procedure (an unwinding exception on the taskbar thread would kill
      // explorer.exe), so the whole interception is wrapped.
      try {
        // Explorer is reordering the icon: do not swallow anything.
        if (s_iconDragging) {
            if (msg == WM_LBUTTONUP || msg == WM_RBUTTONDOWN)
                ResetNetworkIconDragState();
            return DefSubclassProc(hWnd, msg, wParam, lParam);
        }

        if (s_iconLBtnDown && (msg == WM_CAPTURECHANGED || msg == WM_MOUSELEAVE)) {
            ResetNetworkIconDragState();
        }

        if (s_iconLBtnDown && hWnd == s_iconDragToolbar) {
            if (msg == WM_MOUSEMOVE && !(wParam & MK_LBUTTON) &&
                !(GetKeyState(VK_LBUTTON) & 0x8000)) {
                // The button was released while the cursor was outside the
                // toolbar (press, slide off the taskbar, release), so we
                // never got a WM_LBUTTONUP. Without this, the next unrelated
                // drag that moves over the toolbar would be replayed as a
                // continuation of this stale gesture.
                ResetNetworkIconDragState();
            }
            if (msg == WM_MOUSEMOVE && (wParam & MK_LBUTTON)) {
                POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                int dragX = GetSystemMetrics(SM_CXDRAG);
                int dragY = GetSystemMetrics(SM_CYDRAG);
                if (abs(pt.x - s_iconLBtnDownPt.x) > dragX ||
                    abs(pt.y - s_iconLBtnDownPt.y) > dragY) {
                    // Hand the gesture to Explorer so the icon can be moved.
                    s_iconDragging = TRUE;
                    s_iconLBtnDown = FALSE;
                    DefSubclassProc(hWnd, WM_LBUTTONDOWN, MK_LBUTTON,
                                    MAKELPARAM(s_iconLBtnDownPt.x, s_iconLBtnDownPt.y));
                    return DefSubclassProc(hWnd, WM_MOUSEMOVE, wParam, lParam);
                }
                return 0;
            }
            if (msg == WM_LBUTTONUP) {
                POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
                LRESULT btnIdx = SendMessageW(hWnd, TB_HITTEST, 0, (LPARAM)&pt);
                BOOL onNetwork = IsCachedNetworkButton(hWnd, (int)btnIdx);
                ResetNetworkIconDragState();
                if (onNetwork) {
                    // Anchor the completed click so the second press of a
                    // double-click is claimed by the gesture lock below even
                    // if the pointer drifted onto a neighbouring icon.
                    s_lastNetworkClickTick = GetTickCount();
                    s_lastNetworkClickPt = s_iconLBtnDownPt;
                    HandleNetworkIconClick();
                }
                return 0;
            }
            if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
                // WM_LBUTTONDBLCLK is included here. A double-click's
                // second press can arrive while down-state from the first
                // press is still tracked (its button-up was never delivered
                // to us, e.g. after a capture change or a menu). Resetting on
                // both messages keeps the state coherent and re-arms a fresh
                // press below.
                ResetNetworkIconDragState();
                // Fall through and treat this as a fresh press.
            }
        }

        if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK || msg == WM_MOUSEACTIVATE ||
            msg == WM_LBUTTONUP) {
            POINT pt;
            if (msg == WM_MOUSEACTIVATE) {
                DWORD dwPos = GetMessagePos();
                pt.x = GET_X_LPARAM(dwPos);
                pt.y = GET_Y_LPARAM(dwPos);
                ScreenToClient(hWnd, &pt);
            } else {
                pt.x = GET_X_LPARAM(lParam);
                pt.y = GET_Y_LPARAM(lParam);
            }
            LRESULT btnIdx = SendMessageW(hWnd, TB_HITTEST, 0, (LPARAM)&pt);
            BOOL directlyOnNetwork = IsCachedNetworkButton(hWnd, (int)btnIdx);
            BOOL onNetwork = directlyOnNetwork;
            if (!onNetwork &&
                (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) &&
                IsWithinDoubleClickOfLastNetworkClick(pt)) {
                // Gesture lock: this press sits inside the system
                // double-click window of the network click we just swallowed,
                // so it is the second half of a double-click on the network
                // icon even though it hit-tests onto a neighbour (drift).
                // Claiming it here keeps both the press and its button-up
                // away from Explorer, which would otherwise open the
                // neighbour's flyout (e.g. the Action Center).
                onNetwork = TRUE;
                Wh_Log(L"Tray: claimed drifted double-click press for the network icon");
            }
            if (onNetwork) {
                if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
                    // Record flyout visibility at button-DOWN time, before
                    // WM_ACTIVATE can hide it. This prevents the race where
                    // the flyout deactivates and hides itself, then the
                    // button-UP handler sees it as hidden and reopens it.
                    // WM_LBUTTONDBLCLK records down-state too (it
                    // previously only got swallowed), so the button-up that
                    // follows a double-click is consumed by the tracked
                    // branch above instead of leaking to Explorer as a stray
                    // WM_LBUTTONUP.
                    s_flyoutWasVisibleOnDown = IsFlyoutOpenForToggle();
                    s_iconLBtnDownPt = pt;
                    s_iconLBtnDown = TRUE;
                    s_iconDragging = FALSE;
                    s_iconDragToolbar = hWnd;
                    RECT rcIcon = {};
                    if (directlyOnNetwork &&
                        SendMessageW(hWnd, TB_GETITEMRECT, (WPARAM)btnIdx, (LPARAM)&rcIcon) &&
                        !IsRectEmpty(&rcIcon)) {
                        MapWindowPoints(hWnd, NULL, (POINT*)&rcIcon, 2);
                        EnterCriticalSection(&g_toolbarCacheLock);
                        s_lastNetworkIconScreenRect = rcIcon;
                        s_haveLastNetworkIconRect = TRUE;
                        LeaveCriticalSection(&g_toolbarCacheLock);
                    }
                }
                if (msg == WM_MOUSEACTIVATE) return MA_ACTIVATE;
                // DOWN, DBLCLK and stray UPs over the network icon are all
                // swallowed: Explorer must never see a mouse message pair
                // over the network icon, or its native handler (or, after
                // tray churn, a stale shell mapping to a neighbouring icon)
                // can act on it and open the wrong flyout.
                return 0;
            }
        }
      } catch (...) {
        // Never let an exception escape into the taskbar. Defer the message
        // to Explorer rather than risking a bad state.
        Wh_Log(L"ToolbarWndProc: unexpected exception (msg=%u), deferring to Explorer", msg);
      }
    }
    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

// ===========================================================================
// RetroBar (ManagedShell) tray interception
// ===========================================================================
// RetroBar draws the notification area itself (WPF) and has no
// ToolbarWindow32 in its process, so the Explorer-side toolbar subclass
// cannot intercept its icon clicks. Instead, when RetroBar runs with
// Explorer as the shell (its default/recommended setup) it forwards the
// interaction to the icon owner window (which lives in explorer.exe) with
// SendNotifyMessageW:
//
//   SendNotifyMessageW(hIconWnd, nid.uCallbackMessage,
//                      wParam = MAKELPARAM(cursorX, cursorY) (v4 icons),
//                      lParam = mouseMsg | (nid.uID << 16)  (v4 icons))
//
// Hooking SendNotifyMessageW inside RetroBar.exe lets the mod:
//   * identify the network icon up-front by asking the mod's own Explorer
//     instance (which already resolved the icon in-process through
//     pnidui.dll's address range, see IsNetworkButton) for the icon owner
//     window + callback message through a registered window message - no
//     cross-process memory access, no PROCESS_VM_* handle on explorer.exe,
//     and a single copy of the undocumented TRAYDATA layout;
//   * swallow the left-press / select / double-click callbacks that would
//     make explorer.exe open the modern network flyout;
//   * toggle this classic flyout instead, anchored at the click point.
// Hover/leave/right-click messages are passed through untouched, so
// RetroBar's own tooltip and the native tray context menu keep working.
namespace RetroBarTray {

// EnsureIconScanned()/QueryExplorerForNetworkIcon() only ever run on the
// hotkey thread (TickRefresh); SendNotifyMessageW_Hook
// on RetroBar's UI thread only ever reads these two. Kept atomic so a
// half-written pair can never be observed cross-thread, with the message
// published last: the hook's fast-path compare (Msg == s_networkCallbackMsg
// && s_networkHwnd == hWnd) can only match once both are consistent.
static std::atomic<HWND> s_networkHwnd{NULL};
static std::atomic<UINT> s_networkCallbackMsg{0};
static UINT    s_networkUid = 0;
static UINT    s_networkVersion = 0; // notify-icon version (v3 vs v4 activation semantics)
static BOOL    s_hookInstalled = FALSE;
static DWORD   s_lastScanTick = 0;

using SendNotifyMessageW_t = decltype(&SendNotifyMessageW);
static SendNotifyMessageW_t SendNotifyMessageW_Orig = nullptr;

// Ask the mod's Explorer instance for the network notify icon. The Explorer
// host publishes it on a message-only window of class kTrayInfoClassName
// (see TrayInfoWndProc); each field is one bounded SendMessageTimeoutW. There
// may be more than one explorer.exe (e.g. "Launch folder windows in a
// separate process"), so walk every publisher and take the first one that
// actually owns a network icon. Read-only: no handle on explorer.exe is
// opened and nothing is written into it.
static BOOL QueryExplorerForNetworkIcon() {
    UINT queryMsg = GetQueryNetworkIconMessage();
    if (!queryMsg) return FALSE;
    auto Ask = [&](HWND hInfo, WPARAM field, DWORD_PTR* out) -> BOOL {
        *out = 0;
        // Generous timeout: the Explorer hotkey thread answering this may
        // itself have to re-scan its toolbar (a few 200 ms-bounded sends).
        return SendMessageTimeoutW(hInfo, queryMsg, field, 0,
                                   SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, out) != 0;
    };
    BOOL sawPublisher = FALSE;
    HWND hInfo = NULL;
    while ((hInfo = FindWindowExW(NULL, hInfo, kTrayInfoClassName, NULL)) != NULL) {
        sawPublisher = TRUE;
        DWORD_PTR rHwnd = 0, rMsg = 0, rUid = 0, rVer = 0;
        if (!Ask(hInfo, TRAYINFO_HWND, &rHwnd) || !rHwnd) continue;
        HWND hIconWnd = reinterpret_cast<HWND>(rHwnd);
        if (!IsWindow(hIconWnd)) continue;
        if (!Ask(hInfo, TRAYINFO_CALLBACK_MSG, &rMsg) || !rMsg) continue;
        Ask(hInfo, TRAYINFO_UID, &rUid);
        Ask(hInfo, TRAYINFO_VERSION, &rVer);
        s_networkUid = (UINT)rUid;
        s_networkVersion = (UINT)rVer;
        s_networkHwnd.store(hIconWnd, std::memory_order_relaxed);
        s_networkCallbackMsg.store((UINT)rMsg, std::memory_order_release);
        Wh_Log(L"[RetroBar] Network icon from Explorer instance: hwnd=0x%p cbMsg=0x%x uid=%u ver=%u",
               hIconWnd, (UINT)rMsg, (UINT)rUid, (UINT)rVer);
        return TRUE;
    }
    if (!sawPublisher)
        Wh_Log(L"[RetroBar] No Explorer instance of the mod is publishing tray info yet");
    else
        Wh_Log(L"[RetroBar] Explorer instance has no resolvable network icon (overflow area / modern tray?)");
    return FALSE;
}

static DWORD s_consecutiveScanFailures = 0;

static void EnsureIconScanned(BOOL force) {
    DWORD now = GetTickCount();
    BOOL haveValid = (s_networkHwnd && IsWindow(s_networkHwnd));
    // While a valid icon is cached, throttle re-queries. Re-query immediately
    // when the cached owner window is gone (Explorer restart), when forced,
    // or at a slow cadence otherwise.
    if (haveValid && !force && (now - s_lastScanTick < 5000))
        return;
    if (!haveValid && !force) {
        // The icon may be unresolvable for a long-lived reason (in the
        // overflow area, Windows 11 modern tray, the mod's Explorer instance
        // not running). Polling forever is pointless in those states, so
        // back off exponentially up to 30s while it keeps failing. `force`
        // (TaskbarCreated) bypasses the backoff without counting as a
        // failure, so a freshly restarted Explorer is picked up quickly.
        DWORD backoffMs = 1500u << std::min<DWORD>(s_consecutiveScanFailures, 4u); // 1.5s..24s
        backoffMs = std::min<DWORD>(backoffMs, 30000u);
        if (now - s_lastScanTick < backoffMs)
            return;
    }
    s_lastScanTick = now;
    if (s_networkHwnd && !IsWindow(s_networkHwnd))
        s_networkHwnd = NULL;
    if (QueryExplorerForNetworkIcon())
        s_consecutiveScanFailures = 0;
    else if (!force)
        s_consecutiveScanFailures++;
}

// Visibility of our flyout captured on the RetroBar UI thread at the moment
// the tray icon's button-DOWN arrives. Reading it here (instead of on the
// flyout thread at processing time) removes the open/close race: the desired
// end state is decided while the gesture is happening, before WM_ACTIVATE or
// a still-in-progress first open can change what IsWindowVisible() reports.
static BOOL s_flyoutVisibleAtIconDown = FALSE;

static BOOL IsOurFlyoutCurrentlyVisible() {
    return IsFlyoutOpenForToggle() ? TRUE : FALSE;
}

// Ask the dedicated hotkey/flyout thread (never RetroBar's WPF UI thread,
// where WLAN/COM work would freeze the taskbar) to put the flyout in a
// concrete state. `show` is TRUE to open / FALSE to close. Posting an
// explicit command - rather than a blind "toggle" - is what makes two rapid
// physical clicks deterministic (open, then close): even if the first open is
// still running its WLAN/COM work when the second click lands, the second
// command is an unambiguous close, not a read-then-flip that can reopen.
static void RequestSetFlyoutVisible(POINT clickPt, BOOL show) {
    SetRetroBarNetworkAnchor(clickPt);
    DWORD tid = g_dwFlyoutOwnerThreadId ? g_dwFlyoutOwnerThreadId : g_Ctx.dwHotkeyThreadId;
    WPARAM cmd = show ? FLYOUT_CMD_SHOW : FLYOUT_CMD_HIDE;
    if (tid) {
        PostThreadMessageW(tid, WM_TOGGLE_FLYOUT_REQUEST, cmd, 0);
    } else {
        // Degenerate fallback (no owner/hotkey thread yet): run inline, but
        // never let an exception unwind into RetroBar's WPF code.
        try {
            if (show) ShowFlyoutWindow();
            else      HideFlyoutWindow();
        } catch (...) {
            Wh_Log(L"[RetroBar] exception while setting flyout visibility, ignored");
        }
    }
}

static BOOL WINAPI SendNotifyMessageW_Hook(HWND hWnd, UINT Msg,
                                            WPARAM wParam, LPARAM lParam) {
    // Fast path: the vast majority of SendNotifyMessageW calls are not tray
    // callbacks.
    if (hWnd && Msg && Msg == s_networkCallbackMsg && s_networkHwnd == hWnd) {
        WORD lowEvent = LOWORD(lParam);
        // For a notify-icon v4 icon ManagedShell delivers the activation as
        // NIN_SELECT (mouse) / NIN_KEYSELECT (keyboard) - exactly ONE per
        // physical click - and *also* echoes the legacy WM_LBUTTONDOWN/UP/
        // DBLCLK messages. Acting on the echoes as well is what used to fire
        // two toggles per click; we therefore swallow the echoes but act only
        // on the NIN_*SELECT activation. WM_CONTEXTMENU / WM_RBUTTONUP
        // (native tray menu) and WM_MOUSE*/WM_MOUSEHOVER/NIN_POPUP*
        // (RetroBar tooltip) are passed through untouched.
#ifndef NIN_SELECT
#define NIN_SELECT (WM_USER + 0)
#endif
#ifndef NIN_KEYSELECT
#define NIN_KEYSELECT (WM_USER + 3)
#endif
        // Below NOTIFYICON_VERSION_4 the icon never produces NIN_SELECT /
        // NIN_KEYSELECT, so swallowing the legacy WM_LBUTTON* messages (which
        // is what used to happen unconditionally) would eat the click and
        // open nothing - worse than not intercepting at all. Only swallow
        // when a v4 activation is actually expected; otherwise pass every
        // legacy message through untouched so native behaviour is preserved.
        const BOOL isV4 = (s_networkVersion >= 4 /* NOTIFYICON_VERSION_4 */);
        BOOL swallowActivation = isV4 &&
                                 (lowEvent == WM_LBUTTONDOWN ||
                                  lowEvent == WM_LBUTTONUP ||
                                  lowEvent == WM_LBUTTONDBLCLK ||
                                  lowEvent == NIN_SELECT ||
                                  lowEvent == NIN_KEYSELECT);
        if (swallowActivation && g_Settings.interceptNativeFlyout) {
            try {
                // Record the flyout's real state at button-DOWN time, before
                // any WM_ACTIVATE / open can change it. This mirrors the
                // Explorer-side s_flyoutWasVisibleOnDown handling.
                if (lowEvent == WM_LBUTTONDOWN || lowEvent == WM_LBUTTONDBLCLK)
                    s_flyoutVisibleAtIconDown = IsOurFlyoutCurrentlyVisible();

                POINT pt = { GET_X_LPARAM(wParam), GET_Y_LPARAM(wParam) };
                // v3 icons pass the id in wParam and no coordinates; use the
                // cursor position in that case.
                if (pt.x == 0 && pt.y == 0)
                    GetCursorPos(&pt);
                // Cache lookup only - no querying here. The Explorer query
                // is done exclusively by the hotkey thread's TickRefresh() so
                // this very hot hook never blocks RetroBar's UI thread
                // mid-gesture.

                // Act on the single v4 activation edge. For the mouse the
                // desired state is the opposite of what was visible at DOWN;
                // for the keyboard there is no DOWN, so use live visibility.
                if (lowEvent == NIN_SELECT) {
                    RequestSetFlyoutVisible(pt, !s_flyoutVisibleAtIconDown);
                } else if (lowEvent == NIN_KEYSELECT) {
                    RequestSetFlyoutVisible(pt, !IsOurFlyoutCurrentlyVisible());
                }
            } catch (...) {
                // Never let an exception unwind into RetroBar's WPF code.
                Wh_Log(L"[RetroBar] exception in tray activation hook, ignored");
            }
            return TRUE; // swallow: explorer.exe must not open the modern flyout
        }
    }
    // Non-matching path: pure cache lookup above, no querying here. Refresh
    // of the icon cache happens only on the hotkey thread via TickRefresh().
    return SendNotifyMessageW_Orig ? SendNotifyMessageW_Orig(hWnd, Msg, wParam, lParam)
                                   : TRUE;
}

static BOOL IsInterceptionInstalled() {
    return s_hookInstalled;
}

static void ClearCachedIcon() {
    s_networkHwnd = NULL;
    s_networkCallbackMsg = 0;
    s_networkUid = 0;
    s_networkVersion = 0;
    s_lastScanTick = 0;
    s_consecutiveScanFailures = 0;
}

static BOOL InstallInterception(bool applyNow = true) {
    if (s_hookInstalled) return TRUE;
    // Do NOT query here: this can run from Wh_ModInit, before the Explorer
    // instance publishes anything. The hotkey thread's first TickRefresh()
    // tick (well within a few seconds of injection, long before any click
    // can land) seeds the cache instead.
    if (WindhawkUtils::SetFunctionHook(SendNotifyMessageW, SendNotifyMessageW_Hook,
                                       &SendNotifyMessageW_Orig)) {
        s_hookInstalled = TRUE;
        // Hooks registered outside Wh_ModInit stay pending until
        // Wh_ApplyHookOperations() is called. The Wh_ModInit-time caller
        // skips this (Windhawk applies automatically right after it
        // returns); the TickRefresh() path below runs long after that and
        // must apply explicitly, or the mod believes interception is live
        // while SendNotifyMessageW is in fact still unhooked.
        if (applyNow)
            Wh_ApplyHookOperations();
        Wh_Log(L"[RetroBar] SendNotifyMessageW hook installed");
        return TRUE;
    }
    Wh_Log(L"[RetroBar] Failed to hook SendNotifyMessageW");
    return FALSE;
}

static void RemoveInterception() {
    if (s_hookInstalled) {
        // Wh_RemoveFunctionHook registers the removal; Windhawk applies it
        // as part of the unload hook operations. It intentionally does not
        // free the trampoline in-place, so SendNotifyMessageW_Orig is not
        // reset (the mod image is being unmapped anyway).
        Wh_RemoveFunctionHook(reinterpret_cast<void*>(&SendNotifyMessageW));
        s_hookInstalled = FALSE;
    }
    s_networkHwnd = NULL;
    s_networkCallbackMsg = 0;
    s_networkUid = 0;
    s_networkVersion = 0;
}

// Called periodically from the hotkey thread's message loop to re-query
// when the icon is missing (Explorer restart, taskbar created late, etc.).
// `force` is reserved for the TaskbarCreated path: the periodic 3 s tick
// must go through EnsureIconScanned's backoff, otherwise a setup where the
// icon can never be resolved (overflow area, modern Win11 tray) would
// re-query forever.
static void TickRefresh(BOOL force = FALSE) {
    if (!s_hookInstalled) {
        if (!InstallInterception(/*applyNow=*/true))
            return;
        // Seed the cache now that the hook is live, on this (hotkey) thread.
        EnsureIconScanned(force);
        return;
    }
    if (!s_networkHwnd || !IsWindow(s_networkHwnd))
        EnsureIconScanned(force);
}

} // namespace RetroBarTray

static bool IsHostProcessNamed(const WCHAR* exeName) {
    WCHAR exePath[MAX_PATH] = {};
    GetModuleFileNameW(NULL, exePath, MAX_PATH);
    WCHAR* name = wcsrchr(exePath, L'\\');
    name = name ? name + 1 : exePath;
    return _wcsicmp(name, exeName) == 0;
}

static bool IsExplorerProcess() {
    return IsHostProcessNamed(L"explorer.exe");
}

static bool IsRetroBarProcess() {
    return IsHostProcessNamed(L"retrobar.exe");
}

// Shell replacements built on the ManagedShell library (e.g. RetroBar)
// create their own hidden top-level windows using the exact same window
// class names Explorer uses ("Shell_TrayWnd", "TrayNotifyWnd") so they can
// intercept the shell tray protocol themselves; the actual notify icons are
// then owned/drawn by that process (WPF), not by a native
// SysPager/ToolbarWindow32. FindWindowW(..., NULL) searches all top-level
// windows system-wide, so on a machine running such a shell replacement it
// can return that decoy window instead of Explorer's own taskbar. Since this
// function only runs inside explorer.exe (see IsExplorerProcess() above),
// any Shell_TrayWnd not owned by *this* process is foreign and must not be
// treated as Explorer's taskbar - walking into it would silently look for
// children that don't exist there (or, worse, that mean something else).
// This check only rejects that foreign-window case; a normal Explorer
// taskbar is completely unaffected.
static BOOL IsWindowOwnedByCurrentProcess(HWND hWnd) {
    if (!hWnd) return FALSE;
    DWORD dwPid = 0;
    GetWindowThreadProcessId(hWnd, &dwPid);
    return dwPid == GetCurrentProcessId();
}

struct FindOwnedTrayData {
    DWORD pid;
    HWND  hWnd;
};

// ManagedShell-based shell replacements (RetroBar) create their own hidden
// top-level window using the exact same "Shell_TrayWnd" class name, and
// FindWindowW returns whichever instance sits first in the top-most Z order.
// Enumerate every top-level window of that class and keep the one owned by
// THIS process: inside explorer.exe that is always Explorer's own taskbar,
// never RetroBar's decoy. This makes the Explorer-side tray interception work
// even while RetroBar is running, whereas FindWindowW could previously hand
// back the foreign window and make the mod log "not supported".
static BOOL CALLBACK FindOwnedTrayWndEnumProc(HWND hWnd, LPARAM lParam) {
    FindOwnedTrayData* data = reinterpret_cast<FindOwnedTrayData*>(lParam);
    WCHAR cls[64] = {};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) && wcscmp(cls, L"Shell_TrayWnd") == 0) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        if (pid == data->pid) {
            data->hWnd = hWnd;
            return FALSE; // stop: prefer the current process's own taskbar
        }
    }
    return TRUE;
}

static HWND FindCurrentProcessTrayWnd() {
    FindOwnedTrayData data = { GetCurrentProcessId(), NULL };
    EnumWindows(FindOwnedTrayWndEnumProc, reinterpret_cast<LPARAM>(&data));
    return data.hWnd;
}

static BOOL InstallTrayInterceptionInternal() {
    // RetroBar renders the notification area itself and has no
    // ToolbarWindow32 to subclass; its tray interception lives in the
    // RetroBarTray namespace (SendNotifyMessageW hook).
    if (g_IsRetroBarHost) {
        return RetroBarTray::InstallInterception(/*applyNow=*/false);
    }
    if (!IsExplorerProcess()) return TRUE;
    InitPniduiInfo();
    // FindWindowW can return RetroBar's same-named decoy window; enumerate
    // to the Shell_TrayWnd owned by THIS (explorer) process instead.
    HWND hTray = FindCurrentProcessTrayWnd();
    if (!hTray) {
        // Fall back to the classic lookup so the "not ready yet" logging
        // path stays accurate on systems without any shell replacement.
        hTray = FindWindowW(L"Shell_TrayWnd", NULL);
    }
    if (!hTray) {
        MOD_LOG_PERIODIC(60000, L"Shell_TrayWnd not found");
        return FALSE;
    }
    if (!IsWindowOwnedByCurrentProcess(hTray)) {
        // No taskbar window owned by explorer.exe is present yet (e.g. the
        // shell is still starting). Treated as "not ready, retry later".
        MOD_LOG_PERIODIC(60000, L"Shell_TrayWnd not owned by explorer.exe yet - retrying later");
        return FALSE;
    }
    HWND hNotify  = FindWindowExW(hTray,    NULL, L"TrayNotifyWnd",   NULL);
    HWND hSysPager= hNotify ? FindWindowExW(hNotify,  NULL, L"SysPager",        NULL) : NULL;
    HWND hToolbar = hSysPager ? FindWindowExW(hSysPager,NULL, L"ToolbarWindow32", NULL) : NULL;
    if (!hToolbar) {
        MOD_LOG_PERIODIC(60000, L"No ToolbarWindow32 found, cannot install tray interception");
        return FALSE;
    }
    HWND hTarget = hToolbar;
    G_hSubclassedToolbar = hTarget;
    Wh_Log(L"Subclassing %s (0x%p)", 
           hToolbar ? L"ToolbarWindow32" : L"TrayNotifyWnd", hTarget);
    WindhawkUtils::SetWindowSubclassFromAnyThread(hTarget, ToolbarWndProc, 0);
    if (hToolbar) {
        int detectedId = -1;
        DetectNetworkButtonId(hToolbar, &detectedId);
        DWORD_PTR btnCountResult = 0;
        BOOL gotCount = SendMessageTimeoutW(hToolbar, TB_BUTTONCOUNT, 0, 0,
                                 SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &btnCountResult);
        EnterCriticalSection(&g_toolbarCacheLock);
        g_ToolbarCache.networkId = detectedId;
        g_ToolbarCache.buttonCount = gotCount ? (int)btnCountResult : -1;
        g_ToolbarCache.valid = (detectedId != -1);
        LeaveCriticalSection(&g_toolbarCacheLock);
    }
    return TRUE;
}

BOOL InstallTrayInterception() {
    return InstallTrayInterceptionInternal();
}

void RemoveTrayInterception() {
    if (g_IsRetroBarHost) {
        RetroBarTray::RemoveInterception();
        return;
    }
    ResetNetworkIconDragState();
    if (G_hSubclassedToolbar) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(G_hSubclassedToolbar, ToolbarWndProc);
        G_hSubclassedToolbar = nullptr;
    }
    g_pniduiBase = NULL;
    g_pniduiEnd  = NULL;
}

// -------------------------------------------------------
// Toggle flyout
// -------------------------------------------------------
void ToggleFlyoutWindow() {
    DWORD dwCurrentThreadId = GetCurrentThreadId();
    BOOL flyoutAlreadyExists = (g_hWndFlyout && IsWindow(g_hWndFlyout));
    DWORD dwTargetOwnerThreadId = flyoutAlreadyExists ? g_dwFlyoutOwnerThreadId : g_Ctx.dwHotkeyThreadId;
    if (dwTargetOwnerThreadId != 0 && dwTargetOwnerThreadId != dwCurrentThreadId) {
        PostThreadMessageW(dwTargetOwnerThreadId, WM_TOGGLE_FLYOUT_REQUEST, 0, 0);
        return;
    }
    // Resolve the tray icon rect BEFORE taking csLock: this chain ends in
    // SendMessageTimeoutW calls to the taskbar thread (and possibly a full
    // toolbar re-scan). csLock is the mod's main state lock - it is taken by
    // RefreshNetworkData and the WLAN notification callback, so it must never
    // be held across anything that can wait on another thread. Only the result is
    // consumed under the lock below.
    RECT rcIconForDpi = {};
    BOOL haveIconRect = GetNetworkIconScreenRect(&rcIconForDpi);
    if (!haveIconRect) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", NULL);
        if (tray && GetWindowRect(tray, &rcIconForDpi) &&
            rcIconForDpi.right > rcIconForDpi.left && rcIconForDpi.bottom > rcIconForDpi.top)
            haveIconRect = TRUE;
    }
    // CsGuard replaces the manual Enter/LeaveCriticalSection pair.
    // Every early return below used to have to remember to leave the lock;
    // the guard releases it on all paths (including exceptions), and the two
    // spots that must drop the lock before continuing call unlock().
    CsGuard csGuard(g_Ctx.csLock);
    if (!g_Ctx.isUninitializing) {
        if (!g_hWndFlyout || !IsWindow(g_hWndFlyout)) {
            UINT dpi = haveIconRect ? GetDpiForScreenRect(&rcIconForDpi) : 96;
            if (!haveIconRect) {
                DcGuard dcScreen(NULL);
                if (dcScreen) dpi = (UINT)GetDeviceCaps(dcScreen, LOGPIXELSX);
            }
            RecalcDpiMetrics(dpi);
            HINSTANCE hInst = HINST_THISCOMPONENT;
            WNDCLASSW wc = {0};
            wc.lpfnWndProc   = FlyoutWndProc;
            wc.hInstance     = hInst;
            wc.lpszClassName = L"Win7NetworkFlyoutSafe";
            wc.hCursor       = LoadCursor(NULL,IDC_ARROW);
            wc.hbrBackground = NULL;
            // First RegisterClassW of a load is required to succeed (a leftover
            // class from a previous load bails out rather than creating a window
            // on a stale class with a dangling WndProc), while later calls in
            // the same load can skip re-registering.
            if (!g_flyoutClassRegistered) {
                if (RegisterClassW(&wc)) {
                    g_flyoutClassRegistered = true;
                } else {
                    Wh_Log(L"ToggleFlyoutWindow: RegisterClassW failed (%lu)", GetLastError());
                    return;
                }
            }
            RECT rcClient = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
            DWORD dwExStyle = WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_LEFT;
            DWORD dwStyle = WS_POPUP | WS_CLIPCHILDREN;

            AdjustWindowRectEx(&rcClient, dwStyle, FALSE, dwExStyle);
            g_hWndFlyout = CreateWindowExW(dwExStyle, wc.lpszClassName, L"", dwStyle,
                0, 0, rcClient.right-rcClient.left, rcClient.bottom-rcClient.top,
                NULL, NULL, hInst, NULL);
            if (!g_hWndFlyout) {
                Wh_Log(L"ToggleFlyoutWindow: CreateWindowExW failed (%lu)", GetLastError());
                return;
            }
            g_dwFlyoutOwnerThreadId = GetCurrentThreadId();
        }
        if (IsFlyoutOpenForToggle()) {
            ClearKeyboardFocus();
            // Hiding can synchronously transfer activation. Do not let the
            // recipient of that activation block behind csLock.
            csGuard.unlock();
            HideFlyoutVisual(g_hWndFlyout);
        } else {
            if (!g_Ctx.hWlanClient) {
                DWORD dwMaxClient = 2, dwCurVer = 0;
                if (WlanOpenHandle(dwMaxClient, NULL, &dwCurVer, &g_Ctx.hWlanClient) == ERROR_SUCCESS) {
                    DWORD notifyResult = WlanRegisterNotification(g_Ctx.hWlanClient, WLAN_NOTIFICATION_SOURCE_ALL, TRUE,
                                             WlanNotificationCallback, &g_Ctx, NULL, NULL);
                    if (notifyResult != ERROR_SUCCESS)
                        Wh_Log(L"WLAN notification registration failed (lazy): %lu; periodic refresh only if enabled", notifyResult);
                    Wh_Log(L"WLAN handle opened lazily on first flyout show");
                } else {
                    g_Ctx.hWlanClient = NULL;
                    Wh_Log(L"WLAN service still unavailable on flyout show");
                }
            }
            DetermineLocale();
            LoadSettings();
            ApplyNativeControlsTheme();
            UINT dpi = haveIconRect ? GetDpiForScreenRect(&rcIconForDpi)
                                    : GetDpiForWindow(g_hWndFlyout);
            if (dpi < 96) dpi = 96;
            if (dpi != g_dpi) RecalcDpiMetrics(dpi);
            g_SelectedRowIndex = g_HoveredRowIndex = -1;
            ClearKeyboardFocus();
            g_bListExpanded = TRUE;
            if (g_hWndButtonConnect && IsWindow(g_hWndButtonConnect))
                ShowWindow(g_hWndButtonConnect, SW_HIDE);
            if (g_hWndCheckboxConnect && IsWindow(g_hWndCheckboxConnect))
                ShowWindow(g_hWndCheckboxConnect, SW_HIDE);
            
            csGuard.unlock();
            
            RecalcArrowRect();
            UpdateLayoutGeometry();
            PositionWindowNearTray(g_hWndFlyout);
            // Start the slide immediately with whatever network data is
            // already cached. A synchronous RefreshNetworkData here used to
            // stall 200-400ms before the first frame (visible lag/flicker).
            ShowFlyoutVisual(g_hWndFlyout);
            // ToggleFlyoutWindow is the normal show path. Restore the timer
            // stopped on deactivation.
            if (!g_RefreshTimer && g_Settings.refreshInterval > 0)
                g_RefreshTimer = SetTimer(g_hWndFlyout, 1000, g_Settings.refreshInterval, NULL);
            SetForegroundWindow(g_hWndFlyout);
            PostMessageW(g_hWndFlyout, WM_REFRESH_DATA, TRUE, 0);
        }
    }
    // the CsGuard releases the lock here on the remaining paths.
}

// Explicit, idempotent "show" used by the RetroBar path. Unlike a blind
// ToggleFlyoutWindow(), this never re-hides a flyout that is already coming
// up, which is what made two fast clicks reopen it instead of opening once
// and closing on the second click. Safe to call from any thread: if the
// flyout lives on another thread the request is marshalled there; if no
// owner thread exists yet, it bounces to the hotkey thread.
void ShowFlyoutWindow(void) {
    DWORD dwCurrentThreadId = GetCurrentThreadId();
    BOOL flyoutAlreadyExists = (g_hWndFlyout && IsWindow(g_hWndFlyout));
    DWORD dwTargetOwnerThreadId = flyoutAlreadyExists ? g_dwFlyoutOwnerThreadId : g_Ctx.dwHotkeyThreadId;
    if (dwTargetOwnerThreadId != 0 && dwTargetOwnerThreadId != dwCurrentThreadId) {
        PostThreadMessageW(dwTargetOwnerThreadId, WM_TOGGLE_FLYOUT_REQUEST,
                           FLYOUT_CMD_SHOW, 0);
        return;
    }
    CsGuard csGuard(g_Ctx.csLock);
    if (g_Ctx.isUninitializing)
        return;
    // Already up (or coming up)? Nothing to do - idempotent.
    // A Charms slide-out in progress is treated as closing, so an explicit
    // show reverses it.
    if (IsFlyoutOpenForToggle())
        return;
    // Otherwise run exactly the normal show path of the toggle. Temporarily
    // drop any visibility state so ToggleFlyoutWindow takes its show branch.
    csGuard.unlock();
    ToggleFlyoutWindow();
}

// Explicit "hide" used by the RetroBar path. Marries up with ShowFlyoutWindow
// so a pair of rapid clicks deterministically produces open-then-close.
void HideFlyoutWindow(void) {
    DWORD dwCurrentThreadId = GetCurrentThreadId();
    BOOL flyoutAlreadyExists = (g_hWndFlyout && IsWindow(g_hWndFlyout));
    DWORD dwTargetOwnerThreadId = flyoutAlreadyExists ? g_dwFlyoutOwnerThreadId : g_Ctx.dwHotkeyThreadId;
    if (dwTargetOwnerThreadId != 0 && dwTargetOwnerThreadId != dwCurrentThreadId) {
        PostThreadMessageW(dwTargetOwnerThreadId, WM_TOGGLE_FLYOUT_REQUEST,
                           FLYOUT_CMD_HIDE, 0);
        return;
    }
    CsGuard csGuard(g_Ctx.csLock);
    if (g_Ctx.isUninitializing)
        return;
    if (g_hWndFlyout && IsWindow(g_hWndFlyout) && IsWindowVisible(g_hWndFlyout)) {
        ClearKeyboardFocus();
        // Hiding can synchronously transfer activation; drop the lock so the
        // recipient of that activation can never block behind csLock.
        csGuard.unlock();
        HideFlyoutVisual(g_hWndFlyout);
    }
}

DWORD WINAPI HotkeyThreadProc(LPVOID lpParam) {
    ModContext* ctx = (ModContext*)lpParam;
    if (!ctx) return 1;
    MSG initialMessage = {};
    PeekMessageW(&initialMessage, NULL, 0, 0, PM_NOREMOVE);
    using SetThreadDpiContextFn = HANDLE (WINAPI*)(HANDLE);
    auto setThreadDpiContext = reinterpret_cast<SetThreadDpiContextFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
    HANDLE oldDpiContext = NULL;
    if (setThreadDpiContext) {
        oldDpiContext = setThreadDpiContext(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4))); // PMv2
        if (!oldDpiContext)
            oldDpiContext = setThreadDpiContext(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-3))); // PMv1
    }
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    {
        DWORD dwMaxClient = 2, dwCurVer = 0;
        for (int attempt = 0; attempt < 2; attempt++) {
            DWORD wlanResult = WlanOpenHandle(dwMaxClient, NULL, &dwCurVer, &ctx->hWlanClient);
            if (wlanResult == ERROR_SUCCESS) {
                DWORD notifyResult = WlanRegisterNotification(ctx->hWlanClient, WLAN_NOTIFICATION_SOURCE_ALL, TRUE,
                                         WlanNotificationCallback, ctx, NULL, NULL);
                if (notifyResult != ERROR_SUCCESS)
                    Wh_Log(L"WLAN notification registration failed: %lu; periodic refresh only if enabled", notifyResult);
                Wh_Log(L"WLAN handle opened on hotkey thread (attempt %d)", attempt + 1);
                break;
            }
            Wh_Log(L"WlanOpenHandle attempt %d failed: %lu", attempt + 1, wlanResult);
            if (attempt == 0) Sleep(500);
        }
        if (!ctx->hWlanClient) {
            Wh_Log(L"WLAN service unavailable - will retry lazily on first flyout open");
        }
    }
    // Prime Wi-Fi/Ethernet state and the Home/Public/Work category once at
    // startup (bypassing the visibility gate) so the very first time the
    // flyout is shown it already has fresh data instead of momentarily
    // falling back to the generic PC icon while everything is uninitialized.
    // This must happen here (COM-initialized, STA hotkey thread) rather than
    // in Wh_ModInit: NLM requires COM, and g_pNLM must be created on the same
    // apartment that later uses it.
    // NOTE: keep this AFTER the WlanOpenHandle block above. Running it
    // before the handle existed made RefreshNetworkData() take the
    // "no WLAN handle" path, leaving g_NetworkList empty on Wi-Fi machines
    // until the first flyout open - the root cause of the gray Network
    // Center icon when the page was opened via Win+R / the native context
    // menu without the flyout.
    RefreshNetworkData(/*forceDetection=*/TRUE);
    // Only one host should own the global Ctrl+H hotkey. Explorer is always
    // running in every supported RetroBar configuration, so leave the
    // hotkey to the explorer.exe instance and skip registration here.
    const BOOL hotkeyOwnedByThisHost = !g_IsRetroBarHost;
    auto UpdateHotkeyRegistration = [&hotkeyOwnedByThisHost](BOOL shouldRegister) {
        if (!hotkeyOwnedByThisHost) return;
        UnregisterHotKey(NULL, HOTKEY_ID);
        if (shouldRegister) RegisterHotKey(NULL, HOTKEY_ID, MOD_CONTROL | MOD_NOREPEAT, 'H');
    };

    UpdateHotkeyRegistration(g_Settings.enableHotkey);
    // Explorer host: publish the network tray icon (owner window + callback
    // message) for a RetroBar instance of this mod. Lives on this thread so
    // the query is answered by a thread that is never the taskbar thread
    // and that is joined before the mod image is unmapped.
    if (g_IsExplorerHost)
        CreateTrayInfoWindow();
    UINT uTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    BOOL trayAlreadyHooked = (G_hSubclassedToolbar != NULL) ||
                             (g_IsRetroBarHost && RetroBarTray::IsInterceptionInstalled());
    // Explorer: one-shot retry until the toolbar exists, then stop.
    // RetroBar: keep the timer running so the network icon is re-scanned
    // periodically (Explorer restarting or its taskbar coming up late would
    // otherwise leave the hook without a valid icon to match).
    UINT_PTR trayRetryTimer = trayAlreadyHooked
        ? (g_IsRetroBarHost ? SetTimer(NULL, 0, 3000, NULL) : 0)
        : SetTimer(NULL, 0, 1500, NULL);
    MSG msg = {0};
    PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE); // establish queue before publishing
    if (!InterlockedCompareExchange(&ctx->isUninitializing, 0, 0))
        InterlockedExchange(&g_uriDispatchThreadId, (LONG)GetCurrentThreadId());
    while (!InterlockedCompareExchange(&ctx->isUninitializing, 0, 0) &&
           GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (trayRetryTimer && msg.message == WM_TIMER && msg.wParam == trayRetryTimer) {
            if (g_IsRetroBarHost) {
                RetroBarTray::TickRefresh();
            } else if (ctx->isUninitializing || InstallTrayInterceptionInternal()) {
                KillTimer(NULL, trayRetryTimer);
                trayRetryTimer = 0;
            }
        }
        if (msg.message == WM_HOTKEY && msg.wParam == HOTKEY_ID && !ctx->isUninitializing) {
            // never let a toggle exception terminate this thread (the
            // flyout would stop responding to the hotkey and tray clicks).
            try {
                ToggleFlyoutWindow();
            } catch (...) {
                Wh_Log(L"HotkeyThreadProc: exception while toggling flyout, ignored");
            }
        }
        if (msg.message == WM_TOGGLE_FLYOUT_REQUEST && !ctx->isUninitializing) {
            Wh_Log(L"[NETWORK-IPC] request received pid=%lu tid=%lu command=%Id",
                   GetCurrentProcessId(), GetCurrentThreadId(), (INT_PTR)msg.wParam);
            // The RetroBar path posts an explicit show/hide (see
            // FLYOUT_CMD_*) computed from the flyout's real visibility at
            // click time; the hotkey and the Explorer path post a blind
            // toggle (wParam == FLYOUT_CMD_TOGGLE).
            try {
                if (msg.wParam == FLYOUT_CMD_SHOW)
                    ShowFlyoutWindow();
                else if (msg.wParam == FLYOUT_CMD_HIDE)
                    HideFlyoutWindow();
                else
                    ToggleFlyoutWindow();
            } catch (...) {
                Wh_Log(L"HotkeyThreadProc: exception while toggling flyout, ignored");
            }
        }
        // High Contrast toggled while the flyout is not yet open:
        // refresh the cache so the next paint uses the correct palette.
        if (msg.message == WM_SETTINGCHANGE && msg.wParam == SPI_SETHIGHCONTRAST) {
            RefreshHighContrastNow();
            if (g_hWndFlyout && IsWindow(g_hWndFlyout) && IsWindowVisible(g_hWndFlyout))
                InvalidateRect(g_hWndFlyout, NULL, TRUE);
        }
        if (msg.message == WM_UPDATE_HOTKEY && !ctx->isUninitializing)
            UpdateHotkeyRegistration(g_Settings.enableHotkey);
        if (msg.message == WM_UPDATE_REFRESH_TIMER && !ctx->isUninitializing) {
            if (SafeToAccessUI() && g_hWndFlyout) {
                if (g_RefreshTimer) {
                    KillTimer(g_hWndFlyout, g_RefreshTimer);
                    g_RefreshTimer = 0;
                }
                if (g_Settings.refreshInterval > 0) {
                    g_RefreshTimer = SetTimer(g_hWndFlyout, 1000, g_Settings.refreshInterval, NULL);
                }
            }
        }
        if (msg.message == uTaskbarCreated && !ctx->isUninitializing) {
            if (g_IsRetroBarHost) {
                // Explorer (re)started its taskbar: drop the cached network
                // icon and re-query immediately (bypassing the backoff); the
                // periodic timer keeps retrying if the Explorer instance is
                // not up yet.
                RetroBarTray::ClearCachedIcon();
                RetroBarTray::TickRefresh(/*force=*/TRUE);
                TranslateMessage(&msg); DispatchMessageW(&msg);
                continue;
            }
            InvalidateToolbarCache();
            g_pniduiBase = NULL;
            g_pniduiEnd  = NULL;
            if (G_hSubclassedToolbar) RemoveTrayInterception();
            // Use a one-shot timer instead of Sleep(1000) to keep the
            // message loop responsive to WM_QUIT during this wait
            // (important for the 3s SafeCleanup timeout).
            HANDLE timerEvent = CreateEventW(NULL, FALSE, FALSE, NULL);
            if (timerEvent) {
                // Use MsgWaitForMultipleObjects with a 1-second timeout
                // instead of Sleep, so WM_QUIT is still processed.
                MsgWaitForMultipleObjects(1, &timerEvent, FALSE, 1000, QS_ALLINPUT);
                CloseHandle(timerEvent);
            } else {
                Sleep(1000);
            }
            if (!InstallTrayInterceptionInternal() && !trayRetryTimer) {
                trayRetryTimer = SetTimer(NULL, 0, 1500, NULL);
            }
            UpdateHotkeyRegistration(g_Settings.enableHotkey);
        }
        if (g_CharmsPwPage && msg.message == WM_KEYDOWN && g_hWndFlyout &&
            (msg.hwnd == g_hWndFlyout || IsChild(g_hWndFlyout, msg.hwnd))) {
            if (msg.wParam == VK_ESCAPE) {
                CharmsLeavePasswordPage(g_hWndFlyout); continue;
            }
            if (msg.wParam == VK_RETURN && msg.hwnd == g_hWndCharmsPwEdit) {
                SendMessageW(g_hWndFlyout, WM_COMMAND,
                             MAKEWPARAM(IDC_CHARMS_CONNECT_BUTTON, BN_CLICKED), 0);
                continue;
            }
        }
        // The flyout is a normal window, not a dialog. Route Tab explicitly
        // so that the password reveal button is reachable without a mouse.
        if (g_CharmsPwPage && msg.message == WM_KEYDOWN && msg.wParam == VK_TAB) {
            HWND controls[] = { g_hWndCharmsPwEdit, g_hWndCharmsReveal,
                                g_hWndCharmsConnectBtn, g_hWndCharmsCancelBtn };
            int current = -1;
            for (int i = 0; i < (int)ARRAYSIZE(controls); i++)
                if (msg.hwnd == controls[i]) current = i;
            if (current >= 0) {
                int step = (GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1;
                for (int n = 1; n <= (int)ARRAYSIZE(controls); n++) {
                    int next = (current + step * n + (int)ARRAYSIZE(controls) * 2) % (int)ARRAYSIZE(controls);
                    if (controls[next] && IsWindowVisible(controls[next]) && IsWindowEnabled(controls[next])) {
                        SetFocus(controls[next]); break;
                    }
                }
                continue;
            }
        }
        TranslateMessage(&msg); DispatchMessageW(&msg);
    }
    InterlockedExchange(&g_uriDispatchThreadId, 0);
    if (trayRetryTimer) KillTimer(NULL, trayRetryTimer);
    UnregisterHotKey(NULL, HOTKEY_ID);
    DestroyTrayInfoWindow();
    if (g_pNLM) {
        g_pNLM->Release();
        g_pNLM = NULL;
    }
    CoUninitialize();
    if (setThreadDpiContext && oldDpiContext) setThreadDpiContext(oldDpiContext);
    return 0;
}

// Called only after the owner thread has terminated: no other thread can
// register again. No callback-owned lock is held here. Microsoft documents
// that successful unregister waits for callbacks in progress and prevents
// subsequent notifications; successful close likewise waits and discards
// outstanding notifications. The counter is an extra invariant/diagnostic,
// not the barrier (a callback may be dispatched but not have entered yet).
static void RundownWlanNotifications(ModContext* ctx) {
    HANDLE handle = ctx->hWlanClient;
    if (!handle) return;
    for (;;) {
        DWORD unreg = WlanRegisterNotification(handle, WLAN_NOTIFICATION_SOURCE_NONE,
                                                TRUE, NULL, NULL, NULL, NULL);
        if (unreg == ERROR_SUCCESS) {
            LONG remaining = InterlockedCompareExchange(&g_wlanCallbacksInFlight, 0, 0);
            if (remaining) {
                Wh_Log(L"WLAN rundown: waiting for %ld active callbacks", remaining);
                while (InterlockedCompareExchange(&g_wlanCallbacksInFlight, 0, 0)) Sleep(10);
            }
            DWORD closed = WlanCloseHandle(handle, NULL);
            if (closed != ERROR_SUCCESS)
                Wh_Log(L"WLAN rundown: unregistered but handle close failed: %lu", closed);
            ctx->hWlanClient = NULL;
            return;
        }
        Wh_Log(L"WLAN rundown: unregister failed: %lu; trying close", unreg);
        DWORD closed = WlanCloseHandle(handle, NULL);
        if (closed == ERROR_SUCCESS) {
            while (InterlockedCompareExchange(&g_wlanCallbacksInFlight, 0, 0)) Sleep(10);
            ctx->hWlanClient = NULL;
            return;
        }
        // Neither operation established that callbacks cannot still start.
        // Fail closed: returning here would let Windhawk unmap this callback.
        Wh_Log(L"WLAN rundown: close failed: %lu; retaining state and retrying", closed);
        Sleep(1000);
    }
}

void SafeCleanup() {
    // g_Ctx.isUninitializing is set by Wh_ModUninit before this is called
    // (guarded there against re-entry); nothing else calls SafeCleanup, so
    // no additional guard is needed here.
    InterlockedExchange(&g_uriDispatchThreadId, 0);
    RemoveTrayInterception();
    if (g_Ctx.dwHotkeyThreadId) PostThreadMessageW(g_Ctx.dwHotkeyThreadId, WM_QUIT, 0, 0);
    if (g_Ctx.hHotkeyThread) {
        // Bounded waits here are unsafe: if the thread is still running
        // inside the mod image when Wh_ModUninit returns, Windhawk unmaps
        // the DLL out from under it and it executes unmapped code. Nothing
        // in HotkeyThreadProc can continue running while waiting for shutdown (the UI
        // re-posts WM_QUIT, and the WLAN/NLM calls are bounded), so wait
        // for real completion instead of falling through on a timeout.
        WaitForSingleObject(g_Ctx.hHotkeyThread, INFINITE);
        CloseHandle(g_Ctx.hHotkeyThread);
        g_Ctx.hHotkeyThread = NULL; g_Ctx.dwHotkeyThreadId = 0;
    }
    if (g_hWndFlyout && IsWindow(g_hWndFlyout)) {
        SendMessageW(g_hWndFlyout, WM_SAFE_CLOSE, 0, 0);
        for (int i = 0; i < 50 && IsWindow(g_hWndFlyout); i++) {
            MSG msg;
            while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
            // Wait briefly instead of a tight spin; still wakes immediately
            // on any new message so WM_SAFE_CLOSE's DestroyWindow is
            // processed as soon as it's posted.
            MsgWaitForMultipleObjects(0, NULL, FALSE, 10, QS_ALLINPUT);
        }
        if (IsWindow(g_hWndFlyout)) DestroyWindow(g_hWndFlyout);
    }
    {
        // AsyncConnectThreadProc can wait up to 10s on g_hConnectMutex before
        // doing anything, so any join timeout shorter than that (previously
        // 5s) is a guaranteed fall-through, not a rare race. Wait for real
        // completion instead: each thread is bounded, just not by 5s.
        // Join every tracked connect thread, not just the most recent one -
        // on rapid reconnects (A -> B -> C) more than one can still be
        // in flight, and all of them run code in the mod's image.
        std::vector<HANDLE> threads;
        EnterCriticalSection(&g_Ctx.csLock);
        threads.swap(g_connectThreads);
        LeaveCriticalSection(&g_Ctx.csLock);
        if (!threads.empty()) {
            Wh_Log(L"SafeCleanup: Waiting for %zu connect thread(s) to finish...", threads.size());
            for (HANDLE h : threads) {
                WaitForSingleObject(h, INFINITE);
                CloseHandle(h);
            }
            Wh_Log(L"SafeCleanup: Connect thread(s) finished");
        } else {
            Wh_Log(L"SafeCleanup: No pending connect thread");
        }
    }
    if (g_hProfileDialogThread) {
        DWORD tid = GetThreadId(g_hProfileDialogThread);
        // WlanUIEditProfile can spend time loading before it creates the
        // property-sheet windows, or it can have a nested modal open when the
        // first close arrives. Keep asking the thread's windows to close while
        // still preserving the important invariant: never return from uninit
        // while the thread can still be executing code in this mod image.
        while (WaitForSingleObject(g_hProfileDialogThread, 250) == WAIT_TIMEOUT) {
            if (tid) {
                EnumThreadWindows(tid, [](HWND h, LPARAM) WINAPI -> BOOL {
                    PostMessageW(h, WM_CLOSE, 0, 0);
                    return TRUE;
                }, 0);
            }
        }
        CloseHandle(g_hProfileDialogThread);
        g_hProfileDialogThread = NULL;
    }
    RundownWlanNotifications(&g_Ctx);
    ShutdownGdiPlusRendering();
    FreeSystemIcons();
    FreeGlobalFonts();
    g_hWndFlyout = g_hWndButtonConnect = g_hWndCheckboxConnect = NULL;
        g_hWndCharmsPwEdit = g_hWndCharmsConnectBtn = g_hWndCharmsCancelBtn = NULL;
        g_hWndCharmsReveal = NULL; g_passwordRevealed = false;
        g_CharmsExpandedRow = g_CharmsHoveredRow = -1;
        g_CharmsConnectHover = g_CharmsCancelHover = FALSE;
        if (g_hBrCharmsPwEdit) { DeleteObject(g_hBrCharmsPwEdit); g_hBrCharmsPwEdit = NULL; }
    g_dwFlyoutOwnerThreadId = 0;
    g_Initialized = FALSE;
}


// Optional native restoration is based on the ReplaceVan virtual read in
// Windows 8 Network Flyout Restorer by babamohammed2022 (GPL-3.0).
// There are no registry writes and no downloaded/hydrated DLLs in this mode.
using NativeRegGetValueW_t = LSTATUS (WINAPI*)(HKEY, LPCWSTR, LPCWSTR, DWORD,
                                               LPDWORD, PVOID, LPDWORD);
static NativeRegGetValueW_t g_originalNativeRegGetValueW = nullptr;
static volatile LONG g_nativeVirtualizationActive = 0;
static bool g_nativeOnly = false;
static bool g_requestedNative = false;
static const wchar_t kNativeNetworkKey[] =
    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Control Panel\\Settings\\Network";

static bool WantsNativeRestoration() {
    auto mode = WindhawkUtils::StringSetting::make(L"flyoutMode");
    // Existing saved "recreation" selections remain explicit; only a new
    // installation takes the automatic default. Unknown values fail safely.
    return mode.get() && (_wcsicmp(mode.get(), L"native") == 0 ||
                          _wcsicmp(mode.get(), L"auto") == 0);
}

static bool NativeComponentsAvailable() {
#ifndef _WIN64
    // The native Restorer path was designed for x86-64; leave x86 on recreation.
    return false;
#endif
    using RtlGetVersion_t = LONG (WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto getVersion = ntdll ? reinterpret_cast<RtlGetVersion_t>(
        GetProcAddress(ntdll, "RtlGetVersion")) : nullptr;
    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    // 25346 is the original Restorer's removal cutoff; this also excludes
    // 24H2 (26100+) and later. Do not rely on version manifest shims.
    if (!getVersion || getVersion(&version) != 0 || version.dwMajorVersion != 10 ||
        version.dwBuildNumber < 17763 || version.dwBuildNumber >= 25346) {
        Wh_Log(L"Native restoration unavailable for this Windows build");
        return false;
    }
    WCHAR path[MAX_PATH]{};
    UINT n = GetSystemDirectoryW(path, ARRAYSIZE(path));
    if (!n || n >= ARRAYSIZE(path)) return false;
    const wchar_t* files[] = {L"pnidui.dll", L"van.dll", L"wlanmm.dll",
        L"wlanconn.dll", L"dot3mm.dll", L"rasmm.dll", L"datusage.dll",
        L"SetProxyCredential.dll"};
    for (auto file : files) {
        WCHAR full[MAX_PATH]{};
        if (FAILED(StringCchPrintfW(full, ARRAYSIZE(full), L"%s\\%s", path, file)))
            return false;
        DWORD attr = GetFileAttributesW(full);
        if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY)) {
            Wh_Log(L"Native restoration unavailable: System32\\%s is missing", file);
            return false;
        }
    }
    WCHAR vanPath[MAX_PATH]{};
    if (FAILED(StringCchPrintfW(vanPath, ARRAYSIZE(vanPath), L"%s\\van.dll", path)))
        return false;
    HMODULE van = LoadLibraryExW(vanPath, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!van) return false;
    bool available = GetProcAddress(van, "ShowVAN") && GetProcAddress(van, "HideVAN");
    FreeLibrary(van);
    return available;
}

static LSTATUS WINAPI NativeRegGetValueW_Hook(HKEY key, LPCWSTR subkey,
        LPCWSTR value, DWORD flags, LPDWORD type, PVOID data, LPDWORD size) {
    if (InterlockedCompareExchange(&g_nativeVirtualizationActive, 0, 0) &&
        (key == HKEY_LOCAL_MACHINE || key == HKEY_CURRENT_USER) && subkey && value &&
        _wcsicmp(subkey, kNativeNetworkKey) == 0 && _wcsicmp(value, L"ReplaceVan") == 0) {
        DWORD types = flags & RRF_RT_ANY;
        if (types && (types & RRF_RT_REG_DWORD) != RRF_RT_REG_DWORD)
            return ERROR_UNSUPPORTED_TYPE;
        if (data && !size) return ERROR_INVALID_PARAMETER;
        if (type) *type = REG_DWORD;
        if (data && *size < sizeof(DWORD)) {
            *size = sizeof(DWORD);
            return ERROR_MORE_DATA;
        }
        if (data) { const DWORD replacement = 2; memcpy(data, &replacement, sizeof(replacement)); }
        if (size) *size = sizeof(DWORD);
        return ERROR_SUCCESS;
    }
    return g_originalNativeRegGetValueW(key, subkey, value, flags, type, data, size);
}

static bool InstallNativeReplaceVanHook() {
    HMODULE base = GetModuleHandleW(L"kernelbase.dll");
    HMODULE advapi = GetModuleHandleW(L"advapi32.dll");
    auto target = base ? GetProcAddress(base, "RegGetValueW") : nullptr;
    if (!target && advapi) target = GetProcAddress(advapi, "RegGetValueW");
    if (!target || !WindhawkUtils::SetFunctionHook(
            reinterpret_cast<NativeRegGetValueW_t>(target), NativeRegGetValueW_Hook,
            &g_originalNativeRegGetValueW)) {
        Wh_Log(L"Native registry hook unavailable; using recreation");
        return false;
    }
    InterlockedExchange(&g_nativeVirtualizationActive, 1);
    return true;
}

// URI interception follows win7-network-flyout-recreation's ShellExecute
// approach (including lpParameters and whitespace/quotes). Hooks only affect
// this process. A separate taskbar process needs a cooperating IPC path.
typedef HINSTANCE (WINAPI *AvailableShellExecuteW_t)(HWND, LPCWSTR, LPCWSTR,
                                                     LPCWSTR, LPCWSTR, INT);
typedef BOOL (WINAPI *AvailableShellExecuteExW_t)(SHELLEXECUTEINFOW*);
static AvailableShellExecuteW_t g_originalAvailableShellExecuteW = nullptr;
static AvailableShellExecuteExW_t g_originalAvailableShellExecuteExW = nullptr;

static bool IsAvailableNetworksUri(LPCWSTR value) {
    if (!value) return false;
    while (*value == L' ' || *value == L'\t' || *value == L'"') ++value;
    static constexpr wchar_t scheme[] = L"ms-availablenetworks:";
    // Include the colon: a different scheme with the same first 20 letters
    // must not be intercepted.
    return _wcsnicmp(value, scheme, ARRAYSIZE(scheme) - 1) == 0;
}
static bool IsAvailableNetworksOpen(LPCWSTR verb, LPCWSTR file, LPCWSTR params) {
    return (!verb || !*verb || _wcsicmp(verb, L"open") == 0) &&
           (IsAvailableNetworksUri(file) || IsAvailableNetworksUri(params));
}
static bool DispatchAvailableNetworks(const wchar_t* api) {
    if (!g_Settings.interceptNativeFlyout || g_nativeOnly || !g_IsExplorerHost) {
        Wh_Log(L"[NETWORK-URI] %s matched but interception is disabled or inactive; using original", api);
        return false;
    }
    DWORD tid = (DWORD)InterlockedCompareExchange(&g_uriDispatchThreadId, 0, 0);
    // Like Win7's path, marshal the toggle to the flyout owner thread.
    if (tid && PostThreadMessageW(tid, WM_TOGGLE_FLYOUT_REQUEST,
                                  FLYOUT_CMD_TOGGLE, 0)) {
        Wh_Log(L"[NETWORK-URI] %s queued toggle pid=%lu tid=%lu", api,
               GetCurrentProcessId(), tid);
        return true;
    }
    Wh_Log(L"[NETWORK-URI] %s flyout thread unavailable (tid=%lu error=%lu); using original",
           api, tid, tid ? GetLastError() : 0);
    return false;
}
static HINSTANCE WINAPI AvailableShellExecuteW_Hook(HWND hwnd, LPCWSTR verb,
        LPCWSTR file, LPCWSTR parameters, LPCWSTR directory, INT show) {
    if (IsAvailableNetworksOpen(verb, file, parameters) && DispatchAvailableNetworks(L"ShellExecuteW"))
        return reinterpret_cast<HINSTANCE>(static_cast<INT_PTR>(33));
    return g_originalAvailableShellExecuteW(hwnd, verb, file, parameters, directory, show);
}
static BOOL WINAPI AvailableShellExecuteExW_Hook(SHELLEXECUTEINFOW* info) {
    // Keep PIDL and class overrides with the shell; don't fake an unsupported
    // execution. Populate documented outputs if we actually take the call.
    if (info && info->cbSize == sizeof(*info) &&
        !(info->fMask & (SEE_MASK_IDLIST | SEE_MASK_CLASSNAME | SEE_MASK_CLASSKEY)) &&
        IsAvailableNetworksOpen(info->lpVerb, info->lpFile, info->lpParameters) &&
        DispatchAvailableNetworks(L"ShellExecuteExW")) {
        info->hInstApp = reinterpret_cast<HINSTANCE>(static_cast<INT_PTR>(33));
        if (info->fMask & SEE_MASK_NOCLOSEPROCESS) info->hProcess = NULL;
        return TRUE;
    }
    return g_originalAvailableShellExecuteExW(info);
}
static void InstallAvailableNetworksHooks() {
    if (!g_IsExplorerHost) return;
    HMODULE shell = GetModuleHandleW(L"shell32.dll");
    auto exec = shell ? reinterpret_cast<AvailableShellExecuteW_t>(GetProcAddress(shell, "ShellExecuteW")) : nullptr;
    auto execEx = shell ? reinterpret_cast<AvailableShellExecuteExW_t>(GetProcAddress(shell, "ShellExecuteExW")) : nullptr;
    BOOL w = exec && WindhawkUtils::SetFunctionHook(exec, AvailableShellExecuteW_Hook,
                                                    &g_originalAvailableShellExecuteW);
    BOOL ex = execEx && WindhawkUtils::SetFunctionHook(execEx, AvailableShellExecuteExW_Hook,
                                                        &g_originalAvailableShellExecuteExW);
    // Hooks queued here are applied by Windhawk after Wh_ModInit returns.
    Wh_Log(L"[NETWORK-URI] hook registration queued pid=%lu W=%d ExW=%d enabled=%d",
           GetCurrentProcessId(), w, ex, g_Settings.interceptNativeFlyout);
}

BOOL Wh_ModInit() {
    Wh_Log(L"=== Wh_ModInit ===");
    DetectWindowsVersion();
    g_IsExplorerHost = IsExplorerProcess();
    g_IsRetroBarHost = (!g_IsExplorerHost && IsRetroBarProcess());
    g_requestedNative = WantsNativeRestoration();
    if (g_requestedNative && NativeComponentsAvailable()) {
        // RetroBar forwards the original tray action to Explorer; it must not
        // intercept it with the recreation when native restoration is active.
        if ((g_IsExplorerHost && InstallNativeReplaceVanHook()) || g_IsRetroBarHost) {
            g_nativeOnly = true;
            Wh_Log(L"Native restoration selected; recreation interception disabled");
            return TRUE;
        }
    }
    if (g_requestedNative) Wh_Log(L"Falling back to recreated flyout");
    LoadSettings();
    DetermineLocale();

    ZeroMemory(&g_Ctx, sizeof(g_Ctx));
    InitializeCriticalSection(&g_Ctx.csLock);
    InitializeCriticalSection(&g_retrobarAnchorLock);
    g_retrobarAnchorLockInit = TRUE;
    InitializeCriticalSection(&g_toolbarCacheLock);

    if (g_IsExplorerHost)
        DarkContextMenu::Init();
    g_hConnectMutex.reset(CreateMutexW(NULL, FALSE, L"Local\\Win7NetFlyout_ConnectMutex"));
    g_uTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    InitGdiPlusRendering();
    InitGlobalFonts();
    InitRefreshButtonRect();
    RecalcArrowRect();
    InstallTrayInterceptionInternal();
    // Priming of Ethernet/registry state and the Home/Public/Work category is
    // done on the hotkey thread (right after CoInitializeEx), not here: this
    // is the Windhawk init thread, which has no COM apartment, so calling
    // RefreshNetworkData(TRUE) here would silently no-op the NLM half of the
    // detection (CO_E_NOTINITIALIZED) while still paying the synchronous
    // GetAdaptersAddresses + registry enumeration cost during explorer
    // startup, and risks creating g_pNLM in the wrong apartment.
    g_Ctx.hHotkeyThread = CreateThread(NULL, 0, HotkeyThreadProc, &g_Ctx, 0, &g_Ctx.dwHotkeyThreadId);
    if (!g_Ctx.hHotkeyThread) {
        // Per the Windhawk mod lifetime contract, returning FALSE here means
        // Wh_ModUninit is never called - so everything installed above
        // (tray subclass, GDI+, icons, fonts, DarkContextMenu) must be
        // undone right here, or it stays live in explorer.exe pointing into
        // a mod image that's about to be unmapped. The tray interception
        // does not depend on the hotkey thread, so this path should be
        // rare, but must still be safe.
        RemoveTrayInterception();
        ShutdownGdiPlusRendering();
        FreeSystemIcons();
        FreeGlobalFonts();
        if (g_IsExplorerHost)
            DarkContextMenu::Uninit();
        if (g_retrobarAnchorLockInit)
            DeleteCriticalSection(&g_retrobarAnchorLock);
        DeleteCriticalSection(&g_toolbarCacheLock);
        DeleteCriticalSection(&g_Ctx.csLock);
        return FALSE;
    }
    InstallAvailableNetworksHooks();
    g_Initialized = TRUE;
    return TRUE;
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    if (WantsNativeRestoration() != g_requestedNative) {
        *bReload = TRUE;
        return TRUE;
    }
    if (g_nativeOnly) return TRUE;
    BOOL oldRoundedCorners = g_Settings.useRoundedCorners;
    int  oldTheme          = g_Settings.theme;

    LoadSettings();
    DetermineLocale();

    // The Charms background mode/custom color may have changed (and the
    // accent itself too): drop the cached accent and refresh an open pane.
    CharmsAccentColorInvalidate();
    if (g_hWndFlyout && IsWindow(g_hWndFlyout)) CharmsEnsureLayered(g_hWndFlyout);
    if (g_hWndFlyout && IsWindowVisible(g_hWndFlyout))
        InvalidateRect(g_hWndFlyout, NULL, FALSE);

    BOOL needRecreate = (oldRoundedCorners != g_Settings.useRoundedCorners)
                     || (oldTheme          != g_Settings.theme);

    // Update hotkey registration when the setting changes. This must not
    // depend on the flyout window existing: refCount (and therefore
    // SafeToAccessUI()) is only incremented in the flyout's WM_CREATE, so on
    // a fresh session - where the user is enabling the hotkey specifically
    // in order to open the flyout for the first time - the guard below would
    // never be true and the hotkey would silently stay unregistered. Posted
    // unconditionally, before the needRecreate early return below, so
    // saving the hotkey setting together with an unrelated setting like
    // theme or rounded corners (or with no flyout open at all) doesn't
    // silently drop it.
    if (g_Ctx.dwHotkeyThreadId)
        PostThreadMessageW(g_Ctx.dwHotkeyThreadId, WM_UPDATE_HOTKEY, 0, 0);

    if (needRecreate) {
        if (g_hWndFlyout && IsWindow(g_hWndFlyout)) {
            BOOL wasVisible = IsWindowVisible(g_hWndFlyout);
            SendMessageW(g_hWndFlyout, WM_SAFE_CLOSE, 0, 0);
            if (wasVisible) ToggleFlyoutWindow();
        }
        return TRUE;
    }

    if (SafeToAccessUI() && g_hWndFlyout) {
        if (g_dwFlyoutOwnerThreadId) {
            PostThreadMessageW(g_dwFlyoutOwnerThreadId, WM_UPDATE_REFRESH_TIMER, 0, 0);
        }
        // Re-prime the category on any settings change (e.g. enabling
        // "useNetworkLocationIcons"), marshaled to the flyout thread (which
        // owns g_pNLM and all the shared network state) via a force flag on
        // WM_REFRESH_DATA, instead of calling RefreshNetworkData() directly
        // from this (Windhawk callback) thread.
        PostMessageW(g_hWndFlyout, WM_REFRESH_DATA, /*forceDetection=*/TRUE, 0);
        InvalidateRect(g_hWndFlyout, NULL, TRUE);
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (g_nativeOnly) {
        InterlockedExchange(&g_nativeVirtualizationActive, 0);
        return;
    }
    // Guards against Wh_ModUninit itself being re-entered/called twice.
    // SafeCleanup() used to double as this guard via g_Ctx.isUninitializing,
    // but that flag is now set unconditionally at the very top of this
    // function (see below), so SafeCleanup() no longer needs, or performs,
    // its own check-and-bail on it.
    static volatile LONG s_modUninitEntered = 0;
    if (InterlockedExchange(&s_modUninitEntered, 1L)) return;

    InterlockedExchange(&g_Ctx.isUninitializing, 1L);
    SafeCleanup();
    DeleteCriticalSection(&g_Ctx.csLock);
    // DarkContextMenu only hooks menus that the mod itself uses in the
    // Explorer host; in RetroBar it was never initialized.
    if (g_IsExplorerHost)
        DarkContextMenu::Uninit();
    if (g_retrobarAnchorLockInit) {
        DeleteCriticalSection(&g_retrobarAnchorLock);
        g_retrobarAnchorLockInit = FALSE;
    }
    DeleteCriticalSection(&g_toolbarCacheLock);
    if (g_trayInfoClassRegistered) {
        // The window itself was destroyed by the hotkey thread before
        // SafeCleanup() joined it above.
        if (UnregisterClassW(kTrayInfoClassName, HINST_THISCOMPONENT)) {
            g_trayInfoClassRegistered = false;
        } else {
            Wh_Log(L"UnregisterClassW(%s) failed (%lu)", kTrayInfoClassName, GetLastError());
        }
    }
    if (g_flyoutClassRegistered) {
        if (UnregisterClassW(L"Win7NetworkFlyoutSafe", HINST_THISCOMPONENT)) {
            g_flyoutClassRegistered = false;
        } else {
            Wh_Log(L"UnregisterClassW(Win7NetworkFlyoutSafe) failed (%lu)", GetLastError());
        }
    }
    FreeCachedThemeBrushes();
}
