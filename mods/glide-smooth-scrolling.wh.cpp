// ==WindhawkMod==
// @id              glide-smooth-scrolling
// @name            Glide Smooth Scrolling
// @description     Adaptive scroll smoothing with macOS momentum.
// @version         1.0.0
// @author          Asteski
// @github          https://github.com/Asteski
// @license         Apache-2.0
// @include         windhawk.exe
// @compilerOptions -ldwmapi -ladvapi32 -luser32 -lgdi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Glide Smooth Scrolling

Ports Glide's rolling-speed estimation, exact-distance easing, acceleration,
flick momentum, independent axes, Shift+wheel and display-paced wheel replay.
Ctrl+wheel, injected input, and (by default) high-resolution input pass through.
Clicking, changing target windows, or entering an excluded app cancels motion.
Apps that consume only whole wheel notches can still scroll in steps.

Wheel actions on taskbars, tray icons (including the overflow panel), and
Chromium tabs/toolbars pass through unchanged. This keeps browser tab-switching
and tray wheel-action mods responsive. Browser page content remains smoothed;
moving from the page onto tabs or toolbars cancels any remaining glide.
Browser tabs/toolbars are detected only when Chromium exposes page bounds.
If those bounds are unavailable, browser smoothing stays enabled, but the
tab/toolbar wheel-action bypass cannot be applied reliably.

WinMac Dock is excluded automatically. Glide also checks its visible window
regions, including popups and the separate dock surface, and cancels pending
replay there so window-switching, volume and other wheel actions receive the
original notches. Dock windows are discovered at startup and once per second;
their current bounds and custom regions are checked for each wheel event.

Choose a Feel preset. Fine-tuning values of -1 inherit that preset; restore all
fine-tuning values to -1 to reset. Distance and acceleration use percentages
because Windhawk settings are integers. Coasting is the exponential time constant
(about 500 ms for macOS), not the time until the motion completely stops.

**Normal scrolling in these apps:** enter executable names separated by semicolons,
for example `chrome.exe; Code.exe; my-app.exe`. Matching is case-insensitive,
ignores surrounding whitespace, and uses exact names, not paths or wildcards.
This replaces Glide's tray "Normal scrolling in <appname>" checkbox: upstream
remembers the last foreground process and adds/removes its executable from the
same exclusion list. Rules apply to the window under the pointer, not just focus.
Built-in exclusions, WPF, higher-integrity windows and fullscreen games remain.
Explorer (explorer.exe) is also always excluded; users do not need to add it
to the list. Its classic controls may accumulate small wheel events into steps.

Exam/anti-cheat pause removes this mod's mouse hook while a matching process
runs (checked every second). It does not disable Windhawk or its other mods.
The optional shortcut toggles smoothing until the mod restarts. Enable/disable
and launch at sign-in are managed by Windhawk; no extra tray icon, updater,
Slint UI, config file, or autostart entry is installed. Windhawk provides logs.

## Explorer and legacy Win32 controls

Explorer is excluded automatically, and this mod does not provide native 
smooth scrolling for classic Win32 controls. For those, use [Smooth Scroll for Win32](https://windhawk.net/mods/smooth-scroll-win32)
by [crazyboyybs](https://github.com/crazyboyybs).
When using both mods, add any other apps handled by Smooth Scroll for Win32 to
this mod's **Exclusions** list to avoid overlapping scroll processing.

## Chrome and Edge

Chromium browsers add their own smooth-scrolling animation to every wheel event, 
so on top of Glide they can feel slightly rubbery. For the most direct feel, 
turn it off at `chrome://flags/#smooth-scrolling` (or `edge://flags/#smooth-scrolling`).

## Feel preset defaults

Each Feel supplies the defaults below. Set a Fine-tuning value to **-1** to
use the selected preset's value, and set **Keep coasting after a quick flick**
to **Use Feel preset** to inherit its On/Off state. This option defaults to
**Off**, overriding the preset's coasting state until you change it. Explicit overrides remain
in effect when you change Feel. Times marked with ≈ are rounded for display.

| Setting | macOS Magic Mouse | macOS Trackpad | Subtle | Snappy |
| --- | --- | --- | --- | --- |
| Distance per notch | 100% | 100% | 100% | 100% |
| Glide time | ≈249.6 ms | ≈332.9 ms | ≈166.4 ms | ≈124.8 ms |
| Keep coasting after a quick flick | On | On | Off | On |
| Coasting | ≈499.5 ms | ≈499.5 ms | ≈499.5 ms (inactive while coasting is Off) | ≈99.5 ms |
| Acceleration | 200% | 300% | 50% | 150% |
| Top speed | 40 notches/s | 50 notches/s | 40 notches/s | 50 notches/s |
| Maximum gap between flick notches | 45 ms | 60 ms | 45 ms | 40 ms |
| Notches needed for a flick | 3 | 2 | 3 | 3 |
| Acceleration window | 120 ms | 150 ms | 100 ms | 100 ms |

Natural scrolling, high-resolution wheel smoothing, exclusions and shortcuts
are independent settings; choosing a Feel does not change them.

## Credits

Based on [Glide](https://github.com/Tech-Savant20/glide) by
[Tech-Savant20](https://github.com/Tech-Savant20) and the Glide contributors.
Licensed under [Apache 2.0](https://github.com/Tech-Savant20/glide/blob/6b7a54b38c327f6e7f0a92f83aa79ab41fea12ca/LICENSE-APACHE).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- feel: magic-mouse
  $name: Feel
  $options:
  - magic-mouse: macOS Magic Mouse
  - trackpad: macOS Trackpad
  - subtle: Subtle
  - snappy: Snappy
- momentum: "off"
  $name: Keep coasting after a quick flick
  $options:
  - preset: Use Feel preset
  - "on": "On"
  - "off": "Off"
- natural: false
  $name: Natural scrolling (reverse direction)
- smoothHires: false
  $name: Also smooth high-resolution and free-spinning wheels
- tuning:
  - distancePercent: -1
    $name: Distance per notch (%)
    $description: "-1 = preset; 100 = normal Windows distance. Range 5-1000."
  - glideMs: -1
    $name: Glide time (ms)
    $description: "-1 = preset. Range 10-5000; upstream UI uses 100-600."
  - coastMs: -1
    $name: Coasting (ms)
    $description: "-1 = preset. Range 10-10000; upstream UI uses 100-1500."
  - accelerationPercent: -1
    $name: Acceleration (%)
    $description: "-1 = preset; 0 = off; 200 = up to 3x distance. Range 0-1000."
  - maxSpeed: -1
    $name: Top speed (notches per second)
    $description: "-1 = preset. Range 1-1000."
  - flickGapMs: -1
    $name: Maximum gap between flick notches (ms)
    $description: "-1 = preset. Range 1-1000."
  - flickNotches: -1
    $name: Notches needed for a flick
    $description: "-1 = preset. Range 1-100."
  - accelerationWindowMs: -1
    $name: Acceleration window (ms)
    $description: "-1 = preset. Range 1-2000."
  $name: Fine-tuning
- exclusions:
  - excludedApps: ""
    $name: Normal scrolling in these apps
    $description: "Exact executable names separated by semicolons, e.g. chrome.exe; Code.exe"
  - pauseDuringExams: true
    $name: Stop smoothing while exam software runs
  - examApps: ""
    $name: Additional exam processes (semicolon-separated)
    $description: Matches process-name prefixes, ignoring punctuation and case, as in Glide.
  - pauseDuringAntiCheat: true
    $name: Stop smoothing while games with anti-cheat run
  - toggleHotkey: ""
    $name: On/off shortcut
    $description: "Optional, e.g. Ctrl+Alt+G or Win+Shift+F9. Requires a modifier and A-Z, 0-9 or F1-F24."
  $name: Exclusions
*/
// ==/WindhawkModSettings==

// SPDX-License-Identifier: Apache-2.0
#include <algorithm>
#include <array>
#include <cmath>
#include <cwctype>
#include <string>
#include <vector>

// Apache-2.0: translated from glide-engine/src/{lib,presets}.rs.
namespace Glide {
struct Params {
    double step = 120, ease = 12, rollGap = .4, firstGap = .2;
    bool momentum = true;
    double friction = -std::log(.998) * 1000, flickGap = .045;
    unsigned flickNotches = 3;
    double acceleration = 2, accelerationWindow = .12, maxSpeed = 4800,
           stopSpeed = 20;
};
Params Preset(int index) {
    Params p;
    if (index == 1) {
        p.ease = 9;
        p.rollGap = .45;
        p.flickGap = .06;
        p.flickNotches = 2;
        p.acceleration = 3;
        p.accelerationWindow = .15;
        p.maxSpeed = 6000;
    } else if (index == 2) {
        p.ease = 18;
        p.rollGap = .35;
        p.firstGap = .18;
        p.momentum = false;
        p.acceleration = .5;
        p.accelerationWindow = .1;
    } else if (index == 3) {
        p.ease = 24;
        p.rollGap = .3;
        p.firstGap = .15;
        p.friction = -std::log(.99) * 1000;
        p.flickGap = .04;
        p.acceleration = 1.5;
        p.accelerationWindow = .1;
        p.maxSpeed = 6000;
        p.stopSpeed = 30;
    }
    return p;
}
double Sign(double x) {
    return std::copysign(1.0, x);
}
struct Axis {
    enum Phase { Idle, Rolling, Gliding } phase = Idle;
    double owed = 0, velocity = 0, finger = 0, since = 0, carry = 0, last = 0,
           gap = 0;
    unsigned burst = 0;
    bool hasLast = false, coast = false, measured = false;
    void Halt() {
        double t = last;
        bool valid = hasLast;
        *this = Axis{};
        last = t;
        hasLast = valid;
    }
    double Cruise(double target, double dt) {
        velocity += (target - velocity) * (1 - std::exp(-dt / .03));
        double travel = velocity * dt;
        if (std::abs(travel) > std::abs(owed) || Sign(travel) != Sign(owed))
            travel = owed;
        owed -= travel;
        return travel;
    }
    double Advance(double dt, const Params& p) {
        since += dt;
        double dir = Sign(owed);
        if (phase == Rolling) {
            double due = 1.25 * gap - since;
            if (due > 0)
                return Cruise(std::clamp(owed / (due + 1 / p.ease), -p.maxSpeed,
                                         p.maxSpeed),
                              dt);
            if (coast) {
                double speed = std::max(std::abs(velocity), std::abs(finger));
                velocity = dir * speed;
                owed = dir * std::max(std::abs(owed), speed / p.friction);
            }
            phase = Gliding;
        }
        double settle = coast ? p.friction : p.ease;
        if (Sign(velocity) != dir || velocity == 0)
            velocity = std::clamp(owed * settle, -p.maxSpeed, p.maxSpeed);
        double k = std::abs(velocity / owed);
        if (!std::isfinite(k)) {
            Halt();
            return 0;
        }
        if (k < settle * .999)
            return Cruise(std::clamp(owed * settle, -p.maxSpeed, p.maxSpeed),
                          dt);
        double decay = std::exp(-k * dt), travel = velocity / k * (1 - decay);
        velocity *= decay;
        owed -= travel;
        if (std::abs(velocity) < p.stopSpeed) {
            travel += owed;
            Halt();
        }
        return travel;
    }
};
struct Engine {
    Params p;
    std::array<Axis, 2> axes{};
    double usualGap;
    explicit Engine(Params params = Params{})
        : p(params), usualGap(params.firstGap) {}
    bool Active() const {
        return axes[0].phase != Axis::Idle || axes[1].phase != Axis::Idle;
    }
    void Stop() {
        for (auto& s : axes)
            s.Halt();
    }
    void Notch(int axis, double notches, double now) {
        if (!notches)
            return;
        auto& s = axes[axis];
        if (s.phase != Axis::Idle && Sign(s.owed) != Sign(notches))
            s.Halt();
        double gap = now - s.last;
        bool valid = s.hasLast && gap >= 0;
        s.last = now;
        s.hasLast = true;
        s.burst =
            valid && gap < p.flickGap ? std::min(s.burst + 1, 1000000u) : 1;
        s.coast = p.momentum && s.burst >= p.flickNotches;
        double boost = valid ? std::clamp((p.accelerationWindow - gap) /
                                              p.accelerationWindow,
                                          0.0, 1.0)
                             : 0;
        s.owed += notches * p.step * (1 + p.acceleration * boost * boost);
        s.since = 0;
        bool measured = false;
        if (valid && gap < p.rollGap) {
            gap = std::max(gap, .001);
            measured = true;
            if (gap >= p.flickGap) {
                usualGap = .8 * usualGap + .2 * gap;
                if (s.phase == Axis::Rolling && s.measured)
                    gap = s.gap + .3 * (gap - s.gap);
            }
        } else {
            // Rust f64::clamp panics for inverted bounds. Keep custom flick
            // gaps safe.
            gap = std::clamp(usualGap, std::min(p.flickGap, p.rollGap),
                             p.rollGap);
        }
        bool idle = s.phase == Axis::Idle;
        s.phase = Axis::Rolling;
        s.gap = gap;
        s.measured = measured;
        s.finger = std::clamp(s.owed / (1.25 * gap + 1 / p.ease), -p.maxSpeed,
                              p.maxSpeed);
        if (idle)
            s.velocity = s.finger;
    }
    std::array<int, 2> Tick(double dt) {
        std::array<int, 2> out{};
        for (int i = 0; i < 2; i++) {
            auto& s = axes[i];
            if (s.phase == Axis::Idle)
                continue;
            // Preserve carry before Advance, which may reset the axis.
            double carry = s.carry;
            double total = carry + s.Advance(dt, p);
            if (s.phase == Axis::Idle) {
                out[i] = int(std::round(total));
                s.carry = 0;
            } else {
                out[i] = int(std::trunc(total));
                s.carry = total - out[i];
            }
        }
        return out;
    }
};
std::wstring Lower(std::wstring s) {
    for (auto& c : s)
        c = std::towlower(c);
    return s;
}
std::wstring Trim(std::wstring s) {
    auto first = s.find_first_not_of(L" \t\r\n"),
         last = s.find_last_not_of(L" \t\r\n");
    return first == s.npos ? L"" : s.substr(first, last - first + 1);
}
std::vector<std::wstring> Split(const std::wstring& text,
                                wchar_t delimiter = L';') {
    std::vector<std::wstring> result;
    size_t start = 0;
    do {
        size_t end = text.find(delimiter, start);
        auto part = Lower(
            Trim(text.substr(start, end == text.npos ? end : end - start)));
        if (!part.empty())
            result.push_back(part);
        if (end == text.npos)
            break;
        start = end + 1;
    } while (true);
    return result;
}
std::wstring Normalize(const std::wstring& s) {
    std::wstring out;
    for (auto c : s)
        if (std::iswalnum(c))
            out += std::towlower(c);
    return out;
}
bool PrefixMatch(const std::wstring& process, std::wstring pattern) {
    pattern = Lower(Trim(pattern));
    if (pattern.ends_with(L".exe"))
        pattern.resize(pattern.size() - 4);
    pattern = Normalize(pattern);
    return !pattern.empty() && Normalize(process).starts_with(pattern);
}
}  // namespace Glide

#ifndef GLIDE_ENGINE_TEST
#include <dwmapi.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <windhawk_api.h>
#include <windows.h>
#include <atomic>
#include <mutex>
#include <unordered_map>

namespace {
struct Settings {
    Glide::Params params;
    bool natural = false, hires = false, exams = true, antiCheat = true;
    std::vector<std::wstring> excluded, examApps;
    std::wstring hotkey;
};
Settings g_settings;
unsigned g_settingsRevision = 0;  // guarded by g_lock
std::mutex g_lock;
Glide::Engine g_engine;
HWND g_target = nullptr;
std::atomic<unsigned> g_generation{0};
std::atomic<bool> g_suspended{false}, g_enabled{true}, g_animatorAlive{false};
std::atomic<unsigned long long> g_events{0};
HANDLE g_stop = nullptr, g_wake = nullptr, g_ready = nullptr;
HANDLE g_hookThread = nullptr, g_animationThread = nullptr,
       g_monitorThread = nullptr;
DWORD g_hookThreadId = 0;
HHOOK g_hook = nullptr;
bool g_hookReady = false;
constexpr UINT kPolicy = WM_APP + 10, kReload = WM_APP + 11;
DWORD g_integrity = 0;
const auto kBuiltIn = Glide::Split(
    L"WinMac.Dock.exe;"
    L"explorer.exe;Notepad.exe;SystemSettings.exe;ApplicationFrameHost.exe;"
    L"CalculatorApp.exe;Photos.exe;WinStore.App.exe;"
    L"reaper.exe;java.exe;LeagueOfLegends.exe;VALORANT.exe;VALORANT-Win64-"
    L"Shipping.exe;csgo.exe;cs2.exe;"
    L"dota2.exe;r5apex.exe;RainbowSix.exe;FortniteClient-Win64-Shipping.exe;"
    L"TslGame.exe;GTA5.exe;RDR2.exe;"
    L"eldenring.exe;Cyberpunk2077.exe;witcher3.exe;javaw.exe;Minecraft.Windows."
    L"exe;RocketLeague.exe;"
    L"Overwatch.exe;Wow.exe;ffxiv_dx11.exe;Warframe.x64.exe;factorio.exe;"
    L"Terraria.exe;StardewValley.exe;"
    L"eurotrucks2.exe;amtrucks.exe;RobloxPlayerBeta.exe");
const auto kExams = Glide::Split(
    L"safeexambrowser;lockdownbrowser;examplify;guardianbrowser;onvue;"
    L"browserlock;inspera");
const auto kAntiCheat = Glide::Split(
    L"valorantwin64shipping;leagueoflegends;easyanticheat;beservice");

std::wstring Setting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    if (value)
        Wh_FreeStringSetting(value);
    return result;
}
Settings ReadSettings() {
    Settings s;
    auto feel = Setting(L"feel");
    s.params = Glide::Preset(feel == L"trackpad" ? 1
                             : feel == L"subtle" ? 2
                             : feel == L"snappy" ? 3
                                                 : 0);
    auto tune = [](PCWSTR key, double& value, int low, int high,
                   double factor) {
        int n = Wh_GetIntSetting(key);
        if (n >= 0)
            value = std::clamp(n, low, high) * factor;
    };
    auto& p = s.params;
    tune(L"tuning.distancePercent", p.step, 5, 1000, 1.2);
    int glide = Wh_GetIntSetting(L"tuning.glideMs");
    if (glide >= 0)
        p.ease = 2995.732273553991 / std::clamp(glide, 10, 5000);
    auto momentum = Setting(L"momentum");
    if (momentum == L"on" || momentum == L"off")
        p.momentum = momentum == L"on";
    int coast = Wh_GetIntSetting(L"tuning.coastMs");
    if (coast >= 0)
        p.friction = 1000.0 / std::clamp(coast, 10, 10000);
    tune(L"tuning.accelerationPercent", p.acceleration, 0, 1000, .01);
    tune(L"tuning.maxSpeed", p.maxSpeed, 1, 1000, 120);
    tune(L"tuning.flickGapMs", p.flickGap, 1, 1000, .001);
    int count = Wh_GetIntSetting(L"tuning.flickNotches");
    if (count >= 0)
        p.flickNotches = std::clamp(count, 1, 100);
    tune(L"tuning.accelerationWindowMs", p.accelerationWindow, 1, 2000, .001);
    s.natural = Wh_GetIntSetting(L"natural");
    s.hires = Wh_GetIntSetting(L"smoothHires");
    s.exams = Wh_GetIntSetting(L"exclusions.pauseDuringExams");
    s.antiCheat = Wh_GetIntSetting(L"exclusions.pauseDuringAntiCheat");
    s.excluded = Glide::Split(Setting(L"exclusions.excludedApps"));
    s.examApps = Glide::Split(Setting(L"exclusions.examApps"));
    s.hotkey = Setting(L"exclusions.toggleHotkey");
    return s;
}
void CancelLocked() {
    g_engine.Stop();
    g_target = nullptr;
    ++g_generation;
}
void Cancel() {
    std::lock_guard guard(g_lock);
    CancelLocked();
}
bool Integrity(HANDLE process, DWORD& level) {
    HANDLE token;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token))
        return false;
    alignas(TOKEN_MANDATORY_LABEL)
        BYTE data[sizeof(TOKEN_MANDATORY_LABEL) + SECURITY_MAX_SID_SIZE];
    DWORD bytes = 0;
    bool ok = GetTokenInformation(token, TokenIntegrityLevel, data,
                                  sizeof(data), &bytes);
    if (ok) {
        PSID sid = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(data)->Label.Sid;
        BYTE count = *GetSidSubAuthorityCount(sid);
        if (count)
            level = *GetSidSubAuthority(sid, count - 1);
        else
            ok = false;
    }
    CloseHandle(token);
    return ok;
}
struct Facts {
    ULONGLONG checked;
    bool skip;
};
// Only accessed by the hook thread; settings reload clears it.
std::unordered_map<DWORD, Facts> g_processes;
bool SkipProcess(DWORD pid) {
    ULONGLONG now = GetTickCount64();
    auto it = g_processes.find(pid);
    if (it != g_processes.end() && now - it->second.checked < 5000)
        return it->second.skip;
    bool skip = true;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        wchar_t path[32768];
        DWORD size = ARRAYSIZE(path), level = 0;
        if (QueryFullProcessImageNameW(process, 0, path, &size) &&
            Integrity(process, level) && level <= g_integrity) {
            auto name = Glide::Lower(std::wstring(path));
            name = name.substr(name.find_last_of(L"\\/") + 1);
            skip = std::find(kBuiltIn.begin(), kBuiltIn.end(), name) !=
                   kBuiltIn.end();
            std::lock_guard guard(g_lock);
            skip = skip || std::find(g_settings.excluded.begin(),
                                     g_settings.excluded.end(),
                                     name) != g_settings.excluded.end();
        }
        CloseHandle(process);
    }
    if (g_processes.size() > 256)
        g_processes.clear();
    g_processes[pid] = {now, skip};
    return skip;
}
HWND WindowAt(POINT pt) {
    HWND leaf = WindowFromPoint(pt);
    if (!leaf)
        return nullptr;
    HWND root = GetAncestor(leaf, GA_ROOTOWNER);
    return root ? root : leaf;
}

struct DockWindowRef {
    HWND window;
    DWORD pid;
};
std::mutex g_dockLock;
std::vector<DockWindowRef> g_dockWindows;
constexpr ULONG_PTR kReplayMarker = 0x474C4944;

struct DockWindowSearch {
    std::vector<DWORD> pids;
    std::vector<DockWindowRef> windows;
};

BOOL CALLBACK CollectDockWindow(HWND window, LPARAM data) {
    auto& search = *reinterpret_cast<DockWindowSearch*>(data);
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (std::find(search.pids.begin(), search.pids.end(), pid) !=
        search.pids.end())
        search.windows.push_back({window, pid});
    return TRUE;
}

// Discovery runs outside the input callback. Keep handles, not rectangles:
// magnification, autohide and window regions change while the pointer moves.
void RefreshDockWindows() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return;
    DockWindowSearch search;
    PROCESSENTRY32W entry{sizeof(entry)};
    if (Process32FirstW(snapshot, &entry))
        do {
            if (!_wcsicmp(entry.szExeFile, L"WinMac.Dock.exe"))
                search.pids.push_back(entry.th32ProcessID);
        } while (Process32NextW(snapshot, &entry));
    CloseHandle(snapshot);
    EnumWindows(CollectDockWindow, reinterpret_cast<LPARAM>(&search));
    std::lock_guard guard(g_dockLock);
    g_dockWindows = std::move(search.windows);
}

bool DockWindowContains(const DockWindowRef& dock, POINT point) {
    DWORD pid = 0;
    GetWindowThreadProcessId(dock.window, &pid);
    if (pid != dock.pid || !IsWindowVisible(dock.window) ||
        IsIconic(dock.window))
        return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(dock.window, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked)
        return false;
    RECT bounds{};
    if (!GetWindowRect(dock.window, &bounds) || !PtInRect(&bounds, point))
        return false;
    HRGN region = CreateRectRgn(0, 0, 0, 0);
    if (!region)
        return true;
    int kind = GetWindowRgn(dock.window, region);
    // ERROR means no custom region. Respect shaped regions so transparent
    // gaps around the dock do not disable scrolling in the application below.
    bool inside = kind == ERROR || PtInRegion(region, point.x - bounds.left,
                                              point.y - bounds.top);
    DeleteObject(region);
    return inside;
}

bool IsDockPoint(POINT point) {
    std::lock_guard guard(g_dockLock);
    for (const auto& dock : g_dockWindows)
        if (DockWindowContains(dock, point))
            return true;
    return false;
}
// Preserve wheel-action compatibility from Smooth Wheel 0.2.5.
bool IsTaskbarClass(PCWSTR name) {
    return _wcsicmp(name, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(name, L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(name, L"NotifyIconOverflowWindow") == 0 ||
           _wcsicmp(name, L"TopLevelWindowForOverflowXamlIsland") == 0;
}

struct RenderAreaSearch {
    POINT point;
    bool found = false;
    bool contains = false;
};

BOOL CALLBACK FindBrowserPage(HWND window, LPARAM param) {
    auto& search = *reinterpret_cast<RenderAreaSearch*>(param);
    wchar_t name[128];
    if (!IsWindowVisible(window) ||
        !GetClassNameW(window, name, ARRAYSIZE(name)) ||
        _wcsicmp(name, L"Chrome_RenderWidgetHostHWND") != 0)
        return TRUE;
    RECT bounds;
    if (GetWindowRect(window, &bounds) && !IsRectEmpty(&bounds)) {
        search.found = true;
        if (PtInRect(&bounds, search.point)) {
            search.contains = true;
            return FALSE;
        }
    }
    return TRUE;
}

bool IsWheelActionSurface(HWND leaf, POINT point) {
    if (!leaf)
        return false;
    HWND root = GetAncestor(leaf, GA_ROOT);
    wchar_t name[128];
    // Walk ancestors too: XAML input sites, tray icons and classic taskbar
    // children must all receive complete, unmodified physical notches.
    for (HWND window = leaf; window; window = GetParent(window)) {
        if (GetClassNameW(window, name, ARRAYSIZE(name)) &&
            IsTaskbarClass(name))
            return true;
        if (window == root)
            break;
    }
    if (!root || !GetClassNameW(root, name, ARRAYSIZE(name)))
        return false;
    if ((_wcsicmp(name, L"Chrome_WidgetWin_1") != 0 &&
         _wcsicmp(name, L"YandexBrowser_WidgetWin_1") != 0) ||
        !(GetWindowLongW(root, GWL_STYLE) & WS_SYSMENU))
        return false;

    // Chromium paints tabs and toolbars in the top-level window. The visible
    // renderer child identifies page content without fragile DPI-dependent
    // tab-height guesses or synchronous accessibility/hit-test calls.
    RenderAreaSearch search{point};
    EnumChildWindows(root, FindBrowserPage, reinterpret_cast<LPARAM>(&search));
    // Some Chromium versions/configurations omit this legacy accessibility
    // child. Unknown bounds are not evidence of browser UI: keep smoothing
    // instead of excluding the entire browser (including all page content).
    // D3D compositor windows are not a reliable substitute for page bounds.
    return search.found && !search.contains;
}

bool IsWpf(HWND w) {
    wchar_t name[128]{};
    GetClassNameW(w, name, ARRAYSIZE(name));
    return std::wstring(name).starts_with(L"HwndWrapper");
}
bool FullscreenGame(HWND root) {
    CURSORINFO cursor{sizeof(cursor)};
    if (!GetCursorInfo(&cursor) || (cursor.flags & CURSOR_SHOWING))
        return false;
    wchar_t name[128]{};
    GetClassNameW(root, name, ARRAYSIZE(name));
    if (!wcscmp(name, L"Progman") || !wcscmp(name, L"WorkerW"))
        return false;
    if ((GetWindowLongW(root, GWL_STYLE) & WS_CAPTION) == WS_CAPTION ||
        IsZoomed(root))
        return false;
    RECT r{};
    MONITORINFO m{sizeof(m)};
    if (!GetWindowRect(root, &r) ||
        !GetMonitorInfoW(MonitorFromWindow(root, MONITOR_DEFAULTTONEAREST), &m))
        return false;
    return r.left <= m.rcMonitor.left && r.top <= m.rcMonitor.top &&
           r.right >= m.rcMonitor.right && r.bottom >= m.rcMonitor.bottom;
}
bool SkipTarget(POINT pt) {
    if (IsDockPoint(pt))
        return true;
    HWND leaf = WindowFromPoint(pt), root = GetAncestor(leaf, GA_ROOT);
    if (!leaf)
        return true;
    if (IsWheelActionSurface(leaf, pt))
        return true;
    if (IsWpf(leaf) || IsWpf(root) || FullscreenGame(root))
        return true;
    DWORD pid = 0;
    GetWindowThreadProcessId(leaf, &pid);
    return !pid || SkipProcess(pid);
}
LRESULT CALLBACK MouseProc(int code, WPARAM message, LPARAM lp) {
    ++g_events;
    if (code == HC_ACTION) {
        const auto& input = *reinterpret_cast<MSLLHOOKSTRUCT*>(lp);
        // Close the race between the animator's cursor check and SendInput.
        // Only suppress our own replay, never physical input or another tool's.
        if ((input.flags & LLMHF_INJECTED) &&
            input.dwExtraInfo == kReplayMarker &&
            (message == WM_MOUSEWHEEL || message == WM_MOUSEHWHEEL) &&
            IsDockPoint(input.pt)) {
            Cancel();
            return 1;
        }
        if (!(input.flags & LLMHF_INJECTED)) {
            if (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN ||
                message == WM_MBUTTONDOWN || message == WM_XBUTTONDOWN)
                Cancel();
            else if (message == WM_MOUSEWHEEL || message == WM_MOUSEHWHEEL) {
                int delta = static_cast<short>(HIWORD(input.mouseData));
                bool hires;
                {
                    std::lock_guard guard(g_lock);
                    hires = g_settings.hires;
                }
                if (!delta || !g_enabled || g_suspended || !g_animatorAlive ||
                    (!hires && delta % WHEEL_DELTA) ||
                    GetAsyncKeyState(VK_CONTROL) < 0 || SkipTarget(input.pt)) {
                    Cancel();
                } else {
                    std::lock_guard guard(g_lock);
                    HWND target = WindowAt(input.pt);
                    if (target != g_target)
                        CancelLocked();
                    g_target = target;
                    int axis = message == WM_MOUSEHWHEEL ? 1 : 0;
                    double notches = delta / 120.0;
                    if (!axis && GetAsyncKeyState(VK_SHIFT) < 0) {
                        axis = 1;
                        notches = -notches;
                    }
                    if (g_settings.natural)
                        notches = -notches;
                    // 64-bit monotonic clock avoids the hook timestamp's 49-day
                    // wrap.
                    g_engine.Notch(axis, notches, GetTickCount64() / 1000.0);
                    SetEvent(g_wake);
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(nullptr, code, message, lp);
}
bool ParseHotkey(const std::wstring& text, UINT& mods, UINT& vk) {
    mods = MOD_NOREPEAT;
    vk = 0;
    // Empty tokens are invalid, including a trailing '+'.
    if (text.empty() || text.front() == L'+' || text.back() == L'+' ||
        text.find(L"++") != text.npos)
        return false;
    auto parts = Glide::Split(text, L'+');
    if (parts.size() != 1 + size_t(std::count(text.begin(), text.end(), L'+')))
        return false;
    for (const auto& part : parts) {
        if (part == L"ctrl" || part == L"control")
            mods |= MOD_CONTROL;
        else if (part == L"alt")
            mods |= MOD_ALT;
        else if (part == L"shift")
            mods |= MOD_SHIFT;
        else if (part == L"win" || part == L"windows")
            mods |= MOD_WIN;
        else {
            if (vk)
                return false;
            if (part.size() == 1 && ((part[0] >= L'a' && part[0] <= L'z') ||
                                     (part[0] >= L'0' && part[0] <= L'9')))
                vk = std::towupper(part[0]);
            else if (part.size() >= 2 && part[0] == L'f') {
                wchar_t* end;
                long n = wcstol(part.c_str() + 1, &end, 10);
                if (*end || n < 1 || n > 24)
                    return false;
                vk = VK_F1 + UINT(n) - 1;
            } else
                return false;
        }
    }
    return vk && mods != MOD_NOREPEAT;
}
void SetHotkey() {
    UnregisterHotKey(nullptr, 1);
    std::wstring key;
    {
        std::lock_guard guard(g_lock);
        key = g_settings.hotkey;
    }
    if (Glide::Trim(key).empty())
        return;
    UINT mods, vk;
    if (!ParseHotkey(key, mods, vk) || !RegisterHotKey(nullptr, 1, mods, vk))
        Wh_Log(L"Could not register shortcut '%s' (invalid or already in use)",
               key.c_str());
}
void ReconcileHook(bool force = false) {
    bool wanted = g_enabled && !g_suspended;
    if (g_hook && (!wanted || force)) {
        UnhookWindowsHookEx(g_hook);
        g_hook = nullptr;
        Cancel();
    }
    if (wanted && !g_hook) {
        HMODULE module = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<PCWSTR>(MouseProc), &module);
        g_hook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, module, 0);
        if (!g_hook)
            Wh_Log(L"Mouse hook installation failed: %lu", GetLastError());
    }
}
DWORD WINAPI HookThread(void*) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetHotkey();
    ReconcileHook();
    // Suspended startup intentionally has no hook.
    g_hookReady = g_hook || g_suspended;
    SetEvent(g_ready);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kReload) {
            g_processes.clear();
            SetHotkey();
            ReconcileHook();
        } else if (msg.message == kPolicy)
            ReconcileHook(msg.wParam != 0);
        else if (msg.message == WM_HOTKEY && msg.wParam == 1) {
            g_enabled = !g_enabled.load();
            ReconcileHook();
            Wh_Log(L"Smoothing %s",
                   g_enabled ? L"enabled" : L"disabled by shortcut");
        }
    }
    if (g_hook)
        UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    UnregisterHotKey(nullptr, 1);
    Cancel();
    return 0;
}
bool PauseRequired(const Settings& settings) {
    if (!settings.exams && !settings.antiCheat)
        return false;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return true;  // fail closed until next scan
    PROCESSENTRY32W entry{sizeof(entry)};
    bool paused = false;
    auto matches = [&](const auto& list) {
        for (const auto& p : list)
            if (Glide::PrefixMatch(entry.szExeFile, p))
                return true;
        return false;
    };
    if (Process32FirstW(snapshot, &entry))
        do {
            if ((settings.exams &&
                 (matches(kExams) || matches(settings.examApps))) ||
                (settings.antiCheat && matches(kAntiCheat))) {
                paused = true;
                break;
            }
        } while (Process32NextW(snapshot, &entry));
    CloseHandle(snapshot);
    return paused;
}
DWORD WINAPI MonitorThread(void*) {
    POINT previous{};
    GetCursorPos(&previous);
    auto events = g_events.load();
    unsigned strikes = 0;
    while (WaitForSingleObject(g_stop, 1000) == WAIT_TIMEOUT) {
        RefreshDockWindows();
        Settings settings;
        unsigned revision;
        {
            std::lock_guard guard(g_lock);
            settings = g_settings;
            revision = g_settingsRevision;
        }
        bool paused = PauseRequired(settings);
        {
            std::lock_guard guard(g_lock);
            if (revision != g_settingsRevision)
                continue;  // discard a stale process scan
            if (g_suspended.exchange(paused) != paused) {
                CancelLocked();
                Wh_Log(L"Automatic pause %s", paused ? L"active" : L"ended");
            }
        }
        POINT now{};
        GetCursorPos(&now);
        auto seen = g_events.load();
        if (!g_enabled || paused || seen != events)
            strikes = 0;
        else if (now.x != previous.x || now.y != previous.y)
            ++strikes;
        bool reinstall = strikes >= 2;
        if (reinstall) {
            strikes = 0;
            Wh_Log(L"Reinstalling unresponsive mouse hook");
        }
        PostThreadMessageW(g_hookThreadId, kPolicy, reinstall, 0);
        events = seen;
        previous = now;
    }
    return 0;
}
double NominalFrame() {
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    return EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &mode) &&
                   mode.dmDisplayFrequency > 1
               ? 1.0 / mode.dmDisplayFrequency
               : 1.0 / 60;
}
DWORD WINAPI AnimationThread(void*) {
    g_animatorAlive = true;
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr,
                                          CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                          TIMER_ALL_ACCESS);
    LARGE_INTEGER frequency, last;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&last);
    ULONGLONG lastVblank = 0;
    bool active = false;
    double frame = NominalFrame();
    HANDLE idleWait[] = {g_stop, g_wake};
    while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        double dt = frame;
        if (!active) {
            if (WaitForMultipleObjects(2, idleWait, FALSE, INFINITE) !=
                WAIT_OBJECT_0 + 1)
                break;
            frame = NominalFrame();
            dt = frame;
            lastVblank = 0;
        } else {
            DWM_TIMING_INFO info{sizeof(info)};
            bool paced = SUCCEEDED(DwmFlush()) &&
                         SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &info));
            if (paced && (!lastVblank || info.qpcVBlank > lastVblank)) {
                dt = lastVblank ? double(info.qpcVBlank - lastVblank) /
                                      frequency.QuadPart
                                : frame;
                lastVblank = info.qpcVBlank;
            } else {
                lastVblank = 0;
                LARGE_INTEGER due;
                due.QuadPart = -LONGLONG(frame * 1e7);
                if (timer &&
                    SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
                    HANDLE waits[] = {g_stop, timer};
                    if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) ==
                        WAIT_OBJECT_0)
                        break;
                } else if (WaitForSingleObject(
                               g_stop, DWORD(std::ceil(frame * 1000))) ==
                           WAIT_OBJECT_0)
                    break;
                LARGE_INTEGER now;
                QueryPerformanceCounter(&now);
                dt = double(now.QuadPart - last.QuadPart) / frequency.QuadPart;
            }
        }
        QueryPerformanceCounter(&last);
        std::array<int, 2> output{};
        unsigned generation;
        {
            std::lock_guard guard(g_lock);
            POINT pt{};
            if (!g_enabled || g_suspended || GetAsyncKeyState(VK_CONTROL) < 0 ||
                !GetCursorPos(&pt) || IsDockPoint(pt) ||
                WindowAt(pt) != g_target || IsWpf(WindowFromPoint(pt)) ||
                IsWheelActionSurface(WindowFromPoint(pt), pt))
                CancelLocked();
            output = g_engine.Tick(std::clamp(dt, .00001, .05));
            active = g_engine.Active();
            generation = g_generation;
        }
        // Never hold g_lock in SendInput: our hook is called synchronously by
        // it.
        if (generation != g_generation || g_suspended || !g_enabled ||
            WaitForSingleObject(g_stop, 0) != WAIT_TIMEOUT)
            continue;
        INPUT inputs[2]{};
        UINT count = 0;
        for (int i = 0; i < 2; i++)
            if (output[i]) {
                auto& input = inputs[count++];
                input.type = INPUT_MOUSE;
                input.mi.dwFlags = i ? MOUSEEVENTF_HWHEEL : MOUSEEVENTF_WHEEL;
                input.mi.mouseData = static_cast<DWORD>(output[i]);
                input.mi.dwExtraInfo = kReplayMarker;
            }
        if (count && SendInput(count, inputs, sizeof(INPUT)) != count) {
            Cancel();
            g_enabled = false;
            PostThreadMessageW(g_hookThreadId, kPolicy, 0, 0);
            Wh_Log(
                L"Wheel replay failed; smoothing disabled so subsequent input "
                L"passes through. Toggle the shortcut or restart the mod to "
                L"retry.");
        }
    }
    if (timer)
        CloseHandle(timer);
    g_animatorAlive = false;
    return 0;
}
}  // namespace

__declspec(dllexport) void WhTool_ModUninit() {
    if (g_stop)
        SetEvent(g_stop);
    if (g_monitorThread)
        WaitForSingleObject(g_monitorThread, INFINITE);
    if (g_hookThread) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
    }
    if (g_animationThread)
        WaitForSingleObject(g_animationThread, INFINITE);
    for (HANDLE* h : {&g_hookThread, &g_monitorThread, &g_animationThread,
                      &g_stop, &g_wake, &g_ready}) {
        if (*h)
            CloseHandle(*h);
        *h = nullptr;
    }
}
__declspec(dllexport) BOOL WhTool_ModInit() {
    if (!Integrity(GetCurrentProcess(), g_integrity))
        return FALSE;
    g_settings = ReadSettings();
    g_engine = Glide::Engine(g_settings.params);
    g_suspended = PauseRequired(g_settings);
    RefreshDockWindows();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop || !g_wake || !g_ready) {
        WhTool_ModUninit();
        return FALSE;
    }
    g_animationThread =
        CreateThread(nullptr, 0, AnimationThread, nullptr, 0, nullptr);
    if (!g_animationThread) {
        WhTool_ModUninit();
        return FALSE;
    }
    g_hookThread =
        CreateThread(nullptr, 0, HookThread, nullptr, 0, &g_hookThreadId);
    if (!g_hookThread) {
        WhTool_ModUninit();
        return FALSE;
    }
    WaitForSingleObject(g_ready, INFINITE);
    if (!g_hookReady) {
        WhTool_ModUninit();
        return FALSE;
    }
    g_monitorThread =
        CreateThread(nullptr, 0, MonitorThread, nullptr, 0, nullptr);
    if (!g_monitorThread) {
        WhTool_ModUninit();
        return FALSE;
    }
    Wh_Log(L"Glide ready");
    return TRUE;
}
__declspec(dllexport) void WhTool_ModSettingsChanged() {
    auto settings = ReadSettings();
    bool paused = PauseRequired(settings);
    {
        std::lock_guard guard(g_lock);
        CancelLocked();
        g_settings = std::move(settings);
        ++g_settingsRevision;
        g_engine = Glide::Engine(g_settings.params);
        g_suspended = paused;
    }
    PostThreadMessageW(g_hookThreadId, kReload, 0, 0);
}
// Standalone tool host for stable Windhawk and repository CI. Keep this inline:
// windhawk_tool_mod.h is only available in newer compiler installations.
// Based on Windhawk's official stable-release tool-mod implementation:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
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

        if (!Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr)) {
            WhTool_ModUninit();
            ExitProcess(1);
        }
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
#endif  // GLIDE_ENGINE_TEST
