// ==WindhawkMod==
// @id              morsebinary-code-wallpaper-clock
// @name            Morse and binary Code Wallpaper Clock
// @description     Morse code or BCD binary clock widget on the desktop, with hover reveal, sun/moon indicators, audio sidetone and scheduled audio cues.
// @version         1.3.0
// @author          OnlyGhoul
// @github          https://github.com/OnlyGhoul
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Morse Code Wallpaper Clock

A desktop widget placed at the desktop layer, behind open windows.

## Clock Modes
- **Morse (`morse`):** Transmits `HH:MM` in Morse code with a blinking indicator
  and optional sine-wave tone.
- **Binary (`binary`):** 6-column BCD clock (`HH:MM:SS`) with anti-aliased
  round or rounded-square bits, optional translucent background panel, and
  sun (AM) / moon (PM) indicator.

## Shared features
- Always visible, hidden until hovered, or a small location notifier.
- 12h / 24h format, preset or custom position, multi-monitor.
- Scheduled audio cues (`HH:MM` or `HH:MM:SS`, 24-hour, comma separated),
  using the system sound or a WAV file.

The widget is click-through. In binary mode its size follows the dot size and
spacing settings; Widget Width and Height apply to Morse mode only.

The binary renderer is adapted from "Desktop Binary Clock Widget" by onlyGhoul
(https://github.com/OnlyGhoul).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- clockMode: "morse"
  $name: Clock Mode (morse or binary)
- alwaysVisible: false
  $name: Always Display Clock
- idleMode: "hidden"
  $name: Idle Mode (hidden or notifier)
- notifierOpacity: 70
  $name: Notifier Opacity (10 - 255)
- idleOpacity: 0
  $name: Idle Opacity (0 - 255)
- hoverOpacity: 220
  $name: Hover Opacity (10 - 255)
- clockArea: "custom"
  $name: Clock Area
  $description: "custom, top-left, top-right, bottom-left, bottom-right, or center."
- monitorIndex: 0
  $name: Monitor Index
- posX: 100
  $name: X Position (custom area)
- posY: 100
  $name: Y Position (custom area)
- use24Hour: true
  $name: Use 24-Hour Format

- width: 320
  $name: "Morse: Widget Width"
- height: 110
  $name: "Morse: Widget Height"
- enableAudio: false
  $name: "Morse: Enable Audio"
- audioOnlyWhenHovered: true
  $name: "Morse: Audio Only When Hovered"
- toneFrequency: 650
  $name: "Morse: Tone Frequency (Hz)"
- dotDurationMs: 120
  $name: "Morse: Dot Duration (ms)"
- bgColor: "18181B"
  $name: "Morse: Background Color (Hex RGB)"
- activeDotColor: "38BDF8"
  $name: "Morse: Active Signal Color (also notifier dot)"
- textColor: "E4E4E7"
  $name: "Morse: Text Color"

- dotSize: 18
  $name: "Binary: Dot Size"
- dotSpacing: 10
  $name: "Binary: Dot Spacing"
- groupSpacing: 18
  $name: "Binary: Group Spacing"
- shape: "circle"
  $name: "Binary: Bit Shape"
  $options:
  - circle: Circle
  - square: Rounded square
- activeColor: "00E5FF"
  $name: "Binary: Active Color"
- activeAlpha: 245
  $name: "Binary: Active Alpha (0 - 255)"
- inactiveColor: "FFFFFF"
  $name: "Binary: Inactive Color"
- inactiveAlpha: 70
  $name: "Binary: Inactive Alpha (0 - 255)"
- showSunMoon: true
  $name: "Binary: Show Sun/Moon"
- binaryBgStyle: "none"
  $name: "Binary: Background Style"
  $options:
  - none: None
  - solid: Solid panel
- binaryBgColor: "182232"
  $name: "Binary: Background Color"
- bgAlpha: 180
  $name: "Binary: Background Alpha (0 - 255)"
- bgCornerRadius: 18
  $name: "Binary: Corner Radius"
- bgPadding: 14
  $name: "Binary: Background Padding"
- bgBorderWidth: 1
  $name: "Binary: Border Width"
- bgBorderColor: "FFFFFF"
  $name: "Binary: Border Color"
- bgBorderAlpha: 90
  $name: "Binary: Border Alpha (0 - 255)"

- enableAudioCues: false
  $name: Enable Scheduled Audio Cues
- cueTimes: "09:00, 12:00, 17:00"
  $name: Cue Times (24-hour, comma separated)
- audioSource: "chime"
  $name: Cue Sound
  $options:
  - chime: System sound
  - wav: WAV file
- wavFilePath: ""
  $name: WAV File Path
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmsystem.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cwctype>
#include <sstream>
#include <string>
#include <vector>

struct ScheduledCueTime {
    int hour = 0;
    int minute = 0;
    int second = 0;
};

struct ModSettings {
    // Shared
    bool binaryMode = false;
    bool alwaysVisible = false;
    bool notifierIdle = false;
    int notifierOpacity = 70;
    int idleOpacity = 0;
    int hoverOpacity = 220;
    std::wstring clockArea = L"custom";
    int monitorIndex = 0;
    int posX = 100;
    int posY = 100;
    bool use24Hour = true;
    // Morse
    int width = 320;
    int height = 110;
    bool enableAudio = false;
    bool audioOnlyWhenHovered = true;
    int toneFrequency = 650;
    int dotDurationMs = 120;
    COLORREF bgColor = RGB(24, 24, 27);
    COLORREF activeDotColor = RGB(56, 189, 248);
    COLORREF textColor = RGB(228, 228, 231);
    // Binary
    int dotSize = 18;
    int dotSpacing = 10;
    int groupSpacing = 18;
    bool isSquare = false;
    COLORREF activeColor = RGB(0, 229, 255);
    BYTE activeAlpha = 245;
    COLORREF inactiveColor = RGB(255, 255, 255);
    BYTE inactiveAlpha = 70;
    bool showSunMoon = true;
    bool solidBg = false;
    COLORREF binaryBgColor = RGB(24, 34, 50);
    BYTE bgAlpha = 180;
    int bgCornerRadius = 18;
    int bgPadding = 14;
    int bgBorderWidth = 1;
    COLORREF bgBorderColor = RGB(255, 255, 255);
    BYTE bgBorderAlpha = 90;
    // Cues
    bool enableAudioCues = false;
    std::vector<ScheduledCueTime> cueTimes;
    bool useWav = false;
    std::wstring wavFilePath;
};

struct MorseStep {
    bool signalOn;
    int durationUnits;
    int charHighlightIndex;
};

static ModSettings g_settings;  // Only touched by the widget thread
static std::atomic<HWND> g_hWnd{nullptr};
static HANDLE g_hThread = nullptr;
static HANDLE g_hInitWaitThread = nullptr;
static std::atomic<bool> g_unloading{false};

static bool g_isHovered = false;
static bool g_signalOn = false;
static bool g_showNotifier = false;
static int g_currentAlpha = 0;
static bool g_dirty = true;
static unsigned long long g_lastRenderKey = 0;

static std::vector<MorseStep> g_sequence;
static std::wstring g_morseDisplayString;
static int g_lastMinute = -1;
static size_t g_seqIndex = 0;
static ULONGLONG g_stepStartTime = 0;

static int g_lastCueDay = -1;
static int g_lastCueSecOfDay = -1;

static HWAVEOUT g_hWaveOut = nullptr;
static WAVEHDR g_waveHdr = {};
static std::vector<short> g_audioBuffer;
static int g_cachedFreq = 0;

constexpr UINT WM_APP_UPDATE_SETTINGS = WM_APP + 1;
constexpr UINT_PTR TIMER_ID = 1;
constexpr wchar_t WND_CLASS_NAME[] = L"WindhawkMorseWallpaperClockClass";

// ---------------------------------------------------------------- Settings

std::wstring TrimWhitespace(const std::wstring& s) {
    size_t start = s.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) return L"";
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring value = TrimWhitespace(raw);
    Wh_FreeStringSetting(raw);
    return value;
}

std::wstring GetLowerSetting(PCWSTR name) {
    std::wstring s = GetStringSetting(name);
    for (wchar_t& ch : s) ch = static_cast<wchar_t>(std::towlower(ch));
    return s;
}

std::wstring NormalizeAreaName(const std::wstring& s) {
    if (s.empty()) return L"custom";
    if (s == L"topleft" || s == L"top_left") return L"top-left";
    if (s == L"topright" || s == L"top_right") return L"top-right";
    if (s == L"bottomleft" || s == L"bottom_left") return L"bottom-left";
    if (s == L"bottomright" || s == L"bottom_right") return L"bottom-right";
    if (s == L"middle") return L"center";
    return s;
}

COLORREF GetColorSetting(PCWSTR name, COLORREF fallback) {
    std::wstring s = GetStringSetting(name);
    if (!s.empty() && s[0] == L'#') s.erase(0, 1);
    if (s.length() != 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(s.c_str(), &end, 16);
    if (*end != L'\0') return fallback;
    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

int GetClampedSetting(PCWSTR name, int lo, int hi) {
    return std::clamp(static_cast<int>(Wh_GetIntSetting(name)), lo, hi);
}

bool ParseSingleTimeToken(const std::wstring& token, ScheduledCueTime& out) {
    std::wstringstream ss(TrimWhitespace(token));
    std::wstring item;
    std::vector<int> parts;
    while (std::getline(ss, item, L':')) {
        std::wstring p = TrimWhitespace(item);
        if (p.empty() || p.size() > 2) return false;
        for (wchar_t ch : p) {
            if (!std::iswdigit(ch)) return false;
        }
        parts.push_back(_wtoi(p.c_str()));
    }
    if (parts.size() != 2 && parts.size() != 3) return false;
    int h = parts[0], m = parts[1], s = parts.size() == 3 ? parts[2] : 0;
    if (h > 23 || m > 59 || s > 59) return false;
    out = {h, m, s};
    return true;
}

void LoadSettings() {
    std::wstring mode = GetLowerSetting(L"clockMode");
    g_settings.binaryMode = (mode == L"binary" || mode == L"bcd");
    g_settings.alwaysVisible = Wh_GetIntSetting(L"alwaysVisible") != 0;
    std::wstring idle = GetLowerSetting(L"idleMode");
    g_settings.notifierIdle = (idle == L"notifier" || idle == L"badge" ||
                               idle == L"marker" || idle == L"dot");
    g_settings.notifierOpacity = GetClampedSetting(L"notifierOpacity", 10, 255);
    g_settings.idleOpacity = GetClampedSetting(L"idleOpacity", 0, 255);
    g_settings.hoverOpacity = GetClampedSetting(L"hoverOpacity", 10, 255);
    g_settings.clockArea = NormalizeAreaName(GetLowerSetting(L"clockArea"));
    g_settings.monitorIndex = std::max(0, static_cast<int>(Wh_GetIntSetting(L"monitorIndex")));
    g_settings.posX = Wh_GetIntSetting(L"posX");
    g_settings.posY = Wh_GetIntSetting(L"posY");
    g_settings.use24Hour = Wh_GetIntSetting(L"use24Hour") != 0;

    g_settings.width = GetClampedSetting(L"width", 120, 2000);
    g_settings.height = GetClampedSetting(L"height", 60, 1000);
    g_settings.enableAudio = Wh_GetIntSetting(L"enableAudio") != 0;
    g_settings.audioOnlyWhenHovered = Wh_GetIntSetting(L"audioOnlyWhenHovered") != 0;
    g_settings.toneFrequency = GetClampedSetting(L"toneFrequency", 150, 3000);
    g_settings.dotDurationMs = GetClampedSetting(L"dotDurationMs", 40, 500);
    g_settings.bgColor = GetColorSetting(L"bgColor", RGB(24, 24, 27));
    g_settings.activeDotColor = GetColorSetting(L"activeDotColor", RGB(56, 189, 248));
    g_settings.textColor = GetColorSetting(L"textColor", RGB(228, 228, 231));

    g_settings.dotSize = GetClampedSetting(L"dotSize", 4, 200);
    g_settings.dotSpacing = GetClampedSetting(L"dotSpacing", 1, 100);
    g_settings.groupSpacing = GetClampedSetting(L"groupSpacing", 2, 200);
    g_settings.isSquare = GetLowerSetting(L"shape") == L"square";
    g_settings.activeColor = GetColorSetting(L"activeColor", RGB(0, 229, 255));
    g_settings.activeAlpha = static_cast<BYTE>(GetClampedSetting(L"activeAlpha", 0, 255));
    g_settings.inactiveColor = GetColorSetting(L"inactiveColor", RGB(255, 255, 255));
    g_settings.inactiveAlpha = static_cast<BYTE>(GetClampedSetting(L"inactiveAlpha", 0, 255));
    g_settings.showSunMoon = Wh_GetIntSetting(L"showSunMoon") != 0;
    g_settings.solidBg = GetLowerSetting(L"binaryBgStyle") == L"solid";
    g_settings.binaryBgColor = GetColorSetting(L"binaryBgColor", RGB(24, 34, 50));
    g_settings.bgAlpha = static_cast<BYTE>(GetClampedSetting(L"bgAlpha", 0, 255));
    g_settings.bgCornerRadius = GetClampedSetting(L"bgCornerRadius", 0, 120);
    g_settings.bgPadding = GetClampedSetting(L"bgPadding", 0, 100);
    g_settings.bgBorderWidth = GetClampedSetting(L"bgBorderWidth", 0, 8);
    g_settings.bgBorderColor = GetColorSetting(L"bgBorderColor", RGB(255, 255, 255));
    g_settings.bgBorderAlpha = static_cast<BYTE>(GetClampedSetting(L"bgBorderAlpha", 0, 255));

    g_settings.enableAudioCues = Wh_GetIntSetting(L"enableAudioCues") != 0;
    g_settings.cueTimes.clear();
    std::wstringstream cues(GetStringSetting(L"cueTimes"));
    std::wstring token;
    while (std::getline(cues, token, L',')) {
        ScheduledCueTime t;
        if (ParseSingleTimeToken(token, t)) g_settings.cueTimes.push_back(t);
    }
    g_settings.useWav = GetLowerSetting(L"audioSource") == L"wav";
    g_settings.wavFilePath = GetStringSetting(L"wavFilePath");
}

// ---------------------------------------------------------------- Audio

void CleanupAudioEngine() {
    if (!g_hWaveOut) return;
    waveOutReset(g_hWaveOut);
    waveOutUnprepareHeader(g_hWaveOut, &g_waveHdr, sizeof(WAVEHDR));
    waveOutClose(g_hWaveOut);
    g_hWaveOut = nullptr;
}

void InitAudioEngine(int frequency) {
    if (g_hWaveOut && g_cachedFreq == frequency) return;
    CleanupAudioEngine();

    const int sampleRate = 22050;
    WAVEFORMATEX wfx = {};
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = sampleRate;
    wfx.wBitsPerSample = 16;
    wfx.nBlockAlign = 2;
    wfx.nAvgBytesPerSec = sampleRate * 2;

    if (waveOutOpen(&g_hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        g_hWaveOut = nullptr;
        return;
    }

    g_audioBuffer.resize(sampleRate);
    const double twoPi = 6.283185307179586;
    for (int i = 0; i < sampleRate; ++i) {
        double t = static_cast<double>(i) / sampleRate;
        g_audioBuffer[i] = static_cast<short>(6000.0 * sin(twoPi * frequency * t));
    }

    ZeroMemory(&g_waveHdr, sizeof(WAVEHDR));
    g_waveHdr.lpData = reinterpret_cast<LPSTR>(g_audioBuffer.data());
    g_waveHdr.dwBufferLength = static_cast<DWORD>(g_audioBuffer.size() * sizeof(short));
    g_waveHdr.dwFlags = WHDR_BEGINLOOP | WHDR_ENDLOOP;
    g_waveHdr.dwLoops = 0xFFFFFFFF;

    waveOutPrepareHeader(g_hWaveOut, &g_waveHdr, sizeof(WAVEHDR));
    waveOutWrite(g_hWaveOut, &g_waveHdr, sizeof(WAVEHDR));
    waveOutPause(g_hWaveOut);
    g_cachedFreq = frequency;
}

void SetAudioPlaying(bool play) {
    bool allowed = !g_settings.binaryMode && g_settings.enableAudio &&
                   (!g_settings.audioOnlyWhenHovered || g_isHovered);
    if (!allowed) {
        if (g_hWaveOut) waveOutPause(g_hWaveOut);
        return;
    }
    InitAudioEngine(g_settings.toneFrequency);
    if (!g_hWaveOut) return;
    if (play) waveOutRestart(g_hWaveOut);
    else waveOutPause(g_hWaveOut);
}

void CheckAndTriggerAudioCues(const SYSTEMTIME& st) {
    if (!g_settings.enableAudioCues) return;
    int dayKey = st.wYear * 10000 + st.wMonth * 100 + st.wDay;
    int secOfDay = st.wHour * 3600 + st.wMinute * 60 + st.wSecond;
    if (dayKey == g_lastCueDay && secOfDay == g_lastCueSecOfDay) return;

    for (const auto& cue : g_settings.cueTimes) {
        if (cue.hour == st.wHour && cue.minute == st.wMinute && cue.second == st.wSecond) {
            g_lastCueDay = dayKey;
            g_lastCueSecOfDay = secOfDay;
            if (g_settings.useWav && !g_settings.wavFilePath.empty() &&
                PlaySoundW(g_settings.wavFilePath.c_str(), nullptr,
                           SND_FILENAME | SND_ASYNC | SND_NODEFAULT)) {
                return;
            }
            MessageBeep(MB_OK);
            return;
        }
    }
}

// ---------------------------------------------------------------- Morse

const wchar_t* DigitToMorse(int d) {
    static const wchar_t* table[10] = {
        L"-----", L".----", L"..---", L"...--", L"....-",
        L".....", L"-....", L"--...", L"---..", L"----."
    };
    return (d >= 0 && d <= 9) ? table[d] : L"";
}

void RebuildMorseSequence(int hour, int minute) {
    g_sequence.clear();
    g_morseDisplayString.clear();

    if (!g_settings.use24Hour) {
        hour %= 12;
        if (hour == 0) hour = 12;
    }
    int digits[4] = {hour / 10, hour % 10, minute / 10, minute % 10};

    for (int i = 0; i < 4; ++i) {
        if (i == 0 && !g_settings.use24Hour && digits[0] == 0) continue;

        const wchar_t* code = DigitToMorse(digits[i]);
        for (int c = 0; code[c] != L'\0'; ++c) {
            int strIdx = static_cast<int>(g_morseDisplayString.size());
            g_morseDisplayString += code[c];
            g_sequence.push_back({true, code[c] == L'-' ? 3 : 1, strIdx});
            if (code[c + 1] != L'\0') g_sequence.push_back({false, 1, -1});
        }

        if (i == 1) {
            g_morseDisplayString += L"  /  ";
            g_sequence.push_back({false, 5, -1});
        } else if (i < 3) {
            g_morseDisplayString += L" ";
            g_sequence.push_back({false, 3, -1});
        }
    }

    g_sequence.push_back({false, 7, -1});
    g_seqIndex = 0;
    g_stepStartTime = GetTickCount64();
}

HFONT MakeFont(int height, int weight, PCWSTR face) {
    return CreateFontW(height, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}

void DrawBorder(HDC dc, const RECT& rc) {
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(63, 63, 70));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    Rectangle(dc, rc.left, rc.top, rc.right, rc.bottom);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(pen);
}

void DrawDot(HDC dc, int left, int top, int size, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    Ellipse(dc, left, top, left + size, top + size);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void FillSolid(HDC dc, const RECT& rc, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &rc, brush);
    DeleteObject(brush);
}

void PaintNotifier(HDC dc, const RECT& badge) {
    FillSolid(dc, badge, g_settings.bgColor);
    DrawBorder(dc, badge);
    DrawDot(dc, 8, 8, 8, g_settings.activeDotColor);

    SetBkMode(dc, TRANSPARENT);
    HFONT font = MakeFont(11, FW_SEMIBOLD, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetTextColor(dc, RGB(161, 161, 170));
    RECT textRc = {22, 2, badge.right - 4, badge.bottom - 2};
    DrawTextW(dc, g_settings.binaryMode ? L"BINARY" : L"MORSE", -1, &textRc,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, oldFont);
    DeleteObject(font);
}

void PaintMorse(HDC dc, int w, int h) {
    RECT rc = {0, 0, w, h};
    FillSolid(dc, rc, g_settings.bgColor);
    DrawBorder(dc, rc);
    DrawDot(dc, 20, 20, 16, g_signalOn ? g_settings.activeDotColor : RGB(63, 63, 70));

    SetBkMode(dc, TRANSPARENT);
    HFONT smallFont = MakeFont(14, FW_SEMIBOLD, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(dc, smallFont);
    SetTextColor(dc, RGB(161, 161, 170));
    std::wstring header = g_settings.use24Hour ? L"MORSE TIME  \x2022  24H"
                                               : L"MORSE TIME  \x2022  12H";
    if (g_settings.enableAudio) header += L"  \x2022  \x266A";
    RECT headerRect = {48, 18, w - 16, 40};
    DrawTextW(dc, header.c_str(), -1, &headerRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, oldFont);
    DeleteObject(smallFont);

    HFONT morseFont = MakeFont(24, FW_BOLD, L"Consolas");
    oldFont = SelectObject(dc, morseFont);

    int activeIdx = -1;
    if (g_seqIndex < g_sequence.size() && g_sequence[g_seqIndex].signalOn) {
        activeIdx = g_sequence[g_seqIndex].charHighlightIndex;
    }

    SIZE total = {};
    GetTextExtentPoint32W(dc, g_morseDisplayString.c_str(),
                          static_cast<int>(g_morseDisplayString.size()), &total);
    int x = std::max(16, static_cast<int>((w - total.cx) / 2));
    int y = h / 2 + 4;
    for (size_t i = 0; i < g_morseDisplayString.size(); ++i) {
        wchar_t ch = g_morseDisplayString[i];
        SetTextColor(dc, static_cast<int>(i) == activeIdx ? g_settings.activeDotColor
                                                          : g_settings.textColor);
        TextOutW(dc, x, y, &ch, 1);
        SIZE size = {};
        GetTextExtentPoint32W(dc, &ch, 1, &size);
        x += size.cx;
    }
    SelectObject(dc, oldFont);
    DeleteObject(morseFont);
}

// ---------------------------------------------------------------- Binary

int GetOuterMargin() {
    return 8 + (g_settings.solidBg ? g_settings.bgBorderWidth + 2 : 0);
}

void GetContentDimensions(int& w, int& h) {
    w = 6 * g_settings.dotSize + 3 * g_settings.dotSpacing + 2 * g_settings.groupSpacing;
    h = 4 * g_settings.dotSize + 3 * g_settings.dotSpacing;
    if (g_settings.showSunMoon) {
        w += g_settings.groupSpacing + std::max(18, g_settings.dotSize + 8);
    }
}

void GetWidgetDimensions(int& w, int& h) {
    if (!g_settings.binaryMode) {
        w = g_settings.width;
        h = g_settings.height;
        return;
    }
    GetContentDimensions(w, h);
    int extra = 2 * (GetOuterMargin() + (g_settings.solidBg ? g_settings.bgPadding : 0));
    // Never smaller than the notifier badge
    w = std::max(84, w + extra);
    h = std::max(24, h + extra);
}

void BlendPixel(DWORD* pixels, int bufW, int bufH, int px, int py, COLORREF color, BYTE alpha) {
    if (px < 0 || py < 0 || px >= bufW || py >= bufH || alpha == 0) return;

    int srcR = GetRValue(color) * alpha / 255;
    int srcG = GetGValue(color) * alpha / 255;
    int srcB = GetBValue(color) * alpha / 255;

    DWORD dst = pixels[py * bufW + px];
    int inv = 255 - alpha;
    DWORD a = alpha + ((dst >> 24) & 0xFF) * inv / 255;
    DWORD r = std::min(255, srcR + static_cast<int>((dst >> 16) & 0xFF) * inv / 255);
    DWORD g = std::min(255, srcG + static_cast<int>((dst >> 8) & 0xFF) * inv / 255);
    DWORD b = std::min(255, srcB + static_cast<int>(dst & 0xFF) * inv / 255);
    pixels[py * bufW + px] = (a << 24) | (r << 16) | (g << 8) | b;
}

// Supersampled (4x4) fill of any shape described by an "is inside" test
template <typename Inside>
void FillShape(DWORD* pixels, int bufW, int bufH, int left, int top, int right, int bottom,
               COLORREF color, BYTE alpha, Inside inside) {
    if (alpha == 0) return;
    const int sub = 4;
    for (int py = std::max(0, top); py <= std::min(bufH - 1, bottom); ++py) {
        for (int px = std::max(0, left); px <= std::min(bufW - 1, right); ++px) {
            int hits = 0;
            for (int sy = 0; sy < sub; ++sy) {
                for (int sx = 0; sx < sub; ++sx) {
                    if (inside(px + (sx + 0.5f) / sub, py + (sy + 0.5f) / sub)) hits++;
                }
            }
            if (hits) {
                BlendPixel(pixels, bufW, bufH, px, py, color,
                           static_cast<BYTE>(alpha * hits / (sub * sub)));
            }
        }
    }
}

float RoundedBoxSDF(float px, float py, float left, float top, float right, float bottom,
                    float radius) {
    float w = std::max(0.0f, right - left);
    float h = std::max(0.0f, bottom - top);
    float r = std::clamp(radius, 0.0f, std::min(w, h) * 0.5f);
    float dx = std::fabs(px - (left + w * 0.5f)) - (w * 0.5f - r);
    float dy = std::fabs(py - (top + h * 0.5f)) - (h * 0.5f - r);
    float ox = std::max(dx, 0.0f);
    float oy = std::max(dy, 0.0f);
    return std::sqrt(ox * ox + oy * oy) + std::min(std::max(dx, dy), 0.0f) - r;
}

void DrawBackgroundPanel(DWORD* pixels, int bufW, int bufH, int l, int t, int r, int b) {
    float radius = static_cast<float>(g_settings.bgCornerRadius);
    auto sdf = [=](float x, float y) {
        return RoundedBoxSDF(x, y, static_cast<float>(l), static_cast<float>(t),
                             static_cast<float>(r), static_cast<float>(b), radius);
    };
    FillShape(pixels, bufW, bufH, l - 2, t - 2, r + 2, b + 2,
              g_settings.binaryBgColor, g_settings.bgAlpha,
              [&](float x, float y) { return sdf(x, y) <= 0.0f; });

    float half = g_settings.bgBorderWidth * 0.5f;
    if (half > 0.0f) {
        FillShape(pixels, bufW, bufH, l - 5, t - 5, r + 5, b + 5,
                  g_settings.bgBorderColor, g_settings.bgBorderAlpha,
                  [&](float x, float y) { return std::fabs(sdf(x, y)) <= half; });
    }
}

void DrawBit(DWORD* pixels, int bufW, int bufH, int x, int y, bool on) {
    int size = g_settings.dotSize;
    float radius = size * 0.5f;
    float cx = x + radius;
    float cy = y + radius;
    bool square = g_settings.isSquare;

    FillShape(pixels, bufW, bufH, x - 1, y - 1, x + size + 1, y + size + 1,
              on ? g_settings.activeColor : g_settings.inactiveColor,
              on ? g_settings.activeAlpha : g_settings.inactiveAlpha,
              [=](float sx, float sy) {
                  if (square) {
                      return RoundedBoxSDF(sx, sy, static_cast<float>(x), static_cast<float>(y),
                                           static_cast<float>(x + size),
                                           static_cast<float>(y + size), size * 0.25f) <= 0.0f;
                  }
                  float dx = sx - cx, dy = sy - cy;
                  return dx * dx + dy * dy <= radius * radius;
              });
}

void DrawSunIcon(DWORD* pixels, int bufW, int bufH, int cx, int cy, float radius) {
    int pad = static_cast<int>(std::ceil(radius * 1.55f)) + 2;
    float coreR = radius * 0.48f;
    float rayInner = radius * 0.68f;
    float rayOuter = radius * 1.05f;
    float rayHalf = std::max(0.75f, radius * 0.12f);
    constexpr float pi = 3.14159265f;

    FillShape(pixels, bufW, bufH, cx - pad, cy - pad, cx + pad, cy + pad,
              g_settings.activeColor, g_settings.activeAlpha,
              [=](float sx, float sy) {
                  float dx = sx - cx, dy = sy - cy;
                  float dist = std::sqrt(dx * dx + dy * dy);
                  if (dist <= coreR) return true;
                  if (dist < rayInner || dist > rayOuter) return false;
                  float angle = std::atan2(dy, dx);
                  for (int i = 0; i < 8; ++i) {
                      float diff = angle - (2.0f * pi * i) / 8;
                      // cos > 0 keeps each ray on its own side of the center
                      if (std::cos(diff) > 0 && std::fabs(std::sin(diff)) * dist <= rayHalf) {
                          return true;
                      }
                  }
                  return false;
              });
}

void DrawMoonIcon(DWORD* pixels, int bufW, int bufH, int cx, int cy, float radius) {
    int pad = static_cast<int>(std::ceil(radius * 1.3f)) + 2;
    float cutX = radius * 0.45f;
    float cutY = -radius * 0.20f;
    float cutR = radius * 0.85f;

    FillShape(pixels, bufW, bufH, cx - pad, cy - pad, cx + pad, cy + pad,
              g_settings.activeColor, g_settings.activeAlpha,
              [=](float sx, float sy) {
                  float dx = sx - cx, dy = sy - cy;
                  float ex = dx - cutX, ey = dy - cutY;
                  return dx * dx + dy * dy <= radius * radius && ex * ex + ey * ey > cutR * cutR;
              });
}

void PaintBinary(DWORD* pixels, int bufW, int bufH, const SYSTEMTIME& st) {
    int contentW = 0, contentH = 0;
    GetContentDimensions(contentW, contentH);
    int bgPad = g_settings.solidBg ? g_settings.bgPadding : 0;
    int margin = GetOuterMargin();
    int originX = margin + bgPad;
    int originY = margin + bgPad;

    if (g_settings.solidBg) {
        DrawBackgroundPanel(pixels, bufW, bufH, margin, margin,
                            originX + contentW + bgPad, originY + contentH + bgPad);
    }

    int hour = st.wHour;
    if (!g_settings.use24Hour) {
        hour %= 12;
        if (hour == 0) hour = 12;
    }
    int digits[6] = {hour / 10, hour % 10, st.wMinute / 10, st.wMinute % 10,
                     st.wSecond / 10, st.wSecond % 10};

    int x = originX;
    for (int col = 0; col < 6; ++col) {
        for (int row = 0; row < 4; ++row) {
            bool on = (digits[col] & (1 << (3 - row))) != 0;  // 8, 4, 2, 1
            DrawBit(pixels, bufW, bufH, x,
                    originY + row * (g_settings.dotSize + g_settings.dotSpacing), on);
        }
        x += g_settings.dotSize;
        if (col == 1 || col == 3) x += g_settings.groupSpacing;
        else if (col < 5) x += g_settings.dotSpacing;
    }

    if (g_settings.showSunMoon) {
        int sideX = x + g_settings.groupSpacing;
        int centerX = sideX + std::max(1, originX + contentW - sideX) / 2;
        float radius = std::clamp(g_settings.dotSize * 0.5f, 7.0f, 16.0f);
        int centerY = originY + contentH - static_cast<int>(radius) - 2;
        if (st.wHour >= 12) DrawMoonIcon(pixels, bufW, bufH, centerX, centerY, radius);
        else DrawSunIcon(pixels, bufW, bufH, centerX, centerY, radius);
    }
}

// ---------------------------------------------------------------- Window

struct MonitorEntry {
    int currentIdx = 0;
    int targetIdx = 0;
    RECT workArea = {};
    bool found = false;
};

static BOOL CALLBACK EnumMonitorProc(HMONITOR hMon, HDC, LPRECT, LPARAM lParam) {
    auto* entry = reinterpret_cast<MonitorEntry*>(lParam);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        // Index 0 is always the primary monitor
        bool primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
        bool match = entry->targetIdx == 0 ? primary
                                           : !primary && ++entry->currentIdx == entry->targetIdx;
        if (match) {
            entry->workArea = mi.rcWork;
            entry->found = true;
            return FALSE;
        }
    }
    return TRUE;
}

RECT GetTargetWorkArea() {
    MonitorEntry entry;
    entry.targetIdx = g_settings.monitorIndex;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonitorProc, reinterpret_cast<LPARAM>(&entry));
    if (entry.found) return entry.workArea;

    RECT fallback = {};
    if (SystemParametersInfoW(SPI_GETWORKAREA, 0, &fallback, 0)) return fallback;
    return {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
}

POINT GetWidgetPosition(int w, int h) {
    RECT area = GetTargetWorkArea();
    const int margin = 32;
    const std::wstring& pos = g_settings.clockArea;

    if (pos == L"top-left") return {area.left + margin, area.top + margin};
    if (pos == L"top-right") return {area.right - w - margin, area.top + margin};
    if (pos == L"bottom-left") return {area.left + margin, area.bottom - h - margin};
    if (pos == L"bottom-right") return {area.right - w - margin, area.bottom - h - margin};
    if (pos == L"center") {
        return {area.left + (area.right - area.left - w) / 2,
                area.top + (area.bottom - area.top - h) / 2};
    }
    return {area.left + g_settings.posX, area.top + g_settings.posY};
}

BOOL CALLBACK EnumDesktopInsertAfterProc(HWND top, LPARAM lParam) {
    if (FindWindowExW(top, nullptr, L"SHELLDLL_DefView", nullptr)) {
        HWND next = GetWindow(top, GW_HWNDNEXT);
        *reinterpret_cast<HWND*>(lParam) = next ? next : HWND_BOTTOM;
        return FALSE;
    }
    return TRUE;
}

void PlaceBehindWindows(HWND hWnd) {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (progman) {
        SendMessageTimeoutW(progman, 0x052C, 0xD, 0x1, SMTO_NORMAL, 1000, nullptr);
    }
    HWND insertAfter = HWND_BOTTOM;
    EnumWindows(EnumDesktopInsertAfterProc, reinterpret_cast<LPARAM>(&insertAfter));
    SetWindowPos(hWnd, insertAfter, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// Both modes share one per-pixel-alpha path; fading uses the constant alpha
void RenderWidget(HWND hWnd, const SYSTEMTIME& st) {
    int w = 0, h = 0;
    GetWidgetDimensions(w, h);
    POINT dst = GetWidgetPosition(w, h);

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp && bits) {
        HGDIOBJ oldBmp = SelectObject(memDC, bmp);
        DWORD* pixels = static_cast<DWORD*>(bits);
        ZeroMemory(pixels, static_cast<size_t>(w) * h * sizeof(DWORD));

        // GDI drawing leaves alpha at 0, so the drawn area is made opaque afterwards
        RECT opaque = {0, 0, 0, 0};
        if (g_showNotifier) {
            opaque = {0, 0, std::min(w, 84), std::min(h, 24)};
            PaintNotifier(memDC, opaque);
        } else if (g_settings.binaryMode) {
            PaintBinary(pixels, w, h, st);
        } else {
            opaque = {0, 0, w, h};
            PaintMorse(memDC, w, h);
        }
        GdiFlush();
        for (int y = opaque.top; y < opaque.bottom; ++y) {
            for (int x = opaque.left; x < opaque.right; ++x) {
                pixels[y * w + x] |= 0xFF000000;
            }
        }

        POINT src = {0, 0};
        SIZE size = {w, h};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, static_cast<BYTE>(g_currentAlpha), AC_SRC_ALPHA};
        UpdateLayeredWindow(hWnd, screenDC, &dst, &size, memDC, &src, 0, &blend, ULW_ALPHA);

        SelectObject(memDC, oldBmp);
        DeleteObject(bmp);
    }
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

void Tick(HWND hWnd) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    CheckAndTriggerAudioCues(st);

    if (st.wMinute != g_lastMinute) {
        g_lastMinute = st.wMinute;
        RebuildMorseSequence(st.wHour, st.wMinute);
    }

    if (!g_sequence.empty()) {
        ULONGLONG now = GetTickCount64();
        ULONGLONG duration = static_cast<ULONGLONG>(g_sequence[g_seqIndex].durationUnits) *
                             g_settings.dotDurationMs;
        if (now - g_stepStartTime >= duration) {
            g_seqIndex = (g_seqIndex + 1) % g_sequence.size();
            g_stepStartTime = now;
        }
        g_signalOn = g_sequence[g_seqIndex].signalOn;
    }

    POINT pt;
    RECT rc;
    g_isHovered = GetCursorPos(&pt) && GetWindowRect(hWnd, &rc) && PtInRect(&rc, pt);
    SetAudioPlaying(g_signalOn);

    int target = g_settings.hoverOpacity;
    g_showNotifier = false;
    if (!g_settings.alwaysVisible && !g_isHovered) {
        g_showNotifier = g_settings.notifierIdle;
        target = g_showNotifier ? g_settings.notifierOpacity : g_settings.idleOpacity;
    }
    if (g_currentAlpha < target) g_currentAlpha = std::min(target, g_currentAlpha + 25);
    else g_currentAlpha = std::max(target, g_currentAlpha - 25);

    // Redraw only when something visible changed
    unsigned long long frame = 0;
    if (!g_showNotifier) {
        frame = g_settings.binaryMode
                    ? st.wHour * 3600ULL + st.wMinute * 60ULL + st.wSecond
                    : g_lastMinute * 1000ULL + g_seqIndex;
    }
    unsigned long long key = (frame << 16) | (static_cast<unsigned>(g_currentAlpha) << 1) |
                             (g_showNotifier ? 1 : 0);
    if (g_dirty || key != g_lastRenderKey) {
        g_dirty = false;
        g_lastRenderKey = key;
        RenderWidget(hWnd, st);
    }
}

LRESULT CALLBACK WidgetWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:
            Tick(hWnd);
            return 0;

        case WM_APP_UPDATE_SETTINGS:
            LoadSettings();
            g_lastMinute = -1;
            g_dirty = true;
            Tick(hWnd);
            PlaceBehindWindows(hWnd);
            return 0;

        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            g_dirty = true;
            return 0;

        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;

        case WM_DESTROY:
            KillTimer(hWnd, TIMER_ID);
            CleanupAudioEngine();
            PlaySoundW(nullptr, nullptr, 0);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI WidgetThreadProc(LPVOID) {
    LoadSettings();
    g_lastMinute = -1;
    g_currentAlpha = 0;
    g_dirty = true;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WidgetWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = WND_CLASS_NAME;
    RegisterClassExW(&wc);

    int w = 0, h = 0;
    GetWidgetDimensions(w, h);
    POINT pt = GetWidgetPosition(w, h);

    HWND hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        WND_CLASS_NAME, L"MorseClockWidget", WS_POPUP,
        pt.x, pt.y, w, h, nullptr, nullptr, wc.hInstance, nullptr);

    if (hWnd) {
        g_hWnd = hWnd;
        Tick(hWnd);
        PlaceBehindWindows(hWnd);
        SetTimer(hWnd, TIMER_ID, 30, nullptr);

        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        g_hWnd = nullptr;
    }

    UnregisterClassW(WND_CLASS_NAME, wc.hInstance);
    return 0;
}

// ---------------------------------------------------------------- Lifecycle

DWORD GetShellProcessId() {
    HWND shell = GetShellWindow();
    if (!shell) shell = FindWindowW(L"Progman", nullptr);
    DWORD pid = 0;
    if (shell) GetWindowThreadProcessId(shell, &pid);
    return pid;
}

void StartWidgetThread() {
    g_hThread = CreateThread(nullptr, 0, WidgetThreadProc, nullptr, 0, nullptr);
}

// The shell window may not exist yet at sign-in or after an Explorer restart
DWORD WINAPI ShellWaitThreadProc(LPVOID) {
    while (!g_unloading) {
        DWORD pid = GetShellProcessId();
        if (pid) {
            if (pid == GetCurrentProcessId()) StartWidgetThread();
            break;
        }
        Sleep(150);
    }
    return 0;
}

BOOL Wh_ModInit() {
    g_unloading = false;
    DWORD pid = GetShellProcessId();
    if (pid == GetCurrentProcessId()) {
        StartWidgetThread();
    } else if (pid == 0) {
        g_hInitWaitThread = CreateThread(nullptr, 0, ShellWaitThreadProc, nullptr, 0, nullptr);
    }
    // Other explorer.exe processes (folder windows) stay idle
    return TRUE;
}

void Wh_ModUninit() {
    g_unloading = true;
    if (g_hInitWaitThread) {
        WaitForSingleObject(g_hInitWaitThread, INFINITE);
        CloseHandle(g_hInitWaitThread);
        g_hInitWaitThread = nullptr;
    }
    if (g_hThread) {
        // Repeat in case the window wasn't created yet on the first try
        do {
            HWND hWnd = g_hWnd;
            if (hWnd) PostMessageW(hWnd, WM_CLOSE, 0, 0);
        } while (WaitForSingleObject(g_hThread, 100) == WAIT_TIMEOUT);
        CloseHandle(g_hThread);
        g_hThread = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    HWND hWnd = g_hWnd;
    if (hWnd) PostMessageW(hWnd, WM_APP_UPDATE_SETTINGS, 0, 0);
}
