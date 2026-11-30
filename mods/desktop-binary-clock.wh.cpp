// ==WindhawkMod==
// @id              desktop-binary-clock
// @name            Desktop Binary Clock Widget
// @description     Renders a customizable BCD binary clock sitting on the desktop behind icons and open windows, with sun and moon indicators, optional solid background, and scheduled audio cues.
// @version         1.1.2
// @author          onlyGhoul
// @github          https://github.com/OnlyGhoul
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Binary Clock Widget

Displays a sleek **Binary-Coded Decimal (BCD)** clock on your desktop—positioned **underneath open windows** and desktop icons.

It automatically targets the active `explorer.exe` desktop shell process so it starts at Windows sign-in and recovers cleanly when File Explorer (`explorer.exe`) restarts without spawning duplicate overlapping clocks.

## How to Read It
The grid has **6 columns** representing `HH : MM : SS` (Hours, Minutes, Seconds):
* **Column 1 & 2:** Hours (Tens & Ones)
* **Column 3 & 4:** Minutes (Tens & Ones)
* **Column 5 & 6:** Seconds (Tens & Ones)

Each row from **top to bottom** represents the binary values **8, 4, 2, 1**. Add the lit dots in each column to read that digit.

In the bottom-right corner by the seconds, a **sun** indicates **AM** and a **moon** indicates **PM**.

## Audio Cues
You can play an audio cue at specific times of day—useful for hourly chimes, break reminders, or schedule alerts:
* **Enable Audio Cues:** Turns scheduled playback on or off.
* **Cue Times:** Enter one or more times in **24-hour format**, separated by commas. Both `HH:MM` (triggers at `:00` seconds of that minute) and `HH:MM:SS` (triggers on the exact second) are supported.
  * Example: `09:00, 12:30, 17:00` or `08:00:00, 13:15:30, 22:00:00`
* **Audio Cue Source:**
  * **System Chime:** Uses Windows' built-in notification/chime sound (`MessageBeep`) with no extra files required.
  * **Custom WAV File:** Plays an uncompressed PCM `.wav` file asynchronously (`PlaySoundW`) via **Custom WAV File Path** so playback never blocks the clock render or timer loop. If the file path is empty or cannot be played, it falls back to the system chime.
* **Duplicate Prevention:** Each scheduled time fires once per matching second per calendar day.

## Customization
Open the **Settings** tab to adjust:
* **Screen Position & Offsets:** Snap to corners, edges, or center, then fine-tune with X/Y pixel offsets
* **Monitor Index:** Pick primary (`0`) or secondary monitors (`1`, `2`, ...)
* **Background Style:** Choose **None** or **Solid**, along with background color, opacity, corner radius, padding, and border
* **Appearance:** Dot size, spacing, shape (Circle or Rounded Square), active/inactive colors, and opacity
* **Time & Icons:** 12-hour vs. 24-hour mode and Sun/Moon toggle
* **Audio Cues:** Enable cues, set `HH:MM` or `HH:MM:SS` trigger times, and choose System Chime or a `.wav` file
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: top-left
  $name: Screen Position
  $description: Where to place the clock on the selected monitor.
  $options:
    - top-left: Top Left
    - top-center: Top Center
    - top-right: Top Right
    - center-left: Center Left
    - center: Center
    - center-right: Center Right
    - bottom-left: Bottom Left
    - bottom-center: Bottom Center
    - bottom-right: Bottom Right
- offsetX: 80
  $name: X Offset (pixels)
  $description: Horizontal nudge from the chosen screen position (positive = right, negative = left).
- offsetY: 80
  $name: Y Offset (pixels)
  $description: Vertical nudge from the chosen screen position (positive = down, negative = up).
- monitorIndex: 0
  $name: Monitor Index
  $description: 0 for primary monitor, 1 for second monitor, etc. Falls back to primary if out of range.
- bgStyle: none
  $name: Background Style
  $description: Backdrop behind the binary clock and sun/moon indicator.
  $options:
    - none: None (Floating Dots Only)
    - solid: Solid Color
- bgColor: "182232"
  $name: Background Color (Hex RGB)
  $description: 6-digit hex color used for the solid backdrop.
- bgAlpha: 180
  $name: Background Opacity (0-255)
  $description: Opacity of the solid background panel.
- bgCornerRadius: 18
  $name: Background Corner Radius (pixels)
- bgPadding: 14
  $name: Background Padding (pixels)
  $description: Inner padding around the clock dots and sun/moon icon.
- bgBorderWidth: 1
  $name: Background Border Width (pixels)
  $description: Set to 0 to disable the background outline.
- bgBorderColor: "FFFFFF"
  $name: Background Border Color (Hex RGB)
- bgBorderAlpha: 90
  $name: Background Border Opacity (0-255)
- dotSize: 18
  $name: Dot Size (pixels)
  $description: Diameter/width of each binary bit indicator.
- dotSpacing: 10
  $name: Dot Spacing (pixels)
  $description: Gap between dots.
- groupSpacing: 18
  $name: Group Spacing (pixels)
  $description: Extra horizontal gap between Hours, Minutes, and Seconds pairs.
- shape: circle
  $name: Dot Shape
  $options:
    - circle: Circle
    - square: Rounded Square
- activeColor: "00E5FF"
  $name: Active Bit ("1") Color (Hex RGB)
  $description: 6-digit hex color for lit bits (e.g., 00E5FF for cyan, FFFFFF for white).
- activeAlpha: 245
  $name: Active Bit Opacity (0-255)
- inactiveColor: "FFFFFF"
  $name: Inactive Bit ("0") Color (Hex RGB)
  $description: 6-digit hex color for unlit bits.
- inactiveAlpha: 70
  $name: Inactive Bit Opacity (0-255)
- use12Hour: true
  $name: Use 12-Hour Format
- showSunMoon: true
  $name: Show Sun (AM) / Moon (PM) Icon by Seconds
- enableAudioCues: false
  $name: Enable Audio Cues
  $description: Play an audio cue at configured times.
- cueTimes: "09:00, 12:00, 17:00"
  $name: Cue Times (24h HH:MM or HH:MM:SS)
  $description: Comma-separated times in 24-hour format (e.g., "09:00, 13:30" or "08:00:00, 18:15:30").
- audioSource: chime
  $name: Audio Cue Source
  $description: Use a built-in system chime or play a custom WAV file.
  $options:
    - chime: System Chime
    - wav: Custom WAV File
- wavFilePath: ""
  $name: Custom WAV File Path
  $description: Full path to a .wav audio file (used when Audio Cue Source is set to Custom WAV File).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmsystem.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <sstream>
#include <string>
#include <vector>

enum class BackgroundMode {
    None,
    Solid
};

enum class AudioCueSource {
    Chime,
    WavFile
};

struct ScheduledCueTime {
    int hour = 0;
    int minute = 0;
    int second = 0;
};

struct ClockSettings {
    std::wstring position = L"top-left";
    int offsetX = 80;
    int offsetY = 80;
    int monitorIndex = 0;
    BackgroundMode bgStyle = BackgroundMode::None;
    COLORREF bgColor = RGB(24, 34, 50);
    BYTE bgAlpha = 180;
    int bgCornerRadius = 18;
    int bgPadding = 14;
    int bgBorderWidth = 1;
    COLORREF bgBorderColor = RGB(255, 255, 255);
    BYTE bgBorderAlpha = 90;
    int dotSize = 18;
    int dotSpacing = 10;
    int groupSpacing = 18;
    bool isSquare = false;
    COLORREF activeColor = RGB(0, 229, 255);
    BYTE activeAlpha = 245;
    COLORREF inactiveColor = RGB(255, 255, 255);
    BYTE inactiveAlpha = 70;
    bool use12Hour = true;
    bool showSunMoon = true;
    bool enableAudioCues = false;
    std::vector<ScheduledCueTime> cueTimes;
    AudioCueSource audioSource = AudioCueSource::Chime;
    std::wstring wavFilePath;
};

static ClockSettings g_settings;
static std::atomic<bool> g_isShellProcess{false};
static HANDLE g_hInitWaitThread = NULL;
static HANDLE g_hThread = NULL;
static HWND g_hClockWnd = NULL;
static std::atomic<bool> g_running{false};
static std::atomic<bool> g_modUnloading{false};
static int g_lastCueDay = -1;
static int g_lastCueSecOfDay = -1;

constexpr UINT WM_APP_UPDATE_SETTINGS = WM_APP + 1;
constexpr UINT_PTR TIMER_ID = 1001;
constexpr wchar_t WND_CLASS_NAME[] = L"WindhawkDesktopBinaryClockWnd";

DWORD GetExplorerShellProcessId() {
    HWND hShell = GetShellWindow();
    if (!hShell) {
        hShell = FindWindowW(L"Progman", nullptr);
    }
    if (!hShell) return 0;

    DWORD shellPid = 0;
    GetWindowThreadProcessId(hShell, &shellPid);
    return shellPid;
}

bool IsCurrentProcessExplorerShell() {
    DWORD shellPid = GetExplorerShellProcessId();
    return shellPid != 0 && shellPid == GetCurrentProcessId();
}

std::wstring TrimWhitespace(const std::wstring& s) {
    size_t start = s.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) return L"";
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool ParseSingleTimeToken(const std::wstring& token, ScheduledCueTime& outTime) {
    std::wstring clean = TrimWhitespace(token);
    if (clean.empty()) return false;

    std::vector<int> parts;
    std::wstringstream ss(clean);
    std::wstring item;
    while (std::getline(ss, item, L':')) {
        std::wstring p = TrimWhitespace(item);
        if (p.empty()) return false;
        for (wchar_t ch : p) {
            if (!iswdigit(ch)) return false;
        }
        parts.push_back(_wtoi(p.c_str()));
    }

    if (parts.size() != 2 && parts.size() != 3) return false;
    int h = parts[0];
    int m = parts[1];
    int s = (parts.size() == 3) ? parts[2] : 0;

    if (h < 0 || h > 23 || m < 0 || m > 59 || s < 0 || s > 59) return false;

    outTime = ScheduledCueTime{h, m, s};
    return true;
}

std::vector<ScheduledCueTime> ParseCueTimesList(PCWSTR rawStr) {
    std::vector<ScheduledCueTime> result;
    if (!rawStr) return result;

    std::wstringstream ss(rawStr);
    std::wstring token;
    while (std::getline(ss, token, L',')) {
        ScheduledCueTime parsed;
        if (ParseSingleTimeToken(token, parsed)) {
            result.push_back(parsed);
        }
    }
    return result;
}

COLORREF ParseHexColor(PCWSTR hexStr, COLORREF fallback) {
    if (!hexStr) return fallback;
    std::wstring s(hexStr);
    if (!s.empty() && s[0] == L'#') {
        s.erase(0, 1);
    }
    if (s.length() != 6) return fallback;

    wchar_t* endPtr = nullptr;
    unsigned long val = wcstoul(s.c_str(), &endPtr, 16);
    if (*endPtr != L'\0') return fallback;

    BYTE r = (val >> 16) & 0xFF;
    BYTE g = (val >> 8) & 0xFF;
    BYTE b = val & 0xFF;
    return RGB(r, g, b);
}

BYTE ClampByte(int val) {
    if (val < 0) return 0;
    if (val > 255) return 255;
    return static_cast<BYTE>(val);
}

BackgroundMode ParseBackgroundMode(PCWSTR modeStr) {
    if (!modeStr) return BackgroundMode::None;
    if (wcscmp(modeStr, L"solid") == 0) return BackgroundMode::Solid;
    return BackgroundMode::None;
}

AudioCueSource ParseAudioCueSource(PCWSTR srcStr) {
    if (!srcStr) return AudioCueSource::Chime;
    if (wcscmp(srcStr, L"wav") == 0) return AudioCueSource::WavFile;
    return AudioCueSource::Chime;
}

void LoadSettings() {
    PCWSTR posStr = Wh_GetStringSetting(L"position");
    g_settings.position = posStr ? posStr : L"top-left";
    Wh_FreeStringSetting(posStr);

    g_settings.offsetX = Wh_GetIntSetting(L"offsetX");
    g_settings.offsetY = Wh_GetIntSetting(L"offsetY");
    g_settings.monitorIndex = std::max(0, Wh_GetIntSetting(L"monitorIndex"));

    PCWSTR bgStyleStr = Wh_GetStringSetting(L"bgStyle");
    g_settings.bgStyle = ParseBackgroundMode(bgStyleStr);
    Wh_FreeStringSetting(bgStyleStr);

    PCWSTR bgHex = Wh_GetStringSetting(L"bgColor");
    g_settings.bgColor = ParseHexColor(bgHex, RGB(24, 34, 50));
    Wh_FreeStringSetting(bgHex);

    g_settings.bgAlpha = ClampByte(Wh_GetIntSetting(L"bgAlpha"));
    g_settings.bgCornerRadius = std::clamp(Wh_GetIntSetting(L"bgCornerRadius"), 0, 120);
    g_settings.bgPadding = std::clamp(Wh_GetIntSetting(L"bgPadding"), 0, 100);
    g_settings.bgBorderWidth = std::clamp(Wh_GetIntSetting(L"bgBorderWidth"), 0, 8);

    PCWSTR borderHex = Wh_GetStringSetting(L"bgBorderColor");
    g_settings.bgBorderColor = ParseHexColor(borderHex, RGB(255, 255, 255));
    Wh_FreeStringSetting(borderHex);

    g_settings.bgBorderAlpha = ClampByte(Wh_GetIntSetting(L"bgBorderAlpha"));

    g_settings.dotSize = std::max(4, Wh_GetIntSetting(L"dotSize"));
    g_settings.dotSpacing = std::max(1, Wh_GetIntSetting(L"dotSpacing"));
    g_settings.groupSpacing = std::max(2, Wh_GetIntSetting(L"groupSpacing"));

    PCWSTR shapeStr = Wh_GetStringSetting(L"shape");
    g_settings.isSquare = (shapeStr && wcscmp(shapeStr, L"square") == 0);
    Wh_FreeStringSetting(shapeStr);

    PCWSTR activeHex = Wh_GetStringSetting(L"activeColor");
    g_settings.activeColor = ParseHexColor(activeHex, RGB(0, 229, 255));
    Wh_FreeStringSetting(activeHex);

    g_settings.activeAlpha = ClampByte(Wh_GetIntSetting(L"activeAlpha"));

    PCWSTR inactiveHex = Wh_GetStringSetting(L"inactiveColor");
    g_settings.inactiveColor = ParseHexColor(inactiveHex, RGB(255, 255, 255));
    Wh_FreeStringSetting(inactiveHex);

    g_settings.inactiveAlpha = ClampByte(Wh_GetIntSetting(L"inactiveAlpha"));
    g_settings.use12Hour = Wh_GetIntSetting(L"use12Hour") != 0;
    g_settings.showSunMoon = Wh_GetIntSetting(L"showSunMoon") != 0;

    g_settings.enableAudioCues = Wh_GetIntSetting(L"enableAudioCues") != 0;

    PCWSTR cueTimesStr = Wh_GetStringSetting(L"cueTimes");
    g_settings.cueTimes = ParseCueTimesList(cueTimesStr);
    Wh_FreeStringSetting(cueTimesStr);

    PCWSTR audioSrcStr = Wh_GetStringSetting(L"audioSource");
    g_settings.audioSource = ParseAudioCueSource(audioSrcStr);
    Wh_FreeStringSetting(audioSrcStr);

    PCWSTR wavPathStr = Wh_GetStringSetting(L"wavFilePath");
    g_settings.wavFilePath = wavPathStr ? TrimWhitespace(wavPathStr) : L"";
    Wh_FreeStringSetting(wavPathStr);
}

void PlayAudioCue() {
    if (g_settings.audioSource == AudioCueSource::WavFile && !g_settings.wavFilePath.empty()) {
        if (PlaySoundW(g_settings.wavFilePath.c_str(), nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT)) {
            return;
        }
    }
    MessageBeep(MB_OK);
}

void CheckAndTriggerAudioCues(const SYSTEMTIME& st) {
    if (!g_settings.enableAudioCues || g_settings.cueTimes.empty()) return;

    int dayKey = st.wYear * 10000 + st.wMonth * 100 + st.wDay;
    int secOfDay = (st.wHour * 3600) + (st.wMinute * 60) + st.wSecond;

    if (dayKey == g_lastCueDay && secOfDay == g_lastCueSecOfDay) {
        return;
    }

    for (const auto& cue : g_settings.cueTimes) {
        if (cue.hour == st.wHour && cue.minute == st.wMinute && cue.second == st.wSecond) {
            g_lastCueDay = dayKey;
            g_lastCueSecOfDay = secOfDay;
            PlayAudioCue();
            break;
        }
    }
}

int GetSideIndicatorWidth() {
    if (!g_settings.showSunMoon) return 0;
    int iconW = std::max(18, g_settings.dotSize + 8);
    return g_settings.groupSpacing + iconW;
}

int GetOuterMargin() {
    int borderPad = (g_settings.bgStyle != BackgroundMode::None) ? (g_settings.bgBorderWidth + 2) : 0;
    return 8 + borderPad;
}

void GetContentDimensions(int& contentW, int& contentH) {
    int gridW = (6 * g_settings.dotSize) + (3 * g_settings.dotSpacing) + (2 * g_settings.groupSpacing);
    int gridH = (4 * g_settings.dotSize) + (3 * g_settings.dotSpacing);
    contentW = gridW + GetSideIndicatorWidth();
    contentH = gridH;
}

void GetWidgetDimensions(int& width, int& height) {
    int contentW = 0, contentH = 0;
    GetContentDimensions(contentW, contentH);
    int bgPad = (g_settings.bgStyle != BackgroundMode::None) ? g_settings.bgPadding : 0;
    int margin = GetOuterMargin();
    width = contentW + (bgPad * 2) + (margin * 2);
    height = contentH + (bgPad * 2) + (margin * 2);
}

BOOL CALLBACK CollectMonitorsProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM lParam) {
    auto* monitors = reinterpret_cast<std::vector<RECT>*>(lParam);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(MONITORINFO);
    if (GetMonitorInfoW(hMonitor, &mi)) {
        monitors->push_back(mi.rcWork);
    }
    return TRUE;
}

RECT GetTargetMonitorWorkRect() {
    std::vector<RECT> monitors;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorsProc, reinterpret_cast<LPARAM>(&monitors));

    if (!monitors.empty()) {
        size_t idx = static_cast<size_t>(g_settings.monitorIndex);
        if (idx < monitors.size()) {
            return monitors[idx];
        }
        return monitors[0];
    }

    RECT fallback = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    return fallback;
}

POINT GetWidgetScreenPosition(int width, int height) {
    RECT rcWork = GetTargetMonitorWorkRect();
    int workW = rcWork.right - rcWork.left;
    int workH = rcWork.bottom - rcWork.top;

    int x = rcWork.left;
    int y = rcWork.top;

    const std::wstring& pos = g_settings.position;

    if (pos.find(L"center") != std::wstring::npos && pos.find(L"-") == std::wstring::npos) {
        x = rcWork.left + (workW - width) / 2;
        y = rcWork.top + (workH - height) / 2;
    } else {
        if (pos.find(L"right") != std::wstring::npos) {
            x = rcWork.right - width;
        } else if (pos.find(L"center") != std::wstring::npos) {
            x = rcWork.left + (workW - width) / 2;
        } else {
            x = rcWork.left;
        }

        if (pos.find(L"bottom") != std::wstring::npos) {
            y = rcWork.bottom - height;
        } else if (pos.rfind(L"center-", 0) == 0) {
            y = rcWork.top + (workH - height) / 2;
        } else {
            y = rcWork.top;
        }
    }

    x += g_settings.offsetX;
    y += g_settings.offsetY;
    return POINT{x, y};
}

BOOL CALLBACK EnumDesktopInsertAfterProc(HWND topHandle, LPARAM lParam) {
    HWND hShellView = FindWindowExW(topHandle, nullptr, L"SHELLDLL_DefView", nullptr);
    if (hShellView != nullptr) {
        HWND hNext = GetWindow(topHandle, GW_HWNDNEXT);
        *reinterpret_cast<HWND*>(lParam) = hNext ? hNext : HWND_BOTTOM;
        return FALSE;
    }
    return TRUE;
}

HWND GetDesktopLayerInsertAfter() {
    HWND hProgman = FindWindowW(L"Progman", nullptr);
    if (hProgman) {
        SendMessageTimeoutW(hProgman, 0x052C, 0xD, 0x1, SMTO_NORMAL, 1000, nullptr);
    }

    HWND hInsertAfter = HWND_BOTTOM;
    EnumWindows(EnumDesktopInsertAfterProc, reinterpret_cast<LPARAM>(&hInsertAfter));
    return hInsertAfter;
}

void PlaceBehindWindows(HWND hWnd, int x, int y, int w, int h) {
    HWND hInsertAfter = GetDesktopLayerInsertAfter();
    SetWindowPos(
        hWnd,
        hInsertAfter,
        x,
        y,
        w,
        h,
        SWP_NOACTIVATE | SWP_SHOWWINDOW
    );
}

inline void BlendPixelPreMultiplied(DWORD* pixels, int bufW, int bufH, int px, int py, COLORREF color, BYTE alpha) {
    if (px < 0 || py < 0 || px >= bufW || py >= bufH || alpha == 0) return;

    BYTE r = GetRValue(color);
    BYTE g = GetGValue(color);
    BYTE b = GetBValue(color);

    BYTE pmR = static_cast<BYTE>((r * alpha) / 255);
    BYTE pmG = static_cast<BYTE>((g * alpha) / 255);
    BYTE pmB = static_cast<BYTE>((b * alpha) / 255);

    DWORD src = (static_cast<DWORD>(alpha) << 24) |
                (static_cast<DWORD>(pmR) << 16) |
                (static_cast<DWORD>(pmG) << 8) |
                static_cast<DWORD>(pmB);

    DWORD dst = pixels[py * bufW + px];
    if (dst == 0) {
        pixels[py * bufW + px] = src;
        return;
    }

    BYTE dstA = static_cast<BYTE>((dst >> 24) & 0xFF);
    BYTE dstR = static_cast<BYTE>((dst >> 16) & 0xFF);
    BYTE dstG = static_cast<BYTE>((dst >> 8) & 0xFF);
    BYTE dstB = static_cast<BYTE>(dst & 0xFF);

    int invSrcA = 255 - alpha;
    BYTE outA = static_cast<BYTE>(alpha + (dstA * invSrcA) / 255);
    BYTE outR = static_cast<BYTE>(std::min(255, pmR + (dstR * invSrcA) / 255));
    BYTE outG = static_cast<BYTE>(std::min(255, pmG + (dstG * invSrcA) / 255));
    BYTE outB = static_cast<BYTE>(std::min(255, pmB + (dstB * invSrcA) / 255));

    pixels[py * bufW + px] = (static_cast<DWORD>(outA) << 24) |
                             (static_cast<DWORD>(outR) << 16) |
                             (static_cast<DWORD>(outG) << 8) |
                             static_cast<DWORD>(outB);
}

float RoundedBoxSDF(float px, float py, float left, float top, float right, float bottom, float radius) {
    float w = std::max(0.0f, right - left);
    float h = std::max(0.0f, bottom - top);
    float cx = left + w * 0.5f;
    float cy = top + h * 0.5f;
    float maxR = std::min(w, h) * 0.5f;
    float r = std::clamp(radius, 0.0f, maxR);

    float dx = std::fabs(px - cx) - (w * 0.5f - r);
    float dy = std::fabs(py - cy) - (h * 0.5f - r);
    float outsideX = std::max(dx, 0.0f);
    float outsideY = std::max(dy, 0.0f);
    float insideDist = std::min(std::max(dx, dy), 0.0f);
    return std::sqrt(outsideX * outsideX + outsideY * outsideY) + insideDist - r;
}

void DrawBackgroundPanel(DWORD* pixels, int bufW, int bufH, int left, int top, int right, int bottom) {
    if (g_settings.bgStyle != BackgroundMode::Solid) return;

    const int subSamples = 4;
    const float invSub = 1.0f / (subSamples * subSamples);
    float radius = static_cast<float>(g_settings.bgCornerRadius);
    float borderW = static_cast<float>(g_settings.bgBorderWidth);

    int x0 = std::max(0, left - 2);
    int y0 = std::max(0, top - 2);
    int x1 = std::min(bufW - 1, right + 2);
    int y1 = std::min(bufH - 1, bottom + 2);

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            int fillHits = 0;
            int borderHits = 0;

            for (int sy = 0; sy < subSamples; ++sy) {
                for (int sx = 0; sx < subSamples; ++sx) {
                    float sampleX = px + (sx + 0.5f) / subSamples;
                    float sampleY = py + (sy + 0.5f) / subSamples;

                    float sdf = RoundedBoxSDF(
                        sampleX, sampleY,
                        static_cast<float>(left), static_cast<float>(top),
                        static_cast<float>(right), static_cast<float>(bottom),
                        radius
                    );

                    if (sdf <= 0.0f) {
                        fillHits++;
                    }

                    if (borderW > 0.0f && g_settings.bgBorderAlpha > 0) {
                        float edgeDist = std::fabs(sdf);
                        if (edgeDist <= borderW * 0.5f) {
                            borderHits++;
                        }
                    }
                }
            }

            if (fillHits > 0) {
                BYTE a = static_cast<BYTE>(g_settings.bgAlpha * (fillHits * invSub));
                BlendPixelPreMultiplied(pixels, bufW, bufH, px, py, g_settings.bgColor, a);
            }

            if (borderHits > 0) {
                BYTE bAlpha = static_cast<BYTE>(g_settings.bgBorderAlpha * (borderHits * invSub));
                BlendPixelPreMultiplied(pixels, bufW, bufH, px, py, g_settings.bgBorderColor, bAlpha);
            }
        }
    }
}

void DrawBitPreMultiplied(DWORD* pixels, int bufW, int bufH, int x, int y, int size, COLORREF color, BYTE alpha, bool isSquare) {
    if (alpha == 0) return;

    const int subSamples = 4;
    const float invSub = 1.0f / (subSamples * subSamples);
    float radius = size * 0.5f;
    float cx = x + radius;
    float cy = y + radius;
    float cornerR = size * 0.25f;

    int x0 = std::max(0, x - 1);
    int y0 = std::max(0, y - 1);
    int x1 = std::min(bufW - 1, x + size + 1);
    int y1 = std::min(bufH - 1, y + size + 1);

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            int hits = 0;
            for (int sy = 0; sy < subSamples; ++sy) {
                for (int sx = 0; sx < subSamples; ++sx) {
                    float sampleX = px + (sx + 0.5f) / subSamples;
                    float sampleY = py + (sy + 0.5f) / subSamples;

                    if (!isSquare) {
                        float dx = sampleX - cx;
                        float dy = sampleY - cy;
                        if (dx * dx + dy * dy <= radius * radius) {
                            hits++;
                        }
                    } else {
                        float dx = std::fabs(sampleX - cx) - (radius - cornerR);
                        float dy = std::fabs(sampleY - cy) - (radius - cornerR);
                        float outsideX = std::max(dx, 0.0f);
                        float outsideY = std::max(dy, 0.0f);
                        float insideDist = std::min(std::max(dx, dy), 0.0f);
                        float dist = std::sqrt(outsideX * outsideX + outsideY * outsideY) + insideDist - cornerR;
                        if (dist <= 0.0f) {
                            hits++;
                        }
                    }
                }
            }

            if (hits > 0) {
                float coverage = hits * invSub;
                BYTE finalA = static_cast<BYTE>(alpha * coverage);
                BlendPixelPreMultiplied(pixels, bufW, bufH, px, py, color, finalA);
            }
        }
    }
}

void DrawSunIcon(DWORD* pixels, int bufW, int bufH, int cx, int cy, float radius, COLORREF color, BYTE alpha) {
    if (alpha == 0 || radius <= 1.0f) return;

    const int subSamples = 4;
    const float invSub = 1.0f / (subSamples * subSamples);
    int pad = static_cast<int>(std::ceil(radius * 1.55f)) + 2;

    int x0 = std::max(0, cx - pad);
    int y0 = std::max(0, cy - pad);
    int x1 = std::min(bufW - 1, cx + pad);
    int y1 = std::min(bufH - 1, cy + pad);

    float coreR = radius * 0.48f;
    float rayInner = radius * 0.68f;
    float rayOuter = radius * 1.05f;
    float rayHalfThick = std::max(0.75f, radius * 0.12f);
    const int numRays = 8;
    constexpr float pi = 3.14159265f;

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            int hits = 0;
            for (int sy = 0; sy < subSamples; ++sy) {
                for (int sx = 0; sx < subSamples; ++sx) {
                    float dx = (px + (sx + 0.5f) / subSamples) - cx;
                    float dy = (py + (sy + 0.5f) / subSamples) - cy;
                    float dist = std::sqrt(dx * dx + dy * dy);

                    bool inside = (dist <= coreR);
                    if (!inside && dist >= rayInner && dist <= rayOuter) {
                        float angle = std::atan2(dy, dx);
                        for (int r = 0; r < numRays; ++r) {
                            float rayAngle = (2.0f * pi * r) / numRays;
                            float diff = angle - rayAngle;
                            while (diff > pi) diff -= 2.0f * pi;
                            while (diff < -pi) diff += 2.0f * pi;
                            float perpDist = std::fabs(std::sin(diff)) * dist;
                            if (perpDist <= rayHalfThick) {
                                inside = true;
                                break;
                            }
                        }
                    }

                    if (inside) {
                        hits++;
                    }
                }
            }

            if (hits > 0) {
                BYTE finalA = static_cast<BYTE>(alpha * (hits * invSub));
                BlendPixelPreMultiplied(pixels, bufW, bufH, px, py, color, finalA);
            }
        }
    }
}

void DrawMoonIcon(DWORD* pixels, int bufW, int bufH, int cx, int cy, float radius, COLORREF color, BYTE alpha) {
    if (alpha == 0 || radius <= 1.0f) return;

    const int subSamples = 4;
    const float invSub = 1.0f / (subSamples * subSamples);
    int pad = static_cast<int>(std::ceil(radius * 1.3f)) + 2;

    int x0 = std::max(0, cx - pad);
    int y0 = std::max(0, cy - pad);
    int x1 = std::min(bufW - 1, cx + pad);
    int y1 = std::min(bufH - 1, cy + pad);

    float cutCx = radius * 0.45f;
    float cutCy = -radius * 0.20f;
    float cutR = radius * 0.85f;

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            int hits = 0;
            for (int sy = 0; sy < subSamples; ++sy) {
                for (int sx = 0; sx < subSamples; ++sx) {
                    float dx = (px + (sx + 0.5f) / subSamples) - cx;
                    float dy = (py + (sy + 0.5f) / subSamples) - cy;

                    bool inMain = (dx * dx + dy * dy) <= (radius * radius);
                    float cdx = dx - cutCx;
                    float cdy = dy - cutCy;
                    bool inCut = (cdx * cdx + cdy * cdy) <= (cutR * cutR);

                    if (inMain && !inCut) {
                        hits++;
                    }
                }
            }

            if (hits > 0) {
                BYTE finalA = static_cast<BYTE>(alpha * (hits * invSub));
                BlendPixelPreMultiplied(pixels, bufW, bufH, px, py, color, finalA);
            }
        }
    }
}

void RenderClock(HWND hWnd) {
    int width = 0, height = 0;
    GetWidgetDimensions(width, height);
    POINT ptDst = GetWidgetScreenPosition(width, height);

    int contentW = 0, contentH = 0;
    GetContentDimensions(contentW, contentH);
    int bgPad = (g_settings.bgStyle != BackgroundMode::None) ? g_settings.bgPadding : 0;
    int margin = GetOuterMargin();

    int originX = margin + bgPad;
    int originY = margin + bgPad;

    SYSTEMTIME st;
    GetLocalTime(&st);
    CheckAndTriggerAudioCues(st);

    bool isPM = st.wHour >= 12;
    int hour = st.wHour;
    if (g_settings.use12Hour) {
        hour = hour % 12;
        if (hour == 0) hour = 12;
    }

    int digits[6] = {
        hour / 10,
        hour % 10,
        st.wMinute / 10,
        st.wMinute % 10,
        st.wSecond / 10,
        st.wSecond % 10
    };

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits = nullptr;
    HBITMAP hBmp = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, &pBits, nullptr, 0);
    if (hBmp && pBits) {
        HGDIOBJ hOldBmp = SelectObject(hdcMem, hBmp);
        DWORD* pixels = static_cast<DWORD*>(pBits);
        ZeroMemory(pixels, width * height * sizeof(DWORD));

        if (g_settings.bgStyle == BackgroundMode::Solid) {
            int bgLeft = margin;
            int bgTop = margin;
            int bgRight = originX + contentW + bgPad;
            int bgBottom = originY + contentH + bgPad;
            DrawBackgroundPanel(pixels, width, height, bgLeft, bgTop, bgRight, bgBottom);
        }

        int curX = originX;
        int gridBottomY = originY;
        for (int col = 0; col < 6; ++col) {
            int digitVal = digits[col];
            for (int row = 0; row < 4; ++row) {
                int bitMask = 1 << (3 - row);
                bool isSet = (digitVal & bitMask) != 0;

                int curY = originY + row * (g_settings.dotSize + g_settings.dotSpacing);
                gridBottomY = std::max(gridBottomY, curY + g_settings.dotSize);

                DrawBitPreMultiplied(
                    pixels, width, height,
                    curX, curY,
                    g_settings.dotSize,
                    isSet ? g_settings.activeColor : g_settings.inactiveColor,
                    isSet ? g_settings.activeAlpha : g_settings.inactiveAlpha,
                    g_settings.isSquare
                );
            }

            curX += g_settings.dotSize;
            if (col == 1 || col == 3) {
                curX += g_settings.groupSpacing;
            } else if (col < 5) {
                curX += g_settings.dotSpacing;
            }
        }

        if (g_settings.showSunMoon) {
            int sideX = curX + (g_settings.groupSpacing - g_settings.dotSpacing);
            int sideW = std::max(1, (originX + contentW) - sideX);
            int sideCenterX = sideX + sideW / 2;
            float iconRadius = std::clamp(g_settings.dotSize * 0.5f, 7.0f, 16.0f);
            int iconCenterY = gridBottomY - static_cast<int>(iconRadius) - 2;

            if (isPM) {
                DrawMoonIcon(pixels, width, height, sideCenterX, iconCenterY, iconRadius, g_settings.activeColor, g_settings.activeAlpha);
            } else {
                DrawSunIcon(pixels, width, height, sideCenterX, iconCenterY, iconRadius, g_settings.activeColor, g_settings.activeAlpha);
            }
        }

        POINT ptSrc = {0, 0};
        SIZE wndSize = {width, height};
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

        UpdateLayeredWindow(hWnd, hdcScreen, &ptDst, &wndSize, hdcMem, &ptSrc, 0, &bf, ULW_ALPHA);

        SelectObject(hdcMem, hOldBmp);
        DeleteObject(hBmp);
    }

    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

LRESULT CALLBACK ClockWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            SetTimer(hWnd, TIMER_ID, 250, nullptr);
            RenderClock(hWnd);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_ID) {
                if (!g_running.load()) {
                    KillTimer(hWnd, TIMER_ID);
                    DestroyWindow(hWnd);
                    return 0;
                }
                RenderClock(hWnd);
            }
            return 0;

        case WM_APP_UPDATE_SETTINGS: {
            int w = 0, h = 0;
            GetWidgetDimensions(w, h);
            POINT pt = GetWidgetScreenPosition(w, h);
            PlaceBehindWindows(hWnd, pt.x, pt.y, w, h);
            RenderClock(hWnd);
            return 0;
        }

        case WM_CLOSE:
            KillTimer(hWnd, TIMER_ID);
            DestroyWindow(hWnd);
            return 0;

        case WM_DESTROY:
            KillTimer(hWnd, TIMER_ID);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI ClockThreadProc(LPVOID) {
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = ClockWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = WND_CLASS_NAME;
    RegisterClassExW(&wc);

    int width = 0, height = 0;
    GetWidgetDimensions(width, height);
    POINT pt = GetWidgetScreenPosition(width, height);

    DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    HWND hWnd = CreateWindowExW(
        exStyle,
        WND_CLASS_NAME,
        L"Desktop Binary Clock",
        WS_POPUP | WS_VISIBLE,
        pt.x,
        pt.y,
        width,
        height,
        nullptr,
        nullptr,
        hInst,
        nullptr
    );

    if (hWnd) {
        g_hClockWnd = hWnd;
        RenderClock(hWnd);
        PlaceBehindWindows(hWnd, pt.x, pt.y, width, height);
        RenderClock(hWnd);

        MSG msg;
        while (g_running.load() && GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (IsWindow(hWnd)) {
            DestroyWindow(hWnd);
        }
        g_hClockWnd = NULL;
    }

    UnregisterClassW(WND_CLASS_NAME, hInst);
    return 0;
}

void StartClockRenderThreadIfShell() {
    if (g_modUnloading.load() || g_hThread != NULL) return;
    if (!IsCurrentProcessExplorerShell()) return;

    g_isShellProcess = true;
    LoadSettings();
    g_running = true;
    g_hThread = CreateThread(nullptr, 0, ClockThreadProc, nullptr, 0, nullptr);
    if (!g_hThread) {
        g_running = false;
        g_isShellProcess = false;
    }
}

DWORD WINAPI ShellReadyWaitThreadProc(LPVOID) {
    while (!g_modUnloading.load()) {
        DWORD shellPid = GetExplorerShellProcessId();
        if (shellPid != 0) {
            if (shellPid == GetCurrentProcessId()) {
                StartClockRenderThreadIfShell();
            }
            break;
        }
        Sleep(150);
    }
    return 0;
}

BOOL Wh_ModInit() {
    g_modUnloading = false;
    g_isShellProcess = false;

    if (IsCurrentProcessExplorerShell()) {
        StartClockRenderThreadIfShell();
        return TRUE;
    }

    if (GetExplorerShellProcessId() == 0) {
        // Shell window may still be initializing during sign-in or explorer restart
        g_hInitWaitThread = CreateThread(nullptr, 0, ShellReadyWaitThreadProc, nullptr, 0, nullptr);
    }

    return TRUE;
}

void Wh_ModUninit() {
    g_modUnloading = true;
    g_running = false;

    HANDLE hWaitThread = g_hInitWaitThread;
    if (hWaitThread) {
        while (true) {
            DWORD waitRes = WaitForSingleObject(hWaitThread, 100);
            if (waitRes == WAIT_OBJECT_0) {
                DWORD exitCode = 0;
                if (!GetExitCodeThread(hWaitThread, &exitCode) || exitCode != STILL_ACTIVE) {
                    break;
                }
            }
        }
        CloseHandle(hWaitThread);
        g_hInitWaitThread = NULL;
    }

    HWND hWnd = g_hClockWnd;
    if (hWnd && IsWindow(hWnd)) {
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
    }

    HANDLE hThread = g_hThread;
    if (hThread) {
        while (true) {
            DWORD waitRes = WaitForSingleObject(hThread, 100);
            if (waitRes == WAIT_OBJECT_0) {
                DWORD exitCode = 0;
                if (!GetExitCodeThread(hThread, &exitCode) || exitCode != STILL_ACTIVE) {
                    break;
                }
            }
            if (hWnd && IsWindow(hWnd)) {
                PostMessageW(hWnd, WM_CLOSE, 0, 0);
            }
        }
        CloseHandle(hThread);
        g_hThread = NULL;
    }

    g_isShellProcess = false;
}

void Wh_ModSettingsChanged() {
    if (!g_isShellProcess.load()) return;
    LoadSettings();
    if (g_hClockWnd) {
        PostMessageW(g_hClockWnd, WM_APP_UPDATE_SETTINGS, 0, 0);
    }
}
