// ==WindhawkMod==
// @id              audio-hardware-volume-preset
// @name            Safe Audio & Headphone Volume Guard
// @description     Stop sudden Bluetooth, headphone & USB DAC volume blasts with auto limits, presets, and output switching lock
// @version         1.8.0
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
Selectable **Dark**, **Light**, **Midnight Blue**, or **High Contrast** theme
across all 4 screen corners. Bottom corners sit right above the taskbar when
shown and align cleanly to the screen corner when the taskbar is hidden, with a
bold volume `%` readout badge and scenario colors: **Green** on connect, **Red**
on disconnect, **Amber** on safety limit/ceiling clamp, and **Blue** when
blocking unwanted output switches.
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
    $description: 'Choose Dark, Light, Midnight Blue, or High Contrast theme for the Mini-HUD notification pill.'
    $options:
    - dark: Dark theme
    - light: Light theme
    - midnight: Midnight Blue
    - highContrast: High Contrast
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
  Midnight,
  HighContrast,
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
static int g_hudDurationMs = 1500;
static HudCorner g_hudCorner = HudCorner::BottomRight;
static HudTheme g_hudTheme = HudTheme::Dark;
static std::vector<DeviceRule> g_rules;

// Mini-HUD UI thread and layered window state
static constexpr UINT WM_APP_SHOW_HUD = WM_APP + 1;
static constexpr UINT_PTR kHudAnimTimerId = 1;
static constexpr WCHAR kHudWindowClass[] = L"SafeAudioVolumeGuardHudWnd";
static SRWLOCK g_hudLock = SRWLOCK_INIT;
static HWND g_hudHwnd = NULL;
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
  SIZE bmpSize;
  POINT dstPos;
  int phase; // 0=hidden, 1=fade-in, 2=hold, 3=fade-out
  ULONGLONG phaseStartTick;
  int holdMs;
  std::deque<HudToastPayload> queue;
};

static void AddRoundedRectPath(Gdiplus::GraphicsPath &path, Gdiplus::REAL x,
                               Gdiplus::REAL y, Gdiplus::REAL w,
                               Gdiplus::REAL h, Gdiplus::REAL radius) {
  Gdiplus::REAL d = radius * 2.0f;
  path.Reset();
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

  if (!isAutoHide && hasTaskbarPos) {
    if (abd.uEdge == ABE_BOTTOM && abd.rc.top > midY &&
        abd.rc.top < bottomEdge) {
      bottomEdge = (int)abd.rc.top;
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
        tbRect.top < bottomEdge) {
      bottomEdge = (int)tbRect.top;
    }
  }

  int edgePadX = MulDiv(16, dpi, 96);
  int edgePadY = MulDiv(14, dpi, 96);
  POINT pos;
  switch (corner) {
  case HudCorner::BottomLeft:
    pos.x = leftEdge + edgePadX;
    pos.y = bottomEdge - height - edgePadY;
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
    pos.y = bottomEdge - height - edgePadY;
    break;
  }
  pos.x = std::clamp<int>(pos.x, (int)mi.rcMonitor.left + edgePadX,
                          (int)mi.rcMonitor.right - width - edgePadX);
  pos.y = std::clamp<int>(pos.y, (int)mi.rcMonitor.top + edgePadY,
                          (int)mi.rcMonitor.bottom - height - edgePadY);
  return pos;
}

struct HudThemePalette {
  Gdiplus::Color bgColor;
  Gdiplus::Color borderColor;
  Gdiplus::REAL borderWidth;
  Gdiplus::Color titleColor;
  Gdiplus::Color subColor;
  Gdiplus::Color trackColor;
  Gdiplus::Color accentColor;
  Gdiplus::Color badgeBgColor;
  Gdiplus::Color badgeBorderColor;
};

static HudThemePalette GetHudThemePalette(HudTheme theme, HudAccent accent) {
  HudThemePalette p = {};
  bool light = (theme == HudTheme::Light);

  switch (theme) {
  case HudTheme::Light:
    p.bgColor = Gdiplus::Color(248, 250, 252, 255);
    p.borderColor = Gdiplus::Color(58, 0, 0, 0);
    p.borderWidth = 1.0f;
    p.titleColor = Gdiplus::Color(255, 20, 24, 33);
    p.subColor = Gdiplus::Color(255, 84, 96, 114);
    p.trackColor = Gdiplus::Color(42, 0, 0, 0);
    break;
  case HudTheme::Midnight:
    p.bgColor = Gdiplus::Color(248, 15, 23, 42);
    p.borderColor = Gdiplus::Color(86, 96, 165, 250);
    p.borderWidth = 1.0f;
    p.titleColor = Gdiplus::Color(255, 248, 250, 252);
    p.subColor = Gdiplus::Color(255, 165, 184, 210);
    p.trackColor = Gdiplus::Color(48, 148, 163, 184);
    break;
  case HudTheme::HighContrast:
    p.bgColor = Gdiplus::Color(255, 0, 0, 0);
    p.borderColor = Gdiplus::Color(255, 255, 255, 255);
    p.borderWidth = 2.0f;
    p.titleColor = Gdiplus::Color(255, 255, 255, 255);
    p.subColor = Gdiplus::Color(255, 232, 238, 248);
    p.trackColor = Gdiplus::Color(96, 255, 255, 255);
    break;
  case HudTheme::Dark:
  default:
    p.bgColor = Gdiplus::Color(252, 0, 0, 0);
    p.borderColor = Gdiplus::Color(68, 255, 255, 255);
    p.borderWidth = 1.0f;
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

  return p;
}

static HBITMAP RenderHudPillBitmap(HWND hwnd, const HudToastPayload &payload,
                                   SIZE *outSize, POINT *outPos) {
  HDC screenDC = GetDC(NULL);
  using GetDpiForWindow_t = UINT(WINAPI *)(HWND);
  static GetDpiForWindow_t pGetDpiForWindow =
      (GetDpiForWindow_t)(void *)GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                                "GetDpiForWindow");
  int dpi = (hwnd && pGetDpiForWindow) ? (int)pGetDpiForWindow(hwnd) : 0;
  if (dpi <= 0 && screenDC) {
    dpi = GetDeviceCaps(screenDC, LOGPIXELSX);
  }
  if (dpi <= 0) {
    dpi = 96;
  }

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

    Gdiplus::REAL radius = (Gdiplus::REAL)MulDiv(12, dpi, 96);
    Gdiplus::REAL cardInset = pal.borderWidth * 0.5f + 0.5f;
    Gdiplus::GraphicsPath cardPath;
    AddRoundedRectPath(cardPath, cardInset, cardInset,
                       (Gdiplus::REAL)width - cardInset * 2.0f,
                       (Gdiplus::REAL)height - cardInset * 2.0f, radius);

    Gdiplus::SolidBrush bgBrush(pal.bgColor);
    g.FillPath(&bgBrush, &cardPath);

    Gdiplus::Pen borderPen(pal.borderColor, pal.borderWidth);
    g.DrawPath(&borderPen, &cardPath);

    // Accent bar on left edge
    Gdiplus::REAL barX = (Gdiplus::REAL)MulDiv(11, dpi, 96);
    Gdiplus::REAL barY = (Gdiplus::REAL)MulDiv(14, dpi, 96);
    Gdiplus::REAL barW = (Gdiplus::REAL)MulDiv(4, dpi, 96);
    Gdiplus::REAL barH = (Gdiplus::REAL)(height - MulDiv(28, dpi, 96));
    Gdiplus::GraphicsPath barPath;
    AddRoundedRectPath(barPath, barX, barY, barW, barH, barW / 2.0f);
    Gdiplus::SolidBrush accentBrush(pal.accentColor);
    g.FillPath(&accentBrush, &barPath);

    // Right-side prominent volume % / status hero badge
    Gdiplus::REAL badgeW = (Gdiplus::REAL)MulDiv(84, dpi, 96);
    Gdiplus::REAL badgeH = (Gdiplus::REAL)MulDiv(50, dpi, 96);
    Gdiplus::REAL badgeX =
        (Gdiplus::REAL)(width - MulDiv(12, dpi, 96)) - badgeW;
    Gdiplus::REAL badgeY = (Gdiplus::REAL)(height - badgeH) / 2.0f;
    Gdiplus::REAL badgeRadius = (Gdiplus::REAL)MulDiv(9, dpi, 96);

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
      int pct = std::clamp(payload.volumePercent, 0, 100);
      Gdiplus::Font pctFont(&fontFamily, (Gdiplus::REAL)dpi * 14.5f / 72.0f,
                            Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
      Gdiplus::SolidBrush pctBrush(pal.titleColor);
      Gdiplus::RectF pctRect(badgeX, badgeY + (Gdiplus::REAL)MulDiv(4, dpi, 96),
                             badgeW, (Gdiplus::REAL)MulDiv(28, dpi, 96));
      g.DrawString(payload.badgeText.c_str(), -1, &pctFont, pctRect, &badgeFmt,
                   &pctBrush);

      // Micro level bar inside the volume badge
      Gdiplus::REAL meterX = badgeX + (Gdiplus::REAL)MulDiv(10, dpi, 96);
      Gdiplus::REAL meterY =
          badgeY + badgeH - (Gdiplus::REAL)MulDiv(11, dpi, 96);
      Gdiplus::REAL meterW = badgeW - (Gdiplus::REAL)MulDiv(20, dpi, 96);
      Gdiplus::REAL meterH = (Gdiplus::REAL)MulDiv(4, dpi, 96);
      Gdiplus::GraphicsPath trackPath;
      AddRoundedRectPath(trackPath, meterX, meterY, meterW, meterH,
                         meterH / 2.0f);
      Gdiplus::SolidBrush trackBrush(pal.trackColor);
      g.FillPath(&trackBrush, &trackPath);

      if (pct > 0) {
        Gdiplus::REAL fillW = std::max<Gdiplus::REAL>(
            meterH, meterW * ((Gdiplus::REAL)pct / 100.0f));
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

    // Left text stack
    Gdiplus::REAL textX = (Gdiplus::REAL)MulDiv(25, dpi, 96);
    Gdiplus::REAL textW = badgeX - textX - (Gdiplus::REAL)MulDiv(10, dpi, 96);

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

static void ApplyHudFrame(HWND hwnd, HudWindowState *state, BYTE alpha) {
  if (!state || !state->hBitmap) {
    return;
  }

  HDC screenDC = GetDC(NULL);
  HDC memDC = CreateCompatibleDC(screenDC);
  HGDIOBJ oldBmp = SelectObject(memDC, state->hBitmap);

  POINT ptSrc = {0, 0};
  BLENDFUNCTION bf = {};
  bf.BlendOp = AC_SRC_OVER;
  bf.SourceConstantAlpha = alpha;
  bf.AlphaFormat = AC_SRC_ALPHA;

  UpdateLayeredWindow(hwnd, screenDC, &state->dstPos, &state->bmpSize, memDC,
                      &ptSrc, 0, &bf, ULW_ALPHA);

  SelectObject(memDC, oldBmp);
  DeleteDC(memDC);
  if (screenDC) {
    ReleaseDC(NULL, screenDC);
  }
}

static void StartHudToastDisplay(HWND hwnd, HudWindowState *state,
                                 const HudToastPayload &payload) {
  if (!state) {
    return;
  }
  KillTimer(hwnd, kHudAnimTimerId);
  if (state->hBitmap) {
    DeleteObject(state->hBitmap);
    state->hBitmap = NULL;
  }
  state->hBitmap =
      RenderHudPillBitmap(hwnd, payload, &state->bmpSize, &state->dstPos);
  state->holdMs = std::clamp(payload.durationMs, 500, 5000);
  if (state->hBitmap) {
    state->phase = 1;
    state->phaseStartTick = GetTickCount64();
    ApplyHudFrame(hwnd, state, 25);
    SetWindowPos(hwnd, HWND_TOPMOST, state->dstPos.x, state->dstPos.y,
                 state->bmpSize.cx, state->bmpSize.cy,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(hwnd, kHudAnimTimerId, 16, NULL);
  } else {
    state->phase = 0;
  }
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
      if (state->phase != 0) {
        if (state->queue.size() < 4) {
          state->queue.push_back(*payload);
        }
      } else {
        StartHudToastDisplay(hwnd, state, *payload);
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
    if (state->phase == 1) {
      // Fade in over 150ms, then switch to a one-shot hold timer
      if (elapsed >= 150) {
        KillTimer(hwnd, kHudAnimTimerId);
        ApplyHudFrame(hwnd, state, 255);
        state->phase = 2;
        state->phaseStartTick = GetTickCount64();
        SetTimer(hwnd, kHudAnimTimerId, (UINT)state->holdMs, NULL);
      } else {
        BYTE a = (BYTE)std::clamp((int)(elapsed * 255 / 150), 25, 255);
        ApplyHudFrame(hwnd, state, a);
      }
    } else if (state->phase == 2) {
      KillTimer(hwnd, kHudAnimTimerId);
      state->phase = 3;
      state->phaseStartTick = GetTickCount64();
      SetTimer(hwnd, kHudAnimTimerId, 16, NULL);
    } else if (state->phase == 3) {
      // Fade out over 250ms
      if (elapsed >= 250) {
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
        BYTE a = (BYTE)std::clamp(255 - (int)(elapsed * 255 / 250), 0, 255);
        ApplyHudFrame(hwnd, state, a);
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
      delete state;
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
    }
    PostQuitMessage(0);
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

  AcquireSRWLockExclusive(&g_hudLock);
  g_hudHwnd = hwnd;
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
  ReleaseSRWLockExclusive(&g_hudLock);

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
  AcquireSRWLockExclusive(&g_hudLock);
  hwnd = g_hudHwnd;
  g_hudHwnd = NULL;
  ReleaseSRWLockExclusive(&g_hudLock);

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
                          accent, durationMs, corner,    theme};
  if (!PostMessageW(hwnd, WM_APP_SHOW_HUD, 0, (LPARAM)payload)) {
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
  WindhawkUtils::StringSetting hudThemeSetting =
      WindhawkUtils::StringSetting::make(L"miniHud.theme");
  if (wcscmp(hudThemeSetting.get(), L"light") == 0) {
    g_hudTheme = HudTheme::Light;
  } else if (wcscmp(hudThemeSetting.get(), L"midnight") == 0) {
    g_hudTheme = HudTheme::Midnight;
  } else if (wcscmp(hudThemeSetting.get(), L"highContrast") == 0) {
    g_hudTheme = HudTheme::HighContrast;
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
      L"Rules count: %zu",
      defVol, minLimit, maxLimit, applyAll, applyStartup, preventSwitch,
      liveCeiling, rulesCount);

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

        if (reason == ApplyReason::Connect ||
            (reason == ApplyReason::Switch &&
             (beforeVol != finalTarget || ruleTarget >= 0)) ||
            (reason == ApplyReason::Startup && beforeVol != finalTarget)) {
          ShowHudNotification(szFriendlyName, hudSub, badge, finalTarget,
                              accent);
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
      ShowHudNotification(szFriendlyName, L"Connected \u00B7 In safe range",
                          std::to_wstring(beforeVol) + L"%", beforeVol,
                          HudAccent::ConnectedGreen);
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
