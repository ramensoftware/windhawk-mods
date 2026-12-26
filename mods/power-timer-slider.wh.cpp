// ==WindhawkMod==
// @id              power-timer-slider
// @name            Power Timer Slider (Start Menu)
// @description     Right-click Sleep, Shut down, or Restart in the Start Menu power flyout to expand an inline logarithmic timer slider underneath it.
// @version         0.3.2
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -std=c++20 -DWIN32_LEAN_AND_MEAN -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -ladvapi32 -lpowrprof -lcrypt32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Power Timer Slider

Right-click **Sleep**, **Shut down**, or **Restart** in the Start Menu power flyout (Windows 11 native, Windows 10, or ExplorerPatcher Win10 style) to expand an inline logarithmic timer slider directly underneath the clicked option.

## Screenshots

### Windows 11 Native Start Menu
![Windows 11 inline slider](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/power-timer-slider-win11-slider.png)
![Windows 11 cancel bar](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/power-timer-slider-win11-cancel.png)

### ExplorerPatcher (Windows 10 Start Menu style)
![ExplorerPatcher inline slider](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/power-timer-slider-ep-slider.png)
![ExplorerPatcher cancel bar](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/power-timer-slider-ep-cancel.png)

## Features
- Works on **Windows 11 native**, **Windows 10**, and **ExplorerPatcher** Start Menus (`StartMenuExperienceHost.exe`).
- Right-click **Sleep / Shut down / Restart** (PL/EN supported) to expand an inline logarithmic slider directly under the clicked item — never triggers on the sidebar Power icon.
- **Automatic Light / Dark theme** matching for the highlighted row, slider panel, and cancel bar.
- **Automatic Polish / English** UI labels matching your Windows display language.
- **Custom editable time steps** in mod settings (default: `30s, 1m, 2m, 3m, 5m, 10m, 15m, 20m, 30m, 45m, 1h, 1.5h, 2h, 3h, 4h, 6h, 8h, 12h, 24h`).
- **Countdown toast notifications**: reminds you periodically and more frequently as the deadline gets closer (all configurable in settings).
- **One-click Cancel**: displays an active timer status bar with a compact **Cancel** button right inside the power flyout while a timer is running.
- **Shut down / Restart** use Windows `shutdown.exe /s /t <sec>` and `/r /t <sec>`; **Sleep** uses a detached hidden PowerShell timer that survives Start Menu suspension/restarts.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- defaultSeconds: 300
  $name: Default timer (seconds)
  $description: Initial slider position snapped to the nearest step (e.g. 300 = 5 min).
- customSteps: "30s, 1m, 2m, 3m, 5m, 10m, 15m, 20m, 30m, 45m, 1h, 1.5h, 2h, 3h, 4h, 6h, 8h, 12h, 24h"
  $name: Custom time steps
  $description: "Comma-separated slider steps. Units: s (seconds), m (minutes), h (hours). Example: 30s, 1m, 2m, 5m, 10m, 1.5h, 24h."
- notifyEnabled: true
  $name: Enable countdown notifications
  $description: Show Windows toast notifications reminding when the scheduled action will run.
- notifyOnStart: true
  $name: Notify immediately when scheduled
  $description: Show a confirmation notification right after scheduling a timer.
- notifyBaseMinutes: 10
  $name: Base reminder interval (minutes)
  $description: Reminder interval when plenty of time remains (e.g. 10 min).
- notifyAccelerate: true
  $name: Increase frequency as time gets closer
  $description: Notify more often as the deadline approaches (e.g. every 5 min, 1 min, and final 30 s warning).
- showCancelRowInMenu: true
  $name: Show quick Cancel button in power menu
  $description: Display an active-timer status and Cancel button directly in the power flyout while a timer is running.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wincrypt.h>

#undef GetCurrentTime
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace xaml = winrt::Windows::UI::Xaml;
namespace controls = winrt::Windows::UI::Xaml::Controls;
namespace primitives = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace media = winrt::Windows::UI::Xaml::Media;
namespace input = winrt::Windows::UI::Xaml::Input;
namespace ui = winrt::Windows::UI;
namespace text = winrt::Windows::UI::Text;
namespace foundation = winrt::Windows::Foundation;

namespace {

enum class PowerAction {
    None = 0,
    Sleep = 1,
    Shutdown = 2,
    Restart = 3,
};

struct TimeStep {
    int seconds;
    std::wstring label;
};

static const wchar_t* kDefaultStepsStr =
    L"30s, 1m, 2m, 3m, 5m, 10m, 15m, 20m, 30m, 45m, 1h, 1.5h, 2h, 3h, 4h, 6h, 8h, 12h, 24h";

static constexpr const wchar_t* kRegSubKey = L"Software\\PowerTimerSlider";
static constexpr const wchar_t* kDrawerName = L"WH_PowerTimerDrawer";
static constexpr const wchar_t* kCancelBarName = L"WH_PowerTimerCancelBar";

// Settings (protected by g_settingsMutex)
std::mutex g_settingsMutex;
std::vector<TimeStep> g_timeSteps;
int g_defaultSeconds = 300;
bool g_notifyEnabled = true;
bool g_notifyOnStart = true;
int g_notifyBaseMinutes = 10;
bool g_notifyAccelerate = true;
bool g_showCancelRowInMenu = true;

// In-memory scheduled state fallback (works even if UWP sandbox blocks HKCU writes)
std::mutex g_memStateMutex;
PowerAction g_memAction = PowerAction::None;
ULONGLONG g_memDeadlineUnix = 0;
DWORD g_memHelperPid = 0;

std::atomic<bool> g_unloading{false};

HANDLE g_initThread = nullptr;
HWND g_coreWnd = nullptr;
HHOOK g_callWndHook = nullptr;
DWORD g_uiThreadId = 0;

// UI-thread only state
xaml::DispatcherTimer g_scanTimer{nullptr};
std::unordered_set<void*> g_hookedElements;
bool g_uiInitialized = false;

xaml::FrameworkElement g_expandedRow{nullptr};
xaml::FrameworkElement g_activeDrawer{nullptr};
controls::Panel g_activeDrawerParent{nullptr};
PowerAction g_activeDrawerAction = PowerAction::None;

xaml::FrameworkElement g_cancelBar{nullptr};
controls::Panel g_cancelBarParent{nullptr};
controls::TextBlock g_cancelBarText{nullptr};

bool IsPolishUI() {
    static int s_isPl = -1;
    if (s_isPl == -1) {
        LANGID lang = GetUserDefaultUILanguage();
        s_isPl = (PRIMARYLANGID(lang) == LANG_POLISH) ? 1 : 0;
    }
    return s_isPl == 1;
}

bool IsSystemLightTheme() {
    DWORD val = 0, cb = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme",
                     RRF_RT_REG_DWORD, nullptr, &val, &cb) == ERROR_SUCCESS) {
        return val != 0;
    }
    return false;
}

bool IsLightThemeForElement(xaml::FrameworkElement const& el) {
    try {
        if (el) {
            auto theme = el.ActualTheme();
            if (theme == xaml::ElementTheme::Light) return true;
            if (theme == xaml::ElementTheme::Dark) return false;
        }
    } catch (...) {
    }
    return IsSystemLightTheme();
}

std::wstring FormatStepLabel(int sec) {
    bool pl = IsPolishUI();
    wchar_t buf[64] = {};
    if (sec < 60) {
        swprintf_s(buf, L"%d s", sec);
        return buf;
    }
    if (sec < 3600) {
        if (sec % 60 == 0) {
            swprintf_s(buf, L"%d min", sec / 60);
        } else {
            swprintf_s(buf, L"%d min %d s", sec / 60, sec % 60);
        }
        return buf;
    }
    int hours = sec / 3600;
    int remMin = (sec % 3600) / 60;
    int remSec = sec % 60;
    if (remMin == 0 && remSec == 0) {
        swprintf_s(buf, pl ? L"%d godz." : L"%d h", hours);
    } else if (remMin == 30 && remSec == 0) {
        swprintf_s(buf, pl ? L"%d,5 godz." : L"%d.5 h", hours);
    } else if (remSec == 0) {
        swprintf_s(buf, pl ? L"%d godz. %d min" : L"%d h %d min", hours, remMin);
    } else {
        swprintf_s(buf, L"%d:%02d:%02d", hours, remMin, remSec);
    }
    return buf;
}

std::wstring ToLowerTrim(std::wstring_view sv) {
    std::wstring s(sv);
    while (!s.empty() && iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    for (auto& ch : s) ch = static_cast<wchar_t>(towlower(ch));
    return s;
}

std::vector<TimeStep> ParseCustomSteps(const std::wstring& raw) {
    std::vector<int> secs;
    std::wstringstream ss(raw);
    std::wstring token;

    while (std::getline(ss, token, L',')) {
        std::wstring t = ToLowerTrim(token);
        if (t.empty()) continue;

        size_t pos = 0;
        while (pos < t.size() && (iswdigit(t[pos]) || t[pos] == L'.')) {
            pos++;
        }
        if (pos == 0) continue;

        double val = 0.0;
        try {
            val = std::stod(t.substr(0, pos));
        } catch (...) {
            continue;
        }
        if (val <= 0.0) continue;

        std::wstring unit = ToLowerTrim(t.substr(pos));
        double mult = 1.0;
        if (unit.empty() || unit == L"s" || unit == L"sec" || unit == L"sek") {
            mult = 1.0;
        } else if (unit == L"m" || unit == L"min") {
            mult = 60.0;
        } else if (unit == L"h" || unit == L"hr" || unit == L"hrs" || unit == L"g" ||
                   unit == L"godz" || unit == L"godz.") {
            mult = 3600.0;
        } else if (unit == L"d" || unit == L"dni") {
            mult = 86400.0;
        } else {
            continue;
        }

        int total = static_cast<int>(std::lround(val * mult));
        if (total < 5) total = 5;
        if (total > 86400 * 7) total = 86400 * 7;
        secs.push_back(total);
    }

    if (secs.empty()) {
        return ParseCustomSteps(kDefaultStepsStr);
    }

    std::sort(secs.begin(), secs.end());
    secs.erase(std::unique(secs.begin(), secs.end()), secs.end());

    std::vector<TimeStep> out;
    out.reserve(secs.size());
    for (int s : secs) {
        out.push_back({s, FormatStepLabel(s)});
    }
    return out;
}

std::vector<TimeStep> GetTimeStepsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_timeSteps;
}

int GetDefaultStepIndex(const std::vector<TimeStep>& steps) {
    if (steps.empty()) return 0;
    int target = 300;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        target = g_defaultSeconds;
    }
    int best = 0;
    int bestDiff = std::abs(steps[0].seconds - target);
    for (size_t i = 1; i < steps.size(); i++) {
        int diff = std::abs(steps[i].seconds - target);
        if (diff < bestDiff) {
            bestDiff = diff;
            best = static_cast<int>(i);
        }
    }
    return best;
}

const wchar_t* ActionDisplayName(PowerAction action) {
    bool pl = IsPolishUI();
    switch (action) {
        case PowerAction::Sleep:    return pl ? L"U\u015bpij" : L"Sleep";
        case PowerAction::Shutdown: return pl ? L"Zamknij" : L"Shut down";
        case PowerAction::Restart:  return pl ? L"Uruchom ponownie" : L"Restart";
        default:                    return L"";
    }
}

PowerAction MatchPowerActionLabel(std::wstring_view textView) {
    std::wstring lower = ToLowerTrim(textView);
    if (lower.empty() || lower.size() > 36) return PowerAction::None;

    if (lower == L"u\u015bpij" || lower == L"uspij" || lower == L"sleep" ||
        lower == L"stan u\u015bpienia" || lower == L"suspend") {
        return PowerAction::Sleep;
    }
    if (lower == L"zamknij" || lower == L"wy\u0142\u0105cz" || lower == L"wylacz" ||
        lower == L"shut down" || lower == L"shutdown" || lower == L"power off") {
        return PowerAction::Shutdown;
    }
    if (lower == L"uruchom ponownie" || lower == L"restart" ||
        lower == L"restartuj" || lower == L"reboot") {
        return PowerAction::Restart;
    }
    return PowerAction::None;
}

// ---------- Persistence (In-memory + Registry backup) ----------

ULONGLONG GetUnixTimeSeconds() {
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER uli{};
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    constexpr ULONGLONG EPOCH_DIFF = 116444736000000000ULL;
    return (uli.QuadPart > EPOCH_DIFF) ? (uli.QuadPart - EPOCH_DIFF) / 10000000ULL : 0;
}

void SaveScheduledState(PowerAction action, int seconds, DWORD helperPid) {
    ULONGLONG deadline = GetUnixTimeSeconds() + static_cast<ULONGLONG>(seconds);

    // Always store in-memory first (immune to AppContainer/HKCU restrictions)
    {
        std::lock_guard<std::mutex> lock(g_memStateMutex);
        g_memAction = action;
        g_memDeadlineUnix = deadline;
        g_memHelperPid = helperPid;
    }

    // Best-effort registry persistence for restarts
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kRegSubKey, 0, nullptr, 0,
                        KEY_SET_VALUE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        DWORD actVal = static_cast<DWORD>(action);
        RegSetValueExW(hKey, L"Action", 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&actVal), sizeof(actVal));
        RegSetValueExW(hKey, L"Deadline", 0, REG_QWORD,
                       reinterpret_cast<const BYTE*>(&deadline), sizeof(deadline));
        RegSetValueExW(hKey, L"HelperPid", 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&helperPid), sizeof(helperPid));
        RegCloseKey(hKey);
    }
}

void ClearScheduledState() {
    {
        std::lock_guard<std::mutex> lock(g_memStateMutex);
        g_memAction = PowerAction::None;
        g_memDeadlineUnix = 0;
        g_memHelperPid = 0;
    }

    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRegSubKey, 0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        RegDeleteValueW(hKey, L"Action");
        RegDeleteValueW(hKey, L"Deadline");
        RegDeleteValueW(hKey, L"HelperPid");
        RegCloseKey(hKey);
    }
}

bool LoadScheduledState(PowerAction& outAction, int& outRemainingSec, DWORD& outHelperPid) {
    outAction = PowerAction::None;
    outRemainingSec = 0;
    outHelperPid = 0;

    ULONGLONG now = GetUnixTimeSeconds();

    // 1. Check in-memory state first
    {
        std::lock_guard<std::mutex> lock(g_memStateMutex);
        if (g_memAction != PowerAction::None && g_memDeadlineUnix > 0) {
            if (now >= g_memDeadlineUnix) {
                g_memAction = PowerAction::None;
                g_memDeadlineUnix = 0;
                g_memHelperPid = 0;
                return false;
            }
            outAction = g_memAction;
            outRemainingSec = static_cast<int>(g_memDeadlineUnix - now);
            outHelperPid = g_memHelperPid;
            return true;
        }
    }

    // 2. Fallback to registry (e.g. if StartMenuExperienceHost restarted)
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kRegSubKey, 0, KEY_QUERY_VALUE, &hKey) != ERROR_SUCCESS) {
        return false;
    }

    DWORD actVal = 0, cbAct = sizeof(actVal);
    ULONGLONG deadline = 0;
    DWORD cbDl = sizeof(deadline);
    DWORD pid = 0, cbPid = sizeof(pid);

    LONG r1 = RegQueryValueExW(hKey, L"Action", nullptr, nullptr,
                               reinterpret_cast<BYTE*>(&actVal), &cbAct);
    LONG r2 = RegQueryValueExW(hKey, L"Deadline", nullptr, nullptr,
                               reinterpret_cast<BYTE*>(&deadline), &cbDl);
    RegQueryValueExW(hKey, L"HelperPid", nullptr, nullptr,
                     reinterpret_cast<BYTE*>(&pid), &cbPid);
    RegCloseKey(hKey);

    if (r1 != ERROR_SUCCESS || r2 != ERROR_SUCCESS || actVal == 0) {
        return false;
    }

    if (now >= deadline) {
        ClearScheduledState();
        return false;
    }

    outAction = static_cast<PowerAction>(actVal);
    outRemainingSec = static_cast<int>(deadline - now);
    outHelperPid = pid;
    return true;
}

// ---------- Base64 UTF-16LE helper for PowerShell -EncodedCommand ----------

std::wstring Base64EncodeUtf16(const std::wstring& input) {
    if (input.empty()) return {};
    const BYTE* bytes = reinterpret_cast<const BYTE*>(input.data());
    DWORD byteLen = static_cast<DWORD>(input.size() * sizeof(wchar_t));
    DWORD outLen = 0;
    if (!CryptBinaryToStringW(bytes, byteLen, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF,
                              nullptr, &outLen)) {
        return {};
    }
    std::wstring out(outLen, L'\0');
    if (!CryptBinaryToStringW(bytes, byteLen, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF,
                              out.data(), &outLen)) {
        return {};
    }
    while (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

DWORD RunHiddenProcess(const std::wstring& cmdLine) {
    std::wstring buf = cmdLine;
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    DWORD pid = 0;
    if (CreateProcessW(nullptr, buf.data(), nullptr, nullptr, FALSE,
                       CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        pid = pi.dwProcessId;
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    return pid;
}

std::wstring BuildPowerShellMonitorScript(PowerAction action, int totalSeconds,
                                          bool notifyEnabled, bool notifyOnStart,
                                          int baseMinutes, bool accelerate) {
    bool pl = IsPolishUI();
    const wchar_t* actionName = ActionDisplayName(action);
    const wchar_t* doSleep = (action == PowerAction::Sleep) ? L"$true" : L"$false";

    std::vector<int> checkpoints;
    if (notifyEnabled) {
        int baseSec = std::clamp(baseMinutes, 1, 240) * 60;
        int cur = totalSeconds;
        while (cur > 0) {
            int step = baseSec;
            if (accelerate) {
                if (cur > 7200)      step = std::max(baseSec, 1800);
                else if (cur > 1800) step = std::min(baseSec, 600);
                else if (cur > 600)  step = std::min(baseSec, 300);
                else if (cur > 180)  step = std::min(baseSec, 120);
                else if (cur > 60)   step = 60;
                else                 step = 30;
            }
            int next = cur - step;
            if (accelerate && next > 0) {
                if (step >= 1800)      next = (next / 1800) * 1800;
                else if (step >= 600)  next = (next / 600) * 600;
                else if (step >= 300)  next = (next / 300) * 300;
                else if (step >= 120)  next = (next / 120) * 120;
                else if (step >= 60)   next = (next / 60) * 60;
                else                   next = (next / 30) * 30;
            }
            if (next >= cur) next = cur - std::max(30, step);
            if (next <= 0) break;
            if (next < totalSeconds - 5) {
                checkpoints.push_back(next);
            }
            cur = next;
        }
        if (accelerate && totalSeconds >= 60) {
            if (std::find(checkpoints.begin(), checkpoints.end(), 30) == checkpoints.end()) {
                checkpoints.push_back(30);
            }
        }
        std::sort(checkpoints.begin(), checkpoints.end(), std::greater<int>());
        checkpoints.erase(std::unique(checkpoints.begin(), checkpoints.end()), checkpoints.end());
    }

    std::wstringstream cpArr;
    cpArr << L"@(";
    for (size_t i = 0; i < checkpoints.size(); i++) {
        if (i > 0) cpArr << L",";
        cpArr << checkpoints[i];
    }
    cpArr << L")";

    std::wstringstream ps;
    ps << L"$ErrorActionPreference='SilentlyContinue'\n"
       << L"$act='" << actionName << L"'\n"
       << L"$doSleep=" << doSleep << L"\n"
       << L"$deadline=[DateTimeOffset]::UtcNow.AddSeconds(" << totalSeconds << L")\n"
       << L"$cps=" << cpArr.str() << L"\n"
       << L"function Fmt($s){\n"
       << L"  if($s -ge 3600){ $h=[int][Math]::Floor($s/3600); $m=[int][Math]::Floor(($s%3600)/60); "
       << (pl ? L"if($m -gt 0){return \"$h godz. $m min\"} return \"$h godz.\"" : L"if($m -gt 0){return \"$h h $m min\"} return \"$h h\"")
       << L" }\n"
       << L"  if($s -ge 60){ $m=[int][Math]::Ceiling($s/60); return \"$m min\" }\n"
       << L"  return \"$([int][Math]::Max(1,$s)) s\"\n"
       << L"}\n"
       << L"function Show-Toast($title,$body){\n"
       << L"  try{\n"
       << L"    [Windows.UI.Notifications.ToastNotificationManager,Windows.UI.Notifications,ContentType=WindowsRuntime]|Out-Null\n"
       << L"    [Windows.Data.Xml.Dom.XmlDocument,Windows.Data.Xml.Dom.XmlDocument,ContentType=WindowsRuntime]|Out-Null\n"
       << L"    $escT=[System.Security.SecurityElement]::Escape($title)\n"
       << L"    $escB=[System.Security.SecurityElement]::Escape($body)\n"
       << L"    $xml=New-Object Windows.Data.Xml.Dom.XmlDocument\n"
       << L"    $xml.LoadXml(\"<toast><visual><binding template='ToastGeneric'><text>$escT</text><text>$escB</text></binding></visual></toast>\")\n"
       << L"    $toast=[Windows.UI.Notifications.ToastNotification]::new($xml)\n"
       << L"    $app='{1AC14E77-02E7-4E5D-B744-2EB1AE5198B7}\\WindowsPowerShell\\v1.0\\powershell.exe'\n"
       << L"    [Windows.UI.Notifications.ToastNotificationManager]::CreateToastNotifier($app).Show($toast)\n"
       << L"  }catch{}\n"
       << L"}\n";

    if (notifyEnabled && notifyOnStart) {
        ps << (pl ? L"Show-Toast 'Power Timer' (\"Zaplanowano: $act za \" + (Fmt "
                  : L"Show-Toast 'Power Timer' (\"Scheduled: $act in \" + (Fmt ")
           << totalSeconds << L"))\n";
    }

    ps << L"foreach($cp in $cps){\n"
       << L"  $target=$deadline.AddSeconds(-$cp)\n"
       << L"  $wait=($target - [DateTimeOffset]::UtcNow).TotalMilliseconds\n"
       << L"  if($wait -gt 0){ Start-Sleep -Milliseconds ([int][Math]::Min($wait,2147483647)) }\n"
       << (pl ? L"  Show-Toast 'Power Timer' (\"$act za: \" + (Fmt $cp))\n"
              : L"  Show-Toast 'Power Timer' (\"$act in: \" + (Fmt $cp))\n")
       << L"}\n"
       << L"$rem=($deadline - [DateTimeOffset]::UtcNow).TotalMilliseconds\n"
       << L"if($rem -gt 0){ Start-Sleep -Milliseconds ([int][Math]::Min($rem,2147483647)) }\n"
       << L"try{ Remove-ItemProperty -Path 'HKCU:\\Software\\PowerTimerSlider' -Name 'Action','Deadline','HelperPid' -ErrorAction SilentlyContinue }catch{}\n"
       << L"if($doSleep){\n"
       << L"  Add-Type -AssemblyName System.Windows.Forms\n"
       << L"  [System.Windows.Forms.Application]::SetSuspendState('Suspend',$false,$false)\n"
       << L"}\n";

    return ps.str();
}

void CancelScheduledAction() {
    PowerAction prev = PowerAction::None;
    int rem = 0;
    DWORD helperPid = 0;
    LoadScheduledState(prev, rem, helperPid);

    if (helperPid != 0) {
        HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, helperPid);
        if (hProc) {
            TerminateProcess(hProc, 0);
            CloseHandle(hProc);
        }
    }

    RunHiddenProcess(L"shutdown.exe /a");
    ClearScheduledState();
}

void SchedulePowerAction(PowerAction action, int seconds) {
    CancelScheduledAction();
    if (seconds < 1) seconds = 1;

    bool notifyEnabled = true;
    bool notifyOnStart = true;
    int notifyBaseMin = 10;
    bool notifyAccel = true;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        notifyEnabled = g_notifyEnabled;
        notifyOnStart = g_notifyOnStart;
        notifyBaseMin = g_notifyBaseMinutes;
        notifyAccel = g_notifyAccelerate;
    }

    if (action == PowerAction::Shutdown) {
        RunHiddenProcess(L"shutdown.exe /s /t " + std::to_wstring(seconds));
    } else if (action == PowerAction::Restart) {
        RunHiddenProcess(L"shutdown.exe /r /t " + std::to_wstring(seconds));
    }

    DWORD pid = 0;
    if (action == PowerAction::Sleep || notifyEnabled) {
        std::wstring script = BuildPowerShellMonitorScript(
            action, seconds, notifyEnabled, notifyOnStart, notifyBaseMin, notifyAccel);
        std::wstring b64 = Base64EncodeUtf16(script);
        if (!b64.empty()) {
            std::wstring cmd =
                L"powershell.exe -NoProfile -NonInteractive -WindowStyle Hidden -EncodedCommand " + b64;
            pid = RunHiddenProcess(cmd);
        }
    }

    SaveScheduledState(action, seconds, pid);
}

std::wstring FormatRemaining(int sec) {
    int h = sec / 3600;
    int m = (sec % 3600) / 60;
    int s = sec % 60;
    wchar_t buf[64] = {};
    if (h > 0) {
        swprintf_s(buf, L"%d:%02d:%02d", h, m, s);
    } else {
        swprintf_s(buf, L"%02d:%02d", m, s);
    }
    return buf;
}

// ---------- XAML helpers ----------

media::SolidColorBrush MakeBrush(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
    return media::SolidColorBrush(ui::Color{a, r, g, b});
}

void RemoveCancelBar() {
    if (g_cancelBar && g_cancelBarParent) {
        try {
            auto children = g_cancelBarParent.Children();
            uint32_t idx = 0;
            if (children.IndexOf(g_cancelBar, idx)) {
                children.RemoveAt(idx);
            }
        } catch (...) {
        }
    }
    g_cancelBar = nullptr;
    g_cancelBarParent = nullptr;
    g_cancelBarText = nullptr;
}

void CollapseActiveDrawer() {
    if (g_activeDrawer && g_activeDrawerParent) {
        try {
            auto children = g_activeDrawerParent.Children();
            uint32_t idx = 0;
            if (children.IndexOf(g_activeDrawer, idx)) {
                children.RemoveAt(idx);
            }
        } catch (...) {
        }
    }
    if (g_expandedRow) {
        try {
            if (auto ctrl = g_expandedRow.try_as<controls::Control>()) {
                ctrl.ClearValue(controls::Control::BackgroundProperty());
            }
        } catch (...) {
        }
    }
    g_activeDrawer = nullptr;
    g_activeDrawerParent = nullptr;
    g_expandedRow = nullptr;
    g_activeDrawerAction = PowerAction::None;
}

void CloseOpenPopups() {
    try {
        auto win = xaml::Window::Current();
        if (!win) return;
        auto popups = media::VisualTreeHelper::GetOpenPopups(win);
        for (auto const& popup : popups) {
            popup.IsOpen(false);
        }
    } catch (...) {
    }
}

xaml::FrameworkElement BuildInlineDrawer(PowerAction action, bool isLight) {
    bool pl = IsPolishUI();
    auto steps = GetTimeStepsCopy();
    int defaultIdx = GetDefaultStepIndex(steps);
    int maxIdx = static_cast<int>(steps.size()) - 1;

    auto drawerBg = isLight ? MakeBrush(255, 243, 243, 243) : MakeBrush(255, 38, 38, 38);
    auto primaryFg = isLight ? MakeBrush(255, 26, 26, 26) : MakeBrush(255, 245, 245, 245);
    auto mutedFg = isLight ? MakeBrush(255, 100, 100, 100) : MakeBrush(255, 165, 165, 165);
    auto activeFg = isLight ? MakeBrush(255, 160, 75, 0) : MakeBrush(255, 255, 200, 110);
    std::wstring prefix = pl ? L"Za: " : L"In: ";

    controls::Border drawer;
    drawer.Name(kDrawerName);
    drawer.Background(drawerBg);
    drawer.BorderBrush(MakeBrush(255, 0, 120, 212));
    drawer.BorderThickness(xaml::Thickness{3, 0, 0, 0});
    drawer.Padding(xaml::Thickness{12, 8, 12, 10});
    drawer.Margin(xaml::Thickness{4, 2, 4, 4});
    drawer.CornerRadius(xaml::CornerRadius{4, 4, 4, 4});
    drawer.HorizontalAlignment(xaml::HorizontalAlignment::Stretch);
    drawer.MinWidth(230);

    controls::StackPanel root;
    root.Orientation(controls::Orientation::Vertical);
    root.Spacing(6);

    controls::Grid header;
    controls::ColumnDefinition c1;
    c1.Width(xaml::GridLengthHelper::FromValueAndType(1, xaml::GridUnitType::Star));
    controls::ColumnDefinition c2;
    c2.Width(xaml::GridLengthHelper::Auto());
    header.ColumnDefinitions().Append(c1);
    header.ColumnDefinitions().Append(c2);

    controls::TextBlock valueLabel;
    valueLabel.Text(prefix + steps[defaultIdx].label);
    valueLabel.Foreground(primaryFg);
    valueLabel.FontSize(13.0);
    valueLabel.FontWeight(text::FontWeights::SemiBold());
    valueLabel.VerticalAlignment(xaml::VerticalAlignment::Center);
    controls::Grid::SetColumn(valueLabel, 0);
    header.Children().Append(valueLabel);

    controls::Button btnSchedule;
    btnSchedule.Content(winrt::box_value(pl ? L"Zaplanuj" : L"Schedule"));
    btnSchedule.Background(MakeBrush(255, 0, 120, 212));
    btnSchedule.Foreground(MakeBrush(255, 255, 255, 255));
    btnSchedule.FontSize(12.0);
    btnSchedule.FontWeight(text::FontWeights::SemiBold());
    btnSchedule.Padding(xaml::Thickness{10, 4, 10, 4});
    btnSchedule.CornerRadius(xaml::CornerRadius{4, 4, 4, 4});
    btnSchedule.BorderThickness(xaml::Thickness{0, 0, 0, 0});
    btnSchedule.HorizontalAlignment(xaml::HorizontalAlignment::Right);
    controls::Grid::SetColumn(btnSchedule, 1);
    header.Children().Append(btnSchedule);

    root.Children().Append(header);

    controls::Slider slider;
    slider.Minimum(0);
    slider.Maximum(maxIdx);
    slider.StepFrequency(1);
    slider.TickFrequency(1);
    slider.SnapsTo(primitives::SliderSnapsTo::StepValues);
    slider.Value(defaultIdx);
    slider.HorizontalAlignment(xaml::HorizontalAlignment::Stretch);
    slider.IsThumbToolTipEnabled(false);

    drawer.Tapped([](foundation::IInspectable const&, input::TappedRoutedEventArgs const& e) {
        e.Handled(true);
    });
    drawer.RightTapped([](foundation::IInspectable const&, input::RightTappedRoutedEventArgs const& e) {
        e.Handled(true);
    });

    slider.ValueChanged([valueLabel, steps, prefix](foundation::IInspectable const&,
                                                    primitives::RangeBaseValueChangedEventArgs const& e) {
        if (steps.empty()) return;
        int idx = std::clamp(static_cast<int>(std::lround(e.NewValue())),
                             0, static_cast<int>(steps.size()) - 1);
        valueLabel.Text(prefix + steps[idx].label);
    });

    root.Children().Append(slider);

    controls::Grid rangeRow;
    controls::ColumnDefinition rc1;
    rc1.Width(xaml::GridLengthHelper::FromValueAndType(1, xaml::GridUnitType::Star));
    controls::ColumnDefinition rc2;
    rc2.Width(xaml::GridLengthHelper::FromValueAndType(1, xaml::GridUnitType::Star));
    rangeRow.ColumnDefinitions().Append(rc1);
    rangeRow.ColumnDefinitions().Append(rc2);

    controls::TextBlock minLbl;
    minLbl.Text(steps.front().label);
    minLbl.Foreground(mutedFg);
    minLbl.FontSize(10.5);
    controls::Grid::SetColumn(minLbl, 0);
    rangeRow.Children().Append(minLbl);

    controls::TextBlock maxLbl;
    maxLbl.Text(steps.back().label);
    maxLbl.Foreground(mutedFg);
    maxLbl.FontSize(10.5);
    maxLbl.HorizontalAlignment(xaml::HorizontalAlignment::Right);
    controls::Grid::SetColumn(maxLbl, 1);
    rangeRow.Children().Append(maxLbl);

    root.Children().Append(rangeRow);

    btnSchedule.Click([slider, action, steps](foundation::IInspectable const&, xaml::RoutedEventArgs const&) {
        if (steps.empty()) return;
        int idx = std::clamp(static_cast<int>(std::lround(slider.Value())),
                             0, static_cast<int>(steps.size()) - 1);
        int seconds = steps[idx].seconds;
        CollapseActiveDrawer();
        RemoveCancelBar();
        CloseOpenPopups();
        SchedulePowerAction(action, seconds);
    });

    PowerAction activeAct = PowerAction::None;
    int remSec = 0;
    DWORD helperPid = 0;
    if (LoadScheduledState(activeAct, remSec, helperPid)) {
        controls::Grid activeRow;
        controls::ColumnDefinition ac1;
        ac1.Width(xaml::GridLengthHelper::FromValueAndType(1, xaml::GridUnitType::Star));
        controls::ColumnDefinition ac2;
        ac2.Width(xaml::GridLengthHelper::Auto());
        activeRow.ColumnDefinitions().Append(ac1);
        activeRow.ColumnDefinitions().Append(ac2);
        activeRow.Margin(xaml::Thickness{0, 2, 0, 0});

        controls::TextBlock infoTxt;
        infoTxt.Text((pl ? L"Aktywny: " : L"Active: ") + std::wstring(ActionDisplayName(activeAct)) +
                     L" (" + FormatRemaining(remSec) + L")");
        infoTxt.Foreground(activeFg);
        infoTxt.FontSize(11.0);
        infoTxt.VerticalAlignment(xaml::VerticalAlignment::Center);
        controls::Grid::SetColumn(infoTxt, 0);
        activeRow.Children().Append(infoTxt);

        controls::Button btnCancel;
        btnCancel.Content(winrt::box_value(pl ? L"Anuluj timer" : L"Cancel timer"));
        btnCancel.Background(MakeBrush(255, 196, 60, 60));
        btnCancel.Foreground(MakeBrush(255, 255, 255, 255));
        btnCancel.FontSize(10.5);
        btnCancel.Padding(xaml::Thickness{7, 2, 7, 2});
        btnCancel.MinWidth(0);
        btnCancel.MinHeight(0);
        btnCancel.CornerRadius(xaml::CornerRadius{4, 4, 4, 4});
        btnCancel.BorderThickness(xaml::Thickness{0, 0, 0, 0});
        controls::Grid::SetColumn(btnCancel, 1);
        activeRow.Children().Append(btnCancel);

        btnCancel.Click([activeRow](foundation::IInspectable const&, xaml::RoutedEventArgs const&) {
            CancelScheduledAction();
            activeRow.Visibility(xaml::Visibility::Collapsed);
            RemoveCancelBar();
        });

        root.Children().Append(activeRow);
    }

    drawer.Child(root);
    return drawer;
}

void UpdateQuickCancelBar(controls::Panel const& parentPanel) {
    bool showSetting = true;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        showSetting = g_showCancelRowInMenu;
    }

    PowerAction activeAct = PowerAction::None;
    int remSec = 0;
    DWORD helperPid = 0;
    bool hasTimer = showSetting && LoadScheduledState(activeAct, remSec, helperPid);

    if (!hasTimer) {
        RemoveCancelBar();
        return;
    }

    bool pl = IsPolishUI();
    std::wstring statusText = std::wstring(ActionDisplayName(activeAct)) +
                              L": " + FormatRemaining(remSec);

    if (g_cancelBar && g_cancelBarParent == parentPanel && g_cancelBarText) {
        g_cancelBarText.Text(statusText);
        return;
    }

    RemoveCancelBar();
    if (!parentPanel) return;

    bool isLight = IsLightThemeForElement(parentPanel);
    auto barBg = isLight ? MakeBrush(255, 253, 236, 236) : MakeBrush(255, 48, 30, 30);
    auto barTextFg = isLight ? MakeBrush(255, 145, 25, 25) : MakeBrush(255, 255, 210, 130);

    controls::Border bar;
    bar.Name(kCancelBarName);
    bar.Background(barBg);
    bar.BorderBrush(MakeBrush(255, 196, 60, 60));
    bar.BorderThickness(xaml::Thickness{3, 0, 0, 0});
    bar.Padding(xaml::Thickness{8, 5, 6, 5});
    bar.Margin(xaml::Thickness{4, 4, 4, 4});
    bar.CornerRadius(xaml::CornerRadius{4, 4, 4, 4});
    bar.HorizontalAlignment(xaml::HorizontalAlignment::Stretch);

    bar.Tapped([](foundation::IInspectable const&, input::TappedRoutedEventArgs const& e) {
        e.Handled(true);
    });
    bar.RightTapped([](foundation::IInspectable const&, input::RightTappedRoutedEventArgs const& e) {
        e.Handled(true);
    });

    controls::Grid grid;
    grid.ColumnSpacing(8);
    controls::ColumnDefinition c1;
    c1.Width(xaml::GridLengthHelper::FromValueAndType(1, xaml::GridUnitType::Star));
    controls::ColumnDefinition c2;
    c2.Width(xaml::GridLengthHelper::Auto());
    grid.ColumnDefinitions().Append(c1);
    grid.ColumnDefinitions().Append(c2);

    controls::TextBlock txt;
    txt.Text(statusText);
    txt.Foreground(barTextFg);
    txt.FontSize(11.5);
    txt.FontWeight(text::FontWeights::SemiBold());
    txt.VerticalAlignment(xaml::VerticalAlignment::Center);
    controls::Grid::SetColumn(txt, 0);
    grid.Children().Append(txt);

    controls::Button btn;
    btn.Content(winrt::box_value(pl ? L"Anuluj" : L"Cancel"));
    btn.Background(MakeBrush(255, 196, 60, 60));
    btn.Foreground(MakeBrush(255, 255, 255, 255));
    btn.FontSize(10.5);
    btn.FontWeight(text::FontWeights::SemiBold());
    btn.Padding(xaml::Thickness{7, 2, 7, 2});
    btn.MinWidth(0);
    btn.MinHeight(0);
    btn.CornerRadius(xaml::CornerRadius{4, 4, 4, 4});
    btn.BorderThickness(xaml::Thickness{0, 0, 0, 0});
    btn.VerticalAlignment(xaml::VerticalAlignment::Center);
    controls::Grid::SetColumn(btn, 1);
    grid.Children().Append(btn);

    btn.Click([](foundation::IInspectable const&, xaml::RoutedEventArgs const&) {
        CancelScheduledAction();
        RemoveCancelBar();
    });

    bar.Child(grid);
    parentPanel.Children().Append(bar);
    parentPanel.UpdateLayout();

    g_cancelBar = bar;
    g_cancelBarParent = parentPanel;
    g_cancelBarText = txt;
}

void ToggleInlineDrawer(xaml::FrameworkElement const& row, PowerAction action) {
    if (!row) return;

    if (g_expandedRow == row) {
        CollapseActiveDrawer();
        return;
    }

    CollapseActiveDrawer();

    xaml::DependencyObject parentObj = media::VisualTreeHelper::GetParent(row);
    auto parentPanel = parentObj.try_as<controls::Panel>();
    if (!parentPanel) {
        Wh_Log(L"PowerTimerSlider: parent of row is not a Panel (%ls)",
               winrt::get_class_name(parentObj).c_str());
        return;
    }

    auto children = parentPanel.Children();
    uint32_t rowIdx = 0;
    if (!children.IndexOf(row, rowIdx)) {
        return;
    }

    bool isLight = IsLightThemeForElement(row);
    if (auto ctrl = row.try_as<controls::Control>()) {
        ctrl.Background(isLight ? MakeBrush(255, 226, 236, 248) : MakeBrush(255, 48, 48, 48));
    }

    xaml::FrameworkElement drawer = BuildInlineDrawer(action, isLight);
    children.InsertAt(rowIdx + 1, drawer);
    parentPanel.UpdateLayout();

    g_expandedRow = row;
    g_activeDrawer = drawer;
    g_activeDrawerParent = parentPanel;
    g_activeDrawerAction = action;
}

xaml::FrameworkElement FindRowContainerForText(xaml::DependencyObject const& textObj) {
    xaml::DependencyObject cur = textObj;
    xaml::FrameworkElement best{nullptr};

    for (int depth = 0; depth < 8 && cur; depth++) {
        xaml::DependencyObject parent = media::VisualTreeHelper::GetParent(cur);
        if (!parent) break;

        auto fe = cur.try_as<xaml::FrameworkElement>();
        if (fe) {
            if (cur.try_as<controls::MenuFlyoutItem>() ||
                cur.try_as<controls::ListViewItem>() ||
                cur.try_as<controls::Button>()) {
                return fe;
            }
            if (parent.try_as<controls::StackPanel>() &&
                !parent.try_as<controls::MenuFlyoutPresenter>()) {
                best = fe;
            }
        }
        cur = parent;
    }
    return best;
}

void AttachHandlersToRow(xaml::FrameworkElement const& row, PowerAction action) {
    void* rawPtr = winrt::get_abi(row);
    if (!rawPtr || g_hookedElements.count(rawPtr)) {
        return;
    }
    g_hookedElements.insert(rawPtr);

    Wh_Log(L"PowerTimerSlider: attached to %ls (%ls)",
           winrt::get_class_name(row).c_str(), ActionDisplayName(action));

    winrt::weak_ref<xaml::FrameworkElement> weakRow = row;

    row.AddHandler(
        xaml::UIElement::RightTappedEvent(),
        winrt::box_value(input::RightTappedEventHandler(
            [weakRow, action](foundation::IInspectable const&,
                              input::RightTappedRoutedEventArgs const& e) {
                e.Handled(true);
                if (auto r = weakRow.get()) {
                    ToggleInlineDrawer(r, action);
                }
            })),
        true);

    row.AddHandler(
        xaml::UIElement::PointerPressedEvent(),
        winrt::box_value(input::PointerEventHandler(
            [](foundation::IInspectable const&, input::PointerRoutedEventArgs const& e) {
                auto pt = e.GetCurrentPoint(nullptr);
                if (pt.Properties().IsRightButtonPressed()) {
                    e.Handled(true);
                }
            })),
        true);

    row.Unloaded([rawPtr](foundation::IInspectable const&, xaml::RoutedEventArgs const&) {
        g_hookedElements.erase(rawPtr);
        if (g_expandedRow && winrt::get_abi(g_expandedRow) == rawPtr) {
            g_expandedRow = nullptr;
            g_activeDrawer = nullptr;
            g_activeDrawerParent = nullptr;
            g_activeDrawerAction = PowerAction::None;
        }
    });
}

void ScanVisualTree(xaml::DependencyObject const& root, controls::Panel& outPowerPanel, int depth = 0) {
    if (!root || depth > 14) return;

    if (auto fe = root.try_as<xaml::FrameworkElement>()) {
        auto name = fe.Name();
        if (name == kDrawerName || name == kCancelBarName) return;
    }

    if (auto tb = root.try_as<controls::TextBlock>()) {
        PowerAction action = MatchPowerActionLabel(tb.Text());
        if (action != PowerAction::None) {
            xaml::FrameworkElement row = FindRowContainerForText(tb);
            if (row) {
                AttachHandlersToRow(row, action);
                if (!outPowerPanel) {
                    if (auto p = media::VisualTreeHelper::GetParent(row).try_as<controls::Panel>()) {
                        outPowerPanel = p;
                    }
                }
            }
        }
        return;
    }

    int count = media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        ScanVisualTree(media::VisualTreeHelper::GetChild(root, i), outPowerPanel, depth + 1);
    }
}

void ScanOpenPopups() {
    try {
        auto win = xaml::Window::Current();
        if (!win) return;

        auto popups = media::VisualTreeHelper::GetOpenPopups(win);
        if (popups.Size() == 0) {
            g_expandedRow = nullptr;
            g_activeDrawer = nullptr;
            g_activeDrawerParent = nullptr;
            g_activeDrawerAction = PowerAction::None;
            g_cancelBar = nullptr;
            g_cancelBarParent = nullptr;
            g_cancelBarText = nullptr;
            return;
        }

        controls::Panel powerPanel{nullptr};
        for (auto const& popup : popups) {
            if (auto child = popup.Child()) {
                ScanVisualTree(child, powerPanel, 0);
            }
        }

        if (powerPanel) {
            UpdateQuickCancelBar(powerPanel);
        }
    } catch (...) {
    }
}

void InitOnUiThread() {
    if (g_uiInitialized || g_unloading.load()) return;

    try {
        auto win = xaml::Window::Current();
        if (!win) return;

        g_uiInitialized = true;
        Wh_Log(L"PowerTimerSlider v0.3.1: UI thread initialized");

        g_scanTimer = xaml::DispatcherTimer();
        g_scanTimer.Interval(std::chrono::milliseconds(150));
        g_scanTimer.Tick([](foundation::IInspectable const&, foundation::IInspectable const&) {
            if (!g_unloading.load()) {
                ScanOpenPopups();
            }
        });
        g_scanTimer.Start();
    } catch (...) {
    }
}

void UninitOnUiThread() {
    try {
        if (g_scanTimer) {
            g_scanTimer.Stop();
            g_scanTimer = nullptr;
        }
        CollapseActiveDrawer();
        RemoveCancelBar();
        g_hookedElements.clear();
        g_uiInitialized = false;
    } catch (...) {
    }
}

// ---------- Marshal to CoreWindow UI thread ----------

static constexpr UINT WM_APP_WH_INIT = WM_APP + 0x7A1;
static constexpr UINT WM_APP_WH_UNINIT = WM_APP + 0x7A2;

LRESULT CALLBACK CallWndHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* cwp = reinterpret_cast<CWPSTRUCT*>(lParam);
        if (cwp->message == WM_APP_WH_INIT) {
            InitOnUiThread();
        } else if (cwp->message == WM_APP_WH_UNINIT) {
            UninitOnUiThread();
        }
    }
    return CallNextHookEx(g_callWndHook, nCode, wParam, lParam);
}

BOOL CALLBACK FindCoreWindowProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;

    wchar_t cls[128] = {};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
    }
    return TRUE;
}

DWORD WINAPI InitThreadProc(LPVOID) {
    for (int attempt = 0; attempt < 40 && !g_unloading.load(); attempt++) {
        HWND found = nullptr;
        EnumWindows(FindCoreWindowProc, reinterpret_cast<LPARAM>(&found));
        if (found) {
            g_coreWnd = found;
            g_uiThreadId = GetWindowThreadProcessId(found, nullptr);
            g_callWndHook = SetWindowsHookExW(WH_CALLWNDPROC, CallWndHookProc,
                                              nullptr, g_uiThreadId);
            if (g_callWndHook) {
                SendMessageW(g_coreWnd, WM_APP_WH_INIT, 0, 0);
                break;
            }
        }
        Sleep(250);
    }
    return 0;
}

void LoadSettings() {
    int defSec = Wh_GetIntSetting(L"defaultSeconds");
    if (defSec < 5) defSec = 300;

    PCWSTR rawSteps = Wh_GetStringSetting(L"customSteps");
    std::wstring stepsStr = (rawSteps && rawSteps[0]) ? rawSteps : kDefaultStepsStr;
    Wh_FreeStringSetting(rawSteps);

    auto parsed = ParseCustomSteps(stepsStr);

    int notifyBase = Wh_GetIntSetting(L"notifyBaseMinutes");
    if (notifyBase < 1) notifyBase = 10;

    bool notifyEn = Wh_GetIntSetting(L"notifyEnabled") != 0;
    bool notifyStart = Wh_GetIntSetting(L"notifyOnStart") != 0;
    bool notifyAcc = Wh_GetIntSetting(L"notifyAccelerate") != 0;
    bool showCancel = Wh_GetIntSetting(L"showCancelRowInMenu") != 0;

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_timeSteps = std::move(parsed);
        g_defaultSeconds = defSec;
        g_notifyEnabled = notifyEn;
        g_notifyOnStart = notifyStart;
        g_notifyBaseMinutes = notifyBase;
        g_notifyAccelerate = notifyAcc;
        g_showCancelRowInMenu = showCancel;
    }

    Wh_Log(L"PowerTimerSlider: loaded %zu steps, notify=%d (base=%d min, accel=%d)",
           g_timeSteps.size(), notifyEn ? 1 : 0, notifyBase, notifyAcc ? 1 : 0);
}

} // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"PowerTimerSlider v0.3.2 init");
    LoadSettings();
    g_unloading.store(false);
    g_initThread = CreateThread(nullptr, 0, InitThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"PowerTimerSlider v0.3.1 uninit");
    g_unloading.store(true);

    if (g_initThread) {
        WaitForSingleObject(g_initThread, 3000);
        CloseHandle(g_initThread);
        g_initThread = nullptr;
    }

    if (g_coreWnd && g_callWndHook) {
        SendMessageW(g_coreWnd, WM_APP_WH_UNINIT, 0, 0);
    }
    if (g_callWndHook) {
        UnhookWindowsHookEx(g_callWndHook);
        g_callWndHook = nullptr;
    }
    g_coreWnd = nullptr;
    g_uiThreadId = 0;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
