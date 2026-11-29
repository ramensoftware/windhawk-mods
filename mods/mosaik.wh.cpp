// ==WindhawkMod==
// @id              mosaik
// @name            Mosaik
// @description     Arrange all open windows across all monitors with one hotkey, sized by how much you use each app
// @version         2.1.0
// @author          laurensanp
// @github          https://github.com/laurensanp
// @homepage        https://github.com/laurensanp/mosaik
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lshell32 -lgdi32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mosaik

Arranges all your open app windows across all monitors with one hotkey, sized
by how much you use each app. Press **Ctrl+Alt+W** to arrange, **Ctrl+Alt+R**
to put every window back where it was. Windows only move when you press a
hotkey, plus two optional helpers: dock memory and the screen-share guard
(below).

![Five apps arranged by Mosaik on one
monitor](https://raw.githubusercontent.com/laurensanp/mosaik/95335922cbbccc911ff82c0f7f17bb88e7aae497/windhawk/screenshot.png)

* **Main monitor** gets only the apps you work in directly (weight 3 and up:
  editor, browser...). Chat, music and tools go to the other monitors.
* **Best fit, not a fixed grid:** each monitor gets the mix of side-by-side
  columns and stacked rows that gives important apps the most room while every
  window stays readable. Each press picks another good layout (columns or
  rows, mirrored or not), never the same one twice in a row.
* **Never unreadable:** windows don't get smaller than 500x300 (scaled with
  your display scaling). If too many apps are open, the least important ones
  are minimized.
* **Respects apps' own minimum sizes** (Discord, Steam, Spotify can't get very
  small) and works them into the layout.
* **Preview:** hold Ctrl+Alt+W to see the layout first: outlines with app
  names on every monitor (and which apps would be minimized). Let go to
  arrange exactly that, press Esc while holding to cancel. A quick press
  arranges at once.
* **Real undo:** Ctrl+Alt+R puts each window back exactly as it was before the
  first Ctrl+Alt+W: size, position, maximized or minimized. Trying several
  layouts in a row doesn't lose that.
* **Games are left alone** and **keep focus**: pressing either hotkey while in
  a game doesn't pull you out of it.
* Works with any number of monitors, resolutions and mixed display scaling.
* **Dock memory:** plug a monitor in or out (docking) and, a few seconds
  later, the windows are re-arranged: the last layout you used with exactly
  those monitors comes back, or a new one if there is none yet. Only after
  you used the tile hotkey since Windhawk started; can be turned off
  (Follow monitor changes).
* **Screen-share guard:** while Discord, Teams, Slack... share your screen,
  chats and mail (WhatsApp, Telegram, Signal, Outlook, Thunderbird) leave the
  main monitor for another one, or are minimized if you have only one. They
  come back when sharing ends. Both lists are in the settings; an empty
  Private apps list turns it off.

## How screen sharing is detected

Windows records in your user registry when an app captures the screen with
Windows.Graphics.Capture, the way Discord, Teams and browsers share a screen
or window. The guard counts an app from **Screen sharing apps** as sharing
from that record's start until its stop, checked every 2 seconds, without
admin rights. Limits:

* Apps that capture another way (older Zoom versions, OBS with display
  capture set to DXGI or BitBlt) leave no record and aren't noticed.
* Windows doesn't say which monitor is shared, so the **main monitor** is
  assumed. Share a window or the main monitor to be safe.
* Google Meet and other meetings in the browser count only if you add the
  browser (e.g. `chrome`) to Screen sharing apps; then any capture by the
  browser counts.

## How it differs from other tiling mods

[Tiling Helper](https://windhawk.net/mods/tiling-helper),
[MultiWM](https://windhawk.net/mods/multiwm) and
[Adaptive Windows](https://windhawk.net/mods/adaptive-windows) arrange the
windows by a layout scheme (master and stack, grids, per-desktop layouts).
Mosaik instead arranges all monitors at once by **how much you use each
app**:
the weight of an app decides how big its window gets, which monitor it goes
to, and which apps get minimized when not everything fits. It only acts when
you press the hotkey, so windows stay free to move in between.

## Settings

* **Weights:** process names (Task Manager > Details, without `.exe`) grouped
  by how much you use them. Higher = more space, and minimized later. Any
  number works, e.g. `4.5`. Apps not listed count as 1.
  * 3 and up: you work in it directly, main monitor.
  * below 3: other monitors (or the main monitor if you only have one).
  * 0: never touched (games, overlays).
* **Wide apps:** apps that need width (videos, websites) get wide slots instead
  of narrow columns when possible.
* **Main screen apps:** apps that get the whole main monitor to themselves when
  open (still tiled, not maximized); everything else moves to the other
  monitors.
* **Game folders:** anything started from these folders counts as a game and
  is never touched.
* **Hotkeys:** Ctrl, Alt, Shift and Win with a letter, a digit or F1-F24. A
  letter or digit needs at least one of Ctrl, Alt, Shift or Win.
* **Learn weights** (off by default): the mod notes how long you actively use
  each app: only while you type or move the mouse (input in the last minute),
  not while the screen is locked, not in fullscreen games or videos, not for
  weight-0 apps. The data stays in the mod's own storage for 14 days, kept
  apart per Windows account, is never sent anywhere and is deleted when you
  turn the setting off. After about 5 active hours, a press of the tile hotkey
  asks whether to use weights that match (e.g. `discord: 2.5 -> 4`). Nothing
  changes unless you click **Yes**; **No** asks again in a few days. Accepted
  weights win over the App weights list; turn the setting off to use only the
  list.
* **Pairs:** apps that belong together, e.g. `Code + chrome`: they go to the
  same monitor (the one of the more important app) and get slots that share an
  edge whenever that's possible without minimizing another app. With Learn
  weights on, apps you often switch between are suggested as pairs in the
  same question.

Windows of apps running as administrator (e.g. Task Manager) can't be moved by
a normal app, so they are left out and the other windows are arranged without
them. Windows of apps that don't respond are left out too.

Also available as a standalone PowerShell version:
[laurensanp/mosaik](https://github.com/laurensanp/mosaik).

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- tileHotkey: Ctrl+Alt+W
  $name: Tile hotkey
  $description: >-
    Arranges all windows. Ctrl, Alt, Shift and Win with a letter, a digit or
    F1-F24, e.g. Ctrl+Alt+W. A letter or digit needs at least one of Ctrl,
    Alt, Shift or Win.
- restoreHotkey: Ctrl+Alt+R
  $name: Restore hotkey
  $description: >-
    Puts every window back as it was before tiling (size, position, maximized
    or minimized). Leave empty to turn it off.
- gap: 12
  $name: Gap
  $description: >-
    Space between windows and to the screen edge, in pixels at 100% display
    scaling.
- minWidth: 500
  $name: Minimum width
  $description: >-
    Narrowest allowed window, in pixels at 100% display scaling. If apps don't
    fit, the least important ones are minimized.
- minHeight: 300
  $name: Minimum height
  $description: Lowest allowed window, in pixels at 100% display scaling.
- weights:
  - - weight: "5"
      $name: Weight
      $description: >-
        Any number, e.g. 4.5. Higher = more space. 3 and up: main monitor. 0:
        never touched.
    - apps: [Code, Cursor, devenv, idea64, pycharm64, sublime_text, notepad++,
        brave, chrome, msedge, firefox, opera, vivaldi]
      $name: Apps
      $description: Process names as in Task Manager > Details, without .exe.
  - - weight: "4"
    - apps: [claude, ChatGPT, Obsidian, Notion, Figma, WINWORD, EXCEL,
        POWERPNT, ONENOTE]
  - - weight: "3"
    - apps: [MSACCESS, Acrobat, AcroRd32]
  - - weight: "2.5"
    - apps: [Discord, slack, ms-teams, Teams, Zoom]
  - - weight: "2"
    - apps: [Spotify, WhatsApp, WhatsApp.Root, Telegram, Signal, OUTLOOK, olk,
        thunderbird, WindowsTerminal, powershell, pwsh, cmd, Notepad, obs64,
        vlc]
  - - weight: "1.5"
    - apps: [explorer, ApplicationFrameHost, SystemSettings, Taskmgr]
  - - weight: "1"
    - apps: [steamwebhelper, Steam, EpicGamesLauncher, RiotClientServices,
        Battle.net, EADesktop, upc, GalaxyClient, NVIDIA App, RadeonSoftware]
  - - weight: "0"
    - apps: [javaw, RobloxPlayerBeta, Minecraft.Windows, NVIDIA Overlay,
        GameBar, LiveCaptions, osk, magnify]
  $name: App weights
  $description: >-
    How much you use each app. Apps not listed count as 1. An app listed twice
    keeps its first weight.
- wideApps: [brave, chrome, msedge, firefox, opera, vivaldi, vlc]
  $name: Wide apps
  $description: >-
    Apps that need width (videos, websites): they get wide slots (about 1280
    px) instead of narrow columns when possible.
- mainScreenApps: [""]
  $name: Main screen apps
  $description: >-
    Apps that get the whole main monitor to themselves when open (still tiled,
    not maximized); everything else moves to the other monitors.
- gameFolders: ['\steamapps\', '\Epic Games\', '\Riot Games\', '\XboxGames\',
    '\WindowsApps\Microsoft.MinecraftUWP', '\Rockstar Games\', '\EA Games\',
    '\Ubisoft Game Launcher\games\', '\GOG Galaxy\Games\', '\FiveM']
  $name: Game folders
  $description: >-
    Anything started from a path containing one of these counts as a game and
    is never touched.
- learnWeights: false
  $name: Learn weights
  $description: >-
    Off by default. Notes how long you actively use each app (only while you
    type or move the mouse, not while the screen is locked, not in fullscreen
    games or videos, not for weight-0 apps; kept by the mod for 14 days, per
    Windows account, never sent anywhere; deleted when you turn this off).
    After about 5 active hours a tile hotkey press asks whether to use weights
    that match; nothing changes unless you click Yes. Weights you accepted win
    over the App weights list; turn this off to use only the list.
- pairs: [""]
  $name: Pairs
  $description: >-
    Apps that belong together, kept side by side on one monitor: two process
    names per entry, e.g. "Code + chrome". An app keeps its first pair. With
    Learn weights on, apps you often switch between are suggested too.
- followMonitors: true
  $name: Follow monitor changes
  $description: >-
    When monitors are plugged in or out (docking), re-arranges the windows once
    things settle: the last layout used with that set of monitors comes back if
    there is one, else a new one. Only after you used the tile hotkey since
    Windhawk started.
- streamApps: [Discord, ms-teams, msteams, Teams, Zoom, slack, obs64]
  $name: Screen sharing apps
  $description: >-
    Call and streaming apps. While one of them shares the screen (as Windows
    records it, see the readme), private apps leave the main monitor.
- privateApps: [WhatsApp, WhatsApp.Root, Telegram, Signal, OUTLOOK, olk,
    thunderbird]
  $name: Private apps
  $description: >-
    Chats and mail that shouldn't be seen while sharing: moved to another
    monitor (minimized if there is only one) and put back when sharing ends.
    Leave empty to turn the screen-share guard off.
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <dwmapi.h>
#include <sddl.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <bit>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <tuple>
#include <vector>

////////////////////////////////////////////////////////////////////////////////
// Settings

struct Settings {
    std::wstring tileHotkey;
    std::wstring restoreHotkey;
    int gap = 12;
    int minWidth = 500;
    int minHeight = 300;
    // Lowercase process name -> weight.
    std::map<std::wstring, double> weights;
    // All lowercase.
    std::vector<std::wstring> wideApps;
    std::vector<std::wstring> mainScreenApps;
    std::vector<std::wstring> gameFolders;
    bool learnWeights = false;
    bool followMonitors = true;
    std::vector<std::wstring> streamApps;
    std::vector<std::wstring> privateApps;
    // Both directions: "code" -> "chrome" and "chrome" -> "code".
    std::map<std::wstring, std::wstring> partners;
};

// Adds the pair unless one of them already has a partner.
void AddPair(Settings* s, const std::wstring& a, const std::wstring& b) {
    if (a.empty() || b.empty() || a == b || s->partners.contains(a) ||
        s->partners.contains(b)) {
        return;
    }
    s->partners[a] = b;
    s->partners[b] = a;
}

std::wstring ToLower(std::wstring s) {
    for (auto& c : s) {
        c = (wchar_t)towlower(c);
    }
    return s;
}

std::wstring Trim(const std::wstring& s) {
    size_t start = s.find_first_not_of(L" \t");
    if (start == std::wstring::npos) {
        return L"";
    }
    size_t end = s.find_last_not_of(L" \t");
    return s.substr(start, end - start + 1);
}

// Data the mod keeps (Wh_SetStringValue) is stored as records of
// tab-separated fields. Between records kRecordEnd instead of '\n': portable
// Windhawk stores values in an INI file, which can't hold line breaks. '\n'
// is still read (values stored by 2.0).
constexpr wchar_t kRecordEnd = L'\x1E';

std::vector<std::vector<std::wstring>> ParseLines(const std::wstring& text) {
    std::vector<std::vector<std::wstring>> lines;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find_first_of(L"\x1E\n", start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::vector<std::wstring> fields;
        size_t f = start;
        while (true) {
            size_t tab = text.find(L'\t', f);
            if (tab == std::wstring::npos || tab > end) {
                fields.push_back(text.substr(f, end - f));
                break;
            }
            fields.push_back(text.substr(f, tab - f));
            f = tab + 1;
        }
        lines.push_back(std::move(fields));
        start = end + 1;
    }
    return lines;
}

std::wstring ReadValue(const std::wstring& name) {
    std::vector<WCHAR> buffer(1 << 18);
    size_t n = Wh_GetStringValue(name.c_str(), buffer.data(), buffer.size());
    return std::wstring(buffer.data(), std::min(n, buffer.size() - 1));
}

// Mod storage is machine-wide in a regular install, but each signed-in account
// runs its own tool process: per-user values get the user's SID in their name.
// learnedMinSizes describes apps, not people, and stays shared.
std::wstring UserValueName(const std::wstring& name) {
    static const std::wstring prefix = [] {
        std::wstring result;
        HANDLE token;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            BYTE buf[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
            DWORD len;
            LPWSTR sid;
            if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &len) &&
                ConvertSidToStringSid(((TOKEN_USER*)buf)->User.Sid, &sid)) {
                result = std::wstring(sid) + L"_";
                LocalFree(sid);
            }
            CloseHandle(token);
        }
        return result;
    }();
    return prefix + name;
}

std::wstring NumberText(double value) {
    WCHAR text[32];
    swprintf_s(text, L"%g", value);
    return text;
}

// "name<TAB>number" lines -> map.
std::map<std::wstring, double> ParseNumbers(const std::wstring& text) {
    std::map<std::wstring, double> map;
    for (const auto& line : ParseLines(text)) {
        if (line.size() == 2 && !line[0].empty()) {
            map[line[0]] = wcstod(line[1].c_str(), nullptr);
        }
    }
    return map;
}

std::wstring NumbersText(const std::map<std::wstring, double>& map) {
    std::wstring text;
    for (const auto& [name, value] : map) {
        text += name + L"\t" + NumberText(value) + kRecordEnd;
    }
    return text;
}

// Minimum sizes apps refused to shrink below: lowercase process name -> {w, h}
// at 100% scaling, stored as "name<TAB>w<TAB>h" lines (value learnedMinSizes).
using MinSizes = std::map<std::wstring, std::array<double, 2>>;

MinSizes ParseMinSizes(const std::wstring& text) {
    MinSizes map;
    for (const auto& line : ParseLines(text)) {
        if (line.size() == 3 && !line[0].empty()) {
            map[line[0]] = {wcstod(line[1].c_str(), nullptr),
                            wcstod(line[2].c_str(), nullptr)};
        }
    }
    return map;
}

std::wstring MinSizesText(const MinSizes& map) {
    std::wstring text;
    for (const auto& [name, v] : map) {
        text += name + L"\t" + NumberText(v[0]) + L"\t" + NumberText(v[1]) +
                kRecordEnd;
    }
    return text;
}

// Only grows. minW/minH are pixels on a monitor scaled by `scale`; true if
// `sizes` changed. Compared in whole pixels, so reloading doesn't creep up.
bool GrowMinSize(MinSizes& sizes, const std::wstring& name, int minW, int minH,
                 double scale) {
    std::array<double, 2> v = sizes.contains(name) ? sizes[name]
                                                    : std::array<double, 2>{};
    bool changed = false;
    if (minW > (int)std::ceil(v[0] * scale)) {
        v[0] = minW / scale;
        changed = true;
    }
    if (minH > (int)std::ceil(v[1] * scale)) {
        v[1] = minH / scale;
        changed = true;
    }
    if (changed) {
        sizes[name] = v;
    }
    return changed;
}

// `name` is the full setting name, e.g. weights[2].apps[0] (it has no %, so
// it's safe as the format string).
std::wstring ReadStringSetting(const std::wstring& name) {
    return Trim(WindhawkUtils::StringSetting::make(name.c_str()).get());
}

// Reads an array of strings until the first empty entry, lowercased.
std::vector<std::wstring> ReadListSetting(const std::wstring& name) {
    std::vector<std::wstring> list;
    for (int i = 0;; i++) {
        std::wstring value =
            ReadStringSetting(name + L"[" + std::to_wstring(i) + L"]");
        if (value.empty()) {
            break;
        }
        list.push_back(ToLower(value));
    }
    return list;
}

std::shared_ptr<Settings> LoadSettings() {
    auto s = std::make_shared<Settings>();
    s->tileHotkey = ReadStringSetting(L"tileHotkey");
    s->restoreHotkey = ReadStringSetting(L"restoreHotkey");
    s->gap = std::clamp(Wh_GetIntSetting(L"gap"), 0, 200);
    s->minWidth = std::clamp(Wh_GetIntSetting(L"minWidth"), 100, 4000);
    s->minHeight = std::clamp(Wh_GetIntSetting(L"minHeight"), 100, 4000);

    for (int g = 0;; g++) {
        std::wstring prefix = L"weights[" + std::to_wstring(g) + L"]";
        std::wstring weightText = ReadStringSetting(prefix + L".weight");
        if (weightText.empty()) {
            break;
        }
        std::replace(weightText.begin(), weightText.end(), L',', L'.');
        wchar_t* end = nullptr;
        double weight = wcstod(weightText.c_str(), &end);
        if (end == weightText.c_str() || !std::isfinite(weight) || weight < 0) {
            Wh_Log(L"Skipping weight group with weight \"%s\"",
                   weightText.c_str());
            continue;
        }
        for (const auto& app : ReadListSetting(prefix + L".apps")) {
            if (!s->weights.emplace(app, weight).second) {
                Wh_Log(L"%s is in two weight groups, keeping the first",
                       app.c_str());
            }
        }
    }

    s->wideApps = ReadListSetting(L"wideApps");
    s->mainScreenApps = ReadListSetting(L"mainScreenApps");
    s->gameFolders = ReadListSetting(L"gameFolders");
    s->learnWeights = Wh_GetIntSetting(L"learnWeights") != 0;
    s->followMonitors = Wh_GetIntSetting(L"followMonitors") != 0;
    s->streamApps = ReadListSetting(L"streamApps");
    s->privateApps = ReadListSetting(L"privateApps");
    if (s->learnWeights) {
        // Suggestions the user accepted.
        for (const auto& [app, weight] :
             ParseNumbers(ReadValue(UserValueName(L"learnedWeights")))) {
            s->weights[app] = weight;
        }
    }
    for (const auto& entry : ReadListSetting(L"pairs")) {
        size_t cut = entry.find_first_of(L"+,");
        if (cut == std::wstring::npos) {
            Wh_Log(L"Pair \"%s\" needs two apps, e.g. Code + chrome",
                   entry.c_str());
            continue;
        }
        AddPair(s.get(), Trim(entry.substr(0, cut)),
                Trim(entry.substr(cut + 1)));
    }
    if (s->learnWeights) {
        auto pairs = ParseLines(ReadValue(UserValueName(L"learnedPairs")));
        for (const auto& line : pairs) {
            if (line.size() == 2) {
                AddPair(s.get(), line[0], line[1]);
            }
        }
    }
    return s;
}

bool Contains(const std::vector<std::wstring>& list,
              const std::wstring& value) {
    return std::find(list.begin(), list.end(), value) != list.end();
}

// The stream app sharing the screen now, "" = none (screen-share guard).
std::wstring g_sharingApp;

// While sharing, private apps stay where the guard put them: tiling, dock
// memory and undo leave them out (all on the hotkey thread, no lock needed).
bool HeldByGuard(const Settings& settings, const std::wstring& name) {
    return !g_sharingApp.empty() && Contains(settings.privateApps, name);
}

// "Ctrl+Alt+W" -> modifiers and virtual key. Supports Ctrl, Alt, Shift, Win
// with a letter, digit or F1-F24. A letter or digit needs at least one of Ctrl,
// Alt, Shift or Win: alone it would take that key away from every app.
bool ParseHotkey(const std::wstring& text, UINT* mods, UINT* vk) {
    *mods = MOD_NOREPEAT;
    *vk = 0;
    std::wstring upper = text;
    for (auto& c : upper) {
        c = (wchar_t)towupper(c);
    }
    size_t start = 0;
    while (start <= upper.size()) {
        size_t plus = upper.find(L'+', start);
        if (plus == std::wstring::npos) {
            plus = upper.size();
        }
        std::wstring part = Trim(upper.substr(start, plus - start));
        start = plus + 1;
        if (part == L"CTRL" || part == L"CONTROL") {
            *mods |= MOD_CONTROL;
        } else if (part == L"ALT") {
            *mods |= MOD_ALT;
        } else if (part == L"SHIFT") {
            *mods |= MOD_SHIFT;
        } else if (part == L"WIN") {
            *mods |= MOD_WIN;
        } else if (part.size() == 1 && iswalnum(part[0]) && part[0] < 128) {
            *vk = part[0];
        } else if (part.size() > 1 && part[0] == L'F') {
            int n = _wtoi(part.c_str() + 1);
            if (n < 1 || n > 24 || part != L"F" + std::to_wstring(n)) {
                return false;
            }
            *vk = VK_F1 + n - 1;
        } else {
            return false;
        }
    }
    bool fKey = *vk >= VK_F1 && *vk <= VK_F24;
    bool modifier =
        (*mods & (MOD_CONTROL | MOD_ALT | MOD_SHIFT | MOD_WIN)) != 0;
    return *vk != 0 && (fKey || modifier);
}

////////////////////////////////////////////////////////////////////////////////
// Layout math (no Windows calls)

// x, y, width, height.
using Slot = std::array<int, 4>;

struct Layout {
    std::vector<Slot> slots;
    // How many of the first apps are shown.
    int count = 0;
    // The layout as text, to avoid showing the same one twice in a row.
    std::wstring sig;
};

// Splits `length` into parts by weight; a part whose app needs more (`need`)
// keeps that minimum and the others share what's left (if even that can't
// work, plain weights). Returns the cut positions 0..length (count+1 values).
std::vector<int> SplitLength(int length,
                             const std::vector<double>& weight,
                             const std::vector<int>& need) {
    size_t n = weight.size();
    double total = 0;
    for (double v : weight) {
        total += v;
    }
    int fixedLength = 0;
    double freeTotal = 0;
    std::vector<bool> isFixed(n);
    for (size_t i = 0; i < n; i++) {
        if (need[i] > length * weight[i] / total) {
            isFixed[i] = true;
            fixedLength += need[i];
        } else {
            freeTotal += weight[i];
        }
    }
    if (fixedLength >= length || freeTotal <= 0) {
        isFixed.assign(n, false);
        fixedLength = 0;
        freeTotal = total;
    }
    std::vector<int> cuts(n + 1);
    double acc = 0;
    for (size_t i = 0; i < n; i++) {
        acc += isFixed[i] ? need[i]
                          : (length - fixedLength) * weight[i] / freeTotal;
        cuts[i + 1] = i == n - 1 ? length : (int)std::floor(acc + 0.0001);
    }
    return cuts;
}

// Slots for given columns. `cols`: index lists in screen order (left to
// right), each one column stacked top to bottom. Column width by weight (its
// biggest app + a quarter of the rest), row height by weight, both respecting
// each app's own minimum size (needW/needH).
std::vector<Slot> GetColumnSlots(const std::vector<std::vector<int>>& cols,
                                 const std::vector<double>& w,
                                 const std::vector<int>& needW,
                                 const std::vector<int>& needH,
                                 int x,
                                 int y,
                                 int width,
                                 int height) {
    size_t nc = cols.size();
    std::vector<double> colWeight(nc);
    std::vector<int> colNeed(nc);
    for (size_t c = 0; c < nc; c++) {
        double max = 0;
        double sum = 0;
        for (int i : cols[c]) {
            sum += w[i];
            max = std::max(max, w[i]);
            colNeed[c] = std::max(colNeed[c], needW[i]);
        }
        colWeight[c] = max + 0.25 * (sum - max);
    }
    std::vector<int> xc = SplitLength(width, colWeight, colNeed);
    std::vector<Slot> slots(w.size());
    for (size_t c = 0; c < nc; c++) {
        const auto& rows = cols[c];
        std::vector<double> rowWeight;
        std::vector<int> rowNeed;
        for (int i : rows) {
            rowWeight.push_back(w[i]);
            rowNeed.push_back(needH[i]);
        }
        std::vector<int> yc = SplitLength(height, rowWeight, rowNeed);
        for (size_t r = 0; r < rows.size(); r++) {
            slots[rows[r]] = {x + xc[c], y + yc[r], xc[c + 1] - xc[c],
                              yc[r + 1] - yc[r]};
        }
    }
    return slots;
}

std::wstring LayoutSig(const std::vector<Slot>& slots, int k) {
    std::wstring sig;
    for (int i = 0; i < k; i++) {
        if (i) {
            sig += L";";
        }
        sig += std::to_wstring(slots[i][0]) + L"," +
               std::to_wstring(slots[i][1]) + L"," +
               std::to_wstring(slots[i][2]) + L"," +
               std::to_wstring(slots[i][3]);
    }
    return sig;
}

struct LayoutRequest {
    // Weights sorted most important first.
    std::vector<double> w;
    // Each app's own minimum size (+gap, 0 = unknown).
    std::vector<int> needW;
    std::vector<int> needH;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    int gap = 0;
    int minW = 0;
    int minH = 0;
    // Comfortable width per app (~800, or 1280 for wide apps), 0 = 800.
    std::vector<int> comfortW;
    int comfortH = 600;
    // > 0: a random pick (same seed = same pick) among the layouts nearly as
    // good as the best, also rows instead of columns and mirrored ones, but
    // not `avoid` (the sig of the layout shown last). 0 = always the best
    // one, in columns, not mirrored: what the layout tests check against.
    unsigned seed = 0;
    std::wstring avoid;
    // Apps (indices) that should share an edge when both are shown.
    std::vector<std::pair<int, int>> pairs;
};

// The two slots share (part of) an edge.
bool Touch(const Slot& a, const Slot& b) {
    bool sideBySide = (a[0] + a[2] == b[0] || b[0] + b[2] == a[0]) &&
                      a[1] < b[1] + b[3] && b[1] < a[1] + a[3];
    bool stacked = (a[1] + a[3] == b[1] || b[1] + b[3] == a[1]) &&
                   a[0] < b[0] + b[2] && b[0] < a[0] + a[2];
    return sideBySide || stacked;
}

// Best arrangement for one monitor: columns side by side, apps stacked inside
// them, whatever fits best. Tries every split of the first k apps into columns
// (most important in the first column) and keeps as many apps as can be shown
// readably (slot >= minW x minH). Among those it picks the highest score:
// important apps get more area, and slots below a comfortable size count less.
Layout GetBestLayout(LayoutRequest req) {
    int n = (int)req.w.size();
    req.needW.resize(n);
    req.needH.resize(n);
    req.comfortW.resize(n);
    int maxCols = std::max(1, req.width / (req.minW + req.gap));
    int maxRows = std::max(1, req.height / (req.minH + req.gap));

    // (rows instead of columns, mirrored)
    std::vector<std::pair<bool, bool>> styles = {{false, false}};
    if (req.seed) {
        styles = {{false, false}, {false, true}, {true, false}, {true, true}};
    }

    struct Candidate {
        std::vector<Slot> slots;
        double score;
        std::wstring sig;
    };

    // More than 20 apps on one monitor can't be readable anyway, and the
    // number of splits doubles with each app.
    for (int k = std::min({n, maxCols * maxRows, 20}); k >= 1; k--) {
        std::vector<Candidate> found;
        for (auto [rows, mirrored] : styles) {
            int nCols = rows ? maxRows : maxCols;
            int nRows = rows ? maxCols : maxRows;
            for (unsigned mask = 0; mask < (1u << (k - 1)); mask++) {
                if (std::popcount(mask) + 1 > nCols) {
                    continue;
                }
                std::vector<std::vector<int>> cols;
                std::vector<int> cur = {0};
                for (int i = 1; i < k; i++) {
                    if (mask & (1u << (i - 1))) {
                        cols.push_back(cur);
                        cur.clear();
                    }
                    cur.push_back(i);
                }
                cols.push_back(cur);
                bool tooTall = false;
                for (const auto& c : cols) {
                    if ((int)c.size() > nRows) {
                        tooTall = true;
                    }
                }
                if (tooTall) {
                    continue;
                }
                if (mirrored) {
                    std::reverse(cols.begin(), cols.end());
                }

                std::vector<Slot> slots;
                if (rows) {
                    // Same as columns with x and y swapped.
                    slots = GetColumnSlots(cols, req.w, req.needH, req.needW,
                                           req.y, req.x, req.height, req.width);
                    for (int i = 0; i < k; i++) {
                        Slot s = slots[i];
                        slots[i] = {s[1], s[0], s[3], s[2]};
                    }
                } else {
                    slots = GetColumnSlots(cols, req.w, req.needW, req.needH,
                                           req.x, req.y, req.width, req.height);
                }

                double score = 0;
                bool ok = true;
                for (int i = 0; i < k; i++) {
                    const Slot& s = slots[i];
                    int sw = s[2] - req.gap;
                    int sh = s[3] - req.gap;
                    // No flat strip across the whole screen.
                    if (s[2] >= req.width && s[3] * 2 < req.height) {
                        ok = false;
                        break;
                    }
                    if (sw < req.minW || sh < req.minH ||
                        req.needW[i] > s[2] + 1 || req.needH[i] > s[3] + 1) {
                        ok = false;
                        break;
                    }
                    // Below the comfortable size counts double, so very flat
                    // or very narrow windows lose against a balanced mix.
                    double comfortW = req.comfortW[i] ? req.comfortW[i] : 800;
                    score +=
                        req.w[i] * (std::log((double)sw * sh) +
                                    2 * std::log(std::min(1.0, sw / comfortW)) +
                                    2 * std::log(std::min(
                                            1.0, (double)sh / req.comfortH)));
                }
                if (!ok) {
                    continue;
                }
                std::wstring sig = LayoutSig(slots, k);
                found.push_back({std::move(slots), score, std::move(sig)});
            }
        }
        // Keeps only the candidates that pass, unless none does.
        auto prefer = [&](auto passes) {
            std::vector<Candidate> kept;
            for (const auto& f : found) {
                if (passes(f)) {
                    kept.push_back(f);
                }
            }
            if (!kept.empty()) {
                found = std::move(kept);
            }
        };
        // Pairs share an edge (never at the cost of an app shown).
        prefer([&](const Candidate& f) {
            for (auto [a, b] : req.pairs) {
                if (a < k && b < k && !Touch(f.slots[a], f.slots[b])) {
                    return false;
                }
            }
            return true;
        });
        if (found.empty()) {
            continue;
        }
        if (!req.seed) {
            auto it = std::max_element(
                found.begin(), found.end(),
                [](const auto& a, const auto& b) { return a.score < b.score; });
            return {it->slots, k, L""};
        }
        if (k == 2) {
            // Two apps: only side by side (they just swap sides), unless that
            // doesn't fit.
            prefer([](const Candidate& f) {
                return f.slots[0][1] == f.slots[1][1];
            });
        }
        double bestScore = -std::numeric_limits<double>::infinity();
        for (const auto& f : found) {
            bestScore = std::max(bestScore, f.score);
        }

        double total = 0;
        for (int i = 0; i < k; i++) {
            total += req.w[i];
        }
        // 0.5: about 40% less area or comfort at most.
        std::map<std::wstring, const Candidate*> good;
        for (const auto& f : found) {
            if (f.score >= bestScore - 0.5 * total && f.sig != req.avoid) {
                good[f.sig] = &f;
            }
        }
        if (good.empty()) {
            for (const auto& f : found) {
                good[f.sig] = &f;
            }
        }
        std::mt19937 rng(req.seed);
        std::uniform_int_distribution<size_t> pickDist(0, good.size() - 1);
        auto pick = std::next(good.begin(), pickDist(rng));
        return {pick->second->slots, k, pick->second->sig};
    }

    Layout one;
    one.slots.resize(std::max(n, 1));
    one.slots[0] = {req.x, req.y, req.width, req.height};
    one.count = 1;
    return one;
}

struct Item {
    HWND hwnd = nullptr;
    double w = 1;
    bool solo = false;
    int minW = 0;
    int minH = 0;
    int comfortW = 800;
    // Lowercase process name.
    std::wstring name;
    // The window of its pair partner (see Pairs), if open.
    HWND partner = nullptr;
};

// Links the first window of each app with the first window of its partner.
void LinkPairs(std::vector<Item>& items,
               const std::map<std::wstring, std::wstring>& partners) {
    for (auto& a : items) {
        auto p = partners.find(a.name);
        if (a.partner || p == partners.end()) {
            continue;
        }
        for (auto& b : items) {
            if (&b != &a && !b.partner && b.name == p->second) {
                a.partner = b.hwnd;
                b.partner = a.hwnd;
                break;
            }
        }
    }
}

// Which monitor each app goes to. `items`: sorted most-used first;
// `screenCount`: monitors (0 = main). The main monitor gets the main screen
// apps alone if one is open, else only weight 3+ apps (or the most-used one if
// none); the rest spread over the other monitors by weight. A pair goes where
// its more important app goes (not next to a main screen app), and in each
// group partners come one after the other, so the layout can keep them side
// by side.
std::vector<std::vector<Item>> GetMonitorGroups(const std::vector<Item>& items,
                                                int screenCount) {
    std::vector<std::vector<Item>> groups(screenCount);
    std::vector<bool> direct(items.size());
    bool any = false;
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].solo) {
            direct[i] = any = true;
        }
    }
    if (!any) {
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i].w >= 3) {
                direct[i] = any = true;
            }
        }
    }
    if (!any && !items.empty()) {
        direct[0] = true;
    }
    if (screenCount == 1) {
        direct.assign(items.size(), true);
    }
    std::vector<double> load(screenCount);
    // Window -> (monitor, main screen app).
    std::map<HWND, std::pair<int, bool>> placed;
    for (size_t i = 0; i < items.size(); i++) {
        const Item& it = items[i];
        auto partner = it.partner ? placed.find(it.partner) : placed.end();
        int m = 0;
        if (partner != placed.end() && !it.solo && !partner->second.second) {
            m = partner->second.first;
        } else if (!direct[i]) {
            m = 1;
            for (int j = 2; j < screenCount; j++) {
                if (load[j] < load[m]) {
                    m = j;
                }
            }
        }
        groups[m].push_back(it);
        placed[it.hwnd] = {m, it.solo};
        if (m) {
            load[m] += it.w;
        }
    }
    for (auto& g : groups) {
        for (size_t i = 0; i + 1 < g.size(); i++) {
            HWND partner = g[i].partner;
            auto it = std::find_if(g.begin() + i + 1, g.end(),
                                   [&](const Item& x) {
                                       return partner && x.hwnd == partner;
                                   });
            if (it != g.end()) {
                std::rotate(g.begin() + i + 1, it, it + 1);
            }
        }
    }
    return groups;
}

// The apps of one monitor's group into the request (sizes scaled for the
// monitor); partners are next to each other in the group.
void SetApps(LayoutRequest& req, const std::vector<Item>& g, double scale) {
    req.w.clear();
    req.needW.clear();
    req.needH.clear();
    req.comfortW.clear();
    req.pairs.clear();
    for (int i = 0; i < (int)g.size(); i++) {
        req.w.push_back(g[i].w);
        req.needW.push_back(g[i].minW);
        req.needH.push_back(g[i].minH);
        req.comfortW.push_back((int)std::lround(g[i].comfortW * scale));
        if (i && g[i].partner && g[i].partner == g[i - 1].hwnd) {
            req.pairs.push_back({i - 1, i});
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Usage (no Windows calls)

struct Usage {
    // Seconds of active use per app (lowercase process name).
    std::map<std::wstring, double> time;
    // "a|b" (sorted) -> how often you switched between the two.
    std::map<std::wstring, double> switches;
};

// One day as stored: "day<TAB>n", then "time<TAB>app<TAB>seconds" and
// "switch<TAB>a|b<TAB>count" lines.
std::wstring UsageText(int day, const Usage& usage) {
    std::wstring text = L"day\t" + std::to_wstring(day) + kRecordEnd;
    for (const auto& [app, sec] : usage.time) {
        text += L"time\t" + app + L"\t" + NumberText(sec) + kRecordEnd;
    }
    for (const auto& [pair, count] : usage.switches) {
        text += L"switch\t" + pair + L"\t" + NumberText(count) + kRecordEnd;
    }
    return text;
}

// Windhawk's own processes: this mod runs in one, so its preview and question
// windows would count as an app you use.
bool IsOwnApp(const std::wstring& app) {
    return app == L"windhawk" || app == L"windhawk-mod";
}

// Adds a stored day to `usage` (without Windhawk's own processes, also when
// stored by an older version); returns its day, -1 if there is none.
int AddUsage(const std::wstring& text, Usage* usage) {
    auto lines = ParseLines(text);
    if (lines.empty() || lines[0].size() != 2 || lines[0][0] != L"day") {
        return -1;
    }
    for (const auto& line : lines) {
        if (line.size() != 3) {
            continue;
        }
        double value = wcstod(line[2].c_str(), nullptr);
        size_t bar = line[1].find(L'|');
        if (IsOwnApp(line[1].substr(0, bar)) ||
            (bar != std::wstring::npos && IsOwnApp(line[1].substr(bar + 1)))) {
            continue;
        }
        if (line[0] == L"time") {
            usage->time[line[1]] += value;
        } else if (line[0] == L"switch") {
            usage->switches[line[1]] += value;
        }
    }
    return _wtoi(lines[0][1].c_str());
}

struct WeightSuggestion {
    std::wstring app;
    double old;
    double suggested;
};

// Weights from active time: the most-used app gets 5, the others
// 1 + 4 * sqrt(their time / its time), in steps of 0.5. Nothing before
// `minSeconds` of active time in all; weight-0 apps stay; only changes of 1
// or more are suggested. Most-used first.
std::vector<WeightSuggestion> SuggestWeights(
    const Usage& usage,
    const std::map<std::wstring, double>& weights,
    double minSeconds = 5 * 3600) {
    double total = 0;
    double top = 0;
    for (const auto& [app, sec] : usage.time) {
        total += sec;
        top = std::max(top, sec);
    }
    std::vector<WeightSuggestion> list;
    if (total < minSeconds || top <= 0) {
        return list;
    }
    std::vector<std::pair<std::wstring, double>> byTime(usage.time.begin(),
                                                        usage.time.end());
    std::stable_sort(byTime.begin(), byTime.end(),
                     [](const auto& a, const auto& b) {
                         return a.second > b.second;
                     });
    for (const auto& [app, sec] : byTime) {
        auto it = weights.find(app);
        double old = it == weights.end() ? 1 : it->second;
        if (old <= 0) {
            continue;
        }
        double suggested =
            std::round((1 + 4 * std::sqrt(sec / top)) * 2) / 2;
        if (std::abs(suggested - old) >= 1) {
            list.push_back({app, old, suggested});
        }
    }
    return list;
}

double TotalTime(const Usage& usage) {
    double total = 0;
    for (const auto& [app, sec] : usage.time) {
        total += sec;
    }
    return total;
}

// Apps you often switch between (50 times or more, after 5 active hours) as
// pairs: most switches first, at most 3, each app in one pair, none that
// already has a partner or weight 0.
std::vector<std::pair<std::wstring, std::wstring>> SuggestPairs(
    const Usage& usage,
    const Settings& settings,
    double minSeconds = 5 * 3600) {
    std::vector<std::pair<std::wstring, std::wstring>> list;
    if (TotalTime(usage) < minSeconds) {
        return list;
    }
    std::vector<std::pair<std::wstring, double>> bySwitches(
        usage.switches.begin(), usage.switches.end());
    std::stable_sort(bySwitches.begin(), bySwitches.end(),
                     [](const auto& a, const auto& b) {
                         return a.second > b.second;
                     });
    std::vector<std::wstring> taken;
    auto free = [&](const std::wstring& app) {
        auto w = settings.weights.find(app);
        return !Contains(taken, app) && !settings.partners.contains(app) &&
               (w == settings.weights.end() || w->second > 0);
    };
    for (const auto& [pair, count] : bySwitches) {
        size_t bar = pair.find(L'|');
        if (count < 50 || list.size() >= 3) {
            break;
        }
        if (bar == std::wstring::npos) {
            continue;
        }
        std::wstring a = pair.substr(0, bar);
        std::wstring b = pair.substr(bar + 1);
        if (free(a) && free(b)) {
            list.push_back({a, b});
            taken.push_back(a);
            taken.push_back(b);
        }
    }
    return list;
}

////////////////////////////////////////////////////////////////////////////////
// Monitor sets (no Windows calls)

// The monitors' bounds, sorted: "0,0,1920,1080;1920,0,4480,1440".
std::wstring MonitorSetKey(std::vector<RECT> bounds) {
    std::sort(bounds.begin(), bounds.end(), [](const RECT& a, const RECT& b) {
        return std::tie(a.left, a.top, a.right, a.bottom) <
               std::tie(b.left, b.top, b.right, b.bottom);
    });
    std::wstring key;
    for (const RECT& r : bounds) {
        key += (key.empty() ? L"" : L";") + std::to_wstring(r.left) + L"," +
               std::to_wstring(r.top) + L"," + std::to_wstring(r.right) +
               L"," + std::to_wstring(r.bottom);
    }
    return key;
}

// Stored value name for a monitor set (FNV-1a of the key; the key itself is
// stored inside, so a clash just means "not known").
std::wstring LayoutValueName(const std::wstring& key) {
    uint32_t hash = 2166136261u;
    for (wchar_t c : key) {
        hash = (hash ^ (uint32_t)c) * 16777619u;
    }
    WCHAR name[32];
    swprintf_s(name, L"layout%08x", hash);
    return UserValueName(name);
}

struct SavedWindow {
    // Lowercase process name.
    std::wstring name;
    // The visible frame.
    RECT rect;
    bool minimized;
};

std::wstring SavedLayoutText(const std::wstring& key,
                             const std::vector<SavedWindow>& windows) {
    std::wstring text = L"set\t" + key + kRecordEnd;
    for (const auto& w : windows) {
        text += L"win\t" + w.name + L"\t" + std::to_wstring(w.rect.left) +
                L"\t" + std::to_wstring(w.rect.top) + L"\t" +
                std::to_wstring(w.rect.right) + L"\t" +
                std::to_wstring(w.rect.bottom) + L"\t" +
                (w.minimized ? L"1" : L"0") + kRecordEnd;
    }
    return text;
}

// Empty unless the text is a layout of exactly this monitor set.
std::vector<SavedWindow> ParseSavedLayout(const std::wstring& text,
                                          const std::wstring& key) {
    std::vector<SavedWindow> windows;
    auto lines = ParseLines(text);
    if (lines.empty() || lines[0].size() != 2 || lines[0][0] != L"set" ||
        lines[0][1] != key) {
        return windows;
    }
    for (const auto& f : lines) {
        if (f.size() == 7 && f[0] == L"win") {
            windows.push_back({f[1],
                               {_wtoi(f[2].c_str()), _wtoi(f[3].c_str()),
                                _wtoi(f[4].c_str()), _wtoi(f[5].c_str())},
                               f[6] == L"1"});
        }
    }
    return windows;
}

// "C:\...\Discord.exe" or "Discord.exe" -> "discord".
std::wstring AppNameFromPath(const std::wstring& path) {
    std::wstring file = ToLower(path.substr(path.find_last_of(L'\\') + 1));
    if (file.size() > 4 && file.ends_with(L".exe")) {
        file.resize(file.size() - 4);
    }
    return file;
}

// The app of a capture record in the registry: a desktop app's path with #
// for \ ("C:#...#Discord.exe" -> "discord"), or a store app's package
// ("MSTeams_8wekyb3d8bbwe" -> "msteams").
std::wstring ConsentAppName(std::wstring key, bool packaged) {
    if (!packaged) {
        std::replace(key.begin(), key.end(), L'#', L'\\');
        return AppNameFromPath(key);
    }
    key = key.substr(0, key.find(L'_'));
    return ToLower(key.substr(key.find_last_of(L'.') + 1));
}

// Capturing now: started and not stopped since.
bool CaptureInUse(ULONGLONG start, ULONGLONG stop) {
    return start && stop < start;
}

// Which saved window each open window takes: the next unused one of the same
// app, in order (-1 = none, it stays where it is).
std::vector<int> MatchSaved(const std::vector<std::wstring>& names,
                            const std::vector<SavedWindow>& saved) {
    std::vector<int> match(names.size(), -1);
    std::vector<bool> used(saved.size());
    for (size_t i = 0; i < names.size(); i++) {
        for (size_t j = 0; j < saved.size(); j++) {
            if (!used[j] && saved[j].name == names[i]) {
                used[j] = true;
                match[i] = (int)j;
                break;
            }
        }
    }
    return match;
}

////////////////////////////////////////////////////////////////////////////////
// Windows

// EnumWindows callback (CALLBACK: 32-bit Windows needs stdcall, which a
// lambda can't give).
BOOL CALLBACK CollectAppWindow(HWND hwnd, LPARAM param) {
    auto& list = *(std::vector<HWND>*)param;
    if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER) ||
        GetWindowTextLength(hwnd) == 0) {
        return TRUE;
    }
    LONG style = GetWindowLong(hwnd, GWL_STYLE);
    LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
    if (!(style & WS_THICKFRAME) || (exStyle & WS_EX_TOOLWINDOW)) {
        return TRUE;
    }
    int cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return TRUE;
    }
    WCHAR className[256];
    if (GetClassName(hwnd, className, ARRAYSIZE(className)) &&
        (wcscmp(className, L"Progman") == 0 ||
         wcscmp(className, L"WorkerW") == 0)) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        return TRUE;
    }
    // Moving or resizing a hung window blocks until it responds.
    if (IsHungAppWindow(hwnd)) {
        return TRUE;
    }
    list.push_back(hwnd);
    return TRUE;
}

// Real app windows only: visible, unowned, titled, resizable, not tool
// windows, not cloaked (hidden UWP apps, other virtual desktops), not hung. In
// z-order.
std::vector<HWND> GetAppWindows() {
    std::vector<HWND> list;
    EnumWindows(CollectAppWindow, (LPARAM)&list);
    return list;
}

struct AppInfo {
    // Lowercase process name without .exe.
    std::wstring name;
    double w = 1;
};

// Process name and weight of a window. Weight 0 for anything from a game
// folder; apps not listed count as 1.
AppInfo GetAppInfo(HWND hwnd, const Settings& settings) {
    AppInfo info;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring path;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process) {
        WCHAR buffer[MAX_PATH * 2];
        DWORD size = ARRAYSIZE(buffer);
        if (QueryFullProcessImageName(process, 0, buffer, &size)) {
            path = ToLower(std::wstring(buffer, size));
        }
        CloseHandle(process);
    }
    info.name = AppNameFromPath(path);
    auto it = settings.weights.find(info.name);
    if (it != settings.weights.end()) {
        info.w = it->second;
    }
    if (!path.empty()) {
        for (const auto& folder : settings.gameFolders) {
            if (path.find(folder) != std::wstring::npos) {
                info.w = 0;
                break;
            }
        }
    }
    return info;
}

// The visible frame (Windows 10/11 add invisible resize borders around most
// windows).
RECT GetVisibleRect(HWND hwnd) {
    RECT rect{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rect,
                                     sizeof(rect)))) {
        GetWindowRect(hwnd, &rect);
    }
    return rect;
}

enum class Placed {
    kOk,
    // The window refused to shrink to the slot (app minimum size, e.g. Steam).
    kTooBig,
    // Windows doesn't let us move it (an app running as administrator).
    kCannotMove,
};

// Integrity level of a process (0 if it can't be read).
DWORD GetIntegrity(HANDLE process) {
    HANDLE token;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token)) {
        return 0;
    }
    BYTE buf[64];
    DWORD len = 0;
    DWORD level = 0;
    if (GetTokenInformation(token, TokenIntegrityLevel, buf, sizeof(buf),
                            &len)) {
        PSID sid = ((TOKEN_MANDATORY_LABEL*)buf)->Label.Sid;
        level = *GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
    }
    CloseHandle(token);
    return level;
}

// Windows doesn't let us move windows of a process above our own integrity
// (an app run as administrator while we aren't). Left out of the plan, so
// the preview doesn't show a slot for it that the others then take.
bool CanMove(HWND hwnd) {
    static const DWORD own = GetIntegrity(GetCurrentProcess());
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    DWORD level = 0;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        level = GetIntegrity(p);
        CloseHandle(p);
    }
    // Unreadable: only an elevated process is hidden from us like that.
    return level ? level <= own : own >= SECURITY_MANDATORY_HIGH_RID;
}

// Places the window so its *visible* frame fills the slot. Never activates
// the window, so a game or app you are in keeps focus.
Placed PlaceWindow(HWND hwnd, int x, int y, int w, int h) {
    const UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW;
    if (IsIconic(hwnd) || IsZoomed(hwnd)) {
        // Back to normal size without focusing it.
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
    if (!SetWindowPos(hwnd, nullptr, x, y, w, h, flags) &&
        GetLastError() == ERROR_ACCESS_DENIED) {
        return Placed::kCannotMove;
    }
    if (IsZoomed(hwnd)) {
        // Some apps stay flagged maximized, which breaks their title bar.
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(hwnd, nullptr, x, y, w, h, flags);
    }
    RECT win;
    RECT vis;
    GetWindowRect(hwnd, &win);
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &vis,
                                     sizeof(vis)))) {
        return Placed::kOk;
    }
    int l = vis.left - win.left;
    int t = vis.top - win.top;
    int r = win.right - vis.right;
    int b = win.bottom - vis.bottom;
    if (l || t || r || b) {
        SetWindowPos(hwnd, nullptr, x - l, y - t, w + l + r, h + t + b, flags);
    }
    vis = GetVisibleRect(hwnd);
    return vis.right - vis.left <= w + 2 && vis.bottom - vis.top <= h + 2
               ? Placed::kOk
               : Placed::kTooBig;
}

// Gives focus back to `hwnd` if something else took it.
void Refocus(HWND hwnd) {
    if (!hwnd || GetForegroundWindow() == hwnd) {
        return;
    }
    SetForegroundWindow(hwnd);
}

// Display scaling of the monitor: 1.0 = 100%, 1.5 = 150%.
double GetMonitorScale(HMONITOR monitor) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto pGetDpiForMonitor = []() -> GetDpiForMonitor_t {
        HMODULE shcore =
            LoadLibraryEx(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return shcore ? (GetDpiForMonitor_t)GetProcAddress(shcore,
                                                           "GetDpiForMonitor")
                      : nullptr;
    }();
    UINT dpiX = 0;
    UINT dpiY = 0;
    if (pGetDpiForMonitor &&
        SUCCEEDED(pGetDpiForMonitor(monitor, 0 /*MDT_EFFECTIVE_DPI*/, &dpiX,
                                    &dpiY)) &&
        dpiX) {
        return dpiX / 96.0;
    }
    return 1.0;
}

struct Screen {
    HMONITOR monitor;
    RECT bounds;
    RECT work;
    bool primary;
};

// EnumDisplayMonitors callback.
BOOL CALLBACK CollectScreen(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfo(monitor, &mi)) {
        ((std::vector<Screen>*)param)
            ->push_back({monitor, mi.rcMonitor, mi.rcWork,
                         (mi.dwFlags & MONITORINFOF_PRIMARY) != 0});
    }
    return TRUE;
}

// Main monitor first, then left to right.
std::vector<Screen> GetScreens() {
    std::vector<Screen> screens;
    EnumDisplayMonitors(nullptr, nullptr, CollectScreen, (LPARAM)&screens);
    std::stable_sort(screens.begin(), screens.end(),
                     [](const Screen& a, const Screen& b) {
                         if (a.primary != b.primary) {
                             return a.primary;
                         }
                         return a.bounds.left < b.bounds.left;
                     });
    return screens;
}

std::wstring CurrentMonitorSetKey() {
    std::vector<RECT> bounds;
    for (const Screen& s : GetScreens()) {
        bounds.push_back(s.bounds);
    }
    return MonitorSetKey(bounds);
}

////////////////////////////////////////////////////////////////////////////////
// Tile and restore

// The layout shown last on each monitor, so the next press shows another one.
std::vector<std::wstring> g_lastSigs;
std::mt19937 g_rng{std::random_device{}()};

// How each window looked before the first tiling, for the restore hotkey.
// Tiling again (another layout) keeps what was saved first.
std::map<HWND, WINDOWPLACEMENT> g_undo;

// Tiled since the mod started: only then monitor changes re-arrange.
bool g_tiledOnce = false;

void SaveForUndo(const std::vector<Item>& items) {
    std::erase_if(g_undo,
                  [](const auto& entry) { return !IsWindow(entry.first); });
    for (const auto& item : items) {
        if (g_undo.contains(item.hwnd)) {
            continue;
        }
        WINDOWPLACEMENT wp{sizeof(wp)};
        if (GetWindowPlacement(item.hwnd, &wp)) {
            g_undo[item.hwnd] = wp;
        }
    }
}

// One monitor's part of a tiling: its apps (most important first) and the
// layout request, with the random seed already picked.
struct MonitorPlan {
    RECT work;
    std::vector<Item> items;
    LayoutRequest req;
    double scale = 1;
    // Half the gap: windows sit inside their slots by this much.
    int half = 0;
};

struct TilePlan {
    HWND focus = nullptr;
    std::vector<MonitorPlan> monitors;
};

// Works out the tiling without moving anything (the preview shows it, the
// release applies it). No monitors = nothing to tile.
TilePlan PlanTiling(const Settings& settings) {
    TilePlan plan;
    plan.focus = GetForegroundWindow();
    std::vector<Screen> screens = GetScreens();
    if (screens.empty()) {
        return plan;
    }

    // Weigh each open window; weight 0 and anything from a game folder is left
    // alone. Most-used first, ties keep the z-order (most recent first).
    std::vector<Item> items;
    for (HWND hwnd : GetAppWindows()) {
        AppInfo app = GetAppInfo(hwnd, settings);
        if (app.w <= 0 || !CanMove(hwnd) || HeldByGuard(settings, app.name)) {
            continue;
        }
        Item item;
        item.hwnd = hwnd;
        item.w = app.w;
        item.solo = Contains(settings.mainScreenApps, app.name);
        item.comfortW = Contains(settings.wideApps, app.name) ? 1280 : 800;
        item.name = app.name;
        items.push_back(item);
    }
    if (items.empty()) {
        return plan;
    }
    std::stable_sort(items.begin(), items.end(),
                     [](const Item& a, const Item& b) { return a.w > b.w; });
    LinkPairs(items, settings.partners);

    auto groups = GetMonitorGroups(items, (int)screens.size());
    g_lastSigs.resize(screens.size());
    std::uniform_int_distribution<unsigned> seedDist(1, INT_MAX);
    MinSizes minSizes = ParseMinSizes(ReadValue(L"learnedMinSizes"));

    for (size_t m = 0; m < screens.size(); m++) {
        MonitorPlan mp;
        mp.work = screens[m].work;
        mp.items = std::move(groups[m]);
        const RECT& a = mp.work;
        // Sizes in settings are at 100% scaling; this monitor may be scaled.
        mp.scale = GetMonitorScale(screens[m].monitor);
        // From earlier presses, so the preview already knows what apps need
        // (an app not seen before may still differ from it once).
        for (auto& it : mp.items) {
            auto k = minSizes.find(it.name);
            if (k != minSizes.end()) {
                it.minW = (int)std::ceil(k->second[0] * mp.scale);
                it.minH = (int)std::ceil(k->second[1] * mp.scale);
            }
        }
        mp.half = (int)std::lround(settings.gap * mp.scale) / 2;
        int gap = 2 * mp.half;
        LayoutRequest& req = mp.req;
        req.x = a.left + mp.half;
        req.y = a.top + mp.half;
        req.width = a.right - a.left - gap;
        req.height = a.bottom - a.top - gap;
        req.gap = gap;
        req.minW = (int)std::lround(settings.minWidth * mp.scale);
        req.minH = (int)std::lround(settings.minHeight * mp.scale);
        req.comfortH = (int)std::lround(600 * mp.scale);
        req.seed = seedDist(g_rng);
        req.avoid = g_lastSigs[m];
        SetApps(req, mp.items, mp.scale);
        plan.monitors.push_back(std::move(mp));
    }
    return plan;
}

// Moves the windows as planned. Apps that don't fit readably are minimized
// (least important first). If an app refuses to get as small as its slot, its
// real size is remembered and the layout is worked out again.
void ApplyTiling(TilePlan& plan) {
    std::vector<Item> all;
    for (auto& mp : plan.monitors) {
        // Closed since the plan was made.
        std::erase_if(mp.items, [](const Item& it) {
            return !IsWindow(it.hwnd);
        });
        all.insert(all.end(), mp.items.begin(), mp.items.end());
    }
    SaveForUndo(all);
    g_lastSigs.resize(plan.monitors.size());
    std::vector<SavedWindow> saved;

    for (size_t m = 0; m < plan.monitors.size(); m++) {
        auto& g = plan.monitors[m].items;
        LayoutRequest& req = plan.monitors[m].req;
        int half = plan.monitors[m].half;
        int gap = 2 * half;
        size_t count = 0;
        for (int pass = 0; pass < 8 && !g.empty(); pass++) {
            SetApps(req, g, plan.monitors[m].scale);
            Layout layout = GetBestLayout(req);
            g_lastSigs[m] = layout.sig;
            count = std::min((size_t)layout.count, g.size());
            bool again = false;
            std::vector<HWND> cannotMove;
            for (size_t j = 0; j < count; j++) {
                const Slot& s = layout.slots[j];
                Placed placed = PlaceWindow(g[j].hwnd, s[0] + half, s[1] + half,
                                            s[2] - gap, s[3] - gap);
                if (placed == Placed::kOk) {
                    continue;
                }
                again = true;
                if (placed == Placed::kCannotMove) {
                    // Leave it where it is and lay out the others again.
                    cannotMove.push_back(g[j].hwnd);
                    continue;
                }
                RECT v = GetVisibleRect(g[j].hwnd);
                if (v.right - v.left > s[2] - gap + 2) {
                    g[j].minW = v.right - v.left + gap;
                }
                if (v.bottom - v.top > s[3] - gap + 2) {
                    g[j].minH = v.bottom - v.top + gap;
                }
            }
            std::erase_if(g, [&](const Item& it) {
                return std::find(cannotMove.begin(), cannotMove.end(),
                                 it.hwnd) != cannotMove.end();
            });
            // They were all among the first `count`.
            count -= cannotMove.size();
            if (!again) {
                break;
            }
        }
        // Minimized only now that the layout is final: a slot freed by a
        // window that can't be moved goes to the next app instead.
        for (size_t j = count; j < g.size(); j++) {
            ShowWindow(g[j].hwnd, SW_SHOWMINNOACTIVE);
        }
        for (size_t j = 0; j < g.size(); j++) {
            saved.push_back({g[j].name, GetVisibleRect(g[j].hwnd), j >= count});
        }
    }

    MinSizes minSizes = ParseMinSizes(ReadValue(L"learnedMinSizes"));
    bool grown = false;
    for (auto& mp : plan.monitors) {
        for (const auto& it : mp.items) {
            if (it.minW || it.minH) {
                grown |= GrowMinSize(minSizes, it.name, it.minW, it.minH,
                                     mp.scale);
            }
        }
    }
    if (grown) {
        Wh_SetStringValue(L"learnedMinSizes", MinSizesText(minSizes).c_str());
    }

    // The last layout of this monitor set, for when you dock here again.
    std::wstring key = CurrentMonitorSetKey();
    Wh_SetStringValue(LayoutValueName(key).c_str(),
                      SavedLayoutText(key, saved).c_str());
    g_tiledOnce = true;
    Refocus(plan.focus);
}

void TileWindows(const Settings& settings) {
    TilePlan plan = PlanTiling(settings);
    ApplyTiling(plan);
}

// Puts open windows where they were in a saved layout (by app, in order);
// windows not in it stay where they are.
void RestoreSavedLayout(const std::vector<SavedWindow>& saved,
                        const Settings& settings) {
    HWND focus = GetForegroundWindow();
    std::vector<Item> items;
    std::vector<std::wstring> names;
    for (HWND hwnd : GetAppWindows()) {
        AppInfo app = GetAppInfo(hwnd, settings);
        if (app.w > 0 && !HeldByGuard(settings, app.name)) {
            items.push_back({.hwnd = hwnd});
            names.push_back(app.name);
        }
    }
    SaveForUndo(items);
    std::vector<int> match = MatchSaved(names, saved);
    for (size_t i = 0; i < items.size(); i++) {
        if (match[i] < 0) {
            continue;
        }
        const SavedWindow& s = saved[match[i]];
        if (s.minimized) {
            ShowWindow(items[i].hwnd, SW_SHOWMINNOACTIVE);
        } else {
            PlaceWindow(items[i].hwnd, s.rect.left, s.rect.top,
                        s.rect.right - s.rect.left, s.rect.bottom - s.rect.top);
        }
    }
    Refocus(focus);
}

// Polled every 2 s. When the monitor set changes (docking, a monitor plugged
// in or out) and stays the same for 4 s, re-arranges once: the last layout
// used with that set if there is one, else a new tiling. Only if the tile
// hotkey was used since the mod started.
std::wstring g_monitorSet;
std::wstring g_newMonitorSet;
DWORD g_newMonitorSetSince;

void CheckMonitorSet(const Settings& settings) {
    std::wstring key = CurrentMonitorSetKey();
    if (g_monitorSet.empty() || key == g_monitorSet) {
        g_monitorSet = key;
        g_newMonitorSet.clear();
        return;
    }
    if (key != g_newMonitorSet) {
        g_newMonitorSet = key;
        g_newMonitorSetSince = GetTickCount();
        return;
    }
    if (GetTickCount() - g_newMonitorSetSince < 4000) {
        return;
    }
    g_monitorSet = key;
    g_newMonitorSet.clear();
    if (!settings.followMonitors || !g_tiledOnce) {
        return;
    }
    auto saved = ParseSavedLayout(ReadValue(LayoutValueName(key).c_str()), key);
    Wh_Log(L"Monitors changed to %s: %s", key.c_str(),
           saved.empty() ? L"new tiling" : L"last layout");
    if (saved.empty()) {
        TileWindows(settings);
    } else {
        RestoreSavedLayout(saved, settings);
    }
}

// Undoes the tiling: puts every tiled window back to the size, position and
// state (normal, maximized, minimized) it had before the first tiling. Windows
// opened since stay as they are. Nothing is activated, so a game you are in
// keeps focus: normal and minimized windows are restored without activation,
// and maximized ones are maximized by their app (WM_SYSCOMMAND), which Windows
// doesn't let take the focus from the foreground app.
void RestorePlacement(HWND hwnd, WINDOWPLACEMENT wp) {
    // Skip closed, hidden and hung windows: SetWindowPlacement would show a
    // hidden window (an app closed to the tray, e.g. Discord) and block until
    // a hung one responds.
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsHungAppWindow(hwnd)) {
        return;
    }
    bool maximized = wp.showCmd == SW_SHOWMAXIMIZED;
    wp.showCmd = wp.showCmd == SW_SHOWMINIMIZED ? SW_SHOWMINNOACTIVE
                                                : SW_SHOWNOACTIVATE;
    SetWindowPlacement(hwnd, &wp);
    // Again: moving to a monitor with other display scaling can change the
    // size on the way.
    SetWindowPlacement(hwnd, &wp);
    if (maximized) {
        PostMessage(hwnd, WM_SYSCOMMAND, SC_MAXIMIZE, 0);
    }
}

void RestoreWindows(const Settings& settings) {
    HWND focus = GetForegroundWindow();
    for (auto it = g_undo.begin(); it != g_undo.end();) {
        // Held by the screen-share guard: stays saved for a later undo.
        if (IsWindow(it->first) &&
            HeldByGuard(settings, GetAppInfo(it->first, settings).name)) {
            ++it;
            continue;
        }
        RestorePlacement(it->first, it->second);
        it = g_undo.erase(it);
    }
    Refocus(focus);
}

////////////////////////////////////////////////////////////////////////////////
// Screen-share guard (polled every 2 seconds)

// Windows notes in the user's registry when an app captures the screen with
// Windows.Graphics.Capture (what Discord, Teams and browsers use to share a
// screen or window): LastUsedTimeStart, and LastUsedTimeStop once it ends.
constexpr const wchar_t* kCaptureKeys[] = {
    L"Software\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\"
    L"ConsentStore\\graphicsCaptureProgrammatic",
    L"Software\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\"
    L"ConsentStore\\graphicsCaptureWithoutBorder",
};

// Process names (lowercase, no .exe) that are running.
std::vector<std::wstring> GetRunningApps() {
    std::vector<std::wstring> names;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        return names;
    }
    PROCESSENTRY32 pe{sizeof(pe)};
    for (BOOL ok = Process32First(snap, &pe); ok;
         ok = Process32Next(snap, &pe)) {
        names.push_back(AppNameFromPath(pe.szExeFile));
    }
    CloseHandle(snap);
    return names;
}

// The stream app that is capturing the screen right now, or "".
std::wstring GetSharingApp(const Settings& settings) {
    std::vector<std::wstring> running;
    for (const wchar_t* path : kCaptureKeys) {
        for (bool packaged : {true, false}) {
            std::wstring keyPath = path;
            if (!packaged) {
                keyPath += L"\\NonPackaged";
            }
            HKEY key;
            if (RegOpenKeyEx(HKEY_CURRENT_USER, keyPath.c_str(), 0, KEY_READ,
                             &key) != ERROR_SUCCESS) {
                continue;
            }
            WCHAR sub[1024];
            for (DWORD i = 0;; i++) {
                DWORD len = ARRAYSIZE(sub);
                if (RegEnumKeyEx(key, i, sub, &len, nullptr, nullptr, nullptr,
                                 nullptr) != ERROR_SUCCESS) {
                    break;
                }
                std::wstring app = ConsentAppName(sub, packaged);
                if (!Contains(settings.streamApps, app)) {
                    continue;
                }
                ULONGLONG start = 0;
                ULONGLONG stop = 0;
                DWORD size = sizeof(start);
                RegGetValue(key, sub, L"LastUsedTimeStart", RRF_RT_QWORD,
                            nullptr, &start, &size);
                size = sizeof(stop);
                RegGetValue(key, sub, L"LastUsedTimeStop", RRF_RT_QWORD,
                            nullptr, &stop, &size);
                if (!CaptureInUse(start, stop)) {
                    continue;
                }
                // A crashed app never writes the stop time: it must still run
                // (packaged apps run under another name, so they aren't
                // checked).
                if (!packaged) {
                    if (running.empty()) {
                        running = GetRunningApps();
                    }
                    if (!Contains(running, app)) {
                        continue;
                    }
                }
                RegCloseKey(key);
                return app;
            }
            RegCloseKey(key);
        }
    }
    return L"";
}

// Private app windows moved away while sharing, and how they were before.
std::map<HWND, WINDOWPLACEMENT> g_guarded;

void EndShareGuard() {
    for (const auto& [hwnd, wp] : g_guarded) {
        RestorePlacement(hwnd, wp);
    }
    g_guarded.clear();
}

// While a stream app shares the screen, private apps (chats, mail) leave the
// main monitor (assumed to be the shared one) for the next one, or are
// minimized if there is only one. They come back when sharing ends.
void GuardScreenShare(const Settings& settings) {
    std::wstring sharing =
        settings.privateApps.empty() ? L"" : GetSharingApp(settings);
    if (sharing != g_sharingApp) {
        Wh_Log(L"Screen sharing: %s",
               sharing.empty() ? L"ended" : sharing.c_str());
        g_sharingApp = sharing;
    }
    if (sharing.empty()) {
        EndShareGuard();
        return;
    }
    std::vector<Screen> screens = GetScreens();
    if (screens.empty()) {
        return;
    }
    HWND focus = GetForegroundWindow();
    for (HWND hwnd : GetAppWindows()) {
        if (IsIconic(hwnd) ||
            MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) !=
                screens[0].monitor ||
            !Contains(settings.privateApps, GetAppInfo(hwnd, settings).name)) {
            continue;
        }
        WINDOWPLACEMENT wp{sizeof(wp)};
        if (!g_guarded.contains(hwnd) && GetWindowPlacement(hwnd, &wp)) {
            g_guarded[hwnd] = wp;
        }
        if (screens.size() == 1) {
            ShowWindow(hwnd, SW_SHOWMINNOACTIVE);
            continue;
        }
        // Same size (at most the other monitor's), centred there.
        RECT v = GetVisibleRect(hwnd);
        const RECT& a = screens[1].work;
        int w = (int)std::min(v.right - v.left, a.right - a.left);
        int h = (int)std::min(v.bottom - v.top, a.bottom - a.top);
        PlaceWindow(hwnd, a.left + (a.right - a.left - w) / 2,
                    a.top + (a.bottom - a.top - h) / 2, w, h);
    }
    Refocus(focus);
}

////////////////////////////////////////////////////////////////////////////////
// Preview (while the tile hotkey is held)

struct PreviewTile {
    // In the preview window (= the monitor's work area).
    RECT rect;
    std::wstring label;
};

struct PreviewData {
    std::vector<PreviewTile> tiles;
    // Apps that will be minimized.
    std::wstring minimized;
    double scale = 1;
};

// What the plan will do on one monitor: the first pass of ApplyTiling (same
// request and seed, so the same layout).
PreviewData GetPreview(const MonitorPlan& mp) {
    PreviewData data;
    data.scale = mp.scale;
    if (mp.items.empty()) {
        return data;
    }
    Layout layout = GetBestLayout(mp.req);
    int gap = 2 * mp.half;
    size_t count = std::min((size_t)layout.count, mp.items.size());
    for (size_t j = 0; j < count; j++) {
        const Slot& s = layout.slots[j];
        int x = s[0] + mp.half - mp.work.left;
        int y = s[1] + mp.half - mp.work.top;
        data.tiles.push_back(
            {{x, y, x + s[2] - gap, y + s[3] - gap}, mp.items[j].name});
    }
    for (size_t j = count; j < mp.items.size(); j++) {
        data.minimized += (data.minimized.empty() ? L"" : L", ") +
                          mp.items[j].name;
    }
    return data;
}

// Preview window -> what it shows.
std::map<HWND, PreviewData> g_previews;

constexpr COLORREF kPreviewKey = RGB(0, 0, 0);

LRESULT CALLBACK PreviewProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    if (msg == WM_NCHITTEST) {
        return HTTRANSPARENT;
    }
    if (msg != WM_PAINT) {
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(hwnd, &ps);
    RECT client;
    GetClientRect(hwnd, &client);
    HBRUSH key = CreateSolidBrush(kPreviewKey);
    FillRect(dc, &client, key);
    DeleteObject(key);
    auto it = g_previews.find(hwnd);
    if (it != g_previews.end()) {
        const PreviewData& data = it->second;
        int border = std::max(2, (int)std::lround(4 * data.scale));
        HFONT font = CreateFont(-(int)std::lround(22 * data.scale), 0, 0, 0,
                                FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0,
                                L"Segoe UI");
        HGDIOBJ oldFont = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(240, 244, 250));
        HBRUSH fill = CreateSolidBrush(RGB(22, 27, 36));
        HBRUSH edge = CreateSolidBrush(RGB(64, 156, 255));
        for (const auto& tile : data.tiles) {
            RECT r = tile.rect;
            FillRect(dc, &r, edge);
            InflateRect(&r, -border, -border);
            FillRect(dc, &r, fill);
            DrawText(dc, tile.label.c_str(), -1, &r,
                     DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
        if (!data.minimized.empty()) {
            std::wstring text = L"Minimized: " + data.minimized;
            RECT r = client;
            r.top = r.bottom - (int)std::lround(48 * data.scale);
            FillRect(dc, &r, fill);
            DrawText(dc, text.c_str(), -1, &r,
                     DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
        DeleteObject(fill);
        DeleteObject(edge);
        SelectObject(dc, oldFont);
        DeleteObject(font);
    }
    EndPaint(hwnd, &ps);
    return 0;
}

// One click-through, topmost, half-transparent window per monitor with the
// planned slots and app names. Never takes the focus.
void ShowPreview(const TilePlan& plan) {
    static const wchar_t* kClass = L"MosaikPreview";
    static bool registered = [] {
        WNDCLASS wc{};
        wc.lpfnWndProc = PreviewProc;
        GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          (LPCWSTR)PreviewProc, &wc.hInstance);
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.lpszClassName = kClass;
        return RegisterClass(&wc) != 0;
    }();
    if (!registered) {
        return;
    }
    for (const auto& mp : plan.monitors) {
        const RECT& a = mp.work;
        HWND hwnd = CreateWindowEx(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kClass, L"", WS_POPUP, a.left, a.top, a.right - a.left,
            a.bottom - a.top, nullptr, nullptr, nullptr, nullptr);
        if (!hwnd) {
            continue;
        }
        g_previews[hwnd] = GetPreview(mp);
        // Black is see-through, the rest 80% opaque.
        SetLayeredWindowAttributes(hwnd, kPreviewKey, 204,
                                   LWA_COLORKEY | LWA_ALPHA);
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        UpdateWindow(hwnd);
    }
}

void HidePreview() {
    for (const auto& [hwnd, data] : g_previews) {
        DestroyWindow(hwnd);
    }
    g_previews.clear();
}

////////////////////////////////////////////////////////////////////////////////
// Usage tracking (on the hotkey thread, every 2 seconds)

constexpr UINT kTickMs = 2000;
constexpr int kUsageDays = 14;

// Days since 1601 (local time).
int Today() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    FILETIME ft;
    SystemTimeToFileTime(&st, &ft);
    ULARGE_INTEGER t;
    t.LowPart = ft.dwLowDateTime;
    t.HighPart = ft.dwHighDateTime;
    return (int)(t.QuadPart / 864000000000ULL);
}

// One stored value per day, overwritten two weeks later.
std::wstring UsageValueName(int day) {
    return UserValueName(L"usage" + std::to_wstring(day % kUsageDays));
}

// Covers its whole monitor: a game, a video, the desktop.
bool IsFullscreen(HWND hwnd) {
    RECT r;
    MONITORINFO mi{sizeof(mi)};
    if (!hwnd || !GetWindowRect(hwnd, &r) ||
        !GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                        &mi)) {
        return false;
    }
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
           r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

int g_usageDay = -1;
Usage g_usageToday;
bool g_usageDirty = false;
std::wstring g_lastApp;
int g_ticks = 0;

void SaveUsage() {
    if (g_usageDirty) {
        Wh_SetStringValue(UsageValueName(g_usageDay).c_str(),
                          UsageText(g_usageDay, g_usageToday).c_str());
        g_usageDirty = false;
    }
}

// The last 14 days, today included.
Usage LoadRecentUsage() {
    SaveUsage();
    Usage usage;
    int today = Today();
    for (int i = 0; i < kUsageDays; i++) {
        Usage day;
        int d = AddUsage(ReadValue(UsageValueName(i).c_str()), &day);
        if (d >= 0 && d <= today - kUsageDays) {
            // Older than 14 days: not kept until the slot comes round again.
            Wh_DeleteValue(UsageValueName(i).c_str());
        } else if (d > today - kUsageDays && d <= today) {
            for (const auto& [app, sec] : day.time) {
                usage.time[app] += sec;
            }
            for (const auto& [pair, count] : day.switches) {
                usage.switches[pair] += count;
            }
        }
    }
    return usage;
}

// Learn weights off: the usage record is deleted, not just no longer added to.
void ForgetUsage() {
    for (int i = 0; i < kUsageDays; i++) {
        Wh_DeleteValue(UsageValueName(i).c_str());
    }
    g_usageToday = {};
    g_usageDirty = false;
    g_lastApp.clear();
}

// Counts the foreground app, but only while you are really using it: input in
// the last minute, screen not locked, not fullscreen, not a weight-0 app.
// Also counts switches between two apps (for pair suggestions).
void SampleUsage(const Settings& settings) {
    int today = Today();
    if (today != g_usageDay) {
        SaveUsage();
        g_usageDay = today;
        g_usageToday = {};
        Usage stored;
        if (AddUsage(ReadValue(UsageValueName(today).c_str()), &stored) ==
            today) {
            g_usageToday = stored;
        }
    }
    if (++g_ticks % 30 == 0) {
        SaveUsage();
    }
    if (!settings.learnWeights) {
        return;
    }
    LASTINPUTINFO li{sizeof(li)};
    if (!GetLastInputInfo(&li) || GetTickCount() - li.dwTime > 60000) {
        return;
    }
    // Locked: the input desktop is the secure one, which we can't open.
    HDESK desk = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desk) {
        return;
    }
    CloseDesktop(desk);
    HWND fg = GetForegroundWindow();
    if (!fg || IsFullscreen(fg)) {
        return;
    }
    AppInfo app = GetAppInfo(fg, settings);
    if (app.name.empty() || app.w <= 0 || app.name == L"lockapp" ||
        IsOwnApp(app.name)) {
        return;
    }
    g_usageToday.time[app.name] += kTickMs / 1000.0;
    if (!g_lastApp.empty() && g_lastApp != app.name) {
        std::wstring pair = std::min(g_lastApp, app.name) + L"|" +
                            std::max(g_lastApp, app.name);
        g_usageToday.switches[pair]++;
    }
    g_lastApp = app.name;
    g_usageDirty = true;
}

////////////////////////////////////////////////////////////////////////////////
// Hotkey thread

enum {
    kHotkeyTile = 1,
    kHotkeyRestore = 2,
    // Esc while the tile hotkey is held, without and with its modifiers.
    kHotkeyCancel = 3,
    kHotkeyCancelMods = 4,
};

constexpr UINT kMsgReloadSettings = WM_APP + 1;

// The tile hotkey's key (to see when it's released), 0 = none.
UINT g_tileVk;
UINT g_tileMods;

std::mutex g_settingsMutex;
std::shared_ptr<Settings> g_settings;
HANDLE g_thread;
DWORD g_threadId;

std::shared_ptr<Settings> GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void ReloadSettings() {
    auto settings = LoadSettings();
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = settings;
    }
    PostThreadMessage(g_threadId, kMsgReloadSettings, 0, 0);
}

// A message box still open on its own thread, so a new one isn't stacked on
// top.
bool StillOpen(HANDLE* thread) {
    if (*thread) {
        if (WaitForSingleObject(*thread, 0) == WAIT_TIMEOUT) {
            return true;
        }
        CloseHandle(*thread);
        *thread = nullptr;
    }
    return false;
}

// The message box about hotkey problems.
HANDLE g_problemThread;
// The question about suggestions.
HANDLE g_askThread;

struct Suggestions {
    std::vector<WeightSuggestion> weights;
    std::vector<std::pair<std::wstring, std::wstring>> pairs;
};

DWORD WINAPI AskSuggestions(void* param) {
    std::unique_ptr<Suggestions> list((Suggestions*)param);
    std::wstring text =
        L"Mosaik noted how you actively used your apps in the last 14 "
        L"days.\n";
    if (!list->weights.empty()) {
        text += L"\nWeights that match:\n";
    }
    for (const auto& s : list->weights) {
        text += L"    " + s.app + L":  " + NumberText(s.old) + L"  ->  " +
                NumberText(s.suggested) + L"\n";
    }
    if (!list->pairs.empty()) {
        text += L"\nApps you often switch between, to keep side by side:\n";
    }
    for (const auto& [a, b] : list->pairs) {
        text += L"    " + a + L" + " + b + L"\n";
    }
    text +=
        L"\nUse them? (No: asked again in a few days. Turn off \"Learn "
        L"weights\" in the mod settings to stop this.)";
    if (MessageBox(nullptr, text.c_str(), L"Mosaik",
                   MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2 |
                       MB_SETFOREGROUND) != IDYES) {
        return 0;
    }
    auto learned = ParseNumbers(ReadValue(UserValueName(L"learnedWeights")));
    for (const auto& s : list->weights) {
        learned[s.app] = s.suggested;
    }
    Wh_SetStringValue(UserValueName(L"learnedWeights").c_str(),
                      NumbersText(learned).c_str());
    std::wstring pairs = ReadValue(UserValueName(L"learnedPairs"));
    for (const auto& [a, b] : list->pairs) {
        pairs += a + L"\t" + b + kRecordEnd;
    }
    Wh_SetStringValue(UserValueName(L"learnedPairs").c_str(), pairs.c_str());
    Wh_Log(L"Learned weights:\n%s\nLearned pairs:\n%s",
           NumbersText(learned).c_str(), pairs.c_str());
    ReloadSettings();
    return 0;
}

// After a tile hotkey press (you're at the desk then): asks about the
// suggestions, at most every 3 days, never over a fullscreen game.
void MaybeAskSuggestions(const Settings& settings) {
    int today = Today();
    if (!settings.learnWeights || StillOpen(&g_askThread) ||
        today - Wh_GetIntValue(UserValueName(L"askedDay").c_str(), 0) < 3 ||
        IsFullscreen(GetForegroundWindow())) {
        return;
    }
    Usage usage = LoadRecentUsage();
    auto* param = new Suggestions{SuggestWeights(usage, settings.weights),
                                  SuggestPairs(usage, settings)};
    if (param->weights.empty() && param->pairs.empty()) {
        delete param;
        return;
    }
    Wh_SetIntValue(UserValueName(L"askedDay").c_str(), today);
    g_askThread = CreateThread(nullptr, 0, AskSuggestions, param, 0, nullptr);
    if (!g_askThread) {
        delete param;
    }
}

DWORD WINAPI ShowHotkeyProblem(void* param) {
    std::unique_ptr<std::wstring> text((std::wstring*)param);
    MessageBox(nullptr, text->c_str(), L"Mosaik",
               MB_ICONWARNING | MB_SETFOREGROUND);
    return 0;
}

void RegisterHotkeys(const Settings& settings) {
    UnregisterHotKey(nullptr, kHotkeyTile);
    UnregisterHotKey(nullptr, kHotkeyRestore);
    std::wstring problems;
    UINT tileMods = 0;
    UINT tileVk = 0;
    const std::pair<int, const std::wstring*> hotkeys[] = {
        {kHotkeyTile, &settings.tileHotkey},
        {kHotkeyRestore, &settings.restoreHotkey},
    };
    for (const auto& [id, text] : hotkeys) {
        if (text->empty()) {
            continue;
        }
        UINT mods;
        UINT vk;
        if (!ParseHotkey(*text, &mods, &vk)) {
            problems += L"Can't use the hotkey \"" + *text +
                        L"\" (use e.g. Ctrl+Alt+W: a letter or digit needs "
                        L"Ctrl, Alt, Shift or Win).\n";
        } else if (id == kHotkeyRestore && tileMods == mods && tileVk == vk) {
            problems += *text + L" is set for both hotkeys.\n";
        } else if (!RegisterHotKey(nullptr, id,
                                   // Tile repeats while held: how a hold is
                                   // seen when an admin app is in front.
                                   id == kHotkeyTile ? mods & ~MOD_NOREPEAT
                                                     : mods,
                                   vk)) {
            problems += *text + L" is already used by another program.\n";
        } else {
            Wh_Log(L"Registered %s", text->c_str());
            if (id == kHotkeyTile) {
                tileMods = mods;
                tileVk = vk;
            }
        }
    }
    g_tileVk = tileVk;
    g_tileMods = tileMods;
    if (problems.empty()) {
        return;
    }
    Wh_Log(L"%s", problems.c_str());
    if (StillOpen(&g_problemThread)) {
        return;
    }
    // Shown on its own thread so the hotkeys that did work keep working.
    auto* text = new std::wstring(problems +
                                  L"Pick another hotkey in the mod settings.");
    g_problemThread =
        CreateThread(nullptr, 0, ShowHotkeyProblem, text, 0, nullptr);
    if (!g_problemThread) {
        delete text;
    }
}

// The tile hotkey acts on release: a quick tap tiles at once, holding it
// shows the plan made at the press (after kHoldMs), releasing applies exactly
// that plan, Esc while holding cancels.
constexpr DWORD kHoldMs = 300;

struct Hold {
    TilePlan plan;
    DWORD start = 0;
    // Polls the keys while held; 0 = not held.
    UINT_PTR timer = 0;
    bool shown = false;
    // An app run as administrator is in front: Windows hides the key state
    // from us, so the hotkey's auto-repeat tells that it is still held.
    bool blind = false;
    DWORD lastRepeat = 0;
    bool repeated = false;
};
Hold g_hold;

// Longest gap between two auto-repeats of a held key (keyboard settings),
// plus some slack.
DWORD RepeatGapMs(bool first) {
    UINT delay = 1, speed = 31;
    SystemParametersInfo(SPI_GETKEYBOARDDELAY, 0, &delay, 0);
    SystemParametersInfo(SPI_GETKEYBOARDSPEED, 0, &speed, 0);
    if (first) {
        return 250 * (delay + 1) + 150;
    }
    // Speed 0..31 = about 2.5..30 repeats per second.
    return (DWORD)(1000 / (2.5 + speed * 27.5 / 31)) + 100;
}

void EndHold(bool apply) {
    UnregisterHotKey(nullptr, kHotkeyCancel);
    UnregisterHotKey(nullptr, kHotkeyCancelMods);
    KillTimer(nullptr, g_hold.timer);
    g_hold.timer = 0;
    HidePreview();
    if (apply) {
        ApplyTiling(g_hold.plan);
        MaybeAskSuggestions(*GetSettings());
    }
    g_hold.plan = {};
}

void OnTileHotkey() {
    if (g_hold.timer) {
        // Auto-repeat of the held hotkey.
        g_hold.lastRepeat = GetTickCount();
        g_hold.repeated = true;
        return;
    }
    g_hold.blind = !CanMove(GetForegroundWindow());
    g_hold.plan = PlanTiling(*GetSettings());
    g_hold.start = g_hold.lastRepeat = GetTickCount();
    g_hold.repeated = false;
    g_hold.shown = false;
    // Esc cancels: as a hotkey only while held, so it catches any press, also
    // with an admin app in front, and doesn't reach the app as well.
    RegisterHotKey(nullptr, kHotkeyCancel, MOD_NOREPEAT, VK_ESCAPE);
    RegisterHotKey(nullptr, kHotkeyCancelMods, g_tileMods | MOD_NOREPEAT,
                   VK_ESCAPE);
    // If another program has Esc as a hotkey: clears Esc's "pressed since the
    // last call" bit, so the poll still sees a press shorter than one poll.
    GetAsyncKeyState(VK_ESCAPE);
    g_hold.timer = SetTimer(nullptr, 0, 30, nullptr);
    if (!g_hold.timer) {
        EndHold(true);
    }
}

void OnHoldTimer() {
    DWORD held = GetTickCount() - g_hold.start;
    // 20 s: a key that never reads as released (shouldn't happen) cancels.
    if ((GetAsyncKeyState(VK_ESCAPE) & 0x8001) || held > 20000) {
        EndHold(false);
    } else if (g_hold.blind
                   ? GetTickCount() - g_hold.lastRepeat >
                         RepeatGapMs(!g_hold.repeated)
                   : !(GetAsyncKeyState(g_tileVk) & 0x8000)) {
        EndHold(true);
    } else if (!g_hold.shown && held >= kHoldMs &&
               (!g_hold.blind || g_hold.repeated)) {
        ShowPreview(g_hold.plan);
        g_hold.shown = true;
    }
}

// No DPI setup needed: the tool process (windhawk.exe in Windhawk 1.7,
// windhawk-mod.exe in 2.0) is per-monitor DPI aware, so all sizes are real
// pixels on every monitor.
DWORD WINAPI HotkeyThread(void* readyEvent) {
    MSG msg;
    // Creates the message queue before anyone posts to it.
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    // Ready once the hotkeys work.
    RegisterHotkeys(*GetSettings());
    if (!GetSettings()->learnWeights) {
        ForgetUsage();
    }
    SetEvent((HANDLE)readyEvent);
    UINT_PTR tick = SetTimer(nullptr, 0, kTickMs, nullptr);

    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd) {
            // The preview windows.
            DispatchMessage(&msg);
        } else if (msg.message == WM_TIMER && msg.wParam == tick) {
            auto settings = GetSettings();
            SampleUsage(*settings);
            if (!g_hold.timer) {
                CheckMonitorSet(*settings);
                GuardScreenShare(*settings);
            }
        } else if (msg.message == WM_TIMER && msg.wParam == g_hold.timer) {
            OnHoldTimer();
        } else if (msg.message == WM_HOTKEY &&
                   (msg.wParam == kHotkeyCancel ||
                    msg.wParam == kHotkeyCancelMods)) {
            if (g_hold.timer) {
                EndHold(false);
            }
        } else if (msg.message == WM_HOTKEY && msg.wParam == kHotkeyTile) {
            OnTileHotkey();
        } else if (msg.message == WM_HOTKEY && msg.wParam == kHotkeyRestore) {
            if (g_hold.timer) {
                EndHold(false);
            }
            RestoreWindows(*GetSettings());
        } else if (msg.message == kMsgReloadSettings) {
            RegisterHotkeys(*GetSettings());
            if (!GetSettings()->learnWeights) {
                ForgetUsage();
            }
        }
    }
    if (g_hold.timer) {
        EndHold(false);
    }
    KillTimer(nullptr, tick);
    SaveUsage();
    // Turned off while sharing: private apps come back.
    EndShareGuard();
    UnregisterHotKey(nullptr, kHotkeyTile);
    UnregisterHotKey(nullptr, kHotkeyRestore);
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_settings = LoadSettings();
    HANDLE readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent) {
        return FALSE;
    }
    g_thread =
        CreateThread(nullptr, 0, HotkeyThread, readyEvent, 0, &g_threadId);
    if (g_thread) {
        WaitForSingleObject(readyEvent, INFINITE);
    }
    CloseHandle(readyEvent);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    ReloadSettings();
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    if (g_thread) {
        PostThreadMessage(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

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
