// ==WindhawkMod==
// @id              timetrack
// @name            TimeTrack
// @description     Digital wellbeing and daily screen time dashboard for Windows with per-app stats, icons, and 7-day trends
// @version         1.0.0
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/TimeTrack
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -ld2d1 -ldwmapi -ldwrite -lgdi32 -lole32 -lshell32 -lshlwapi -luser32 -luuid -lversion -lwindowscodecs -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# TimeTrack

![TimeTrack Obsidian and Jade Horizon Dashboard](https://raw.githubusercontent.com/Dev-StudioCode/TimeTrack/main/preview.png)

A sleek, native digital wellbeing and screen time dashboard for Windows. Pinned
directly to your Windows taskbar notification area, TimeTrack opens a fast,
Obsidian-styled Direct2D flyout showing your daily screen time goal ring,
unlock count, 7-day trend chart, and per-app breakdown with real icons.

Runs in an isolated Windhawk tool process (`windhawk.exe`) without injecting
into `explorer.exe` or other applications, with zero telemetry and strictly
local per-user storage.

### Features
* **Taskbar-Pinned Flyout Dashboard (Left-Click Tray Icon):**
  * **Daily Screen Time & Focus Split Ring:** Live timer, segmented top-app focus
    split ring (or optional goal progress ring), PC unlock count, and comparison
    against yesterday.
  * **7-Day Activity Chart:** Visual bar chart comparing today against the past
    6 days, with hover inspection for exact daily totals and a daily average or
    goal reference line.
  * **Top Apps Breakdown:** Automatically resolves real application icons and
    friendly product names (such as `WhatsApp`, `Google Chrome`, `File Explorer`)
    with proportional share bars, tabular durations, `<1%` indicators, click-and-
    drag or mouse-wheel scrolling, and hover focus counts.
  * **First-Run Quick Guide:** Minimal two-step inline walkthrough on initial open
    introducing scroll/drag navigation and tray quick actions.
  * **Adaptive Obsidian & Light Themes:** Matches Windows 10/11 Dark or Light mode
    automatically (or overrides via settings) using Direct2D, DirectWrite, and
    DWM rounded corners.
* **Smart Inactivity, Lock & Shell Filtering:** Automatically pauses when idle,
  locked (`Win + L`), or on a secure desktop, and filters transient Windows shell
  overlays and empty desktop clicks so stats stay accurate.
* **Per-User Local Storage:** Saves daily metrics per Windows account (isolated
  by user SID with a protected DACL) inside Windhawk's mod storage folder, with
  automatic midnight rollover into `history/YYYY-MM-DD.json`.
* **Minimal Maintenance Menu (Right-Click Tray Icon):** Quick access to
  `Open Data Folder` and two-step `Reset Today's Stats`.

### Settings
* **Inactivity timeout (seconds):** Seconds without mouse or keyboard input
  before screen time pauses (default: `120`, range `5`-`86400`).
* **Auto-save interval (seconds):** Frequency to flush updated daily metrics to
  disk (default: `30`, range `5`-`3600`).
* **Daily screen time goal (minutes):** Optional daily screen time target
  shown in the progress ring and 7-day chart (default: `0` = disabled, shows
  top-app focus split; set e.g. `240` for 4h goal tracking).
* **Dashboard theme:** `Auto` (match Windows), `Dark`, or `Light`.
* **Show system tray icon:** Toggle the TimeTrack tray icon visibility.

---

Source Code & Support: [GitHub Repository](https://github.com/Dev-StudioCode/TimeTrack)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- idleThresholdSeconds: 120
  $name: 'Inactivity timeout (seconds)'
  $description: 'Pause screen time counting when no keyboard or mouse activity is detected for this duration (5 to 86400 seconds).'
- saveIntervalSeconds: 30
  $name: 'Auto-save interval (seconds)'
  $description: 'How often in seconds to save updated daily stats to disk (5 to 3600 seconds).'
- dailyGoalMinutes: 0
  $name: 'Daily screen time goal (minutes)'
  $description: 'Optional daily screen time goal in minutes (0 to disable goal limits and show top-app focus split, e.g. 240 for 4h, up to 1440).'
- themeMode: auto
  $name: 'Dashboard theme'
  $description: 'Color theme used for the TimeTrack tray flyout dashboard.'
  $options:
    - auto: 'Match Windows theme (Auto)'
    - dark: 'Dark (Obsidian & Jade)'
    - light: 'Light (Sage Pearl)'
- showTrayIcon: true
  $name: 'Show system tray icon'
  $description: 'Display the TimeTrack tray icon directly on the Windows taskbar notification area.'
*/
// ==/WindhawkModSettings==

// clang-format off
#include <windows.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <sddl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <strsafe.h>
#include <tlhelp32.h>
#include <wincodec.h>
#include <wtsapi32.h>
// clang-format on

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Constants & Message IDs
// ---------------------------------------------------------------------------
constexpr UINT WM_TRAYICON = WM_USER + 101;
constexpr UINT WM_APP_STOP = WM_APP + 1;

constexpr UINT_PTR ID_MENU_OPEN_FOLDER = 2003;
constexpr UINT_PTR ID_MENU_RESET_CONFIRM = 2004;

// Stable GUID for Windows 11 taskbar notification pinning & identity.
constexpr GUID kTimeTrackTrayGuid = {
    0x7B4E91C2,
    0x3D5A,
    0x4E8F,
    {0xA1, 0x9C, 0x2F, 0x6B, 0x84, 0x10, 0xD3, 0x57}};

constexpr unsigned char kTimeTrackLogoPng[6091] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
    0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x40, 0x08, 0x06, 0x00, 0x00, 0x00, 0xAA, 0x69, 0x71,
    0xDE, 0x00, 0x00, 0x00, 0x01, 0x73, 0x52, 0x47, 0x42, 0x00, 0xAE, 0xCE, 0x1C, 0xE9, 0x00, 0x00,
    0x00, 0x04, 0x67, 0x41, 0x4D, 0x41, 0x00, 0x00, 0xB1, 0x8F, 0x0B, 0xFC, 0x61, 0x05, 0x00, 0x00,
    0x00, 0x09, 0x70, 0x48, 0x59, 0x73, 0x00, 0x00, 0x0E, 0xC3, 0x00, 0x00, 0x0E, 0xC3, 0x01, 0xC7,
    0x6F, 0xA8, 0x64, 0x00, 0x00, 0x17, 0x60, 0x49, 0x44, 0x41, 0x54, 0x78, 0x5E, 0xED, 0x9A, 0x07,
    0x54, 0x55, 0x57, 0xBA, 0xC7, 0x99, 0xF7, 0x66, 0x5E, 0xE6, 0xCD, 0xCA, 0x9B, 0x37, 0xC9, 0x24,
    0x4E, 0x62, 0x2C, 0x40, 0x4C, 0x37, 0xD5, 0x44, 0x05, 0x62, 0x07, 0x24, 0x44, 0x54, 0x04, 0x04,
    0x01, 0x2F, 0x70, 0xB9, 0xFD, 0x9C, 0x73, 0xEB, 0x29, 0xB7, 0x5F, 0x9A, 0xD8, 0x8D, 0x2D, 0x76,
    0x45, 0xA9, 0x82, 0xF4, 0x8E, 0x58, 0x28, 0xF6, 0x86, 0x15, 0x0B, 0x1A, 0x63, 0x8C, 0x31, 0x56,
    0x14, 0x14, 0x35, 0x24, 0xF9, 0xBF, 0x75, 0xEE, 0x15, 0xA2, 0x27, 0x71, 0xA2, 0x79, 0xC9, 0xBC,
    0xAC, 0xB7, 0xFC, 0xAD, 0x75, 0x16, 0xA0, 0xE7, 0xDB, 0x9B, 0xFD, 0xBB, 0xDF, 0xB7, 0xF7, 0x39,
    0x7B, 0xE3, 0xE6, 0xF6, 0x98, 0xC7, 0x3C, 0xE6, 0x31, 0x8F, 0x79, 0xCC, 0x63, 0x1E, 0xF3, 0x98,
    0x47, 0x63, 0xEA, 0x19, 0xE3, 0x53, 0x89, 0x2D, 0xBA, 0x11, 0xC9, 0x2D, 0x5A, 0x2A, 0xF9, 0x04,
    0x31, 0x2B, 0xE5, 0xA4, 0x6A, 0xC5, 0x94, 0x93, 0xAA, 0xE5, 0x53, 0x4F, 0x13, 0xD3, 0x67, 0x7E,
    0xA9, 0x56, 0xCC, 0xB9, 0x40, 0xFA, 0x2C, 0xBC, 0xA0, 0x7A, 0x52, 0x18, 0xF7, 0xA8, 0x94, 0xC2,
    0xF1, 0x97, 0xD2, 0x6F, 0x52, 0xBD, 0x4A, 0x6F, 0x25, 0xCB, 0x8B, 0x6F, 0x26, 0x4F, 0x2B, 0xED,
    0x48, 0x59, 0x56, 0xD6, 0x91, 0xBA, 0xA2, 0xF2, 0xD6, 0xF4, 0xD9, 0xEB, 0xBF, 0x99, 0xA5, 0xA9,
    0xED, 0x9C, 0xE3, 0xBB, 0x19, 0x4B, 0x9F, 0x11, 0xC6, 0xFD, 0x66, 0x58, 0x8F, 0xE8, 0x02, 0x6D,
    0x47, 0x75, 0xB9, 0xB6, 0x66, 0xCD, 0xA5, 0x94, 0xCF, 0xF5, 0x98, 0x7E, 0x9E, 0xC6, 0xCC, 0x0B,
    0x06, 0xCC, 0xBA, 0xA0, 0xC7, 0x9C, 0x8B, 0x7A, 0xCC, 0xBD, 0xA2, 0xC7, 0xFC, 0xAB, 0x7A, 0xCC,
    0x39, 0x4F, 0x61, 0xD6, 0x59, 0xD5, 0xB9, 0x4F, 0xBE, 0xA2, 0x56, 0xCD, 0x3F, 0x47, 0x0E, 0x11,
    0xB6, 0xF3, 0x73, 0xAC, 0xFB, 0xC6, 0x36, 0x28, 0xFF, 0xB6, 0x63, 0x49, 0xFE, 0x4D, 0xFB, 0x17,
    0xA5, 0x9D, 0xC9, 0x58, 0x8F, 0x19, 0xA8, 0xC5, 0x2C, 0x6C, 0xC0, 0x6C, 0x6C, 0xC2, 0x27, 0xA8,
    0xC7, 0x3C, 0x34, 0x62, 0x21, 0x36, 0x63, 0x1E, 0x6A, 0xEE, 0xCC, 0xB9, 0xBA, 0xF1, 0xDB, 0x79,
    0x45, 0x8D, 0x9D, 0x0B, 0x82, 0xDD, 0xE0, 0xF6, 0x07, 0x61, 0x5B, 0xBF, 0x0A, 0x74, 0x93, 0xD6,
    0xDF, 0x74, 0xD8, 0xB0, 0xCD, 0x71, 0x92, 0x45, 0xD2, 0x69, 0x16, 0xF6, 0x66, 0x0D, 0xAC, 0x87,
    0x49, 0xD8, 0x8E, 0x10, 0xB0, 0x37, 0x13, 0x48, 0x38, 0xA6, 0x42, 0xD2, 0x71, 0x15, 0x92, 0x4F,
    0x28, 0x31, 0xA5, 0x45, 0x89, 0xA9, 0xA7, 0x94, 0x98, 0xF9, 0x25, 0x81, 0x85, 0xD7, 0x74, 0x98,
    0x7B, 0x41, 0x8D, 0x59, 0xE7, 0xC8, 0x8A, 0x59, 0xA7, 0xA9, 0x77, 0x85, 0xED, 0x0A, 0x59, 0x79,
    0xD9, 0xF0, 0xFA, 0xDA, 0x0E, 0xAE, 0x20, 0xEF, 0xB6, 0x05, 0x65, 0x48, 0x46, 0xFE, 0x6D, 0x07,
    0x72, 0xDB, 0x6D, 0xC8, 0x6B, 0xB3, 0x63, 0x5D, 0xBB, 0x03, 0x05, 0xED, 0x89, 0x28, 0xBE, 0x91,
    0x8C, 0xE2, 0x1B, 0x29, 0x28, 0xBD, 0x99, 0x8A, 0xF2, 0x5B, 0xD3, 0x50, 0xF3, 0xED, 0x6C, 0x6C,
    0xC1, 0x22, 0x6C, 0xC3, 0x12, 0x6C, 0xEA, 0x9C, 0xBF, 0x6F, 0x43, 0xE7, 0x27, 0xE3, 0x85, 0xED,
    0xFE, 0x62, 0xA8, 0x4A, 0xEA, 0x09, 0x6D, 0x13, 0xFD, 0xA9, 0xF1, 0x28, 0x07, 0xCB, 0x71, 0x16,
    0xEC, 0x5E, 0x0D, 0xD8, 0x7D, 0x14, 0x8C, 0xFB, 0x49, 0x98, 0x0E, 0x92, 0xB0, 0x1C, 0xA6, 0x9C,
    0x12, 0x1C, 0x47, 0x09, 0x24, 0x76, 0x49, 0x68, 0x51, 0x39, 0x25, 0xA4, 0x9E, 0x74, 0x89, 0x98,
    0xF6, 0x99, 0xCA, 0x99, 0x19, 0xD3, 0xBF, 0xA0, 0x3A, 0x13, 0x8E, 0x29, 0x38, 0x61, 0x1F, 0x5D,
    0xAC, 0xBA, 0xA6, 0x23, 0x33, 0x6F, 0x32, 0x1D, 0x05, 0xB0, 0x22, 0xBD, 0x95, 0x45, 0xC6, 0x55,
    0x0E, 0x99, 0xD7, 0x4C, 0xC8, 0xBE, 0x6E, 0xC6, 0xDA, 0x36, 0x2B, 0x72, 0x9D, 0x12, 0x12, 0x9C,
    0x12, 0x0A, 0x6F, 0x24, 0xA1, 0xF8, 0xE6, 0x14, 0x97, 0x84, 0x9B, 0xD3, 0x50, 0xD9, 0x31, 0x03,
    0x55, 0xB7, 0x66, 0xA2, 0x01, 0x0B, 0xB1, 0x0D, 0x8B, 0x51, 0xD7, 0xB9, 0x20, 0xA3, 0xF2, 0xB2,
    0xE3, 0xAF, 0xC2, 0x3E, 0x1E, 0x89, 0xF8, 0xED, 0xEA, 0x7F, 0xA8, 0x77, 0x33, 0xDB, 0x8D, 0x2D,
    0x56, 0x68, 0x77, 0xEB, 0xA0, 0xDB, 0xA9, 0x81, 0x61, 0x8F, 0x06, 0xCC, 0x5E, 0x35, 0xD8, 0x26,
    0x35, 0xB8, 0xFD, 0x6A, 0x98, 0x0E, 0x52, 0xB0, 0x38, 0x33, 0x81, 0x74, 0x4A, 0x48, 0x38, 0x4E,
    0x20, 0xD1, 0x99, 0x09, 0x2A, 0xA4, 0xB4, 0xB8, 0x2E, 0xFE, 0xFB, 0xC4, 0x63, 0x4A, 0x24, 0xB4,
    0x10, 0x48, 0x39, 0xA7, 0x07, 0xB3, 0x5F, 0x95, 0x01, 0x38, 0xFE, 0xED, 0xDE, 0xBE, 0x96, 0xB5,
    0x92, 0x8B, 0x72, 0xC1, 0x61, 0x4D, 0x9B, 0x01, 0x2B, 0x2F, 0xE9, 0x90, 0x76, 0xC5, 0x80, 0x35,
    0xAD, 0x0C, 0x32, 0x5A, 0x7F, 0x90, 0x90, 0x73, 0xDD, 0x82, 0xDC, 0x36, 0x9B, 0x33, 0x13, 0xF2,
    0x6F, 0x24, 0xA0, 0xD0, 0x99, 0x09, 0x3F, 0x48, 0xA8, 0xE8, 0x98, 0xEE, 0x14, 0x51, 0x7D, 0x67,
    0x16, 0x76, 0x61, 0x19, 0x36, 0x77, 0xCE, 0x3F, 0x58, 0x73, 0x6B, 0xA6, 0xC7, 0xBD, 0xFD, 0x3C,
    0x34, 0x8A, 0xAD, 0x86, 0x1E, 0xAA, 0x1D, 0x4C, 0xB3, 0xFE, 0x88, 0x15, 0xC4, 0x56, 0x1D, 0xA8,
    0xED, 0x5A, 0x68, 0x76, 0x68, 0xA1, 0xDB, 0xA5, 0x81, 0x7E, 0x8F, 0x06, 0x34, 0x9F, 0x09, 0x4D,
    0x6A, 0x18, 0xF7, 0x53, 0xF7, 0x49, 0xB0, 0x1F, 0x25, 0xE0, 0x38, 0xA6, 0x42, 0xC2, 0x71, 0xA5,
    0x53, 0x04, 0x3F, 0x70, 0x7B, 0xB3, 0x12, 0x96, 0xC3, 0x0A, 0x70, 0x4D, 0x0A, 0xE8, 0x77, 0x2B,
    0xC0, 0x1E, 0x37, 0x40, 0x52, 0xA7, 0x28, 0xEA, 0xEA, 0x6B, 0xC9, 0x55, 0x2A, 0x6D, 0x2D, 0x58,
    0x2C, 0xBB, 0x4C, 0x62, 0xD9, 0x25, 0x0A, 0x2B, 0x2E, 0x6B, 0xB0, 0xF2, 0x8A, 0x0E, 0x69, 0x57,
    0x0D, 0x58, 0x73, 0x95, 0x75, 0x49, 0x68, 0x35, 0x22, 0xEB, 0x9A, 0x19, 0x39, 0x6D, 0x16, 0x57,
    0x49, 0xB4, 0xDB, 0x91, 0xDF, 0x9E, 0x80, 0xC2, 0xF6, 0xA4, 0xEE, 0x72, 0x28, 0xEB, 0x98, 0xEA,
    0x94, 0x50, 0xD1, 0x31, 0xC3, 0x29, 0x82, 0xCF, 0x84, 0x4D, 0x9D, 0x0B, 0xCE, 0x54, 0xDD, 0xFA,
    0xC4, 0xFD, 0xFE, 0xD1, 0xFD, 0x0C, 0x61, 0x79, 0x8E, 0xFF, 0x90, 0x36, 0xD0, 0x3B, 0xD5, 0x07,
    0x6D, 0x90, 0x37, 0xE8, 0xA1, 0x6C, 0xD4, 0x43, 0xB5, 0x55, 0x0F, 0x6A, 0xBB, 0x0E, 0xEA, 0x9D,
    0x3A, 0x68, 0x77, 0x69, 0xA1, 0xDF, 0xAD, 0x05, 0xBB, 0x5F, 0x07, 0x5B, 0x0B, 0x8D, 0x84, 0x33,
    0x2C, 0x92, 0xCE, 0x32, 0x48, 0x39, 0xC7, 0x20, 0xF5, 0x3C, 0x8D, 0xE4, 0x2F, 0xB4, 0x70, 0x9C,
    0x20, 0x60, 0x6B, 0x56, 0xC1, 0x7A, 0x44, 0x09, 0xD3, 0x41, 0x05, 0xE8, 0x7D, 0x0A, 0xA8, 0x77,
    0xCA, 0xA1, 0x6C, 0x94, 0x41, 0xBC, 0x41, 0x06, 0x51, 0x23, 0x85, 0x51, 0x19, 0x31, 0xAB, 0xE6,
    0x5F, 0x94, 0xCE, 0x5F, 0xF3, 0xBD, 0x0E, 0x8B, 0x2E, 0xAA, 0xB0, 0xF8, 0xA2, 0x0A, 0x4B, 0x2F,
    0x11, 0x58, 0x76, 0x99, 0xC2, 0xF2, 0x2E, 0x09, 0x57, 0x0C, 0xC8, 0xB8, 0xCE, 0x62, 0xDD, 0xB7,
    0x36, 0x14, 0x23, 0x11, 0xA5, 0x48, 0x42, 0x39, 0x52, 0x50, 0x89, 0x54, 0x54, 0x20, 0x15, 0x45,
    0xB7, 0x93, 0x51, 0x70, 0x23, 0x01, 0x45, 0x37, 0x92, 0x51, 0x72, 0x73, 0x0A, 0xCA, 0x6E, 0x4E,
    0xED, 0xCE, 0x06, 0x5E, 0x04, 0x3F, 0x2F, 0xD4, 0xDE, 0x99, 0x7B, 0x64, 0x33, 0x16, 0x3E, 0xFC,
    0x8A, 0x14, 0x5B, 0x6B, 0x58, 0x48, 0x1E, 0x70, 0x20, 0x7E, 0x93, 0x01, 0xD2, 0x3A, 0x03, 0xE4,
    0xF5, 0x06, 0x28, 0x1B, 0x0D, 0x4E, 0x09, 0xE4, 0x36, 0x1D, 0xB4, 0x7B, 0x0C, 0x30, 0x9D, 0x30,
    0x41, 0xBF, 0x57, 0x7B, 0xD3, 0xB0, 0x4F, 0x5D, 0xC3, 0x1C, 0x50, 0xA7, 0x9A, 0x0E, 0x6B, 0x09,
    0xD3, 0x61, 0x8A, 0x32, 0x1F, 0x26, 0x67, 0x5A, 0x8F, 0x92, 0x75, 0x96, 0xA3, 0xAA, 0xCE, 0xA4,
    0xB3, 0x3A, 0x18, 0x0F, 0xA9, 0xA0, 0xDF, 0x23, 0x07, 0xB5, 0x43, 0x0E, 0x59, 0x83, 0x0C, 0x31,
    0xB5, 0x52, 0x84, 0x95, 0x4A, 0x30, 0x3A, 0x5B, 0x0C, 0xFD, 0x41, 0x02, 0x8B, 0xDB, 0x28, 0xCC,
    0xFB, 0x4A, 0x8E, 0x05, 0xE7, 0x15, 0xF8, 0xF4, 0x82, 0x12, 0x8B, 0x2F, 0x2A, 0xB1, 0xF8, 0x12,
    0x81, 0xA5, 0x97, 0x28, 0xAC, 0xBC, 0xAA, 0x45, 0x1E, 0xCC, 0x58, 0xDD, 0x4A, 0x7F, 0x9B, 0x7E,
    0x8D, 0xA9, 0xCF, 0xB8, 0xC6, 0xCD, 0xCC, 0xB8, 0x66, 0xA2, 0xB2, 0xAF, 0x99, 0x88, 0xB5, 0xD7,
    0xCD, 0x53, 0x72, 0xDB, 0x6D, 0x55, 0xF9, 0x37, 0xEC, 0xED, 0x35, 0x98, 0x8E, 0x92, 0xDB, 0x29,
    0x28, 0x6A, 0x4F, 0x46, 0x49, 0x77, 0x49, 0xFC, 0x90, 0x0D, 0x7C, 0x39, 0x54, 0xDF, 0x9C, 0x9D,
    0x2D, 0x1C, 0xE7, 0x4F, 0x22, 0xAA, 0x31, 0x0C, 0x95, 0x6C, 0xB3, 0x20, 0x6E, 0x13, 0x83, 0xB8,
    0x0D, 0xF4, 0x0F, 0x12, 0x1A, 0x0C, 0x50, 0x34, 0xE8, 0xA0, 0x6D, 0x32, 0x42, 0xBD, 0x87, 0xEE,
    0xD4, 0xED, 0x31, 0x4C, 0x37, 0xEC, 0x35, 0xF4, 0x15, 0xC6, 0x77, 0x61, 0x3D, 0xAE, 0x79, 0xCD,
    0x78, 0x84, 0x5A, 0xC2, 0x1C, 0x22, 0xA1, 0x6D, 0x22, 0x20, 0xAD, 0x93, 0x42, 0xB4, 0x5E, 0x82,
    0xD0, 0x92, 0x78, 0x8C, 0xCA, 0x88, 0x83, 0xBC, 0x51, 0x86, 0x4F, 0xCE, 0x11, 0x98, 0x79, 0x46,
    0x81, 0xD9, 0x67, 0x15, 0x98, 0xFB, 0x95, 0x12, 0x0B, 0xBE, 0xE6, 0x25, 0xB8, 0x44, 0xAC, 0x6A,
    0xD7, 0x60, 0x4D, 0x87, 0x1E, 0xE9, 0xED, 0xF4, 0xF2, 0x8C, 0xDB, 0x86, 0xD7, 0x85, 0xED, 0x77,
    0x51, 0xF9, 0xBD, 0xA3, 0x57, 0xE1, 0xAD, 0xC4, 0xA4, 0xE2, 0x5B, 0x49, 0x1D, 0x55, 0x98, 0x86,
    0x42, 0xE7, 0x2A, 0x91, 0x82, 0x12, 0xBE, 0x24, 0xF8, 0x4C, 0xB8, 0x39, 0x1D, 0xD5, 0xB7, 0x67,
    0x62, 0x3B, 0x96, 0xA0, 0xE6, 0xF6, 0x9C, 0x20, 0x61, 0xFC, 0x8F, 0x98, 0x54, 0xA5, 0xDF, 0x25,
    0xDE, 0x6A, 0x85, 0xA8, 0x86, 0x46, 0x6C, 0x2D, 0x0D, 0xF1, 0x5D, 0x09, 0x92, 0xCD, 0x7A, 0x50,
    0x4D, 0x66, 0x90, 0x3B, 0x99, 0x53, 0xE4, 0x36, 0xDD, 0x40, 0x61, 0xDC, 0x83, 0x20, 0x77, 0x29,
    0x7D, 0xE5, 0x3B, 0x94, 0x5F, 0x8B, 0xB7, 0xAA, 0x10, 0x52, 0x2C, 0x86, 0x6F, 0x56, 0x1C, 0xC4,
    0x9B, 0x65, 0x98, 0xFA, 0xB9, 0x0A, 0xA9, 0xA7, 0x54, 0x98, 0x76, 0x5A, 0x81, 0x19, 0xBC, 0x84,
    0x2F, 0x95, 0x98, 0xFB, 0x95, 0x02, 0xF3, 0xCF, 0x2B, 0xB0, 0xEA, 0x96, 0x06, 0xCB, 0xDB, 0xA8,
    0xAB, 0xCB, 0xAF, 0xA8, 0x03, 0x85, 0xED, 0x3D, 0x88, 0xA2, 0xF6, 0xA4, 0x37, 0x8B, 0x6F, 0x27,
    0x1F, 0xAE, 0xC6, 0x34, 0xE7, 0x2A, 0xE1, 0x2C, 0x89, 0x1B, 0xAE, 0x92, 0xE0, 0x25, 0xD4, 0x61,
    0x3E, 0x2A, 0x3B, 0x66, 0x1D, 0xDB, 0x0C, 0xC7, 0x1F, 0x85, 0xB1, 0xDD, 0x84, 0x56, 0xB0, 0x7E,
    0xA2, 0x06, 0x1B, 0x22, 0xAB, 0x18, 0x44, 0x57, 0xD3, 0x10, 0xD5, 0x30, 0x88, 0xA9, 0xA5, 0x11,
    0xB7, 0x91, 0x86, 0x62, 0x87, 0x19, 0xB2, 0xAD, 0xCC, 0x69, 0xC9, 0x66, 0xAA, 0x97, 0x30, 0xEE,
    0xE7, 0x88, 0xAA, 0x12, 0xBF, 0x12, 0x5A, 0x25, 0x39, 0x33, 0x3A, 0x5F, 0x02, 0xD1, 0x46, 0x19,
    0x92, 0x4E, 0x92, 0x48, 0x38, 0xAE, 0x42, 0x12, 0xBF, 0x5C, 0x9E, 0x52, 0x62, 0xEA, 0x69, 0x25,
    0x66, 0x7C, 0xE1, 0xCA, 0x84, 0x25, 0xD7, 0x49, 0x2C, 0xBB, 0x4E, 0x5D, 0x58, 0x7C, 0x81, 0x7C,
    0x5B, 0xD8, 0xCE, 0xCF, 0x91, 0x75, 0x4E, 0xFF, 0x4C, 0xE1, 0xAD, 0x84, 0x23, 0xFC, 0xFC, 0x90,
    0xDF, 0x96, 0x70, 0x7F, 0x49, 0x74, 0x4C, 0xC3, 0x56, 0x7C, 0x8A, 0xAA, 0x8E, 0x99, 0x13, 0x85,
    0x71, 0xDD, 0x84, 0x96, 0x32, 0x05, 0xD1, 0x0D, 0x76, 0x44, 0x54, 0x30, 0x88, 0xAC, 0xE4, 0x25,
    0x30, 0x98, 0xBC, 0x9E, 0x41, 0xEC, 0x26, 0x16, 0xF1, 0x5B, 0xB8, 0xCE, 0xD8, 0x0D, 0xDA, 0xF7,
    0x84, 0x31, 0x0F, 0xCB, 0x4B, 0x29, 0xA1, 0x2F, 0x88, 0xEA, 0x14, 0x57, 0x6C, 0x2D, 0x6A, 0x58,
    0x9A, 0x09, 0x58, 0x8F, 0xAA, 0xE0, 0xE0, 0x25, 0x9C, 0x54, 0x61, 0xCA, 0x67, 0xBC, 0x04, 0x05,
    0xE6, 0x5D, 0x20, 0xF0, 0xC9, 0xD7, 0x44, 0xFB, 0xA2, 0x2F, 0xC5, 0xAF, 0x08, 0xE3, 0x1F, 0x96,
    0x9C, 0xEB, 0xC6, 0x97, 0x0B, 0x6F, 0x25, 0xDC, 0x2C, 0xBA, 0x9D, 0x88, 0x82, 0x76, 0x7E, 0x72,
    0xEC, 0x5A, 0x25, 0xA6, 0xA0, 0x0E, 0x73, 0x51, 0x7E, 0x63, 0xFA, 0x46, 0x61, 0x8C, 0x93, 0x8F,
    0xCB, 0x8D, 0x4F, 0x05, 0x17, 0xB1, 0x6D, 0x61, 0x95, 0x46, 0x84, 0x95, 0x31, 0xDD, 0x12, 0xA2,
    0xAA, 0x19, 0x48, 0x76, 0xDA, 0x11, 0x5D, 0xAD, 0x9B, 0x2D, 0x8C, 0x79, 0x14, 0xF4, 0x07, 0xD4,
    0x1A, 0x53, 0x8B, 0xEE, 0x36, 0x7B, 0x88, 0x04, 0x77, 0x88, 0x80, 0xF9, 0x08, 0x01, 0x1B, 0xBF,
    0x5C, 0x9E, 0x70, 0x49, 0x98, 0xF9, 0x85, 0x0A, 0x53, 0x3F, 0x53, 0xC1, 0x2F, 0x47, 0xF2, 0xCD,
    0x9B, 0xB3, 0x45, 0x56, 0x61, 0xFC, 0xA3, 0x90, 0x73, 0xD5, 0x6C, 0xA9, 0xC2, 0x54, 0xE4, 0xB5,
    0xD9, 0x90, 0xDF, 0xEE, 0xB8, 0xBB, 0x54, 0x26, 0xA3, 0xFC, 0x0E, 0x9F, 0x09, 0x53, 0xEF, 0x54,
    0xDE, 0x9C, 0xF6, 0xE3, 0x2C, 0x0E, 0x2A, 0x31, 0x06, 0x84, 0xAE, 0xB7, 0x21, 0xB8, 0x84, 0x45,
    0x48, 0x29, 0x83, 0x89, 0x77, 0x25, 0x44, 0xD5, 0x70, 0x88, 0xAA, 0x61, 0x3B, 0xA2, 0xAA, 0xB4,
    0xCF, 0x0B, 0x63, 0x1E, 0x16, 0xD9, 0x4E, 0x42, 0x4F, 0x9F, 0x60, 0xA0, 0x6D, 0x52, 0x43, 0xB7,
    0x8F, 0x04, 0x7D, 0x80, 0x00, 0x77, 0x88, 0x74, 0x4A, 0xE0, 0x9F, 0x1B, 0xA6, 0x9C, 0x22, 0x90,
    0x74, 0x42, 0x85, 0x91, 0xAB, 0xE3, 0x30, 0x70, 0x51, 0x1C, 0xC6, 0x56, 0x10, 0x08, 0x29, 0x12,
    0x27, 0x0A, 0xDB, 0x79, 0x58, 0x32, 0x2E, 0x3B, 0xFE, 0xBA, 0xB6, 0xDD, 0x7C, 0xA5, 0xE0, 0xB6,
    0xC3, 0x25, 0xA1, 0x8D, 0x97, 0x90, 0x88, 0xA2, 0xF6, 0x24, 0x6C, 0xC2, 0x6C, 0x94, 0xB5, 0x4F,
    0x89, 0x10, 0xC6, 0xB8, 0x8D, 0xC9, 0xE7, 0xAC, 0x21, 0x1B, 0x12, 0x30, 0xAE, 0x90, 0x45, 0x70,
    0x31, 0x8B, 0x90, 0x12, 0x16, 0x61, 0x65, 0x2C, 0xA2, 0xEB, 0x6C, 0x98, 0x58, 0x4E, 0x57, 0x0A,
    0xEF, 0x7F, 0x58, 0xE2, 0x1B, 0x49, 0x92, 0x3C, 0x4C, 0x43, 0xB5, 0x5B, 0x0D, 0x62, 0x27, 0x09,
    0xF5, 0x6E, 0xF2, 0xAE, 0x04, 0x3E, 0x13, 0x48, 0x38, 0x8E, 0x51, 0xB0, 0x35, 0x13, 0xCE, 0xC1,
    0x0F, 0x58, 0x10, 0x83, 0x80, 0x4C, 0x31, 0x26, 0x14, 0x4B, 0x10, 0xBF, 0x8D, 0x84, 0xB4, 0x2E,
    0xDE, 0x22, 0x6C, 0xEF, 0x61, 0xC9, 0x6C, 0x65, 0x33, 0xCB, 0x90, 0x84, 0xB5, 0xD7, 0x2D, 0xC8,
    0xBB, 0x6E, 0x45, 0x7E, 0x9B, 0xDD, 0x59, 0x12, 0x1B, 0x31, 0x0B, 0x45, 0x6D, 0x49, 0x3F, 0xCE,
    0xE6, 0x8F, 0xF2, 0xD8, 0x8C, 0xF1, 0xD5, 0x0E, 0x8C, 0x29, 0x60, 0x31, 0xB6, 0x90, 0xC5, 0xF8,
    0x22, 0x16, 0x13, 0x4A, 0x58, 0x44, 0x35, 0x38, 0x10, 0x56, 0x4E, 0x1B, 0x85, 0xF7, 0x3F, 0x0C,
    0xD1, 0x75, 0x6A, 0x99, 0xAC, 0x89, 0x81, 0x64, 0xBB, 0x06, 0x92, 0xAD, 0x24, 0x14, 0x3B, 0x48,
    0x10, 0xBB, 0x48, 0xA8, 0xF7, 0xB8, 0x24, 0x98, 0x9A, 0xD5, 0x30, 0x1F, 0xD5, 0x60, 0x44, 0x5A,
    0x1C, 0xDE, 0x9B, 0x2F, 0x82, 0x7F, 0x66, 0x1C, 0xC6, 0x17, 0x88, 0x11, 0x59, 0x11, 0x0F, 0x69,
    0xBD, 0x14, 0x4C, 0x33, 0x05, 0x7A, 0xAF, 0x94, 0x15, 0xB6, 0xFB, 0x30, 0x64, 0x5D, 0x63, 0x64,
    0x25, 0x48, 0x40, 0x76, 0xAB, 0x11, 0x39, 0xD7, 0x4C, 0xC8, 0xE5, 0x45, 0xB4, 0xD9, 0xE0, 0x5C,
    0x25, 0xDA, 0x1C, 0xA5, 0xC2, 0xFB, 0xDD, 0xFC, 0x73, 0x99, 0xEA, 0xA0, 0x0A, 0x3B, 0x02, 0xD7,
    0x71, 0x08, 0xCA, 0x77, 0x49, 0x18, 0x57, 0xCC, 0x22, 0x7C, 0x93, 0x0D, 0xA1, 0xE5, 0x4C, 0x98,
    0xF0, 0xFE, 0x9F, 0x23, 0x74, 0x3D, 0x11, 0x27, 0xDA, 0x49, 0x43, 0xD4, 0xA8, 0x45, 0x4C, 0x1D,
    0x85, 0xB8, 0x46, 0x12, 0x92, 0x6D, 0x14, 0x14, 0x3B, 0x28, 0x67, 0x26, 0xE8, 0x0F, 0x69, 0xF9,
    0x2C, 0xE8, 0x18, 0x95, 0x1E, 0xD7, 0x36, 0x70, 0xA9, 0x18, 0x7E, 0xE9, 0xB1, 0x18, 0x97, 0x1F,
    0x8F, 0x88, 0x8A, 0x78, 0xC4, 0x6D, 0x90, 0x40, 0xB5, 0x45, 0x0A, 0xBA, 0x49, 0x8E, 0xA4, 0x33,
    0x14, 0x6C, 0x87, 0x24, 0x5A, 0x61, 0xFB, 0x3F, 0x47, 0xF6, 0x35, 0xD6, 0x6F, 0x5D, 0xA7, 0x05,
    0x19, 0xAD, 0x2C, 0x32, 0x5B, 0x39, 0x64, 0x5F, 0x37, 0x39, 0xB3, 0xA1, 0x0C, 0x29, 0xBC, 0x88,
    0xED, 0xC2, 0xFB, 0xDD, 0x7C, 0xB3, 0x99, 0xCD, 0x81, 0xA5, 0x36, 0x04, 0xE4, 0x72, 0x08, 0xCC,
    0xE3, 0x30, 0x86, 0x17, 0x51, 0xC8, 0x21, 0xB4, 0xD6, 0x8E, 0x71, 0xA5, 0xDC, 0xCF, 0x3F, 0x40,
    0xDC, 0x43, 0x50, 0xA5, 0x3A, 0x3A, 0xBC, 0x91, 0x46, 0xF8, 0x66, 0x2D, 0xC2, 0x37, 0x50, 0x88,
    0xDA, 0x4C, 0x41, 0x54, 0x4F, 0x22, 0x6E, 0x0B, 0x05, 0xE9, 0x56, 0x0A, 0x54, 0x93, 0x0E, 0x9A,
    0x43, 0xBA, 0x4E, 0xC3, 0x11, 0xCD, 0xD0, 0x9E, 0xD6, 0x88, 0x77, 0xFD, 0x73, 0x25, 0x37, 0x82,
    0xCB, 0xE4, 0x98, 0x58, 0x16, 0x8F, 0xD8, 0x5A, 0x09, 0x14, 0x8D, 0x12, 0x68, 0x76, 0x49, 0xC1,
    0x36, 0xC9, 0x60, 0x3F, 0xA6, 0xC0, 0xB4, 0xAF, 0xD4, 0x48, 0x3C, 0x26, 0x57, 0x09, 0xFB, 0xF9,
    0x67, 0x2C, 0xBD, 0x48, 0x0D, 0xCB, 0xBE, 0xCD, 0x61, 0x4D, 0xAB, 0x01, 0xE9, 0xAD, 0xB4, 0x53,
    0x42, 0xD6, 0x35, 0x13, 0x8A, 0xBE, 0x4B, 0xE0, 0x45, 0xEC, 0x13, 0xDE, 0xEF, 0x36, 0x2A, 0x93,
    0x59, 0x1F, 0x50, 0x6C, 0x87, 0x5F, 0x0E, 0x87, 0x80, 0xB5, 0x77, 0x25, 0xE4, 0x73, 0x98, 0xB0,
    0x3E, 0x01, 0x43, 0x97, 0x69, 0x1E, 0xF8, 0x0A, 0x2B, 0xC4, 0xAF, 0x58, 0x1D, 0x31, 0x76, 0xA3,
    0x01, 0xC1, 0xB5, 0x3A, 0x4C, 0xA8, 0xA6, 0x10, 0x56, 0x4B, 0x21, 0x62, 0xE3, 0x5D, 0x09, 0x75,
    0x14, 0x64, 0xBB, 0x74, 0x50, 0x35, 0xE9, 0xBF, 0x93, 0xEF, 0xA0, 0xC6, 0x75, 0xC5, 0x7C, 0xBC,
    0x2E, 0x7E, 0x78, 0x44, 0x8D, 0xFC, 0x56, 0x7C, 0x83, 0x02, 0xB2, 0x7A, 0x09, 0xD4, 0x3B, 0xA4,
    0xA0, 0xF7, 0x49, 0x61, 0x3E, 0x28, 0x83, 0xFD, 0x88, 0x0C, 0xC9, 0x27, 0x15, 0x98, 0x7E, 0x9E,
    0x82, 0xBD, 0x59, 0x2C, 0xBD, 0xBF, 0xB7, 0x07, 0xC3, 0xED, 0x91, 0x11, 0xD9, 0xDF, 0xB1, 0x58,
    0x75, 0x55, 0x8B, 0xD5, 0x57, 0xF5, 0x58, 0x73, 0x95, 0x46, 0xC6, 0x55, 0x16, 0x05, 0xDF, 0xD9,
    0x91, 0x7D, 0xCD, 0xF4, 0xE3, 0x0C, 0x18, 0x9E, 0xC1, 0x66, 0x8D, 0x2E, 0x76, 0x60, 0x54, 0x16,
    0xE7, 0x94, 0x30, 0xFA, 0x6E, 0x26, 0x8C, 0x2F, 0xB7, 0x61, 0xE0, 0x3C, 0xD5, 0x09, 0x37, 0x37,
    0xB7, 0x7F, 0x17, 0xC6, 0x08, 0x19, 0x56, 0x48, 0x86, 0x8D, 0xAE, 0xD2, 0x23, 0xB0, 0x52, 0x87,
    0xC0, 0x32, 0x0A, 0x63, 0x2B, 0x29, 0x04, 0xD7, 0xB8, 0x24, 0x4C, 0xDA, 0x48, 0x21, 0x66, 0xAB,
    0x0E, 0x92, 0xDD, 0x06, 0xC4, 0x35, 0x50, 0xA1, 0xC2, 0xD8, 0xD8, 0xEA, 0x78, 0x3F, 0xE5, 0x0E,
    0xC5, 0x1D, 0x5D, 0x93, 0x12, 0xFA, 0x3D, 0x52, 0x70, 0xFB, 0x65, 0xB0, 0x1E, 0x96, 0xC1, 0x7E,
    0x54, 0x0E, 0xC7, 0x51, 0x19, 0x92, 0x4F, 0x29, 0x30, 0xF5, 0x4B, 0x02, 0x09, 0x47, 0x65, 0x71,
    0xC2, 0xD8, 0x9F, 0x42, 0x51, 0x27, 0x3F, 0x90, 0xF5, 0x8D, 0x0E, 0x2B, 0x2E, 0xAB, 0xB1, 0xEA,
    0xB2, 0x16, 0x69, 0x57, 0xF4, 0x58, 0x7D, 0x85, 0x86, 0x73, 0xAF, 0xE1, 0x1A, 0x53, 0x2E, 0xBC,
    0xDF, 0x6D, 0xC8, 0x6A, 0x36, 0xD1, 0xAF, 0x38, 0x11, 0x23, 0x32, 0x39, 0x97, 0x84, 0x6C, 0x0E,
    0xA3, 0xD7, 0x72, 0x18, 0x53, 0x60, 0xC2, 0xF0, 0x4C, 0x16, 0xFF, 0x20, 0x26, 0x2E, 0x13, 0xC6,
    0xDC, 0xCB, 0xE0, 0x02, 0x6D, 0xD4, 0xB0, 0x12, 0xDD, 0xF7, 0xA3, 0xCA, 0x74, 0xF0, 0x2D, 0xA4,
    0x30, 0xBA, 0x84, 0xC2, 0xC7, 0xE5, 0x6A, 0x8C, 0xAD, 0x52, 0x3B, 0x33, 0x21, 0xA2, 0x4E, 0x0B,
    0xD1, 0x0E, 0x1A, 0x51, 0x9B, 0x35, 0x93, 0x84, 0xB1, 0x5D, 0x90, 0xDB, 0xA5, 0x1F, 0x31, 0x87,
    0x55, 0x9D, 0xE6, 0xA3, 0x2A, 0x98, 0x0F, 0xCA, 0x61, 0x3D, 0x22, 0x87, 0xAD, 0x99, 0x97, 0x20,
    0x83, 0xED, 0xA8, 0x0C, 0x89, 0x27, 0x95, 0x48, 0xF9, 0x9C, 0xDF, 0x80, 0x51, 0x2A, 0x84, 0xB1,
    0xF7, 0xF2, 0xC6, 0x0C, 0xC9, 0x1C, 0xF3, 0x31, 0x0D, 0xD2, 0xAE, 0x13, 0x58, 0x76, 0x89, 0xC4,
    0x8A, 0x4B, 0x6A, 0xAC, 0xBC, 0xAC, 0xC5, 0xAA, 0x2B, 0x3A, 0x14, 0xC0, 0xC2, 0x97, 0xC5, 0x5C,
    0x61, 0x8C, 0x9B, 0xF7, 0x6A, 0x66, 0xEC, 0x88, 0x7C, 0x07, 0x86, 0x66, 0x70, 0x18, 0x9E, 0xC9,
    0x61, 0x64, 0x96, 0x11, 0xBE, 0xD9, 0x46, 0x8C, 0xCE, 0x35, 0xC2, 0x3F, 0x87, 0x83, 0xBB, 0x29,
    0x06, 0xBD, 0xE8, 0xC8, 0x52, 0xCF, 0x14, 0xF1, 0xFB, 0x6E, 0x8E, 0xBB, 0x9B, 0x19, 0x70, 0xFB,
    0x43, 0xFF, 0x6C, 0xF5, 0x5B, 0xEF, 0xE4, 0x90, 0x2B, 0x07, 0x15, 0xE9, 0xE1, 0x9D, 0xAF, 0xC1,
    0x90, 0x3C, 0x12, 0xC3, 0x0B, 0x29, 0xF8, 0x16, 0x51, 0x08, 0x28, 0xE5, 0x25, 0x50, 0x08, 0xDE,
    0xA0, 0x45, 0xF8, 0x56, 0x1A, 0xA1, 0xB5, 0x1A, 0x91, 0xB0, 0x5F, 0x21, 0xF4, 0x3E, 0xC9, 0x38,
    0x6B, 0x0B, 0xF1, 0x9D, 0xA3, 0x85, 0x80, 0xE5, 0xB0, 0x1C, 0xD6, 0x66, 0x99, 0xF3, 0xE2, 0x45,
    0xB8, 0x7E, 0x56, 0xC2, 0x7E, 0x92, 0x02, 0xBD, 0x5F, 0x99, 0xA9, 0xDD, 0x4D, 0xBC, 0xE7, 0xB8,
    0x67, 0x63, 0x25, 0x30, 0x4F, 0xF5, 0x8E, 0xCF, 0x0A, 0xE9, 0x3A, 0x9F, 0x55, 0x72, 0xCC, 0x3A,
    0x2B, 0xC7, 0x92, 0xCB, 0x0A, 0x2C, 0xBE, 0xA0, 0xC2, 0xD2, 0x8B, 0xAE, 0x57, 0xEC, 0x15, 0x57,
    0x34, 0xC8, 0x85, 0x09, 0x69, 0x57, 0xB5, 0x93, 0xEF, 0xEF, 0xD5, 0xCD, 0xCD, 0xED, 0xC3, 0x5C,
    0xD3, 0xB3, 0xDE, 0x6B, 0xD8, 0x9B, 0x43, 0xB2, 0xCC, 0x18, 0x9A, 0xCE, 0x61, 0x78, 0x86, 0xD1,
    0x29, 0x61, 0x54, 0x36, 0x87, 0x80, 0x7C, 0x33, 0xDE, 0x9E, 0x26, 0x43, 0x4F, 0x43, 0x34, 0x3C,
    0xEC, 0x31, 0xF0, 0x4C, 0x8E, 0x3D, 0xFE, 0xF2, 0x6C, 0xC9, 0xB6, 0xD7, 0x17, 0x2B, 0x8E, 0xBE,
    0xB5, 0x9A, 0xC0, 0x80, 0x42, 0x03, 0xDE, 0xCD, 0x22, 0xF1, 0x7E, 0x36, 0x09, 0xAF, 0x5C, 0x0A,
    0x43, 0xF2, 0x29, 0x97, 0x84, 0x62, 0x0A, 0x81, 0x95, 0x5A, 0x8C, 0xAF, 0x67, 0x10, 0x54, 0xA9,
    0x8E, 0x17, 0xF6, 0xF9, 0x20, 0xB8, 0x43, 0x8A, 0x10, 0xC7, 0x29, 0x02, 0xF6, 0x16, 0x15, 0x2C,
    0x47, 0xE4, 0xB0, 0x34, 0xCB, 0x9D, 0x1B, 0x2A, 0xC6, 0x83, 0x72, 0x30, 0xFB, 0xE4, 0xD0, 0xED,
    0x96, 0x83, 0x3E, 0xA2, 0x81, 0x62, 0x8B, 0x02, 0x93, 0xAB, 0xA5, 0x27, 0x42, 0x8B, 0xA5, 0xDB,
    0x03, 0x73, 0xE2, 0x8F, 0xFA, 0xAE, 0x91, 0xE2, 0xBD, 0xC5, 0x4A, 0x4C, 0x2A, 0x8F, 0xC7, 0xD2,
    0x56, 0x39, 0x16, 0x7C, 0x2D, 0xC7, 0xC2, 0x0B, 0x72, 0x2C, 0xBA, 0xA8, 0xC4, 0x92, 0x4B, 0x04,
    0x56, 0xB4, 0xAA, 0xB1, 0xFC, 0xAA, 0xFA, 0xDB, 0xB4, 0x56, 0xCD, 0x4F, 0x6F, 0x90, 0x78, 0xAD,
    0x66, 0x2B, 0x86, 0xAE, 0x4B, 0x80, 0xCF, 0x6A, 0x0E, 0x1F, 0xA6, 0x73, 0x18, 0xC6, 0x67, 0x03,
    0x2F, 0x21, 0xC7, 0x25, 0xA2, 0x8F, 0x3E, 0x12, 0xCF, 0x6B, 0x22, 0xE0, 0x91, 0x22, 0xC6, 0x2B,
    0xF3, 0x15, 0x78, 0x7D, 0x19, 0x81, 0xFE, 0x2B, 0x09, 0xF0, 0x12, 0xDE, 0xCE, 0x20, 0x5C, 0x12,
    0x72, 0x48, 0x0C, 0xCE, 0x73, 0x49, 0x18, 0x59, 0xAA, 0xC1, 0x47, 0x1B, 0x19, 0xF8, 0x97, 0x50,
    0x4A, 0x61, 0x5F, 0x3F, 0x87, 0xE9, 0x90, 0x22, 0xC2, 0x71, 0x9A, 0x84, 0xAD, 0x45, 0x05, 0xD3,
    0x21, 0x05, 0x8C, 0x07, 0x14, 0x60, 0xF6, 0x29, 0xA0, 0xDD, 0x2D, 0x07, 0xB1, 0x4D, 0x06, 0x69,
    0xBD, 0x0C, 0xB1, 0x1B, 0x64, 0x88, 0x5C, 0xAF, 0xC4, 0x84, 0x32, 0x15, 0x46, 0xAF, 0x95, 0x63,
    0xC0, 0x7C, 0x31, 0xDE, 0x9F, 0x17, 0x87, 0xE9, 0x67, 0xE4, 0x98, 0x7F, 0x41, 0x86, 0x79, 0x5F,
    0xCB, 0x9C, 0x5F, 0x79, 0x09, 0x9F, 0x5E, 0x54, 0x60, 0xCD, 0x1D, 0x2D, 0x2F, 0x62, 0xAB, 0xB0,
    0xAF, 0x6E, 0xBC, 0xD7, 0x70, 0xE3, 0x3E, 0x5C, 0x97, 0x00, 0xAF, 0x34, 0x0E, 0xDE, 0x77, 0x25,
    0x38, 0x4B, 0x22, 0x83, 0x83, 0x6F, 0xAE, 0x09, 0x5E, 0x4B, 0x34, 0x78, 0x4E, 0x39, 0x11, 0xBD,
    0x98, 0x48, 0xBC, 0x98, 0x12, 0x8B, 0x97, 0xE7, 0x48, 0xF0, 0xDA, 0x22, 0x39, 0xFA, 0xAF, 0x54,
    0xE1, 0xED, 0x74, 0x02, 0xEF, 0x64, 0x92, 0xDD, 0x99, 0xE0, 0x53, 0xA0, 0xC5, 0x88, 0x1A, 0x06,
    0x23, 0x8A, 0x28, 0x4A, 0xD8, 0xCF, 0xC3, 0x62, 0x3C, 0xA4, 0x98, 0xEC, 0x38, 0xAD, 0x86, 0xF9,
    0x18, 0x01, 0x7A, 0x9F, 0xDC, 0x39, 0x78, 0x72, 0x3B, 0xBF, 0xB1, 0x22, 0x47, 0x4C, 0xAD, 0x0C,
    0x11, 0xE5, 0x32, 0x8C, 0xCB, 0x97, 0xC2, 0x3F, 0x5D, 0x82, 0xC1, 0x8B, 0xC4, 0x78, 0x75, 0x6A,
    0x0C, 0xA8, 0x1D, 0x52, 0xCC, 0xFB, 0xDA, 0x55, 0x02, 0x73, 0xCE, 0xC9, 0x30, 0xF7, 0xBC, 0x14,
    0xF3, 0xBF, 0x96, 0x61, 0xC1, 0x05, 0x39, 0xD2, 0xBF, 0xD7, 0xF1, 0x7B, 0x0D, 0x0F, 0x9E, 0x44,
    0xF9, 0x7A, 0x1A, 0xB4, 0x8A, 0x3D, 0xE2, 0xB3, 0xD6, 0xEE, 0x92, 0x90, 0xC6, 0xE1, 0xC3, 0xD5,
    0x9C, 0xB3, 0x24, 0xF8, 0x6C, 0xF0, 0xCD, 0x33, 0xE1, 0x83, 0x05, 0x24, 0x9E, 0x27, 0xC3, 0xD1,
    0xC7, 0x14, 0x8D, 0x7E, 0xA9, 0x62, 0xBC, 0x3A, 0x57, 0x8A, 0x37, 0x96, 0x2A, 0xF0, 0x66, 0x1A,
    0x9F, 0x05, 0x24, 0xDE, 0xC9, 0x20, 0x31, 0x20, 0x5F, 0x07, 0xAF, 0x52, 0x1A, 0x5E, 0xB9, 0xA4,
    0x5A, 0xD8, 0xC7, 0xA3, 0xC2, 0xEE, 0x53, 0xC4, 0x98, 0x8E, 0x91, 0x60, 0x9B, 0x49, 0x10, 0xFC,
    0xE0, 0x1B, 0xE5, 0x88, 0xDD, 0x28, 0xC7, 0xA4, 0x4A, 0x19, 0x82, 0x0B, 0x64, 0x18, 0x9D, 0x29,
    0x85, 0xF7, 0x92, 0x78, 0xF4, 0x9F, 0x11, 0x87, 0xF8, 0x4D, 0x32, 0xCC, 0x39, 0xA7, 0xC4, 0xB4,
    0xD3, 0x72, 0x67, 0x16, 0xCC, 0x3A, 0x2B, 0xC3, 0xEC, 0x2F, 0x65, 0x98, 0x7B, 0x4E, 0x86, 0x25,
    0x6D, 0x04, 0xE6, 0x7F, 0x2D, 0x3F, 0x93, 0x76, 0x3A, 0xE6, 0xCF, 0xC2, 0x3E, 0xEE, 0xC3, 0x2B,
    0x8D, 0xFD, 0x98, 0xCF, 0x82, 0xC1, 0x69, 0x46, 0x0C, 0x5E, 0xE5, 0x92, 0xC0, 0x97, 0xC4, 0x90,
    0x35, 0x2E, 0x09, 0x7E, 0xEB, 0x2C, 0x18, 0x30, 0x8F, 0xC4, 0x73, 0x64, 0x38, 0xDC, 0x6D, 0x22,
    0xBC, 0x3C, 0x23, 0x1E, 0xAF, 0x2D, 0x90, 0xE3, 0x8D, 0x65, 0x4A, 0xBC, 0x9D, 0xA1, 0xC6, 0xFB,
    0xA5, 0x2C, 0xDE, 0x59, 0xA7, 0xBD, 0xF4, 0x4E, 0x16, 0xF9, 0xC0, 0xA7, 0x47, 0x71, 0x9D, 0x69,
    0x44, 0x7C, 0xA3, 0x29, 0x5D, 0x5C, 0xC7, 0x1E, 0x90, 0xD4, 0x33, 0xFB, 0xE5, 0x5B, 0xD9, 0x0C,
    0xE9, 0x16, 0xDA, 0x5F, 0x78, 0x5F, 0x17, 0xD4, 0x4E, 0x59, 0x80, 0xF6, 0x00, 0xF1, 0xA5, 0xBE,
    0x59, 0x07, 0x49, 0xBD, 0x12, 0x51, 0x95, 0x32, 0x84, 0x16, 0xC9, 0x10, 0x98, 0x2D, 0xC5, 0xD0,
    0xE5, 0xFC, 0xE0, 0x63, 0x21, 0xAA, 0x96, 0x61, 0xD6, 0x17, 0x04, 0xA6, 0x9C, 0x54, 0x62, 0x0A,
    0xBF, 0x64, 0x7E, 0xA6, 0xC0, 0xF4, 0xCF, 0xE5, 0x98, 0x79, 0x46, 0x86, 0x39, 0x67, 0xE5, 0x58,
    0x71, 0x47, 0x8B, 0x79, 0xE7, 0xE4, 0x51, 0xC2, 0xB6, 0x7F, 0x92, 0x41, 0xAB, 0xD8, 0xEC, 0x21,
    0x85, 0xC9, 0x18, 0xB4, 0x92, 0x75, 0x4A, 0xF0, 0x4A, 0x63, 0xEF, 0x93, 0xE0, 0x9B, 0x6B, 0xC6,
    0x7B, 0x73, 0x09, 0xBC, 0x60, 0x98, 0x84, 0x17, 0x53, 0xC5, 0x78, 0xED, 0x53, 0x02, 0x6F, 0xA6,
    0x6B, 0xF1, 0x66, 0x3A, 0xD5, 0xF1, 0x6E, 0xAE, 0x66, 0xF9, 0x1B, 0xAB, 0x94, 0xBD, 0x85, 0x6D,
    0x76, 0x11, 0x55, 0xCD, 0xCE, 0xE1, 0x77, 0x9C, 0x64, 0xBB, 0xEC, 0x90, 0x6C, 0x31, 0x41, 0xBE,
    0xD5, 0x08, 0x72, 0xAF, 0x15, 0xE4, 0x5E, 0x0B, 0xE4, 0x8D, 0xF4, 0xF2, 0x07, 0x9D, 0xEC, 0xC4,
    0x35, 0xC4, 0x3D, 0xAB, 0xDC, 0x41, 0xCC, 0x8B, 0xDD, 0xAC, 0x6C, 0x8B, 0xAE, 0x53, 0x23, 0xB8,
    0x9C, 0xC4, 0xA8, 0x0C, 0x05, 0xDE, 0x9D, 0x23, 0x46, 0x74, 0xA5, 0x1C, 0x53, 0x4F, 0x75, 0x9D,
    0x4B, 0x28, 0x91, 0xD2, 0xA2, 0x74, 0x8A, 0x98, 0xFA, 0x99, 0x1C, 0xD3, 0x3E, 0x93, 0x63, 0xC9,
    0x4D, 0x2D, 0x66, 0x7D, 0x21, 0xAB, 0x10, 0xB6, 0xF9, 0x40, 0xBC, 0x57, 0x30, 0xFF, 0x35, 0x78,
    0xB5, 0xE9, 0xB8, 0x4F, 0x5E, 0xC2, 0x3D, 0x12, 0x38, 0xF8, 0xA4, 0xB1, 0xDD, 0x25, 0x31, 0x2A,
    0xCF, 0x82, 0x01, 0x0B, 0x28, 0xBC, 0x60, 0x8C, 0xDA, 0xD7, 0x6F, 0x5A, 0x7C, 0xD1, 0xAB, 0x8B,
    0x55, 0xBA, 0x37, 0x57, 0x2A, 0x3D, 0x85, 0x6D, 0xDD, 0x4B, 0x78, 0x25, 0xBB, 0x5C, 0xBC, 0x33,
    0x01, 0xD1, 0x35, 0x0C, 0xA2, 0xAB, 0xF8, 0x1D, 0x27, 0x03, 0x62, 0x6B, 0x0D, 0x88, 0xDB, 0xC8,
    0x6F, 0x93, 0xD3, 0xD0, 0x1E, 0x76, 0x40, 0xBE, 0xC5, 0x90, 0x27, 0x8C, 0xBB, 0x97, 0xA8, 0xCD,
    0x92, 0x5E, 0x21, 0x15, 0x0A, 0xC2, 0x3F, 0x5B, 0x5E, 0x30, 0x60, 0xBE, 0x78, 0x4F, 0x54, 0x85,
    0xF2, 0xFB, 0x94, 0x16, 0x35, 0xEC, 0x3F, 0x71, 0x42, 0x95, 0x72, 0x42, 0x81, 0x4F, 0x2E, 0x69,
    0x30, 0xEB, 0x9C, 0xEA, 0xEC, 0x94, 0xAF, 0xA8, 0x67, 0x85, 0x6D, 0xFD, 0x53, 0x06, 0x2F, 0x37,
    0xF6, 0xF3, 0xCE, 0x34, 0x9F, 0xF7, 0xC9, 0xB5, 0x63, 0xD0, 0x2A, 0xCE, 0x25, 0xE1, 0x6E, 0x49,
    0x7C, 0xB8, 0x86, 0xC3, 0x90, 0x0C, 0x0E, 0xA3, 0x0A, 0xED, 0x18, 0x96, 0xC3, 0xCD, 0x13, 0xC6,
    0xFE, 0x14, 0x13, 0xCA, 0xD8, 0xC5, 0xD1, 0x5B, 0x1C, 0x08, 0xAF, 0xE0, 0xF7, 0x19, 0x68, 0x44,
    0x56, 0xD2, 0xAE, 0x6D, 0xB7, 0xF5, 0x34, 0x62, 0x36, 0xF0, 0xDB, 0x6E, 0x06, 0xE7, 0xDE, 0xA3,
    0xFA, 0xA0, 0x1D, 0xD2, 0x06, 0x7D, 0x96, 0x30, 0xFE, 0xA7, 0xA0, 0x9B, 0x54, 0xA9, 0x09, 0x27,
    0xF5, 0xDF, 0x9B, 0xF9, 0x73, 0x89, 0x43, 0x77, 0xCF, 0x25, 0x9A, 0xF9, 0x53, 0x2A, 0x15, 0x12,
    0x8F, 0x2A, 0x31, 0xFD, 0x9C, 0x06, 0xD3, 0xCE, 0x92, 0xAD, 0x49, 0xC7, 0xE5, 0x8F, 0xBC, 0xBD,
    0xE6, 0xC4, 0x6B, 0x85, 0xA1, 0xBF, 0x57, 0xA6, 0xE5, 0x92, 0xCF, 0x5A, 0x07, 0x06, 0xAF, 0xBC,
    0x5F, 0x82, 0x0F, 0x2F, 0x21, 0x9D, 0x83, 0x6F, 0x49, 0x22, 0x86, 0xE7, 0x18, 0xE7, 0x08, 0x63,
    0xEF, 0x65, 0x4C, 0x31, 0x3B, 0x3F, 0xBC, 0xDE, 0xE1, 0xDC, 0x68, 0x09, 0xBD, 0x67, 0xB3, 0x85,
    0xDF, 0x7B, 0x8C, 0xAA, 0xA6, 0x31, 0x99, 0x97, 0xC0, 0xEF, 0x3D, 0x6E, 0x30, 0x40, 0xBC, 0x91,
    0x97, 0x60, 0x83, 0x6C, 0x0B, 0xBD, 0x5A, 0xD8, 0xCE, 0xBD, 0xE8, 0xF7, 0xA8, 0x93, 0xED, 0xA7,
    0x58, 0x70, 0xFC, 0xE1, 0x4C, 0x13, 0x05, 0xD3, 0x01, 0x97, 0x04, 0xE7, 0x79, 0xE5, 0x61, 0x02,
    0x53, 0x3E, 0xD7, 0x62, 0xCA, 0x69, 0xAA, 0xDD, 0xD1, 0xAC, 0x18, 0x2C, 0x8C, 0x7D, 0x24, 0xBC,
    0x56, 0x70, 0xEF, 0x7A, 0x67, 0x5A, 0x5A, 0x7D, 0xB2, 0x6D, 0xDD, 0xE5, 0xD0, 0x5D, 0x12, 0xFC,
    0xBC, 0x90, 0x6E, 0x84, 0x6F, 0x49, 0x12, 0x86, 0x66, 0x73, 0x33, 0x85, 0xB1, 0x3C, 0x81, 0xF9,
    0xDC, 0x27, 0x21, 0x1B, 0x13, 0x30, 0xB6, 0x88, 0xDF, 0x63, 0x60, 0x30, 0xA1, 0x98, 0x41, 0x48,
    0x09, 0x83, 0xB0, 0x32, 0x1A, 0xE1, 0x15, 0x34, 0x26, 0x55, 0xD2, 0x88, 0xAA, 0xA2, 0x31, 0xB9,
    0x9A, 0x46, 0xCC, 0x7A, 0x57, 0x49, 0xF0, 0x12, 0xA8, 0x03, 0x76, 0xC8, 0xB6, 0x30, 0x2B, 0x84,
    0xED, 0xF1, 0xE8, 0xF6, 0x6A, 0x12, 0xCC, 0x2D, 0x46, 0xD0, 0x7B, 0xB5, 0xA0, 0x77, 0xAB, 0xC1,
    0xEE, 0x55, 0xC3, 0xB8, 0x8F, 0x82, 0x69, 0x3F, 0x05, 0xF3, 0x01, 0x12, 0x89, 0xA7, 0xB4, 0x48,
    0x3A, 0xA9, 0xEE, 0xB0, 0x1C, 0x90, 0x0D, 0x15, 0xC6, 0xFE, 0x22, 0x06, 0x2D, 0x31, 0x0C, 0xF2,
    0xCA, 0xB4, 0xB4, 0x79, 0x67, 0xDB, 0xEE, 0x66, 0x82, 0xD1, 0x99, 0x09, 0xDD, 0x25, 0x91, 0x6E,
    0xC4, 0xC8, 0x42, 0x07, 0x86, 0x65, 0x9B, 0x4A, 0x87, 0x66, 0xB3, 0x7E, 0x23, 0x72, 0x99, 0x57,
    0x7C, 0xD7, 0xB2, 0xA3, 0x47, 0xE7, 0x99, 0xCA, 0x82, 0x2A, 0x1D, 0x08, 0xCC, 0x67, 0xF1, 0xF1,
    0x3A, 0x06, 0x41, 0x05, 0x0C, 0xC6, 0x15, 0x32, 0x08, 0x2E, 0xE6, 0x45, 0xD0, 0x08, 0xAF, 0x31,
    0x21, 0xB2, 0xD6, 0x84, 0x88, 0x72, 0x43, 0xB7, 0x04, 0xD1, 0x7A, 0x03, 0x62, 0x78, 0x09, 0x1B,
    0x68, 0x10, 0x7B, 0xAD, 0x90, 0x35, 0xD0, 0x9B, 0xE5, 0xF5, 0xDA, 0x71, 0xF2, 0x06, 0xC3, 0xEB,
    0xCA, 0x46, 0xAD, 0xAF, 0x66, 0xA7, 0x21, 0x9F, 0x39, 0x62, 0x84, 0x96, 0x3F, 0xA1, 0xDA, 0xA1,
    0x81, 0x7E, 0x97, 0xC6, 0x25, 0x61, 0x0F, 0x05, 0x6E, 0x2F, 0x05, 0xDB, 0x31, 0x1D, 0x6C, 0xC7,
    0x35, 0x77, 0x4C, 0x7B, 0x55, 0xA3, 0x84, 0xE3, 0xF8, 0x5F, 0x31, 0x68, 0xA9, 0xFE, 0x43, 0xEF,
    0x2C, 0xEB, 0x0D, 0x9F, 0x2C, 0x97, 0x84, 0x2E, 0x01, 0xDD, 0x25, 0xB1, 0x9A, 0x03, 0xFF, 0x2E,
    0x31, 0x22, 0xD7, 0x8A, 0x61, 0x99, 0x1C, 0xFC, 0x0A, 0x6C, 0x08, 0x28, 0x71, 0xC0, 0x6F, 0x2D,
    0x8B, 0x80, 0x5C, 0x16, 0x81, 0x79, 0x2C, 0xC6, 0xE4, 0xB3, 0x08, 0x72, 0xEE, 0x38, 0x31, 0x08,
    0xAB, 0xB5, 0x22, 0xB8, 0x94, 0x69, 0x09, 0x2B, 0x63, 0x0E, 0x47, 0xD7, 0x59, 0x11, 0x51, 0x61,
    0x40, 0x64, 0x15, 0x3F, 0x2F, 0x18, 0x5C, 0xF3, 0xC2, 0x7A, 0x1A, 0x71, 0xB5, 0x06, 0x28, 0x76,
    0x9A, 0xA0, 0xDA, 0x65, 0x74, 0x1E, 0xD1, 0x51, 0xBB, 0x59, 0xE8, 0xF6, 0x9B, 0x40, 0xF2, 0x27,
    0x54, 0x5B, 0x74, 0x50, 0x6F, 0xD7, 0xBA, 0x24, 0xEC, 0xD4, 0x80, 0xDE, 0xA5, 0x86, 0xF9, 0xB0,
    0x1E, 0xE6, 0x66, 0x6D, 0x27, 0xBD, 0x53, 0x15, 0x20, 0xFC, 0xFD, 0x7F, 0x15, 0x06, 0x2E, 0x61,
    0x46, 0x78, 0x65, 0x5A, 0x6E, 0x79, 0x67, 0x59, 0xEF, 0x9B, 0x13, 0xBA, 0x2E, 0x1F, 0xE7, 0x04,
    0x69, 0xC4, 0xB0, 0x4C, 0xA3, 0xF3, 0x11, 0x7A, 0x64, 0x16, 0xE7, 0x7C, 0x84, 0xF6, 0xCB, 0x61,
    0x31, 0x3A, 0x97, 0xC5, 0x47, 0x79, 0x2C, 0x02, 0xD7, 0x31, 0x08, 0xAE, 0xB6, 0x63, 0x7C, 0xB9,
    0xE9, 0xCB, 0xE0, 0x02, 0xB6, 0x57, 0x68, 0xB5, 0xE3, 0xE9, 0x89, 0xD5, 0xC6, 0x13, 0x51, 0xF5,
    0xB6, 0xBB, 0x25, 0xC1, 0xB8, 0xB2, 0xA1, 0xC6, 0x95, 0x0D, 0xB1, 0x1B, 0xF4, 0x10, 0xF3, 0xA7,
    0x53, 0xF5, 0x34, 0x64, 0xF5, 0xFC, 0x31, 0x9D, 0x1E, 0xCA, 0x06, 0x3D, 0x54, 0x5B, 0x74, 0x20,
    0xB7, 0xEA, 0xA0, 0xDE, 0xA6, 0x85, 0x76, 0xBB, 0x06, 0xCC, 0x7E, 0x03, 0xB8, 0x43, 0xFA, 0xEF,
    0xF4, 0xDB, 0x89, 0xB1, 0xC2, 0xDF, 0xFB, 0x57, 0x65, 0xE0, 0x0A, 0xDA, 0xDF, 0x3B, 0xCB, 0xF2,
    0x0D, 0x2F, 0xE1, 0xDE, 0xD5, 0xC1, 0x75, 0xB1, 0xF0, 0x5E, 0xCD, 0x3A, 0x57, 0x09, 0xD7, 0x0B,
    0x15, 0xE7, 0x7C, 0xBD, 0xE6, 0x45, 0xF8, 0xE6, 0x70, 0xCE, 0x6C, 0x18, 0x53, 0x61, 0xC3, 0x98,
    0x12, 0xF3, 0x79, 0xFF, 0x7C, 0xFD, 0xAB, 0x5D, 0x6D, 0x8E, 0x29, 0xE5, 0xFA, 0x84, 0x55, 0x9B,
    0x4E, 0x45, 0x3A, 0x37, 0x60, 0x19, 0x44, 0x54, 0x32, 0x88, 0xAC, 0xA6, 0x11, 0x5D, 0xE3, 0x9A,
    0x20, 0xF9, 0x13, 0xAA, 0xAE, 0x55, 0x82, 0x3F, 0xA1, 0x92, 0xD5, 0xEB, 0x9D, 0xC7, 0x74, 0xAA,
    0x46, 0x1D, 0x88, 0x2D, 0x3A, 0xE8, 0xF6, 0xD0, 0xA0, 0x0F, 0xD0, 0xD0, 0xEE, 0xF8, 0xF1, 0x3E,
    0xC3, 0x6F, 0xC2, 0xFB, 0x4B, 0x0C, 0x41, 0x5E, 0x19, 0xE6, 0xEF, 0x9C, 0x12, 0x84, 0x99, 0x70,
    0xF7, 0x11, 0xBA, 0xFB, 0xC1, 0x89, 0x17, 0x91, 0xC9, 0x61, 0x44, 0x16, 0x87, 0x80, 0x32, 0x07,
    0x02, 0x8A, 0xCC, 0x17, 0xFC, 0xD6, 0x1A, 0xFA, 0x0B, 0xDB, 0x0C, 0xCA, 0x35, 0x78, 0x84, 0x55,
    0x1B, 0x3F, 0x8F, 0x6C, 0xB0, 0x23, 0xAC, 0x9C, 0x41, 0x78, 0x25, 0x8D, 0x49, 0x55, 0xB4, 0x73,
    0x95, 0xE0, 0x8F, 0xE9, 0xF8, 0x79, 0xC1, 0xB9, 0x4A, 0xDC, 0x23, 0x41, 0x5E, 0xAF, 0x83, 0x9A,
    0x2F, 0x8B, 0x26, 0x0E, 0xAA, 0x7A, 0xEA, 0xE1, 0x9E, 0xF2, 0x7E, 0x2D, 0x5E, 0x77, 0xC4, 0x85,
    0x0E, 0x5C, 0xCE, 0x60, 0x48, 0x2E, 0xFF, 0xF2, 0xE4, 0x9A, 0x14, 0xBB, 0x57, 0x88, 0xEE, 0xB9,
    0xC1, 0x95, 0x0D, 0xC3, 0xB2, 0x8C, 0xF0, 0x2F, 0x4F, 0x86, 0xEF, 0x3A, 0xCB, 0x91, 0x91, 0x2B,
    0x1F, 0x7C, 0xD0, 0x39, 0xAE, 0x88, 0x73, 0x0F, 0xA9, 0x31, 0xED, 0x89, 0xDA, 0x9A, 0x88, 0x89,
    0xD5, 0x5C, 0xF7, 0x2A, 0xD1, 0x95, 0x0D, 0xA2, 0x5A, 0x1A, 0xB1, 0x1B, 0x68, 0x88, 0x37, 0xD2,
    0x90, 0xD6, 0xD1, 0xD0, 0xEC, 0x35, 0x43, 0xBC, 0x59, 0x8F, 0xB1, 0xAB, 0xC4, 0x62, 0x61, 0x5B,
    0xFF, 0x12, 0x7A, 0x4C, 0x18, 0x1A, 0xF9, 0xAA, 0x4D, 0x04, 0xAF, 0x35, 0x26, 0x0C, 0xC9, 0xB1,
    0xC3, 0x27, 0xC3, 0x02, 0xAF, 0xD5, 0x26, 0x78, 0xA7, 0x99, 0xE0, 0xBD, 0xC6, 0x04, 0x9F, 0x0C,
    0x33, 0x86, 0xE6, 0xD8, 0x30, 0x24, 0xDB, 0x7C, 0x7B, 0x64, 0x81, 0x23, 0x95, 0x7F, 0xC2, 0x14,
    0xB6, 0x21, 0x64, 0x58, 0x5A, 0xCC, 0x9F, 0x27, 0x6D, 0xB4, 0xDA, 0x42, 0xAB, 0x4C, 0x37, 0x22,
    0x37, 0x9A, 0x11, 0xB9, 0x9E, 0x43, 0x64, 0x0D, 0x8B, 0xE8, 0xF5, 0x0C, 0x44, 0x1B, 0x58, 0x88,
    0xEB, 0x8C, 0x90, 0x6D, 0x33, 0x21, 0xBE, 0x9E, 0x45, 0xC0, 0x0A, 0x19, 0xDC, 0x45, 0x7E, 0x72,
    0x61, 0x1B, 0xFF, 0x5A, 0x5E, 0xEA, 0x1D, 0xF3, 0xCC, 0xC4, 0x61, 0x78, 0xC9, 0x38, 0x09, 0x6F,
    0xCF, 0x50, 0xE0, 0xFD, 0x85, 0x3A, 0x0C, 0x5C, 0x62, 0xC0, 0x07, 0x8B, 0x75, 0x78, 0x67, 0x8E,
    0x0A, 0x2F, 0x5B, 0xA2, 0xD1, 0x53, 0x36, 0xE6, 0xD6, 0x5F, 0x83, 0x06, 0x3F, 0xF4, 0xCC, 0xFC,
    0x47, 0xBF, 0xE1, 0x3E, 0xBD, 0x88, 0x09, 0xED, 0xEF, 0x4E, 0x89, 0x81, 0xDF, 0x2A, 0x02, 0x63,
    0xD7, 0x69, 0x31, 0xBE, 0x50, 0x8B, 0xF1, 0xEB, 0x34, 0x18, 0xB3, 0x46, 0x85, 0xC1, 0xA9, 0xD1,
    0x78, 0x2E, 0xD2, 0x17, 0x6E, 0xFD, 0xFB, 0xFF, 0xE2, 0x57, 0xED, 0x5F, 0x95, 0x27, 0x06, 0xBF,
    0x16, 0xFF, 0x97, 0xA1, 0x6F, 0xE2, 0xC9, 0xE1, 0x6F, 0xE1, 0xA9, 0x31, 0x83, 0xF0, 0x4C, 0xD8,
    0x10, 0xFC, 0x3D, 0x6C, 0x28, 0x9E, 0x0E, 0x19, 0x82, 0xA7, 0x43, 0x87, 0xA2, 0x87, 0xC8, 0x1F,
    0x2F, 0x28, 0xC7, 0x7E, 0xDF, 0x4B, 0x3E, 0x36, 0x58, 0x18, 0x2B, 0xE4, 0x79, 0x65, 0x88, 0x7F,
    0x4F, 0x32, 0xF4, 0x4E, 0x8F, 0xF8, 0x71, 0x78, 0x2A, 0x22, 0xC0, 0x79, 0x3D, 0x13, 0xF5, 0x11,
    0xFE, 0x1E, 0x31, 0x1A, 0xFF, 0x3D, 0x6E, 0x24, 0xFE, 0xD3, 0xEF, 0x43, 0xFC, 0x69, 0xD4, 0x10,
    0xB8, 0x7D, 0x30, 0x40, 0x2F, 0x8C, 0xFD, 0x3F, 0xE5, 0xC9, 0x61, 0x6F, 0x29, 0xFE, 0x36, 0xCE,
    0x0B, 0x4F, 0x05, 0x7B, 0xE3, 0xE9, 0x09, 0x3E, 0x78, 0x26, 0x7C, 0x38, 0x7A, 0x44, 0xFB, 0xE1,
    0xB9, 0xB8, 0x00, 0xF4, 0x94, 0x7E, 0x8C, 0xDE, 0x54, 0x30, 0x7A, 0x6B, 0x43, 0xBE, 0xED, 0x6B,
    0x08, 0x99, 0x20, 0x8C, 0xED, 0xA2, 0x97, 0x7E, 0xE2, 0xE8, 0x5E, 0xFA, 0x88, 0x5B, 0xBD, 0x75,
    0xE1, 0xE8, 0xA9, 0x0C, 0xC6, 0x73, 0xB2, 0xF1, 0xE8, 0x11, 0x17, 0x84, 0x67, 0xA2, 0x03, 0xF1,
    0x54, 0xF8, 0x68, 0xFC, 0x2D, 0xD4, 0xDF, 0x79, 0x3D, 0x19, 0x38, 0xE4, 0x17, 0x9D, 0x54, 0xFD,
    0xE6, 0x3C, 0x1D, 0xF2, 0xA1, 0xFA, 0xD9, 0xC9, 0xA3, 0xD0, 0x23, 0xCA, 0x17, 0xCF, 0x89, 0xFC,
    0xF1, 0x7C, 0x7C, 0x20, 0x5E, 0x90, 0x07, 0xA1, 0x17, 0x31, 0x1E, 0xBD, 0xD5, 0x13, 0xD0, 0x97,
    0x0E, 0x87, 0x87, 0x31, 0x12, 0x1E, 0xA6, 0xA8, 0x79, 0x9E, 0xA6, 0xE8, 0xFE, 0xFD, 0xA8, 0x80,
    0x27, 0x5E, 0x77, 0x84, 0xFD, 0x87, 0xBB, 0x35, 0xEA, 0x15, 0x77, 0xCB, 0xE4, 0x54, 0x77, 0x63,
    0xD4, 0x77, 0xEE, 0x5C, 0x14, 0x7A, 0x6B, 0x27, 0xA2, 0x97, 0x3A, 0x14, 0x2F, 0x10, 0x21, 0x78,
    0x5E, 0x1E, 0x8C, 0xE7, 0xC4, 0xE3, 0xD0, 0x23, 0x36, 0x08, 0x3D, 0x24, 0xE3, 0xF1, 0x74, 0x98,
    0x9F, 0x4D, 0xD8, 0xEF, 0xEF, 0x8A, 0x1E, 0x91, 0x23, 0x0D, 0x3D, 0x15, 0x63, 0xF1, 0x82, 0x2C,
    0x08, 0xBD, 0x14, 0x63, 0xD1, 0x9B, 0x08, 0x46, 0x6F, 0x4D, 0x08, 0xFA, 0xEA, 0x26, 0xC2, 0x9D,
    0x17, 0xC0, 0x45, 0xE2, 0xC5, 0x84, 0x38, 0x78, 0x98, 0xA3, 0xE0, 0x6E, 0x89, 0x3E, 0xE3, 0x61,
    0x9D, 0xFC, 0xB9, 0xBB, 0x39, 0xFA, 0xDB, 0x17, 0x93, 0xC4, 0x70, 0x37, 0x47, 0xA3, 0x2F, 0x3B,
    0x09, 0x7D, 0xE9, 0x08, 0xF4, 0xD1, 0x85, 0xA3, 0xB7, 0x7A, 0x22, 0x7A, 0x11, 0xA1, 0xE8, 0xA9,
    0x98, 0x80, 0x9E, 0xE4, 0x44, 0x3C, 0x1B, 0x3B, 0x26, 0x49, 0xD8, 0xDF, 0xEF, 0x92, 0x17, 0x64,
    0x41, 0x5C, 0x5F, 0x43, 0x38, 0xFA, 0xA8, 0x43, 0xD0, 0x47, 0x13, 0x0A, 0x77, 0xFD, 0x44, 0x78,
    0x30, 0x11, 0xF0, 0xE4, 0x22, 0xE1, 0x69, 0x8C, 0x82, 0xA7, 0x39, 0x0A, 0x2F, 0xDA, 0x26, 0xE3,
    0xC5, 0x84, 0x58, 0x78, 0xF2, 0x97, 0x4D, 0x04, 0x4F, 0x4B, 0x34, 0x3C, 0xCC, 0xD1, 0x7C, 0x76,
    0xC0, 0x9D, 0x8B, 0x84, 0x3B, 0x3D, 0x09, 0x7D, 0xF5, 0x11, 0xE8, 0xA3, 0x0D, 0x47, 0x5F, 0x36,
    0x1A, 0x3D, 0x15, 0xC1, 0xA9, 0xC2, 0x7E, 0x7E, 0xD7, 0xF4, 0xD1, 0x4C, 0xB0, 0x7A, 0x5A, 0x26,
    0x3B, 0x07, 0xEE, 0xC1, 0x4C, 0x72, 0x0D, 0xDE, 0xC4, 0x0F, 0x3E, 0x1A, 0xFC, 0xBF, 0x7B, 0x5A,
    0x1F, 0x70, 0x75, 0x89, 0xE0, 0x78, 0x11, 0x51, 0xF0, 0xB4, 0xC7, 0xA1, 0xAF, 0x2E, 0xE2, 0x27,
    0xDF, 0x34, 0x7F, 0xF7, 0x78, 0xD0, 0x11, 0x89, 0x2F, 0x25, 0x8A, 0x9D, 0x03, 0xE6, 0x3F, 0x59,
    0x7E, 0x70, 0x9E, 0x56, 0xFE, 0xBA, 0x3B, 0x58, 0xDB, 0x8F, 0x2F, 0x0F, 0xEB, 0x64, 0x78, 0xF0,
    0xF7, 0xD9, 0x44, 0xE8, 0x37, 0x45, 0x02, 0x77, 0x63, 0xD4, 0x3F, 0xDD, 0x6B, 0xF8, 0xDD, 0xE3,
    0x61, 0x8C, 0x26, 0x3D, 0xED, 0xA2, 0xCE, 0x7E, 0x29, 0x62, 0x78, 0x58, 0xA3, 0x5D, 0x83, 0xBB,
    0xE7, 0x13, 0xF7, 0xE0, 0x07, 0xDD, 0x75, 0xF1, 0x3F, 0x5B, 0x27, 0xA3, 0x5F, 0x4A, 0x3C, 0xFA,
    0x25, 0xC5, 0xF1, 0xE2, 0x7E, 0x9F, 0xB3, 0xFD, 0xA3, 0xE2, 0x61, 0x8C, 0xFA, 0xC0, 0x33, 0x21,
    0x66, 0xD3, 0x8B, 0xC9, 0x62, 0xE7, 0xA7, 0xCA, 0xD7, 0xBD, 0x87, 0x5D, 0x04, 0x0F, 0x9B, 0xC8,
    0xF5, 0xD5, 0x21, 0x82, 0x67, 0x62, 0x2C, 0xFA, 0x4D, 0x95, 0xA0, 0x5F, 0xAA, 0xF3, 0xFF, 0xB7,
    0x79, 0xD8, 0xA2, 0x1E, 0xF9, 0x4F, 0xEC, 0x7F, 0xF7, 0xB8, 0x3B, 0x44, 0xFE, 0x1E, 0x8E, 0x98,
    0xD5, 0x9E, 0x36, 0xD1, 0x29, 0x0F, 0x4B, 0x74, 0xA7, 0x67, 0x42, 0x8C, 0x73, 0xE0, 0x9E, 0x76,
    0xD1, 0xB7, 0x9E, 0x0E, 0xD1, 0xE7, 0x1E, 0x09, 0x71, 0x59, 0x1E, 0x8E, 0xB8, 0x31, 0xC2, 0xB8,
    0xFF, 0x77, 0x0C, 0x58, 0x2A, 0xFB, 0x53, 0x9F, 0x64, 0x89, 0x87, 0x47, 0x62, 0xEC, 0x07, 0x1E,
    0x0E, 0xD1, 0xC0, 0x7E, 0xC9, 0xA2, 0x17, 0xFB, 0xCD, 0xA3, 0x9E, 0x10, 0xDE, 0xF7, 0x98, 0xC7,
    0x3C, 0xE6, 0x31, 0xBF, 0x35, 0xFF, 0x03, 0xED, 0x2F, 0x93, 0xF1, 0xB0, 0x8C, 0x38, 0x24, 0x00,
    0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60, 0x82
};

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

struct ModSettings {
    int idleThresholdSeconds = 120;
    int saveIntervalSeconds = 30;
    int dailyGoalMinutes = 0;
    ThemeMode themeMode = ThemeMode::Auto;
    bool showTrayIcon = true;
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
std::array<DaySummary, 6> g_past6Days;
std::wstring g_currentActiveAppKey;
std::wstring g_currentActiveAppDisplay;
std::unordered_map<std::wstring, AppDisplayMeta> g_appMetaCache;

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
bool g_trayPromoteChecked = false;
int g_trayPromoteAttempts = 0;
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
IWICBitmapSource* g_logoWicBitmap = nullptr;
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
int g_hoveredBarIndex = -1;
int g_hoveredAppRow = -1;
bool g_hoverFolderBtn = false;
bool g_hoverGuideNextBtn = false;
bool g_hoverGuideSkipBtn = false;
bool g_isDraggingApps = false;
bool g_didDragScroll = false;
float g_dragStartY = 0.0f;
int g_dragStartOffset = 0;
ULONGLONG g_lastDeactivateHideMs = 0;
bool g_mouseTracking = false;

D2D1_RECT_F g_folderBtnRect{};
D2D1_RECT_F g_appsListRect{};
D2D1_RECT_F g_guideNextBtnRect{};
D2D1_RECT_F g_guideSkipBtnRect{};
std::array<D2D1_RECT_F, 7> g_chartBarRects{};
int g_visibleAppRowsRendered = 0;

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

std::wstring GetCurrentDateString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    return FormatDateString(st);
}

std::wstring GetCurrentTimestampString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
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

void LoadOnboardingPrefs() {
    g_onboardingDone = false;
    if (!g_storageReady || g_prefsJsonPath.empty()) {
        return;
    }
    std::wstring json;
    if (ReadUtf8FileText(g_prefsJsonPath, json) &&
        json.find(L"\"onboardingDone\": true") != std::wstring::npos) {
        g_onboardingDone = true;
    }
}

void SaveOnboardingDone() {
    g_onboardingDone = true;
    g_onboardingStep = 0;
    if (!g_storageReady || g_prefsJsonPath.empty()) {
        return;
    }
    const char content[] = "{\n  \"onboardingDone\": true\n}\n";
    HANDLE hFile =
        CreateFileW(g_prefsJsonPath.c_str(), GENERIC_WRITE, 0, nullptr,
                    CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        WriteFile(hFile, content, static_cast<DWORD>(sizeof(content) - 1),
                  &written, nullptr);
        CloseHandle(hFile);
    }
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

    std::wostringstream ss;
    ss << L"{\n";
    ss << L"  \"date\": \"" << EscapeJsonString(snapshot.dateString)
       << L"\",\n";
    ss << L"  \"totalScreenTimeSeconds\": " << snapshot.totalScreenTimeSeconds
       << L",\n";
    ss << L"  \"totalScreenTimeFormatted\": \""
       << EscapeJsonString(FormatDuration(snapshot.totalScreenTimeSeconds, true))
       << L"\",\n";
    ss << L"  \"unlockCount\": " << snapshot.unlockCount << L",\n";
    ss << L"  \"lastUpdated\": \""
       << EscapeJsonString(GetCurrentTimestampString()) << L"\",\n";
    ss << L"  \"appCount\": " << sortedApps.size() << L",\n";
    ss << L"  \"apps\": [\n";

    for (size_t i = 0; i < sortedApps.size(); ++i) {
        const auto& app = sortedApps[i];
        ss << L"    {\n";
        ss << L"      \"exe\": \"" << EscapeJsonString(app.exeName) << L"\",\n";
        if (!app.exePath.empty()) {
            ss << L"      \"exePath\": \"" << EscapeJsonString(app.exePath)
               << L"\",\n";
        }
        ss << L"      \"seconds\": " << app.activeSeconds << L",\n";
        ss << L"      \"formatted\": \""
           << EscapeJsonString(FormatDuration(app.activeSeconds)) << L"\",\n";
        ss << L"      \"focusCount\": " << app.focusCount << L"\n";
        ss << L"    }" << (i + 1 < sortedApps.size() ? L"," : L"") << L"\n";
    }

    ss << L"  ]\n";
    ss << L"}\n";

    std::wstring jsonContent = ss.str();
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
    GetLocalTime(&nowLocal);
    FILETIME nowFt{};
    SystemTimeToFileTime(&nowLocal, &nowFt);

    ULARGE_INTEGER nowUl{};
    nowUl.LowPart = nowFt.dwLowDateTime;
    nowUl.HighPart = nowFt.dwHighDateTime;

    constexpr ULONGLONG kTicksPerDay = 86400ULL * 10000000ULL;

    for (size_t i = 0; i < 6; ++i) {
        int daysAgo = 6 - static_cast<int>(i);
        ULARGE_INTEGER pastUl = nowUl;
        pastUl.QuadPart -= static_cast<ULONGLONG>(daysAgo) * kTicksPerDay;

        FILETIME pastFt{};
        pastFt.dwLowDateTime = pastUl.LowPart;
        pastFt.dwHighDateTime = pastUl.HighPart;

        SYSTEMTIME pastSt{};
        FileTimeToSystemTime(&pastFt, &pastSt);

        DaySummary& day = g_past6Days[i];
        day.dateString = FormatDateString(pastSt);
        int dow = (pastSt.wDayOfWeek <= 6) ? pastSt.wDayOfWeek : 0;
        day.shortLabel = kDayLetters[dow];

        WCHAR fullBuf[32];
        StringCchPrintfW(fullBuf, ARRAYSIZE(fullBuf), L"%s %u/%u",
                         kDayShort[dow], static_cast<unsigned>(pastSt.wMonth),
                         static_cast<unsigned>(pastSt.wDay));
        day.fullLabel = fullBuf;
        day.totalSeconds = 0;

        if (!g_storageReady) {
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
        }
    }
}

bool IsIgnoredExeName(const std::wstring& exeName);
std::wstring ReadExeFriendlyName(const std::wstring& exePath,
                                 const std::wstring& exeName);
bool GetProcessImageByPid(DWORD pid,
                          std::wstring& outExeName,
                          std::wstring& outFullPath);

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
            LoadRecentHistoryTotals();
            return;
        }
    }

    size_t appsArrayPos = json.find(L"\"apps\": [");
    size_t headerLimit =
        (appsArrayPos != std::wstring::npos) ? appsArrayPos : json.size();
    ParseUintFieldInRange(json, 0, headerLimit,
                          L"\"totalScreenTimeSeconds\":",
                          g_dailyStats.totalScreenTimeSeconds);
    ParseUintFieldInRange(json, 0, headerLimit, L"\"unlockCount\":",
                          g_dailyStats.unlockCount);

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
                auto& record = g_dailyStats.apps[key];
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
                if (meta.friendlyName.empty() && !meta.exePath.empty()) {
                    meta.friendlyName = ReadExeFriendlyName(meta.exePath, exeName);
                }
            }

            curPos = objEnd + 1;
        }
    }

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
    if (!meta.exePath.empty() &&
        (meta.friendlyName.empty() ||
         _wcsicmp(meta.friendlyName.c_str(),
                  StripExeExtension(exeName).c_str()) == 0)) {
        meta.friendlyName = ReadExeFriendlyName(meta.exePath, exeName);
    } else if (meta.friendlyName.empty()) {
        meta.friendlyName = StripExeExtension(exeName);
    }

    if (meta.wicIcon || g_appMetaCache.size() > kMaxCachedIcons) {
        return;
    }

    // 1. Try live window icon first (handles UWP apps like WhatsApp/Settings).
    if (hwnd && IsWindow(hwnd) && !meta.hwndIconAttempted) {
        meta.hwndIconAttempted = true;
        DWORD_PTR iconRes = 0;
        if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                                SMTO_ABORTIFHUNG, 60, &iconRes) &&
            iconRes) {
            meta.wicIcon =
                ConvertHiconToWicBitmap(reinterpret_cast<HICON>(iconRes));
        }
        if (!meta.wicIcon &&
            SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0,
                                SMTO_ABORTIFHUNG, 60, &iconRes) &&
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

    // 2. Fallback to executable shell icon / PE resource icon.
    if (!meta.wicIcon && !meta.exePath.empty() && !meta.pathIconAttempted) {
        meta.pathIconAttempted = true;
        SHFILEINFOW sfi{};
        if (SHGetFileInfoW(meta.exePath.c_str(), 0, &sfi, sizeof(sfi),
                           SHGFI_ICON | SHGFI_LARGEICON) &&
            sfi.hIcon) {
            meta.wicIcon = ConvertHiconToWicBitmap(sfi.hIcon);
            DestroyIcon(sfi.hIcon);
        }
        if (!meta.wicIcon) {
            HICON hLarge = nullptr;
            if (ExtractIconExW(meta.exePath.c_str(), 0, &hLarge, nullptr, 1) >
                    0 &&
                hLarge) {
                meta.wicIcon = ConvertHiconToWicBitmap(hLarge);
                DestroyIcon(hLarge);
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
        if (RegGetValueW(root, subKey.c_str(), nullptr, RRF_RT_REG_SZ, &type,
                         buf, &bufBytes) == ERROR_SUCCESS &&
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

void ResolveMissingVisibleAppMetadata(const std::vector<AppUsageRecord>& apps,
                                      int startIndex,
                                      int count) {
    std::unordered_map<std::wstring, size_t> needPathOrIcon;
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
        if (!meta.wicIcon &&
            (!meta.pidScanAttempted || (!meta.exePath.empty() && !meta.pathIconAttempted))) {
            needPathOrIcon[key] = static_cast<size_t>(idx);
        }
    }
    if (needPathOrIcon.empty()) {
        return;
    }

    // Check running processes if any visible item lacks exePath or window icon.
    bool anyNeedsScan = false;
    for (const auto& pair : needPathOrIcon) {
        const auto& meta = g_appMetaCache[pair.first];
        if (!meta.pidScanAttempted) {
            anyNeedsScan = true;
            break;
        }
    }

    VisibleWindowSearch winSearch{&needPathOrIcon, {}};
    if (anyNeedsScan) {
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
    }

    for (const auto& pair : needPathOrIcon) {
        const auto& app = apps[pair.second];
        auto& meta = g_appMetaCache[pair.first];
        meta.pidScanAttempted = true;
        if (meta.exePath.empty()) {
            meta.exePath = LookupAppPathsRegistry(app.exeName);
        }
        HWND foundHwnd = winSearch.foundHwnds.count(pair.first)
                             ? winSearch.foundHwnds[pair.first]
                             : nullptr;
        UpdateAppMetadataCache(pair.first, app.exeName, meta.exePath,
                               foundHwnd);
    }
}

std::wstring GetFriendlyAppName(const std::wstring& exeName) {
    std::wstring key = ToLowerAscii(exeName);
    auto it = g_appMetaCache.find(key);
    if (it != g_appMetaCache.end() && !it->second.friendlyName.empty()) {
        return it->second.friendlyName;
    }

    // Try resolving from common Windows system path on demand for cached history.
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
        PCWSTR fileName = PathFindFileNameW(fullPath);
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
            SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats);
        }
        g_statsDirty = false;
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

IWICBitmapSource* EnsureEmbeddedLogoWic() {
    if (g_logoWicBitmap) {
        return g_logoWicBitmap;
    }
    if (!g_wicFactory) {
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&g_wicFactory));
    }
    if (!g_wicFactory) {
        return nullptr;
    }

    HGLOBAL hMem =
        GlobalAlloc(GMEM_MOVEABLE, sizeof(kTimeTrackLogoPng));
    if (!hMem) {
        return nullptr;
    }
    void* memPtr = GlobalLock(hMem);
    if (!memPtr) {
        GlobalFree(hMem);
        return nullptr;
    }
    CopyMemory(memPtr, kTimeTrackLogoPng, sizeof(kTimeTrackLogoPng));
    GlobalUnlock(hMem);

    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &stream)) || !stream) {
        GlobalFree(hMem);
        return nullptr;
    }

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
                    g_logoWicBitmap = converter;
                } else {
                    converter->Release();
                }
            }
            frame->Release();
        }
        decoder->Release();
    }
    stream->Release();
    return g_logoWicBitmap;
}

ID2D1Bitmap* GetOrCreateHeaderLogoBitmap() {
    if (g_headerLogoBitmap) {
        return g_headerLogoBitmap;
    }
    if (!g_renderTarget) {
        return nullptr;
    }
    IWICBitmapSource* wic = EnsureEmbeddedLogoWic();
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

std::vector<AppUsageRecord> GetSortedTodayApps() {
    std::vector<AppUsageRecord> sorted;
    sorted.reserve(g_dailyStats.apps.size());
    for (const auto& pair : g_dailyStats.apps) {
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

    auto sortedApps = GetSortedTodayApps();
    int totalApps = static_cast<int>(sortedApps.size());
    int maxOffset = (std::max)(0, totalApps - kMaxVisibleAppRows);
    g_appScrollOffset = std::clamp(g_appScrollOffset, 0, maxOffset);

    ID2D1SolidColorBrush* cardBrush = nullptr;
    ID2D1SolidColorBrush* borderBrush = nullptr;
    ID2D1SolidColorBrush* trackBrush = nullptr;
    ID2D1SolidColorBrush* hoverBrush = nullptr;
    ID2D1SolidColorBrush* accentBrush = nullptr;
    g_renderTarget->CreateSolidColorBrush(pal.card, &cardBrush);
    g_renderTarget->CreateSolidColorBrush(pal.cardBorder, &borderBrush);
    g_renderTarget->CreateSolidColorBrush(pal.trackBg, &trackBrush);
    g_renderTarget->CreateSolidColorBrush(pal.hoverBg, &hoverBrush);
    g_renderTarget->CreateSolidColorBrush(pal.accentPrimary, &accentBrush);

    g_renderTarget->BeginDraw();
    g_renderTarget->Clear(pal.canvas);

    const float contentWidth = kFlyoutWidthDip - kOuterPadDip * 2.0f;
    float y = kOuterPadDip;

    // 1. Header Bar
    {
        ID2D1Bitmap* logoBmp = GetOrCreateHeaderLogoBitmap();
        if (logoBmp) {
            D2D1_RECT_F logoRect{kOuterPadDip, y + 7.0f, kOuterPadDip + 22.0f,
                                 y + 29.0f};
            g_renderTarget->DrawBitmap(
                logoBmp, logoRect, 1.0f,
                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else if (accentBrush) {
            D2D1_POINT_2F iconCenter{kOuterPadDip + 11.0f,
                                     y + kHeaderHeightDip * 0.5f};
            g_renderTarget->DrawEllipse(D2D1_ELLIPSE{iconCenter, 8.0f, 8.0f},
                                        accentBrush, 2.0f);
        }

        DrawTextBox(g_renderTarget, L"TimeTrack", g_fmtTitle,
                    D2D1_RECT_F{kOuterPadDip + 30.0f, y, kOuterPadDip + 126.0f,
                                y + kHeaderHeightDip},
                    pal.textPrimary);

        // Status pill
        std::wstring statusLabel = g_isUserIdle ? L"Idle" : L"Tracking";
        D2D1_COLOR_F statusColor = g_isUserIdle ? pal.amber : pal.accentLime;

        D2D1_RECT_F pillRect{kOuterPadDip + 124.0f, y + 8.0f,
                             kOuterPadDip + 198.0f, y + kHeaderHeightDip - 8.0f};
        if (trackBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{pillRect, 10.0f, 10.0f}, trackBrush);
        }
        ID2D1SolidColorBrush* dotBrush = nullptr;
        if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(statusColor,
                                                            &dotBrush)) &&
            dotBrush) {
            g_renderTarget->FillEllipse(
                D2D1_ELLIPSE{D2D1_POINT_2F{pillRect.left + 11.0f,
                                           (pillRect.top + pillRect.bottom) *
                                               0.5f},
                             3.0f, 3.0f},
                dotBrush);
            dotBrush->Release();
        }
        DrawTextBox(g_renderTarget, statusLabel, g_fmtSmall,
                    D2D1_RECT_F{pillRect.left + 18.0f, pillRect.top,
                                pillRect.right - 6.0f, pillRect.bottom},
                    pal.textSecondary);

        float rightEdge = kOuterPadDip + contentWidth;
        g_folderBtnRect = D2D1_RECT_F{rightEdge - 28.0f, y + 4.0f, rightEdge,
                                      y + kHeaderHeightDip - 4.0f};
        DrawHeaderIcons(g_renderTarget, pal, g_folderBtnRect);
    }

    y += kHeaderHeightDip + kCardGapDip;

    // 2. Hero Card (Ring + Today Total + Unlocks + vs Yesterday)
    {
        D2D1_RECT_F heroCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                             y + kHeroCardHeightDip};
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{heroCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        if (borderBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{heroCard, kCardRadiusDip, kCardRadiusDip},
                borderBrush, 1.0f);
        }

        // Radial Progress Ring
        const float ringRadius = 34.0f;
        D2D1_POINT_2F ringCenter{heroCard.left + kCardPadDip + 40.0f,
                                 heroCard.top + kHeroCardHeightDip * 0.5f};
        if (trackBrush) {
            g_renderTarget->DrawEllipse(
                D2D1_ELLIPSE{ringCenter, ringRadius, ringRadius}, trackBrush,
                7.0f);
        }

        uint32_t totalSec = g_dailyStats.totalScreenTimeSeconds;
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
        DrawTextBox(g_renderTarget, L"TODAY'S SCREEN TIME", g_fmtSection,
                    D2D1_RECT_F{colLeft, heroCard.top + 13.0f, colRight,
                                heroCard.top + 28.0f},
                    pal.textMuted);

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

        // Sub-row: Unlocks + vs Yesterday
        WCHAR unlockBuf[32];
        StringCchPrintfW(unlockBuf, ARRAYSIZE(unlockBuf), L"%u %s",
                         g_dailyStats.unlockCount,
                         (g_dailyStats.unlockCount == 1) ? L"unlock"
                                                         : L"unlocks");

        uint32_t ydaySec = g_past6Days[5].totalSeconds;
        std::wstring deltaText = L"No prior day";
        D2D1_COLOR_F deltaColor = pal.textMuted;
        if (ydaySec > 0) {
            if (totalSec <= ydaySec) {
                uint32_t diff = ydaySec - totalSec;
                deltaText = L"-" + FormatDuration(diff) + L" vs yday";
                deltaColor = pal.emerald;
            } else {
                uint32_t diff = totalSec - ydaySec;
                deltaText = L"+" + FormatDuration(diff) + L" vs yday";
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

    // 3. Last 7 Days Bar Chart Card
    {
        D2D1_RECT_F chartCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                              y + kChartCardHeightDip};
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{chartCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        if (g_onboardingStep == 2) {
            ID2D1SolidColorBrush* hiBrush = nullptr;
            if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                    pal.cardBorderAccent, &hiBrush)) &&
                hiBrush) {
                g_renderTarget->DrawRoundedRectangle(
                    D2D1_ROUNDED_RECT{chartCard, kCardRadiusDip,
                                      kCardRadiusDip},
                    hiBrush, 1.4f);
                hiBrush->Release();
            }
        } else if (borderBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{chartCard, kCardRadiusDip, kCardRadiusDip},
                borderBrush, 1.0f);
        }

        std::array<DaySummary, 7> week;
        for (size_t i = 0; i < 6; ++i) {
            week[i] = g_past6Days[i];
        }
        week[6].dateString = g_dailyStats.dateString;
        week[6].shortLabel = L"Today";
        week[6].fullLabel = L"Today";
        week[6].totalSeconds = g_dailyStats.totalScreenTimeSeconds;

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
        uint32_t avgSec = sumSec / 7;

        DrawTextBox(g_renderTarget, L"LAST 7 DAYS", g_fmtSection,
                    D2D1_RECT_F{chartCard.left + kCardPadDip,
                                chartCard.top + 10.0f,
                                chartCard.left + 140.0f, chartCard.top + 26.0f},
                    pal.textMuted);

        std::wstring chartRightLabel;
        D2D1_COLOR_F chartRightColor = pal.textSecondary;
        if (g_hoveredBarIndex >= 0 && g_hoveredBarIndex < 7) {
            const auto& hd = week[static_cast<size_t>(g_hoveredBarIndex)];
            chartRightLabel =
                hd.fullLabel + L": " + FormatDuration(hd.totalSeconds);
            chartRightColor = pal.accentMint;
        } else {
            chartRightLabel = L"7d avg: " + FormatDuration(avgSec);
        }
        DrawTextBox(g_renderTarget, chartRightLabel, g_fmtSmallRight,
                    D2D1_RECT_F{chartCard.left + 130.0f, chartCard.top + 10.0f,
                                chartCard.right - kCardPadDip,
                                chartCard.top + 26.0f},
                    chartRightColor);

        float plotLeft = chartCard.left + kCardPadDip;
        float plotRight = chartCard.right - kCardPadDip;
        float plotTop = chartCard.top + 34.0f;
        float plotBottom = chartCard.bottom - 26.0f;
        float plotHeight = plotBottom - plotTop;
        float slotWidth = (plotRight - plotLeft) / 7.0f;
        float barWidth = 26.0f;

        for (size_t i = 0; i < 7; ++i) {
            float cx = plotLeft + slotWidth * (static_cast<float>(i) + 0.5f);
            float barLeft = cx - barWidth * 0.5f;
            float barRight = cx + barWidth * 0.5f;

            g_chartBarRects[i] =
                D2D1_RECT_F{barLeft - 4.0f, plotTop, barRight + 4.0f,
                            chartCard.bottom - 6.0f};

            if (g_hoveredBarIndex == static_cast<int>(i) && hoverBrush) {
                g_renderTarget->FillRoundedRectangle(
                    D2D1_ROUNDED_RECT{
                        D2D1_RECT_F{barLeft - 3.0f, plotTop,
                                    barRight + 3.0f, plotBottom + 2.0f},
                        5.0f, 5.0f},
                    hoverBrush);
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
            ID2D1SolidColorBrush* refBrush = nullptr;
            if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(pal.textMuted,
                                                                &refBrush)) &&
                refBrush) {
                refBrush->SetOpacity(0.45f);
                g_renderTarget->DrawLine(D2D1_POINT_2F{plotLeft, refY},
                                         D2D1_POINT_2F{plotRight, refY},
                                         refBrush, 1.0f, dashed);
                refBrush->Release();
            }
            if (dashed) {
                dashed->Release();
            }
        }

        for (size_t i = 0; i < 7; ++i) {
            float cx = plotLeft + slotWidth * (static_cast<float>(i) + 0.5f);
            float barLeft = cx - barWidth * 0.5f;
            float barRight = cx + barWidth * 0.5f;
            bool isHovered = (g_hoveredBarIndex == static_cast<int>(i));

            float ratio =
                static_cast<float>(week[i].totalSeconds) / maxSec;
            float barH = (week[i].totalSeconds > 0)
                             ? (std::max)(4.0f, ratio * plotHeight)
                             : 3.0f;
            D2D1_RECT_F barRect{barLeft, plotBottom - barH, barRight,
                                plotBottom};

            D2D1_COLOR_F barColor = pal.barMuted;
            bool useTodayGrad = false;
            if (i == 6) {
                if (goalSec > 0 && week[i].totalSeconds >= goalSec) {
                    barColor = pal.coral;
                } else {
                    useTodayGrad = true;
                }
            } else if (isHovered) {
                barColor = pal.accentPrimary;
            } else if (week[i].totalSeconds == 0) {
                barColor = pal.trackBg;
            }

            if (useTodayGrad) {
                ID2D1LinearGradientBrush* gradBrush = CreateJadeLimeGradientBrush(
                    g_renderTarget, D2D1_POINT_2F{barLeft, barRect.bottom},
                    D2D1_POINT_2F{barLeft, barRect.top}, pal);
                if (gradBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{barRect, 4.0f, 4.0f}, gradBrush);
                    gradBrush->Release();
                } else {
                    useTodayGrad = false;
                }
            }
            if (!useTodayGrad) {
                ID2D1SolidColorBrush* barBrush = nullptr;
                if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                        barColor, &barBrush)) &&
                    barBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{barRect, 4.0f, 4.0f}, barBrush);
                    barBrush->Release();
                }
            }

            DrawTextBox(g_renderTarget, week[i].shortLabel, g_fmtCenterSmall,
                        D2D1_RECT_F{barLeft - 6.0f, plotBottom + 4.0f,
                                    barRight + 6.0f, chartCard.bottom - 6.0f},
                        (i == 6 || isHovered) ? pal.textPrimary : pal.textMuted);
        }
    }

    y += kChartCardHeightDip + kCardGapDip;

    // 4. Top Apps Today Card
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
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{appsCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        if (g_onboardingStep == 1) {
            ID2D1SolidColorBrush* hiBrush = nullptr;
            if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                    pal.cardBorderAccent, &hiBrush)) &&
                hiBrush) {
                g_renderTarget->DrawRoundedRectangle(
                    D2D1_ROUNDED_RECT{appsCard, kCardRadiusDip, kCardRadiusDip},
                    hiBrush, 1.4f);
                hiBrush->Release();
            }
        } else if (borderBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{appsCard, kCardRadiusDip, kCardRadiusDip},
                borderBrush, 1.0f);
        }

        DrawTextBox(g_renderTarget, L"TOP APPS TODAY", g_fmtSection,
                    D2D1_RECT_F{appsCard.left + kCardPadDip,
                                appsCard.top + 11.0f,
                                appsCard.left + 160.0f, appsCard.top + 27.0f},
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

        if (!sortedApps.empty()) {
            ResolveMissingVisibleAppMetadata(sortedApps, g_appScrollOffset,
                                             visibleRows);
        }

        if (sortedApps.empty()) {
            DrawTextBox(
                g_renderTarget,
                L"Use any application to start building today's breakdown.",
                g_fmtSmall,
                D2D1_RECT_F{rowLeft, rowY, rowRight, rowY + kAppRowHeightDip},
                pal.textSecondary);
        } else {
            uint32_t maxAppSec = (std::max)(1U, sortedApps[0].activeSeconds);
            uint32_t totalScreenSec =
                (std::max)(1U, g_dailyStats.totalScreenTimeSeconds);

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
                if (rowHovered && hoverBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{rowRect, 8.0f, 8.0f}, hoverBrush);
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
                    ID2D1SolidColorBrush* tileBrush = nullptr;
                    D2D1_COLOR_F tileFill = rankColor;
                    tileFill.a = 0.22f;
                    if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                            tileFill, &tileBrush)) &&
                        tileBrush) {
                        g_renderTarget->FillRoundedRectangle(
                            D2D1_ROUNDED_RECT{iconRect, 6.0f, 6.0f}, tileBrush);
                        tileBrush->Release();
                    }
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
                if (trackBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{barBg, 2.25f, 2.25f}, trackBrush);
                }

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
                    ID2D1SolidColorBrush* fillBrush = nullptr;
                    if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                            rankColor, &fillBrush)) &&
                        fillBrush) {
                        g_renderTarget->FillRoundedRectangle(
                            D2D1_ROUNDED_RECT{barFill, 2.25f, 2.25f},
                            fillBrush);
                        fillBrush->Release();
                    }
                }

                rowY += kAppRowHeightDip + kAppRowGapDip;
            }

            if (totalApps > kMaxVisibleAppRows) {
                float trackTop = appsCard.top + kCardPadDip + 30.0f;
                float trackBottom = appsCard.bottom - kCardPadDip - 4.0f;
                float trackH = (std::max)(24.0f, trackBottom - trackTop);
                float trackX = appsCard.right - 8.5f;
                D2D1_RECT_F sbTrack{trackX, trackTop, trackX + 3.0f,
                                    trackBottom};
                if (trackBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{sbTrack, 1.5f, 1.5f}, trackBrush);
                }
                float fracVisible = static_cast<float>(kMaxVisibleAppRows) /
                                    static_cast<float>(totalApps);
                float thumbH = (std::max)(18.0f, trackH * fracVisible);
                int maxScroll = (std::max)(1, totalApps - kMaxVisibleAppRows);
                float fracPos = static_cast<float>(g_appScrollOffset) /
                                static_cast<float>(maxScroll);
                float thumbTop = trackTop + fracPos * (trackH - thumbH);
                D2D1_RECT_F sbThumb{trackX, thumbTop, trackX + 3.0f,
                                    thumbTop + thumbH};
                D2D1_COLOR_F thumbCol =
                    g_isDraggingApps ? pal.accentMint : pal.barMuted;
                ID2D1SolidColorBrush* thumbBrush = nullptr;
                if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                        thumbCol, &thumbBrush)) &&
                    thumbBrush) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1_ROUNDED_RECT{sbThumb, 1.5f, 1.5f}, thumbBrush);
                    thumbBrush->Release();
                }
            }
        }

        y += appsCardHeight + kCardGapDip;
    }

    // 5. Optional First-Run Minimal Interactive Guide (max 2 steps)
    if (g_onboardingStep == 1 || g_onboardingStep == 2) {
        D2D1_RECT_F guideCard{kOuterPadDip, y, kOuterPadDip + contentWidth,
                              y + kOnboardingCardHeightDip};
        if (cardBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{guideCard, kCardRadiusDip, kCardRadiusDip},
                cardBrush);
        }
        ID2D1SolidColorBrush* hiBrush = nullptr;
        if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(
                pal.cardBorderAccent, &hiBrush)) &&
            hiBrush) {
            g_renderTarget->DrawRoundedRectangle(
                D2D1_ROUNDED_RECT{guideCard, kCardRadiusDip, kCardRadiusDip},
                hiBrush, 1.2f);
            hiBrush->Release();
        }

        bool isStepOne = (g_onboardingStep == 1);
        const WCHAR* stepTitle =
            isStepOne ? L"QUICK GUIDE  1/2" : L"QUICK GUIDE  2/2";
        const WCHAR* stepBody =
            isStepOne
                ? L"Scroll or drag apps to view all. Hover rows for opens."
                : L"Hover bars for daily totals. Right-click icon to reset.";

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
            if (g_hoverGuideSkipBtn && hoverBrush) {
                g_renderTarget->FillRoundedRectangle(
                    D2D1_ROUNDED_RECT{g_guideSkipBtnRect, 6.0f, 6.0f},
                    hoverBrush);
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
        ID2D1SolidColorBrush* nextBrush = nullptr;
        if (SUCCEEDED(g_renderTarget->CreateSolidColorBrush(pillBg,
                                                            &nextBrush)) &&
            nextBrush) {
            g_renderTarget->FillRoundedRectangle(
                D2D1_ROUNDED_RECT{g_guideNextBtnRect, 7.0f, 7.0f}, nextBrush);
            nextBrush->Release();
        }
        DrawTextBox(g_renderTarget, isStepOne ? L"Next" : L"Got it",
                    g_fmtCenterSmall, g_guideNextBtnRect, pillFg);
    } else {
        g_guideNextBtnRect = D2D1_RECT_F{};
        g_guideSkipBtnRect = D2D1_RECT_F{};
    }

    HRESULT hrEnd = g_renderTarget->EndDraw();
    if (hrEnd == D2DERR_RECREATE_TARGET) {
        ReleaseD2DTargetAndBitmaps();
    }

    SafeRelease(cardBrush);
    SafeRelease(borderBrush);
    SafeRelease(trackBrush);
    SafeRelease(hoverBrush);
    SafeRelease(accentBrush);
}

void PositionAndShowFlyout() {
    if (!g_flyoutHwnd) {
        return;
    }

    if (!g_onboardingDone && g_onboardingStep == 0) {
        g_onboardingStep = 1;
    }

    auto sortedApps = GetSortedTodayApps();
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
    nii.guidItem = kTimeTrackTrayGuid;
    bool gotRect =
        g_trayIconAdded &&
        SUCCEEDED(Shell_NotifyIconGetRect(&nii, &iconRect));
    if (!gotRect && g_trayIconAdded) {
        ZeroMemory(&nii, sizeof(nii));
        nii.cbSize = sizeof(nii);
        nii.hWnd = g_trayHwnd;
        nii.uID = 1;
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
    if (g_isDraggingApps) {
        ReleaseCapture();
        g_isDraggingApps = false;
    }
    if (g_flyoutHwnd && g_flyoutVisible) {
        ShowWindow(g_flyoutHwnd, SW_HIDE);
        g_flyoutVisible = false;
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

// ---------------------------------------------------------------------------
// Tray Icon Drawing & Lifecycle
// ---------------------------------------------------------------------------
HICON CreateLogoTrayIcon() {
    IWICBitmapSource* logoSrc = EnsureEmbeddedLogoWic();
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

void PromoteTrayIconIfUnset() {
    if (g_trayPromoteChecked) {
        return;
    }

    WCHAR targetGuid[64] = {};
    if (StringFromGUID2(kTimeTrackTrayGuid, targetGuid,
                        ARRAYSIZE(targetGuid)) <= 0) {
        g_trayPromoteChecked = true;
        return;
    }

    HKEY hRoot = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Control Panel\\NotifyIconSettings", 0,
                      KEY_ENUMERATE_SUB_KEYS, &hRoot) != ERROR_SUCCESS) {
        return;
    }

    bool found = false;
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
        if (RegOpenKeyExW(hRoot, subName, 0, KEY_READ, &hSub) !=
            ERROR_SUCCESS) {
            continue;
        }

        WCHAR guidVal[64] = {};
        DWORD guidBytes = sizeof(guidVal);
        DWORD type = 0;
        if (RegQueryValueExW(hSub, L"IconGuid", nullptr, &type,
                             reinterpret_cast<LPBYTE>(guidVal),
                             &guidBytes) == ERROR_SUCCESS &&
            type == REG_SZ && _wcsicmp(guidVal, targetGuid) == 0) {
            found = true;
            DWORD promoted = 0;
            DWORD promBytes = sizeof(promoted);
            DWORD promType = 0;
            LSTATUS qProm = RegQueryValueExW(
                hSub, L"IsPromoted", nullptr, &promType,
                reinterpret_cast<LPBYTE>(&promoted), &promBytes);
            RegCloseKey(hSub);

            if (qProm == ERROR_FILE_NOT_FOUND) {
                HKEY hWrite = nullptr;
                if (RegOpenKeyExW(hRoot, subName, 0, KEY_SET_VALUE, &hWrite) ==
                    ERROR_SUCCESS) {
                    DWORD one = 1;
                    RegSetValueExW(hWrite, L"IsPromoted", 0, REG_DWORD,
                                   reinterpret_cast<const BYTE*>(&one),
                                   sizeof(one));
                    RegCloseKey(hWrite);
                }
            }
            g_trayPromoteChecked = true;
            break;
        }
        RegCloseKey(hSub);
    }

    RegCloseKey(hRoot);
    if (!found && ++g_trayPromoteAttempts >= 15) {
        g_trayPromoteChecked = true;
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

void SyncTrayIconVisibility() {
    if (!g_trayHwnd) {
        return;
    }

    if (g_settings.showTrayIcon && !g_trayIconAdded) {
        EnsureTrayIconInitialized();
        ZeroMemory(&g_nid, sizeof(g_nid));
        g_nid.cbSize = sizeof(NOTIFYICONDATAW);
        g_nid.hWnd = g_trayHwnd;
        g_nid.uID = 1;
        g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_GUID;
        g_nid.uCallbackMessage = WM_TRAYICON;
        g_nid.hIcon = g_trayIcon;
        g_nid.guidItem = kTimeTrackTrayGuid;
        StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip),
                       L"TimeTrack: Starting...");

        if (Shell_NotifyIconW(NIM_ADD, &g_nid)) {
            g_trayIconAdded = true;
            g_trayPromoteChecked = false;
            g_trayPromoteAttempts = 0;
            g_lastTrayTip.clear();
            PromoteTrayIconIfUnset();
            UpdateTrayTooltip();
        }
    } else if (!g_settings.showTrayIcon && g_trayIconAdded) {
        RemoveTrayIcon();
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
    PCWSTR rawTheme = Wh_GetStringSetting(L"themeMode");
    if (rawTheme) {
        if (_wcsicmp(rawTheme, L"dark") == 0) {
            themeMode = ThemeMode::Dark;
        } else if (_wcsicmp(rawTheme, L"light") == 0) {
            themeMode = ThemeMode::Light;
        }
        Wh_FreeStringSetting(rawTheme);
    }

    g_settings.idleThresholdSeconds = idleThreshold;
    g_settings.saveIntervalSeconds = saveInterval;
    g_settings.dailyGoalMinutes = goalMinutes;
    g_settings.themeMode = themeMode;
    g_settings.showTrayIcon = Wh_GetIntSetting(L"showTrayIcon") != 0;
}

// ---------------------------------------------------------------------------
// Flyout & Tray Window Procedures
// ---------------------------------------------------------------------------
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
                bool hand = g_hoverFolderBtn || g_hoveredBarIndex >= 0 ||
                            g_hoverGuideNextBtn || g_hoverGuideSkipBtn;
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
                auto sortedApps = GetSortedTodayApps();
                if (sortedApps.size() > kMaxVisibleAppRows) {
                    SetCapture(hWnd);
                    g_isDraggingApps = true;
                    g_didDragScroll = false;
                    g_dragStartY = my;
                    g_dragStartOffset = g_appScrollOffset;
                    SetCursor(LoadCursorW(nullptr, IDC_SIZENS));
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (g_isDraggingApps) {
                g_isDraggingApps = false;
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
                auto sortedApps = GetSortedTodayApps();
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

            bool oldFolder = g_hoverFolderBtn;
            bool oldGuideNext = g_hoverGuideNextBtn;
            bool oldGuideSkip = g_hoverGuideSkipBtn;
            int oldBar = g_hoveredBarIndex;
            int oldRow = g_hoveredAppRow;

            g_hoverFolderBtn =
                g_storageReady && PointInRect(mx, my, g_folderBtnRect);
            g_hoverGuideNextBtn =
                (g_onboardingStep == 1 || g_onboardingStep == 2) &&
                PointInRect(mx, my, g_guideNextBtnRect);
            g_hoverGuideSkipBtn = (g_onboardingStep == 1) &&
                                  PointInRect(mx, my, g_guideSkipBtnRect);

            g_hoveredBarIndex = -1;
            for (int i = 0; i < 7; ++i) {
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

            if (oldFolder != g_hoverFolderBtn ||
                oldGuideNext != g_hoverGuideNextBtn ||
                oldGuideSkip != g_hoverGuideSkipBtn ||
                oldBar != g_hoveredBarIndex || oldRow != g_hoveredAppRow) {
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_mouseTracking = false;
            g_hoverFolderBtn = false;
            g_hoverGuideNextBtn = false;
            g_hoverGuideSkipBtn = false;
            g_hoveredBarIndex = -1;
            g_hoveredAppRow = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            auto sortedApps = GetSortedTodayApps();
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

        case WM_LBUTTONUP: {
            bool wasDragged = g_didDragScroll;
            g_didDragScroll = false;
            if (g_isDraggingApps) {
                ReleaseCapture();
                g_isDraggingApps = false;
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
            if (wParam && g_statsDirty) {
                FlushTodayStatsToFile();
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
    RemoveTrayIcon();

    ReleaseD2DTargetAndBitmaps();
    ReleaseTextFormats();

    for (auto& pair : g_appMetaCache) {
        SafeRelease(pair.second.wicIcon);
    }
    g_appMetaCache.clear();

    SafeRelease(g_logoWicBitmap);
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

    LoadModSettings();
    InitializeStoragePaths();
    EnsureGraphicsFactories();
    LoadTodayStatsFromFile();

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
            if (g_trayIconAdded && !g_trayPromoteChecked) {
                PromoteTrayIconIfUnset();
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
