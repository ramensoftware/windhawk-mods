// ==WindhawkMod==
// @id              timetrack
// @name            TimeTrack
// @description     Finally see which apps eat your day. A lightweight, private screen time tracker with 5-week trends
// @version         1.4
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/TimeTrack
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -ld2d1 -ldwmapi -ldwrite -lgdi32 -lole32 -lshell32 -luser32 -luuid -lversion -lwindowscodecs -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
A native, clutter-free screen time dashboard crafted for clean Windows
setups. Click the TimeTrack icon on your taskbar to glide open an Obsidian
dark or crisp light flyout showing where your day went, how today compares
to yesterday, and which apps pull the most focus.

![TimeTrack Obsidian and Jade Dashboard](https://raw.githubusercontent.com/Dev-StudioCode/TimeTrack/main/preview.png)

**Pure Native C++23 & Direct2D** · **No Electron or WebView2** · **Zero `explorer.exe` Injection** · **100% Offline**

### Why You Will Love It
* **Instant Taskbar Insights:** One click shows today's screen time, PC unlocks,
  and how you are pacing compared to yesterday.
* **Built for Custom & Glass Themes:** Auto-matches Windows Dark (`Obsidian &
  Jade`) or Light (`Sage Pearl`) so it blends cleanly into translucent and
  minimal taskbar setups.
* **Focus Split Ring (Optional Daily Goals):** See top-app concentration at a
  glance with zero nagging, or set a daily target in Settings for subtle goal
  pacing.
* **5-Week Sliding Activity Trends:** View the last 7 days or slide across
  up to 5 weeks (35 rolling days) of active history via the `<` / `>` arrows,
  horizontal drag, trackpad swipe, or mouse wheel, and click any day bar to
  inspect that day's full app breakdown.
* **Real App Icons & Non-Blocking Startup:** Resolves app icons and
  friendly names incrementally, with aligned tabular timestamps, `<1%` tags,
  mouse-wheel or click-and-drag scrolling, and hover tooltips for app open
  counts.
* **Smart Away Detection:** Automatically pauses when you step away, lock your
  PC (`Win + L`), or sleep, while filtering out background overlays.
* **Right-Click Controls & First-Run Guide:** Two quick overlay hints on first
  launch show how to scroll apps, open your local data folder, or reset stats
  with a right-click.

### Settings

| Setting | Default | Description |
| :--- | :--- | :--- |
| **Daily screen time goal (minutes)** | `0` (Off) | Shows your top-app focus split when `0`; set a target (e.g. `240` for 4h) to track daily goal progress. |
| **Dashboard appearance** | `Auto` | Match Windows (`Auto`), `Dark (Obsidian & Jade)`, or `Light (Sage Pearl)`. |
| **Pause when away (seconds)** | `120` | Stops counting after mouse/keyboard inactivity (`5-86400`). |
| **Show taskbar icon** | `On` | Show or hide the TimeTrack tray icon. |
| **Pin icon to taskbar** | `On` | Auto-pins TimeTrack onto the Windows 11 taskbar independently of Windhawk's own icon (cleanly reverts on toggle-off, sign-out, or unload). |
| **Save frequency (seconds)** | `30` | How often usage stats flush atomically to disk (`5-3600`). |
| **Taskbar icon style** | `Clean White` | Choose `Clean White`, `Jade Horizon`, or `Monochrome Silver` for the tray icon (dashboard header keeps the Jade Horizon emblem). |
| **Timezone** | `System` | Time zone used for midnight rollover, history dates, and timestamps (`System` follows Windows; changing it may roll to another calendar day). |
| **History chart range** | `5 weeks / 35 days` | Show up to 5 weeks (35 rolling days) of active usage history with left/right sliding, or lock the chart to 7 days. |

> **Windows 11 Tray Tip:** **Pin icon to taskbar** is enabled by default. If your
> Windows build keeps it in the overflow chevron (`^`), drag it onto the taskbar
> or toggle it under **Settings > Personalization > Taskbar > Other system tray
> icons**.

### Under the Hood
* **Isolated Process, Zero Injection:** Runs inside `windhawk.exe` as a
  standalone tool mod without injecting into `explorer.exe` or other apps.
* **100% Offline & Per-User Protected Storage:** Zero network requests. Saves
  atomic, plain, script-friendly JSON snapshots (`timetrack_today.json`,
  midnight archival into `history/YYYY-MM-DD.json`, and `timetrack_prefs.json`)
  isolated per Windows user SID with ACLs restricted to that user, `SYSTEM`,
  and `Administrators`.
* **Reversible Registry Pinning (Windows 11):** When **Pin icon to taskbar** is
  on, writes `IsPromoted = 1` (`REG_DWORD`) under
  `HKCU\Control Panel\NotifyIconSettings\<entry>` matching TimeTrack's
  `IconGuid` only if unset, tracks ownership in `timetrack_prefs.json`, and
  deletes that value on toggle-off, sign-out, or mod unload. After an
  unexpected crash, the value stays until TimeTrack next unloads cleanly (or its
  next start, if the option is off).
* **Ultra-Light Native C++23:** Built directly on Win32, Direct2D, DirectWrite
  (`tabular-nums`), and WIC icons, releasing graphics surfaces whenever hidden.
  No Electron, no WebView2.

### More Mods by Dev-StudioCode
1. [Safe Audio & Headphone Volume Guard](https://windhawk.net/mods/audio-hardware-volume-preset)
2. [Remove Shortcut Arrow Icons](https://windhawk.net/mods/remove-shortcut-arrows)
3. [Virtual Desktop Wallpaper Switch](https://windhawk.net/mods/virtual-desktop-wallpaper-switch)
4. [Edge No Bleed](https://windhawk.net/mods/edge-no-bleed)
5. [Bluetooth Auto Toggle](https://windhawk.net/mods/bluetooth-auto-toggle)
6. [Bluetooth No Sleep](https://windhawk.net/mods/bluetooth-no-sleep)
7. [Voicemeeter Auto Output Select](https://windhawk.net/mods/voicemeeter-auto-output-select)
8. [ZoneShift - Per-App Timezone Spoofer](https://windhawk.net/mods/zoneshift)

---

Source Code & Support: [GitHub Repository](https://github.com/Dev-StudioCode/TimeTrack)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dailyGoalMinutes: 0
  $name: 'Daily screen time goal (minutes)'
  $description: 'Set an optional daily target in minutes (0 keeps goals off and shows your top-app focus split; try 240 for a 4-hour goal).'
- themeMode: auto
  $name: 'Dashboard appearance'
  $description: 'Choose the visual theme for your taskbar dashboard.'
  $options:
    - auto: 'Match Windows theme (Auto)'
    - dark: 'Dark (Obsidian & Jade)'
    - light: 'Light (Sage Pearl)'
- idleThresholdSeconds: 120
  $name: 'Pause when away (seconds)'
  $description: 'Stop counting screen time after this many seconds without mouse or keyboard activity (5 to 86400).'
- showTrayIcon: true
  $name: 'Show taskbar icon'
  $description: 'Keep the TimeTrack icon visible on your Windows taskbar.'
- pinToTaskbar: true
  $name: 'Pin icon to taskbar'
  $description: 'Pin TimeTrack onto the Windows 11 taskbar by writing IsPromoted=1 under HKCU\Control Panel\NotifyIconSettings for its tray GUID when unset (reverted on toggle-off, sign-out, or unload; after a crash, cleaned on next unload or start when off).'
- saveIntervalSeconds: 30
  $name: 'Save frequency (seconds)'
  $description: 'How often your daily usage stats are saved locally (5 to 3600).'
- iconStyle: white
  $name: 'Taskbar icon style'
  $description: 'Choose the logo shown on your Windows taskbar (your dashboard header always keeps the Jade Horizon emblem).'
  $options:
    - white: 'Clean White (Default)'
    - jade: 'Jade Horizon'
    - monochrome: 'Monochrome Silver'
- timezone: system
  $name: 'Timezone'
  $description: 'Time zone used for daily rollover, history dates, and timestamps (System follows Windows; changing the zone may switch to that day''s stats immediately).'
  $options:
    - system: 'System Timezone (Default)'
    - UTC: 'UTC (UTC+00:00)'
    - Pacific Standard Time: 'US Pacific - Los Angeles (UTC-08:00 / -07:00)'
    - Mountain Standard Time: 'US Mountain - Denver (UTC-07:00 / -06:00)'
    - Central Standard Time: 'US Central - Chicago (UTC-06:00 / -05:00)'
    - Eastern Standard Time: 'US Eastern - New York (UTC-05:00 / -04:00)'
    - SA Eastern Standard Time: 'Sao Paulo / Buenos Aires (UTC-03:00)'
    - GMT Standard Time: 'London, UK (GMT / BST)'
    - W. Europe Standard Time: 'Central Europe - Berlin, Paris (CET / CEST)'
    - South Africa Standard Time: 'Johannesburg / Cairo (UTC+02:00)'
    - Arabian Standard Time: 'Dubai, UAE (UTC+04:00)'
    - India Standard Time: 'India - IST (UTC+05:30)'
    - Singapore Standard Time: 'Singapore (UTC+08:00)'
    - China Standard Time: 'Beijing, Shanghai (UTC+08:00)'
    - Tokyo Standard Time: 'Tokyo, Japan (UTC+09:00)'
    - Korea Standard Time: 'Seoul, South Korea (UTC+09:00)'
    - AUS Eastern Standard Time: 'Sydney, Australia (AEST / AEDT)'
    - New Zealand Standard Time: 'Auckland, New Zealand (NZST / NZDT)'
- historyRange: 5w
  $name: 'History chart range'
  $description: 'Show up to 5 weeks (35 rolling days) of active usage history so you can slide past the last 7 days, or lock the chart to 7 days.'
  $options:
    - 5w: '5 weeks / 35 days (Default)'
    - 1w: '1 week / 7 days'
*/
// ==/WindhawkModSettings==

// clang-format off
#include <windows.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <objbase.h>
#include <sddl.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <strsafe.h>
#include <tlhelp32.h>
#include <wincodec.h>
#include <wtsapi32.h>
// clang-format on

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Constants & Message IDs
// ---------------------------------------------------------------------------
constexpr UINT WM_TRAYICON = WM_USER + 101;
constexpr UINT WM_APP_STOP = WM_APP + 1;
constexpr UINT kTrayIconId = 0x5454;

constexpr UINT_PTR ID_MENU_OPEN_FOLDER = 2003;
constexpr UINT_PTR ID_MENU_RESET_CONFIRM = 2004;
constexpr UINT_PTR kTimerResolveMeta = 1;

// Separate tray GUID isolates TimeTrack from Windhawk's own tray icon.
constexpr GUID kTimeTrackTrayGuid = {
    0x7B4E91C2,
    0x3D5A,
    0x4E8F,
    {0xA1, 0x9C, 0x2F, 0x6B, 0x84, 0x10, 0xD3, 0x57}};

// 40x40 TimeTrack Logo 2 PNG (Base64)
constexpr char kTimeTrackLogoB64[] =
    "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";

// 40x40 TimeTrack Monochrome Logo PNG (Base64)
constexpr char kTimeTrackMonoLogoB64[] =
    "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";

// 40x40 TimeTrack White Logo PNG (Base64)
constexpr char kTimeTrackWhiteLogoB64[] =
    "iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAK+ElEQVR42u1YaWxU1xW+b/bdy9gD3sDYYFQINbhQ"
    "ljQopkRCpKSkCaVtqKLQRKSNKGrV5k/U0oVKRPlFVShETVoFUSUuFSlLCm1SB5ANKTYOZjE43scznn3ft9vvXM84"
    "jmPApIn6o7nS07x5y7nnnnO+7zv3Mfb5+Hz8b4c0k4dyuZxJkqQyzrkaf0M4d+DI3stEeFcei8Vmy+VyE87TGo3G"
    "DRvBT+xgLhy2ZNTqJ3gutymbyy2Gk6UwqMCtuFySbHKlsh2T/Vkmk5250wTpdPwhxhRP4HQNZquSMUmH8yxnzI/f"
    "Htg9kU6nj+j1evuMV4uV/iSZSLg5jRzn8XicB4NB7nK5eCwe4zDICyOTybRGIpGmqTbC4fCSbCbzTz5l4DrPTHqf"
    "Rjab9SUSiRfu6lhvb68pGo2eopci4Qj3+Xzc7/fzQDAgzh1jYzwUCgln6TeMgwYcTuDatg8XGN6Ca1G6l0wmeCqV"
    "FEcmkxZ2aJG5bAaOZZCg7ISjyWTy7ZGRkdJpncMNbSAUaKcHfT4/t9vsiJiTIzoUpfFg5nLiN5VK8TCuO5wO7sWE"
    "MExR4KOjo1vh+ObCc5FImHu9XiwgxW834nA2hAUXBmx3OJ1Ow8dqEM4cLi+3bINBhloT14xGIwsGggxR7EimEl2S"
    "JIvizhyD0bi6qqqqIpVOs1QyybKZLEskE8KYuaxMvI9oiV+lUsnkcgXsu5xwvp1iIXGuU2k0y8zm0uU6nR4g/BBv"
    "MpmcId1HtVrtlomLdrt9I63aj8h5PR6RBopaX9/Ae21nz66dGu29e/cWvf/++z92OJzwK8kHBwd5f18/Uh7mKJGJ"
    "g0YwEEj13rz5/IEDB0qm2jl37tz9dputfTw7WZHywsBiHp140OEY60AkkCIrd7ldPEvO9fb9fcuiRao71SxN0NfX"
    "Zx2xjohS8GBxLieAFIvxDCZD6sYuXbr04F1KXzE0NPi3POAAolAh9Vd3794to9pbQcjyej3cZhsVALChmA4fPmya"
    "CeKvX+/+IRmkiHl9XnFQTZLD77S+89Pb8KoapbTP5RrbSv/hiA4VMEggCsHBAnCQyQeY1Wr9BaWXAOHxuAWFXOu+"
    "tnMmzqGu1qKoPRSxYCgojBMlEcDOnz/PP/jgAw/sr5v8Du5vQCm9NzQwsAdloi9c7+7u3l5IdYGGgsHAi0S8yzLp"
    "DKheYnKZgrnd7mQkFjk2nUMOh+MJi8VyGeTcgwis1ul0pyQmGRAxwE1iOq2GBQIBdvPWLVZSXMzKysrMKqXyBFK/"
    "zmw2X8Fz+wP+wJeioejO+oX15yfbRtJO1NRUR4uLS/Q8DxqAskkGzyozWUIcY0qVkhBlXbVq1ehtCFyPsB8Gpbyk"
    "UCiOQ0kM4UiYhAzOaRmczly9ejU9u2I2K7eUM0SXyRUKnd6gfysY9LfB0cgbLW+snOocjY0bN7phd3AcyhP6WKFA"
    "4JS4wZIwplSrGBjstvJXV1f38rvvvmv94pIlb2Fi0EFcLEylVrNoJJqz2WwPI4LpBQsWnDEYDEpkiSiDjlJQlR4L"
    "3Lpr167kHfSa6pPF8Y5Bj+RKXCXjWR6hG2B6hsJmep2+tr29/cvTGUCEFi9duvSQz+8HOK4zm80OnlPBDsv23Ox5"
    "ZMWKFf94/PHHW23DtkfUqnECGBgYoPSxiooK9eLFiy8gA43T2T516tQStVq9EIugxTIKGtwKK5CGQXQW92PFDLrL"
    "YFheUlLyJxjdXF1d3TtR3OHwV4GtIyDYWUVFRQwpZpiM3bh+g82ePYtj8i1+j0cNcpbLVaqtLrc7MGq1miyWWbKS"
    "0pLxElIqy1C3b6fj8W1KrXaiyRgeHq6H6qBhMCgBEFZaWirsI6uDCqCqDWHdBiBTjKnOSEG+ALrpBChOYkKXJJfu"
    "A67WSTKJUfRkmA1FL5Tm4sWLT/r8vpv19fV/nT9//pM04a1bt3qvXLnSBJCsQC2+oQV4YrE4CwVDTKfXleUk6TSy"
    "9S8wxjVEqhwM8jU4ZUyjzLI8J+yLoMTibVJra2t1Xd28fqPBqKI6JL2SSTKiEKykhBUBjbks6iIeYzmhjRKjCekX"
    "JP2Dpqam34/z4fWVJpPxIq3c5bKvbWxcLoDQ2dX5VMOChleVCiVRjLAvCcTrIGsyyKiPOZxONrdmDgEKcEMWUdOx"
    "aCyLyDYIV69du/bawoUN3/V4vHl4jxes3T7GkBKqS7wsF4fJaGKQN9Y/0P/c8uXLD0yuo2PHjj1APePmzZtbJ1+/"
    "fOny9+oX1P3BaDIx8KXQbqiGqHlIGpszp0Y4DICK59EbkoD8Ze7cud8UFxDF2uHhoRh0k/f393PryAgkz82h0fxy"
    "ZycfHBgUrRWR8MjwyCDS+vVpEKhEqZjpoPOp9y9cuLARKO8jOUOvSZ0Pv9zVxd3oMeMgetL/MbRzdB+IT3Z2ds7/"
    "iAFMup0kjxSFHrTjoAbVif8dHR1D3Vevvom6em7fvn0fkUA0ChoQ8C9Ru32o2wwdsVh0APX1Gzikm/wsJM0AxXi2"
    "p+fGsa6uriFqxUgSC/1lNBIRCoJy+f60PARh/xXJlhsNg33Mzm2IYAAShtV1tLS0fKxxQITLoTrvjfd+EdEb0hHJ"
    "dzLgv070drOnvte6e7cCDv07Ac0WDTEyF8k7B4DtvaO+IkovUcipGbWieRgeGRZtOlTgEoyWT3YuFAp2kVG0XYi0"
    "K98s+BB5tzhoYMHdYYdjVuE9RMvs83ovUqcNlhD6H8w3rOjo981o04QQ/xa0sdPtcbMsdBqbJlZUZGLRaGwIE76C"
    "lEqVlZXbi4uKa+HURGNK5AoQCslMAwRU82YwARY4gqbhFUhjFoDbbjKZ6rA4plAqBNFD39nQ0NChefPmPTvjXR3A"
    "chBO7ECKsDNLiwPCz0wgaUIj6SxaLMimJBxCB8xu3LjxI4AkBdLeT8/TM4RLA1BJ1EGNRCDgx3XYgtLQUVlRwRD9"
    "P6JD337P+2JM+KplluUpb55+iLfIKCLBJJxT5DQaNZzTsd6enl83Llv2c8F9nZ0vLFq0aA85iFSyPPlBqXJQhwSj"
    "7omiSw2Fy+k8Mn/+gm2feOMO4BwGy2/zeD1Mgb0FZJGpcWgQEa1OK0gc9fizxsbGPZPfg5PP19TUvEjPUjuWzjs7"
    "fg45gxIBxS14b+t//WUBPPl6eXn5VtQSHCMH1eNaiRk9Ds+jzQ81n57uvdOnTzdXV9ecRIp1tDEipYJCCIlE7R5b"
    "vXr1Y6JXu9N+YCYONjc3fxvdhhLF/Y1Rz6hIbRaRMxoNKmOJiTY30zpoKbc8BpRqsOdAWchEPMylZmYdtZ48ePDg"
    "lrs5N+MI5pVC1tbW9ibSvYnSTegjYFRVVbJUOnW0YlbFDtSoL/9sMch+P4DxHXCp2JJSisvKyiFv4TNNy5o2YZHp"
    "T+3jUWEc6jikXKVadbyqqnoDCFZEUg6woGuhpnQMDraKqORyD2p0uiraY2eRWuqUzGihoErvoMl4uKGhIfmpft2a"
    "PCB16vXr1r9VW1e7Dl8gCvFlWo2WobUXXQ6kTnTShfyVARDQ3nOgkw1r1qyJ38t88nt1EIWfBT0cBW+tqamZMw+f"
    "NUTnQyRN7VQiDhohws6TN8BFzp0Hqh/esGFD7F7nu2cHaZw9ezYNLny9tra2EohcRuQtsfE+TyYf50pCKu0voCCv"
    "HT9+/FvPPPNMjH1WHzDvNLD/XY8o7cD3l6/APwuZRESxQ8u1Yyd3aOXKlWc+8y+sMxm/a2kx3GexVNA5Om3H008/"
    "Hf6/+Ej9HyB3FhmEVP9IAAAAAElFTkSuQmCC";

constexpr DWORD kMaxJsonLoadBytes = 10 * 1024 * 1024;  // 10 MiB safety cap
constexpr size_t kMaxCachedIcons = 64;
constexpr WCHAR kTrayWndClass[] = L"TimeTrackTrayWndClass";
constexpr WCHAR kFlyoutWndClass[] = L"TimeTrackFlyoutWndClass";

// DWM attributes declared numerically for MinGW compatibility across SDKs.
constexpr DWORD kDwmwaUseImmersiveDarkMode = 20;
constexpr DWORD kDwmwaWindowCornerPreference = 33;
constexpr DWORD kDwmwaBorderColor = 34;
constexpr DWORD kDwmwcpRound = 2;

// Layout constants in DIPs (96-DPI logical pixels).
constexpr float kFlyoutWidthDip = 384.0f;
constexpr float kOuterPadDip = 16.0f;
constexpr float kCardGapDip = 10.0f;
constexpr float kCardPadDip = 14.0f;
constexpr float kCardRadiusDip = 12.0f;
constexpr float kHeaderHeightDip = 36.0f;
constexpr float kHeroCardHeightDip = 114.0f;
constexpr float kChartCardHeightDip = 118.0f;
constexpr float kAppRowHeightDip = 40.0f;
constexpr float kAppRowGapDip = 6.0f;
constexpr int kMaxVisibleAppRows = 5;
constexpr float kOnboardingCardHeightDip = 60.0f;

// ---------------------------------------------------------------------------
// Data Models
// ---------------------------------------------------------------------------
enum class ThemeMode {
    Auto,
    Dark,
    Light,
};

enum class IconStyle {
    White,
    Jade,
    Monochrome,
};

struct ModSettings {
    int idleThresholdSeconds = 120;
    int saveIntervalSeconds = 30;
    int dailyGoalMinutes = 0;
    ThemeMode themeMode = ThemeMode::Auto;
    IconStyle iconStyle = IconStyle::White;
    bool showTrayIcon = true;
    bool pinToTaskbar = true;
    int historyDays = 35;
    std::wstring timezone = L"system";
};

struct AppUsageRecord {
    std::wstring exeName;
    std::wstring exePath;
    uint32_t activeSeconds = 0;
    uint32_t focusCount = 0;
};

struct DailyStats {
    std::wstring dateString;  // YYYY-MM-DD
    uint32_t totalScreenTimeSeconds = 0;
    uint32_t unlockCount = 1;
    std::unordered_map<std::wstring, AppUsageRecord> apps;  // key: lower exe
};

struct DaySummary {
    std::wstring dateString;
    std::wstring shortLabel;  // M, T, W... or Today
    std::wstring fullLabel;   // Mon 12/21
    uint32_t totalSeconds = 0;
};

struct AppDisplayMeta {
    std::wstring friendlyName;
    std::wstring exePath;
    IWICBitmapSource* wicIcon = nullptr;
    bool nameAttempted = false;
    bool pathIconAttempted = false;
    bool hwndIconAttempted = false;
    bool pidScanAttempted = false;
};

struct ThemePalette {
    bool isDark = true;
    D2D1_COLOR_F canvas{};
    D2D1_COLOR_F card{};
    D2D1_COLOR_F cardBorder{};
    D2D1_COLOR_F cardBorderAccent{};
    D2D1_COLOR_F hoverBg{};
    D2D1_COLOR_F trackBg{};
    D2D1_COLOR_F textPrimary{};
    D2D1_COLOR_F textSecondary{};
    D2D1_COLOR_F textMuted{};
    D2D1_COLOR_F accentPrimary{};
    D2D1_COLOR_F accentMint{};
    D2D1_COLOR_F accentLime{};
    D2D1_COLOR_F accentForest{};
    D2D1_COLOR_F emerald{};
    D2D1_COLOR_F amber{};
    D2D1_COLOR_F coral{};
    D2D1_COLOR_F barMuted{};
    COLORREF dwmBorder = 0;
};

// ---------------------------------------------------------------------------
// Module State (worker-thread owned except g_trayHwndAtomic)
// ---------------------------------------------------------------------------
ModSettings g_settings;
DailyStats g_dailyStats;
constexpr int kHistoryWindowDays = 7;
constexpr int kMaxHistoryPastDays = 34;  // 34 past days + Today = 35 days (5 weeks)
constexpr int kTodayDayIndex = kMaxHistoryPastDays;
constexpr int kDefaultChartWindowStart =
    kMaxHistoryPastDays - (kHistoryWindowDays - 1);

DailyStats g_viewedDayStats;
std::array<DaySummary, kMaxHistoryPastDays> g_pastDays;
int g_historyWindowStartMin = kDefaultChartWindowStart;
int g_chartWindowStart = kDefaultChartWindowStart;
std::wstring g_currentActiveAppKey;
std::wstring g_currentActiveAppDisplay;
std::unordered_map<std::wstring, AppDisplayMeta> g_appMetaCache;
std::unordered_map<std::wstring, HWND> g_lastScanHwnds;

bool g_isUserIdle = false;
bool g_isSessionLocked = false;
bool g_isSystemSuspended = false;
bool g_statsDirty = false;
bool g_storageReady = false;

std::wstring g_storageDirectory;
std::wstring g_todayJsonPath;
std::wstring g_prefsJsonPath;
std::wstring g_historyDirectory;

bool g_onboardingDone = false;
bool g_promotedPinOwned = false;
int g_onboardingStep = 0;  // 0=off, 1=apps tip, 2=chart/tray tip

HANDLE g_stopEvent = nullptr;
HANDLE g_settingsChangedEvent = nullptr;
HANDLE g_workerThread = nullptr;
std::atomic<HWND> g_trayHwndAtomic{nullptr};

HWND g_trayHwnd = nullptr;
HWND g_flyoutHwnd = nullptr;
NOTIFYICONDATAW g_nid = {};
HICON g_trayIcon = nullptr;
bool g_ownsTrayIcon = false;
bool g_trayIconAdded = false;
bool g_trayHasGuid = false;
bool g_trayPinSyncDone = false;
int g_trayPinAttempts = 0;
bool g_settingsLoaded = false;
bool g_hasCustomTz = false;
DYNAMIC_TIME_ZONE_INFORMATION g_customDtzi = {};
TIME_ZONE_INFORMATION g_customTzi = {};
WORD g_customTziYear = 0;
bool g_wtsRegistered = false;
bool g_trayClassRegistered = false;
bool g_flyoutClassRegistered = false;
UINT g_msgTaskbarCreated = 0;
std::wstring g_lastTrayTip;

// Direct2D / DirectWrite / WIC resources
ID2D1Factory* g_d2dFactory = nullptr;
IDWriteFactory* g_dwriteFactory = nullptr;
IDWriteTypography* g_tabularTypography = nullptr;
IWICImagingFactory* g_wicFactory = nullptr;
IWICBitmapSource* g_headerLogoWicBitmap = nullptr;
IWICBitmapSource* g_trayLogoWicBitmap = nullptr;
IconStyle g_loadedTrayLogoStyle = IconStyle::White;
ID2D1HwndRenderTarget* g_renderTarget = nullptr;
ID2D1Bitmap* g_headerLogoBitmap = nullptr;
std::unordered_map<std::wstring, ID2D1Bitmap*> g_d2dIconCache;

IDWriteTextFormat* g_fmtTitle = nullptr;
IDWriteTextFormat* g_fmtSection = nullptr;
IDWriteTextFormat* g_fmtHeroValue = nullptr;
IDWriteTextFormat* g_fmtHeroSec = nullptr;
IDWriteTextFormat* g_fmtRingPct = nullptr;
IDWriteTextFormat* g_fmtBody = nullptr;
IDWriteTextFormat* g_fmtBodyBold = nullptr;
IDWriteTextFormat* g_fmtSmall = nullptr;
IDWriteTextFormat* g_fmtSmallRight = nullptr;
IDWriteTextFormat* g_fmtCenterSmall = nullptr;
IDWriteTextFormat* g_fmtGuideBody = nullptr;
UINT g_textFormatsDpi = 0;

// Flyout interaction state
float g_flyoutDpiScale = 1.0f;
bool g_flyoutVisible = false;
int g_appScrollOffset = 0;
int g_selectedDayIndex = kTodayDayIndex;  // 0..33 = g_pastDays, 34 = today
int g_hoveredBarIndex = -1;
int g_hoveredAppRow = -1;
bool g_hoverTodayBtn = false;
bool g_hoverFolderBtn = false;
bool g_hoverChartPrevBtn = false;
bool g_hoverChartNextBtn = false;
bool g_hoverGuideNextBtn = false;
bool g_hoverGuideSkipBtn = false;
bool g_isDraggingApps = false;
bool g_didDragScroll = false;
float g_dragStartY = 0.0f;
int g_dragStartOffset = 0;
bool g_isDraggingChart = false;
bool g_didDragChart = false;
float g_chartDragStartX = 0.0f;
int g_chartDragStartWindow = kDefaultChartWindowStart;
ULONGLONG g_lastDeactivateHideMs = 0;
ULONGLONG g_lastProcessScanMs = 0;
bool g_mouseTracking = false;
bool g_metaResolveTimerActive = false;

D2D1_RECT_F g_todayPillRect{};
D2D1_RECT_F g_folderBtnRect{};
D2D1_RECT_F g_chartCardRect{};
D2D1_RECT_F g_chartPrevBtnRect{};
D2D1_RECT_F g_chartNextBtnRect{};
D2D1_RECT_F g_appsListRect{};
D2D1_RECT_F g_guideNextBtnRect{};
D2D1_RECT_F g_guideSkipBtnRect{};
std::array<D2D1_RECT_F, kHistoryWindowDays> g_chartBarRects{};
int g_visibleAppRowsRendered = 0;
float g_chartSlotWidth = 46.0f;
int g_chartWheelAccum = 0;

// ---------------------------------------------------------------------------
// Utility Helpers
// ---------------------------------------------------------------------------
template <typename T>
void SafeRelease(T*& ptr) {
    if (ptr) {
        ptr->Release();
        ptr = nullptr;
    }
}

std::wstring ToLowerAscii(const std::wstring& input) {
    std::wstring out = input;
    for (WCHAR& ch : out) {
        ch = static_cast<WCHAR>(std::towlower(ch));
    }
    return out;
}

std::wstring StripExeExtension(const std::wstring& exeName) {
    size_t dot = exeName.rfind(L'.');
    if (dot != std::wstring::npos &&
        _wcsicmp(exeName.c_str() + dot, L".exe") == 0) {
        return exeName.substr(0, dot);
    }
    return exeName;
}

bool IsValidDateString(const std::wstring& s) {
    if (s.size() != 10) {
        return false;
    }
    for (size_t i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            if (s[i] != L'-') {
                return false;
            }
        } else if (s[i] < L'0' || s[i] > L'9') {
            return false;
        }
    }
    return true;
}

std::wstring FormatDateString(const SYSTEMTIME& st) {
    WCHAR buffer[32];
    StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%04u-%02u-%02u",
                     static_cast<unsigned>(st.wYear),
                     static_cast<unsigned>(st.wMonth),
                     static_cast<unsigned>(st.wDay));
    return std::wstring(buffer);
}

void ResolveCustomTimeZone(PCWSTR tzKey) {
    g_hasCustomTz = false;
    g_customDtzi = {};
    g_customTzi = {};
    g_customTziYear = 0;
    if (!tzKey || *tzKey == L'\0' || _wcsicmp(tzKey, L"system") == 0) {
        return;
    }
    DYNAMIC_TIME_ZONE_INFORMATION dtzi{};
    for (DWORD idx = 0;
         EnumDynamicTimeZoneInformation(idx, &dtzi) == ERROR_SUCCESS; ++idx) {
        if (_wcsicmp(dtzi.TimeZoneKeyName, tzKey) == 0) {
            g_customDtzi = dtzi;
            g_hasCustomTz = true;
            return;
        }
    }
    Wh_Log(L"Time zone '%s' not found, using system time zone", tzKey);
}

void GetConfiguredLocalTime(SYSTEMTIME* outSt) {
    if (g_hasCustomTz) {
        SYSTEMTIME utc{};
        GetSystemTime(&utc);
        if (g_customTziYear != utc.wYear &&
            GetTimeZoneInformationForYear(utc.wYear, &g_customDtzi,
                                          &g_customTzi)) {
            g_customTziYear = utc.wYear;
        }
        if (g_customTziYear == utc.wYear &&
            SystemTimeToTzSpecificLocalTime(&g_customTzi, &utc, outSt)) {
            return;
        }
    }
    GetLocalTime(outSt);
}

std::wstring GetCurrentDateString() {
    SYSTEMTIME st{};
    GetConfiguredLocalTime(&st);
    return FormatDateString(st);
}

std::wstring GetCurrentTimestampString() {
    SYSTEMTIME st{};
    GetConfiguredLocalTime(&st);
    WCHAR buffer[64];
    StringCchPrintfW(buffer, ARRAYSIZE(buffer),
                     L"%04u-%02u-%02u %02u:%02u:%02u",
                     static_cast<unsigned>(st.wYear),
                     static_cast<unsigned>(st.wMonth),
                     static_cast<unsigned>(st.wDay),
                     static_cast<unsigned>(st.wHour),
                     static_cast<unsigned>(st.wMinute),
                     static_cast<unsigned>(st.wSecond));
    return std::wstring(buffer);
}

std::wstring FormatDuration(uint32_t totalSeconds, bool includeSeconds = false) {
    uint32_t hours = totalSeconds / 3600;
    uint32_t minutes = (totalSeconds % 3600) / 60;
    uint32_t seconds = totalSeconds % 60;

    WCHAR buffer[64];
    if (hours > 0) {
        if (includeSeconds) {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%uh %um %us", hours,
                             minutes, seconds);
        } else {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%uh %um", hours,
                             minutes);
        }
    } else if (minutes > 0) {
        if (includeSeconds) {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%um %us", minutes,
                             seconds);
        } else {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%um", minutes);
        }
    } else {
        StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%us", seconds);
    }
    return std::wstring(buffer);
}

std::wstring TruncateWithEllipsis(const std::wstring& s, size_t maxChars) {
    if (s.size() <= maxChars || maxChars < 4) {
        return s;
    }
    return s.substr(0, maxChars - 3) + L"...";
}

D2D1_COLOR_F Rgba(uint8_t r, uint8_t g, uint8_t b, float a = 1.0f) {
    return D2D1_COLOR_F{r / 255.0f, g / 255.0f, b / 255.0f, a};
}

bool PointInRect(float x, float y, const D2D1_RECT_F& r) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

bool IsSystemDarkTheme() {
    DWORD value = 0;  // 0 = dark mode, 1 = light mode
    DWORD size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) == ERROR_SUCCESS) {
        return value == 0;
    }
    return true;
}

ThemePalette GetActivePalette() {
    bool useDark = true;
    if (g_settings.themeMode == ThemeMode::Dark) {
        useDark = true;
    } else if (g_settings.themeMode == ThemeMode::Light) {
        useDark = false;
    } else {
        useDark = IsSystemDarkTheme();
    }

    ThemePalette p;
    p.isDark = useDark;
    if (useDark) {
        // Obsidian + Jade Horizon dark tokens
        p.canvas = Rgba(0x00, 0x00, 0x00);
        p.card = Rgba(0x0D, 0x10, 0x0E);
        p.cardBorder = Rgba(0xFF, 0xFF, 0xFF, 0.07f);
        p.cardBorderAccent = Rgba(0xB7, 0xE5, 0xBA, 0.22f);
        p.hoverBg = Rgba(0x1C, 0x23, 0x1F);
        p.trackBg = Rgba(0x14, 0x19, 0x16);
        p.textPrimary = Rgba(0xF2, 0xF5, 0xF3);
        p.textSecondary = Rgba(0x8D, 0x9A, 0x93);
        p.textMuted = Rgba(0x75, 0x82, 0x7B);
        p.accentPrimary = Rgba(0x5C, 0xA8, 0x7C);
        p.accentMint = Rgba(0xB7, 0xE5, 0xBA);
        p.accentLime = Rgba(0x9A, 0xE6, 0x8A);
        p.accentForest = Rgba(0x28, 0x87, 0x60);
        p.emerald = Rgba(0x5C, 0xA8, 0x7C);
        p.amber = Rgba(0xD4, 0xA3, 0x59);
        p.coral = Rgba(0xC9, 0x6A, 0x62);
        p.barMuted = Rgba(0x3F, 0x4A, 0x44);
        p.dwmBorder = RGB(0x22, 0x29, 0x25);
    } else {
        // Refined Sage Pearl light tokens
        p.canvas = Rgba(0xF4, 0xF7, 0xF5);
        p.card = Rgba(0xFF, 0xFF, 0xFF);
        p.cardBorder = Rgba(0x0D, 0x10, 0x0E, 0.08f);
        p.cardBorderAccent = Rgba(0x28, 0x87, 0x60, 0.22f);
        p.hoverBg = Rgba(0xEB, 0xF1, 0xED);
        p.trackBg = Rgba(0xE4, 0xEB, 0xE6);
        p.textPrimary = Rgba(0x0D, 0x10, 0x0E);
        p.textSecondary = Rgba(0x46, 0x53, 0x4C);
        p.textMuted = Rgba(0x64, 0x72, 0x6B);
        p.accentPrimary = Rgba(0x28, 0x87, 0x60);
        p.accentMint = Rgba(0x1A, 0x51, 0x40);
        p.accentLime = Rgba(0x5C, 0xA8, 0x7C);
        p.accentForest = Rgba(0x1A, 0x51, 0x40);
        p.emerald = Rgba(0x28, 0x87, 0x60);
        p.amber = Rgba(0xB4, 0x7B, 0x2B);
        p.coral = Rgba(0xB8, 0x51, 0x49);
        p.barMuted = Rgba(0xC4, 0xD0, 0xC9);
        p.dwmBorder = RGB(0xC8, 0xD3, 0xCC);
    }
    return p;
}

D2D1_COLOR_F AppRankColor(size_t rank, const ThemePalette& pal) {
    if (pal.isDark) {
        switch (rank) {
            case 0:
                return pal.accentPrimary;
            case 1:
                return Rgba(0x45, 0x8D, 0x6A);
            case 2:
                return Rgba(0x36, 0x69, 0x53);
            case 3:
                return Rgba(0x4A, 0x55, 0x50);
            default:
                return Rgba(0x38, 0x42, 0x3D);
        }
    }
    switch (rank) {
        case 0:
            return pal.accentPrimary;
        case 1:
            return Rgba(0x5C, 0xA8, 0x7C);
        case 2:
            return Rgba(0x7B, 0xAD, 0x92);
        case 3:
            return Rgba(0x98, 0xA8, 0x9F);
        default:
            return Rgba(0xB0, 0xBD, 0xB6);
    }
}

// ---------------------------------------------------------------------------
// JSON Helpers
// ---------------------------------------------------------------------------
std::wstring EscapeJsonString(const std::wstring& input) {
    std::wstring out;
    out.reserve(input.size() + 8);
    for (WCHAR ch : input) {
        switch (ch) {
            case L'\"':
                out += L"\\\"";
                break;
            case L'\\':
                out += L"\\\\";
                break;
            case L'\b':
                out += L"\\b";
                break;
            case L'\f':
                out += L"\\f";
                break;
            case L'\n':
                out += L"\\n";
                break;
            case L'\r':
                out += L"\\r";
                break;
            case L'\t':
                out += L"\\t";
                break;
            default:
                if (ch < 32) {
                    WCHAR hexBuf[8];
                    StringCchPrintfW(hexBuf, ARRAYSIZE(hexBuf), L"\\u%04x",
                                     static_cast<unsigned>(ch));
                    out += hexBuf;
                } else {
                    out += ch;
                }
                break;
        }
    }
    return out;
}

bool ParseJsonStringAt(const std::wstring& json,
                       size_t quoteStart,
                       std::wstring& outValue,
                       size_t& outAfterQuote) {
    if (quoteStart >= json.size() || json[quoteStart] != L'\"') {
        return false;
    }
    outValue.clear();
    size_t i = quoteStart + 1;
    while (i < json.size()) {
        WCHAR ch = json[i];
        if (ch == L'\"') {
            outAfterQuote = i + 1;
            return true;
        }
        if (ch == L'\\') {
            ++i;
            if (i >= json.size()) {
                return false;
            }
            WCHAR esc = json[i];
            switch (esc) {
                case L'\"':
                    outValue += L'\"';
                    break;
                case L'\\':
                    outValue += L'\\';
                    break;
                case L'/':
                    outValue += L'/';
                    break;
                case L'b':
                    outValue += L'\b';
                    break;
                case L'f':
                    outValue += L'\f';
                    break;
                case L'n':
                    outValue += L'\n';
                    break;
                case L'r':
                    outValue += L'\r';
                    break;
                case L't':
                    outValue += L'\t';
                    break;
                case L'u':
                    if (i + 4 < json.size()) {
                        WCHAR hex[5] = {json[i + 1], json[i + 2], json[i + 3],
                                        json[i + 4], L'\0'};
                        outValue += static_cast<WCHAR>(
                            std::wcstoul(hex, nullptr, 16));
                        i += 4;
                    }
                    break;
                default:
                    outValue += esc;
                    break;
            }
        } else {
            outValue += ch;
        }
        ++i;
    }
    return false;
}

bool ParseUintFieldInRange(const std::wstring& json,
                           size_t rangeStart,
                           size_t rangeEnd,
                           const std::wstring& keyToken,
                           uint32_t& outValue) {
    size_t pos = json.find(keyToken, rangeStart);
    if (pos == std::wstring::npos || pos >= rangeEnd) {
        return false;
    }
    size_t valStart = pos + keyToken.size();
    while (valStart < rangeEnd &&
           (json[valStart] == L' ' || json[valStart] == L'\t')) {
        ++valStart;
    }
    if (valStart >= rangeEnd || json[valStart] < L'0' ||
        json[valStart] > L'9') {
        return false;
    }
    unsigned long parsed = std::wcstoul(json.c_str() + valStart, nullptr, 10);
    outValue = static_cast<uint32_t>(parsed);
    return true;
}

bool ReadUtf8FileText(const std::wstring& path, std::wstring& outText) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                               nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER fileSize64{};
    if (!GetFileSizeEx(hFile, &fileSize64) || fileSize64.QuadPart <= 0 ||
        fileSize64.QuadPart > kMaxJsonLoadBytes) {
        CloseHandle(hFile);
        return false;
    }

    DWORD fileSize = static_cast<DWORD>(fileSize64.QuadPart);
    std::string rawBytes(fileSize, '\0');
    DWORD bytesRead = 0;
    BOOL readOk = ReadFile(hFile, rawBytes.data(), fileSize, &bytesRead, nullptr);
    CloseHandle(hFile);

    if (!readOk || bytesRead == 0) {
        return false;
    }
    rawBytes.resize(bytesRead);

    int wideLen = MultiByteToWideChar(CP_UTF8, 0, rawBytes.data(),
                                      static_cast<int>(rawBytes.size()),
                                      nullptr, 0);
    if (wideLen <= 0) {
        return false;
    }

    outText.assign(static_cast<size_t>(wideLen), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, rawBytes.data(),
                        static_cast<int>(rawBytes.size()), outText.data(),
                        wideLen);
    return true;
}

// ---------------------------------------------------------------------------
// Per-User Storage Management & Persistence
// ---------------------------------------------------------------------------
std::wstring CurrentUserSid() {
    std::wstring result;
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        Wh_Log(L"OpenProcessToken failed, error %lu", GetLastError());
        return result;
    }

    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (size > 0) {
        std::vector<BYTE> buf(size);
        if (GetTokenInformation(token, TokenUser, buf.data(), size, &size)) {
            LPWSTR sid = nullptr;
            const auto* tokenUser =
                reinterpret_cast<const TOKEN_USER*>(buf.data());
            if (ConvertSidToStringSidW(tokenUser->User.Sid, &sid)) {
                result = sid;
                LocalFree(sid);
            } else {
                Wh_Log(L"ConvertSidToStringSidW failed, error %lu",
                       GetLastError());
            }
        } else {
            Wh_Log(L"GetTokenInformation failed, error %lu", GetLastError());
        }
    }

    CloseHandle(token);
    return result;
}

bool EnsureDirectory(const std::wstring& dir, PCWSTR sddl = nullptr) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, FALSE};
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (sddl && ConvertStringSecurityDescriptorToSecurityDescriptorW(
                    sddl, SDDL_REVISION_1, &sd, nullptr)) {
        sa.lpSecurityDescriptor = sd;
    } else if (sddl) {
        Wh_Log(L"Couldn't build folder permissions (error %lu); using default",
               GetLastError());
    }

    bool ok = CreateDirectoryW(dir.c_str(), sd ? &sa : nullptr) != FALSE ||
              GetLastError() == ERROR_ALREADY_EXISTS;
    if (!ok) {
        Wh_Log(L"CreateDirectoryW(%s) failed, error %lu", dir.c_str(),
               GetLastError());
    }
    if (sd) {
        LocalFree(sd);
    }
    return ok;
}

bool InitializeStoragePaths() {
    g_storageReady = false;
    g_storageDirectory.clear();
    g_todayJsonPath.clear();
    g_historyDirectory.clear();

    WCHAR basePath[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(basePath, ARRAYSIZE(basePath)) ||
        basePath[0] == L'\0') {
        Wh_Log(L"Wh_GetModStoragePath failed; tracking without persistence");
        return false;
    }

    std::wstring baseDir = basePath;
    if (!EnsureDirectory(baseDir)) {
        return false;
    }

    std::wstring sid = CurrentUserSid();
    if (sid.empty()) {
        Wh_Log(L"CurrentUserSid failed; tracking without persistence");
        return false;
    }

    std::wstring userDir = baseDir + L"\\" + sid;
    std::wstring sddl =
        L"D:P(A;OICI;FA;;;" + sid + L")(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)";
    if (!EnsureDirectory(userDir, sddl.c_str())) {
        return false;
    }

    std::wstring historyDir = userDir + L"\\history";
    if (!EnsureDirectory(historyDir)) {
        return false;
    }

    g_storageDirectory = userDir;
    g_todayJsonPath = userDir + L"\\timetrack_today.json";
    g_prefsJsonPath = userDir + L"\\timetrack_prefs.json";
    g_historyDirectory = historyDir;
    g_storageReady = true;
    return true;
}

bool SaveUserPrefs() {
    if (!g_storageReady || g_prefsJsonPath.empty()) {
        return false;
    }
    std::string content =
        std::string("{\n  \"onboardingDone\": ") +
        (g_onboardingDone ? "true" : "false") +
        ",\n  \"promotedPinOwned\": " +
        (g_promotedPinOwned ? "true" : "false") + "\n}\n";
    std::wstring tmpPath = g_prefsJsonPath + L".tmp";
    HANDLE hFile =
        CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                    CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }
    DWORD written = 0;
    BOOL ok = WriteFile(hFile, content.data(),
                        static_cast<DWORD>(content.size()), &written, nullptr);
    CloseHandle(hFile);
    if (!ok || written != static_cast<DWORD>(content.size())) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    if (!MoveFileExW(tmpPath.c_str(), g_prefsJsonPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmpPath.c_str());
        return false;
    }
    return true;
}

void LoadOnboardingPrefs() {
    g_onboardingDone = false;
    g_promotedPinOwned = false;
    if (!g_storageReady || g_prefsJsonPath.empty()) {
        return;
    }
    std::wstring json;
    if (ReadUtf8FileText(g_prefsJsonPath, json)) {
        if (json.find(L"\"onboardingDone\": true") != std::wstring::npos) {
            g_onboardingDone = true;
        }
        if (json.find(L"\"promotedPinOwned\": true") != std::wstring::npos) {
            g_promotedPinOwned = true;
        }
    }
}

void SaveOnboardingDone() {
    g_onboardingDone = true;
    g_onboardingStep = 0;
    SaveUserPrefs();
}

bool SavePromotedPinOwned(bool owned) {
    bool prev = g_promotedPinOwned;
    g_promotedPinOwned = owned;
    if (!SaveUserPrefs()) {
        g_promotedPinOwned = prev;
        return false;
    }
    return true;
}

bool SaveDailyStatsSnapshot(const std::wstring& targetPath,
                            const DailyStats& snapshot) {
    if (!g_storageReady || targetPath.empty() || snapshot.dateString.empty()) {
        return false;
    }

    std::vector<AppUsageRecord> sortedApps;
    sortedApps.reserve(snapshot.apps.size());
    for (const auto& pair : snapshot.apps) {
        sortedApps.push_back(pair.second);
    }

    std::sort(sortedApps.begin(), sortedApps.end(),
              [](const AppUsageRecord& a, const AppUsageRecord& b) {
                  return a.activeSeconds > b.activeSeconds;
              });

    auto appendU32 = [](std::wstring& dst, uint32_t v) {
        WCHAR buf[16];
        StringCchPrintfW(buf, ARRAYSIZE(buf), L"%u", v);
        dst += buf;
    };

    std::wstring jsonContent;
    jsonContent.reserve(512 + sortedApps.size() * 140);
    jsonContent += L"{\n  \"date\": \"";
    jsonContent += EscapeJsonString(snapshot.dateString);
    jsonContent += L"\",\n  \"totalScreenTimeSeconds\": ";
    appendU32(jsonContent, snapshot.totalScreenTimeSeconds);
    jsonContent += L",\n  \"totalScreenTimeFormatted\": \"";
    jsonContent +=
        EscapeJsonString(FormatDuration(snapshot.totalScreenTimeSeconds, true));
    jsonContent += L"\",\n  \"unlockCount\": ";
    appendU32(jsonContent, snapshot.unlockCount);
    jsonContent += L",\n  \"lastUpdated\": \"";
    jsonContent += EscapeJsonString(GetCurrentTimestampString());
    jsonContent += L"\",\n  \"appCount\": ";
    appendU32(jsonContent, static_cast<uint32_t>(sortedApps.size()));
    jsonContent += L",\n  \"apps\": [\n";

    for (size_t i = 0; i < sortedApps.size(); ++i) {
        const auto& app = sortedApps[i];
        jsonContent += L"    {\n      \"exe\": \"";
        jsonContent += EscapeJsonString(app.exeName);
        jsonContent += L"\",\n";
        if (!app.exePath.empty()) {
            jsonContent += L"      \"exePath\": \"";
            jsonContent += EscapeJsonString(app.exePath);
            jsonContent += L"\",\n";
        }
        jsonContent += L"      \"seconds\": ";
        appendU32(jsonContent, app.activeSeconds);
        jsonContent += L",\n      \"formatted\": \"";
        jsonContent += EscapeJsonString(FormatDuration(app.activeSeconds));
        jsonContent += L"\",\n      \"focusCount\": ";
        appendU32(jsonContent, app.focusCount);
        jsonContent += L"\n    }";
        jsonContent += (i + 1 < sortedApps.size()) ? L",\n" : L"\n";
    }
    jsonContent += L"  ]\n}\n";
    int utf8Len = WideCharToMultiByte(
        CP_UTF8, 0, jsonContent.data(), static_cast<int>(jsonContent.size()),
        nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) {
        return false;
    }

    std::string utf8Buffer(static_cast<size_t>(utf8Len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, jsonContent.data(),
                        static_cast<int>(jsonContent.size()), utf8Buffer.data(),
                        utf8Len, nullptr, nullptr);

    std::wstring tempPath = targetPath + L".tmp";
    HANDLE hFile = CreateFileW(tempPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    DWORD bytesWritten = 0;
    BOOL writeOk = WriteFile(hFile, utf8Buffer.data(),
                             static_cast<DWORD>(utf8Buffer.size()),
                             &bytesWritten, nullptr);
    CloseHandle(hFile);

    if (!writeOk || bytesWritten != utf8Buffer.size()) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    if (!MoveFileExW(tempPath.c_str(), targetPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    return true;
}

void FlushTodayStatsToFile() {
    if (!g_storageReady) {
        return;
    }
    if (SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats)) {
        g_statsDirty = false;
    }
}

void LoadRecentHistoryTotals() {
    static constexpr const WCHAR* kDayLetters[7] = {L"Su", L"M",  L"Tu", L"W",
                                                    L"Th", L"F",  L"Sa"};
    static constexpr const WCHAR* kDayShort[7] = {L"Sun", L"Mon", L"Tue", L"Wed",
                                                  L"Thu", L"Fri", L"Sat"};

    SYSTEMTIME nowLocal{};
    GetConfiguredLocalTime(&nowLocal);
    FILETIME nowFt{};
    SystemTimeToFileTime(&nowLocal, &nowFt);

    ULARGE_INTEGER nowUl{};
    nowUl.LowPart = nowFt.dwLowDateTime;
    nowUl.HighPart = nowFt.dwHighDateTime;

    constexpr ULONGLONG kTicksPerDay = 86400ULL * 10000000ULL;

    int earliestUsed = kDefaultChartWindowStart;
    bool allowMultiWeek = (g_settings.historyDays > kHistoryWindowDays);

    for (size_t i = 0; i < kMaxHistoryPastDays; ++i) {
        int daysAgo = kMaxHistoryPastDays - static_cast<int>(i);
        ULARGE_INTEGER pastUl = nowUl;
        pastUl.QuadPart -= static_cast<ULONGLONG>(daysAgo) * kTicksPerDay;

        FILETIME pastFt{};
        pastFt.dwLowDateTime = pastUl.LowPart;
        pastFt.dwHighDateTime = pastUl.HighPart;

        SYSTEMTIME pastSt{};
        FileTimeToSystemTime(&pastFt, &pastSt);

        DaySummary& day = g_pastDays[i];
        day.dateString = FormatDateString(pastSt);
        int dow = (pastSt.wDayOfWeek <= 6) ? pastSt.wDayOfWeek : 0;
        day.shortLabel = kDayLetters[dow];

        WCHAR fullBuf[32];
        StringCchPrintfW(fullBuf, ARRAYSIZE(fullBuf), L"%s %u/%u",
                         kDayShort[dow], static_cast<unsigned>(pastSt.wMonth),
                         static_cast<unsigned>(pastSt.wDay));
        day.fullLabel = fullBuf;
        day.totalSeconds = 0;

        if (!g_storageReady || (!allowMultiWeek && daysAgo > 6)) {
            continue;
        }

        std::wstring json;
        std::wstring histPath =
            g_historyDirectory + L"\\" + day.dateString + L".json";
        if (ReadUtf8FileText(histPath, json)) {
            size_t appsPos = json.find(L"\"apps\": [");
            size_t limit =
                (appsPos != std::wstring::npos) ? appsPos : json.size();
            ParseUintFieldInRange(json, 0, limit,
                                  L"\"totalScreenTimeSeconds\":",
                                  day.totalSeconds);
            if (allowMultiWeek && day.totalSeconds > 0 &&
                static_cast<int>(i) < earliestUsed) {
                earliestUsed = static_cast<int>(i);
            }
        }
    }
    g_historyWindowStartMin =
        allowMultiWeek ? earliestUsed : kDefaultChartWindowStart;
    g_chartWindowStart = std::clamp(g_chartWindowStart, g_historyWindowStartMin,
                                    kDefaultChartWindowStart);
}

bool IsIgnoredExeName(const std::wstring& exeName);
std::wstring ReadExeFriendlyName(const std::wstring& exePath,
                                 const std::wstring& exeName);
bool GetProcessImageByPid(DWORD pid,
                          std::wstring& outExeName,
                          std::wstring& outFullPath);

void ParseStatsJson(const std::wstring& json, DailyStats& stats) {
    size_t appsArrayPos = json.find(L"\"apps\": [");
    size_t headerLimit =
        (appsArrayPos != std::wstring::npos) ? appsArrayPos : json.size();
    ParseUintFieldInRange(json, 0, headerLimit,
                          L"\"totalScreenTimeSeconds\":",
                          stats.totalScreenTimeSeconds);
    ParseUintFieldInRange(json, 0, headerLimit, L"\"unlockCount\":",
                          stats.unlockCount);

    if (appsArrayPos != std::wstring::npos) {
        size_t curPos = appsArrayPos;
        const std::wstring exeKey = L"\"exe\": \"";
        while (true) {
            size_t exePos = json.find(exeKey, curPos);
            if (exePos == std::wstring::npos) {
                break;
            }

            std::wstring exeName;
            size_t exeEnd = 0;
            if (!ParseJsonStringAt(json, exePos + exeKey.size() - 1, exeName,
                                   exeEnd)) {
                break;
            }

            size_t objEnd = json.find(L'}', exeEnd);
            if (objEnd == std::wstring::npos) {
                break;
            }

            std::wstring exePath;
            const std::wstring pathKey = L"\"exePath\": \"";
            size_t pathPos = json.find(pathKey, exeEnd);
            if (pathPos != std::wstring::npos && pathPos < objEnd) {
                size_t pathEnd = 0;
                ParseJsonStringAt(json, pathPos + pathKey.size() - 1, exePath,
                                  pathEnd);
            }

            uint32_t seconds = 0;
            ParseUintFieldInRange(json, exeEnd, objEnd, L"\"seconds\":",
                                  seconds);

            uint32_t focusCount = 1;
            ParseUintFieldInRange(json, exeEnd, objEnd, L"\"focusCount\":",
                                  focusCount);

            if (!exeName.empty() && !IsIgnoredExeName(exeName)) {
                std::wstring key = ToLowerAscii(exeName);
                auto& record = stats.apps[key];
                record.exeName = exeName;
                if (record.exePath.empty() && !exePath.empty()) {
                    record.exePath = exePath;
                }
                record.activeSeconds += seconds;
                record.focusCount += focusCount;

                auto& meta = g_appMetaCache[key];
                if (meta.exePath.empty() && !exePath.empty()) {
                    meta.exePath = exePath;
                }
            }

            curPos = objEnd + 1;
        }
    }
}

bool LoadStatsFile(const std::wstring& path, DailyStats& stats) {
    std::wstring json;
    if (!ReadUtf8FileText(path, json)) {
        return false;
    }
    ParseStatsJson(json, stats);
    return true;
}

void LoadTodayStatsFromFile() {
    LoadOnboardingPrefs();
    std::wstring todayStr = GetCurrentDateString();
    g_dailyStats.dateString = todayStr;
    g_dailyStats.totalScreenTimeSeconds = 0;
    g_dailyStats.unlockCount = 1;
    g_dailyStats.apps.clear();

    if (!g_storageReady) {
        LoadRecentHistoryTotals();
        return;
    }

    std::wstring json;
    if (!ReadUtf8FileText(g_todayJsonPath, json)) {
        LoadStatsFile(g_historyDirectory + L"\\" + todayStr + L".json",
                      g_dailyStats);
        LoadRecentHistoryTotals();
        return;
    }

    const std::wstring dateKey = L"\"date\": \"";
    size_t datePos = json.find(dateKey);
    if (datePos != std::wstring::npos) {
        std::wstring fileDate;
        size_t afterQuote = 0;
        if (ParseJsonStringAt(json, datePos + dateKey.size() - 1, fileDate,
                              afterQuote) &&
            IsValidDateString(fileDate) && fileDate != todayStr) {
            std::wstring archivePath =
                g_historyDirectory + L"\\" + fileDate + L".json";
            MoveFileExW(g_todayJsonPath.c_str(), archivePath.c_str(),
                        MOVEFILE_REPLACE_EXISTING);
            // Resume todayStr if it already has an archived record (zone/clock shift).
            if (LoadStatsFile(g_historyDirectory + L"\\" + todayStr + L".json",
                              g_dailyStats)) {
                SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats);
            }
            LoadRecentHistoryTotals();
            return;
        }
    }

    ParseStatsJson(json, g_dailyStats);
    LoadRecentHistoryTotals();
}

// ---------------------------------------------------------------------------
// Friendly App Name & Real Icon Resolution
// ---------------------------------------------------------------------------
bool IsIgnoredExeName(const std::wstring& exeName) {
    static const WCHAR* const kIgnoredHosts[] = {
        L"LockApp.exe",
        L"SearchHost.exe",
        L"SearchApp.exe",
        L"SearchFilterHost.exe",
        L"SearchIndexer.exe",
        L"ShellExperienceHost.exe",
        L"StartMenuExperienceHost.exe",
        L"TextInputHost.exe",
        L"SystemSettingsBroker.exe",
        L"RuntimeBroker.exe",
        L"CredentialUIBroker.exe",
        L"PickerHost.exe",
        L"ShellHost.exe",
        L"taskhostw.exe",
        L"Consent.exe",
    };
    for (const WCHAR* host : kIgnoredHosts) {
        if (_wcsicmp(exeName.c_str(), host) == 0) {
            return true;
        }
    }
    return false;
}

bool IsGenericOsString(const std::wstring& s) {
    if (s.empty()) {
        return true;
    }
    if (_wcsicmp(s.c_str(), L"Microsoft Windows Operating System") == 0 ||
        _wcsicmp(s.c_str(), L"Windows Operating System") == 0) {
        return true;
    }
    return s.find(L"Operating System") != std::wstring::npos;
}

std::wstring ReadExeFriendlyName(const std::wstring& exePath,
                                 const std::wstring& exeName) {
    if (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0) {
        return L"File Explorer";
    }
    if (!exePath.empty()) {
        DWORD dummy = 0;
        DWORD verSize = GetFileVersionInfoSizeW(exePath.c_str(), &dummy);
        if (verSize > 0) {
            std::vector<BYTE> buf(verSize);
            if (GetFileVersionInfoW(exePath.c_str(), 0, verSize, buf.data())) {
                struct LangCodePage {
                    WORD language;
                    WORD codePage;
                };
                LangCodePage* trans = nullptr;
                UINT transBytes = 0;
                if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                                   reinterpret_cast<LPVOID*>(&trans),
                                   &transBytes) &&
                    trans && transBytes >= sizeof(LangCodePage)) {
                    const WCHAR* fields[] = {L"FileDescription",
                                             L"ProductName"};
                    for (const WCHAR* field : fields) {
                        WCHAR subBlock[64];
                        StringCchPrintfW(subBlock, ARRAYSIZE(subBlock),
                                         L"\\StringFileInfo\\%04x%04x\\%s",
                                         trans[0].language, trans[0].codePage,
                                         field);
                        LPWSTR val = nullptr;
                        UINT valLen = 0;
                        if (VerQueryValueW(buf.data(), subBlock,
                                           reinterpret_cast<LPVOID*>(&val),
                                           &valLen) &&
                            val && valLen > 1 && val[0] != L'\0') {
                            std::wstring name(val);
                            while (!name.empty() &&
                                   std::iswspace(name.back())) {
                                name.pop_back();
                            }
                            if (!name.empty() && !IsGenericOsString(name)) {
                                return name;
                            }
                        }
                    }
                }
            }
        }
    }
    return StripExeExtension(exeName);
}

IWICBitmapSource* ConvertHiconToWicBitmap(HICON hIcon) {
    if (!hIcon || !g_wicFactory) {
        return nullptr;
    }

    IWICBitmap* wicBmp = nullptr;
    if (FAILED(g_wicFactory->CreateBitmapFromHICON(hIcon, &wicBmp)) ||
        !wicBmp) {
        return nullptr;
    }

    IWICFormatConverter* converter = nullptr;
    HRESULT hr = g_wicFactory->CreateFormatConverter(&converter);
    if (SUCCEEDED(hr) && converter) {
        hr = converter->Initialize(wicBmp, GUID_WICPixelFormat32bppPBGRA,
                                   WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom);
        wicBmp->Release();
        if (SUCCEEDED(hr)) {
            return converter;
        }
        converter->Release();
        return nullptr;
    }
    wicBmp->Release();
    return nullptr;
}

void UpdateAppMetadataCache(const std::wstring& key,
                            const std::wstring& exeName,
                            const std::wstring& exePath,
                            HWND hwnd) {
    auto& meta = g_appMetaCache[key];
    if (meta.exePath.empty() && !exePath.empty()) {
        meta.exePath = exePath;
    }
    bool pathChecked = false;
    bool pathValid = false;
    auto checkPathValid = [&]() {
        if (!pathChecked) {
            pathChecked = true;
            pathValid =
                !meta.exePath.empty() &&
                GetFileAttributesW(meta.exePath.c_str()) !=
                    INVALID_FILE_ATTRIBUTES;
        }
        return pathValid;
    };

    if (!meta.nameAttempted && !meta.exePath.empty()) {
        meta.friendlyName = checkPathValid()
                                ? ReadExeFriendlyName(meta.exePath, exeName)
                                : StripExeExtension(exeName);
        meta.nameAttempted = true;
    } else if (meta.friendlyName.empty()) {
        meta.friendlyName = (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0)
                                ? L"File Explorer"
                                : StripExeExtension(exeName);
    }

    if (meta.wicIcon || g_appMetaCache.size() > kMaxCachedIcons) {
        return;
    }

    // 1. Try live window icon first (handles UWP apps like WhatsApp/Settings).
    if (hwnd && IsWindow(hwnd) && !meta.hwndIconAttempted) {
        meta.hwndIconAttempted = true;
        DWORD_PTR iconRes = 0;
        if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                                SMTO_ABORTIFHUNG, 25, &iconRes) &&
            iconRes) {
            meta.wicIcon =
                ConvertHiconToWicBitmap(reinterpret_cast<HICON>(iconRes));
        }
        if (!meta.wicIcon &&
            SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0,
                                SMTO_ABORTIFHUNG, 25, &iconRes) &&
            iconRes) {
            meta.wicIcon =
                ConvertHiconToWicBitmap(reinterpret_cast<HICON>(iconRes));
        }
        if (!meta.wicIcon) {
            ULONG_PTR clsIcon = GetClassLongPtrW(hwnd, GCLP_HICON);
            if (!clsIcon) {
                clsIcon = GetClassLongPtrW(hwnd, GCLP_HICONSM);
            }
            if (clsIcon) {
                meta.wicIcon =
                    ConvertHiconToWicBitmap(reinterpret_cast<HICON>(clsIcon));
            }
        }
    }

    // 2. Fallback to executable PE / shell icon only when the file exists.
    if (!meta.wicIcon && !meta.exePath.empty() && !meta.pathIconAttempted) {
        meta.pathIconAttempted = true;
        if (checkPathValid()) {
            HICON hLarge = nullptr;
            if (ExtractIconExW(meta.exePath.c_str(), 0, &hLarge, nullptr, 1) >
                    0 &&
                hLarge) {
                meta.wicIcon = ConvertHiconToWicBitmap(hLarge);
                DestroyIcon(hLarge);
            }
            if (!meta.wicIcon) {
                SHFILEINFOW sfi{};
                if (SHGetFileInfoW(meta.exePath.c_str(), 0, &sfi, sizeof(sfi),
                                   SHGFI_ICON | SHGFI_LARGEICON) &&
                    sfi.hIcon) {
                    meta.wicIcon = ConvertHiconToWicBitmap(sfi.hIcon);
                    DestroyIcon(sfi.hIcon);
                }
            }
        }
    }
}

std::wstring LookupAppPathsRegistry(const std::wstring& exeName) {
    const HKEY roots[] = {HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE};
    std::wstring subKey =
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\" +
        exeName;
    for (HKEY root : roots) {
        WCHAR buf[1024] = {};
        DWORD bufBytes = sizeof(buf);
        DWORD type = 0;
        if (RegGetValueW(root, subKey.c_str(), nullptr,
                         RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, &type, buf,
                         &bufBytes) == ERROR_SUCCESS &&
            buf[0] != L'\0') {
            std::wstring candidate(buf);
            if (!candidate.empty() && candidate.front() == L'"' &&
                candidate.back() == L'"' && candidate.size() >= 2) {
                candidate = candidate.substr(1, candidate.size() - 2);
            }
            if (GetFileAttributesW(candidate.c_str()) !=
                INVALID_FILE_ATTRIBUTES) {
                return candidate;
            }
        }
    }
    return {};
}

struct VisibleWindowSearch {
    const std::unordered_map<std::wstring, size_t>* neededKeys;
    std::unordered_map<std::wstring, HWND> foundHwnds;
};

BOOL CALLBACK EnumMissingIconWindowsProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER) != nullptr) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) {
        return TRUE;
    }
    std::wstring name;
    std::wstring path;
    if (!GetProcessImageByPid(pid, name, path)) {
        return TRUE;
    }
    std::wstring key = ToLowerAscii(name);
    auto* search = reinterpret_cast<VisibleWindowSearch*>(lParam);
    if (search->neededKeys->count(key) && !search->foundHwnds.count(key)) {
        search->foundHwnds[key] = hwnd;
        auto& meta = g_appMetaCache[key];
        if (meta.exePath.empty() && !path.empty()) {
            meta.exePath = path;
        }
    }
    return (search->foundHwnds.size() < search->neededKeys->size()) ? TRUE
                                                                    : FALSE;
}

bool AppNeedsMetadataResolve(const AppUsageRecord& app) {
    std::wstring key = ToLowerAscii(app.exeName);
    auto it = g_appMetaCache.find(key);
    if (it == g_appMetaCache.end()) {
        return true;
    }
    const AppDisplayMeta& meta = it->second;
    std::wstring path = meta.exePath.empty() ? app.exePath : meta.exePath;
    if (!meta.pidScanAttempted) {
        return true;
    }
    if (!path.empty() && !meta.nameAttempted) {
        return true;
    }
    if (!meta.wicIcon && !path.empty() && !meta.pathIconAttempted &&
        g_appMetaCache.size() <= kMaxCachedIcons) {
        return true;
    }
    return false;
}

bool HasPendingVisibleAppMetadata(const std::vector<AppUsageRecord>& apps,
                                  int startIndex,
                                  int count) {
    for (int r = 0; r < count; ++r) {
        int idx = startIndex + r;
        if (idx >= 0 && idx < static_cast<int>(apps.size()) &&
            AppNeedsMetadataResolve(apps[static_cast<size_t>(idx)])) {
            return true;
        }
    }
    return false;
}

bool ResolveNextVisibleAppMetadata(const std::vector<AppUsageRecord>& apps,
                                   int startIndex,
                                   int count) {
    std::unordered_map<std::wstring, size_t> needPathOrIcon;
    std::wstring targetKey;
    size_t targetIdx = 0;
    for (int r = 0; r < count; ++r) {
        int idx = startIndex + r;
        if (idx < 0 || idx >= static_cast<int>(apps.size())) {
            continue;
        }
        const auto& app = apps[static_cast<size_t>(idx)];
        std::wstring key = ToLowerAscii(app.exeName);
        auto& meta = g_appMetaCache[key];
        if (meta.exePath.empty() && !app.exePath.empty()) {
            meta.exePath = app.exePath;
        }
        if (AppNeedsMetadataResolve(app)) {
            needPathOrIcon[key] = static_cast<size_t>(idx);
            if (targetKey.empty()) {
                targetKey = key;
                targetIdx = static_cast<size_t>(idx);
            }
        }
    }
    if (targetKey.empty()) {
        return false;
    }

    // Throttle expensive system-wide process/window scans across clicks/scrolls.
    ULONGLONG nowMs = GetTickCount64();
    if (!g_appMetaCache[targetKey].pidScanAttempted &&
        (g_lastProcessScanMs == 0 || nowMs - g_lastProcessScanMs >= 10000)) {
        g_lastProcessScanMs = nowMs;
        VisibleWindowSearch winSearch{&needPathOrIcon, {}};
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32W pe{};
            pe.dwSize = sizeof(pe);
            if (Process32FirstW(snap, &pe)) {
                do {
                    std::wstring key = ToLowerAscii(pe.szExeFile);
                    if (needPathOrIcon.count(key)) {
                        auto& meta = g_appMetaCache[key];
                        if (meta.exePath.empty()) {
                            std::wstring procName;
                            std::wstring procPath;
                            if (GetProcessImageByPid(pe.th32ProcessID, procName,
                                                     procPath) &&
                                !procPath.empty()) {
                                meta.exePath = procPath;
                            }
                        }
                    }
                } while (Process32NextW(snap, &pe));
            }
            CloseHandle(snap);
        }

        EnumWindows(EnumMissingIconWindowsProc,
                    reinterpret_cast<LPARAM>(&winSearch));
        g_lastScanHwnds = std::move(winSearch.foundHwnds);
    }

    const auto& app = apps[targetIdx];
    auto& meta = g_appMetaCache[targetKey];
    meta.pidScanAttempted = true;
    if (meta.exePath.empty()) {
        meta.exePath = LookupAppPathsRegistry(app.exeName);
    }
    HWND foundHwnd = nullptr;
    auto hwndIt = g_lastScanHwnds.find(targetKey);
    if (hwndIt != g_lastScanHwnds.end() && IsWindow(hwndIt->second)) {
        foundHwnd = hwndIt->second;
    }
    UpdateAppMetadataCache(targetKey, app.exeName, meta.exePath, foundHwnd);
    return HasPendingVisibleAppMetadata(apps, startIndex, count);
}

std::wstring GetFriendlyAppName(const std::wstring& exeName) {
    std::wstring key = ToLowerAscii(exeName);
    auto it = g_appMetaCache.find(key);
    if (it != g_appMetaCache.end() && !it->second.friendlyName.empty()) {
        return it->second.friendlyName;
    }

    if (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0) {
        return L"File Explorer";
    }
    return StripExeExtension(exeName);
}

// ---------------------------------------------------------------------------
// Active Window & Process Resolution
// ---------------------------------------------------------------------------
bool GetProcessImageByPid(DWORD pid,
                          std::wstring& outExeName,
                          std::wstring& outFullPath) {
    if (pid == 0) {
        return false;
    }

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) {
        return false;
    }

    WCHAR fullPath[1024];
    DWORD pathSize = ARRAYSIZE(fullPath);
    bool ok = false;

    if (QueryFullProcessImageNameW(hProcess, 0, fullPath, &pathSize)) {
        const WCHAR* slash = std::wcsrchr(fullPath, L'\\');
        PCWSTR fileName = slash ? (slash + 1) : fullPath;
        if (fileName && *fileName) {
            outExeName = fileName;
            outFullPath = fullPath;
            ok = true;
        }
    }

    CloseHandle(hProcess);
    return ok;
}

struct UwpChildSearch {
    DWORD hostPid;
    DWORD coreWindowPid;
    HWND coreWindowHwnd;
    DWORD fallbackPid;
    HWND fallbackHwnd;
};

BOOL CALLBACK EnumUwpChildProc(HWND hChild, LPARAM lParam) {
    auto* search = reinterpret_cast<UwpChildSearch*>(lParam);
    DWORD childPid = 0;
    GetWindowThreadProcessId(hChild, &childPid);
    if (childPid == 0 || childPid == search->hostPid) {
        return TRUE;
    }

    WCHAR className[64] = {};
    if (GetClassNameW(hChild, className, ARRAYSIZE(className)) > 0 &&
        wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        search->coreWindowPid = childPid;
        search->coreWindowHwnd = hChild;
        return FALSE;
    }

    if (search->fallbackPid == 0) {
        search->fallbackPid = childPid;
        search->fallbackHwnd = hChild;
    }
    return TRUE;
}

bool IsIgnoredShellSurface(HWND hwnd, const std::wstring& exeName) {
    if (IsIgnoredExeName(exeName)) {
        return true;
    }
    if (_wcsicmp(exeName.c_str(), L"explorer.exe") == 0) {
        WCHAR cls[64] = {};
        if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
            if (wcscmp(cls, L"Shell_TrayWnd") == 0 ||
                wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
                wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
                wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
                wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) {
                return true;
            }
        }
    }
    return false;
}

bool ResolveForegroundApp(std::wstring& outExeName,
                          std::wstring& outExePath,
                          HWND& outTargetHwnd) {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == GetCurrentProcessId()) {
        return false;
    }

    if (!GetProcessImageByPid(pid, outExeName, outExePath)) {
        return false;
    }

    outTargetHwnd = hwnd;

    if (_wcsicmp(outExeName.c_str(), L"ApplicationFrameHost.exe") == 0) {
        UwpChildSearch search{pid, 0, nullptr, 0, nullptr};
        EnumChildWindows(hwnd, EnumUwpChildProc,
                         reinterpret_cast<LPARAM>(&search));
        DWORD resolvedPid =
            search.coreWindowPid ? search.coreWindowPid : search.fallbackPid;
        if (resolvedPid != 0) {
            std::wstring childName;
            std::wstring childPath;
            if (GetProcessImageByPid(resolvedPid, childName, childPath)) {
                outExeName = childName;
                outExePath = childPath;
                if (search.coreWindowHwnd) {
                    outTargetHwnd = search.coreWindowHwnd;
                } else if (search.fallbackHwnd) {
                    outTargetHwnd = search.fallbackHwnd;
                }
            }
        }
    }

    if (IsIgnoredShellSurface(hwnd, outExeName)) {
        return false;
    }

    return !outExeName.empty();
}

// ---------------------------------------------------------------------------
// User Inactivity & Lock Detection
// ---------------------------------------------------------------------------
bool CheckIsUserIdle(int thresholdSeconds) {
    if (g_isSystemSuspended || g_isSessionLocked) {
        return true;
    }

    HDESK hDesk = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!hDesk) {
        return true;
    }
    CloseDesktop(hDesk);

    LASTINPUTINFO lii = {};
    lii.cbSize = sizeof(LASTINPUTINFO);
    if (!GetLastInputInfo(&lii)) {
        return false;
    }

    // GetTickCount() matches LASTINPUTINFO.dwTime (32-bit tick counter).
    DWORD currentTick = GetTickCount();
    DWORD idleMs = currentTick - lii.dwTime;
    return idleMs >= static_cast<DWORD>(thresholdSeconds) * 1000U;
}

// ---------------------------------------------------------------------------
// Tracking Tick
// ---------------------------------------------------------------------------
void OnTrackingTick(uint32_t elapsedSeconds) {
    std::wstring currentDate = GetCurrentDateString();
    if (g_dailyStats.dateString.empty()) {
        g_dailyStats.dateString = currentDate;
    } else if (g_dailyStats.dateString != currentDate) {
        if (g_storageReady && IsValidDateString(g_dailyStats.dateString)) {
            std::wstring archivePath = g_historyDirectory + L"\\" +
                                       g_dailyStats.dateString + L".json";
            SaveDailyStatsSnapshot(archivePath, g_dailyStats);
        }

        g_dailyStats.dateString = currentDate;
        g_dailyStats.totalScreenTimeSeconds = 0;
        g_dailyStats.unlockCount = 1;
        g_dailyStats.apps.clear();
        g_currentActiveAppKey.clear();
        g_currentActiveAppDisplay.clear();

        if (g_storageReady) {
            // Resume currentDate if the zone/clock moved back to an archived day.
            LoadStatsFile(g_historyDirectory + L"\\" + currentDate + L".json",
                          g_dailyStats);
            SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats);
        }
        g_statsDirty = false;
        g_selectedDayIndex = kTodayDayIndex;
        g_chartWindowStart = kDefaultChartWindowStart;
        g_viewedDayStats = DailyStats{};
        g_lastScanHwnds.clear();
        LoadRecentHistoryTotals();
    }

    g_isUserIdle = CheckIsUserIdle(g_settings.idleThresholdSeconds);
    if (g_isUserIdle) {
        return;
    }

    std::wstring activeExe;
    std::wstring activePath;
    HWND targetHwnd = nullptr;
    if (!ResolveForegroundApp(activeExe, activePath, targetHwnd)) {
        return;
    }

    std::wstring activeKey = ToLowerAscii(activeExe);
    UpdateAppMetadataCache(activeKey, activeExe, activePath, targetHwnd);

    g_dailyStats.totalScreenTimeSeconds += elapsedSeconds;

    auto& record = g_dailyStats.apps[activeKey];
    if (record.exeName.empty()) {
        record.exeName = activeExe;
        record.activeSeconds = 0;
        record.focusCount = 0;
    }
    if (record.exePath.empty() && !activePath.empty()) {
        record.exePath = activePath;
    }

    if (activeKey != g_currentActiveAppKey) {
        record.focusCount++;
        record.exeName = activeExe;
        g_currentActiveAppKey = activeKey;
        g_currentActiveAppDisplay = activeExe;
    }

    record.activeSeconds += elapsedSeconds;
    g_statsDirty = true;
}

// ---------------------------------------------------------------------------
// Direct2D / DirectWrite Flyout Rendering
// ---------------------------------------------------------------------------
void ReleaseD2DTargetAndBitmaps() {
    for (auto& pair : g_d2dIconCache) {
        SafeRelease(pair.second);
    }
    g_d2dIconCache.clear();
    SafeRelease(g_headerLogoBitmap);
    SafeRelease(g_renderTarget);
}

void ReleaseTextFormats() {
    SafeRelease(g_fmtTitle);
    SafeRelease(g_fmtSection);
    SafeRelease(g_fmtHeroValue);
    SafeRelease(g_fmtHeroSec);
    SafeRelease(g_fmtRingPct);
    SafeRelease(g_fmtBody);
    SafeRelease(g_fmtBodyBold);
    SafeRelease(g_fmtSmall);
    SafeRelease(g_fmtSmallRight);
    SafeRelease(g_fmtCenterSmall);
    SafeRelease(g_fmtGuideBody);
    g_textFormatsDpi = 0;
}

bool EnsureGraphicsFactories() {
    if (!g_d2dFactory) {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     &g_d2dFactory))) {
            return false;
        }
    }
    if (!g_dwriteFactory) {
        if (FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(&g_dwriteFactory)))) {
            return false;
        }
    }
    if (g_dwriteFactory && !g_tabularTypography) {
        if (SUCCEEDED(g_dwriteFactory->CreateTypography(&g_tabularTypography)) &&
            g_tabularTypography) {
            DWRITE_FONT_FEATURE feat{DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES,
                                     1};
            g_tabularTypography->AddFontFeature(feat);
        }
    }
    if (!g_wicFactory) {
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&g_wicFactory));
    }
    return true;
}

std::vector<BYTE> DecodeBase64Ascii(const char* src) {
    std::vector<BYTE> out;
    int val = 0;
    int valb = -8;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(src);
         *p; ++p) {
        unsigned char c = *p;
        int d = -1;
        if (c >= 'A' && c <= 'Z') {
            d = c - 'A';
        } else if (c >= 'a' && c <= 'z') {
            d = c - 'a' + 26;
        } else if (c >= '0' && c <= '9') {
            d = c - '0' + 52;
        } else if (c == '+') {
            d = 62;
        } else if (c == '/') {
            d = 63;
        } else if (c == '=') {
            break;
        } else {
            continue;
        }
        val = (val << 6) + d;
        valb += 6;
        if (valb >= 0) {
            out.push_back(static_cast<BYTE>((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

IWICBitmapSource* DecodeEmbeddedPngWic(const char* logoB64) {
    if (!g_wicFactory) {
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&g_wicFactory));
    }
    if (!g_wicFactory || !logoB64) {
        return nullptr;
    }

    std::vector<BYTE> pngBytes = DecodeBase64Ascii(logoB64);
    if (pngBytes.empty()) {
        return nullptr;
    }

    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, pngBytes.size());
    if (!hMem) {
        return nullptr;
    }
    void* memPtr = GlobalLock(hMem);
    if (!memPtr) {
        GlobalFree(hMem);
        return nullptr;
    }
    CopyMemory(memPtr, pngBytes.data(), pngBytes.size());
    GlobalUnlock(hMem);

    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &stream)) || !stream) {
        GlobalFree(hMem);
        return nullptr;
    }

    IWICBitmapSource* result = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    if (SUCCEEDED(g_wicFactory->CreateDecoderFromStream(
            stream, nullptr, WICDecodeMetadataCacheOnLoad, &decoder)) &&
        decoder) {
        IWICBitmapFrameDecode* frame = nullptr;
        if (SUCCEEDED(decoder->GetFrame(0, &frame)) && frame) {
            IWICFormatConverter* converter = nullptr;
            if (SUCCEEDED(g_wicFactory->CreateFormatConverter(&converter)) &&
                converter) {
                if (SUCCEEDED(converter->Initialize(
                        frame, GUID_WICPixelFormat32bppPBGRA,
                        WICBitmapDitherTypeNone, nullptr, 0.0,
                        WICBitmapPaletteTypeCustom))) {
                    result = converter;
                } else {
                    converter->Release();
                }
            }
            frame->Release();
        }
        decoder->Release();
    }
    stream->Release();
    return result;
}

IWICBitmapSource* EnsureHeaderLogoWic() {
    if (!g_headerLogoWicBitmap) {
        g_headerLogoWicBitmap = DecodeEmbeddedPngWic(kTimeTrackLogoB64);
    }
    return g_headerLogoWicBitmap;
}

IWICBitmapSource* EnsureTrayLogoWic() {
    if (g_trayLogoWicBitmap && g_loadedTrayLogoStyle == g_settings.iconStyle) {
        return g_trayLogoWicBitmap;
    }
    SafeRelease(g_trayLogoWicBitmap);
    const char* logoB64 = kTimeTrackWhiteLogoB64;
    if (g_settings.iconStyle == IconStyle::Jade) {
        logoB64 = kTimeTrackLogoB64;
    } else if (g_settings.iconStyle == IconStyle::Monochrome) {
        logoB64 = kTimeTrackMonoLogoB64;
    }
    g_trayLogoWicBitmap = DecodeEmbeddedPngWic(logoB64);
    if (g_trayLogoWicBitmap) {
        g_loadedTrayLogoStyle = g_settings.iconStyle;
    }
    return g_trayLogoWicBitmap;
}

ID2D1Bitmap* GetOrCreateHeaderLogoBitmap() {
    if (g_headerLogoBitmap) {
        return g_headerLogoBitmap;
    }
    if (!g_renderTarget) {
        return nullptr;
    }
    IWICBitmapSource* wic = EnsureHeaderLogoWic();
    if (!wic) {
        return nullptr;
    }
    if (FAILED(g_renderTarget->CreateBitmapFromWicBitmap(
            wic, nullptr, &g_headerLogoBitmap))) {
        g_headerLogoBitmap = nullptr;
    }
    return g_headerLogoBitmap;
}

bool EnsureTextFormats(UINT dpi) {
    if (!g_dwriteFactory) {
        return false;
    }
    if (g_fmtTitle && g_textFormatsDpi == dpi) {
        return true;
    }
    ReleaseTextFormats();

    auto makeFmt = [&](float sizePt,
                       DWRITE_FONT_WEIGHT weight,
                       DWRITE_TEXT_ALIGNMENT align,
                       DWRITE_PARAGRAPH_ALIGNMENT valign,
                       bool ellipsis,
                       IDWriteTextFormat** out,
                       bool wordWrap = false) -> bool {
        HRESULT hr = g_dwriteFactory->CreateTextFormat(
            L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, sizePt, L"", out);
        if (FAILED(hr) || !*out) {
            return false;
        }
        (*out)->SetTextAlignment(align);
        (*out)->SetParagraphAlignment(valign);
        (*out)->SetWordWrapping(wordWrap ? DWRITE_WORD_WRAPPING_WRAP
                                         : DWRITE_WORD_WRAPPING_NO_WRAP);
        if (ellipsis && !wordWrap) {
            IDWriteInlineObject* trimSign = nullptr;
            if (SUCCEEDED(
                    g_dwriteFactory->CreateEllipsisTrimmingSign(*out,
                                                                &trimSign)) &&
                trimSign) {
                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0,
                                     0};
                (*out)->SetTrimming(&trim, trimSign);
                trimSign->Release();
            }
        }
        return true;
    };

    bool ok =
        makeFmt(14.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
                false, &g_fmtTitle) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtSection) &&
        makeFmt(24.0f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_NEAR, false, &g_fmtHeroValue) &&
        makeFmt(11.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_NEAR,
                false, &g_fmtHeroSec) &&
        makeFmt(13.0f, DWRITE_FONT_WEIGHT_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtRingPct) &&
        makeFmt(11.0f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, &g_fmtBody) &&
        makeFmt(11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_LEADING, DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
                true, &g_fmtBodyBold) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, true, &g_fmtSmall) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_TEXT_ALIGNMENT_TRAILING,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtSmallRight) &&
        makeFmt(9.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER,
                DWRITE_PARAGRAPH_ALIGNMENT_CENTER, false, &g_fmtCenterSmall) &&
        makeFmt(9.5f, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_LEADING,
                DWRITE_PARAGRAPH_ALIGNMENT_NEAR, false, &g_fmtGuideBody, true);

    if (ok) {
        g_textFormatsDpi = dpi;
    } else {
        ReleaseTextFormats();
    }
    return ok;
}

ID2D1Bitmap* GetOrCreateD2DIcon(const std::wstring& appKey) {
    if (!g_renderTarget) {
        return nullptr;
    }
    auto d2dIt = g_d2dIconCache.find(appKey);
    if (d2dIt != g_d2dIconCache.end()) {
        return d2dIt->second;
    }

    auto metaIt = g_appMetaCache.find(appKey);
    if (metaIt == g_appMetaCache.end() || !metaIt->second.wicIcon) {
        return nullptr;
    }

    ID2D1Bitmap* bmp = nullptr;
    if (SUCCEEDED(g_renderTarget->CreateBitmapFromWicBitmap(
            metaIt->second.wicIcon, nullptr, &bmp)) &&
        bmp) {
        g_d2dIconCache[appKey] = bmp;
        return bmp;
    }
    return nullptr;
}

void DrawArcSegment(ID2D1RenderTarget* rt,
                    D2D1_POINT_2F center,
                    float radius,
                    float thickness,
                    float startFraction,
                    float spanFraction,
                    const D2D1_COLOR_F& color,
                    bool roundCaps) {
    if (spanFraction <= 0.002f || !g_d2dFactory) {
        return;
    }
    if (spanFraction >= 0.998f) {
        ID2D1SolidColorBrush* brush = nullptr;
        if (SUCCEEDED(rt->CreateSolidColorBrush(color, &brush)) && brush) {
            rt->DrawEllipse(D2D1_ELLIPSE{center, radius, radius}, brush,
                            thickness);
            brush->Release();
        }
        return;
    }

    constexpr float kPi = 3.1415926535f;
    float startAngle = -kPi * 0.5f + startFraction * 2.0f * kPi;
    float sweep = std::clamp(spanFraction, 0.0f, 1.0f) * 2.0f * kPi;
    float endAngle = startAngle + sweep;

    D2D1_POINT_2F startPt{center.x + radius * std::cos(startAngle),
                          center.y + radius * std::sin(startAngle)};
    D2D1_POINT_2F endPt{center.x + radius * std::cos(endAngle),
                        center.y + radius * std::sin(endAngle)};

    ID2D1PathGeometry* geo = nullptr;
    if (FAILED(g_d2dFactory->CreatePathGeometry(&geo)) || !geo) {
        return;
    }

    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(geo->Open(&sink)) && sink) {
        sink->BeginFigure(startPt, D2D1_FIGURE_BEGIN_HOLLOW);
        D2D1_ARC_SEGMENT arc{};
        arc.point = endPt;
        arc.size = D2D1_SIZE_F{radius, radius};
        arc.rotationAngle = 0.0f;
        arc.sweepDirection = D2D1_SWEEP_DIRECTION_CLOCKWISE;
        arc.arcSize =
            (sweep > kPi) ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL;
        sink->AddArc(arc);
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
        sink->Release();
    }

    ID2D1SolidColorBrush* brush = nullptr;
    ID2D1StrokeStyle* strokeStyle = nullptr;
    if (roundCaps) {
        D2D1_STROKE_STYLE_PROPERTIES strokeProps{};
        strokeProps.startCap = D2D1_CAP_STYLE_ROUND;
        strokeProps.endCap = D2D1_CAP_STYLE_ROUND;
        g_d2dFactory->CreateStrokeStyle(&strokeProps, nullptr, 0, &strokeStyle);
    }

    if (SUCCEEDED(rt->CreateSolidColorBrush(color, &brush)) && brush) {
        rt->DrawGeometry(geo, brush, thickness, strokeStyle);
        brush->Release();
    }
    if (strokeStyle) {
        strokeStyle->Release();
    }
    geo->Release();
}

void DrawArcRing(ID2D1RenderTarget* rt,
                 D2D1_POINT_2F center,
                 float radius,
                 float thickness,
                 float fraction,
                 const D2D1_COLOR_F& color) {
    DrawArcSegment(rt, center, radius, thickness, 0.0f, fraction, color, true);
}

ID2D1LinearGradientBrush* CreateJadeLimeGradientBrush(ID2D1RenderTarget* rt,
                                                      D2D1_POINT_2F startPt,
                                                      D2D1_POINT_2F endPt,
                                                      const ThemePalette& pal) {
    D2D1_GRADIENT_STOP stops[3]{};
    if (pal.isDark) {
        stops[0] = {0.0f, Rgba(0x28, 0x87, 0x60)};   // Brand Forest
        stops[1] = {0.55f, Rgba(0x5C, 0xA8, 0x7C)};  // Brand Jade
        stops[2] = {1.0f, Rgba(0x9A, 0xE6, 0x8A)};   // Brand Lime Peak
    } else {
        stops[0] = {0.0f, Rgba(0x1A, 0x51, 0x40)};
        stops[1] = {0.55f, Rgba(0x28, 0x87, 0x60)};
        stops[2] = {1.0f, Rgba(0x5C, 0xA8, 0x7C)};
    }
    ID2D1GradientStopCollection* stopCollection = nullptr;
    if (FAILED(rt->CreateGradientStopCollection(
            stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
            &stopCollection)) ||
        !stopCollection) {
        return nullptr;
    }
    ID2D1LinearGradientBrush* brush = nullptr;
    D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES props{startPt, endPt};
    rt->CreateLinearGradientBrush(props, stopCollection, &brush);
    stopCollection->Release();
    return brush;
}

void DrawTextBox(ID2D1RenderTarget* rt,
                 const std::wstring& text,
                 IDWriteTextFormat* fmt,
                 const D2D1_RECT_F& rect,
                 const D2D1_COLOR_F& color,
                 float* outMeasuredWidth = nullptr) {
    if (!fmt || text.empty()) {
        if (outMeasuredWidth) {
            *outMeasuredWidth = 0.0f;
        }
        return;
    }
    ID2D1SolidColorBrush* brush = nullptr;
    if (!SUCCEEDED(rt->CreateSolidColorBrush(color, &brush)) || !brush) {
        return;
    }
    float maxW = (std::max)(1.0f, rect.right - rect.left);
    float maxH = (std::max)(1.0f, rect.bottom - rect.top);
    IDWriteTextLayout* layout = nullptr;
    if (g_dwriteFactory &&
        SUCCEEDED(g_dwriteFactory->CreateTextLayout(
            text.c_str(), static_cast<UINT32>(text.size()), fmt, maxW, maxH,
            &layout)) &&
        layout) {
        if (g_tabularTypography) {
            layout->SetTypography(
                g_tabularTypography,
                DWRITE_TEXT_RANGE{0, static_cast<UINT32>(text.size())});
        }
        if (outMeasuredWidth) {
            DWRITE_TEXT_METRICS metrics{};
            if (SUCCEEDED(layout->GetMetrics(&metrics))) {
                *outMeasuredWidth = metrics.width;
            }
        }
        rt->DrawTextLayout(D2D1_POINT_2F{rect.left, rect.top}, layout, brush);
        layout->Release();
    } else {
        rt->DrawText(text.c_str(), static_cast<UINT32>(text.size()), fmt, rect,
                     brush);
    }
    brush->Release();
}

void DrawHeaderIcons(ID2D1RenderTarget* rt,
                     const ThemePalette& pal,
                     const D2D1_RECT_F& folderRect) {
    ID2D1SolidColorBrush* hoverBrush = nullptr;
    ID2D1SolidColorBrush* iconBrush = nullptr;
    rt->CreateSolidColorBrush(pal.hoverBg, &hoverBrush);
    rt->CreateSolidColorBrush(
        g_hoverFolderBtn ? pal.textPrimary : pal.textSecondary, &iconBrush);

    if (g_hoverFolderBtn && hoverBrush) {
        rt->FillRoundedRectangle(D2D1_ROUNDED_RECT{folderRect, 6.0f, 6.0f},
                                 hoverBrush);
    }
    if (iconBrush) {
        float cx = (folderRect.left + folderRect.right) * 0.5f;
        float cy = (folderRect.top + folderRect.bottom) * 0.5f;
        D2D1_RECT_F body{cx - 6.0f, cy - 3.0f, cx + 6.0f, cy + 5.0f};
        rt->DrawRoundedRectangle(D2D1_ROUNDED_RECT{body, 1.5f, 1.5f}, iconBrush,
                                 1.4f);
        rt->FillRectangle(
            D2D1_RECT_F{cx - 6.0f, cy - 5.0f, cx - 0.5f, cy - 3.0f}, iconBrush);
    }

    SafeRelease(hoverBrush);
    SafeRelease(iconBrush);
}

DaySummary GetDaySummary(int dayIdx) {
    if (dayIdx >= 0 && dayIdx < kMaxHistoryPastDays) {
        return g_pastDays[static_cast<size_t>(dayIdx)];
    }
    DaySummary today;
    today.dateString = g_dailyStats.dateString;
    today.shortLabel = L"Today";
    today.fullLabel = L"Today";
    today.totalSeconds = g_dailyStats.totalScreenTimeSeconds;
    return today;
}

const DailyStats& GetDisplayedStats() {
    return (g_selectedDayIndex >= 0 && g_selectedDayIndex < kTodayDayIndex)
               ? g_viewedDayStats
               : g_dailyStats;
}

std::vector<AppUsageRecord> GetSortedDisplayedApps() {
    const DailyStats& stats = GetDisplayedStats();
    std::vector<AppUsageRecord> sorted;
    sorted.reserve(stats.apps.size());
    for (const auto& pair : stats.apps) {
        if (pair.second.activeSeconds > 0 &&
            !IsIgnoredExeName(pair.second.exeName)) {
            sorted.push_back(pair.second);
        }
    }
    std::sort(sorted.begin(), sorted.end(),
              [](const AppUsageRecord& a, const AppUsageRecord& b) {
                  return a.activeSeconds > b.activeSeconds;
              });
    return sorted;
}

float ComputeFlyoutHeightDip(size_t appCount) {
    int visibleRows = (std::min)(
        kMaxVisibleAppRows, static_cast<int>((std::max)(size_t{1}, appCount)));
    float appsInnerHeight =
        30.0f + visibleRows * kAppRowHeightDip +
        (std::max)(0, visibleRows - 1) * kAppRowGapDip + 4.0f;
    float appsCardHeight = kCardPadDip * 2.0f + appsInnerHeight;

    float onboardingExtra =
        (g_onboardingStep == 1 || g_onboardingStep == 2)
            ? (kCardGapDip + kOnboardingCardHeightDip)
            : 0.0f;

    return kOuterPadDip * 2.0f + kHeaderHeightDip + kCardGapDip +
           kHeroCardHeightDip + kCardGapDip + kChartCardHeightDip +
           kCardGapDip + appsCardHeight + onboardingExtra;
}

void UpdateFlyoutDwmChrome(HWND hwnd, const ThemePalette& pal) {
    BOOL dark = pal.isDark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &dark, sizeof(dark));
    DWORD corner = kDwmwcpRound;
    DwmSetWindowAttribute(hwnd, kDwmwaWindowCornerPreference, &corner,
                          sizeof(corner));
    DwmSetWindowAttribute(hwnd, kDwmwaBorderColor, &pal.dwmBorder,
                          sizeof(pal.dwmBorder));
}

void RenderFlyout(HWND hwnd) {
    if (!EnsureGraphicsFactories()) {
        return;
    }
    UINT dpi = GetDpiForWindow(hwnd);
    if (dpi == 0) {
        dpi = 96;
    }
    g_flyoutDpiScale = dpi / 96.0f;
    if (!EnsureTextFormats(dpi)) {
        return;
    }

    RECT rcClient{};
    GetClientRect(hwnd, &rcClient);
    D2D1_SIZE_U pixelSize{
        static_cast<UINT32>((std::max)(1L, rcClient.right - rcClient.left)),
        static_cast<UINT32>((std::max)(1L, rcClient.bottom - rcClient.top))};

    auto sortedApps = GetSortedDisplayedApps();
    int totalApps = static_cast<int>(sortedApps.size());
    int maxOffset = (std::max)(0, totalApps - kMaxVisibleAppRows);
    g_appScrollOffset = std::clamp(g_appScrollOffset, 0, maxOffset);
    int visibleRowsPre = (std::min)(
        kMaxVisibleAppRows, static_cast<int>((std::max)(size_t{1}, sortedApps.size())));
    if (!sortedApps.empty() && !g_metaResolveTimerActive &&
        HasPendingVisibleAppMetadata(sortedApps, g_appScrollOffset,
                                     visibleRowsPre)) {
        if (SetTimer(hwnd, kTimerResolveMeta, 25, nullptr) != 0) {
            g_metaResolveTimerActive = true;
        }
    }

    if (!g_renderTarget) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps{};
        rtProps.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
        rtProps.dpiX = static_cast<float>(dpi);
        rtProps.dpiY = static_cast<float>(dpi);

        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps{};
        hwndProps.hwnd = hwnd;
        hwndProps.pixelSize = pixelSize;

        if (FAILED(g_d2dFactory->CreateHwndRenderTarget(rtProps, hwndProps,
                                                        &g_renderTarget)) ||
            !g_renderTarget) {
            return;
        }
    } else {
        g_renderTarget->Resize(pixelSize);
    }

    ThemePalette pal = GetActivePalette();
    UpdateFlyoutDwmChrome(hwnd, pal);

    ID2D1SolidColorBrush* solid = nullptr;
    if (FAILED(g_renderTarget->CreateSolidColorBrush(pal.card, &solid)) ||
        !solid) {
        return;
    }
    auto fillRR = [&](const D2D1_RECT_F& r, float rad, D2D1_COLOR_F col) {
        solid->SetColor(col);
        g_renderTarget->FillRoundedRectangle(D2D1_ROUNDED_RECT{r, rad, rad},
                                             solid);
    };
    auto drawRR = [&](const D2D1_RECT_F& r, float rad, D2D1_COLOR_F col,
                      float w = 1.0f) {
        solid->SetColor(col);
        g_renderTarget->DrawRoundedRectangle(D2D1_ROUNDED_RECT{r, rad, rad},
                                             solid, w);
    };
    auto drawCard = [&](const D2D1_RECT_F& r, bool highlight) {
        fillRR(r, kCardRadiusDip, pal.card);
        drawRR(r, kCardRadiusDip,
               highlight ? pal.cardBorderAccent : pal.cardBorder,
               highlight ? 1.4f : 1.0f);
    };

    g_renderTarget->BeginDraw();
    g_renderTarget->Clear(pal.canvas);

    const float contentWidth = kFlyoutWidthDip - kOuterPadDip * 2.0f;
    float y = kOuterPadDip;

    int windowStart = std::clamp(g_chartWindowStart, g_historyWindowStartMin,
                                 kDefaultChartWindowStart);
    g_chartWindowStart = windowStart;

    std::array<DaySummary, kHistoryWindowDays> week;
    for (size_t i = 0; i < kHistoryWindowDays; ++i) {
        week[i] = GetDaySummary(windowStart + static_cast<int>(i));
    }

    int selectedIdx =
        (g_selectedDayIndex >= 0 && g_selectedDayIndex <= kTodayDayIndex)
            ? g_selectedDayIndex
            : kTodayDayIndex;
    bool isPastDay = (selectedIdx < kTodayDayIndex);
    DaySummary selectedDaySummary = GetDaySummary(selectedIdx);
    const DailyStats& activeStats = GetDisplayedStats();
    std::wstring upperSelectedDay = selectedDaySummary.fullLabel;
    for (WCHAR& ch : upperSelectedDay) {
        ch = static_cast<WCHAR>(std::towupper(ch));
    }

    // 1. Header Bar
    {
        ID2D1Bitmap* logoBmp = GetOrCreateHeaderLogoBitmap();
        if (logoBmp) {
            D2D1_RECT_F logoRect{kOuterPadDip, y + 7.0f, kOuterPadDip + 22.0f,
                                 y + 29.0f};
            g_renderTarget->DrawBitmap(
                logoBmp, logoRect, 1.0f,
                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            solid->SetColor(pal.accentPrimary);
            g_renderTarget->DrawEllipse(
                D2D1_ELLIPSE{
                    D2D1_POINT_2F{kOuterPadDip + 11.0f,
                                  y + kHeaderHeightDip * 0.5f},
                    8.0f, 8.0f},
                solid, 2.0f);
        }

        DrawTextBox(g_renderTarget, L"TimeTrack", g_fmtTitle,
                    D2D1_RECT_F{kOuterPadDip + 30.0f, y, kOuterPadDip + 126.0f,
                                y + kHeaderHeightDip},
                    pal.textPrimary);

        if (isPastDay) {
            g_todayPillRect = D2D1_RECT_F{kOuterPadDip + 124.0f, y + 8.0f,
                                          kOuterPadDip + 228.0f,
                                          y + kHeaderHeightDip - 8.0f};
            fillRR(g_todayPillRect, 10.0f,
                   g_hoverTodayBtn ? pal.hoverBg : pal.trackBg);
            drawRR(g_todayPillRect, 10.0f,
                   g_hoverTodayBtn ? pal.accentMint : pal.accentForest, 1.0f);
            DrawTextBox(g_renderTarget, L"< Back to Today", g_fmtCenterSmall,
                        g_todayPillRect,
                        g_hoverTodayBtn ? pal.accentMint : pal.textPrimary);
        } else {
            g_todayPillRect = D2D1_RECT_F{};
            std::wstring statusLabel = g_isUserIdle ? L"Idle" : L"Tracking";
            D2D1_COLOR_F statusColor =
                g_isUserIdle ? pal.amber : pal.accentLime;
            D2D1_RECT_F pillRect{kOuterPadDip + 124.0f, y + 8.0f,
                                 kOuterPadDip + 198.0f,
                                 y + kHeaderHeightDip - 8.0f};
            fillRR(pillRect, 10.0f, pal.trackBg);
            solid->SetColor(statusColor);
            g_renderTarget->FillEllipse(
                D2D1_ELLIPSE{D2D1_POINT_2F{pillRect.left + 11.0f,
                                           (pillRect.top + pillRect.bottom) *
                                               0.5f},
                             3.0f, 3.0f},
                solid);
            DrawTextBox(g_renderTarget, statusLabel, g_fmtSmall,
                        D2D1_RECT_F{pillRect.left + 18.0f, pillRect.top,
                                    pillRect.right - 6.0f, pillRect.bottom},
                        pal.textSecondary);
        }

        float rightEdge = kOuterPadDip + contentWidth;
        g_folderBtnRect = D2D1_RECT_F{rightEdge - 28.0f, y + 4.0f, rightEdge,
                                      y + kHeaderHeightDip - 4.0f};
        DrawHeaderIcons(g_renderTarget, pal, g_folderBtnRect);
    }

    y += kHeaderHeightDip + kCardGapDip;

    // 2. First-Run Top Overlay Guide (shown once on top below header)
    if (g_onboardingStep == 1 || g_onboardingStep == 2) {
        D2D1_RECT_F guideCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                              y + kOnboardingCardHeightDip};
        D2D1_COLOR_F overlayBg =
            pal.isDark ? Rgba(0x13, 0x1A, 0x16) : Rgba(0xEC, 0xF3, 0xEE);
        fillRR(guideCard, kCardRadiusDip, overlayBg);
        drawRR(guideCard, kCardRadiusDip, pal.cardBorderAccent, 1.3f);

        bool isStepOne = (g_onboardingStep == 1);
        const WCHAR* stepTitle =
            isStepOne ? L"QUICK GUIDE  1/2" : L"QUICK GUIDE  2/2";
        const WCHAR* stepBody =
            isStepOne
                ? L"Scroll or drag apps to view all. Hover rows for opens."
                : ((g_settings.historyDays > kHistoryWindowDays)
                       ? L"Click bars or slide chart for 5-week history. Right-click icon to reset."
                       : L"Click any day bar to view history. Right-click icon to reset.");

        float btnW = 54.0f;
        float btnRight = guideCard.right - 12.0f;
        g_guideNextBtnRect =
            D2D1_RECT_F{btnRight - btnW, guideCard.top + 14.0f, btnRight,
                        guideCard.bottom - 14.0f};
        g_guideSkipBtnRect =
            isStepOne
                ? D2D1_RECT_F{btnRight - btnW - 42.0f, guideCard.top + 14.0f,
                              btnRight - btnW - 6.0f, guideCard.bottom - 14.0f}
                : D2D1_RECT_F{};

        float bodyRight =
            isStepOne ? (g_guideSkipBtnRect.left - 8.0f)
                      : (g_guideNextBtnRect.left - 8.0f);
        DrawTextBox(g_renderTarget, stepTitle, g_fmtSection,
                    D2D1_RECT_F{guideCard.left + kCardPadDip,
                                guideCard.top + 8.0f, bodyRight,
                                guideCard.top + 22.0f},
                    pal.accentMint);
        DrawTextBox(g_renderTarget, stepBody,
                    g_fmtGuideBody ? g_fmtGuideBody : g_fmtSmall,
                    D2D1_RECT_F{guideCard.left + kCardPadDip,
                                guideCard.top + 23.0f, bodyRight,
                                guideCard.bottom - 6.0f},
                    pal.textSecondary);

        if (isStepOne) {
            if (g_hoverGuideSkipBtn) {
                fillRR(g_guideSkipBtnRect, 6.0f, pal.trackBg);
            }
            DrawTextBox(g_renderTarget, L"Skip", g_fmtCenterSmall,
                        g_guideSkipBtnRect,
                        g_hoverGuideSkipBtn ? pal.textPrimary : pal.textMuted);
        }

        D2D1_COLOR_F pillBg =
            g_hoverGuideNextBtn ? pal.accentLime : pal.accentForest;
        D2D1_COLOR_F pillFg =
            g_hoverGuideNextBtn ? Rgba(0x0D, 0x10, 0x0E)
                                : Rgba(0xF2, 0xF5, 0xF3);
        fillRR(g_guideNextBtnRect, 7.0f, pillBg);
        DrawTextBox(g_renderTarget, isStepOne ? L"Next" : L"Got it",
                    g_fmtCenterSmall, g_guideNextBtnRect, pillFg);

        y += kOnboardingCardHeightDip + kCardGapDip;
    } else {
        g_guideNextBtnRect = D2D1_RECT_F{};
        g_guideSkipBtnRect = D2D1_RECT_F{};
    }

    // 3. Hero Card (Focus/Goal Ring + Today Total + Unlocks + vs Yesterday)
    {
        D2D1_RECT_F heroCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                             y + kHeroCardHeightDip};
        drawCard(heroCard, false);

        const float ringRadius = 34.0f;
        D2D1_POINT_2F ringCenter{heroCard.left + kCardPadDip + 40.0f,
                                 heroCard.top + kHeroCardHeightDip * 0.5f};
        solid->SetColor(pal.trackBg);
        g_renderTarget->DrawEllipse(
            D2D1_ELLIPSE{ringCenter, ringRadius, ringRadius}, solid, 7.0f);

        uint32_t totalSec = activeStats.totalScreenTimeSeconds;
        uint32_t goalSec =
            static_cast<uint32_t>((std::max)(0, g_settings.dailyGoalMinutes)) *
            60U;
        D2D1_COLOR_F ringColor = pal.accentPrimary;
        std::wstring ringText;

        if (goalSec > 0) {
            float progress =
                static_cast<float>(totalSec) / static_cast<float>(goalSec);
            uint32_t pct = static_cast<uint32_t>(std::lround(progress * 100.0f));
            if (progress >= 1.0f) {
                ringColor = pal.coral;
            } else if (progress >= 0.8f) {
                ringColor = pal.amber;
            }
            WCHAR pctBuf[16];
            StringCchPrintfW(pctBuf, ARRAYSIZE(pctBuf), L"%u%%", pct);
            ringText = pctBuf;
            DrawArcRing(g_renderTarget, ringCenter, ringRadius, 7.0f,
                        (std::min)(1.0f, progress), ringColor);
        } else {
            WCHAR appBuf[16];
            StringCchPrintfW(appBuf, ARRAYSIZE(appBuf), L"%zu",
                             sortedApps.size());
            ringText = appBuf;

            if (totalSec > 0 && !sortedApps.empty()) {
                uint32_t denom = (std::max)(1U, totalSec);
                std::vector<std::pair<float, D2D1_COLOR_F>> segs;
                size_t topTake = (std::min)(size_t{3}, sortedApps.size());
                uint32_t topSum = 0;
                for (size_t s = 0; s < topTake; ++s) {
                    float frac =
                        static_cast<float>(sortedApps[s].activeSeconds) /
                        static_cast<float>(denom);
                    topSum += sortedApps[s].activeSeconds;
                    D2D1_COLOR_F col =
                        (s == 0)
                            ? (pal.isDark ? pal.accentLime : pal.accentForest)
                            : ((s == 1) ? pal.accentPrimary
                                        : AppRankColor(2, pal));
                    if (frac > 0.02f) {
                        segs.push_back({frac, col});
                    }
                }
                if (denom > topSum) {
                    float rem = static_cast<float>(denom - topSum) /
                                static_cast<float>(denom);
                    if (rem > 0.02f) {
                        segs.push_back({rem, pal.barMuted});
                    }
                }
                if (segs.size() <= 1) {
                    DrawArcRing(g_renderTarget, ringCenter, ringRadius, 7.0f,
                                1.0f,
                                pal.isDark ? pal.accentLime
                                           : pal.accentPrimary);
                } else {
                    float gap = 0.015f;
                    float curStart = 0.0f;
                    for (const auto& seg : segs) {
                        float span = (std::max)(0.01f, seg.first - gap);
                        DrawArcSegment(g_renderTarget, ringCenter, ringRadius,
                                       7.0f, curStart, span, seg.second, false);
                        curStart += seg.first;
                    }
                }
            }
        }
        DrawTextBox(
            g_renderTarget, ringText, g_fmtRingPct,
            D2D1_RECT_F{ringCenter.x - 28.0f, ringCenter.y - 16.0f,
                        ringCenter.x + 28.0f, ringCenter.y + 4.0f},
            pal.textPrimary);
        DrawTextBox(
            g_renderTarget, (goalSec > 0) ? L"OF GOAL" : L"APPS",
            g_fmtCenterSmall,
            D2D1_RECT_F{ringCenter.x - 28.0f, ringCenter.y + 4.0f,
                        ringCenter.x + 28.0f, ringCenter.y + 20.0f},
            pal.textMuted);

        // Right metrics column
        float colLeft = heroCard.left + kCardPadDip + 96.0f;
        float colRight = heroCard.right - kCardPadDip;
        std::wstring heroTitle = isPastDay
                                     ? (upperSelectedDay + L" SCREEN TIME")
                                     : std::wstring(L"TODAY'S SCREEN TIME");
        DrawTextBox(g_renderTarget, heroTitle, g_fmtSection,
                    D2D1_RECT_F{colLeft, heroCard.top + 13.0f, colRight,
                                heroCard.top + 28.0f},
                    isPastDay ? pal.accentMint : pal.textMuted);

        // Split main h/m and live seconds
        uint32_t hrs = totalSec / 3600;
        uint32_t mins = (totalSec % 3600) / 60;
        uint32_t secs = totalSec % 60;
        WCHAR mainTimeBuf[32];
        WCHAR secBuf[16];
        if (hrs > 0) {
            StringCchPrintfW(mainTimeBuf, ARRAYSIZE(mainTimeBuf), L"%uh %um",
                             hrs, mins);
            StringCchPrintfW(secBuf, ARRAYSIZE(secBuf), L"%02us", secs);
        } else {
            StringCchPrintfW(mainTimeBuf, ARRAYSIZE(mainTimeBuf), L"%um", mins);
            StringCchPrintfW(secBuf, ARRAYSIZE(secBuf), L"%02us", secs);
        }

        float measuredMainW = 74.0f;
        DrawTextBox(g_renderTarget, mainTimeBuf, g_fmtHeroValue,
                    D2D1_RECT_F{colLeft, heroCard.top + 29.0f, colRight - 40.0f,
                                heroCard.top + 64.0f},
                    pal.textPrimary, &measuredMainW);

        float secLeft = colLeft + measuredMainW + 6.0f;
        DrawTextBox(g_renderTarget, secBuf, g_fmtHeroSec,
                    D2D1_RECT_F{secLeft, heroCard.top + 43.0f, colRight,
                                heroCard.top + 64.0f},
                    pal.textSecondary);

        // Sub-row: Unlocks + vs Prior Day
        WCHAR unlockBuf[32];
        StringCchPrintfW(unlockBuf, ARRAYSIZE(unlockBuf), L"%u %s",
                         activeStats.unlockCount,
                         (activeStats.unlockCount == 1) ? L"unlock"
                                                        : L"unlocks");

        uint32_t prevSec = (selectedIdx > g_historyWindowStartMin)
                               ? GetDaySummary(selectedIdx - 1).totalSeconds
                               : 0;
        std::wstring deltaText = (selectedIdx <= g_historyWindowStartMin)
                                     ? L"History view"
                                     : L"No prior day";
        D2D1_COLOR_F deltaColor = pal.textMuted;
        if (selectedIdx > g_historyWindowStartMin && prevSec > 0) {
            const WCHAR* deltaSuffix = isPastDay ? L" vs prev" : L" vs yday";
            if (totalSec <= prevSec) {
                uint32_t diff = prevSec - totalSec;
                deltaText = L"-" + FormatDuration(diff) + deltaSuffix;
                deltaColor = pal.emerald;
            } else {
                uint32_t diff = totalSec - prevSec;
                deltaText = L"+" + FormatDuration(diff) + deltaSuffix;
                deltaColor = pal.amber;
            }
        }

        DrawTextBox(g_renderTarget, unlockBuf, g_fmtSmall,
                    D2D1_RECT_F{colLeft, heroCard.top + 67.0f, colLeft + 84.0f,
                                heroCard.top + 84.0f},
                    pal.textSecondary);
        DrawTextBox(g_renderTarget, deltaText, g_fmtSmall,
                    D2D1_RECT_F{colLeft + 84.0f, heroCard.top + 67.0f, colRight,
                                heroCard.top + 84.0f},
                    deltaColor);

        std::wstring goalText;
        if (goalSec > 0) {
            goalText = L"Goal: " + FormatDuration(goalSec);
        } else if (!sortedApps.empty() && totalSec > 0) {
            std::wstring topName =
                TruncateWithEllipsis(GetFriendlyAppName(sortedApps[0].exeName), 22);
            uint32_t topPct = static_cast<uint32_t>(std::lround(
                (static_cast<double>(sortedApps[0].activeSeconds) * 100.0) /
                totalSec));
            WCHAR topBuf[64];
            StringCchPrintfW(topBuf, ARRAYSIZE(topBuf), L"Top focus: %s (%u%%)",
                             topName.c_str(), (std::max)(1U, topPct));
            goalText = topBuf;
        } else {
            goalText = L"Active time & focus split";
        }
        DrawTextBox(g_renderTarget, goalText, g_fmtSmall,
                    D2D1_RECT_F{colLeft, heroCard.top + 85.0f, colRight,
                                heroCard.top + 102.0f},
                    pal.textMuted);
    }

    y += kHeroCardHeightDip + kCardGapDip;

    // 4. Last 7 Days / Sliding History Bar Chart Card
    {
        D2D1_RECT_F chartCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                              y + kChartCardHeightDip};
        g_chartCardRect = chartCard;
        drawCard(chartCard, g_onboardingStep == 2);

        uint32_t sumSec = 0;
        uint32_t maxSec = 600;  // 10m floor so empty chart scales sensibly
        uint32_t goalSec =
            static_cast<uint32_t>((std::max)(0, g_settings.dailyGoalMinutes)) *
            60U;
        if (goalSec > 0) {
            maxSec = (std::max)(maxSec, goalSec);
        }
        for (const auto& d : week) {
            sumSec += d.totalSeconds;
            maxSec = (std::max)(maxSec, d.totalSeconds);
        }
        uint32_t avgSec = sumSec / kHistoryWindowDays;

        bool canSlideChart =
            (g_historyWindowStartMin < kDefaultChartWindowStart);
        std::wstring chartTitle = L"LAST 7 DAYS";
        if (windowStart < kDefaultChartWindowStart) {
            auto extractMd = [](const std::wstring& full) {
                size_t sp = full.find(L' ');
                return (sp != std::wstring::npos && sp + 1 < full.size())
                           ? full.substr(sp + 1)
                           : full;
            };
            chartTitle = extractMd(week[0].fullLabel) + L" - " +
                         extractMd(week[kHistoryWindowDays - 1].fullLabel);
        }
        DrawTextBox(g_renderTarget, chartTitle, g_fmtSection,
                    D2D1_RECT_F{chartCard.left + kCardPadDip,
                                chartCard.top + 10.0f,
                                chartCard.left + 114.0f, chartCard.top + 26.0f},
                    (windowStart < kDefaultChartWindowStart) ? pal.accentMint
                                                             : pal.textMuted);

        float rightLabelLeft = chartCard.left + 130.0f;
        if (canSlideChart) {
            bool canPrev = (windowStart > g_historyWindowStartMin);
            bool canNext = (windowStart < kDefaultChartWindowStart);
            float navLeft = chartCard.left + kCardPadDip + 86.0f;
            g_chartPrevBtnRect =
                D2D1_RECT_F{navLeft, chartCard.top + 9.0f, navLeft + 18.0f,
                            chartCard.top + 25.0f};
            g_chartNextBtnRect =
                D2D1_RECT_F{navLeft + 22.0f, chartCard.top + 9.0f,
                            navLeft + 40.0f, chartCard.top + 25.0f};
            rightLabelLeft = g_chartNextBtnRect.right + 6.0f;

            auto drawNavChevron = [&](const D2D1_RECT_F& r, bool isPrev,
                                      bool enabled, bool hovered) {
                D2D1_COLOR_F bg =
                    (enabled && hovered) ? pal.hoverBg : pal.trackBg;
                fillRR(r, 4.0f, bg);
                if (enabled && hovered) {
                    drawRR(r, 4.0f, pal.accentForest, 1.0f);
                }
                D2D1_COLOR_F fg =
                    !enabled ? pal.textMuted
                             : (hovered ? pal.accentMint : pal.textSecondary);
                if (!enabled) {
                    fg.a *= 0.4f;
                }
                solid->SetColor(fg);
                float cx = (r.left + r.right) * 0.5f;
                float cy = (r.top + r.bottom) * 0.5f;
                float dir = isPrev ? 1.0f : -1.0f;
                D2D1_POINT_2F p1{cx + 1.8f * dir, cy - 3.2f};
                D2D1_POINT_2F p2{cx - 1.8f * dir, cy};
                D2D1_POINT_2F p3{cx + 1.8f * dir, cy + 3.2f};
                g_renderTarget->DrawLine(p1, p2, solid, 1.4f);
                g_renderTarget->DrawLine(p2, p3, solid, 1.4f);
            };
            drawNavChevron(g_chartPrevBtnRect, true, canPrev,
                           g_hoverChartPrevBtn);
            drawNavChevron(g_chartNextBtnRect, false, canNext,
                           g_hoverChartNextBtn);
        } else {
            g_chartPrevBtnRect = D2D1_RECT_F{};
            g_chartNextBtnRect = D2D1_RECT_F{};
        }

        std::wstring chartRightLabel;
        D2D1_COLOR_F chartRightColor = pal.textSecondary;
        if (g_hoveredBarIndex >= 0 && g_hoveredBarIndex < kHistoryWindowDays) {
            const auto& hd = week[static_cast<size_t>(g_hoveredBarIndex)];
            chartRightLabel =
                hd.fullLabel + L": " + FormatDuration(hd.totalSeconds);
            chartRightColor = pal.accentMint;
        } else if (isPastDay) {
            chartRightLabel = selectedDaySummary.fullLabel + L": " +
                              FormatDuration(selectedDaySummary.totalSeconds);
            chartRightColor = pal.accentMint;
        } else {
            chartRightLabel = L"7d avg: " + FormatDuration(avgSec);
        }
        DrawTextBox(g_renderTarget, chartRightLabel, g_fmtSmallRight,
                    D2D1_RECT_F{rightLabelLeft, chartCard.top + 10.0f,
                                chartCard.right - kCardPadDip,
                                chartCard.top + 26.0f},
                    chartRightColor);

        float plotLeft = chartCard.left + kCardPadDip;
        float plotRight = chartCard.right - kCardPadDip;
        float plotTop = chartCard.top + 34.0f;
        float plotBottom = chartCard.bottom - 26.0f;
        float plotHeight = plotBottom - plotTop;
        float slotWidth =
            (plotRight - plotLeft) / static_cast<float>(kHistoryWindowDays);
        g_chartSlotWidth = slotWidth;
        float barWidth = 26.0f;

        for (size_t i = 0; i < kHistoryWindowDays; ++i) {
            float cx = plotLeft + slotWidth * (static_cast<float>(i) + 0.5f);
            float barLeft = cx - barWidth * 0.5f;
            float barRight = cx + barWidth * 0.5f;

            g_chartBarRects[i] =
                D2D1_RECT_F{barLeft - 4.0f, plotTop, barRight + 4.0f,
                            chartCard.bottom - 6.0f};

            if (g_hoveredBarIndex == static_cast<int>(i)) {
                fillRR(D2D1_RECT_F{barLeft - 3.0f, plotTop, barRight + 3.0f,
                                   plotBottom + 2.0f},
                       5.0f, pal.hoverBg);
            }
        }

        // Subtle dashed reference line (goal if set, else 7-day average)
        uint32_t refSec = (goalSec > 0) ? goalSec : avgSec;
        if (refSec > 0 && g_d2dFactory) {
            float refRatio =
                std::clamp(static_cast<float>(refSec) / maxSec, 0.0f, 1.0f);
            float refY = plotBottom - refRatio * plotHeight;
            ID2D1StrokeStyle* dashed = nullptr;
            D2D1_STROKE_STYLE_PROPERTIES dsp{};
            dsp.dashStyle = D2D1_DASH_STYLE_DASH;
            g_d2dFactory->CreateStrokeStyle(&dsp, nullptr, 0, &dashed);
            D2D1_COLOR_F refCol = pal.textMuted;
            refCol.a = 0.45f;
            solid->SetColor(refCol);
            g_renderTarget->DrawLine(D2D1_POINT_2F{plotLeft, refY},
                                     D2D1_POINT_2F{plotRight, refY}, solid,
                                     1.0f, dashed);
            if (dashed) {
                dashed->Release();
            }
        }

        for (size_t i = 0; i < kHistoryWindowDays; ++i) {
            float cx = plotLeft + slotWidth * (static_cast<float>(i) + 0.5f);
            float barLeft = cx - barWidth * 0.5f;
            float barRight = cx + barWidth * 0.5f;
            int barDayIdx = windowStart + static_cast<int>(i);
            bool isSelected = (barDayIdx == selectedIdx);
            bool isBarToday = (barDayIdx == kTodayDayIndex);
            bool isHovered = (g_hoveredBarIndex == static_cast<int>(i));

            float ratio =
                static_cast<float>(week[i].totalSeconds) / maxSec;
            float barH = (week[i].totalSeconds > 0)
                             ? (std::max)(4.0f, ratio * plotHeight)
                             : 3.0f;
            D2D1_RECT_F barRect{barLeft, plotBottom - barH, barRight,
                                plotBottom};

            D2D1_COLOR_F barColor = pal.barMuted;
            bool useSelectedGrad = false;
            if (isSelected) {
                if (isBarToday && goalSec > 0 &&
                    week[i].totalSeconds >= goalSec) {
                    barColor = pal.coral;
                } else if (week[i].totalSeconds > 0) {
                    useSelectedGrad = true;
                } else {
                    barColor = pal.accentPrimary;
                }
            } else if (isHovered) {
                barColor = pal.accentPrimary;
            } else if (isBarToday && week[i].totalSeconds > 0) {
                barColor = pal.accentForest;
            } else if (week[i].totalSeconds == 0) {
                barColor = pal.trackBg;
            }

            if (useSelectedGrad) {
                ID2D1LinearGradientBrush* gradBrush = CreateJadeLimeGradientBrush(
                    g_renderTarget, D2D1_POINT_2F{barLeft, barRect.bottom},
                    D2D1_POINT_2F{barLeft, barRect.top}, pal);
                if (gradBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{barRect, 4.0f, 4.0f}, gradBrush);
                    gradBrush->Release();
                } else {
                    useSelectedGrad = false;
                }
            }
            if (!useSelectedGrad) {
                fillRR(barRect, 4.0f, barColor);
            }

            D2D1_COLOR_F dayTextColor =
                (isSelected || isHovered)
                    ? pal.accentMint
                    : (isBarToday ? pal.textPrimary : pal.textMuted);
            DrawTextBox(g_renderTarget, week[i].shortLabel, g_fmtCenterSmall,
                        D2D1_RECT_F{barLeft - 6.0f, plotBottom + 4.0f,
                                    barRight + 6.0f, chartCard.bottom - 6.0f},
                        dayTextColor);
        }
    }

    y += kChartCardHeightDip + kCardGapDip;

    // 5. Top Apps Today Card
    {
        int visibleRows = (std::min)(
            kMaxVisibleAppRows, static_cast<int>((std::max)(size_t{1},
                                                            sortedApps.size())));
        float appsInnerHeight =
            30.0f + visibleRows * kAppRowHeightDip +
            (std::max)(0, visibleRows - 1) * kAppRowGapDip + 4.0f;
        float appsCardHeight = kCardPadDip * 2.0f + appsInnerHeight;

        D2D1_RECT_F appsCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                             y + appsCardHeight};
        drawCard(appsCard, g_onboardingStep == 1);

        std::wstring appsTitle = isPastDay
                                     ? (L"TOP APPS (" + upperSelectedDay + L")")
                                     : std::wstring(L"TOP APPS TODAY");
        DrawTextBox(g_renderTarget, appsTitle, g_fmtSection,
                    D2D1_RECT_F{appsCard.left + kCardPadDip,
                                appsCard.top + 11.0f,
                                appsCard.left + 190.0f, appsCard.top + 27.0f},
                    pal.textMuted);

        WCHAR countBuf[48];
        if (totalApps > kMaxVisibleAppRows) {
            StringCchPrintfW(countBuf, ARRAYSIZE(countBuf),
                             L"%d-%d of %d apps", g_appScrollOffset + 1,
                             (std::min)(totalApps,
                                        g_appScrollOffset + kMaxVisibleAppRows),
                             totalApps);
        } else {
            StringCchPrintfW(countBuf, ARRAYSIZE(countBuf), L"%d %s",
                             totalApps, (totalApps == 1) ? L"app" : L"apps");
        }
        DrawTextBox(g_renderTarget, countBuf, g_fmtSmallRight,
                    D2D1_RECT_F{appsCard.left + 160.0f, appsCard.top + 11.0f,
                                appsCard.right - kCardPadDip,
                                appsCard.top + 27.0f},
                    pal.textMuted);

        float rowLeft = appsCard.left + kCardPadDip;
        float rowRight =
            appsCard.right - ((totalApps > kMaxVisibleAppRows) ? 18.0f : kCardPadDip);
        float rowY = appsCard.top + kCardPadDip + 28.0f;
        g_appsListRect =
            D2D1_RECT_F{appsCard.left, rowY, appsCard.right,
                        appsCard.bottom - kCardPadDip};
        g_visibleAppRowsRendered = 0;

        if (sortedApps.empty()) {
            std::wstring emptyMsg =
                isPastDay ? (L"No activity recorded for " +
                             selectedDaySummary.fullLabel + L".")
                          : std::wstring(
                                L"Use any application to start building "
                                L"today's breakdown.");
            DrawTextBox(
                g_renderTarget, emptyMsg,
                g_fmtSmall,
                D2D1_RECT_F{rowLeft, rowY, rowRight, rowY + kAppRowHeightDip},
                pal.textSecondary);
        } else {
            uint32_t maxAppSec = (std::max)(1U, sortedApps[0].activeSeconds);
            uint32_t totalScreenSec =
                (std::max)(1U, activeStats.totalScreenTimeSeconds);

            for (int r = 0; r < visibleRows; ++r) {
                int idx = g_appScrollOffset + r;
                if (idx >= totalApps) {
                    break;
                }
                g_visibleAppRowsRendered++;
                const auto& app = sortedApps[static_cast<size_t>(idx)];
                std::wstring appKey = ToLowerAscii(app.exeName);
                std::wstring friendly = GetFriendlyAppName(app.exeName);
                D2D1_COLOR_F rankColor =
                    AppRankColor(static_cast<size_t>(idx), pal);

                D2D1_RECT_F rowRect{rowLeft - 4.0f, rowY - 2.0f,
                                    rowRight + 4.0f,
                                    rowY + kAppRowHeightDip - 2.0f};
                bool rowHovered = (g_hoveredAppRow == r);
                if (rowHovered) {
                    fillRR(rowRect, 8.0f, pal.hoverBg);
                }

                // App icon (24x24) or styled monogram tile
                D2D1_RECT_F iconRect{rowLeft, rowY + 6.0f, rowLeft + 24.0f,
                                     rowY + 30.0f};
                ID2D1Bitmap* iconBmp = GetOrCreateD2DIcon(appKey);
                if (iconBmp) {
                    g_renderTarget->DrawBitmap(
                        iconBmp, iconRect, 1.0f,
                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else {
                    D2D1_COLOR_F tileFill = rankColor;
                    tileFill.a = 0.22f;
                    fillRR(iconRect, 6.0f, tileFill);
                    std::wstring initial =
                        friendly.empty() ? L"?" : friendly.substr(0, 1);
                    initial[0] = static_cast<WCHAR>(std::towupper(initial[0]));
                    DrawTextBox(g_renderTarget, initial, g_fmtCenterSmall,
                                iconRect, rankColor);
                }

                float textLeft = rowLeft + 34.0f;
                float textRight = rowRight;

                double rawPct =
                    (static_cast<double>(app.activeSeconds) * 100.0) /
                    totalScreenSec;
                WCHAR pctBuf[16];
                if (app.activeSeconds > 0 && rawPct < 1.0) {
                    StringCchCopyW(pctBuf, ARRAYSIZE(pctBuf), L"<1%");
                } else {
                    uint32_t sharePct =
                        static_cast<uint32_t>(std::lround(rawPct));
                    StringCchPrintfW(pctBuf, ARRAYSIZE(pctBuf), L"%u%%",
                                     sharePct);
                }

                std::wstring durStr = FormatDuration(app.activeSeconds);

                // Fixed-width aligned right columns (never shift on hover)
                float pctLeft = textRight - 36.0f;
                float durRight = textRight - 42.0f;
                float durLeft = textRight - 104.0f;
                float nameRight = durLeft - 6.0f;

                if (rowHovered && app.focusCount > 0) {
                    WCHAR focusBuf[32];
                    StringCchPrintfW(focusBuf, ARRAYSIZE(focusBuf),
                                     L" · %ux", app.focusCount);
                    float maxNameW = (std::max)(40.0f, nameRight - textLeft - 46.0f);
                    float measuredNameW = 0.0f;
                    DrawTextBox(g_renderTarget, friendly, g_fmtBodyBold,
                                D2D1_RECT_F{textLeft, rowY + 1.0f,
                                            textLeft + maxNameW, rowY + 21.0f},
                                pal.textPrimary, &measuredNameW);
                    float usedNameW = (std::min)(maxNameW, measuredNameW);
                    DrawTextBox(g_renderTarget, focusBuf, g_fmtSmall,
                                D2D1_RECT_F{textLeft + usedNameW + 2.0f,
                                            rowY + 2.0f, nameRight,
                                            rowY + 21.0f},
                                pal.textMuted);
                } else {
                    DrawTextBox(g_renderTarget, friendly, g_fmtBodyBold,
                                D2D1_RECT_F{textLeft, rowY + 1.0f, nameRight,
                                            rowY + 21.0f},
                                pal.textPrimary);
                }

                DrawTextBox(g_renderTarget, durStr, g_fmtSmallRight,
                            D2D1_RECT_F{durLeft, rowY + 1.0f, durRight,
                                        rowY + 21.0f},
                            rowHovered ? pal.textPrimary : pal.textSecondary);
                DrawTextBox(g_renderTarget, pctBuf, g_fmtSmallRight,
                            D2D1_RECT_F{pctLeft, rowY + 1.0f, textRight,
                                        rowY + 21.0f},
                            rowHovered ? pal.accentMint : pal.textMuted);

                // Progress bar
                D2D1_RECT_F barBg{textLeft, rowY + 25.0f, textRight,
                                  rowY + 29.5f};
                fillRR(barBg, 2.25f, pal.trackBg);

                float fillRatio =
                    static_cast<float>(app.activeSeconds) / maxAppSec;
                float fillWidth = (std::max)(
                    5.0f, fillRatio * (barBg.right - barBg.left));
                D2D1_RECT_F barFill{barBg.left, barBg.top,
                                    barBg.left + fillWidth, barBg.bottom};
                if (idx == 0) {
                    ID2D1LinearGradientBrush* topGrad =
                        CreateJadeLimeGradientBrush(
                            g_renderTarget,
                            D2D1_POINT_2F{barFill.left, barFill.top},
                            D2D1_POINT_2F{barFill.right, barFill.top}, pal);
                    if (topGrad) {
                        g_renderTarget->FillRoundedRectangle(
                            D2D1_ROUNDED_RECT{barFill, 2.25f, 2.25f}, topGrad);
                        topGrad->Release();
                    }
                } else {
                    fillRR(barFill, 2.25f, rankColor);
                }

                rowY += kAppRowHeightDip + kAppRowGapDip;
            }

            if (totalApps > kMaxVisibleAppRows) {
                float trackTop = appsCard.top + kCardPadDip + 30.0f;
                float trackBottom = appsCard.bottom - kCardPadDip - 4.0f;
                float trackH = (std::max)(24.0f, trackBottom - trackTop);
                float trackX = appsCard.right - 8.5f;
                fillRR(D2D1_RECT_F{trackX, trackTop, trackX + 3.0f,
                                   trackBottom},
                       1.5f, pal.trackBg);
                float fracVisible = static_cast<float>(kMaxVisibleAppRows) /
                                    static_cast<float>(totalApps);
                float thumbH = (std::max)(18.0f, trackH * fracVisible);
                int maxScroll = (std::max)(1, totalApps - kMaxVisibleAppRows);
                float fracPos = static_cast<float>(g_appScrollOffset) /
                                static_cast<float>(maxScroll);
                float thumbTop = trackTop + fracPos * (trackH - thumbH);
                fillRR(D2D1_RECT_F{trackX, thumbTop, trackX + 3.0f,
                                   thumbTop + thumbH},
                       1.5f, g_isDraggingApps ? pal.accentMint : pal.barMuted);
            }
        }
    }

    HRESULT hrEnd = g_renderTarget->EndDraw();
    if (hrEnd == D2DERR_RECREATE_TARGET) {
        ReleaseD2DTargetAndBitmaps();
    }

    SafeRelease(solid);
}

void PositionAndShowFlyout() {
    if (!g_flyoutHwnd) {
        return;
    }

    if (!g_onboardingDone && g_onboardingStep == 0) {
        g_onboardingStep = 1;
    }

    auto sortedApps = GetSortedDisplayedApps();
    float heightDip = ComputeFlyoutHeightDip(sortedApps.size());

    UINT dpi = GetDpiForWindow(g_trayHwnd ? g_trayHwnd : g_flyoutHwnd);
    if (dpi == 0) {
        dpi = 96;
    }
    float scale = dpi / 96.0f;
    int widthPx = static_cast<int>(std::lround(kFlyoutWidthDip * scale));
    int heightPx = static_cast<int>(std::lround(heightDip * scale));

    POINT anchor{};
    RECT iconRect{};
    NOTIFYICONIDENTIFIER nii{};
    nii.cbSize = sizeof(nii);
    bool gotRect = false;
    if (g_trayIconAdded && g_trayHasGuid) {
        nii.guidItem = kTimeTrackTrayGuid;
        gotRect = SUCCEEDED(Shell_NotifyIconGetRect(&nii, &iconRect));
    }
    if (!gotRect && g_trayIconAdded) {
        ZeroMemory(&nii, sizeof(nii));
        nii.cbSize = sizeof(nii);
        nii.hWnd = g_trayHwnd;
        nii.uID = kTrayIconId;
        gotRect = SUCCEEDED(Shell_NotifyIconGetRect(&nii, &iconRect));
    }
    if (gotRect) {
        anchor.x = (iconRect.left + iconRect.right) / 2;
        anchor.y = (iconRect.top + iconRect.bottom) / 2;
    } else {
        GetCursorPos(&anchor);
        iconRect = RECT{anchor.x, anchor.y, anchor.x, anchor.y};
    }

    HMONITOR hMon = MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(hMon, &mi);
    RECT work = mi.rcWork;

    int margin = static_cast<int>(std::lround(10.0f * scale));
    int x = anchor.x - widthPx / 2;
    int y = work.bottom - heightPx - margin;

    if (iconRect.top >= work.bottom - 20) {
        // Bottom taskbar
        y = work.bottom - heightPx - margin;
    } else if (iconRect.bottom <= work.top + 20) {
        // Top taskbar
        y = work.top + margin;
    } else if (iconRect.right <= work.left + 20) {
        // Left taskbar
        x = work.left + margin;
        y = anchor.y - heightPx / 2;
    } else if (iconRect.left >= work.right - 20) {
        // Right taskbar
        x = work.right - widthPx - margin;
        y = anchor.y - heightPx / 2;
    }

    x = std::clamp(x, static_cast<int>(work.left + margin),
                   static_cast<int>(work.right - widthPx - margin));
    y = std::clamp(y, static_cast<int>(work.top + margin),
                   static_cast<int>(work.bottom - heightPx - margin));

    if (!g_flyoutVisible) {
        g_appScrollOffset = 0;
    }
    g_hoveredBarIndex = -1;
    g_hoveredAppRow = -1;
    g_hoverTodayBtn = false;
    g_hoverFolderBtn = false;
    g_hoverGuideNextBtn = false;
    g_hoverGuideSkipBtn = false;
    g_isDraggingApps = false;
    g_didDragScroll = false;

    SetWindowPos(g_flyoutHwnd, HWND_TOPMOST, x, y, widthPx, heightPx,
                 SWP_SHOWWINDOW);
    SetForegroundWindow(g_flyoutHwnd);
    g_flyoutVisible = true;
    InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
}

void HideFlyout(bool fromDeactivate = false) {
    if (g_isDraggingApps || g_isDraggingChart) {
        ReleaseCapture();
        g_isDraggingApps = false;
        g_isDraggingChart = false;
    }
    g_didDragScroll = false;
    g_didDragChart = false;
    g_chartWheelAccum = 0;
    if (g_flyoutHwnd && g_flyoutVisible) {
        if (g_metaResolveTimerActive) {
            KillTimer(g_flyoutHwnd, kTimerResolveMeta);
            g_metaResolveTimerActive = false;
        }
        ShowWindow(g_flyoutHwnd, SW_HIDE);
        g_flyoutVisible = false;
        g_selectedDayIndex = kTodayDayIndex;
        g_chartWindowStart = kDefaultChartWindowStart;
        g_hoverChartPrevBtn = false;
        g_hoverChartNextBtn = false;
        g_isDraggingChart = false;
        g_didDragChart = false;
        g_viewedDayStats = DailyStats{};
        g_lastScanHwnds.clear();
        if (fromDeactivate) {
            g_lastDeactivateHideMs = GetTickCount64();
        }
        ReleaseD2DTargetAndBitmaps();
    }
}

void ToggleFlyout() {
    if (g_flyoutVisible) {
        HideFlyout();
    } else if (GetTickCount64() - g_lastDeactivateHideMs >= 250) {
        PositionAndShowFlyout();
    }
}

void SelectDayBar(int dayIdx) {
    if (dayIdx < 0 || dayIdx > kTodayDayIndex) {
        return;
    }
    int nextIdx = (dayIdx == g_selectedDayIndex && dayIdx < kTodayDayIndex)
                      ? kTodayDayIndex
                      : dayIdx;
    if (nextIdx == g_selectedDayIndex && nextIdx == kTodayDayIndex) {
        return;
    }

    g_selectedDayIndex = nextIdx;
    g_appScrollOffset = 0;
    g_hoveredAppRow = -1;
    g_viewedDayStats = DailyStats{};
    g_viewedDayStats.unlockCount = 0;
    if (nextIdx < kTodayDayIndex) {
        const DaySummary& day = g_pastDays[static_cast<size_t>(nextIdx)];
        g_viewedDayStats.dateString = day.dateString;
        if (g_storageReady && !day.dateString.empty()) {
            std::wstring path =
                g_historyDirectory + L"\\" + day.dateString + L".json";
            LoadStatsFile(path, g_viewedDayStats);
        }
    }
    if (g_flyoutVisible) {
        PositionAndShowFlyout();
    }
}

// ---------------------------------------------------------------------------
// Tray Icon Drawing & Lifecycle
// ---------------------------------------------------------------------------
HICON CreateLogoTrayIcon() {
    IWICBitmapSource* logoSrc = EnsureTrayLogoWic();
    if (!logoSrc || !g_wicFactory) {
        return nullptr;
    }

    int size = GetSystemMetrics(SM_CXSMICON);
    if (size < 16) {
        size = 16;
    } else if (size > 64) {
        size = 64;
    }

    IWICBitmapScaler* scaler = nullptr;
    if (FAILED(g_wicFactory->CreateBitmapScaler(&scaler)) || !scaler) {
        return nullptr;
    }
    if (FAILED(scaler->Initialize(logoSrc, static_cast<UINT>(size),
                                  static_cast<UINT>(size),
                                  WICBitmapInterpolationModeFant))) {
        scaler->Release();
        return nullptr;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hColor =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hColor || !bits) {
        if (hColor) {
            DeleteObject(hColor);
        }
        scaler->Release();
        return nullptr;
    }

    HRESULT hrCopy =
        scaler->CopyPixels(nullptr, static_cast<UINT>(size * 4),
                           static_cast<UINT>(size * size * 4),
                           static_cast<BYTE*>(bits));
    scaler->Release();
    if (FAILED(hrCopy)) {
        DeleteObject(hColor);
        return nullptr;
    }

    HBITMAP hMask = CreateBitmap(size, size, 1, 1, nullptr);
    if (!hMask) {
        DeleteObject(hColor);
        return nullptr;
    }

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hColor);
    DeleteObject(hMask);
    return hIcon;
}

void EnsureTrayIconInitialized() {
    if (!g_trayIcon) {
        g_trayIcon = CreateLogoTrayIcon();
        if (g_trayIcon) {
            g_ownsTrayIcon = true;
        } else {
            g_trayIcon = LoadIconW(
                nullptr, reinterpret_cast<LPCWSTR>(IDI_APPLICATION));
            g_ownsTrayIcon = false;
        }
    }
}

void RemoveTrayIcon() {
    if (g_trayIconAdded && g_trayHwnd) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_trayIconAdded = false;
    }
    g_lastTrayTip.clear();
}

void RefreshLogoAssets() {
    SafeRelease(g_trayLogoWicBitmap);
    if (g_trayIcon) {
        if (g_ownsTrayIcon) {
            DestroyIcon(g_trayIcon);
        }
        g_trayIcon = nullptr;
        g_ownsTrayIcon = false;
    }
    if (g_trayIconAdded && g_trayHwnd) {
        EnsureTrayIconInitialized();
        g_nid.hIcon = g_trayIcon;
        Shell_NotifyIconW(NIM_MODIFY, &g_nid);
    }
}

void UpdateTrayTooltip() {
    if (!g_trayIconAdded || !g_trayHwnd) {
        return;
    }

    std::wstring activeDisplay = g_currentActiveAppDisplay.empty()
                                     ? L"None"
                                     : GetFriendlyAppName(g_currentActiveAppDisplay);
    std::wstring durationStr =
        FormatDuration(g_dailyStats.totalScreenTimeSeconds);
    std::wstring shortApp = TruncateWithEllipsis(activeDisplay, 48);

    WCHAR tip[128];
    if (g_isUserIdle) {
        StringCchPrintfW(tip, ARRAYSIZE(tip),
                         L"TimeTrack: %s (Idle)\nActive: %s",
                         durationStr.c_str(), shortApp.c_str());
    } else {
        StringCchPrintfW(tip, ARRAYSIZE(tip), L"TimeTrack: %s\nActive: %s",
                         durationStr.c_str(), shortApp.c_str());
    }

    if (g_lastTrayTip == tip) {
        return;
    }

    g_lastTrayTip = tip;
    StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip), tip);
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

bool FindTimeTrackNotifyEntry(HKEY hRoot, std::wstring& outSubName) {
    WCHAR targetGuid[64] = {};
    if (StringFromGUID2(kTimeTrackTrayGuid, targetGuid, ARRAYSIZE(targetGuid)) <=
        0) {
        return false;
    }

    WCHAR subName[128] = {};
    for (DWORD idx = 0;; ++idx) {
        DWORD subLen = ARRAYSIZE(subName);
        LSTATUS st = RegEnumKeyExW(hRoot, idx, subName, &subLen, nullptr,
                                   nullptr, nullptr, nullptr);
        if (st == ERROR_NO_MORE_ITEMS) {
            break;
        }
        if (st != ERROR_SUCCESS) {
            continue;
        }

        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hRoot, subName, 0, KEY_QUERY_VALUE, &hSub) !=
            ERROR_SUCCESS) {
            continue;
        }

        WCHAR guidVal[64] = {};
        DWORD guidBytes = sizeof(guidVal);
        bool match =
            RegGetValueW(hSub, nullptr, L"IconGuid", RRF_RT_REG_SZ, nullptr,
                         guidVal, &guidBytes) == ERROR_SUCCESS &&
            _wcsicmp(guidVal, targetGuid) == 0;
        RegCloseKey(hSub);
        if (match) {
            outSubName = subName;
            return true;
        }
    }
    return false;
}

void RemoveOwnedPromotion() {
    if (!g_promotedPinOwned) {
        return;
    }

    HKEY hRoot = nullptr;
    LSTATUS openSt = RegOpenKeyExW(
        HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0,
        KEY_ENUMERATE_SUB_KEYS | KEY_QUERY_VALUE, &hRoot);
    if (openSt == ERROR_FILE_NOT_FOUND) {
        SavePromotedPinOwned(false);
        return;
    }
    if (openSt != ERROR_SUCCESS) {
        return;
    }

    bool clearOwnership = false;
    std::wstring subName;
    if (FindTimeTrackNotifyEntry(hRoot, subName)) {
        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hRoot, subName.c_str(), 0,
                          KEY_QUERY_VALUE | KEY_SET_VALUE,
                          &hSub) == ERROR_SUCCESS) {
            DWORD promoted = 0;
            DWORD promBytes = sizeof(promoted);
            LSTATUS qProm =
                RegGetValueW(hSub, nullptr, L"IsPromoted", RRF_RT_REG_DWORD,
                             nullptr, &promoted, &promBytes);
            if (qProm == ERROR_FILE_NOT_FOUND ||
                (qProm == ERROR_SUCCESS && promoted != 1)) {
                clearOwnership = true;
            } else if (qProm == ERROR_SUCCESS && promoted == 1) {
                LSTATUS delSt = RegDeleteValueW(hSub, L"IsPromoted");
                if (delSt == ERROR_SUCCESS || delSt == ERROR_FILE_NOT_FOUND) {
                    clearOwnership = true;
                }
            }
            RegCloseKey(hSub);
        }
    } else {
        clearOwnership = true;
    }

    RegCloseKey(hRoot);
    if (clearOwnership) {
        SavePromotedPinOwned(false);
    }
}

void SyncTaskbarPinSetting() {
    if (!g_settings.pinToTaskbar) {
        RemoveOwnedPromotion();
        g_trayPinSyncDone = true;
        return;
    }
    if (!g_trayHasGuid || g_trayPinSyncDone) {
        return;
    }

    HKEY hRoot = nullptr;
    LSTATUS openSt = RegOpenKeyExW(
        HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0,
        KEY_ENUMERATE_SUB_KEYS | KEY_QUERY_VALUE, &hRoot);
    if (openSt == ERROR_FILE_NOT_FOUND) {
        g_trayPinSyncDone = true;
        return;
    }
    if (openSt != ERROR_SUCCESS) {
        if (++g_trayPinAttempts >= 15) {
            g_trayPinSyncDone = true;
        }
        return;
    }

    std::wstring subName;
    bool found = FindTimeTrackNotifyEntry(hRoot, subName);
    if (found) {
        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hRoot, subName.c_str(), 0,
                          KEY_QUERY_VALUE | KEY_SET_VALUE,
                          &hSub) == ERROR_SUCCESS) {
            DWORD promoted = 0;
            DWORD promBytes = sizeof(promoted);
            LSTATUS qProm =
                RegGetValueW(hSub, nullptr, L"IsPromoted", RRF_RT_REG_DWORD,
                             nullptr, &promoted, &promBytes);
            if (qProm == ERROR_SUCCESS) {
                // Keep any existing user or Windows placement preference.
                g_trayPinSyncDone = true;
            } else if (qProm == ERROR_FILE_NOT_FOUND) {
                // Record ownership before writing so unload/toggle always reverts.
                if (SavePromotedPinOwned(true)) {
                    DWORD val = 1;
                    if (RegSetValueExW(hSub, L"IsPromoted", 0, REG_DWORD,
                                       reinterpret_cast<const BYTE*>(&val),
                                       sizeof(val)) != ERROR_SUCCESS) {
                        SavePromotedPinOwned(false);
                    }
                }
                g_trayPinSyncDone = true;
            }
            RegCloseKey(hSub);
        }
    } else if (++g_trayPinAttempts >= 15) {
        g_trayPinSyncDone = true;
    }

    RegCloseKey(hRoot);
}

void SyncTrayIconVisibility() {
    if (!g_trayHwnd) {
        return;
    }

    if (g_settings.showTrayIcon && !g_trayIconAdded) {
        EnsureTrayIconInitialized();
        // Clear any leftover tray entry from an unclean exit before adding.
        NOTIFYICONDATAW stale{};
        stale.cbSize = sizeof(stale);
        stale.uFlags = NIF_GUID;
        stale.guidItem = kTimeTrackTrayGuid;
        Shell_NotifyIconW(NIM_DELETE, &stale);

        ZeroMemory(&g_nid, sizeof(g_nid));
        g_nid.cbSize = sizeof(NOTIFYICONDATAW);
        g_nid.hWnd = g_trayHwnd;
        g_nid.uID = kTrayIconId;
        g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_GUID;
        g_nid.uCallbackMessage = WM_TRAYICON;
        g_nid.hIcon = g_trayIcon;
        g_nid.guidItem = kTimeTrackTrayGuid;
        StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip),
                       L"TimeTrack: Starting...");

        BOOL added = Shell_NotifyIconW(NIM_ADD, &g_nid);
        if (added) {
            g_trayHasGuid = true;
        } else {
            // Retry without NIF_GUID if Windows binds the GUID to a different path.
            g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
            g_nid.guidItem = GUID{};
            added = Shell_NotifyIconW(NIM_ADD, &g_nid);
            g_trayHasGuid = false;
        }

        if (added) {
            g_trayIconAdded = true;
            g_trayPinSyncDone = false;
            g_trayPinAttempts = 0;
            g_lastTrayTip.clear();
            SyncTaskbarPinSetting();
            UpdateTrayTooltip();
        }
    } else if (!g_settings.showTrayIcon && g_trayIconAdded) {
        RemoveTrayIcon();
        g_trayHasGuid = false;
    } else if (g_settings.showTrayIcon && g_trayIconAdded &&
               !g_trayPinSyncDone) {
        SyncTaskbarPinSetting();
    }
}

void ShowTrayContextMenu(HWND hWnd) {
    POINT pt{};
    GetCursorPos(&pt);

    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) {
        return;
    }

    UINT openFlags = MF_STRING | (g_storageReady ? 0 : MF_DISABLED);
    AppendMenuW(hMenu, openFlags, ID_MENU_OPEN_FOLDER, L"Open Data Folder");

    HMENU hResetSubmenu = CreatePopupMenu();
    if (hResetSubmenu) {
        AppendMenuW(hResetSubmenu, MF_STRING, ID_MENU_RESET_CONFIRM,
                    L"Confirm Reset Today's Stats");
        AppendMenuW(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hResetSubmenu),
                    L"Reset Today's Stats");
    }

    SetForegroundWindow(hWnd);
    TrackPopupMenu(hMenu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0,
                   hWnd, nullptr);
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);
}

void ResetTodayStats() {
    g_dailyStats.totalScreenTimeSeconds = 0;
    g_dailyStats.apps.clear();
    g_currentActiveAppKey.clear();
    g_currentActiveAppDisplay.clear();
    g_appScrollOffset = 0;
    g_selectedDayIndex = kTodayDayIndex;
    g_chartWindowStart = kDefaultChartWindowStart;
    g_viewedDayStats = DailyStats{};
    g_statsDirty = true;
    FlushTodayStatsToFile();
    UpdateTrayTooltip();
    if (g_flyoutVisible && g_flyoutHwnd) {
        PositionAndShowFlyout();
    }
}

// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------
void LoadModSettings() {
    int idleThreshold = Wh_GetIntSetting(L"idleThresholdSeconds");
    if (idleThreshold <= 0) {
        idleThreshold = 120;
    } else if (idleThreshold < 5) {
        idleThreshold = 5;
    } else if (idleThreshold > 86400) {
        idleThreshold = 86400;
    }

    int saveInterval = Wh_GetIntSetting(L"saveIntervalSeconds");
    if (saveInterval <= 0) {
        saveInterval = 30;
    } else if (saveInterval < 5) {
        saveInterval = 5;
    } else if (saveInterval > 3600) {
        saveInterval = 3600;
    }

    int goalMinutes = Wh_GetIntSetting(L"dailyGoalMinutes");
    if (goalMinutes < 0) {
        goalMinutes = 0;
    } else if (goalMinutes > 1440) {
        goalMinutes = 1440;
    }

    ThemeMode themeMode = ThemeMode::Auto;
    WindhawkUtils::StringSetting themeSetting =
        WindhawkUtils::StringSetting::make(L"themeMode");
    if (_wcsicmp(themeSetting, L"dark") == 0) {
        themeMode = ThemeMode::Dark;
    } else if (_wcsicmp(themeSetting, L"light") == 0) {
        themeMode = ThemeMode::Light;
    }

    bool oldPin = g_settings.pinToTaskbar;
    IconStyle oldIconStyle = g_settings.iconStyle;
    int oldHistoryDays = g_settings.historyDays;
    std::wstring oldTimezone = g_settings.timezone;

    IconStyle iconStyle = IconStyle::White;
    WindhawkUtils::StringSetting iconStyleSetting =
        WindhawkUtils::StringSetting::make(L"iconStyle");
    if (_wcsicmp(iconStyleSetting, L"jade") == 0) {
        iconStyle = IconStyle::Jade;
    } else if (_wcsicmp(iconStyleSetting, L"monochrome") == 0) {
        iconStyle = IconStyle::Monochrome;
    }

    WindhawkUtils::StringSetting tzSetting =
        WindhawkUtils::StringSetting::make(L"timezone");
    std::wstring newTimezone =
        (*tzSetting != L'\0') ? tzSetting.get() : L"system";

    int historyDays = 35;
    WindhawkUtils::StringSetting rangeSetting =
        WindhawkUtils::StringSetting::make(L"historyRange");
    if (_wcsicmp(rangeSetting, L"1w") == 0) {
        historyDays = 7;
    }

    bool wasLoaded = g_settingsLoaded;
    g_settingsLoaded = true;
    g_settings.idleThresholdSeconds = idleThreshold;
    g_settings.saveIntervalSeconds = saveInterval;
    g_settings.dailyGoalMinutes = goalMinutes;
    g_settings.themeMode = themeMode;
    g_settings.iconStyle = iconStyle;
    g_settings.showTrayIcon = Wh_GetIntSetting(L"showTrayIcon") != 0;
    g_settings.pinToTaskbar = Wh_GetIntSetting(L"pinToTaskbar") != 0;
    g_settings.historyDays = historyDays;
    g_settings.timezone = newTimezone;
    if (!wasLoaded ||
        _wcsicmp(oldTimezone.c_str(), g_settings.timezone.c_str()) != 0) {
        ResolveCustomTimeZone(g_settings.timezone.c_str());
        if (wasLoaded) {
            g_selectedDayIndex = kTodayDayIndex;
            g_chartWindowStart = kDefaultChartWindowStart;
            g_viewedDayStats = DailyStats{};
        g_lastScanHwnds.clear();
            LoadRecentHistoryTotals();
        }
    } else if (wasLoaded && oldHistoryDays != g_settings.historyDays) {
        g_selectedDayIndex = kTodayDayIndex;
        g_chartWindowStart = kDefaultChartWindowStart;
        g_viewedDayStats = DailyStats{};
        g_lastScanHwnds.clear();
        LoadRecentHistoryTotals();
    }
    if (wasLoaded && oldPin != g_settings.pinToTaskbar) {
        if (!g_settings.pinToTaskbar) {
            RemoveOwnedPromotion();
            g_trayPinSyncDone = true;
        } else {
            g_trayPinSyncDone = false;
            g_trayPinAttempts = 0;
        }
    }
    if (oldIconStyle != g_settings.iconStyle) {
        RefreshLogoAssets();
    }
}

// ---------------------------------------------------------------------------
// Flyout & Tray Window Procedures
// ---------------------------------------------------------------------------
bool SlideChartWindow(int deltaDays) {
    if (g_historyWindowStartMin >= kDefaultChartWindowStart) {
        return false;
    }
    int nextStart = std::clamp(g_chartWindowStart + deltaDays,
                               g_historyWindowStartMin,
                               kDefaultChartWindowStart);
    if (nextStart == g_chartWindowStart) {
        return false;
    }
    g_chartWindowStart = nextStart;
    return true;
}

LRESULT CALLBACK FlyoutWndProc(HWND hWnd,
                               UINT uMsg,
                               WPARAM wParam,
                               LPARAM lParam) {
    switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hWnd, &ps);
            RenderFlyout(hWnd);
            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_TIMER:
            if (wParam == kTimerResolveMeta) {
                KillTimer(hWnd, kTimerResolveMeta);
                g_metaResolveTimerActive = false;
                if (g_flyoutVisible) {
                    auto sortedApps = GetSortedDisplayedApps();
                    int visibleRows = (std::min)(
                        kMaxVisibleAppRows,
                        static_cast<int>(
                            (std::max)(size_t{1}, sortedApps.size())));
                    bool morePending = ResolveNextVisibleAppMetadata(
                        sortedApps, g_appScrollOffset, visibleRows);
                    InvalidateRect(hWnd, nullptr, FALSE);
                    if (morePending &&
                        SetTimer(hWnd, kTimerResolveMeta, 25, nullptr) != 0) {
                        g_metaResolveTimerActive = true;
                    }
                }
            }
            return 0;

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HideFlyout(true);
            }
            return 0;

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideFlyout();
            }
            return 0;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                if (g_isDraggingApps) {
                    SetCursor(LoadCursorW(nullptr, IDC_SIZENS));
                    return TRUE;
                }
                if (g_isDraggingChart && g_didDragChart) {
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
                    return TRUE;
                }
                bool canPrev = (g_hoverChartPrevBtn &&
                                g_chartWindowStart > g_historyWindowStartMin);
                bool canNext = (g_hoverChartNextBtn &&
                                g_chartWindowStart < kDefaultChartWindowStart);
                bool hand = g_hoverFolderBtn || g_hoverTodayBtn ||
                            g_hoveredBarIndex >= 0 || g_hoverGuideNextBtn ||
                            g_hoverGuideSkipBtn || canPrev || canNext;
                SetCursor(LoadCursorW(nullptr, hand ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_LBUTTONDOWN: {
            float mx =
                static_cast<float>(static_cast<short>(LOWORD(lParam))) /
                g_flyoutDpiScale;
            float my =
                static_cast<float>(static_cast<short>(HIWORD(lParam))) /
                g_flyoutDpiScale;
            if (PointInRect(mx, my, g_appsListRect)) {
                auto sortedApps = GetSortedDisplayedApps();
                if (sortedApps.size() > kMaxVisibleAppRows) {
                    SetCapture(hWnd);
                    g_isDraggingApps = true;
                    g_didDragScroll = false;
                    g_dragStartY = my;
                    g_dragStartOffset = g_appScrollOffset;
                    SetCursor(LoadCursorW(nullptr, IDC_SIZENS));
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            } else if (g_historyWindowStartMin < kDefaultChartWindowStart &&
                       PointInRect(mx, my, g_chartCardRect) &&
                       !PointInRect(mx, my, g_chartPrevBtnRect) &&
                       !PointInRect(mx, my, g_chartNextBtnRect)) {
                SetCapture(hWnd);
                g_isDraggingChart = true;
                g_didDragChart = false;
                g_chartDragStartX = mx;
                g_chartDragStartWindow = g_chartWindowStart;
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (g_isDraggingApps || g_isDraggingChart) {
                g_isDraggingApps = false;
                g_isDraggingChart = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case WM_MOUSEMOVE: {
            if (!g_mouseTracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&tme);
                g_mouseTracking = true;
            }
            float mx =
                static_cast<float>(static_cast<short>(LOWORD(lParam))) /
                g_flyoutDpiScale;
            float my =
                static_cast<float>(static_cast<short>(HIWORD(lParam))) /
                g_flyoutDpiScale;

            if (g_isDraggingApps) {
                float dy = my - g_dragStartY;
                if (std::fabs(dy) > 3.0f) {
                    g_didDragScroll = true;
                }
                auto sortedApps = GetSortedDisplayedApps();
                int maxOffset = (std::max)(
                    0, static_cast<int>(sortedApps.size()) - kMaxVisibleAppRows);
                int rowDelta = static_cast<int>(
                    std::lround(-dy / (kAppRowHeightDip + kAppRowGapDip)));
                int nextOffset =
                    std::clamp(g_dragStartOffset + rowDelta, 0, maxOffset);
                if (nextOffset != g_appScrollOffset) {
                    g_appScrollOffset = nextOffset;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            }
            if (g_isDraggingChart) {
                float dx = mx - g_chartDragStartX;
                if (std::fabs(dx) > 4.0f) {
                    g_didDragChart = true;
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
                    int dayDelta = static_cast<int>(
                        std::lround(-dx / g_chartSlotWidth));
                    int nextStart = std::clamp(
                        g_chartDragStartWindow + dayDelta,
                        g_historyWindowStartMin, kDefaultChartWindowStart);
                    if (nextStart != g_chartWindowStart) {
                        g_chartWindowStart = nextStart;
                        InvalidateRect(hWnd, nullptr, FALSE);
                    }
                }
                return 0;
            }

            bool oldFolder = g_hoverFolderBtn;
            bool oldToday = g_hoverTodayBtn;
            bool oldChartPrev = g_hoverChartPrevBtn;
            bool oldChartNext = g_hoverChartNextBtn;
            bool oldGuideNext = g_hoverGuideNextBtn;
            bool oldGuideSkip = g_hoverGuideSkipBtn;
            int oldBar = g_hoveredBarIndex;
            int oldRow = g_hoveredAppRow;

            g_hoverFolderBtn =
                g_storageReady && PointInRect(mx, my, g_folderBtnRect);
            g_hoverTodayBtn =
                (g_selectedDayIndex >= 0 && g_selectedDayIndex < kTodayDayIndex) &&
                PointInRect(mx, my, g_todayPillRect);
            bool canSlide =
                (g_historyWindowStartMin < kDefaultChartWindowStart);
            g_hoverChartPrevBtn =
                canSlide && PointInRect(mx, my, g_chartPrevBtnRect);
            g_hoverChartNextBtn =
                canSlide && PointInRect(mx, my, g_chartNextBtnRect);
            g_hoverGuideNextBtn =
                (g_onboardingStep == 1 || g_onboardingStep == 2) &&
                PointInRect(mx, my, g_guideNextBtnRect);
            g_hoverGuideSkipBtn = (g_onboardingStep == 1) &&
                                  PointInRect(mx, my, g_guideSkipBtnRect);

            g_hoveredBarIndex = -1;
            for (int i = 0; i < kHistoryWindowDays; ++i) {
                if (PointInRect(mx, my, g_chartBarRects[static_cast<size_t>(i)])) {
                    g_hoveredBarIndex = i;
                    break;
                }
            }

            g_hoveredAppRow = -1;
            if (PointInRect(mx, my, g_appsListRect) &&
                g_visibleAppRowsRendered > 0) {
                float relY = my - g_appsListRect.top;
                int rowIdx = static_cast<int>(
                    relY / (kAppRowHeightDip + kAppRowGapDip));
                if (rowIdx >= 0 && rowIdx < g_visibleAppRowsRendered) {
                    g_hoveredAppRow = rowIdx;
                }
            }

            if (oldFolder != g_hoverFolderBtn || oldToday != g_hoverTodayBtn ||
                oldChartPrev != g_hoverChartPrevBtn ||
                oldChartNext != g_hoverChartNextBtn ||
                oldGuideNext != g_hoverGuideNextBtn ||
                oldGuideSkip != g_hoverGuideSkipBtn ||
                oldBar != g_hoveredBarIndex || oldRow != g_hoveredAppRow) {
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_mouseTracking = false;
            g_chartWheelAccum = 0;
            g_hoverFolderBtn = false;
            g_hoverTodayBtn = false;
            g_hoverChartPrevBtn = false;
            g_hoverChartNextBtn = false;
            g_hoverGuideNextBtn = false;
            g_hoverGuideSkipBtn = false;
            g_hoveredBarIndex = -1;
            g_hoveredAppRow = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            POINT pt{static_cast<short>(LOWORD(lParam)),
                     static_cast<short>(HIWORD(lParam))};
            ScreenToClient(hWnd, &pt);
            float mx = static_cast<float>(pt.x) / g_flyoutDpiScale;
            float my = static_cast<float>(pt.y) / g_flyoutDpiScale;
            if (g_historyWindowStartMin < kDefaultChartWindowStart &&
                PointInRect(mx, my, g_chartCardRect)) {
                g_chartWheelAccum -= delta;
                int steps = g_chartWheelAccum / WHEEL_DELTA;
                g_chartWheelAccum %= WHEEL_DELTA;
                if (steps != 0 && SlideChartWindow(steps)) {
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            }
            auto sortedApps = GetSortedDisplayedApps();
            int maxOffset = (std::max)(
                0, static_cast<int>(sortedApps.size()) - kMaxVisibleAppRows);
            int nextOffset =
                std::clamp(g_appScrollOffset + (delta < 0 ? 1 : -1), 0,
                           maxOffset);
            if (nextOffset != g_appScrollOffset) {
                g_appScrollOffset = nextOffset;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSEHWHEEL: {
            if (g_historyWindowStartMin < kDefaultChartWindowStart) {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                POINT pt{static_cast<short>(LOWORD(lParam)),
                         static_cast<short>(HIWORD(lParam))};
                ScreenToClient(hWnd, &pt);
                float mx = static_cast<float>(pt.x) / g_flyoutDpiScale;
                float my = static_cast<float>(pt.y) / g_flyoutDpiScale;
                if (PointInRect(mx, my, g_chartCardRect)) {
                    g_chartWheelAccum += delta;
                    int steps = g_chartWheelAccum / WHEEL_DELTA;
                    g_chartWheelAccum %= WHEEL_DELTA;
                    if (steps != 0 && SlideChartWindow(steps)) {
                        InvalidateRect(hWnd, nullptr, FALSE);
                    }
                }
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            bool wasDragged = g_didDragScroll || g_didDragChart;
            g_didDragScroll = false;
            g_didDragChart = false;
            if (g_isDraggingApps || g_isDraggingChart) {
                ReleaseCapture();
                g_isDraggingApps = false;
                g_isDraggingChart = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            if (wasDragged) {
                return 0;
            }

            float mx =
                static_cast<float>(static_cast<short>(LOWORD(lParam))) /
                g_flyoutDpiScale;
            float my =
                static_cast<float>(static_cast<short>(HIWORD(lParam))) /
                g_flyoutDpiScale;

            if (g_storageReady && PointInRect(mx, my, g_folderBtnRect)) {
                HideFlyout();
                ShellExecuteW(nullptr, L"open", g_storageDirectory.c_str(),
                              nullptr, nullptr, SW_SHOWNORMAL);
            } else if (g_selectedDayIndex >= 0 &&
                       g_selectedDayIndex < kTodayDayIndex &&
                       PointInRect(mx, my, g_todayPillRect)) {
                SelectDayBar(kTodayDayIndex);
            } else if (g_historyWindowStartMin < kDefaultChartWindowStart &&
                       PointInRect(mx, my, g_chartPrevBtnRect)) {
                if (SlideChartWindow(-kHistoryWindowDays)) {
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            } else if (g_historyWindowStartMin < kDefaultChartWindowStart &&
                       PointInRect(mx, my, g_chartNextBtnRect)) {
                if (SlideChartWindow(kHistoryWindowDays)) {
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            } else if ((g_onboardingStep == 1 || g_onboardingStep == 2) &&
                       PointInRect(mx, my, g_guideNextBtnRect)) {
                if (g_onboardingStep == 1) {
                    g_onboardingStep = 2;
                    g_hoverGuideNextBtn = false;
                    g_hoverGuideSkipBtn = false;
                    InvalidateRect(hWnd, nullptr, FALSE);
                } else {
                    SaveOnboardingDone();
                    PositionAndShowFlyout();
                }
            } else if (g_onboardingStep == 1 &&
                       PointInRect(mx, my, g_guideSkipBtnRect)) {
                SaveOnboardingDone();
                PositionAndShowFlyout();
            } else {
                for (int i = 0; i < kHistoryWindowDays; ++i) {
                    if (PointInRect(mx, my,
                                    g_chartBarRects[static_cast<size_t>(i)])) {
                        SelectDayBar(g_chartWindowStart + i);
                        break;
                    }
                }
            }
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK TrayWndProc(HWND hWnd,
                             UINT uMsg,
                             WPARAM wParam,
                             LPARAM lParam) {
    if (g_msgTaskbarCreated != 0 && uMsg == g_msgTaskbarCreated) {
        g_trayIconAdded = false;
        SyncTrayIconVisibility();
        return 0;
    }

    switch (uMsg) {
        case WM_TRAYICON:
            if (lParam == WM_LBUTTONUP) {
                ToggleFlyout();
            } else if (lParam == WM_RBUTTONUP) {
                HideFlyout();
                ShowTrayContextMenu(hWnd);
            }
            return 0;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_MENU_OPEN_FOLDER:
                    if (g_storageReady) {
                        ShellExecuteW(nullptr, L"open",
                                      g_storageDirectory.c_str(), nullptr,
                                      nullptr, SW_SHOWNORMAL);
                    }
                    break;

                case ID_MENU_RESET_CONFIRM:
                    ResetTodayStats();
                    break;
            }
            return 0;

        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_LOCK ||
                wParam == WTS_CONSOLE_DISCONNECT ||
                wParam == WTS_REMOTE_DISCONNECT) {
                g_isSessionLocked = true;
                g_isUserIdle = true;
                HideFlyout();
                UpdateTrayTooltip();
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            } else if (wParam == WTS_SESSION_UNLOCK ||
                       wParam == WTS_CONSOLE_CONNECT ||
                       wParam == WTS_REMOTE_CONNECT) {
                if (g_isSessionLocked) {
                    g_dailyStats.unlockCount++;
                    g_statsDirty = true;
                }
                g_isSessionLocked = false;
            }
            return 0;

        case WM_POWERBROADCAST:
            if (wParam == PBT_APMSUSPEND) {
                g_isSystemSuspended = true;
                g_isUserIdle = true;
                HideFlyout();
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            } else if (wParam == PBT_APMRESUMEAUTOMATIC ||
                       wParam == PBT_APMRESUMESUSPEND) {
                g_isSystemSuspended = false;
            }
            return 0;

        case WM_ENDSESSION:
            if (wParam) {
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
                RemoveOwnedPromotion();
            }
            return 0;

        case WM_SETTINGCHANGE:
            if (g_flyoutVisible && g_flyoutHwnd) {
                InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
            }
            return 0;

        case WM_APP_STOP:
            PostQuitMessage(0);
            return 0;

        case WM_DESTROY:
            RemoveTrayIcon();
            return 0;
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void CleanupWorkerResources(HINSTANCE hInst) {
    g_trayHwndAtomic.store(nullptr);
    HideFlyout();
    RemoveOwnedPromotion();
    RemoveTrayIcon();

    ReleaseD2DTargetAndBitmaps();
    ReleaseTextFormats();

    for (auto& pair : g_appMetaCache) {
        SafeRelease(pair.second.wicIcon);
    }
    g_appMetaCache.clear();

    SafeRelease(g_headerLogoWicBitmap);
    SafeRelease(g_trayLogoWicBitmap);
    SafeRelease(g_tabularTypography);
    SafeRelease(g_wicFactory);
    SafeRelease(g_dwriteFactory);
    SafeRelease(g_d2dFactory);

    if (g_wtsRegistered && g_trayHwnd) {
        WTSUnRegisterSessionNotification(g_trayHwnd);
        g_wtsRegistered = false;
    }

    if (g_flyoutHwnd) {
        DestroyWindow(g_flyoutHwnd);
        g_flyoutHwnd = nullptr;
    }

    if (g_trayHwnd) {
        DestroyWindow(g_trayHwnd);
        g_trayHwnd = nullptr;
    }

    if (g_flyoutClassRegistered) {
        UnregisterClassW(kFlyoutWndClass, hInst);
        g_flyoutClassRegistered = false;
    }

    if (g_trayClassRegistered) {
        UnregisterClassW(kTrayWndClass, hInst);
        g_trayClassRegistered = false;
    }

    if (g_trayIcon) {
        if (g_ownsTrayIcon) {
            DestroyIcon(g_trayIcon);
        }
        g_trayIcon = nullptr;
        g_ownsTrayIcon = false;
    }
}

DWORD WINAPI TimeTrackWorkerThread(LPVOID) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetCurrentProcessExplicitAppUserModelID(L"DevStudioCode.TimeTrack");

    LoadModSettings();
    InitializeStoragePaths();
    EnsureGraphicsFactories();
    LoadTodayStatsFromFile();
    if (!g_settings.pinToTaskbar && g_promotedPinOwned) {
        RemoveOwnedPromotion();
    }

    HINSTANCE hInst = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(TimeTrackWorkerThread), &hInst);

    WNDCLASSEXW trayWc = {};
    trayWc.cbSize = sizeof(WNDCLASSEXW);
    trayWc.lpfnWndProc = TrayWndProc;
    trayWc.hInstance = hInst;
    trayWc.lpszClassName = kTrayWndClass;
    if (RegisterClassExW(&trayWc)) {
        g_trayClassRegistered = true;
    }

    WNDCLASSEXW flyoutWc = {};
    flyoutWc.cbSize = sizeof(WNDCLASSEXW);
    flyoutWc.style = CS_HREDRAW | CS_VREDRAW;
    flyoutWc.lpfnWndProc = FlyoutWndProc;
    flyoutWc.hInstance = hInst;
    flyoutWc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    flyoutWc.lpszClassName = kFlyoutWndClass;
    if (RegisterClassExW(&flyoutWc)) {
        g_flyoutClassRegistered = true;
    }

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_trayHwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kTrayWndClass,
                                 L"TimeTrackTrayWnd", WS_POPUP, 0, 0, 0, 0,
                                 nullptr, nullptr, hInst, nullptr);
    if (!g_trayHwnd) {
        Wh_Log(L"Failed to create TimeTrack tray window (error %lu)",
               GetLastError());
        CleanupWorkerResources(hInst);
        if (SUCCEEDED(hrCom)) {
            CoUninitialize();
        }
        return 1;
    }

    g_flyoutHwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kFlyoutWndClass, L"TimeTrack",
        WS_POPUP, 0, 0, 384, 480, g_trayHwnd, nullptr, hInst, nullptr);

    if (g_msgTaskbarCreated != 0) {
        ChangeWindowMessageFilterEx(g_trayHwnd, g_msgTaskbarCreated,
                                    MSGFLT_ALLOW, nullptr);
    }

    g_trayHwndAtomic.store(g_trayHwnd);
    g_wtsRegistered =
        WTSRegisterSessionNotification(g_trayHwnd, NOTIFY_FOR_THIS_SESSION) !=
        FALSE;

    SyncTrayIconVisibility();

    const HANDLE events[] = {g_stopEvent, g_settingsChangedEvent};
    ULONGLONG lastTickMs = GetTickCount64();
    ULONGLONG nextTickMs = lastTickMs + 1000;
    ULONGLONG pendingMs = 0;
    int saveCounter = 0;

    while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
        ULONGLONG nowMs = GetTickCount64();
        DWORD waitMs =
            (nowMs >= nextTickMs) ? 0 : static_cast<DWORD>(nextTickMs - nowMs);

        DWORD waitResult = MsgWaitForMultipleObjectsEx(
            2, events, waitMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_FAILED) {
            break;
        }

        if (waitResult == WAIT_OBJECT_0 + 1) {
            LoadModSettings();
            SyncTrayIconVisibility();
            UpdateTrayTooltip();
            if (g_flyoutVisible && g_flyoutHwnd) {
                InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
            }
        }

        MSG msg{};
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE);
             ++n) {
            if (msg.message == WM_QUIT) {
                goto shutdown;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        nowMs = GetTickCount64();
        if (nowMs >= nextTickMs) {
            ULONGLONG elapsedMs = nowMs - lastTickMs;
            lastTickMs = nowMs;

            if (elapsedMs > 5000) {
                pendingMs = 0;
                elapsedMs = 1000;
            }

            pendingMs += elapsedMs;
            uint32_t elapsedSec = static_cast<uint32_t>(pendingMs / 1000);
            pendingMs %= 1000;
            if (elapsedSec == 0) {
                elapsedSec = 1;
            }

            nextTickMs += 1000;
            if (nextTickMs <= nowMs) {
                nextTickMs = nowMs + 1000;
            }

            OnTrackingTick(elapsedSec);
            if (g_trayIconAdded && g_trayHasGuid && !g_trayPinSyncDone) {
                SyncTaskbarPinSetting();
            }
            UpdateTrayTooltip();
            if (g_flyoutVisible && g_flyoutHwnd) {
                InvalidateRect(g_flyoutHwnd, nullptr, FALSE);
            }

            saveCounter += static_cast<int>(elapsedSec);
            if (saveCounter >= g_settings.saveIntervalSeconds) {
                saveCounter = 0;
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            }
        }
    }

shutdown:
    if (g_statsDirty) {
        FlushTodayStatsToFile();
    }
    CleanupWorkerResources(hInst);

    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return 0;
}

void CloseHandleIfSet(HANDLE& handle) {
    if (handle) {
        CloseHandle(handle);
        handle = nullptr;
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk Tool Mod Lifecycle Callbacks
// ---------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    Wh_Log(L"TimeTrack initializing...");

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsChangedEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_settingsChangedEvent) {
        g_workerThread =
            CreateThread(nullptr, 0, TimeTrackWorkerThread, nullptr, 0, nullptr);
    }

    if (g_workerThread) {
        Wh_Log(L"TimeTrack initialized successfully.");
        return TRUE;
    }

    Wh_Log(L"Failed to launch TimeTrack background worker thread.");
    CloseHandleIfSet(g_settingsChangedEvent);
    CloseHandleIfSet(g_stopEvent);
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"TimeTrack settings changed.");
    if (g_settingsChangedEvent) {
        SetEvent(g_settingsChangedEvent);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"TimeTrack uninitializing...");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (HWND hwnd = g_trayHwndAtomic.load()) {
        PostMessageW(hwnd, WM_CANCELMODE, 0, 0);
        PostMessageW(hwnd, WM_APP_STOP, 0, 0);
    }

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandleIfSet(g_workerThread);
    }

    CloseHandleIfSet(g_settingsChangedEvent);
    CloseHandleIfSet(g_stopEvent);

    Wh_Log(L"TimeTrack uninitialized.");
}

// clang-format off
#if !__has_include(<windhawk_tool_mod.h>)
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
#endif
// clang-format on
