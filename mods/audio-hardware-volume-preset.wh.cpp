// ==WindhawkMod==
// @id              audio-hardware-volume-preset
// @name            Safe Audio & Headphone Volume Guard
// @description     Stop sudden Bluetooth, headphone & USB DAC volume blasts with auto limits, presets, and output switching lock
// @version         1.8.24
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/Windows-Hardware-Volume-Preset
// @include         windhawk.exe
// @compilerOptions -lole32 -lshell32 -luser32 -lgdi32 -lgdiplus
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Safe Audio & Headphone Volume Guard

Never get blasted by surprise 100% Bluetooth volume, blown-out USB-C DAC
levels, or monitors stealing your audio output again. Set safe min/max limits,
per-device presets, live volume ceiling protection, and optional output switch
blocking in seconds.

## Works Out of the Box (3-Step Quick Start)

1. **Install and forget:** Out of the box, newly connected headphones, speakers,
and Bluetooth headsets are automatically set to a safe **30% Default Volume**.
2. **Protect sensitive IEMs or earbuds (optional):** Set **Max Volume Safety
Limit (%)** to your safe ceiling (and enable **Lock Max Volume Ceiling in real
time** if you want keyboard media keys or scroll wheels blocked from going above
it).
3. **Add per-device presets in one click:** Toggle **Detect and Copy Connected
Audio Devices** and click **Save** to copy all active device keywords to your
clipboard, then paste them into **Custom Device Presets**.

## Quick Problem Solver

| Common Windows Audio Annoyance | Setting That Fixes It |
| :--- | :--- |
| Bluetooth earbuds connect at 100% ear-blast volume | **Max Volume Safety Limit (%)** (e.g. `40`) |
| Media keys or scroll wheels push sensitive IEMs too loud | **Lock Max Volume Ceiling in real time** (`ON`) |
| Quiet Bluetooth earbuds after disconnecting from phone | **Minimum Volume Safety Limit (%)** (e.g. `15`) |
| New monitor HDMI / Type-C DAC steals default audio output | **Prevent auto-switching audio output** (`ON`) |
| Want visual confirmation when presets or locks trigger | **Show Mini-HUD notification pill** (`ON` by default) |

## Features
- **Instant Ear-Blast Protection:** Automatically sets headphones, speakers,
Bluetooth headsets, and USB DACs to your preferred safe level on connect or
device switch.
- **Min Floor & Live Max Ceiling Lock:** Keep quiet earbuds audible above a
minimum floor, and optionally enforce an always-on max volume ceiling with
`IAudioEndpointVolumeCallback` while listening.
- **Prevent Auto-Switching Audio Output:** Optionally stop Windows from
hijacking your active playback device whenever an HDMI monitor, Type-C DAC, AUX
jack, or Bluetooth headset connects, while still letting a temporarily
disconnected preferred device reconnect cleanly.
- **Windows-Native Mini-HUD Notification Pill (Toggleable, On by Default):**
Choose from 16 crafted themes (**Dark**, **Light**, **Windows 11 Mica**,
**Windows 10 Sharp**, **Windows 7 Aero Glass**, **Dark Acrylic**, **Frosted Ice
Glass**, **Smoked Glass**, **Midnight Blue**, **High Contrast**, **Winter
Christmas**, **AMOLED Pitch Black**, **Nord Polar Night**, **Cyber Neon**,
**Obsidian Crimson**, **Warm Amber Dusk**) across all 4 screen corners. Rapid
back-to-back device events crossfade smoothly in place without blinking, bottom
corners lift above active taskbar animations when hidden, and scenario colors
adapt automatically (**Green** on connect, **Red** on disconnect, **Amber** on
safety limit/ceiling clamp, and **Blue** when blocking unwanted output switches).
- **7 Taskbar Animation Styles on Plug-In (`miniHud.waveStyle`):** Choose from
**Liquid Emerald Wave**, **Acoustic Spectrum Bars**, **Winter Christmas
Snowfall**, **AMOLED Pulse Beam**, **Sonar Ripple Rings**, **Aurora Northern
Ribbon**, or **Stardust Sonic Particles** surging across the taskbar to your
preset percentage badge.
- **Full-Screen Connect Animation Overlay (`fullScreenAnim.enabled`, Off by Default):**
Enable an optional click-through full-screen volume showcase (**Sonic
Shockwave Halo**, **Aurora Borealis Curtain**, **Winter Christmas Snowstorm**,
**AMOLED Minimalist Typography**, or **Concert Spectrum Stage**) that pauses
the Mini-HUD and taskbar animations while enabled to prevent visual overlap.
- **One-Click Device Detection & Smart Matching:** Scan connected playback
devices in the background, copy suggested keywords (such as `AirPods`, `Sony`,
`FiiO`, `DAC`) straight to your clipboard, and match rules automatically.
- **Zero Idle CPU Usage:** Runs as a lightweight background tool mod driven by
Windows Core Audio notifications (`IMMNotificationClient`).

![Actual Mini-HUD notification pills in Dark and Light themes](https://raw.githubusercontent.com/Dev-StudioCode/Windows-Hardware-Volume-Preset/master/assets/hud-preview.png)

*Workflow overview (illustration):*

![Illustration of volume guard
workflow](https://raw.githubusercontent.com/Dev-StudioCode/Windows-Hardware-Volume-Preset/master/assets/hero-banner.png)

**Note:** Volume presets are also applied when switching the default audio
output between already-connected devices. The first matching custom rule wins,
so place more specific rules before general ones.

## More Mods by Dev-StudioCode
- [Remove Shortcut Arrow
Icons](https://windhawk.net/mods/remove-shortcut-arrows)
- [Edge No Bleed](https://windhawk.net/mods/edge-no-bleed)
- [Bluetooth Auto Toggle](https://windhawk.net/mods/bluetooth-auto-toggle)
- [Bluetooth No Sleep](https://windhawk.net/mods/bluetooth-no-sleep)
- [Virtual Desktop Wallpaper
Switch](https://windhawk.net/mods/virtual-desktop-wallpaper-switch)
- [Voicemeeter Auto Output
Select](https://windhawk.net/mods/voicemeeter-auto-output-select)
- [ZoneShift - Per-App Timezone Spoofer](https://windhawk.net/mods/zoneshift)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- detectConnectedDevices: false
  $name: 'Detect and Copy Connected Audio Devices'
  $description: 'Turn this on and click Save to scan active playback devices in the background and copy their names and suggested rule keywords to your clipboard (check the mod log for status). Switch this option off and save before running detection again.'

- defaultVolume: 30
  $name: 'Default Volume (%)'
  $description: 'Master volume percentage (0-100) applied when any audio hardware connects, if no specific rule matches.'

- minVolumeLimit: 0
  $name: 'Minimum Volume Safety Limit (%)'
  $description: 'Minimum volume floor (0-100) enforced on connect so quiet or Bluetooth devices are boosted to at least this level (keep below Max Volume Safety Limit; set 0 to disable).'

- maxVolumeLimit: 100
  $name: 'Max Volume Safety Limit (%)'
  $description: 'Maximum volume ceiling (0-100) enforced on connect. Manual changes afterward are only restricted when Lock Max Volume Ceiling in real time is enabled.'

- liveCeilingLock: false
  $name: 'Lock Max Volume Ceiling in real time'
  $description: 'Continuously enforces Max Volume Safety Limit while listening so media keys or scroll wheels cannot blast sensitive headphones or USB DACs past your limit.'

- applyToAllDevices: true
  $name: 'Apply to all devices by default'
  $description: 'If enabled, devices without an explicit rule use Default Volume. If disabled, unmatched devices keep their current volume unless outside the Minimum/Maximum Safety Limits.'

- autoUnmute: true
  $name: 'Unmute on connect'
  $description: 'Automatically unmutes the audio device when adjusting its volume.'

- applyOnStartup: true
  $name: 'Apply on mod startup'
  $description: 'Apply volume preset or safety limits to the current default audio device when the mod initializes.'

- preventOutputAutoSwitch: false
  $name: 'Prevent auto-switching audio output'
  $description: 'When enabled, keeps your previously selected default playback device active when a newly plugged-in Type-C DAC, AUX, or Bluetooth device connects instead of letting Windows switch output automatically.'

- miniHud:
  - enabled: true
    $name: 'Show Mini-HUD notification pill'
    $description: 'Shows a compact notification pill in your chosen screen corner when a device connects, disconnects, hits a volume limit, or has an output switch blocked.'
  - theme: dark
    $name: 'Theme'
    $description: 'Choose visual styling for the Mini-HUD notification pill.'
    $options:
    - dark: Dark theme
    - light: Light theme
    - win11: Windows 11 Mica
    - win10: Windows 10 Sharp
    - win7Aero: Windows 7 Aero Glass
    - acrylic: Dark Acrylic
    - frostedGlass: Frosted Ice Glass
    - smokedGlass: Smoked Glass
    - midnight: Midnight Blue
    - highContrast: High Contrast
    - christmas: Winter Christmas
    - amoled: AMOLED Pitch Black
    - nord: Nord Polar Night
    - cyberpunk: Cyber Neon
    - crimsonRuby: Obsidian Crimson
    - sunsetGold: Warm Amber Dusk
  - coolAnimation: true
    $name: 'Cool animations (Spring slide & live soundwave)'
    $description: 'Enables smooth spring slide-in/out motion, animated volume bar sweep, and subtle acoustic equalizer bars inside the Mini-HUD pill.'
  - taskbarWave: true
    $name: 'Taskbar liquid wave animation on plug-in'
    $description: 'Shows an animated green liquid soundwave overlay across the taskbar filling to the exact preset volume percentage when a device connects.'
  - waveStyle: liquidWave
    $name: 'Taskbar animation style'
    $description: 'Visual style used for the taskbar animation overlay when an audio device connects.'
    $options:
    - liquidWave: Liquid Emerald Wave
    - equalizer: Acoustic Spectrum Bars
    - winterSnow: Winter Christmas Snowfall
    - pulseBeam: AMOLED Pulse Beam
    - rippleDrop: Sonar Ripple Rings
    - auroraRibbon: Aurora Northern Ribbon
    - particles: Stardust Sonic Particles
  - durationMs: 1500
    $name: 'Display duration (ms)'
    $description: 'How long the notification pill stays visible before fading out (500 to 5000 ms).'
  - corner: bottomRight
    $name: 'Corner placement'
    $description: 'Corner of your primary screen where the notification pill appears (automatically avoids covering the taskbar).'
    $options:
    - bottomRight: Bottom right
    - bottomLeft: Bottom left
    - topRight: Top right
    - topLeft: Top left
  $name: 'Mini-HUD Notification Pill'
  $description: 'Optional on-screen status pill with bold volume % and color-coded connect, disconnect, limit, and output-guard states.'

- fullScreenAnim:
  - enabled: false
    $name: 'Enable Full-Screen Connect Animation'
    $description: 'Displays a dramatic full-screen volume overlay on device connect and automatically pauses the Mini-HUD and taskbar wave to avoid overlap.'
  - style: cinematicRing
    $name: 'Full-screen animation style'
    $description: 'Choose the full-screen visual showcase style displayed when an audio device connects.'
    $options:
    - cinematicRing: Sonic Shockwave Halo
    - auroraCurtain: Aurora Borealis Curtain
    - winterFrost: Winter Christmas Snowstorm
    - amoledMinimal: AMOLED Minimalist Typography
    - spectrumStage: Concert Spectrum Stage
  - durationMs: 1800
    $name: 'Full-screen display duration (ms)'
    $description: 'How long the full-screen overlay stays active when a device connects (800 to 4000 ms).'
  $name: 'Full-Screen Connect Animation'
  $description: 'Optional full-screen overlay with bold percentage typography on connect; disables Mini-HUD and taskbar animations while active.'

- deviceRules:
  - - name: ""
      $name: 'Device Name or Keyword'
    - volume: 30
      $name: 'Volume (%)'
  $name: 'Custom Device Presets'
  $description: 'Volume presets for specific hardware. Enter a keyword from your device name (e.g. AirPods, Sony, DAC). The first matching rule wins.'
*/
// ==/WindhawkModSettings==

// clang-format off
#include <initguid.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mmdeviceapi.h>
#include <objidl.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <windhawk_utils.h>
// clang-format on


#include <algorithm>
#include <cmath>
#include <cwctype>
#include <deque>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct DeviceRule {
  std::wstring originalName;
  std::wstring nameLower;
  std::vector<std::wstring> tokens;
  int volume;
};

enum class AudioEventType {
  DeviceAdded,
  DeviceActivated,
  DeviceDisconnected,
  DefaultChanged,
  EnforceCeiling,
  RefreshCeilingMonitor,
};

enum class ApplyReason {
  Startup,
  Connect,
  Switch,
};

struct AudioEvent {
  AudioEventType type;
  std::wstring deviceId;
  ERole role;
};

// Undocumented COM interface used to restore the default playback endpoint
static const CLSID kCLSID_PolicyConfigClient = {
    0x870af99c,
    0x171d,
    0x4f9e,
    {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
static const IID kIID_IPolicyConfig = {
    0xf8679f50,
    0x850a,
    0x41cf,
    {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

struct IPolicyConfig : public IUnknown {
  virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX **) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT,
                                                    WAVEFORMATEX **) = 0;
  virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, WAVEFORMATEX *,
                                                    WAVEFORMATEX *) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT64,
                                                        PINT64) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void *) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR,
                                                     const PROPERTYKEY &,
                                                     PROPVARIANT *) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR,
                                                     const PROPERTYKEY &,
                                                     PROPVARIANT *) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR wszDeviceId,
                                                       ERole eRole) = 0;
  virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

enum class HudCorner {
  BottomRight,
  BottomLeft,
  TopRight,
  TopLeft,
};

enum class HudTheme {
  Dark,
  Light,
  Win11Mica,
  Win10Sharp,
  Win7Aero,
  DarkAcrylic,
  FrostedGlass,
  SmokedGlass,
  Midnight,
  HighContrast,
  WinterChristmas,
  Amoled,
  NordPolar,
  CyberNeon,
  ObsidianCrimson,
  WarmDusk,
};

enum class TaskbarWaveStyle {
  LiquidWave,
  Equalizer,
  WinterSnow,
  PulseBeam,
  RippleDrop,
  AuroraRibbon,
  Particles,
};

enum class FullScreenAnimStyle {
  CinematicRing,
  AuroraCurtain,
  WinterFrost,
  AmoledMinimal,
  SpectrumStage,
};

enum class HudAccent {
  ConnectedGreen,
  DisconnectedRed,
  LimitAmber,
  SwitchGuardBlue,
};

struct HudToastPayload {
  std::wstring title;
  std::wstring subtitle;
  std::wstring badgeText;
  int volumePercent;
  HudAccent accent;
  int durationMs;
  HudCorner corner;
  HudTheme theme;
  bool coolAnimation;
};

// Global Configuration & State
static SRWLOCK g_lock = SRWLOCK_INIT;
static int g_defaultVolume = 30;
static int g_minVolumeLimit = 0;
static int g_maxVolumeLimit = 100;
static BOOL g_applyToAllDevices = TRUE;
static BOOL g_autoUnmute = TRUE;
static BOOL g_applyOnStartup = TRUE;
static BOOL g_preventOutputAutoSwitch = FALSE;
static BOOL g_liveCeilingLock = FALSE;
static BOOL g_showHudToast = TRUE;
static BOOL g_coolAnimation = TRUE;
static BOOL g_taskbarWave = TRUE;
static TaskbarWaveStyle g_taskbarWaveStyle = TaskbarWaveStyle::LiquidWave;
static BOOL g_fullScreenAnim = FALSE;
static FullScreenAnimStyle g_fullScreenAnimStyle =
    FullScreenAnimStyle::CinematicRing;
static int g_fullScreenDurationMs = 1800;
static int g_hudDurationMs = 1500;
static HudCorner g_hudCorner = HudCorner::BottomRight;
static HudTheme g_hudTheme = HudTheme::Dark;
static std::vector<DeviceRule> g_rules;

struct TaskbarWavePayload {
  std::wstring deviceName;
  int volumePercent;
  HudAccent accent;
  HudTheme theme;
  TaskbarWaveStyle style;
};

struct FullScreenPayload {
  std::wstring deviceName;
  std::wstring subtitle;
  int volumePercent;
  HudAccent accent;
  FullScreenAnimStyle style;
  int durationMs;
};

// Mini-HUD & Taskbar Wave UI thread and layered window state
static constexpr UINT WM_APP_SHOW_HUD = WM_APP + 1;
static constexpr UINT WM_APP_SHOW_TASKBAR_WAVE = WM_APP + 2;
static constexpr UINT WM_APP_SHOW_FULL_ANIM = WM_APP + 3;
static constexpr UINT_PTR kHudAnimTimerId = 1;
static constexpr UINT_PTR kWaveAnimTimerId = 2;
static constexpr UINT_PTR kFullAnimTimerId = 3;
static constexpr WCHAR kHudWindowClass[] = L"SafeAudioVolumeGuardHudWnd";
static constexpr WCHAR kWaveWindowClass[] = L"SafeAudioVolumeGuardWaveWnd";
static constexpr WCHAR kFullWindowClass[] = L"SafeAudioVolumeGuardFullWnd";
static SRWLOCK g_hudLock = SRWLOCK_INIT;
static HWND g_hudHwnd = NULL;
static HWND g_waveHwnd = NULL;
static HWND g_fullHwnd = NULL;
static bool g_waveUiActive = false;
static RECT g_waveUiBounds = {};
static HANDLE g_hHudThread = NULL;

// Debouncing state to prevent rapid duplicate events from Windows (worker
// thread only)
static std::wstring g_lastDeviceId;
static ULONGLONG g_lastApplyTick = 0;
static ULONGLONG g_lastBlockedHudTick = 0;

// Tracked default playback endpoints and recent device connection state (worker
// thread only)
static constexpr ULONGLONG kAutoSwitchWindowMs = 5000;
static constexpr ULONGLONG kSelfRevertWindowMs = 2000;
static const GUID kModVolumeContextGuid = {
    0x7b93f842,
    0x3c11,
    0x4d8b,
    {0x92, 0x1a, 0x5f, 0x8e, 0x04, 0x77, 0xc3, 0x19}};
static std::wstring g_trackedDefaultIds[3];
static std::wstring g_preferredDisconnectedIds[3];
static std::unordered_map<std::wstring, ULONGLONG> g_recentActivatedTicks;
static std::unordered_set<std::wstring> g_activeRenderDevices;
static std::unordered_map<std::wstring, std::wstring> g_renderDeviceNames;
static std::unordered_map<std::wstring, ULONGLONG> g_lastDisconnectHudTicks;
static ULONGLONG g_selfRevertTicks[3] = {0, 0, 0};
static ULONGLONG g_lastCeilingHudTick = 0;

// Live ceiling monitor COM objects (exclusively owned by AudioMonitorThread)
class VolumeCeilingCallback;
static IAudioEndpointVolume *g_pMonitoredEndpointVolume = NULL;
static VolumeCeilingCallback *g_pVolumeCallback = NULL;
static std::wstring g_monitoredDeviceId;

// Queue and event handles for offloading notification work to the worker thread
static HANDLE g_hWorkEvent = NULL;
static SRWLOCK g_queueLock = SRWLOCK_INIT;
static std::vector<AudioEvent> g_pendingEvents;

// COM & Worker Thread handles
static HANDLE g_hWorkerThread = NULL;
static HANDLE g_hExportThread = NULL;
static HANDLE g_hStopEvent = NULL;
static IMMDeviceEnumerator *g_pEnumerator = NULL;

static std::wstring ToLower(const std::wstring &str) {
  std::wstring result = str;
  std::transform(result.begin(), result.end(), result.begin(),
                 [](wchar_t c) { return (wchar_t)towlower(c); });
  return result;
}

// Returns true for generic device type words that should be ignored in matching
static bool IsStopWord(const std::wstring &word) {
  static const std::wstring kStopWords[] = {
      L"headphones", L"speakers", L"headset", L"earphone", L"earphones",
      L"audio",      L"device",   L"input",   L"output"};
  for (const auto &sw : kStopWords) {
    if (word == sw)
      return true;
  }
  return false;
}

// Splits a string into alphanumeric tokens, filtering short and generic words
static std::vector<std::wstring> GetTokens(const std::wstring &str) {
  std::vector<std::wstring> tokens;
  std::wstring cur;
  for (wchar_t ch : str) {
    if (iswalnum(ch)) {
      cur += (wchar_t)towlower(ch);
    } else {
      if (!cur.empty()) {
        if (cur.length() >= 2 && !IsStopWord(cur)) {
          tokens.push_back(cur);
        }
        cur.clear();
      }
    }
  }
  if (!cur.empty()) {
    if (cur.length() >= 2 && !IsStopWord(cur)) {
      tokens.push_back(cur);
    }
  }
  return tokens;
}

// Checks if a candidate device string matches a rule
static bool CheckCandidateMatch(const std::wstring &candidate,
                                const DeviceRule &rule, bool allowTokens) {
  if (candidate.empty() || rule.nameLower.empty())
    return false;

  std::wstring candidateLower = ToLower(candidate);

  // 1. Direct substring match: device name contains the rule keyword
  if (candidateLower.find(rule.nameLower) != std::wstring::npos) {
    return true;
  }

  if (!allowTokens) {
    return false;
  }

  // 2. Token match: check if any device token contains a rule token
  auto devTokens = GetTokens(candidateLower);
  for (const auto &rt : rule.tokens) {
    for (const auto &dt : devTokens) {
      if (dt == rt || dt.find(rt) != std::wstring::npos) {
        return true;
      }
    }
  }

  return false;
}

// Returns a concise suggested keyword from a friendly device name for custom
// rules
static std::wstring GetSuggestedKeyword(const std::wstring &friendlyName) {
  std::wstring candidate;
  for (size_t i = 0; i <= friendlyName.length(); i++) {
    wchar_t c = (i < friendlyName.length()) ? friendlyName[i] : L'\0';
    if (iswalnum(c) || c == L'-') {
      candidate += c;
    } else {
      if (!candidate.empty()) {
        while (!candidate.empty() && candidate.front() == L'-')
          candidate.erase(candidate.begin());
        while (!candidate.empty() && candidate.back() == L'-')
          candidate.pop_back();

        std::wstring lower = ToLower(candidate);
        if (candidate.length() >= 2 && !IsStopWord(lower)) {
          bool hasAlpha = false;
          for (wchar_t ch : candidate) {
            if (iswalpha(ch)) {
              hasAlpha = true;
              break;
            }
          }
          if (hasAlpha) {
            return candidate;
          }
        }
        candidate.clear();
      }
    }
  }
  return friendlyName;
}

struct HudWindowState {
  HBITMAP hBitmap;
  HBITMAP prevBitmap;
  HBITMAP morphBitmap;
  void *morphBits;
  SIZE morphSize;
  SIZE bmpSize;
  POINT dstPos;
  int dpi;
  int phase; // 0=hidden, 1=fade-in, 2=hold, 3=fade-out, 4=morph-crossfade
  ULONGLONG phaseStartTick;
  ULONGLONG holdStartTick;
  int holdMs;
  HudToastPayload activePayload;
  std::deque<HudToastPayload> queue;
};

static int GetEffectiveWindowDpi(HWND hwnd) {
  using GetDpiForWindow_t = UINT(WINAPI *)(HWND);
  static GetDpiForWindow_t pGetDpiForWindow =
      (GetDpiForWindow_t)(void *)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                                "GetDpiForWindow");
  int dpi = (hwnd && pGetDpiForWindow) ? (int)pGetDpiForWindow(hwnd) : 0;
  if (dpi <= 0) {
    HDC screenDC = GetDC(NULL);
    if (screenDC) {
      dpi = GetDeviceCaps(screenDC, LOGPIXELSX);
      ReleaseDC(NULL, screenDC);
    }
  }
  return (dpi > 0) ? dpi : 96;
}

static void AddRoundedRectPath(Gdiplus::GraphicsPath &path, Gdiplus::REAL x,
                               Gdiplus::REAL y, Gdiplus::REAL w,
                               Gdiplus::REAL h, Gdiplus::REAL radius) {
  path.Reset();
  if (radius < 1.0f) {
    path.AddRectangle(Gdiplus::RectF(x, y, w, h));
    return;
  }
  Gdiplus::REAL d = radius * 2.0f;
  path.AddArc(x, y, d, d, 180.0f, 90.0f);
  path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
  path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
  path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
  path.CloseFigure();
}

static POINT ComputeHudPos(HudCorner corner, int width, int height, int dpi) {
  POINT ptOrigin = {0, 0};
  HMONITOR hMon = MonitorFromPoint(ptOrigin, MONITOR_DEFAULTTOPRIMARY);
  MONITORINFO mi = {};
  mi.cbSize = sizeof(mi);
  if (!GetMonitorInfoW(hMon, &mi)) {
    mi.rcMonitor = {0, 0, 1920, 1080};
    mi.rcWork = {0, 0, 1920, 1032};
  }

  int leftEdge = (int)std::max(mi.rcWork.left, mi.rcMonitor.left);
  int topEdge = (int)std::max(mi.rcWork.top, mi.rcMonitor.top);
  int rightEdge = (int)std::min(mi.rcWork.right, mi.rcMonitor.right);
  int bottomEdge = (int)std::min(mi.rcWork.bottom, mi.rcMonitor.bottom);
  int midX = (int)(mi.rcMonitor.left + mi.rcMonitor.right) / 2;
  int midY = (int)(mi.rcMonitor.top + mi.rcMonitor.bottom) / 2;

  APPBARDATA stateAbd = {};
  stateAbd.cbSize = sizeof(stateAbd);
  bool isAutoHide =
      (SHAppBarMessage(ABM_GETSTATE, &stateAbd) & ABS_AUTOHIDE) != 0;

  APPBARDATA abd = {};
  abd.cbSize = sizeof(abd);
  bool hasTaskbarPos =
      SHAppBarMessage(ABM_GETTASKBARPOS, &abd) != FALSE &&
      abd.rc.left < mi.rcMonitor.right && abd.rc.right > mi.rcMonitor.left &&
      abd.rc.top < mi.rcMonitor.bottom && abd.rc.bottom > mi.rcMonitor.top;

  bool bottomBarShown = false;
  if (!isAutoHide && hasTaskbarPos) {
    if (abd.uEdge == ABE_BOTTOM && abd.rc.top > midY &&
        abd.rc.top < bottomEdge) {
      bottomEdge = (int)abd.rc.top;
      bottomBarShown = true;
    } else if (abd.uEdge == ABE_TOP && abd.rc.bottom < midY &&
               abd.rc.bottom > topEdge) {
      topEdge = (int)abd.rc.bottom;
    } else if (abd.uEdge == ABE_LEFT && abd.rc.right < midX &&
               abd.rc.right > leftEdge) {
      leftEdge = (int)abd.rc.right;
    } else if (abd.uEdge == ABE_RIGHT && abd.rc.left > midX &&
               abd.rc.left < rightEdge) {
      rightEdge = (int)abd.rc.left;
    }
  }

  // Detect a currently shown bottom taskbar (including open auto-hide or
  // transparent/styled taskbars); when hidden, align flush to the corner
  HWND trayHwnd = FindWindowW(L"Shell_TrayWnd", NULL);
  RECT tbRect = {};
  if (trayHwnd && IsWindowVisible(trayHwnd) &&
      GetWindowRect(trayHwnd, &tbRect) && tbRect.left < mi.rcMonitor.right &&
      tbRect.right > mi.rcMonitor.left) {
    int tbVisibleHeight = (int)std::min(tbRect.bottom, mi.rcMonitor.bottom) -
                          (int)std::max(tbRect.top, mi.rcMonitor.top);
    if (tbVisibleHeight >= MulDiv(20, dpi, 96) && tbRect.top > midY &&
        tbRect.top < (int)mi.rcMonitor.bottom - MulDiv(12, dpi, 96) &&
        tbRect.top <= bottomEdge) {
      bottomEdge = (int)tbRect.top;
      bottomBarShown = true;
    }
  }

  // If bottom wave animation is active while taskbar is hidden, lift HUD above wave
  if (g_waveUiActive && g_waveUiBounds.top > midY &&
      g_waveUiBounds.top < bottomEdge) {
    bottomEdge = (int)g_waveUiBounds.top;
  }

  int edgePadX = MulDiv(16, dpi, 96);
  int edgePadY = MulDiv(14, dpi, 96);
  int bottomPadY =
      (bottomBarShown || g_waveUiActive) ? MulDiv(10, dpi, 96) : edgePadY;
  POINT pos;
  switch (corner) {
  case HudCorner::BottomLeft:
    pos.x = leftEdge + edgePadX;
    pos.y = bottomEdge - height - bottomPadY;
    break;
  case HudCorner::TopRight:
    pos.x = rightEdge - width - edgePadX;
    pos.y = topEdge + edgePadY;
    break;
  case HudCorner::TopLeft:
    pos.x = leftEdge + edgePadX;
    pos.y = topEdge + edgePadY;
    break;
  case HudCorner::BottomRight:
  default:
    pos.x = rightEdge - width - edgePadX;
    pos.y = bottomEdge - height - bottomPadY;
    break;
  }
  pos.x = std::clamp<int>(pos.x, (int)mi.rcMonitor.left + edgePadX,
                          (int)mi.rcMonitor.right - width - edgePadX);
  pos.y = std::clamp<int>(pos.y, (int)mi.rcMonitor.top + edgePadY,
                          (int)mi.rcMonitor.bottom - height - edgePadY);
  return pos;
}

enum class HudSurfaceStyle {
  Rounded,
  SharpWin10,
  AeroGlass,
  Acrylic,
  Frosted,
};

struct HudThemePalette {
  HudSurfaceStyle style;
  int cornerRadiusDip;
  int badgeRadiusDip;
  bool barSquare;
  Gdiplus::Color bgTopColor;
  Gdiplus::Color bgBottomColor;
  Gdiplus::Color borderColor;
  Gdiplus::REAL borderWidth;
  Gdiplus::Color innerRimColor;
  Gdiplus::Color glossColor;
  Gdiplus::Color ambientTint;
  Gdiplus::Color titleColor;
  Gdiplus::Color subColor;
  Gdiplus::Color trackColor;
  Gdiplus::Color accentColor;
  Gdiplus::Color badgeBgColor;
  Gdiplus::Color badgeBorderColor;
};

static HudThemePalette GetHudThemePalette(HudTheme theme, HudAccent accent) {
  HudThemePalette p = {};
  p.style = HudSurfaceStyle::Rounded;
  p.cornerRadiusDip = 12;
  p.badgeRadiusDip = 9;
  p.barSquare = false;
  p.borderWidth = 1.0f;
  p.innerRimColor = Gdiplus::Color(0, 0, 0, 0);
  p.glossColor = Gdiplus::Color(0, 0, 0, 0);
  p.ambientTint = Gdiplus::Color(0, 0, 0, 0);
  bool light = (theme == HudTheme::Light || theme == HudTheme::Win7Aero ||
                theme == HudTheme::FrostedGlass);

  switch (theme) {
  case HudTheme::Light:
    p.bgTopColor = Gdiplus::Color(250, 252, 253, 255);
    p.bgBottomColor = Gdiplus::Color(246, 243, 246, 250);
    p.borderColor = Gdiplus::Color(58, 0, 0, 0);
    p.titleColor = Gdiplus::Color(255, 20, 24, 33);
    p.subColor = Gdiplus::Color(255, 84, 96, 114);
    p.trackColor = Gdiplus::Color(42, 0, 0, 0);
    break;
  case HudTheme::Win11Mica:
    p.bgTopColor = Gdiplus::Color(246, 36, 41, 52);
    p.bgBottomColor = Gdiplus::Color(246, 26, 30, 39);
    p.borderColor = Gdiplus::Color(68, 255, 255, 255);
    p.innerRimColor = Gdiplus::Color(28, 255, 255, 255);
    p.glossColor = Gdiplus::Color(22, 255, 255, 255);
    p.titleColor = Gdiplus::Color(255, 249, 250, 252);
    p.subColor = Gdiplus::Color(255, 178, 188, 204);
    p.trackColor = Gdiplus::Color(52, 255, 255, 255);
    break;
  case HudTheme::Win10Sharp:
    p.style = HudSurfaceStyle::SharpWin10;
    p.cornerRadiusDip = 0;
    p.badgeRadiusDip = 0;
    p.barSquare = true;
    p.bgTopColor = Gdiplus::Color(252, 31, 31, 31);
    p.bgBottomColor = Gdiplus::Color(252, 31, 31, 31);
    p.borderColor = Gdiplus::Color(255, 68, 68, 68);
    p.titleColor = Gdiplus::Color(255, 255, 255, 255);
    p.subColor = Gdiplus::Color(255, 186, 186, 186);
    p.trackColor = Gdiplus::Color(56, 255, 255, 255);
    break;
  case HudTheme::Win7Aero:
    p.style = HudSurfaceStyle::AeroGlass;
    p.cornerRadiusDip = 8;
    p.badgeRadiusDip = 5;
    p.bgTopColor = Gdiplus::Color(235, 224, 240, 252);
    p.bgBottomColor = Gdiplus::Color(224, 152, 192, 226);
    p.borderColor = Gdiplus::Color(230, 42, 74, 108);
    p.innerRimColor = Gdiplus::Color(210, 255, 255, 255);
    p.glossColor = Gdiplus::Color(145, 255, 255, 255);
    p.titleColor = Gdiplus::Color(255, 10, 24, 44);
    p.subColor = Gdiplus::Color(255, 36, 62, 92);
    p.trackColor = Gdiplus::Color(56, 16, 40, 72);
    break;
  case HudTheme::DarkAcrylic:
    p.style = HudSurfaceStyle::Acrylic;
    p.bgTopColor = Gdiplus::Color(216, 28, 32, 40);
    p.bgBottomColor = Gdiplus::Color(224, 18, 21, 28);
    p.borderColor = Gdiplus::Color(92, 255, 255, 255);
    p.innerRimColor = Gdiplus::Color(32, 255, 255, 255);
    p.glossColor = Gdiplus::Color(24, 255, 255, 255);
    p.titleColor = Gdiplus::Color(255, 246, 249, 255);
    p.subColor = Gdiplus::Color(255, 174, 186, 204);
    p.trackColor = Gdiplus::Color(54, 255, 255, 255);
    break;
  case HudTheme::FrostedGlass:
    p.style = HudSurfaceStyle::Frosted;
    p.cornerRadiusDip = 13;
    p.bgTopColor = Gdiplus::Color(218, 240, 248, 255);
    p.bgBottomColor = Gdiplus::Color(208, 216, 232, 248);
    p.borderColor = Gdiplus::Color(120, 120, 160, 200);
    p.innerRimColor = Gdiplus::Color(195, 255, 255, 255);
    p.glossColor = Gdiplus::Color(95, 255, 255, 255);
    p.titleColor = Gdiplus::Color(255, 18, 28, 44);
    p.subColor = Gdiplus::Color(255, 62, 82, 110);
    p.trackColor = Gdiplus::Color(48, 20, 40, 70);
    break;
  case HudTheme::SmokedGlass:
    p.style = HudSurfaceStyle::Frosted;
    p.cornerRadiusDip = 14;
    p.bgTopColor = Gdiplus::Color(188, 12, 15, 22);
    p.bgBottomColor = Gdiplus::Color(198, 6, 8, 14);
    p.borderColor = Gdiplus::Color(86, 255, 255, 255);
    p.innerRimColor = Gdiplus::Color(64, 255, 255, 255);
    p.glossColor = Gdiplus::Color(36, 255, 255, 255);
    p.titleColor = Gdiplus::Color(255, 255, 255, 255);
    p.subColor = Gdiplus::Color(255, 188, 198, 214);
    p.trackColor = Gdiplus::Color(58, 255, 255, 255);
    break;
  case HudTheme::Midnight:
    p.bgTopColor = Gdiplus::Color(248, 17, 26, 48);
    p.bgBottomColor = Gdiplus::Color(248, 12, 18, 34);
    p.borderColor = Gdiplus::Color(86, 96, 165, 250);
    p.titleColor = Gdiplus::Color(255, 248, 250, 252);
    p.subColor = Gdiplus::Color(255, 165, 184, 210);
    p.trackColor = Gdiplus::Color(48, 148, 163, 184);
    break;
  case HudTheme::HighContrast:
    p.bgTopColor = Gdiplus::Color(255, 0, 0, 0);
    p.bgBottomColor = Gdiplus::Color(255, 0, 0, 0);
    p.borderColor = Gdiplus::Color(255, 255, 255, 255);
    p.borderWidth = 2.0f;
    p.titleColor = Gdiplus::Color(255, 255, 255, 255);
    p.subColor = Gdiplus::Color(255, 232, 238, 248);
    p.trackColor = Gdiplus::Color(96, 255, 255, 255);
    break;
  case HudTheme::WinterChristmas:
    p.cornerRadiusDip = 13;
    p.bgTopColor = Gdiplus::Color(248, 11, 38, 28);
    p.bgBottomColor = Gdiplus::Color(248, 7, 24, 18);
    p.borderColor = Gdiplus::Color(200, 246, 196, 83);
    p.borderWidth = 1.3f;
    p.innerRimColor = Gdiplus::Color(52, 255, 248, 232);
    p.glossColor = Gdiplus::Color(30, 255, 235, 195);
    p.titleColor = Gdiplus::Color(255, 248, 252, 250);
    p.subColor = Gdiplus::Color(255, 192, 224, 210);
    p.trackColor = Gdiplus::Color(56, 246, 196, 83);
    break;
  case HudTheme::Amoled:
    p.cornerRadiusDip = 13;
    p.bgTopColor = Gdiplus::Color(255, 0, 0, 0);
    p.bgBottomColor = Gdiplus::Color(255, 0, 0, 0);
    p.borderColor = Gdiplus::Color(150, 255, 255, 255);
    p.borderWidth = 1.2f;
    p.titleColor = Gdiplus::Color(255, 255, 255, 255);
    p.subColor = Gdiplus::Color(255, 178, 188, 204);
    p.trackColor = Gdiplus::Color(54, 255, 255, 255);
    break;
  case HudTheme::NordPolar:
    p.cornerRadiusDip = 12;
    p.bgTopColor = Gdiplus::Color(246, 46, 52, 64);
    p.bgBottomColor = Gdiplus::Color(246, 36, 41, 51);
    p.borderColor = Gdiplus::Color(125, 136, 192, 208);
    p.innerRimColor = Gdiplus::Color(34, 216, 222, 233);
    p.titleColor = Gdiplus::Color(255, 236, 239, 244);
    p.subColor = Gdiplus::Color(255, 180, 196, 216);
    p.trackColor = Gdiplus::Color(56, 136, 192, 208);
    break;
  case HudTheme::CyberNeon:
    p.cornerRadiusDip = 8;
    p.badgeRadiusDip = 6;
    p.bgTopColor = Gdiplus::Color(248, 13, 8, 28);
    p.bgBottomColor = Gdiplus::Color(250, 22, 9, 44);
    p.borderColor = Gdiplus::Color(210, 217, 70, 239);
    p.borderWidth = 1.3f;
    p.innerRimColor = Gdiplus::Color(70, 34, 211, 238);
    p.glossColor = Gdiplus::Color(28, 34, 211, 238);
    p.titleColor = Gdiplus::Color(255, 244, 248, 255);
    p.subColor = Gdiplus::Color(255, 165, 230, 248);
    p.trackColor = Gdiplus::Color(60, 217, 70, 239);
    break;
  case HudTheme::ObsidianCrimson:
    p.cornerRadiusDip = 12;
    p.bgTopColor = Gdiplus::Color(248, 30, 10, 16);
    p.bgBottomColor = Gdiplus::Color(248, 17, 5, 9);
    p.borderColor = Gdiplus::Color(168, 251, 113, 133);
    p.borderWidth = 1.2f;
    p.innerRimColor = Gdiplus::Color(38, 253, 164, 175);
    p.titleColor = Gdiplus::Color(255, 255, 241, 242);
    p.subColor = Gdiplus::Color(255, 244, 186, 198);
    p.trackColor = Gdiplus::Color(56, 251, 113, 133);
    break;
  case HudTheme::WarmDusk:
    p.cornerRadiusDip = 13;
    p.bgTopColor = Gdiplus::Color(248, 34, 21, 13);
    p.bgBottomColor = Gdiplus::Color(248, 21, 12, 7);
    p.borderColor = Gdiplus::Color(175, 245, 158, 11);
    p.borderWidth = 1.2f;
    p.innerRimColor = Gdiplus::Color(38, 253, 230, 138);
    p.glossColor = Gdiplus::Color(24, 251, 191, 36);
    p.titleColor = Gdiplus::Color(255, 255, 251, 235);
    p.subColor = Gdiplus::Color(255, 235, 200, 150);
    p.trackColor = Gdiplus::Color(58, 245, 158, 11);
    break;
  case HudTheme::Dark:
  default:
    p.bgTopColor = Gdiplus::Color(252, 0, 0, 0);
    p.bgBottomColor = Gdiplus::Color(252, 0, 0, 0);
    p.borderColor = Gdiplus::Color(68, 255, 255, 255);
    p.titleColor = Gdiplus::Color(255, 255, 255, 255);
    p.subColor = Gdiplus::Color(255, 166, 176, 192);
    p.trackColor = Gdiplus::Color(46, 255, 255, 255);
    break;
  }

  switch (accent) {
  case HudAccent::DisconnectedRed:
    p.accentColor = light ? Gdiplus::Color(255, 196, 43, 28)
                          : Gdiplus::Color(255, 248, 81, 73);
    p.badgeBgColor = light ? Gdiplus::Color(28, 196, 43, 28)
                           : Gdiplus::Color(34, 248, 81, 73);
    p.badgeBorderColor = light ? Gdiplus::Color(86, 196, 43, 28)
                               : Gdiplus::Color(96, 248, 81, 73);
    break;
  case HudAccent::LimitAmber:
    p.accentColor = light ? Gdiplus::Color(255, 198, 125, 0)
                          : Gdiplus::Color(255, 255, 185, 0);
    p.badgeBgColor = light ? Gdiplus::Color(30, 198, 125, 0)
                           : Gdiplus::Color(34, 255, 185, 0);
    p.badgeBorderColor = light ? Gdiplus::Color(90, 198, 125, 0)
                               : Gdiplus::Color(96, 255, 185, 0);
    break;
  case HudAccent::SwitchGuardBlue:
    p.accentColor = light ? Gdiplus::Color(255, 0, 120, 212)
                          : Gdiplus::Color(255, 76, 194, 255);
    p.badgeBgColor = light ? Gdiplus::Color(26, 0, 120, 212)
                           : Gdiplus::Color(34, 76, 194, 255);
    p.badgeBorderColor = light ? Gdiplus::Color(84, 0, 120, 212)
                               : Gdiplus::Color(92, 76, 194, 255);
    break;
  case HudAccent::ConnectedGreen:
  default:
    p.accentColor = light ? Gdiplus::Color(255, 16, 124, 16)
                          : Gdiplus::Color(255, 63, 185, 80);
    p.badgeBgColor = light ? Gdiplus::Color(28, 16, 124, 16)
                           : Gdiplus::Color(34, 63, 185, 80);
    p.badgeBorderColor = light ? Gdiplus::Color(86, 16, 124, 16)
                               : Gdiplus::Color(96, 63, 185, 80);
    break;
  }

  if (theme == HudTheme::Win11Mica || theme == HudTheme::DarkAcrylic) {
    p.ambientTint = Gdiplus::Color(28, p.accentColor.GetR(),
                                   p.accentColor.GetG(), p.accentColor.GetB());
  } else if (theme == HudTheme::Amoled) {
    p.borderColor = Gdiplus::Color(150, p.accentColor.GetR(),
                                   p.accentColor.GetG(), p.accentColor.GetB());
    p.ambientTint = Gdiplus::Color(20, p.accentColor.GetR(),
                                   p.accentColor.GetG(), p.accentColor.GetB());
  }

  return p;
}

static HBITMAP RenderHudPillBitmap(HWND hwnd, const HudToastPayload &payload,
                                   float animProgress, float wavePhase,
                                   SIZE *outSize, POINT *outPos) {
  HDC screenDC = GetDC(NULL);
  int dpi = GetEffectiveWindowDpi(hwnd);

  int width = MulDiv(364, dpi, 96);
  int height = MulDiv(74, dpi, 96);

  *outSize = {width, height};
  *outPos = ComputeHudPos(payload.corner, width, height, dpi);

  BITMAPINFO bi = {};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = width;
  bi.bmiHeader.biHeight = -height;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;

  void *bits = NULL;
  HBITMAP hBmp =
      CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
  if (!hBmp || !bits) {
    if (screenDC) {
      ReleaseDC(NULL, screenDC);
    }
    return NULL;
  }

  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, hBmp);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }

  {
    Gdiplus::Graphics g(memDC);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));

    HudThemePalette pal = GetHudThemePalette(payload.theme, payload.accent);

    Gdiplus::REAL radius = (Gdiplus::REAL)MulDiv(pal.cornerRadiusDip, dpi, 96);
    Gdiplus::REAL cardInset = pal.borderWidth * 0.5f + 0.5f;
    Gdiplus::REAL cardW = (Gdiplus::REAL)width - cardInset * 2.0f;
    Gdiplus::REAL cardH = (Gdiplus::REAL)height - cardInset * 2.0f;
    Gdiplus::GraphicsPath cardPath;
    AddRoundedRectPath(cardPath, cardInset, cardInset, cardW, cardH, radius);

    Gdiplus::LinearGradientBrush bgBrush(
        Gdiplus::PointF(0.0f, cardInset),
        Gdiplus::PointF(0.0f, cardInset + cardH), pal.bgTopColor,
        pal.bgBottomColor);
    g.FillPath(&bgBrush, &cardPath);

    Gdiplus::GraphicsState savedClip = g.Save();
    g.SetClip(&cardPath);

    if (pal.ambientTint.GetA() > 0) {
      Gdiplus::LinearGradientBrush glowBrush(
          Gdiplus::PointF(cardInset, 0.0f),
          Gdiplus::PointF(cardInset + cardW * 0.48f, 0.0f), pal.ambientTint,
          Gdiplus::Color(0, pal.ambientTint.GetR(), pal.ambientTint.GetG(),
                         pal.ambientTint.GetB()));
      g.FillRectangle(&glowBrush, cardInset, cardInset, cardW * 0.5f, cardH);
    }

    if (pal.glossColor.GetA() > 0) {
      if (pal.style == HudSurfaceStyle::AeroGlass) {
        // Signature Windows 7 Aero glossy diagonal upper reflection band
        Gdiplus::PointF glossPts[4] = {
            {cardInset, cardInset},
            {cardInset + cardW, cardInset},
            {cardInset + cardW, cardInset + cardH * 0.36f},
            {cardInset, cardInset + cardH * 0.52f},
        };
        Gdiplus::LinearGradientBrush shineBrush(
            Gdiplus::PointF(0.0f, cardInset),
            Gdiplus::PointF(0.0f, cardInset + cardH * 0.52f), pal.glossColor,
            Gdiplus::Color(18, 255, 255, 255));
        g.FillPolygon(&shineBrush, glossPts, 4);
      } else {
        Gdiplus::LinearGradientBrush sheenBrush(
            Gdiplus::PointF(0.0f, cardInset),
            Gdiplus::PointF(0.0f, cardInset + cardH * 0.45f), pal.glossColor,
            Gdiplus::Color(0, 255, 255, 255));
        g.FillRectangle(&sheenBrush, cardInset, cardInset, cardW,
                        cardH * 0.45f);
      }
    }

    if (payload.theme == HudTheme::WinterChristmas) {
      // Subtle falling winter snow dots and warm gold sparkles
      static constexpr float kSnowX[10] = {0.08f, 0.17f, 0.27f, 0.38f, 0.49f,
                                           0.59f, 0.68f, 0.77f, 0.88f, 0.94f};
      static constexpr float kSnowY[10] = {0.20f, 0.74f, 0.34f, 0.80f, 0.24f,
                                           0.66f, 0.18f, 0.76f, 0.30f, 0.64f};
      for (int s = 0; s < 10; s++) {
        float driftX = sinf(wavePhase * 0.6f + (float)s * 1.3f) *
                       (float)MulDiv(3, dpi, 96);
        float driftY = fmodf(kSnowY[s] + wavePhase * 0.04f, 1.0f);
        Gdiplus::REAL sx = cardInset + cardW * kSnowX[s] + driftX;
        Gdiplus::REAL sy = cardInset + cardH * driftY;
        Gdiplus::REAL sr =
            (Gdiplus::REAL)MulDiv((s % 3 == 0) ? 2 : 1, dpi, 96) + 0.6f;
        Gdiplus::Color snowCol = (s % 4 == 0)
                                     ? Gdiplus::Color(110, 246, 196, 83)
                                     : Gdiplus::Color(115, 255, 255, 255);
        Gdiplus::SolidBrush snowBrush(snowCol);
        g.FillEllipse(&snowBrush, sx - sr, sy - sr, sr * 2.0f, sr * 2.0f);
      }
    }

    g.Restore(savedClip);

    if (pal.innerRimColor.GetA() > 0) {
      Gdiplus::GraphicsPath innerPath;
      Gdiplus::REAL rimOff = cardInset + 1.1f;
      AddRoundedRectPath(
          innerPath, rimOff, rimOff, (Gdiplus::REAL)width - rimOff * 2.0f,
          (Gdiplus::REAL)height - rimOff * 2.0f, std::max(1.0f, radius - 1.0f));
      Gdiplus::Pen rimPen(pal.innerRimColor, 1.0f);
      g.DrawPath(&rimPen, &innerPath);
    }

    Gdiplus::Pen borderPen(pal.borderColor, pal.borderWidth);
    g.DrawPath(&borderPen, &cardPath);

    // Accent bar on left edge
    Gdiplus::REAL barX = (Gdiplus::REAL)MulDiv(11, dpi, 96);
    Gdiplus::REAL barY = (Gdiplus::REAL)MulDiv(14, dpi, 96);
    Gdiplus::REAL barW = (Gdiplus::REAL)MulDiv(4, dpi, 96);
    Gdiplus::REAL barH = (Gdiplus::REAL)(height - MulDiv(28, dpi, 96));
    Gdiplus::SolidBrush accentBrush(pal.accentColor);
    if (pal.barSquare) {
      g.FillRectangle(&accentBrush, barX, barY, barW, barH);
    } else {
      Gdiplus::GraphicsPath barPath;
      AddRoundedRectPath(barPath, barX, barY, barW, barH, barW / 2.0f);
      g.FillPath(&accentBrush, &barPath);
    }

    // Right-side prominent volume % / status hero badge
    Gdiplus::REAL badgeW = (Gdiplus::REAL)MulDiv(84, dpi, 96);
    Gdiplus::REAL badgeH = (Gdiplus::REAL)MulDiv(50, dpi, 96);
    Gdiplus::REAL badgeX =
        (Gdiplus::REAL)(width - MulDiv(12, dpi, 96)) - badgeW;
    Gdiplus::REAL badgeY = (Gdiplus::REAL)(height - badgeH) / 2.0f;
    Gdiplus::REAL badgeRadius = (Gdiplus::REAL)MulDiv(pal.badgeRadiusDip, dpi, 96);

    Gdiplus::GraphicsPath badgePath;
    AddRoundedRectPath(badgePath, badgeX, badgeY, badgeW, badgeH, badgeRadius);
    Gdiplus::SolidBrush badgeBgBrush(pal.badgeBgColor);
    g.FillPath(&badgeBgBrush, &badgePath);
    Gdiplus::Pen badgeBorderPen(pal.badgeBorderColor, 1.0f);
    g.DrawPath(&badgeBorderPen, &badgePath);

    Gdiplus::FontFamily fontFamily(L"Segoe UI");
    Gdiplus::StringFormat badgeFmt;
    badgeFmt.SetAlignment(Gdiplus::StringAlignmentCenter);
    badgeFmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    badgeFmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

    if (payload.volumePercent >= 0) {
      float pClamp = std::clamp(animProgress, 0.0f, 1.0f);
      float invP = 1.0f - pClamp;
      float easedFill = 1.0f - invP * invP * invP;
      float animPctF =
          payload.coolAnimation ? ((float)payload.volumePercent * easedFill)
                                : (float)payload.volumePercent;
      int pct = (pClamp >= 0.999f || !payload.coolAnimation)
                    ? std::clamp(payload.volumePercent, 0, 100)
                    : std::clamp((int)std::lround(animPctF), 0, 100);
      std::wstring pctText = std::to_wstring(pct) + L"%";

      Gdiplus::Font pctFont(&fontFamily, (Gdiplus::REAL)dpi * 14.0f / 72.0f,
                            Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
      Gdiplus::SolidBrush pctBrush(pal.titleColor);
      Gdiplus::RectF pctRect(badgeX + (Gdiplus::REAL)MulDiv(2, dpi, 96),
                             badgeY + (Gdiplus::REAL)MulDiv(5, dpi, 96),
                             badgeW - (Gdiplus::REAL)MulDiv(4, dpi, 96),
                             (Gdiplus::REAL)MulDiv(26, dpi, 96));
      g.DrawString(pctText.c_str(), -1, &pctFont, pctRect, &badgeFmt, &pctBrush);

      // Micro level bar inside the volume badge
      Gdiplus::REAL meterX = badgeX + (Gdiplus::REAL)MulDiv(10, dpi, 96);
      Gdiplus::REAL meterY =
          badgeY + badgeH - (Gdiplus::REAL)MulDiv(12, dpi, 96);
      Gdiplus::REAL meterW = badgeW - (Gdiplus::REAL)MulDiv(20, dpi, 96);
      Gdiplus::REAL meterH = (Gdiplus::REAL)MulDiv(4, dpi, 96);
      Gdiplus::GraphicsPath trackPath;
      AddRoundedRectPath(trackPath, meterX, meterY, meterW, meterH,
                         meterH / 2.0f);
      Gdiplus::SolidBrush trackBrush(pal.trackColor);
      g.FillPath(&trackBrush, &trackPath);

      if (animPctF > 0.2f) {
        Gdiplus::REAL fillW = std::clamp<Gdiplus::REAL>(
            meterW * (animPctF / 100.0f), meterH, meterW);
        Gdiplus::GraphicsPath fillPath;
        AddRoundedRectPath(fillPath, meterX, meterY, fillW, meterH,
                           meterH / 2.0f);
        g.FillPath(&accentBrush, &fillPath);
      }
    } else {
      Gdiplus::Font statusFont(&fontFamily, (Gdiplus::REAL)dpi * 11.0f / 72.0f,
                               Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
      Gdiplus::RectF statusRect(badgeX, badgeY, badgeW, badgeH);
      g.DrawString(payload.badgeText.c_str(), -1, &statusFont, statusRect,
                   &badgeFmt, &accentBrush);
    }

    // Compact 4-bar acoustic soundwave beside the badge when coolAnimation is on
    bool drawEq = (payload.coolAnimation && payload.volumePercent >= 0);
    Gdiplus::REAL textX = (Gdiplus::REAL)MulDiv(25, dpi, 96);
    Gdiplus::REAL eqReserve = drawEq ? (Gdiplus::REAL)MulDiv(26, dpi, 96) : 0.0f;
    Gdiplus::REAL textW =
        badgeX - eqReserve - textX - (Gdiplus::REAL)MulDiv(10, dpi, 96);

    if (drawEq) {
      Gdiplus::REAL eqStartX = badgeX - (Gdiplus::REAL)MulDiv(26, dpi, 96);
      Gdiplus::REAL barGap = (Gdiplus::REAL)MulDiv(5, dpi, 96);
      Gdiplus::REAL eqBarW = (Gdiplus::REAL)MulDiv(3, dpi, 96);
      Gdiplus::REAL maxEqH = (Gdiplus::REAL)MulDiv(24, dpi, 96);
      Gdiplus::REAL minEqH = (Gdiplus::REAL)MulDiv(7, dpi, 96);
      Gdiplus::REAL cy = (Gdiplus::REAL)height * 0.5f;
      float activity = (animProgress < 0.999f) ? 1.0f : 0.25f;
      static const float kRestProfile[4] = {0.38f, 0.78f, 0.58f, 0.30f};
      Gdiplus::SolidBrush eqBrush(Gdiplus::Color(
          195, pal.accentColor.GetR(), pal.accentColor.GetG(),
          pal.accentColor.GetB()));

      for (int i = 0; i < 4; i++) {
        float wave =
            0.5f + 0.5f * sinf(wavePhase + (float)i * 1.25f);
        float factor =
            kRestProfile[i] * (1.0f - activity) + wave * activity;
        Gdiplus::REAL bh = minEqH + (maxEqH - minEqH) * factor;
        Gdiplus::REAL bx = eqStartX + (Gdiplus::REAL)i * barGap;
        Gdiplus::REAL by = cy - bh * 0.5f;
        Gdiplus::GraphicsPath eqPath;
        AddRoundedRectPath(eqPath, bx, by, eqBarW, bh, eqBarW * 0.5f);
        g.FillPath(&eqBrush, &eqPath);
      }
    }

    Gdiplus::Font titlePtFont(&fontFamily, (Gdiplus::REAL)dpi * 10.2f / 72.0f,
                              Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    Gdiplus::Font subPtFont(&fontFamily, (Gdiplus::REAL)dpi * 8.8f / 72.0f,
                            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

    Gdiplus::StringFormat fmt;
    fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
    fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

    Gdiplus::SolidBrush titleBrush(pal.titleColor);
    Gdiplus::SolidBrush subBrush(pal.subColor);

    Gdiplus::RectF titleRect(textX, (Gdiplus::REAL)MulDiv(14, dpi, 96), textW,
                             (Gdiplus::REAL)MulDiv(22, dpi, 96));
    Gdiplus::RectF subRect(textX, (Gdiplus::REAL)MulDiv(39, dpi, 96), textW,
                           (Gdiplus::REAL)MulDiv(20, dpi, 96));

    g.DrawString(payload.title.c_str(), -1, &titlePtFont, titleRect, &fmt,
                 &titleBrush);
    g.DrawString(payload.subtitle.c_str(), -1, &subPtFont, subRect, &fmt,
                 &subBrush);
  }

  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  return hBmp;
}

static void ApplyHudFrame(HWND hwnd, HudWindowState *state, BYTE alpha,
                          int offsetY = 0) {
  if (!state || !state->hBitmap) {
    return;
  }

  HDC screenDC = GetDC(NULL);
  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, state->hBitmap);

  POINT ptSrc = {0, 0};
  POINT ptDst = {state->dstPos.x, state->dstPos.y + offsetY};
  BLENDFUNCTION bf = {};
  bf.BlendOp = AC_SRC_OVER;
  bf.SourceConstantAlpha = alpha;
  bf.AlphaFormat = AC_SRC_ALPHA;

  UpdateLayeredWindow(hwnd, screenDC, &ptDst, &state->bmpSize, memDC, &ptSrc, 0,
                      &bf, ULW_ALPHA);

  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }
}

static void ApplyCrossfadeHudFrame(HWND hwnd, HudWindowState *state, float t,
                                   BYTE overallAlpha) {
  if (!state || !state->hBitmap) {
    return;
  }
  if (!state->prevBitmap) {
    ApplyHudFrame(hwnd, state, overallAlpha, 0);
    return;
  }

  DIBSECTION dsPrev = {};
  DIBSECTION dsNext = {};
  if (GetObjectW(state->prevBitmap, sizeof(DIBSECTION), &dsPrev) !=
          sizeof(DIBSECTION) ||
      GetObjectW(state->hBitmap, sizeof(DIBSECTION), &dsNext) !=
          sizeof(DIBSECTION) ||
      !dsPrev.dsBm.bmBits || !dsNext.dsBm.bmBits ||
      dsPrev.dsBm.bmWidth != state->bmpSize.cx ||
      dsPrev.dsBm.bmHeight != state->bmpSize.cy ||
      dsNext.dsBm.bmWidth != state->bmpSize.cx ||
      dsNext.dsBm.bmHeight != state->bmpSize.cy) {
    ApplyHudFrame(hwnd, state, overallAlpha, 0);
    return;
  }

  if (!state->morphBitmap || state->morphSize.cx != state->bmpSize.cx ||
      state->morphSize.cy != state->bmpSize.cy || !state->morphBits) {
    if (state->morphBitmap) {
      DeleteObject(state->morphBitmap);
      state->morphBitmap = NULL;
      state->morphBits = NULL;
    }
    HDC screenDC = GetDC(NULL);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = state->bmpSize.cx;
    bi.bmiHeader.biHeight = -state->bmpSize.cy;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    state->morphBitmap = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS,
                                          &state->morphBits, NULL, 0);
    state->morphSize = state->morphBitmap ? state->bmpSize : SIZE{0, 0};
    if (screenDC) {
      ReleaseDC(NULL, screenDC);
    }
  }

  if (!state->morphBitmap || !state->morphBits) {
    ApplyHudFrame(hwnd, state, overallAlpha, 0);
    return;
  }

  int f256 = std::clamp((int)std::lround(t * 256.0f), 0, 256);
  int inv256 = 256 - f256;
  const BYTE *srcA = (const BYTE *)dsPrev.dsBm.bmBits;
  const BYTE *srcB = (const BYTE *)dsNext.dsBm.bmBits;
  BYTE *dst = (BYTE *)state->morphBits;
  size_t totalBytes =
      (size_t)state->bmpSize.cx * (size_t)state->bmpSize.cy * 4ULL;
  for (size_t i = 0; i < totalBytes; i++) {
    dst[i] = (BYTE)(((int)srcA[i] * inv256 + (int)srcB[i] * f256) >> 8);
  }

  HDC screenDC = GetDC(NULL);
  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, state->morphBitmap);
  POINT ptSrc = {0, 0};
  POINT ptDst = {state->dstPos.x, state->dstPos.y};
  BLENDFUNCTION bf = {};
  bf.BlendOp = AC_SRC_OVER;
  bf.SourceConstantAlpha = overallAlpha;
  bf.AlphaFormat = AC_SRC_ALPHA;
  UpdateLayeredWindow(hwnd, screenDC, &ptDst, &state->bmpSize, memDC, &ptSrc, 0,
                      &bf, ULW_ALPHA);
  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }
}

static int ComputeHudSlideOffset(const HudWindowState *state, ULONGLONG elapsed,
                                 bool entering) {
  if (!state || !state->activePayload.coolAnimation) {
    return 0;
  }
  int dirY = (state->activePayload.corner == HudCorner::TopLeft ||
              state->activePayload.corner == HudCorner::TopRight)
                 ? -1
                 : 1;
  int dpi = state->dpi > 0 ? state->dpi : 96;
  if (entering) {
    float t = std::clamp((float)elapsed / 240.0f, 0.0f, 1.0f);
    float inv = 1.0f - t;
    float ease = 1.0f - inv * inv * inv;
    return (int)std::lround((1.0f - ease) * (float)MulDiv(16, dpi, 96)) * dirY;
  }
  float t = std::clamp((float)elapsed / 260.0f, 0.0f, 1.0f);
  float ease = t * t;
  return (int)std::lround(ease * (float)MulDiv(8, dpi, 96)) * dirY;
}

static void StartHudToastDisplay(HWND hwnd, HudWindowState *state,
                                 const HudToastPayload &payload) {
  if (!state) {
    return;
  }
  KillTimer(hwnd, kHudAnimTimerId);
  if (state->prevBitmap) {
    DeleteObject(state->prevBitmap);
    state->prevBitmap = NULL;
  }
  if (state->hBitmap) {
    DeleteObject(state->hBitmap);
    state->hBitmap = NULL;
  }
  state->activePayload = payload;
  state->dpi = GetEffectiveWindowDpi(hwnd);
  float initProg =
      (payload.coolAnimation && payload.volumePercent >= 0) ? 0.05f : 1.0f;
  state->hBitmap = RenderHudPillBitmap(hwnd, payload, initProg, 0.0f,
                                       &state->bmpSize, &state->dstPos);
  state->holdMs = std::clamp(payload.durationMs, 500, 5000);
  if (state->hBitmap) {
    state->phase = 1;
    state->phaseStartTick = GetTickCount64();
    int initOff = ComputeHudSlideOffset(state, 0, true);
    ApplyHudFrame(hwnd, state, 25, initOff);
    SetWindowPos(hwnd, HWND_TOPMOST, state->dstPos.x, state->dstPos.y + initOff,
                 state->bmpSize.cx, state->bmpSize.cy,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(hwnd, kHudAnimTimerId, 16, NULL);
  } else {
    state->phase = 0;
  }
}

static void StartHudMorphDisplay(HWND hwnd, HudWindowState *state,
                                 const HudToastPayload &payload) {
  if (!state || !state->hBitmap) {
    StartHudToastDisplay(hwnd, state, payload);
    return;
  }
  KillTimer(hwnd, kHudAnimTimerId);
  if (state->prevBitmap) {
    DeleteObject(state->prevBitmap);
    state->prevBitmap = NULL;
  }
  state->prevBitmap = state->hBitmap;
  state->hBitmap = NULL;

  state->activePayload = payload;
  state->dpi = GetEffectiveWindowDpi(hwnd);
  float initProg =
      (payload.coolAnimation && payload.volumePercent >= 0) ? 0.15f : 1.0f;
  state->hBitmap = RenderHudPillBitmap(hwnd, payload, initProg, 0.0f,
                                       &state->bmpSize, &state->dstPos);
  state->holdMs = std::clamp(payload.durationMs, 500, 5000);
  if (state->hBitmap) {
    state->phase = 4;
    state->phaseStartTick = GetTickCount64();
    ApplyCrossfadeHudFrame(hwnd, state, 0.05f, 255);
    SetWindowPos(hwnd, HWND_TOPMOST, state->dstPos.x, state->dstPos.y,
                 state->bmpSize.cx, state->bmpSize.cy,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(hwnd, kHudAnimTimerId, 16, NULL);
  } else {
    if (state->prevBitmap) {
      DeleteObject(state->prevBitmap);
      state->prevBitmap = NULL;
    }
    state->phase = 0;
  }
}

static bool IsSameHudPayload(const HudToastPayload &a,
                             const HudToastPayload &b) {
  return a.title == b.title && a.subtitle == b.subtitle &&
         a.badgeText == b.badgeText && a.accent == b.accent;
}

static LRESULT CALLBACK HudWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                   LPARAM lParam) {
  HudWindowState *state =
      (HudWindowState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

  switch (msg) {
  case WM_CREATE: {
    state = new HudWindowState{};
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)state);
    return 0;
  }

  case WM_APP_SHOW_HUD: {
    HudToastPayload *payload = (HudToastPayload *)lParam;
    if (!payload) {
      return 0;
    }

    if (state) {
      if (state->phase == 0) {
        StartHudToastDisplay(hwnd, state, *payload);
      } else if (state->phase == 3 && state->queue.empty()) {
        // Recover smoothly from fade-out without hiding/re-sliding
        StartHudMorphDisplay(hwnd, state, *payload);
      } else {
        bool duplicate = false;
        if (state->queue.empty()) {
          duplicate = IsSameHudPayload(state->activePayload, *payload);
        } else {
          duplicate = IsSameHudPayload(state->queue.back(), *payload);
        }
        if (!duplicate && state->queue.size() < 5) {
          state->queue.push_back(*payload);
          if (state->phase == 2 && !state->queue.empty()) {
            ULONGLONG held = GetTickCount64() - state->holdStartTick;
            const ULONGLONG kMultiSlotMs = 480ULL;
            if (held >= kMultiSlotMs) {
              HudToastPayload nextPayload = state->queue.front();
              state->queue.pop_front();
              StartHudMorphDisplay(hwnd, state, nextPayload);
            } else {
              KillTimer(hwnd, kHudAnimTimerId);
              SetTimer(hwnd, kHudAnimTimerId,
                       (UINT)std::max<ULONGLONG>(16ULL, kMultiSlotMs - held),
                       NULL);
            }
          }
        }
      }
    }
    delete payload;
    return 0;
  }

  case WM_TIMER: {
    if (wParam != kHudAnimTimerId || !state || state->phase == 0) {
      return 0;
    }

    ULONGLONG elapsed = GetTickCount64() - state->phaseStartTick;
    ULONGLONG inDur = state->activePayload.coolAnimation ? 380ULL : 150ULL;
    ULONGLONG outDur = state->activePayload.coolAnimation ? 260ULL : 250ULL;
    ULONGLONG morphDur = 160ULL;
    bool animVolSweep =
        state->activePayload.coolAnimation && state->activePayload.volumePercent >= 0;
    if (state->phase == 1) {
      // Fade/slide/sweep in, then switch to a static one-shot hold timer
      if (elapsed >= inDur) {
        KillTimer(hwnd, kHudAnimTimerId);
        if (animVolSweep) {
          HBITMAP settledBmp = RenderHudPillBitmap(
              hwnd, state->activePayload, 1.0f, 0.0f, &state->bmpSize,
              &state->dstPos);
          if (settledBmp) {
            if (state->hBitmap) {
              DeleteObject(state->hBitmap);
            }
            state->hBitmap = settledBmp;
          }
        }
        ApplyHudFrame(hwnd, state, 255, 0);
        state->phase = 2;
        state->holdStartTick = GetTickCount64();
        UINT nextHold =
            state->queue.empty() ? (UINT)state->holdMs : 480U;
        SetTimer(hwnd, kHudAnimTimerId, nextHold, NULL);
      } else {
        float t = std::clamp((float)elapsed / (float)inDur, 0.0f, 1.0f);
        float alphaT = std::clamp((float)elapsed / 220.0f, 0.0f, 1.0f);
        float ease =
            state->activePayload.coolAnimation ? (1.0f - powf(1.0f - alphaT, 3.0f))
                                               : alphaT;
        if (animVolSweep) {
          HBITMAP frameBmp = RenderHudPillBitmap(
              hwnd, state->activePayload, t, (float)elapsed * 0.018f,
              &state->bmpSize, &state->dstPos);
          if (frameBmp) {
            if (state->hBitmap) {
              DeleteObject(state->hBitmap);
            }
            state->hBitmap = frameBmp;
          }
        }
        BYTE a = (BYTE)std::clamp((int)std::lround(ease * 255.0f), 25, 255);
        ApplyHudFrame(hwnd, state, a,
                      ComputeHudSlideOffset(state, elapsed, true));
      }
    } else if (state->phase == 2) {
      KillTimer(hwnd, kHudAnimTimerId);
      if (!state->queue.empty()) {
        HudToastPayload nextPayload = state->queue.front();
        state->queue.pop_front();
        StartHudMorphDisplay(hwnd, state, nextPayload);
      } else {
        state->phase = 3;
        state->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, kHudAnimTimerId, 16, NULL);
      }
    } else if (state->phase == 4) {
      if (elapsed >= morphDur) {
        KillTimer(hwnd, kHudAnimTimerId);
        if (state->prevBitmap) {
          DeleteObject(state->prevBitmap);
          state->prevBitmap = NULL;
        }
        if (animVolSweep) {
          HBITMAP settledBmp = RenderHudPillBitmap(
              hwnd, state->activePayload, 1.0f, 0.0f, &state->bmpSize,
              &state->dstPos);
          if (settledBmp) {
            if (state->hBitmap) {
              DeleteObject(state->hBitmap);
            }
            state->hBitmap = settledBmp;
          }
        }
        ApplyHudFrame(hwnd, state, 255, 0);
        state->phase = 2;
        state->holdStartTick = GetTickCount64();
        UINT nextHold =
            state->queue.empty() ? (UINT)state->holdMs : 480U;
        SetTimer(hwnd, kHudAnimTimerId, nextHold, NULL);
      } else {
        float t = std::clamp((float)elapsed / (float)morphDur, 0.0f, 1.0f);
        float ease = 1.0f - powf(1.0f - t, 3.0f);
        if (animVolSweep) {
          HBITMAP frameBmp = RenderHudPillBitmap(
              hwnd, state->activePayload, ease, (float)elapsed * 0.018f,
              &state->bmpSize, &state->dstPos);
          if (frameBmp) {
            if (state->hBitmap) {
              DeleteObject(state->hBitmap);
            }
            state->hBitmap = frameBmp;
          }
        }
        ApplyCrossfadeHudFrame(hwnd, state, ease, 255);
      }
    } else if (state->phase == 3) {
      if (elapsed >= outDur) {
        KillTimer(hwnd, kHudAnimTimerId);
        if (!state->queue.empty()) {
          HudToastPayload nextPayload = state->queue.front();
          state->queue.pop_front();
          StartHudToastDisplay(hwnd, state, nextPayload);
        } else {
          ShowWindow(hwnd, SW_HIDE);
          state->phase = 0;
        }
      } else {
        BYTE a = (BYTE)std::clamp(255 - (int)(elapsed * 255 / outDur), 0, 255);
        ApplyHudFrame(hwnd, state, a,
                      ComputeHudSlideOffset(state, elapsed, false));
      }
    }
    return 0;
  }

  case WM_CLOSE:
    KillTimer(hwnd, kHudAnimTimerId);
    DestroyWindow(hwnd);
    return 0;

  case WM_DESTROY:
    if (state) {
      if (state->hBitmap) {
        DeleteObject(state->hBitmap);
        state->hBitmap = NULL;
      }
      if (state->prevBitmap) {
        DeleteObject(state->prevBitmap);
        state->prevBitmap = NULL;
      }
      if (state->morphBitmap) {
        DeleteObject(state->morphBitmap);
        state->morphBitmap = NULL;
        state->morphBits = NULL;
      }
      delete state;
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
    }
    PostQuitMessage(0);
    return 0;

  default:
    return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
}

struct TaskbarWaveState {
  TaskbarWavePayload payload;
  RECT bounds;
  int dpi;
  ULONGLONG startTick;
  bool active;
};

static RECT ComputeTaskbarWaveBounds(int dpi) {
  POINT ptOrigin = {0, 0};
  HMONITOR hMon = MonitorFromPoint(ptOrigin, MONITOR_DEFAULTTOPRIMARY);
  MONITORINFO mi = {};
  mi.cbSize = sizeof(mi);
  if (!GetMonitorInfoW(hMon, &mi)) {
    mi.rcMonitor = {0, 0, 1920, 1080};
    mi.rcWork = {0, 0, 1920, 1032};
  }

  int monLeft = (int)mi.rcMonitor.left;
  int monRight = (int)mi.rcMonitor.right;
  int monBottom = (int)mi.rcMonitor.bottom;
  int midY = (int)(mi.rcMonitor.top + mi.rcMonitor.bottom) / 2;
  int stripH = MulDiv(34, dpi, 96);
  int topY = monBottom - stripH;

  HWND trayHwnd = FindWindowW(L"Shell_TrayWnd", NULL);
  RECT tbRect = {};
  if (trayHwnd && IsWindowVisible(trayHwnd) &&
      GetWindowRect(trayHwnd, &tbRect) && tbRect.left < monRight &&
      tbRect.right > monLeft) {
    int tbVisibleH = (int)std::min(tbRect.bottom, mi.rcMonitor.bottom) -
                     (int)std::max(tbRect.top, mi.rcMonitor.top);
    if (tbVisibleH >= MulDiv(20, dpi, 96) && tbRect.top > midY &&
        tbRect.top < monBottom - MulDiv(12, dpi, 96)) {
      topY = (int)tbRect.top;
      stripH = std::clamp(tbVisibleH, MulDiv(40, dpi, 96), MulDiv(72, dpi, 96));
    }
  } else if (mi.rcWork.bottom < mi.rcMonitor.bottom &&
             mi.rcWork.bottom > midY) {
    int workGap = (int)(mi.rcMonitor.bottom - mi.rcWork.bottom);
    topY = (int)mi.rcWork.bottom;
    stripH = std::clamp(workGap, MulDiv(40, dpi, 96), MulDiv(72, dpi, 96));
  }

  return {monLeft, topY, monRight, topY + stripH};
}

struct WaveRenderContext {
  int w;
  int h;
  int dpi;
  float waveW;
  float wavePhase;
  float fAlpha;
  bool isClamped;
};

static BYTE ScaleWaveAlpha(float baseAlpha, float fAlpha) {
  return (BYTE)std::clamp((int)std::lround(baseAlpha * fAlpha), 0, 255);
}

static void DrawTaskbarLeadingPill(Gdiplus::Graphics &g,
                                   const WaveRenderContext &ctx,
                                   int displayPct,
                                   const std::wstring &deviceName,
                                   Gdiplus::Color bgBase,
                                   Gdiplus::Color rimBase) {
  Gdiplus::REAL pillW = (Gdiplus::REAL)MulDiv(174, ctx.dpi, 96);
  Gdiplus::REAL pillH =
      std::min<Gdiplus::REAL>((Gdiplus::REAL)MulDiv(26, ctx.dpi, 96),
                              (Gdiplus::REAL)ctx.h - (Gdiplus::REAL)MulDiv(6, ctx.dpi, 96));
  Gdiplus::REAL padX = (Gdiplus::REAL)MulDiv(10, ctx.dpi, 96);
  Gdiplus::REAL pillX = std::clamp<Gdiplus::REAL>(
      ctx.waveW - pillW * 0.5f, padX, (Gdiplus::REAL)ctx.w - pillW - padX);
  Gdiplus::REAL pillY = ((Gdiplus::REAL)ctx.h - pillH) * 0.5f;

  Gdiplus::GraphicsPath pillPath;
  AddRoundedRectPath(pillPath, pillX, pillY, pillW, pillH, pillH * 0.5f);

  Gdiplus::SolidBrush pillBg(
      Gdiplus::Color(ScaleWaveAlpha((float)bgBase.GetA(), ctx.fAlpha),
                     bgBase.GetR(), bgBase.GetG(), bgBase.GetB()));
  g.FillPath(&pillBg, &pillPath);
  Gdiplus::Pen pillRim(
      Gdiplus::Color(ScaleWaveAlpha((float)rimBase.GetA(), ctx.fAlpha),
                     rimBase.GetR(), rimBase.GetG(), rimBase.GetB()),
      1.4f);
  g.DrawPath(&pillRim, &pillPath);

  std::wstring pillText =
      std::to_wstring(displayPct) + L"%  \u00B7  " + deviceName;

  Gdiplus::FontFamily fontFamily(L"Segoe UI");
  Gdiplus::Font pillFont(&fontFamily, (Gdiplus::REAL)ctx.dpi * 9.5f / 72.0f,
                         Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
  Gdiplus::SolidBrush textBrush(
      Gdiplus::Color(ScaleWaveAlpha(255.0f, ctx.fAlpha), 245, 250, 255));
  Gdiplus::StringFormat fmt;
  fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
  fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
  fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
  fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

  Gdiplus::RectF textRect(pillX + (Gdiplus::REAL)MulDiv(10, ctx.dpi, 96), pillY,
                          pillW - (Gdiplus::REAL)MulDiv(20, ctx.dpi, 96),
                          pillH);
  g.DrawString(pillText.c_str(), -1, &pillFont, textRect, &fmt, &textBrush);
}

static void RenderLiquidWaveStyle(Gdiplus::Graphics &g,
                                  const WaveRenderContext &ctx) {
  // Subtle dark track across the full bar width so percentage length reads at a glance
  Gdiplus::SolidBrush trackBg(
      Gdiplus::Color(ScaleWaveAlpha(72.0f, ctx.fAlpha), 4, 12, 10));
  g.FillRectangle(&trackBg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  BYTE topA = ScaleWaveAlpha(188.0f, ctx.fAlpha);
  BYTE botA = ScaleWaveAlpha(96.0f, ctx.fAlpha);
  BYTE crestA = ScaleWaveAlpha(240.0f, ctx.fAlpha);
  BYTE foamA = ScaleWaveAlpha(95.0f, ctx.fAlpha);

  Gdiplus::Color waveTop = ctx.isClamped ? Gdiplus::Color(topA, 255, 195, 40)
                                         : Gdiplus::Color(topA, 28, 232, 134);
  Gdiplus::Color waveBot = ctx.isClamped ? Gdiplus::Color(botA, 170, 96, 0)
                                         : Gdiplus::Color(botA, 8, 124, 68);
  Gdiplus::Color crestCol = ctx.isClamped
                                ? Gdiplus::Color(crestA, 255, 240, 165)
                                : Gdiplus::Color(crestA, 175, 255, 218);

  const int steps = 64;
  float baseLineY = (float)ctx.h * 0.30f;
  float amp1 = (float)MulDiv(3, ctx.dpi, 96) + 0.5f;
  float amp2 = (float)MulDiv(2, ctx.dpi, 96);
  float amp3 = (float)MulDiv(1, ctx.dpi, 96);

  std::vector<Gdiplus::PointF> crestPts;
  std::vector<Gdiplus::PointF> foamPts;
  crestPts.reserve(steps + 1);
  foamPts.reserve(steps + 1);
  for (int i = 0; i <= steps; i++) {
    float u = (float)i / (float)steps;
    float px = ctx.waveW * u;
    float edgeTaper = 1.0f - powf(std::max(0.0f, (u - 0.86f) / 0.14f), 2.0f);
    float py = baseLineY +
               (amp1 * sinf(px * 0.030f - ctx.wavePhase) +
                amp2 * sinf(px * 0.072f + ctx.wavePhase * 1.45f) +
                amp3 * cosf(px * 0.12f - ctx.wavePhase * 2.1f)) *
                   edgeTaper;
    py = std::clamp<float>(py, 3.0f, (float)ctx.h - 4.0f);
    crestPts.push_back(Gdiplus::PointF(px, py));
    foamPts.push_back(Gdiplus::PointF(
        px, std::clamp<float>(py + (float)MulDiv(4, ctx.dpi, 96), 4.0f,
                              (float)ctx.h - 2.0f)));
  }

  std::vector<Gdiplus::PointF> polyPts = crestPts;
  polyPts.push_back(Gdiplus::PointF(ctx.waveW, (float)ctx.h));
  polyPts.push_back(Gdiplus::PointF(0.0f, (float)ctx.h));

  Gdiplus::LinearGradientBrush waterBrush(
      Gdiplus::PointF(0.0f, baseLineY - amp1),
      Gdiplus::PointF(0.0f, (float)ctx.h), waveTop, waveBot);
  g.FillPolygon(&waterBrush, polyPts.data(), (INT)polyPts.size());

  Gdiplus::Pen foamPen(
      ctx.isClamped ? Gdiplus::Color(foamA, 255, 228, 120)
                    : Gdiplus::Color(foamA, 130, 255, 200),
      1.2f);
  g.DrawLines(&foamPen, foamPts.data(), (INT)foamPts.size());

  Gdiplus::Pen crestPen(crestCol, (Gdiplus::REAL)MulDiv(2, ctx.dpi, 96));
  g.DrawLines(&crestPen, crestPts.data(), (INT)crestPts.size());

  // Leading-edge vertical glow line
  Gdiplus::Pen edgeGlow(
      Gdiplus::Color(ScaleWaveAlpha(140.0f, ctx.fAlpha), crestCol.GetR(),
                     crestCol.GetG(), crestCol.GetB()),
      (Gdiplus::REAL)MulDiv(2, ctx.dpi, 96));
  g.DrawLine(&edgeGlow, ctx.waveW, crestPts.back().Y, ctx.waveW,
             (Gdiplus::REAL)ctx.h);

  Gdiplus::REAL eqStep = (Gdiplus::REAL)MulDiv(16, ctx.dpi, 96);
  Gdiplus::REAL eqBarW = (Gdiplus::REAL)MulDiv(3, ctx.dpi, 96);
  BYTE eqA = ScaleWaveAlpha(145.0f, ctx.fAlpha);
  Gdiplus::SolidBrush eqBrush(ctx.isClamped
                                  ? Gdiplus::Color(eqA, 255, 234, 135)
                                  : Gdiplus::Color(eqA, 160, 255, 208));
  for (Gdiplus::REAL bx = (Gdiplus::REAL)MulDiv(14, ctx.dpi, 96);
       bx < ctx.waveW - (Gdiplus::REAL)MulDiv(12, ctx.dpi, 96); bx += eqStep) {
    float pulse = 0.5f + 0.5f * sinf(ctx.wavePhase * 1.65f + bx * 0.045f);
    Gdiplus::REAL maxBarH = (Gdiplus::REAL)ctx.h * 0.42f;
    Gdiplus::REAL bh = (Gdiplus::REAL)MulDiv(4, ctx.dpi, 96) + maxBarH * pulse;
    Gdiplus::REAL by =
        (Gdiplus::REAL)ctx.h - bh - (Gdiplus::REAL)MulDiv(4, ctx.dpi, 96);
    Gdiplus::GraphicsPath eqPath;
    AddRoundedRectPath(eqPath, bx, by, eqBarW, bh, eqBarW * 0.5f);
    g.FillPath(&eqBrush, &eqPath);
  }
}

static void RenderEqualizerStyle(Gdiplus::Graphics &g,
                                 const WaveRenderContext &ctx) {
  Gdiplus::SolidBrush bg(
      Gdiplus::Color(ScaleWaveAlpha(110.0f, ctx.fAlpha), 10, 14, 22));
  g.FillRectangle(&bg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  Gdiplus::REAL step = (Gdiplus::REAL)MulDiv(10, ctx.dpi, 96);
  Gdiplus::REAL barW = (Gdiplus::REAL)MulDiv(5, ctx.dpi, 96);
  Gdiplus::REAL basePad = (Gdiplus::REAL)MulDiv(4, ctx.dpi, 96);
  Gdiplus::REAL capH = (Gdiplus::REAL)MulDiv(2, ctx.dpi, 96);

  Gdiplus::Color barTop =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(235.0f, ctx.fAlpha), 255, 195, 40)
                    : Gdiplus::Color(ScaleWaveAlpha(235.0f, ctx.fAlpha), 56, 189, 248);
  Gdiplus::Color barBot =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(185.0f, ctx.fAlpha), 217, 119, 6)
                    : Gdiplus::Color(ScaleWaveAlpha(185.0f, ctx.fAlpha), 34, 197, 94);
  Gdiplus::SolidBrush capBrush(
      Gdiplus::Color(ScaleWaveAlpha(255.0f, ctx.fAlpha), 245, 250, 255));
  Gdiplus::SolidBrush dimBrush(
      Gdiplus::Color(ScaleWaveAlpha(65.0f, ctx.fAlpha), 148, 163, 184));

  for (Gdiplus::REAL bx = (Gdiplus::REAL)MulDiv(8, ctx.dpi, 96);
       bx < (Gdiplus::REAL)ctx.w - barW; bx += step) {
    if (bx <= ctx.waveW) {
      float norm = 0.45f + 0.55f * (0.5f + 0.5f * sinf(ctx.wavePhase * 2.1f + bx * 0.055f));
      Gdiplus::REAL maxH = (Gdiplus::REAL)ctx.h - (Gdiplus::REAL)MulDiv(10, ctx.dpi, 96);
      Gdiplus::REAL bh = std::max<Gdiplus::REAL>((Gdiplus::REAL)MulDiv(5, ctx.dpi, 96),
                                                 maxH * norm);
      Gdiplus::REAL by = (Gdiplus::REAL)ctx.h - basePad - bh;
      Gdiplus::LinearGradientBrush br(Gdiplus::PointF(bx, by),
                                      Gdiplus::PointF(bx, by + bh), barTop,
                                      barBot);
      Gdiplus::GraphicsPath bp;
      AddRoundedRectPath(bp, bx, by, barW, bh, barW * 0.4f);
      g.FillPath(&br, &bp);
      g.FillRectangle(&capBrush, bx,
                      std::max<Gdiplus::REAL>(2.0f, by - capH - 2.0f), barW,
                      capH);
    } else {
      Gdiplus::REAL idleH = (Gdiplus::REAL)MulDiv(4, ctx.dpi, 96);
      g.FillRectangle(&dimBrush, bx,
                      (Gdiplus::REAL)ctx.h - basePad - idleH, barW, idleH);
    }
  }
}

static void RenderWinterSnowStyle(Gdiplus::Graphics &g,
                                  const WaveRenderContext &ctx) {
  Gdiplus::SolidBrush nightBg(
      Gdiplus::Color(ScaleWaveAlpha(128.0f, ctx.fAlpha), 6, 20, 16));
  g.FillRectangle(&nightBg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  Gdiplus::LinearGradientBrush pineGrad(
      Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(ctx.waveW, 0.0f),
      Gdiplus::Color(ScaleWaveAlpha(205.0f, ctx.fAlpha), 16, 68, 44),
      Gdiplus::Color(ScaleWaveAlpha(190.0f, ctx.fAlpha), 140, 28, 38));
  g.FillRectangle(&pineGrad, 0.0f, 0.0f, ctx.waveW, (Gdiplus::REAL)ctx.h);

  // Scalloped snowbank floor + falling snowflakes + golden fairy lights
  const int steps = 54;
  float driftBase = (float)ctx.h * 0.56f;
  std::vector<Gdiplus::PointF> snowPts;
  snowPts.reserve(steps + 3);
  for (int i = 0; i <= steps; i++) {
    float u = (float)i / (float)steps;
    float px = ctx.waveW * u;
    float py = driftBase + (float)MulDiv(3, ctx.dpi, 96) *
                               sinf(px * 0.028f + ctx.wavePhase * 0.5f);
    snowPts.push_back(Gdiplus::PointF(px, py));
  }
  snowPts.push_back(Gdiplus::PointF(ctx.waveW, (float)ctx.h));
  snowPts.push_back(Gdiplus::PointF(0.0f, (float)ctx.h));

  Gdiplus::LinearGradientBrush snowBrush(
      Gdiplus::PointF(0.0f, driftBase - 4.0f),
      Gdiplus::PointF(0.0f, (float)ctx.h),
      Gdiplus::Color(ScaleWaveAlpha(220.0f, ctx.fAlpha), 240, 248, 255),
      Gdiplus::Color(ScaleWaveAlpha(140.0f, ctx.fAlpha), 186, 224, 248));
  g.FillPolygon(&snowBrush, snowPts.data(), (INT)snowPts.size());

  Gdiplus::REAL lightStep = (Gdiplus::REAL)MulDiv(28, ctx.dpi, 96);
  int idx = 0;
  for (Gdiplus::REAL lx = (Gdiplus::REAL)MulDiv(16, ctx.dpi, 96);
       lx < ctx.waveW - (Gdiplus::REAL)MulDiv(8, ctx.dpi, 96);
       lx += lightStep, idx++) {
    float glow = 0.65f + 0.35f * sinf(ctx.wavePhase * 2.2f + (float)idx * 1.4f);
    BYTE ga = ScaleWaveAlpha(235.0f * glow, ctx.fAlpha);
    Gdiplus::Color bulbCol = (idx % 3 == 0)
                                 ? Gdiplus::Color(ga, 246, 196, 83)
                                 : ((idx % 3 == 1)
                                        ? Gdiplus::Color(ga, 248, 81, 73)
                                        : Gdiplus::Color(ga, 110, 240, 175));
    Gdiplus::REAL r = (Gdiplus::REAL)MulDiv(3, ctx.dpi, 96);
    Gdiplus::REAL ly = (Gdiplus::REAL)MulDiv(7, ctx.dpi, 96) +
                       2.5f * sinf((float)idx * 1.2f);
    Gdiplus::SolidBrush bulbBrush(bulbCol);
    g.FillEllipse(&bulbBrush, lx - r, ly - r, r * 2.0f, r * 2.0f);
  }

  // Falling snowflakes across the active ribbon
  Gdiplus::SolidBrush flakeBrush(
      Gdiplus::Color(ScaleWaveAlpha(230.0f, ctx.fAlpha), 255, 255, 255));
  for (int f = 0; f < 18; f++) {
    float fx = fmodf(((float)f * 73.0f + ctx.wavePhase * 12.0f),
                     std::max(40.0f, ctx.waveW));
    float fy =
        fmodf(((float)f * 11.0f + ctx.wavePhase * 24.0f), (float)ctx.h);
    Gdiplus::REAL fr = (Gdiplus::REAL)MulDiv((f % 2 == 0) ? 2 : 1, ctx.dpi, 96);
    g.FillEllipse(&flakeBrush, fx, fy, fr * 2.0f, fr * 2.0f);
  }
}

static void RenderPulseBeamStyle(Gdiplus::Graphics &g,
                                 const WaveRenderContext &ctx) {
  // Pitch-black AMOLED ribbon with high-contrast laser beam & 5% tick marks
  Gdiplus::SolidBrush pitchBg(
      Gdiplus::Color(ScaleWaveAlpha(246.0f, ctx.fAlpha), 0, 0, 0));
  g.FillRectangle(&pitchBg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  Gdiplus::Color beamCol =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(255.0f, ctx.fAlpha), 255, 195, 0)
                    : Gdiplus::Color(ScaleWaveAlpha(255.0f, ctx.fAlpha), 0, 232, 255);
  Gdiplus::Color haloCol =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(80.0f, ctx.fAlpha), 255, 195, 0)
                    : Gdiplus::Color(ScaleWaveAlpha(80.0f, ctx.fAlpha), 0, 232, 255);

  Gdiplus::REAL cy = (Gdiplus::REAL)ctx.h * 0.5f;
  Gdiplus::REAL haloH = (Gdiplus::REAL)MulDiv(10, ctx.dpi, 96);
  Gdiplus::SolidBrush haloBrush(haloCol);
  g.FillRectangle(&haloBrush, 0.0f, cy - haloH * 0.5f, ctx.waveW, haloH);

  Gdiplus::REAL coreH = (Gdiplus::REAL)MulDiv(3, ctx.dpi, 96);
  Gdiplus::SolidBrush beamBrush(beamCol);
  g.FillRectangle(&beamBrush, 0.0f, cy - coreH * 0.5f, ctx.waveW, coreH);

  // Subtle calibration ticks along bottom every 5%
  Gdiplus::Pen tickPen(
      Gdiplus::Color(ScaleWaveAlpha(95.0f, ctx.fAlpha), 255, 255, 255), 1.0f);
  for (int t = 1; t < 20; t++) {
    Gdiplus::REAL tx = (Gdiplus::REAL)ctx.w * ((float)t / 20.0f);
    Gdiplus::REAL th = (Gdiplus::REAL)MulDiv((t % 5 == 0) ? 7 : 4, ctx.dpi, 96);
    g.DrawLine(&tickPen, tx, (Gdiplus::REAL)ctx.h - th, tx,
               (Gdiplus::REAL)ctx.h);
  }
}

static void RenderRippleDropStyle(Gdiplus::Graphics &g,
                                  const WaveRenderContext &ctx) {
  Gdiplus::SolidBrush trackBg(
      Gdiplus::Color(ScaleWaveAlpha(96.0f, ctx.fAlpha), 6, 16, 28));
  g.FillRectangle(&trackBg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  Gdiplus::Color coreCol =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(190.0f, ctx.fAlpha), 255, 195, 40)
                    : Gdiplus::Color(ScaleWaveAlpha(190.0f, ctx.fAlpha), 56, 189, 248);
  Gdiplus::Color fadeCol =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(45.0f, ctx.fAlpha), 255, 140, 0)
                    : Gdiplus::Color(ScaleWaveAlpha(45.0f, ctx.fAlpha), 14, 116, 144);
  Gdiplus::LinearGradientBrush bandBrush(Gdiplus::PointF(0.0f, 0.0f),
                                         Gdiplus::PointF(ctx.waveW, 0.0f),
                                         fadeCol, coreCol);
  g.FillRectangle(&bandBrush, 0.0f, 0.0f, ctx.waveW, (Gdiplus::REAL)ctx.h);

  // Expanding concentric sonar rings radiating from the leading wave front
  Gdiplus::REAL cy = (Gdiplus::REAL)ctx.h * 0.5f;
  for (int r = 0; r < 4; r++) {
    float phaseFrac = fmodf(ctx.wavePhase * 0.38f + (float)r * 0.25f, 1.0f);
    Gdiplus::REAL rad =
        (Gdiplus::REAL)MulDiv(12, ctx.dpi, 96) +
        phaseFrac * (Gdiplus::REAL)MulDiv(96, ctx.dpi, 96);
    BYTE ra = ScaleWaveAlpha(210.0f * (1.0f - phaseFrac), ctx.fAlpha);
    Gdiplus::Pen ringPen(
        ctx.isClamped ? Gdiplus::Color(ra, 255, 224, 110)
                      : Gdiplus::Color(ra, 125, 232, 255),
        1.6f);
    g.DrawEllipse(&ringPen, ctx.waveW - rad, cy - rad * 0.55f, rad * 2.0f,
                  rad * 1.1f);
  }
}

static void RenderAuroraRibbonStyle(Gdiplus::Graphics &g,
                                    const WaveRenderContext &ctx) {
  Gdiplus::SolidBrush skyBg(
      Gdiplus::Color(ScaleWaveAlpha(118.0f, ctx.fAlpha), 8, 12, 28));
  g.FillRectangle(&skyBg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  Gdiplus::LinearGradientBrush auroraBase(
      Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(ctx.waveW, 0.0f),
      Gdiplus::Color(ScaleWaveAlpha(180.0f, ctx.fAlpha), 16, 185, 129),
      Gdiplus::Color(ScaleWaveAlpha(185.0f, ctx.fAlpha), 139, 92, 246));
  g.FillRectangle(&auroraBase, 0.0f, 0.0f, ctx.waveW, (Gdiplus::REAL)ctx.h);

  // Overlapping aurora sine curtains + vertical polar light rays
  const int steps = 48;
  for (int layer = 0; layer < 2; layer++) {
    std::vector<Gdiplus::PointF> pts;
    pts.reserve(steps + 3);
    float baseLine = (float)ctx.h * (layer == 0 ? 0.30f : 0.56f);
    for (int i = 0; i <= steps; i++) {
      float u = (float)i / (float)steps;
      float px = ctx.waveW * u;
      float py = baseLine +
                 (float)MulDiv(4, ctx.dpi, 96) *
                     sinf(px * 0.024f - ctx.wavePhase * (1.1f + 0.35f * layer));
      pts.push_back(Gdiplus::PointF(px, py));
    }
    pts.push_back(Gdiplus::PointF(ctx.waveW, (float)ctx.h));
    pts.push_back(Gdiplus::PointF(0.0f, (float)ctx.h));

    Gdiplus::Color bandCol =
        (layer == 0)
            ? Gdiplus::Color(ScaleWaveAlpha(125.0f, ctx.fAlpha), 45, 212, 191)
            : Gdiplus::Color(ScaleWaveAlpha(120.0f, ctx.fAlpha), 167, 139, 250);
    Gdiplus::SolidBrush bandBrush(bandCol);
    g.FillPolygon(&bandBrush, pts.data(), (INT)pts.size());
  }

  Gdiplus::REAL rayStep = (Gdiplus::REAL)MulDiv(22, ctx.dpi, 96);
  for (Gdiplus::REAL rx = (Gdiplus::REAL)MulDiv(12, ctx.dpi, 96);
       rx < ctx.waveW; rx += rayStep) {
    float shimmer = 0.45f + 0.55f * sinf(ctx.wavePhase * 1.4f + rx * 0.05f);
    Gdiplus::Pen rayPen(
        Gdiplus::Color(ScaleWaveAlpha(95.0f * shimmer, ctx.fAlpha), 210, 255,
                       245),
        1.5f);
    g.DrawLine(&rayPen, rx, 2.0f, rx, (Gdiplus::REAL)ctx.h - 2.0f);
  }
}

static void RenderParticlesStyle(Gdiplus::Graphics &g,
                                 const WaveRenderContext &ctx) {
  Gdiplus::SolidBrush spaceBg(
      Gdiplus::Color(ScaleWaveAlpha(115.0f, ctx.fAlpha), 8, 10, 20));
  g.FillRectangle(&spaceBg, 0.0f, 0.0f, (Gdiplus::REAL)ctx.w,
                  (Gdiplus::REAL)ctx.h);

  Gdiplus::Color coreCol =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(215.0f, ctx.fAlpha), 251, 191, 36)
                    : Gdiplus::Color(ScaleWaveAlpha(215.0f, ctx.fAlpha), 99, 102, 241);
  Gdiplus::Color tailCol =
      ctx.isClamped ? Gdiplus::Color(ScaleWaveAlpha(40.0f, ctx.fAlpha), 217, 119, 6)
                    : Gdiplus::Color(ScaleWaveAlpha(40.0f, ctx.fAlpha), 56, 189, 248);

  Gdiplus::LinearGradientBrush railBrush(Gdiplus::PointF(0.0f, 0.0f),
                                         Gdiplus::PointF(ctx.waveW, 0.0f),
                                         tailCol, coreCol);
  Gdiplus::REAL railH = (Gdiplus::REAL)MulDiv(4, ctx.dpi, 96);
  Gdiplus::REAL cy = (Gdiplus::REAL)ctx.h * 0.5f;
  g.FillRectangle(&railBrush, 0.0f, cy - railH * 0.5f, ctx.waveW, railH);

  // Drifting glowing bokeh sparks trailing inside [0..waveW]
  for (int p = 0; p < 24; p++) {
    float frac = fmodf(((float)p * 0.137f + ctx.wavePhase * 0.055f), 1.0f);
    Gdiplus::REAL px = ctx.waveW * frac;
    Gdiplus::REAL py =
        cy + sinf(ctx.wavePhase * 1.9f + (float)p * 2.1f) *
                 ((Gdiplus::REAL)ctx.h * 0.34f);
    Gdiplus::REAL pr =
        (Gdiplus::REAL)MulDiv((p % 3 == 0) ? 3 : 2, ctx.dpi, 96);
    BYTE pa = ScaleWaveAlpha(140.0f + 100.0f * frac, ctx.fAlpha);
    Gdiplus::Color pCol =
        ctx.isClamped ? Gdiplus::Color(pa, 255, 226, 120)
                      : ((p % 2 == 0) ? Gdiplus::Color(pa, 129, 140, 248)
                                      : Gdiplus::Color(pa, 56, 189, 248));
    Gdiplus::SolidBrush pBrush(pCol);
    g.FillEllipse(&pBrush, px - pr, py - pr, pr * 2.0f, pr * 2.0f);
  }
}

static HBITMAP RenderTaskbarWaveBitmap(const TaskbarWaveState *state,
                                       float surgeT, float wavePhase,
                                       float overallFade) {
  int w = (int)(state->bounds.right - state->bounds.left);
  int h = (int)(state->bounds.top < state->bounds.bottom
                    ? (state->bounds.bottom - state->bounds.top)
                    : 0);
  if (w <= 0 || h <= 0) {
    return NULL;
  }

  HDC screenDC = GetDC(NULL);
  BITMAPINFO bi = {};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = w;
  bi.bmiHeader.biHeight = -h;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;

  void *bits = NULL;
  HBITMAP hBmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
  if (!hBmp || !bits) {
    if (screenDC) {
      ReleaseDC(NULL, screenDC);
    }
    return NULL;
  }

  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, hBmp);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }

  {
    Gdiplus::Graphics g(memDC);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));

    int dpi = state->dpi > 0 ? state->dpi : 96;
    int targetPct = std::clamp(state->payload.volumePercent, 0, 100);
    float fAlpha = std::clamp(overallFade, 0.0f, 1.0f);
    float tClamp = std::clamp(surgeT, 0.0f, 1.0f);
    float invT = 1.0f - tClamp;
    float easedSurge = 1.0f - invT * invT * invT;
    float currentPct = (float)targetPct * easedSurge;
    float waveW = std::clamp<float>((float)w * (currentPct / 100.0f),
                                    (float)MulDiv(18, dpi, 96), (float)w);
    bool isClamped = (state->payload.accent == HudAccent::LimitAmber);

    WaveRenderContext ctx = {w, h, dpi, waveW, wavePhase, fAlpha, isClamped};
    Gdiplus::Color pillBg(235, 8, 14, 18);
    Gdiplus::Color pillRim = isClamped ? Gdiplus::Color(225, 255, 195, 40)
                                       : Gdiplus::Color(225, 63, 215, 110);

    switch (state->payload.style) {
    case TaskbarWaveStyle::Equalizer:
      RenderEqualizerStyle(g, ctx);
      if (!isClamped) {
        pillRim = Gdiplus::Color(225, 56, 189, 248);
      }
      break;
    case TaskbarWaveStyle::WinterSnow:
      RenderWinterSnowStyle(g, ctx);
      pillBg = Gdiplus::Color(238, 10, 32, 22);
      pillRim = Gdiplus::Color(235, 246, 196, 83);
      break;
    case TaskbarWaveStyle::PulseBeam:
      RenderPulseBeamStyle(g, ctx);
      pillBg = Gdiplus::Color(250, 0, 0, 0);
      if (!isClamped) {
        pillRim = Gdiplus::Color(235, 0, 232, 255);
      }
      break;
    case TaskbarWaveStyle::RippleDrop:
      RenderRippleDropStyle(g, ctx);
      if (!isClamped) {
        pillRim = Gdiplus::Color(225, 56, 189, 248);
      }
      break;
    case TaskbarWaveStyle::AuroraRibbon:
      RenderAuroraRibbonStyle(g, ctx);
      pillBg = Gdiplus::Color(235, 10, 14, 30);
      if (!isClamped) {
        pillRim = Gdiplus::Color(225, 45, 212, 191);
      }
      break;
    case TaskbarWaveStyle::Particles:
      RenderParticlesStyle(g, ctx);
      pillBg = Gdiplus::Color(235, 10, 12, 24);
      if (!isClamped) {
        pillRim = Gdiplus::Color(225, 129, 140, 248);
      }
      break;
    case TaskbarWaveStyle::LiquidWave:
    default:
      RenderLiquidWaveStyle(g, ctx);
      break;
    }

    int displayPct = (tClamp >= 0.999f)
                         ? targetPct
                         : std::clamp((int)std::lround(currentPct), 0, 100);
    DrawTaskbarLeadingPill(g, ctx, displayPct, state->payload.deviceName,
                           pillBg, pillRim);
  }

  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  return hBmp;
}

static void PresentTaskbarWaveFrame(HWND hwnd, TaskbarWaveState *state,
                                    float surgeT, float wavePhase,
                                    float overallFade) {
  HBITMAP hBmp =
      RenderTaskbarWaveBitmap(state, surgeT, wavePhase, overallFade);
  if (!hBmp) {
    return;
  }

  HDC screenDC = GetDC(NULL);
  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, hBmp);

  POINT ptSrc = {0, 0};
  POINT ptDst = {state->bounds.left, state->bounds.top};
  SIZE sz = {state->bounds.right - state->bounds.left,
             state->bounds.bottom - state->bounds.top};
  BLENDFUNCTION bf = {};
  bf.BlendOp = AC_SRC_OVER;
  bf.SourceConstantAlpha = 255;
  bf.AlphaFormat = AC_SRC_ALPHA;

  UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf,
                      ULW_ALPHA);

  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }
  DeleteObject(hBmp);
}

static LRESULT CALLBACK TaskbarWaveWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                           LPARAM lParam) {
  TaskbarWaveState *state =
      (TaskbarWaveState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

  switch (msg) {
  case WM_CREATE:
    state = new TaskbarWaveState{};
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)state);
    return 0;

  case WM_APP_SHOW_TASKBAR_WAVE: {
    TaskbarWavePayload *payload = (TaskbarWavePayload *)lParam;
    if (!payload) {
      return 0;
    }
    if (state) {
      KillTimer(hwnd, kWaveAnimTimerId);
      state->payload = *payload;
      state->dpi = GetEffectiveWindowDpi(hwnd);
      state->bounds = ComputeTaskbarWaveBounds(state->dpi);
      state->startTick = GetTickCount64();
      state->active = true;
      g_waveUiActive = true;
      g_waveUiBounds = state->bounds;
      int w = (int)(state->bounds.right - state->bounds.left);
      int h = (int)(state->bounds.bottom - state->bounds.top);
      SetWindowPos(hwnd, HWND_TOPMOST, state->bounds.left, state->bounds.top,
                   w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
      PresentTaskbarWaveFrame(hwnd, state, 0.05f, 0.0f, 0.35f);
      SetTimer(hwnd, kWaveAnimTimerId, 16, NULL);
    }
    delete payload;
    return 0;
  }

  case WM_TIMER: {
    if (wParam != kWaveAnimTimerId || !state || !state->active) {
      return 0;
    }
    ULONGLONG elapsed = GetTickCount64() - state->startTick;
    constexpr ULONGLONG kWaveTotalMs = 2150;
    if (elapsed >= kWaveTotalMs) {
      KillTimer(hwnd, kWaveAnimTimerId);
      ShowWindow(hwnd, SW_HIDE);
      state->active = false;
      g_waveUiActive = false;
      return 0;
    }
    float surgeT = std::clamp((float)elapsed / 480.0f, 0.0f, 1.0f);
    float fade = 1.0f;
    if (elapsed < 160) {
      fade = std::clamp((float)elapsed / 160.0f, 0.1f, 1.0f);
    } else if (elapsed > (kWaveTotalMs - 450)) {
      fade = std::clamp((float)(kWaveTotalMs - elapsed) / 450.0f, 0.0f, 1.0f);
    }
    PresentTaskbarWaveFrame(hwnd, state, surgeT, (float)elapsed * 0.0085f, fade);
    return 0;
  }

  case WM_CLOSE:
    KillTimer(hwnd, kWaveAnimTimerId);
    g_waveUiActive = false;
    DestroyWindow(hwnd);
    return 0;

  case WM_DESTROY:
    g_waveUiActive = false;
    if (state) {
      delete state;
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
    }
    return 0;

  default:
    return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
}

struct FullScreenState {
  FullScreenPayload payload;
  RECT bounds;
  int dpi;
  ULONGLONG startTick;
  bool active;
  HBITMAP dib;
  void *bits;
  SIZE dibSize;
};

static RECT ComputeFullScreenBounds() {
  POINT ptOrigin = {0, 0};
  HMONITOR hMon = MonitorFromPoint(ptOrigin, MONITOR_DEFAULTTOPRIMARY);
  MONITORINFO mi = {};
  mi.cbSize = sizeof(mi);
  if (!GetMonitorInfoW(hMon, &mi)) {
    return {0, 0, 1920, 1080};
  }
  return mi.rcMonitor;
}

static bool EnsureFullScreenDib(FullScreenState *state, int w, int h) {
  if (!state || w <= 0 || h <= 0) {
    return false;
  }
  if (state->dib && state->bits && state->dibSize.cx == w &&
      state->dibSize.cy == h) {
    return true;
  }
  if (state->dib) {
    DeleteObject(state->dib);
    state->dib = NULL;
    state->bits = NULL;
    state->dibSize = {0, 0};
  }
  HDC screenDC = GetDC(NULL);
  BITMAPINFO bi = {};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = w;
  bi.bmiHeader.biHeight = -h;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  state->dib =
      CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &state->bits, NULL, 0);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }
  if (!state->dib || !state->bits) {
    state->dib = NULL;
    state->bits = NULL;
    return false;
  }
  state->dibSize = {w, h};
  return true;
}

static void ReleaseFullScreenDib(FullScreenState *state) {
  if (state && state->dib) {
    DeleteObject(state->dib);
    state->dib = NULL;
    state->bits = NULL;
    state->dibSize = {0, 0};
  }
}

static void DrawFullCinematicRing(Gdiplus::Graphics &g, int w, int h, int dpi,
                                  float animPhase, float fade,
                                  float displayPctF, Gdiplus::Color accentCol) {
  Gdiplus::SolidBrush backdrop(
      Gdiplus::Color(ScaleWaveAlpha(212.0f, fade), 7, 11, 19));
  g.FillRectangle(&backdrop, 0.0f, 0.0f, (Gdiplus::REAL)w, (Gdiplus::REAL)h);

  Gdiplus::REAL cx = (Gdiplus::REAL)w * 0.5f;
  Gdiplus::REAL cy = (Gdiplus::REAL)h * 0.44f;

  // Expanding sonar shockwave rings
  for (int i = 0; i < 4; i++) {
    float frac = fmodf(animPhase * 0.22f + (float)i * 0.25f, 1.0f);
    Gdiplus::REAL rad = (Gdiplus::REAL)MulDiv(150, dpi, 96) +
                        frac * (Gdiplus::REAL)MulDiv(260, dpi, 96);
    BYTE ra = ScaleWaveAlpha(120.0f * (1.0f - frac), fade);
    Gdiplus::Pen rp(
        Gdiplus::Color(ra, accentCol.GetR(), accentCol.GetG(),
                       accentCol.GetB()),
        2.0f);
    g.DrawEllipse(&rp, cx - rad, cy - rad, rad * 2.0f, rad * 2.0f);
  }

  // Hero progress dial ring around percentage readout
  Gdiplus::REAL ringR = (Gdiplus::REAL)MulDiv(155, dpi, 96);
  Gdiplus::Pen trackPen(
      Gdiplus::Color(ScaleWaveAlpha(56.0f, fade), 255, 255, 255),
      (Gdiplus::REAL)MulDiv(10, dpi, 96));
  trackPen.SetStartCap(Gdiplus::LineCapRound);
  trackPen.SetEndCap(Gdiplus::LineCapRound);
  g.DrawArc(&trackPen, cx - ringR, cy - ringR, ringR * 2.0f, ringR * 2.0f,
            135.0f, 270.0f);

  float sweep = 270.0f * (std::clamp(displayPctF, 0.0f, 100.0f) / 100.0f);
  if (sweep > 1.0f) {
    Gdiplus::Pen sweepPen(accentCol, (Gdiplus::REAL)MulDiv(10, dpi, 96));
    sweepPen.SetStartCap(Gdiplus::LineCapRound);
    sweepPen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawArc(&sweepPen, cx - ringR, cy - ringR, ringR * 2.0f, ringR * 2.0f,
              135.0f, sweep);
  }
}

static void DrawFullAuroraCurtain(Gdiplus::Graphics &g, int w, int h, int dpi,
                                  float animPhase, float fade,
                                  float displayPctF) {
  Gdiplus::SolidBrush sky(
      Gdiplus::Color(ScaleWaveAlpha(218.0f, fade), 6, 10, 24));
  g.FillRectangle(&sky, 0.0f, 0.0f, (Gdiplus::REAL)w, (Gdiplus::REAL)h);

  const int steps = 40;
  for (int band = 0; band < 3; band++) {
    std::vector<Gdiplus::PointF> pts;
    pts.reserve(steps + 3);
    float baseY = (float)h * (0.24f + 0.22f * (float)band);
    float amp = (float)MulDiv(34 + band * 12, dpi, 96);
    for (int i = 0; i <= steps; i++) {
      float u = (float)i / (float)steps;
      float px = (float)w * u;
      float py = baseY + amp * sinf(u * 5.2f - animPhase * (0.8f + 0.25f * band));
      pts.push_back(Gdiplus::PointF(px, py));
    }
    pts.push_back(Gdiplus::PointF((float)w, (float)h));
    pts.push_back(Gdiplus::PointF(0.0f, (float)h));

    Gdiplus::Color topC =
        (band == 0)
            ? Gdiplus::Color(ScaleWaveAlpha(78.0f, fade), 16, 185, 129)
            : ((band == 1)
                   ? Gdiplus::Color(ScaleWaveAlpha(82.0f, fade), 45, 212, 191)
                   : Gdiplus::Color(ScaleWaveAlpha(90.0f, fade), 139, 92, 246));
    Gdiplus::LinearGradientBrush br(
        Gdiplus::PointF(0.0f, baseY - amp), Gdiplus::PointF(0.0f, (float)h),
        topC, Gdiplus::Color(0, topC.GetR(), topC.GetG(), topC.GetB()));
    g.FillPolygon(&br, pts.data(), (INT)pts.size());
  }

  // Luminous horizontal aurora volume gauge below center
  Gdiplus::REAL barW = (Gdiplus::REAL)MulDiv(420, dpi, 96);
  Gdiplus::REAL barH = (Gdiplus::REAL)MulDiv(6, dpi, 96);
  Gdiplus::REAL bx = ((Gdiplus::REAL)w - barW) * 0.5f;
  Gdiplus::REAL by = (Gdiplus::REAL)h * 0.72f;
  Gdiplus::GraphicsPath trackP;
  AddRoundedRectPath(trackP, bx, by, barW, barH, barH * 0.5f);
  Gdiplus::SolidBrush tb(Gdiplus::Color(ScaleWaveAlpha(54.0f, fade), 255, 255, 255));
  g.FillPath(&tb, &trackP);
  Gdiplus::REAL fillW =
      std::max<Gdiplus::REAL>(barH, barW * (std::clamp(displayPctF, 0.0f, 100.0f) / 100.0f));
  Gdiplus::GraphicsPath fillP;
  AddRoundedRectPath(fillP, bx, by, fillW, barH, barH * 0.5f);
  Gdiplus::LinearGradientBrush fb(
      Gdiplus::PointF(bx, by), Gdiplus::PointF(bx + barW, by),
      Gdiplus::Color(ScaleWaveAlpha(245.0f, fade), 45, 212, 191),
      Gdiplus::Color(ScaleWaveAlpha(245.0f, fade), 167, 139, 250));
  g.FillPath(&fb, &fillP);
}

static void DrawFullWinterFrost(Gdiplus::Graphics &g, int w, int h, int dpi,
                                float animPhase, float fade,
                                float displayPctF) {
  Gdiplus::LinearGradientBrush nightGrad(
      Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF((Gdiplus::REAL)w, (Gdiplus::REAL)h),
      Gdiplus::Color(ScaleWaveAlpha(224.0f, fade), 7, 26, 19),
      Gdiplus::Color(ScaleWaveAlpha(224.0f, fade), 36, 12, 20));
  g.FillRectangle(&nightGrad, 0.0f, 0.0f, (Gdiplus::REAL)w, (Gdiplus::REAL)h);

  // Falling glowing snowflakes across the viewport
  for (int i = 0; i < 42; i++) {
    float sx =
        fmodf((float)w * (fmodf((float)i * 0.37f, 1.0f)) +
                  sinf(animPhase * 0.8f + (float)i) * (float)MulDiv(18, dpi, 96) +
                  (float)w,
              (float)w);
    float sy = fmodf(((float)h * fmodf((float)i * 0.19f, 1.0f)) +
                         animPhase * (float)MulDiv(55, dpi, 96),
                     (float)h);
    Gdiplus::REAL r = (Gdiplus::REAL)MulDiv((i % 3 == 0) ? 4 : 2, dpi, 96);
    Gdiplus::Color col =
        (i % 5 == 0)
            ? Gdiplus::Color(ScaleWaveAlpha(175.0f, fade), 246, 196, 83)
            : Gdiplus::Color(ScaleWaveAlpha(165.0f, fade), 240, 248, 255);
    Gdiplus::SolidBrush sb(col);
    g.FillEllipse(&sb, sx - r, sy - r, r * 2.0f, r * 2.0f);
  }

  // Festive gold outer halo arc
  Gdiplus::REAL cx = (Gdiplus::REAL)w * 0.5f;
  Gdiplus::REAL cy = (Gdiplus::REAL)h * 0.44f;
  Gdiplus::REAL ringR = (Gdiplus::REAL)MulDiv(156, dpi, 96);
  Gdiplus::Pen trackPen(
      Gdiplus::Color(ScaleWaveAlpha(64.0f, fade), 246, 196, 83),
      (Gdiplus::REAL)MulDiv(8, dpi, 96));
  g.DrawEllipse(&trackPen, cx - ringR, cy - ringR, ringR * 2.0f, ringR * 2.0f);

  float sweep = 360.0f * (std::clamp(displayPctF, 0.0f, 100.0f) / 100.0f);
  if (sweep > 1.0f) {
    Gdiplus::Pen goldPen(
        Gdiplus::Color(ScaleWaveAlpha(248.0f, fade), 246, 196, 83),
        (Gdiplus::REAL)MulDiv(8, dpi, 96));
    goldPen.SetStartCap(Gdiplus::LineCapRound);
    goldPen.SetEndCap(Gdiplus::LineCapRound);
    g.DrawArc(&goldPen, cx - ringR, cy - ringR, ringR * 2.0f, ringR * 2.0f,
              -90.0f, sweep);
  }
}

static void DrawFullAmoledMinimal(Gdiplus::Graphics &g, int w, int h, int dpi,
                                  float fade, float displayPctF,
                                  Gdiplus::Color accentCol) {
  Gdiplus::SolidBrush pitchBlack(
      Gdiplus::Color(ScaleWaveAlpha(248.0f, fade), 0, 0, 0));
  g.FillRectangle(&pitchBlack, 0.0f, 0.0f, (Gdiplus::REAL)w, (Gdiplus::REAL)h);

  // Ultra-clean full-width bottom OLED percentage laser line
  Gdiplus::REAL barH = (Gdiplus::REAL)MulDiv(5, dpi, 96);
  Gdiplus::SolidBrush trackB(
      Gdiplus::Color(ScaleWaveAlpha(42.0f, fade), 255, 255, 255));
  g.FillRectangle(&trackB, 0.0f, (Gdiplus::REAL)h - barH, (Gdiplus::REAL)w,
                  barH);

  Gdiplus::REAL fillW =
      (Gdiplus::REAL)w * (std::clamp(displayPctF, 0.0f, 100.0f) / 100.0f);
  Gdiplus::SolidBrush fillB(accentCol);
  g.FillRectangle(&fillB, 0.0f, (Gdiplus::REAL)h - barH, fillW, barH);
}

static void DrawFullSpectrumStage(Gdiplus::Graphics &g, int w, int h, int dpi,
                                  float animPhase, float fade,
                                  float displayPctF, Gdiplus::Color accentCol) {
  Gdiplus::SolidBrush stageBg(
      Gdiplus::Color(ScaleWaveAlpha(222.0f, fade), 10, 8, 22));
  g.FillRectangle(&stageBg, 0.0f, 0.0f, (Gdiplus::REAL)w, (Gdiplus::REAL)h);

  // Diagonal spotlight beams
  Gdiplus::PointF leftBeam[3] = {{0.0f, 0.0f},
                                 {(Gdiplus::REAL)w * 0.56f, (Gdiplus::REAL)h},
                                 {(Gdiplus::REAL)w * 0.14f, (Gdiplus::REAL)h}};
  Gdiplus::LinearGradientBrush lb(
      Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(0.0f, (Gdiplus::REAL)h),
      Gdiplus::Color(ScaleWaveAlpha(42.0f, fade), accentCol.GetR(),
                     accentCol.GetG(), accentCol.GetB()),
      Gdiplus::Color(0, accentCol.GetR(), accentCol.GetG(), accentCol.GetB()));
  g.FillPolygon(&lb, leftBeam, 3);

  // 36 mirrored stage equalizer columns along bottom
  const int bars = 36;
  Gdiplus::REAL barSpan = (Gdiplus::REAL)w * 0.72f;
  Gdiplus::REAL startX = ((Gdiplus::REAL)w - barSpan) * 0.5f;
  Gdiplus::REAL step = barSpan / (Gdiplus::REAL)bars;
  Gdiplus::REAL bw = step * 0.62f;
  float litCutoff = (float)bars * (std::clamp(displayPctF, 0.0f, 100.0f) / 100.0f);
  Gdiplus::REAL floorY = (Gdiplus::REAL)h - (Gdiplus::REAL)MulDiv(42, dpi, 96);

  for (int i = 0; i < bars; i++) {
    float wave = 0.42f + 0.58f * (0.5f + 0.5f * sinf(animPhase * 2.2f + (float)i * 0.42f));
    Gdiplus::REAL bh = (Gdiplus::REAL)MulDiv(120, dpi, 96) * wave;
    Gdiplus::REAL bx = startX + (Gdiplus::REAL)i * step;
    bool lit = ((float)i <= litCutoff);
    Gdiplus::Color col =
        lit ? accentCol
            : Gdiplus::Color(ScaleWaveAlpha(48.0f, fade), 148, 163, 184);
    Gdiplus::GraphicsPath bp;
    AddRoundedRectPath(bp, bx, floorY - bh, bw, bh, bw * 0.4f);
    Gdiplus::SolidBrush bb(col);
    g.FillPath(&bb, &bp);
  }
}

static void RenderFullScreenOverlayContent(Gdiplus::Graphics &g,
                                           const FullScreenState *state,
                                           float surgeT, float animPhase,
                                           float fade) {
  int w = state->dibSize.cx;
  int h = state->dibSize.cy;
  int dpi = state->dpi > 0 ? state->dpi : 96;
  int targetPct = std::clamp(state->payload.volumePercent, 0, 100);
  float tClamp = std::clamp(surgeT, 0.0f, 1.0f);
  float easedSurge = 1.0f - powf(1.0f - tClamp, 3.0f);
  float displayPctF = (tClamp >= 0.999f)
                          ? (float)targetPct
                          : ((float)targetPct * easedSurge);
  int displayPct = std::clamp((int)std::lround(displayPctF), 0, 100);
  bool isClamped = (state->payload.accent == HudAccent::LimitAmber);

  Gdiplus::Color accentCol =
      isClamped ? Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 255, 195, 40)
                : Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 63, 215, 118);
  Gdiplus::REAL pctSizeDip = 104.0f;
  Gdiplus::REAL centerY = (Gdiplus::REAL)h * 0.44f;

  switch (state->payload.style) {
  case FullScreenAnimStyle::AuroraCurtain:
    if (!isClamped) {
      accentCol = Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 45, 212, 191);
    }
    DrawFullAuroraCurtain(g, w, h, dpi, animPhase, fade, displayPctF);
    pctSizeDip = 114.0f;
    break;
  case FullScreenAnimStyle::WinterFrost:
    accentCol = Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 246, 196, 83);
    DrawFullWinterFrost(g, w, h, dpi, animPhase, fade, displayPctF);
    pctSizeDip = 96.0f;
    break;
  case FullScreenAnimStyle::AmoledMinimal:
    if (!isClamped) {
      accentCol = Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 0, 232, 255);
    }
    DrawFullAmoledMinimal(g, w, h, dpi, fade, displayPctF, accentCol);
    pctSizeDip = 128.0f;
    centerY = (Gdiplus::REAL)h * 0.46f;
    break;
  case FullScreenAnimStyle::SpectrumStage:
    if (!isClamped) {
      accentCol = Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 129, 140, 248);
    }
    DrawFullSpectrumStage(g, w, h, dpi, animPhase, fade, displayPctF,
                          accentCol);
    pctSizeDip = 112.0f;
    centerY = (Gdiplus::REAL)h * 0.36f;
    break;
  case FullScreenAnimStyle::CinematicRing:
  default:
    DrawFullCinematicRing(g, w, h, dpi, animPhase, fade, displayPctF,
                          accentCol);
    pctSizeDip = 96.0f;
    break;
  }

  Gdiplus::FontFamily ff(L"Segoe UI");
  Gdiplus::StringFormat fmt;
  fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
  fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
  fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
  fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

  Gdiplus::REAL cx = (Gdiplus::REAL)w * 0.5f;
  Gdiplus::Font pctFont(&ff, pctSizeDip * (Gdiplus::REAL)dpi / 96.0f,
                        Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
  Gdiplus::SolidBrush pctBrush(
      Gdiplus::Color(ScaleWaveAlpha(255.0f, fade), 252, 254, 255));
  std::wstring pctStr = std::to_wstring(displayPct) + L"%";
  Gdiplus::RectF pctRect(cx - (Gdiplus::REAL)MulDiv(260, dpi, 96),
                         centerY - (Gdiplus::REAL)MulDiv(76, dpi, 96),
                         (Gdiplus::REAL)MulDiv(520, dpi, 96),
                         (Gdiplus::REAL)MulDiv(152, dpi, 96));
  g.DrawString(pctStr.c_str(), -1, &pctFont, pctRect, &fmt, &pctBrush);

  Gdiplus::REAL infoTop = (state->payload.style == FullScreenAnimStyle::CinematicRing ||
                           state->payload.style == FullScreenAnimStyle::WinterFrost)
                              ? (centerY + (Gdiplus::REAL)MulDiv(182, dpi, 96))
                              : (centerY + (Gdiplus::REAL)MulDiv(84, dpi, 96));

  Gdiplus::Font devFont(&ff, (Gdiplus::REAL)MulDiv(24, dpi, 96),
                        Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
  Gdiplus::SolidBrush devBrush(accentCol);
  Gdiplus::RectF devRect(cx - (Gdiplus::REAL)MulDiv(420, dpi, 96), infoTop,
                         (Gdiplus::REAL)MulDiv(840, dpi, 96),
                         (Gdiplus::REAL)MulDiv(38, dpi, 96));
  g.DrawString(state->payload.deviceName.c_str(), -1, &devFont, devRect, &fmt,
               &devBrush);

  Gdiplus::Font subFont(&ff, (Gdiplus::REAL)MulDiv(16, dpi, 96),
                        Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
  Gdiplus::SolidBrush subBrush(
      Gdiplus::Color(ScaleWaveAlpha(215.0f, fade), 205, 215, 232));
  Gdiplus::RectF subRect(cx - (Gdiplus::REAL)MulDiv(420, dpi, 96),
                         infoTop + (Gdiplus::REAL)MulDiv(40, dpi, 96),
                         (Gdiplus::REAL)MulDiv(840, dpi, 96),
                         (Gdiplus::REAL)MulDiv(28, dpi, 96));
  g.DrawString(state->payload.subtitle.c_str(), -1, &subFont, subRect, &fmt,
               &subBrush);
}

static void PresentFullScreenFrame(HWND hwnd, FullScreenState *state,
                                   float surgeT, float animPhase, float fade) {
  int w = (int)(state->bounds.right - state->bounds.left);
  int h = (int)(state->bounds.bottom - state->bounds.top);
  if (!EnsureFullScreenDib(state, w, h)) {
    return;
  }

  HDC screenDC = GetDC(NULL);
  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, state->dib);

  {
    Gdiplus::Graphics g(memDC);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    RenderFullScreenOverlayContent(g, state, surgeT, animPhase, fade);
  }

  POINT ptSrc = {0, 0};
  POINT ptDst = {state->bounds.left, state->bounds.top};
  SIZE sz = {w, h};
  BLENDFUNCTION bf = {};
  bf.BlendOp = AC_SRC_OVER;
  bf.SourceConstantAlpha = 255;
  bf.AlphaFormat = AC_SRC_ALPHA;
  UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf,
                      ULW_ALPHA);

  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }
}

static LRESULT CALLBACK FullScreenAnimWndProc(HWND hwnd, UINT msg,
                                                WPARAM wParam, LPARAM lParam) {
  FullScreenState *state =
      (FullScreenState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

  switch (msg) {
  case WM_CREATE:
    state = new FullScreenState{};
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)state);
    return 0;

  case WM_APP_SHOW_FULL_ANIM: {
    FullScreenPayload *payload = (FullScreenPayload *)lParam;
    if (!payload) {
      return 0;
    }
    if (state) {
      KillTimer(hwnd, kFullAnimTimerId);
      state->payload = *payload;
      state->dpi = GetEffectiveWindowDpi(hwnd);
      state->bounds = ComputeFullScreenBounds();
      state->startTick = GetTickCount64();
      state->active = true;
      int w = (int)(state->bounds.right - state->bounds.left);
      int h = (int)(state->bounds.bottom - state->bounds.top);
      SetWindowPos(hwnd, HWND_TOPMOST, state->bounds.left, state->bounds.top,
                   w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
      PresentFullScreenFrame(hwnd, state, 0.08f, 0.0f, 0.25f);
      SetTimer(hwnd, kFullAnimTimerId, 16, NULL);
    }
    delete payload;
    return 0;
  }

  case WM_TIMER: {
    if (wParam != kFullAnimTimerId || !state || !state->active) {
      return 0;
    }
    ULONGLONG elapsed = GetTickCount64() - state->startTick;
    ULONGLONG totalMs =
        (ULONGLONG)std::clamp(state->payload.durationMs, 800, 4000);
    if (elapsed >= totalMs) {
      KillTimer(hwnd, kFullAnimTimerId);
      ShowWindow(hwnd, SW_HIDE);
      state->active = false;
      ReleaseFullScreenDib(state);
      return 0;
    }
    float surgeT = std::clamp((float)elapsed / 520.0f, 0.0f, 1.0f);
    float fade = 1.0f;
    if (elapsed < 220) {
      fade = std::clamp((float)elapsed / 220.0f, 0.05f, 1.0f);
    } else if (elapsed > (totalMs - 360)) {
      fade = std::clamp((float)(totalMs - elapsed) / 360.0f, 0.0f, 1.0f);
    }
    PresentFullScreenFrame(hwnd, state, surgeT, (float)elapsed * 0.006f, fade);
    return 0;
  }

  case WM_CLOSE:
    KillTimer(hwnd, kFullAnimTimerId);
    DestroyWindow(hwnd);
    return 0;

  case WM_DESTROY:
    if (state) {
      ReleaseFullScreenDib(state);
      delete state;
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
    }
    return 0;

  default:
    return DefWindowProcW(hwnd, msg, wParam, lParam);
  }
}

static DWORD WINAPI HudThreadProc(LPVOID lpParam) {
  HANDLE hReadyEvent = (HANDLE)lpParam;
  Gdiplus::GdiplusStartupInput gdipInput;
  ULONG_PTR gdipToken = 0;
  Gdiplus::Status st = Gdiplus::GdiplusStartup(&gdipToken, &gdipInput, nullptr);
  if (st != Gdiplus::Ok) {
    Wh_Log(L"GdiplusStartup failed: %d", (int)st);
    if (hReadyEvent) {
      SetEvent(hReadyEvent);
    }
    return 1;
  }

  HINSTANCE hInst = GetModuleHandleW(NULL);
  WNDCLASSEXW wc = {};
  wc.cbSize = sizeof(WNDCLASSEXW);
  wc.lpfnWndProc = HudWndProc;
  wc.hInstance = hInst;
  wc.lpszClassName = kHudWindowClass;

  ATOM atom = RegisterClassExW(&wc);
  HWND hwnd = NULL;
  if (atom) {
    hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
            WS_EX_NOACTIVATE,
        kHudWindowClass, L"", WS_POPUP, 0, 0, 1, 1, NULL, NULL, hInst, NULL);
  }

  WNDCLASSEXW waveWc = {};
  waveWc.cbSize = sizeof(WNDCLASSEXW);
  waveWc.lpfnWndProc = TaskbarWaveWndProc;
  waveWc.hInstance = hInst;
  waveWc.lpszClassName = kWaveWindowClass;

  ATOM waveAtom = RegisterClassExW(&waveWc);
  HWND waveHwnd = NULL;
  if (waveAtom) {
    waveHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
            WS_EX_NOACTIVATE,
        kWaveWindowClass, L"", WS_POPUP, 0, 0, 1, 1, NULL, NULL, hInst, NULL);
  }

  WNDCLASSEXW fullWc = {};
  fullWc.cbSize = sizeof(WNDCLASSEXW);
  fullWc.lpfnWndProc = FullScreenAnimWndProc;
  fullWc.hInstance = hInst;
  fullWc.lpszClassName = kFullWindowClass;

  ATOM fullAtom = RegisterClassExW(&fullWc);
  HWND fullHwnd = NULL;
  if (fullAtom) {
    fullHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST |
            WS_EX_NOACTIVATE,
        kFullWindowClass, L"", WS_POPUP, 0, 0, 1, 1, NULL, NULL, hInst, NULL);
  }

  AcquireSRWLockExclusive(&g_hudLock);
  g_hudHwnd = hwnd;
  g_waveHwnd = waveHwnd;
  g_fullHwnd = fullHwnd;
  ReleaseSRWLockExclusive(&g_hudLock);

  if (hReadyEvent) {
    SetEvent(hReadyEvent);
  }

  if (hwnd) {
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
      TranslateMessage(&msg);
      DispatchMessageW(&msg);
    }
  }

  AcquireSRWLockExclusive(&g_hudLock);
  g_hudHwnd = NULL;
  g_waveHwnd = NULL;
  g_fullHwnd = NULL;
  ReleaseSRWLockExclusive(&g_hudLock);

  if (fullAtom) {
    UnregisterClassW(kFullWindowClass, hInst);
  }
  if (waveAtom) {
    UnregisterClassW(kWaveWindowClass, hInst);
  }
  if (atom) {
    UnregisterClassW(kHudWindowClass, hInst);
  }
  Gdiplus::GdiplusShutdown(gdipToken);
  return 0;
}

static void StartHudThread() {
  HANDLE hReadyEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
  g_hHudThread =
      CreateThread(NULL, 0, HudThreadProc, (LPVOID)hReadyEvent, 0, NULL);
  if (g_hHudThread && hReadyEvent) {
    WaitForSingleObject(hReadyEvent, INFINITE);
  }
  if (hReadyEvent) {
    CloseHandle(hReadyEvent);
  }
}

static void StopHudThread() {
  HWND hwnd = NULL;
  HWND waveHwnd = NULL;
  HWND fullHwnd = NULL;
  AcquireSRWLockExclusive(&g_hudLock);
  hwnd = g_hudHwnd;
  waveHwnd = g_waveHwnd;
  fullHwnd = g_fullHwnd;
  g_hudHwnd = NULL;
  g_waveHwnd = NULL;
  g_fullHwnd = NULL;
  ReleaseSRWLockExclusive(&g_hudLock);

  if (fullHwnd) {
    PostMessageW(fullHwnd, WM_CLOSE, 0, 0);
  }
  if (waveHwnd) {
    PostMessageW(waveHwnd, WM_CLOSE, 0, 0);
  }
  if (hwnd) {
    PostMessageW(hwnd, WM_CLOSE, 0, 0);
  }
  if (g_hHudThread) {
    WaitForSingleObject(g_hHudThread, 3000);
    CloseHandle(g_hHudThread);
    g_hHudThread = NULL;
  }
}

static void ShowHudNotification(const std::wstring &title,
                                const std::wstring &subtitle,
                                const std::wstring &badgeText,
                                int volumePercent, HudAccent accent) {
  AcquireSRWLockShared(&g_lock);
  BOOL enabled = g_showHudToast;
  int durationMs = g_hudDurationMs;
  HudCorner corner = g_hudCorner;
  HudTheme theme = g_hudTheme;
  bool coolAnimation = (g_coolAnimation != FALSE);
  ReleaseSRWLockShared(&g_lock);

  if (!enabled) {
    return;
  }

  AcquireSRWLockShared(&g_hudLock);
  HWND hwnd = g_hudHwnd;
  ReleaseSRWLockShared(&g_hudLock);

  if (!hwnd) {
    return;
  }

  HudToastPayload *payload =
      new HudToastPayload{title,  subtitle,   badgeText, volumePercent,
                          accent, durationMs, corner,    theme,
                          coolAnimation};
  if (!PostMessageW(hwnd, WM_APP_SHOW_HUD, 0, (LPARAM)payload)) {
    delete payload;
  }
}

static void ShowTaskbarWaveNotification(const std::wstring &deviceName,
                                        int volumePercent, HudAccent accent) {
  AcquireSRWLockShared(&g_lock);
  BOOL enabled = g_taskbarWave;
  HudTheme theme = g_hudTheme;
  TaskbarWaveStyle waveStyle = g_taskbarWaveStyle;
  ReleaseSRWLockShared(&g_lock);

  if (!enabled || volumePercent < 0) {
    return;
  }

  AcquireSRWLockShared(&g_hudLock);
  HWND waveHwnd = g_waveHwnd;
  ReleaseSRWLockShared(&g_hudLock);

  if (!waveHwnd) {
    return;
  }

  TaskbarWavePayload *payload =
      new TaskbarWavePayload{deviceName, volumePercent, accent, theme, waveStyle};
  if (!PostMessageW(waveHwnd, WM_APP_SHOW_TASKBAR_WAVE, 0, (LPARAM)payload)) {
    delete payload;
  }
}

static BOOL IsFullScreenAnimEnabled() {
  AcquireSRWLockShared(&g_lock);
  BOOL enabled = g_fullScreenAnim;
  ReleaseSRWLockShared(&g_lock);
  return enabled;
}

static void ShowFullScreenNotification(const std::wstring &deviceName,
                                       const std::wstring &subtitle,
                                       int volumePercent, HudAccent accent) {
  AcquireSRWLockShared(&g_lock);
  BOOL enabled = g_fullScreenAnim;
  FullScreenAnimStyle style = g_fullScreenAnimStyle;
  int durationMs = g_fullScreenDurationMs;
  ReleaseSRWLockShared(&g_lock);

  if (!enabled || volumePercent < 0) {
    return;
  }

  AcquireSRWLockShared(&g_hudLock);
  HWND fullHwnd = g_fullHwnd;
  ReleaseSRWLockShared(&g_hudLock);

  if (!fullHwnd) {
    return;
  }

  FullScreenPayload *payload = new FullScreenPayload{
      deviceName, subtitle, volumePercent, accent, style, durationMs};
  if (!PostMessageW(fullHwnd, WM_APP_SHOW_FULL_ANIM, 0, (LPARAM)payload)) {
    delete payload;
  }
}

// Thread that enumerates all active playback devices and exports them to
// clipboard
static DWORD WINAPI ExportDevicesThread(LPVOID /*lpParam*/) {
  HRESULT hrCom = CoInitializeEx(NULL, COINIT_MULTITHREADED);
  if (FAILED(hrCom)) {
    Wh_Log(L"CoInitializeEx failed in ExportDevicesThread: 0x%08X", hrCom);
    return 1;
  }

  IMMDeviceEnumerator *pEnum = NULL;
  HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void **)&pEnum);
  if (FAILED(hr) || !pEnum) {
    Wh_Log(L"ExportDevicesThread: CoCreateInstance MMDeviceEnumerator failed: "
           L"0x%08X",
           hr);
    CoUninitialize();
    return 1;
  }

  IMMDeviceCollection *pCollection = NULL;
  hr = pEnum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &pCollection);
  if (FAILED(hr) || !pCollection) {
    Wh_Log(L"ExportDevicesThread: EnumAudioEndpoints failed: 0x%08X", hr);
    pEnum->Release();
    CoUninitialize();
    return 1;
  }

  UINT count = 0;
  hr = pCollection->GetCount(&count);
  if (FAILED(hr)) {
    Wh_Log(L"ExportDevicesThread: GetCount failed: 0x%08X", hr);
    pCollection->Release();
    pEnum->Release();
    CoUninitialize();
    return 1;
  }

  std::wstring clipText;
  clipText +=
      L"=== Safe Device Volume Presets: Connected Playback Devices ===\r\n\r\n";

  for (UINT i = 0; i < count; i++) {
    IMMDevice *pDev = NULL;
    if (SUCCEEDED(pCollection->Item(i, &pDev)) && pDev) {
      WCHAR szName[256] = L"Unknown Device";
      IPropertyStore *pProps = NULL;
      if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pProps)) && pProps) {
        PROPVARIANT var;
        PropVariantInit(&var);
        if (SUCCEEDED(pProps->GetValue(PKEY_Device_FriendlyName, &var))) {
          if (var.vt == VT_LPWSTR && var.pwszVal) {
            wcsncpy_s(szName, var.pwszVal, _TRUNCATE);
          }
          PropVariantClear(&var);
        }
        pProps->Release();
      }

      float fVol = 0.0f;
      IAudioEndpointVolume *pEndpointVol = NULL;
      if (SUCCEEDED(pDev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                   NULL, (void **)&pEndpointVol))) {
        pEndpointVol->GetMasterVolumeLevelScalar(&fVol);
        pEndpointVol->Release();
      }

      std::wstring keyword = GetSuggestedKeyword(szName);
      int volPercent = (int)(fVol * 100.0f + 0.5f);

      Wh_Log(L"ExportDevicesThread: Device #%u: \"%s\" (Current Volume: %d%%, "
             L"Suggested Rule Keyword: \"%s\")",
             i + 1, szName, volPercent, keyword.c_str());

      clipText +=
          L"Device " + std::to_wstring(i + 1) + L": " + szName + L"\r\n";
      clipText +=
          L"  Current Volume: " + std::to_wstring(volPercent) + L"%\r\n";
      clipText += L"  Suggested Rule Keyword: " + keyword + L"\r\n\r\n";

      pDev->Release();
    }
  }

  clipText +=
      L"==============================================================\r\n";
  clipText += L"Instructions:\r\n";
  clipText += L"Copy any 'Suggested Rule Keyword' or device name above,\r\n";
  clipText += L"then paste it into 'Custom Device Presets' in Windhawk mod "
              L"settings.\r\n";

  pCollection->Release();
  pEnum->Release();
  CoUninitialize();

  // Create a temporary message-only owner window so
  // EmptyClipboard/SetClipboardData always operate with a valid HWND rather
  // than NULL.
  HWND hwndClip = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0,
                                  HWND_MESSAGE, NULL, NULL, NULL);

  bool clipboardOpened = false;
  DWORD clipErr = 0;
  for (int retry = 0; retry < 5; retry++) {
    if (OpenClipboard(hwndClip)) {
      clipboardOpened = true;
      break;
    }
    clipErr = GetLastError();
    DWORD waitRes =
        g_hStopEvent ? WaitForSingleObject(g_hStopEvent, 50) : WAIT_TIMEOUT;
    if (waitRes == WAIT_OBJECT_0) {
      break;
    }
    if (!g_hStopEvent) {
      Sleep(50);
    }
  }

  bool copied = false;
  if (clipboardOpened) {
    if (EmptyClipboard()) {
      size_t bytes = (clipText.length() + 1) * sizeof(wchar_t);
      HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
      if (hMem) {
        void *pMem = GlobalLock(hMem);
        if (pMem) {
          memcpy(pMem, clipText.c_str(), bytes);
          GlobalUnlock(hMem);
          if (SetClipboardData(CF_UNICODETEXT, hMem)) {
            copied = true;
          } else {
            clipErr = GetLastError();
            GlobalFree(hMem);
          }
        } else {
          clipErr = GetLastError();
          GlobalFree(hMem);
        }
      } else {
        clipErr = GetLastError();
      }
    } else {
      clipErr = GetLastError();
    }
    CloseClipboard();
  }

  if (hwndClip) {
    DestroyWindow(hwndClip);
  }

  if (copied) {
    Wh_Log(
        L"ExportDevicesThread: Successfully copied %u device(s) to clipboard.",
        count);
    ShowHudNotification(
        L"Audio Devices Copied",
        L"Copied " + std::to_wstring(count) + L" rule keyword(s) to clipboard",
        std::to_wstring(count) + L" DEV", -1, HudAccent::SwitchGuardBlue);
  } else if (!clipboardOpened) {
    Wh_Log(L"ExportDevicesThread: Failed to open clipboard (error=%lu). See "
           L"detected device list logged above.",
           clipErr);
  } else {
    Wh_Log(L"ExportDevicesThread: Failed to copy %u device(s) to clipboard "
           L"(error=%lu). See detected device list logged above.",
           count, clipErr);
  }

  return copied ? 0 : 1;
}

static void QueueAudioEvent(AudioEventType type, LPCWSTR deviceId, ERole role) {
  AcquireSRWLockExclusive(&g_queueLock);
  g_pendingEvents.push_back({type, deviceId ? deviceId : L"", role});
  ReleaseSRWLockExclusive(&g_queueLock);
  SetEvent(g_hWorkEvent);
}

static BOOL s_prevDetectSetting = FALSE;

static void LoadSettings(bool settingsChanged) {
  BOOL detectDevices = Wh_GetIntSetting(L"detectConnectedDevices");
  if (settingsChanged && detectDevices && !s_prevDetectSetting) {
    if (g_hExportThread) {
      WaitForSingleObject(g_hExportThread, INFINITE);
      CloseHandle(g_hExportThread);
      g_hExportThread = NULL;
    }
    g_hExportThread = CreateThread(NULL, 0, ExportDevicesThread, NULL, 0, NULL);
    if (!g_hExportThread) {
      Wh_Log(L"CreateThread failed for ExportDevicesThread: %lu",
             GetLastError());
    }
  }
  s_prevDetectSetting = detectDevices;

  AcquireSRWLockExclusive(&g_lock);

  g_defaultVolume = std::clamp(Wh_GetIntSetting(L"defaultVolume"), 0, 100);
  g_minVolumeLimit = std::clamp(Wh_GetIntSetting(L"minVolumeLimit"), 0, 100);
  g_maxVolumeLimit = std::clamp(Wh_GetIntSetting(L"maxVolumeLimit"), 0, 100);
  bool minClampedToMax = false;
  if (g_minVolumeLimit > g_maxVolumeLimit) {
    g_minVolumeLimit = g_maxVolumeLimit;
    minClampedToMax = true;
  }

  g_applyToAllDevices = Wh_GetIntSetting(L"applyToAllDevices");
  g_autoUnmute = Wh_GetIntSetting(L"autoUnmute");
  g_applyOnStartup = Wh_GetIntSetting(L"applyOnStartup");
  g_preventOutputAutoSwitch = Wh_GetIntSetting(L"preventOutputAutoSwitch");
  g_liveCeilingLock = Wh_GetIntSetting(L"liveCeilingLock");
  g_showHudToast = Wh_GetIntSetting(L"miniHud.enabled");
  g_coolAnimation = Wh_GetIntSetting(L"miniHud.coolAnimation");
  g_taskbarWave = Wh_GetIntSetting(L"miniHud.taskbarWave");
  WindhawkUtils::StringSetting waveStyleSetting =
      WindhawkUtils::StringSetting::make(L"miniHud.waveStyle");
  if (wcscmp(waveStyleSetting.get(), L"equalizer") == 0) {
    g_taskbarWaveStyle = TaskbarWaveStyle::Equalizer;
  } else if (wcscmp(waveStyleSetting.get(), L"winterSnow") == 0) {
    g_taskbarWaveStyle = TaskbarWaveStyle::WinterSnow;
  } else if (wcscmp(waveStyleSetting.get(), L"pulseBeam") == 0) {
    g_taskbarWaveStyle = TaskbarWaveStyle::PulseBeam;
  } else if (wcscmp(waveStyleSetting.get(), L"rippleDrop") == 0) {
    g_taskbarWaveStyle = TaskbarWaveStyle::RippleDrop;
  } else if (wcscmp(waveStyleSetting.get(), L"auroraRibbon") == 0) {
    g_taskbarWaveStyle = TaskbarWaveStyle::AuroraRibbon;
  } else if (wcscmp(waveStyleSetting.get(), L"particles") == 0) {
    g_taskbarWaveStyle = TaskbarWaveStyle::Particles;
  } else {
    g_taskbarWaveStyle = TaskbarWaveStyle::LiquidWave;
  }

  g_fullScreenAnim = Wh_GetIntSetting(L"fullScreenAnim.enabled");
  WindhawkUtils::StringSetting fullStyleSetting =
      WindhawkUtils::StringSetting::make(L"fullScreenAnim.style");
  if (wcscmp(fullStyleSetting.get(), L"auroraCurtain") == 0) {
    g_fullScreenAnimStyle = FullScreenAnimStyle::AuroraCurtain;
  } else if (wcscmp(fullStyleSetting.get(), L"winterFrost") == 0) {
    g_fullScreenAnimStyle = FullScreenAnimStyle::WinterFrost;
  } else if (wcscmp(fullStyleSetting.get(), L"amoledMinimal") == 0) {
    g_fullScreenAnimStyle = FullScreenAnimStyle::AmoledMinimal;
  } else if (wcscmp(fullStyleSetting.get(), L"spectrumStage") == 0) {
    g_fullScreenAnimStyle = FullScreenAnimStyle::SpectrumStage;
  } else {
    g_fullScreenAnimStyle = FullScreenAnimStyle::CinematicRing;
  }
  g_fullScreenDurationMs =
      std::clamp(Wh_GetIntSetting(L"fullScreenAnim.durationMs"), 800, 4000);
  WindhawkUtils::StringSetting hudThemeSetting =
      WindhawkUtils::StringSetting::make(L"miniHud.theme");
  if (wcscmp(hudThemeSetting.get(), L"light") == 0) {
    g_hudTheme = HudTheme::Light;
  } else if (wcscmp(hudThemeSetting.get(), L"win11") == 0) {
    g_hudTheme = HudTheme::Win11Mica;
  } else if (wcscmp(hudThemeSetting.get(), L"win10") == 0) {
    g_hudTheme = HudTheme::Win10Sharp;
  } else if (wcscmp(hudThemeSetting.get(), L"win7Aero") == 0) {
    g_hudTheme = HudTheme::Win7Aero;
  } else if (wcscmp(hudThemeSetting.get(), L"acrylic") == 0) {
    g_hudTheme = HudTheme::DarkAcrylic;
  } else if (wcscmp(hudThemeSetting.get(), L"frostedGlass") == 0) {
    g_hudTheme = HudTheme::FrostedGlass;
  } else if (wcscmp(hudThemeSetting.get(), L"smokedGlass") == 0) {
    g_hudTheme = HudTheme::SmokedGlass;
  } else if (wcscmp(hudThemeSetting.get(), L"midnight") == 0) {
    g_hudTheme = HudTheme::Midnight;
  } else if (wcscmp(hudThemeSetting.get(), L"highContrast") == 0) {
    g_hudTheme = HudTheme::HighContrast;
  } else if (wcscmp(hudThemeSetting.get(), L"christmas") == 0) {
    g_hudTheme = HudTheme::WinterChristmas;
  } else if (wcscmp(hudThemeSetting.get(), L"amoled") == 0) {
    g_hudTheme = HudTheme::Amoled;
  } else if (wcscmp(hudThemeSetting.get(), L"nord") == 0) {
    g_hudTheme = HudTheme::NordPolar;
  } else if (wcscmp(hudThemeSetting.get(), L"cyberpunk") == 0) {
    g_hudTheme = HudTheme::CyberNeon;
  } else if (wcscmp(hudThemeSetting.get(), L"crimsonRuby") == 0) {
    g_hudTheme = HudTheme::ObsidianCrimson;
  } else if (wcscmp(hudThemeSetting.get(), L"sunsetGold") == 0) {
    g_hudTheme = HudTheme::WarmDusk;
  } else {
    g_hudTheme = HudTheme::Dark;
  }
  g_hudDurationMs =
      std::clamp(Wh_GetIntSetting(L"miniHud.durationMs"), 500, 5000);

  WindhawkUtils::StringSetting hudCornerSetting =
      WindhawkUtils::StringSetting::make(L"miniHud.corner");
  if (wcscmp(hudCornerSetting.get(), L"bottomLeft") == 0) {
    g_hudCorner = HudCorner::BottomLeft;
  } else if (wcscmp(hudCornerSetting.get(), L"topRight") == 0) {
    g_hudCorner = HudCorner::TopRight;
  } else if (wcscmp(hudCornerSetting.get(), L"topLeft") == 0) {
    g_hudCorner = HudCorner::TopLeft;
  } else {
    g_hudCorner = HudCorner::BottomRight;
  }

  g_rules.clear();
  for (int i = 0; i < 100; i++) {
    WindhawkUtils::StringSetting ruleName =
        WindhawkUtils::StringSetting::make(L"deviceRules[%d].name", i);
    if (!*ruleName.get()) {
      continue;
    }

    int ruleVol =
        std::clamp(Wh_GetIntSetting(L"deviceRules[%d].volume", i), 0, 100);

    DeviceRule rule;
    rule.originalName = ruleName.get();
    rule.nameLower = ToLower(ruleName.get());
    rule.tokens = GetTokens(rule.nameLower);
    rule.volume = ruleVol;
    g_rules.push_back(rule);
  }

  int defVol = g_defaultVolume;
  int minLimit = g_minVolumeLimit;
  int maxLimit = g_maxVolumeLimit;
  BOOL applyAll = g_applyToAllDevices;
  BOOL applyStartup = g_applyOnStartup;
  BOOL preventSwitch = g_preventOutputAutoSwitch;
  BOOL liveCeiling = g_liveCeilingLock;
  BOOL coolAnim = g_coolAnimation;
  BOOL taskbarWave = g_taskbarWave;
  size_t rulesCount = g_rules.size();

  ReleaseSRWLockExclusive(&g_lock);

  if (minClampedToMax) {
    Wh_Log(L"Warning: Minimum Volume exceeded Max Volume; clamped Minimum "
           L"Volume to %d%%.",
           minLimit);
  }
  Wh_Log(
      L"Settings loaded. Default Vol: %d%%, Min Limit: %d%%, Max Limit: %d%%, "
      L"Apply All: %d, Startup: %d, Prevent Switch: %d, Live Ceiling: %d, "
      L"Cool Anim: %d, Taskbar Wave: %d, Rules count: %zu",
      defVol, minLimit, maxLimit, applyAll, applyStartup, preventSwitch,
      liveCeiling, coolAnim, taskbarWave, rulesCount);

  if (settingsChanged && g_hWorkEvent) {
    QueueAudioEvent(AudioEventType::RefreshCeilingMonitor, NULL, eMultimedia);
  }
}

static void ApplyVolumeToDevice(LPCWSTR pwstrDeviceId,
                                ApplyReason reason = ApplyReason::Switch) {
  if (!pwstrDeviceId || !*pwstrDeviceId || !g_pEnumerator) {
    return;
  }

  ULONGLONG currentTick = GetTickCount64();

  // Check debounce (ignore duplicate notifications for same device within 1.5s)
  if (g_lastDeviceId == pwstrDeviceId &&
      (currentTick - g_lastApplyTick) < 1500) {
    return;
  }
  g_lastDeviceId = pwstrDeviceId;
  g_lastApplyTick = currentTick;

  IMMDevice *pDevice = NULL;
  HRESULT hr = g_pEnumerator->GetDevice(pwstrDeviceId, &pDevice);
  if (FAILED(hr) || !pDevice) {
    return;
  }

  g_lastDisconnectHudTicks.erase(pwstrDeviceId);
  // Ensure it is a render (playback) endpoint, not an input/mic device
  IMMEndpoint *pEndpoint = NULL;
  hr = pDevice->QueryInterface(__uuidof(IMMEndpoint), (void **)&pEndpoint);
  if (SUCCEEDED(hr) && pEndpoint) {
    EDataFlow flow;
    hr = pEndpoint->GetDataFlow(&flow);
    pEndpoint->Release();
    if (SUCCEEDED(hr) && flow != eRender) {
      pDevice->Release();
      return;
    }
  }

  // Retrieve device properties (friendly name, interface name, description)
  WCHAR szFriendlyName[256] = L"Unknown Device";
  WCHAR szInterfaceName[256] = L"";
  WCHAR szDeviceDesc[256] = L"";

  IPropertyStore *pProps = NULL;
  hr = pDevice->OpenPropertyStore(STGM_READ, &pProps);
  if (SUCCEEDED(hr) && pProps) {
    PROPVARIANT var;
    PropVariantInit(&var);

    if (SUCCEEDED(pProps->GetValue(PKEY_Device_FriendlyName, &var)) &&
        var.vt == VT_LPWSTR && var.pwszVal) {
      wcsncpy_s(szFriendlyName, var.pwszVal, _TRUNCATE);
    }
    PropVariantClear(&var);

    if (SUCCEEDED(pProps->GetValue(PKEY_DeviceInterface_FriendlyName, &var)) &&
        var.vt == VT_LPWSTR && var.pwszVal) {
      wcsncpy_s(szInterfaceName, var.pwszVal, _TRUNCATE);
    }
    PropVariantClear(&var);

    if (SUCCEEDED(pProps->GetValue(PKEY_Device_DeviceDesc, &var)) &&
        var.vt == VT_LPWSTR && var.pwszVal) {
      wcsncpy_s(szDeviceDesc, var.pwszVal, _TRUNCATE);
    }
    PropVariantClear(&var);

    pProps->Release();
  }

  Wh_Log(L"[Audio Event] Device connected: Friendly=\"%s\", Interface=\"%s\", "
         L"Desc=\"%s\"",
         szFriendlyName, szInterfaceName, szDeviceDesc);
  g_renderDeviceNames[pwstrDeviceId] = szFriendlyName;
  g_activeRenderDevices.insert(pwstrDeviceId);

  int ruleTarget = -1;
  std::wstring matchedRuleName;

  AcquireSRWLockShared(&g_lock);
  int minLimit = g_minVolumeLimit;
  int maxLimit = g_maxVolumeLimit;
  BOOL applyAll = g_applyToAllDevices;
  int defaultVol = g_defaultVolume;
  BOOL doUnmute = g_autoUnmute;

  // Pass 1: Direct substring match across all custom rules first
  for (const auto &rule : g_rules) {
    if (CheckCandidateMatch(szFriendlyName, rule, false) ||
        CheckCandidateMatch(szInterfaceName, rule, false) ||
        CheckCandidateMatch(szDeviceDesc, rule, false)) {
      ruleTarget = rule.volume;
      matchedRuleName = rule.originalName;
      break;
    }
  }

  // Pass 2: Fall back to token match if no custom rule matched direct substring
  if (ruleTarget == -1) {
    for (const auto &rule : g_rules) {
      if (CheckCandidateMatch(szFriendlyName, rule, true) ||
          CheckCandidateMatch(szInterfaceName, rule, true) ||
          CheckCandidateMatch(szDeviceDesc, rule, true)) {
        ruleTarget = rule.volume;
        matchedRuleName = rule.originalName;
        break;
      }
    }
  }
  ReleaseSRWLockShared(&g_lock);

  bool hasSafetyRange = (minLimit > 0 || maxLimit < 100);
  if (ruleTarget < 0 && !applyAll && !hasSafetyRange) {
    pDevice->Release();
    return;
  }

  // Activate volume control interface and apply preset or safety limits
  IAudioEndpointVolume *pEndpointVolume = NULL;
  hr = pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, NULL,
                         (void **)&pEndpointVolume);
  if (SUCCEEDED(hr) && pEndpointVolume) {
    int beforeVol = -1;
    float fBefore = 0.0f;
    if (SUCCEEDED(pEndpointVolume->GetMasterVolumeLevelScalar(&fBefore))) {
      beforeVol = std::clamp((int)(fBefore * 100.0f + 0.5f), 0, 100);
    }

    int finalTarget = -1;
    bool shouldApply = false;
    bool hitMinFloor = false;
    bool hitMaxCeiling = false;

    if (ruleTarget >= 0 || applyAll) {
      if (ruleTarget >= 0) {
        finalTarget = ruleTarget;
        Wh_Log(L"  -> Matched rule \"%s\" -> Target Volume: %d%%",
               matchedRuleName.c_str(), finalTarget);
      } else {
        finalTarget = defaultVol;
        Wh_Log(L"  -> No custom rule matched. Applying global default volume: "
               L"%d%%",
               finalTarget);
      }

      int clampedTarget = std::clamp(finalTarget, minLimit, maxLimit);
      if (clampedTarget != finalTarget) {
        Wh_Log(L"  -> Clamped target volume %d%% to safety limits [%d%%, %d%%] "
               L"-> %d%%",
               finalTarget, minLimit, maxLimit, clampedTarget);
        if (clampedTarget == maxLimit && finalTarget > maxLimit) {
          hitMaxCeiling = true;
        } else if (clampedTarget == minLimit && finalTarget < minLimit) {
          hitMinFloor = true;
        }
        finalTarget = clampedTarget;
      }
      shouldApply = true;
    } else if (beforeVol >= 0) {
      // No rule matched and applyToAllDevices is disabled: enforce Min/Max
      // range only
      int clampedCurrent = std::clamp(beforeVol, minLimit, maxLimit);
      if (clampedCurrent != beforeVol) {
        finalTarget = clampedCurrent;
        shouldApply = true;
        if (clampedCurrent == maxLimit && beforeVol > maxLimit) {
          hitMaxCeiling = true;
        } else if (clampedCurrent == minLimit && beforeVol < minLimit) {
          hitMinFloor = true;
        }
        Wh_Log(L"  -> Current volume %d%% outside safety limits [%d%%, %d%%] "
               L"-> %d%%",
               beforeVol, minLimit, maxLimit, finalTarget);
      } else {
        Wh_Log(L"  -> Current volume %d%% is within safety limits [%d%%, "
               L"%d%%], leaving unchanged.",
               beforeVol, minLimit, maxLimit);
      }
    } else {
      Wh_Log(L"  -> Failed to read current volume on \"%s\"", szFriendlyName);
    }

    if (shouldApply && finalTarget >= 0) {
      float scalar = (float)finalTarget / 100.0f;
      hr = pEndpointVolume->SetMasterVolumeLevelScalar(scalar,
                                                       &kModVolumeContextGuid);
      if (SUCCEEDED(hr)) {
        Wh_Log(L"  -> Volume successfully applied: %d%% on \"%s\"", finalTarget,
               szFriendlyName);

        std::wstring hudSub;
        HudAccent accent = HudAccent::ConnectedGreen;
        std::wstring badge = std::to_wstring(finalTarget) + L"%";
        std::wstring reasonPrefix =
            (reason == ApplyReason::Connect)
                ? L"Connected"
                : ((reason == ApplyReason::Startup) ? L"Startup"
                                                    : L"Output switched");

        if (hitMaxCeiling) {
          accent = HudAccent::LimitAmber;
          hudSub = (beforeVol >= 0 && beforeVol != finalTarget)
                       ? (L"Max limit \u00B7 Clamped from " +
                          std::to_wstring(beforeVol) + L"%")
                       : L"Max limit enforced";
        } else if (hitMinFloor) {
          accent = HudAccent::LimitAmber;
          hudSub = (beforeVol >= 0 && beforeVol != finalTarget)
                       ? (L"Min floor \u00B7 Boosted from " +
                          std::to_wstring(beforeVol) + L"%")
                       : L"Min floor enforced";
        } else if (beforeVol >= 0 && beforeVol != finalTarget) {
          hudSub = reasonPrefix + L" \u00B7 Preset from " +
                   std::to_wstring(beforeVol) + L"%";
        } else {
          hudSub = reasonPrefix + L" \u00B7 Preset active";
        }

        bool fullAnimActive = (reason == ApplyReason::Connect) &&
                              (IsFullScreenAnimEnabled() != FALSE);
        if (fullAnimActive) {
          ShowFullScreenNotification(szFriendlyName, hudSub, finalTarget,
                                     accent);
        } else {
          if (reason == ApplyReason::Connect) {
            ShowTaskbarWaveNotification(szFriendlyName, finalTarget, accent);
          }
          if (reason == ApplyReason::Connect ||
              (reason == ApplyReason::Switch &&
               (beforeVol != finalTarget || ruleTarget >= 0)) ||
              (reason == ApplyReason::Startup && beforeVol != finalTarget)) {
            ShowHudNotification(szFriendlyName, hudSub, badge, finalTarget,
                                accent);
          }
        }
      } else {
        Wh_Log(L"  -> Failed to set volume on \"%s\" (hr=0x%08X)",
               szFriendlyName, hr);
      }

      if (doUnmute) {
        pEndpointVolume->SetMute(FALSE, &kModVolumeContextGuid);
      }
    } else if (!shouldApply && beforeVol >= 0 &&
               reason == ApplyReason::Connect) {
      if (IsFullScreenAnimEnabled()) {
        ShowFullScreenNotification(szFriendlyName,
                                   L"Connected \u00B7 In safe range",
                                   beforeVol, HudAccent::ConnectedGreen);
      } else {
        ShowTaskbarWaveNotification(szFriendlyName, beforeVol,
                                    HudAccent::ConnectedGreen);
        ShowHudNotification(szFriendlyName, L"Connected \u00B7 In safe range",
                            std::to_wstring(beforeVol) + L"%", beforeVol,
                            HudAccent::ConnectedGreen);
      }
    }

    pEndpointVolume->Release();
  } else {
    Wh_Log(
        L"  -> Failed to activate IAudioEndpointVolume for \"%s\" (hr=0x%08X)",
        szFriendlyName, hr);
  }

  pDevice->Release();
}

class AudioNotificationClient : public IMMNotificationClient {
  LONG m_cRef;

public:
  AudioNotificationClient() : m_cRef(1) {}
  virtual ~AudioNotificationClient() {}

  STDMETHODIMP QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv)
      return E_POINTER;
    if (riid == __uuidof(IUnknown)) {
      *ppv = static_cast<IUnknown *>(this);
    } else if (riid == __uuidof(IMMNotificationClient)) {
      *ppv = static_cast<IMMNotificationClient *>(this);
    } else {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
  }

  STDMETHODIMP_(ULONG) AddRef() override {
    return InterlockedIncrement(&m_cRef);
  }

  STDMETHODIMP_(ULONG) Release() override {
    ULONG ulRef = InterlockedDecrement(&m_cRef);
    if (ulRef == 0) {
      delete this;
    }
    return ulRef;
  }

  // Called when a device state changes (e.g. plugged in / Bluetooth connected
  // -> ACTIVE)
  STDMETHODIMP OnDeviceStateChanged(LPCWSTR pwstrDeviceId,
                                    DWORD dwNewState) override {
    if (!pwstrDeviceId) {
      return S_OK;
    }
    if (dwNewState == DEVICE_STATE_ACTIVE) {
      Wh_Log(L"OnDeviceStateChanged (ACTIVE): %s", pwstrDeviceId);
      QueueAudioEvent(AudioEventType::DeviceActivated, pwstrDeviceId,
                      eMultimedia);
    } else {
      QueueAudioEvent(AudioEventType::DeviceDisconnected, pwstrDeviceId,
                      eMultimedia);
    }
    return S_OK;
  }

  STDMETHODIMP OnDeviceAdded(LPCWSTR pwstrDeviceId) override {
    if (pwstrDeviceId) {
      QueueAudioEvent(AudioEventType::DeviceAdded, pwstrDeviceId, eMultimedia);
    }
    return S_OK;
  }

  STDMETHODIMP OnDeviceRemoved(LPCWSTR pwstrDeviceId) override {
    if (pwstrDeviceId) {
      QueueAudioEvent(AudioEventType::DeviceDisconnected, pwstrDeviceId,
                      eMultimedia);
    }
    return S_OK;
  }

  // Called when the default output device switches
  STDMETHODIMP OnDefaultDeviceChanged(EDataFlow flow, ERole role,
                                      LPCWSTR pwstrDeviceId) override {
    if (flow == eRender) {
      Wh_Log(L"OnDefaultDeviceChanged (Render, role=%d): %s", role,
             pwstrDeviceId ? pwstrDeviceId : L"(none)");
      QueueAudioEvent(AudioEventType::DefaultChanged, pwstrDeviceId, role);
    }
    return S_OK;
  }

  STDMETHODIMP OnPropertyValueChanged(LPCWSTR /*pwstrDeviceId*/,
                                      const PROPERTYKEY /*key*/) override {
    return S_OK;
  }
};

static AudioNotificationClient *g_pClient = NULL;

class VolumeCeilingCallback : public IAudioEndpointVolumeCallback {
  LONG m_cRef;

public:
  VolumeCeilingCallback() : m_cRef(1) {}
  virtual ~VolumeCeilingCallback() {}

  STDMETHODIMP QueryInterface(REFIID riid, void **ppv) override {
    if (!ppv)
      return E_POINTER;
    if (riid == __uuidof(IUnknown)) {
      *ppv = static_cast<IUnknown *>(this);
    } else if (riid == __uuidof(IAudioEndpointVolumeCallback)) {
      *ppv = static_cast<IAudioEndpointVolumeCallback *>(this);
    } else {
      *ppv = nullptr;
      return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
  }

  STDMETHODIMP_(ULONG) AddRef() override {
    return InterlockedIncrement(&m_cRef);
  }

  STDMETHODIMP_(ULONG) Release() override {
    ULONG ulRef = InterlockedDecrement(&m_cRef);
    if (ulRef == 0) {
      delete this;
    }
    return ulRef;
  }

  STDMETHODIMP OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override {
    if (!pNotify) {
      return S_OK;
    }
    if (IsEqualGUID(pNotify->guidEventContext, kModVolumeContextGuid)) {
      return S_OK;
    }

    AcquireSRWLockShared(&g_lock);
    BOOL liveLock = g_liveCeilingLock;
    int maxLimit = g_maxVolumeLimit;
    ReleaseSRWLockShared(&g_lock);

    if (!liveLock || maxLimit >= 100) {
      return S_OK;
    }

    float maxScalar = (float)maxLimit / 100.0f;
    if (pNotify->fMasterVolume > maxScalar + 0.005f) {
      QueueAudioEvent(AudioEventType::EnforceCeiling, NULL, eMultimedia);
    }
    return S_OK;
  }
};

static void PruneRecentActivations(ULONGLONG now) {
  for (auto it = g_recentActivatedTicks.begin();
       it != g_recentActivatedTicks.end();) {
    if (now - it->second > kAutoSwitchWindowMs) {
      it = g_recentActivatedTicks.erase(it);
    } else {
      ++it;
    }
  }
}

static bool IsEndpointActive(LPCWSTR deviceId) {
  if (!deviceId || !*deviceId || !g_pEnumerator) {
    return false;
  }

  IMMDevice *pDev = NULL;
  if (FAILED(g_pEnumerator->GetDevice(deviceId, &pDev)) || !pDev) {
    return false;
  }

  bool isRender = true;
  IMMEndpoint *pEndpoint = NULL;
  if (SUCCEEDED(
          pDev->QueryInterface(__uuidof(IMMEndpoint), (void **)&pEndpoint)) &&
      pEndpoint) {
    EDataFlow flow = eRender;
    if (SUCCEEDED(pEndpoint->GetDataFlow(&flow))) {
      isRender = (flow == eRender);
    }
    pEndpoint->Release();
  }

  DWORD state = 0;
  HRESULT hrState = pDev->GetState(&state);
  pDev->Release();
  return isRender && SUCCEEDED(hrState) && state == DEVICE_STATE_ACTIVE;
}

static bool SetDefaultAudioEndpoint(LPCWSTR deviceId, ERole role) {
  if (!deviceId || !*deviceId) {
    return false;
  }

  IPolicyConfig *pPolicy = nullptr;
  HRESULT hr = CoCreateInstance(kCLSID_PolicyConfigClient, NULL, CLSCTX_ALL,
                                kIID_IPolicyConfig, (void **)&pPolicy);
  if (FAILED(hr) || !pPolicy) {
    Wh_Log(L"CoCreateInstance IPolicyConfig failed: 0x%08X", hr);
    return false;
  }

  hr = pPolicy->SetDefaultEndpoint(deviceId, role);
  pPolicy->Release();
  if (FAILED(hr)) {
    Wh_Log(L"IPolicyConfig::SetDefaultEndpoint failed (role=%d): 0x%08X", role,
           hr);
    return false;
  }
  return true;
}

static void InitTrackedDefaults() {
  for (int r = 0; r < 3; r++) {
    g_trackedDefaultIds[r].clear();
    g_preferredDisconnectedIds[r].clear();
    g_selfRevertTicks[r] = 0;
    if (!g_pEnumerator) {
      continue;
    }
    IMMDevice *pDefaultDevice = NULL;
    HRESULT hr = g_pEnumerator->GetDefaultAudioEndpoint(eRender, (ERole)r,
                                                        &pDefaultDevice);
    if (SUCCEEDED(hr) && pDefaultDevice) {
      LPWSTR pwstrId = NULL;
      if (SUCCEEDED(pDefaultDevice->GetId(&pwstrId)) && pwstrId) {
        g_trackedDefaultIds[r] = pwstrId;
        CoTaskMemFree(pwstrId);
      }
      pDefaultDevice->Release();
    }
  }
}

static std::wstring GetDeviceFriendlyName(LPCWSTR deviceId) {
  std::wstring name = L"Audio Output";
  if (!deviceId || !*deviceId || !g_pEnumerator) {
    return name;
  }

  IMMDevice *pDev = NULL;
  if (FAILED(g_pEnumerator->GetDevice(deviceId, &pDev)) || !pDev) {
    return name;
  }

  IPropertyStore *pProps = NULL;
  if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pProps)) && pProps) {
    PROPVARIANT varName;
    PropVariantInit(&varName);
    if (SUCCEEDED(pProps->GetValue(PKEY_Device_FriendlyName, &varName))) {
      if (varName.vt == VT_LPWSTR && varName.pwszVal && varName.pwszVal[0]) {
        name = varName.pwszVal;
      }
      PropVariantClear(&varName);
    }
    pProps->Release();
  }
  pDev->Release();
  return name;
}

static void TrackActiveRenderDevice(LPCWSTR deviceId) {
  if (deviceId && *deviceId && IsEndpointActive(deviceId)) {
    g_renderDeviceNames[deviceId] = GetDeviceFriendlyName(deviceId);
    g_activeRenderDevices.insert(deviceId);
  }
}

static void HandleDeviceDisconnected(LPCWSTR deviceId, ULONGLONG now) {
  if (!deviceId || !*deviceId) {
    return;
  }

  // Ignore unplug/not-present events for saved devices that were not connected
  auto activeIt = g_activeRenderDevices.find(deviceId);
  if (activeIt == g_activeRenderDevices.end()) {
    return;
  }

  if (IsEndpointActive(deviceId)) {
    return;
  }

  g_activeRenderDevices.erase(activeIt);

  std::wstring devName = L"Audio Output";
  auto cachedIt = g_renderDeviceNames.find(deviceId);
  if (cachedIt != g_renderDeviceNames.end() && !cachedIt->second.empty()) {
    devName = cachedIt->second;
  }

  auto lastIt = g_lastDisconnectHudTicks.find(deviceId);
  if (lastIt != g_lastDisconnectHudTicks.end() &&
      (now - lastIt->second) < 2500) {
    return;
  }
  g_lastDisconnectHudTicks[deviceId] = now;

  Wh_Log(L"[Audio Event] Playback device disconnected: \"%s\"",
         devName.c_str());
  ShowHudNotification(devName, L"Playback device disconnected", L"OFF", -1,
                      HudAccent::DisconnectedRed);
}

static void DetachCeilingMonitor() {
  if (g_pMonitoredEndpointVolume) {
    if (g_pVolumeCallback) {
      g_pMonitoredEndpointVolume->UnregisterControlChangeNotify(
          g_pVolumeCallback);
    }
    g_pMonitoredEndpointVolume->Release();
    g_pMonitoredEndpointVolume = NULL;
  }
  g_monitoredDeviceId.clear();
}

static void EnforceCeilingOnMonitoredDevice() {
  AcquireSRWLockShared(&g_lock);
  BOOL liveLock = g_liveCeilingLock;
  int maxLimit = g_maxVolumeLimit;
  ReleaseSRWLockShared(&g_lock);

  if (!liveLock || maxLimit >= 100 || !g_pMonitoredEndpointVolume) {
    return;
  }

  float fCur = 0.0f;
  if (FAILED(g_pMonitoredEndpointVolume->GetMasterVolumeLevelScalar(&fCur))) {
    return;
  }

  float maxScalar = (float)maxLimit / 100.0f;
  if (fCur > maxScalar + 0.005f) {
    int prevPct = std::clamp((int)(fCur * 100.0f + 0.5f), 0, 100);
    HRESULT hr = g_pMonitoredEndpointVolume->SetMasterVolumeLevelScalar(
        maxScalar, &kModVolumeContextGuid);
    if (SUCCEEDED(hr)) {
      Wh_Log(L"  -> Live ceiling lock clamped volume %d%% -> %d%%", prevPct,
             maxLimit);
      ULONGLONG now = GetTickCount64();
      if (g_lastCeilingHudTick == 0 || (now - g_lastCeilingHudTick) >= 1500) {
        g_lastCeilingHudTick = now;
        std::wstring devName =
            GetDeviceFriendlyName(g_monitoredDeviceId.c_str());
        ShowHudNotification(devName,
                            L"Live ceiling \u00B7 Clamped from " +
                                std::to_wstring(prevPct) + L"%",
                            std::to_wstring(maxLimit) + L"%", maxLimit,
                            HudAccent::LimitAmber);
      }
    }
  }
}

static void AttachCeilingMonitor() {
  AcquireSRWLockShared(&g_lock);
  BOOL liveLock = g_liveCeilingLock;
  int maxLimit = g_maxVolumeLimit;
  ReleaseSRWLockShared(&g_lock);

  if (!liveLock || maxLimit >= 100 || !g_pEnumerator) {
    DetachCeilingMonitor();
    return;
  }

  IMMDevice *pDefaultDevice = NULL;
  if (FAILED(g_pEnumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                    &pDefaultDevice)) ||
      !pDefaultDevice) {
    DetachCeilingMonitor();
    return;
  }

  LPWSTR pwstrId = NULL;
  HRESULT hrId = pDefaultDevice->GetId(&pwstrId);
  if (FAILED(hrId) || !pwstrId) {
    pDefaultDevice->Release();
    DetachCeilingMonitor();
    return;
  }

  if (g_pMonitoredEndpointVolume && g_monitoredDeviceId == pwstrId) {
    CoTaskMemFree(pwstrId);
    pDefaultDevice->Release();
    EnforceCeilingOnMonitoredDevice();
    return;
  }

  DetachCeilingMonitor();

  IAudioEndpointVolume *pEndpointVol = NULL;
  HRESULT hrAct = pDefaultDevice->Activate(
      __uuidof(IAudioEndpointVolume), CLSCTX_ALL, NULL, (void **)&pEndpointVol);
  if (SUCCEEDED(hrAct) && pEndpointVol) {
    if (!g_pVolumeCallback) {
      g_pVolumeCallback = new VolumeCeilingCallback();
    }
    if (SUCCEEDED(
            pEndpointVol->RegisterControlChangeNotify(g_pVolumeCallback))) {
      g_pMonitoredEndpointVolume = pEndpointVol;
      g_monitoredDeviceId = pwstrId;
    } else {
      pEndpointVol->Release();
    }
  }

  CoTaskMemFree(pwstrId);
  pDefaultDevice->Release();
  EnforceCeilingOnMonitoredDevice();
}

static void HandleDefaultChanged(const AudioEvent &ev) {
  int roleIdx = (int)ev.role;
  if (roleIdx < 0 || roleIdx >= 3) {
    ApplyVolumeToDevice(ev.deviceId.c_str());
    return;
  }

  if (ev.deviceId.empty()) {
    if (!g_trackedDefaultIds[roleIdx].empty() &&
        !IsEndpointActive(g_trackedDefaultIds[roleIdx].c_str())) {
      g_preferredDisconnectedIds[roleIdx] = g_trackedDefaultIds[roleIdx];
    }
    g_trackedDefaultIds[roleIdx].clear();
    if (ev.role == eMultimedia) {
      DetachCeilingMonitor();
    }
    return;
  }

  ULONGLONG now = GetTickCount64();

  // Ignore echo notifications triggered by our own SetDefaultEndpoint revert
  if (ev.deviceId == g_trackedDefaultIds[roleIdx]) {
    if (g_selfRevertTicks[roleIdx] != 0 &&
        (now - g_selfRevertTicks[roleIdx]) < kSelfRevertWindowMs) {
      g_selfRevertTicks[roleIdx] = 0;
      return;
    }
    ApplyVolumeToDevice(ev.deviceId.c_str());
    if (ev.role == eMultimedia) {
      AttachCeilingMonitor();
    }
    return;
  }

  BOOL preventSwitch = FALSE;
  AcquireSRWLockShared(&g_lock);
  preventSwitch = g_preventOutputAutoSwitch;
  ReleaseSRWLockShared(&g_lock);

  const std::wstring &prevId = g_trackedDefaultIds[roleIdx];
  if (ev.deviceId == g_preferredDisconnectedIds[roleIdx]) {
    g_preferredDisconnectedIds[roleIdx].clear();
  } else if (preventSwitch && !prevId.empty()) {
    PruneRecentActivations(now);
    auto it = g_recentActivatedTicks.find(ev.deviceId);
    bool isRecentConnect = (it != g_recentActivatedTicks.end() &&
                            (now - it->second) <= kAutoSwitchWindowMs);

    if (isRecentConnect && IsEndpointActive(prevId.c_str())) {
      if (SetDefaultAudioEndpoint(prevId.c_str(), ev.role)) {
        g_selfRevertTicks[roleIdx] = now;
        Wh_Log(L"  -> Prevented auto-switch for role=%d: restored previous "
               L"default \"%s\"",
               roleIdx, prevId.c_str());
        if (g_lastBlockedHudTick == 0 || (now - g_lastBlockedHudTick) >= 1500) {
          g_lastBlockedHudTick = now;
          std::wstring devName = GetDeviceFriendlyName(ev.deviceId.c_str());
          ShowHudNotification(L"Kept Current Output",
                              L"Blocked switch to " + devName, L"KEPT", -1,
                              HudAccent::SwitchGuardBlue);
        }
        return;
      }
    }
  }

  if (!prevId.empty() && !IsEndpointActive(prevId.c_str())) {
    g_preferredDisconnectedIds[roleIdx] = prevId;
  }
  TrackActiveRenderDevice(ev.deviceId.c_str());
  g_trackedDefaultIds[roleIdx] = ev.deviceId;
  ApplyVolumeToDevice(ev.deviceId.c_str());
  if (ev.role == eMultimedia) {
    AttachCeilingMonitor();
  }
}

static void ApplyToCurrentDefaultDevice() {
  if (!g_pEnumerator)
    return;

  IMMDevice *pDefaultDevice = NULL;
  HRESULT hr = g_pEnumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                      &pDefaultDevice);
  if (SUCCEEDED(hr) && pDefaultDevice) {
    LPWSTR pwstrId = NULL;
    if (SUCCEEDED(pDefaultDevice->GetId(&pwstrId)) && pwstrId) {
      ApplyVolumeToDevice(pwstrId, ApplyReason::Startup);
      CoTaskMemFree(pwstrId);
    }
    pDefaultDevice->Release();
  }
}

static void LogConnectedDevices() {
  if (!g_pEnumerator)
    return;

  IMMDeviceCollection *pCollection = NULL;
  HRESULT hr = g_pEnumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE,
                                                 &pCollection);
  if (FAILED(hr) || !pCollection)
    return;

  UINT count = 0;
  pCollection->GetCount(&count);

  Wh_Log(L"============================================================");
  Wh_Log(L"Detected %u Active Playback Device(s):", count);

  for (UINT i = 0; i < count; i++) {
    IMMDevice *pDevice = NULL;
    if (SUCCEEDED(pCollection->Item(i, &pDevice)) && pDevice) {
      IPropertyStore *pProps = NULL;
      WCHAR szName[256] = L"Unknown Device";
      if (SUCCEEDED(pDevice->OpenPropertyStore(STGM_READ, &pProps)) && pProps) {
        PROPVARIANT varName;
        PropVariantInit(&varName);
        if (SUCCEEDED(pProps->GetValue(PKEY_Device_FriendlyName, &varName))) {
          if (varName.vt == VT_LPWSTR && varName.pwszVal) {
            wcsncpy_s(szName, varName.pwszVal, _TRUNCATE);
          }
          PropVariantClear(&varName);
        }
        pProps->Release();
      }

      float fVol = 0.0f;
      IAudioEndpointVolume *pEndpointVolume = NULL;
      if (SUCCEEDED(pDevice->Activate(__uuidof(IAudioEndpointVolume),
                                      CLSCTX_ALL, NULL,
                                      (void **)&pEndpointVolume))) {
        pEndpointVolume->GetMasterVolumeLevelScalar(&fVol);
        pEndpointVolume->Release();
      }

      Wh_Log(L"  -> Device #%u: \"%s\" (Current Volume: %d%%)", i + 1, szName,
             (int)(fVol * 100.0f + 0.5f));
      LPWSTR pwstrId = NULL;
      if (SUCCEEDED(pDevice->GetId(&pwstrId)) && pwstrId) {
        g_renderDeviceNames[pwstrId] = szName;
        g_activeRenderDevices.insert(pwstrId);
        CoTaskMemFree(pwstrId);
      }
      pDevice->Release();
    }
  }
  Wh_Log(L"Tip: In settings, you can enter any keyword from the device name "
         L"above (e.g. \"AirPods\", \"Sony\", \"Speakers\", \"DAC\")");
  Wh_Log(L"============================================================");
  pCollection->Release();
}

static DWORD WINAPI AudioMonitorThread(LPVOID /*lpParam*/) {
  HRESULT hrCom = CoInitializeEx(NULL, COINIT_MULTITHREADED);
  if (FAILED(hrCom)) {
    Wh_Log(L"CoInitializeEx failed in AudioMonitorThread: 0x%08X", hrCom);
    return 1;
  }

  HRESULT hr =
      CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL,
                       __uuidof(IMMDeviceEnumerator), (void **)&g_pEnumerator);

  if (SUCCEEDED(hr) && g_pEnumerator) {
    g_pClient = new AudioNotificationClient();
    hr = g_pEnumerator->RegisterEndpointNotificationCallback(g_pClient);
    if (SUCCEEDED(hr)) {
      Wh_Log(L"Audio endpoint notification callback successfully registered.");

      // Automatically detect and log all active audio devices currently
      // connected
      LogConnectedDevices();
      InitTrackedDefaults();

      BOOL applyStartup = FALSE;
      AcquireSRWLockShared(&g_lock);
      applyStartup = g_applyOnStartup;
      ReleaseSRWLockShared(&g_lock);

      if (applyStartup) {
        ApplyToCurrentDefaultDevice();
      }
      AttachCeilingMonitor();

      // Process queued audio events until mod uninitialization is requested
      HANDLE handles[] = {g_hStopEvent, g_hWorkEvent};
      while (WaitForMultipleObjects(2, handles, FALSE, INFINITE) ==
             WAIT_OBJECT_0 + 1) {
        std::vector<AudioEvent> events;
        AcquireSRWLockExclusive(&g_queueLock);
        events.swap(g_pendingEvents);
        ReleaseSRWLockExclusive(&g_queueLock);

        ULONGLONG now = GetTickCount64();
        PruneRecentActivations(now);

        for (const auto &ev : events) {
          switch (ev.type) {
          case AudioEventType::DeviceAdded:
            if (!ev.deviceId.empty()) {
              g_recentActivatedTicks[ev.deviceId] = now;
            }
            break;
          case AudioEventType::DeviceActivated:
            if (!ev.deviceId.empty()) {
              g_recentActivatedTicks[ev.deviceId] = now;
              TrackActiveRenderDevice(ev.deviceId.c_str());
              ApplyVolumeToDevice(ev.deviceId.c_str(), ApplyReason::Connect);
              EnforceCeilingOnMonitoredDevice();
            }
            break;
          case AudioEventType::DeviceDisconnected:
            HandleDeviceDisconnected(ev.deviceId.c_str(), now);
            break;
          case AudioEventType::DefaultChanged:
            HandleDefaultChanged(ev);
            break;
          case AudioEventType::EnforceCeiling:
            EnforceCeilingOnMonitoredDevice();
            break;
          case AudioEventType::RefreshCeilingMonitor:
            AttachCeilingMonitor();
            break;
          }
        }
      }

      DetachCeilingMonitor();
      if (g_pVolumeCallback) {
        g_pVolumeCallback->Release();
        g_pVolumeCallback = NULL;
      }
      g_pEnumerator->UnregisterEndpointNotificationCallback(g_pClient);
    } else {
      Wh_Log(L"RegisterEndpointNotificationCallback failed: 0x%08X", hr);
    }

    g_pClient->Release();
    g_pClient = NULL;

    g_pEnumerator->Release();
    g_pEnumerator = NULL;
  } else {
    Wh_Log(L"CoCreateInstance MMDeviceEnumerator failed: 0x%08X", hr);
  }

  CoUninitialize();
  return 0;
}

BOOL WhTool_ModInit() {
  Wh_Log(L"Safe Audio & Headphone Volume Guard tool mod initializing...");

  LoadSettings(false);

  g_hStopEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
  if (!g_hStopEvent) {
    Wh_Log(L"CreateEvent (stop) failed: %d", GetLastError());
    return FALSE;
  }

  g_hWorkEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
  if (!g_hWorkEvent) {
    Wh_Log(L"CreateEvent (work) failed: %d", GetLastError());
    CloseHandle(g_hStopEvent);
    g_hStopEvent = NULL;
    return FALSE;
  }

  StartHudThread();

  g_hWorkerThread = CreateThread(NULL, 0, AudioMonitorThread, NULL, 0, NULL);
  if (!g_hWorkerThread) {
    Wh_Log(L"CreateThread failed: %d", GetLastError());
    StopHudThread();
    CloseHandle(g_hWorkEvent);
    g_hWorkEvent = NULL;
    CloseHandle(g_hStopEvent);
    g_hStopEvent = NULL;
    return FALSE;
  }

  Wh_Log(L"Safe Audio & Headphone Volume Guard tool mod initialized "
         L"successfully.");
  return TRUE;
}

void WhTool_ModUninit() {
  Wh_Log(L"Safe Audio & Headphone Volume Guard tool mod uninitializing...");

  if (g_hStopEvent) {
    SetEvent(g_hStopEvent);
  }

  if (g_hWorkerThread) {
    WaitForSingleObject(g_hWorkerThread, INFINITE);
    CloseHandle(g_hWorkerThread);
    g_hWorkerThread = NULL;
  }

  if (g_hExportThread) {
    WaitForSingleObject(g_hExportThread, INFINITE);
    CloseHandle(g_hExportThread);
    g_hExportThread = NULL;
  }

  StopHudThread();

  if (g_hStopEvent) {
    CloseHandle(g_hStopEvent);
    g_hStopEvent = NULL;
  }

  if (g_hWorkEvent) {
    CloseHandle(g_hWorkEvent);
    g_hWorkEvent = NULL;
  }

  Wh_Log(L"Safe Audio & Headphone Volume Guard tool mod uninitialized.");
}

void WhTool_ModSettingsChanged() {
  Wh_Log(L"Settings changed notification received.");
  LoadSettings(true);
}

// clang-format off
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
  LPWSTR *argv = CommandLineToArgvW(GetCommandLine(), &argc);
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

    IMAGE_DOS_HEADER *dosHeader = (IMAGE_DOS_HEADER *)GetModuleHandle(nullptr);
    IMAGE_NT_HEADERS *ntHeaders =
        (IMAGE_NT_HEADERS *)((BYTE *)dosHeader + dosHeader->e_lfanew);

    DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
    void *entryPoint = (BYTE *)dosHeader + entryPointRVA;

    Wh_SetFunctionHook(entryPoint, (void *)EntryPoint_Hook, nullptr);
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

  WCHAR commandLine[MAX_PATH + 2 +
                    (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) -
                    1];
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

  using CreateProcessInternalW_t = BOOL(WINAPI *)(
      HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
      LPSECURITY_ATTRIBUTES lpProcessAttributes,
      LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
      DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
      LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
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
// clang-format on
