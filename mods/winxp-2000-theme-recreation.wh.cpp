// ==WindhawkMod==
// @id              winxp-2000-theme-recreation
// @name            Windows XP/2000 Theme Recreation
// @description     Luna10 window frames (Blue, Olive Green, Silver), XP controls and real Windows XP window metrics for Windows 10. No theme files needed, nothing injected into DWM.
// @version         1.6.6
// @author          UrEgyptianAvgeek-YT
// @github          https://github.com/UrEgyptianAvgeek-YT
// @include         *
// @include         windhawk.exe
// @exclude         dwm.exe
// @exclude         csrss.exe
// @exclude         winlogon.exe
// @exclude         wininit.exe
// @exclude         services.exe
// @exclude         lsass.exe
// @exclude         svchost.exe
// @exclude         fontdrvhost.exe
// @exclude         sihost.exe
// @exclude         ctfmon.exe
// @exclude         taskhostw.exe
// @exclude         RuntimeBroker.exe
// @exclude         ApplicationFrameHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchApp.exe
// @exclude         SearchUI.exe
// @exclude         SystemSettings.exe
// @exclude         TextInputHost.exe
// @exclude         LockApp.exe
// @exclude         WerFault.exe
// @compilerOptions -luser32 -lgdi32 -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows XP/2000 Theme Recreation

Gives desktop windows non-DWM ("basic") frames in the Blue, Olive Green or Silver of
[Luna10](https://www.deviantart.com/vaporvance/art/Luna10-for-Windows-10-1903-22H2-907548273),
and applies the real Windows XP window metrics (caption height, borders, buttons,
scroll bars, menu height, icon spacing and fonts).

All four styles, the frame and the window contents, drawn by the mod:

![Luna10 Blue](https://raw.githubusercontent.com/UrEgyptianAvgeek-YT/windhawk-mods/c7db74c178f77d3a92cd8d71381ba1916bd1ef5e/winxp-screenshots/luna10-blue.png)
![Luna10 Olive Green](https://raw.githubusercontent.com/UrEgyptianAvgeek-YT/windhawk-mods/c7db74c178f77d3a92cd8d71381ba1916bd1ef5e/winxp-screenshots/luna10-olive.png)
![Luna10 Silver](https://raw.githubusercontent.com/UrEgyptianAvgeek-YT/windhawk-mods/c7db74c178f77d3a92cd8d71381ba1916bd1ef5e/winxp-screenshots/luna10-silver.png)
![Windows Classic](https://raw.githubusercontent.com/UrEgyptianAvgeek-YT/windhawk-mods/c7db74c178f77d3a92cd8d71381ba1916bd1ef5e/winxp-screenshots/classic.png)


* **No files to supply and nothing is downloaded.** All colors, shapes and
  metrics are in the mod.
* **The artwork is drawn by code.** The three Luna10 styles are matched to the
  colors in the preview image of vaporvance's theme, and Olive Green and Silver also
  to screenshots of Windows XP. No file of that theme, or of Windows XP, is
  included. Inactive windows, and hovered and pressed buttons, are an approximation
  in Blue.
* **If you have the real Luna10 theme installed and active**, the mod steps aside
  and lets Windows paint its frames with it. It's recognized by "luna10" in the
  path of the `.msstyles` file. For Olive Green and Silver, the name of the color must
  be in the path or in the theme's color scheme too.
* **Standard controls get the XP look too**: buttons, check boxes, scroll bars,
  text and combo boxes, tabs, progress bars, sliders, lists, toolbars, status bars,
  menus and tooltips.
* **Every native title bar** gets the frame, also in Open and Save dialogs,
  wizards, Ribbon apps and console windows.
* **Explorer is opt-in.** Unless you turn on "Also File Explorer", the mod leaves
  `explorer.exe` right away without hooking anything, and folder windows keep
  their normal frame. It never loads in `dwm.exe`.
* **The registry is never written.** Metrics are changed for the current sign-in
  only. Disabling the mod restores them, and so does signing out.

## Window metrics modes

* **Real sizes** (default): a separate `windhawk.exe` helper process changes the
  live system metrics without saving them. This is the only way to really resize
  frames, because Windows computes them in the kernel.
* **API hooks only**: `GetSystemMetrics` and `SystemParametersInfo` report XP
  values to the apps the mod is loaded in, but real frames keep their size. Apps
  which do layout math with these values can look misaligned.
* **Off**.

The XP preset has the usual values of `Control Panel\Desktop\WindowMetrics`:
title bar 25, border 1 without extra padding, scroll bar 17, menu 19, small title
bar 17, Trebuchet MS 10 pt bold and Tahoma 8 pt.

The Classic style always uses the Classic values, whatever the preset is set to:
title bar 18, menu bar 18, scroll bars 16, small title bar 15 high and 12 wide,
border 1 without extra padding, icon spacing 75, and Tahoma 8 pt - bold in title
bars, normal in menus, status bars and message boxes. That is exactly what the
Windows Classic `WindowMetrics` and `Control Panel\Colors` hold.

Its caption buttons are 16 wide and 14 high in an 18 high title bar, 2 pixels
below its top edge, and their icons are the 1 bit ones Windows XP draws: an 8x7
close, a 9x9 maximize box, a 6x2 minimize bar. They are painted pixel for pixel,
not scaled with the button and not antialiased.

## What "Real sizes" reaches

Real frame sizes are computed in the kernel, so this mode changes them for the
whole session: every program, blacklisted ones and Explorer included. The colors
can be limited to the programs the mod is loaded in, the sizes can't. Nothing is
saved to the registry, and the user's own values come back when the mod is
disabled or the user signs out.

"Use XP icon spacing and no minimize animation" sets the desktop icon spacing to
75, so Explorer lays the icons out on a new grid, and Explorer saves their
positions itself. A hand-made arrangement may not come back after the mod is
disabled. If the icons matter, check the desktop afterwards, with "Align icons to
grid" on and "Auto arrange icons" off.

## Inside windows

The mod draws the controls that Windows paints with its theme. The setting "Inside
windows" has two parts:

* **XP controls**, painted in each program the mod is loaded in.
* **System colors**: XP's beige window color, blue selection and gray text. These
  are off unless "Inside windows" is set to "XP controls and system colors".
  They belong to the whole session, so blacklisted programs get them as well, and
  so does every program the mod isn't loaded in. The app roles repaint the
  controls themselves, so the session colors only matter for the parts Windows
  paints from them directly. They aren't saved to the registry, and come back when
  you disable the mod.

Dark apps and high contrast keep the controls of Windows, and so do apps which draw
their own (browsers, Office, Electron and Store apps). In Explorer only folder
windows change, and only with "Also File Explorer". The colors apply to all of
its light parts, though. In lists with Explorer's own selection style, the
selection stays as it is.

## After turning the mod on

Windows which are already open change too, also minimized ones once you restore
them. If an app still has wide title bar buttons or square corners, restart it.

With "Every native title bar" the mod also loads in console programs, so that
their console window can get a frame. A build or a script which starts many short
console programs pays for that every time. "Only plain windows" keeps the mod out
of them.

## Games

"Also games" is off by default. The XP window metrics reach every game which runs
in a window, also Unity ones, because "Real sizes" changes them for the whole
session. Nothing is loaded into the game for that.

The XP *frame* needs the mod inside the game, and Windhawk stays out of well-known
game folders (Steam, Epic, GOG Galaxy and others). To allow a game, go to
Windhawk > Settings > Advanced settings > More advanced settings and add its
folder to the **Process inclusion list**, for example
`*\steamapps\common\My Game\*`.

**Only do this for games you play offline.** Anti-cheat software can block or ban
you for any code which is loaded into its game. This mod leaves games in which it
finds one (Easy Anti-Cheat, BattlEye and others, and Valve's online games), but
by then Windhawk itself is already in the process. For the same reason, don't turn
off "Exclude well-known games", which opens all of them.

In games, the mod only changes the title bar, not the controls. They aren't told that DWM is off, and
full screen and borderless modes are left alone.

## If an app misbehaves

Add it to the blacklist. If only its buttons or lists look wrong, that helps too, or
turn off "Inside windows" for all apps. Apps other than games are told that DWM is off,
which a few media players don't expect. To stop that for all apps, set "Which windows" to
"Only plain windows". If an app crashes within 10 seconds of the mod loading in
it, safe mode skips that app from then on. A program which is only closed hard,
from Task Manager or by the program that started it, isn't counted. To clear the
safe mode records, change "Reset safe mode records" to any other number.

## Relation to other mods

The frames overlap three mods which some users already have:

* **Basic Themer** sets the same non-DWM frames, but from `dwm.exe`.
* **DWM Unextend Frames** tells apps that DWM is off, which this mod does itself
  with "Every native title bar".
* **Fix Basic Caption Text** fixes the caption text of the stock basic frame.

This mod draws the frames from inside each app instead, and adds the Luna10 and
Classic frames, the XP controls, the metrics and the colors. Use it instead of
them rather than together with them: two mods setting the frame of the same
window fight over it.

## Not included

* The taskbar and the Start menu.
* The exact XP bitmaps. Controls are drawn by code, close to the original.
* Store apps, and apps which draw their own title bar instead of using the one
  from Windows (browsers, Office, Electron apps).
* Sandboxed programs, and crash reports of Windows itself.
* The UAC prompt and the sign-in screen. `consent.exe` and `LogonUI.exe` are
  critical system processes, where a crash or a hang of the mod would break UAC
  or signing in, and on Windows 10 most of that UI has no classic title bar
  anyway.
* The Media Center button in the volume flyout. It would need code inside shell
  processes, which this mod avoids by design.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- frameStyle: luna10
  $name: Frame style
  $options:
  - luna10: Luna10 Blue
  - olive: Luna10 Olive Green
  - silver: Luna10 Silver
  - classic: Classic (square, bevelled)
  - stock: Don't repaint, use the stock Windows basic frame
- roundCorners: true
  $name: Rounded top corners
  $description: >-
    Not used by Classic, which always has sharp corners. Restart an app for a
    change of this to take effect in it.
- windows: every
  $name: Which windows
  $description: >-
    "Every native title bar" also covers Open and Save dialogs, wizards, Ribbon
    apps, console windows and windows of console programs. For that, apps are
    told that DWM is off.
  $options:
  - every: Every native title bar
  - standard: Only plain windows (most compatible)
- contents: controls
  $name: Inside windows
  $description: >-
    XP buttons, scroll bars, tabs, menus and other standard controls. With colors,
    all programs also get XP's beige window color and blue selection, for this
    sign-in only.
  $options:
  - full: XP controls and system colors
  - controls: XP controls, keep the colors of Windows
  - "off": Keep the controls of Windows
- includeExplorer: false
  $name: Also File Explorer
  $description: >-
    Loads the mod in explorer.exe, for folder windows and shell dialogs. Off by
    default, because a problem there would restart the taskbar and desktop.
- includeGames: false
  $name: Also games
  $description: >-
    XP frames for games which run in a window. Games in Steam and other well-known
    folders also need a Windhawk setting, see the mod details. Games with
    anti-cheat are always left alone. Window metrics don't depend on this.
- disableAnimations: false
  $name: Disable animations
  $description: Disable DWM open, close and minimize animations on affected windows
- metricsMode: session
  $name: Window metrics
  $options:
  - session: Real sizes, for this sign-in only (recommended)
  - hooks: API hooks only, frames keep their real size
  - "off": Off
- metricsPreset: auto
  $name: Metrics preset
  $description: >-
    Classic always uses the Classic values: title bar 18, border 1, scroll
    bars 16, menu bar 18, small title bar 15 high and 12 wide, Tahoma 8 pt
    (bold in title bars). Custom values are the only way to differ.
  $options:
  - auto: Match the frame style
  - luna: Windows XP default
  - classic: Windows Classic
  - custom: Custom values (below)
- metricsFonts: true
  $name: Use XP fonts
  $description: Trebuchet MS for title bars, Tahoma for menus, status bars and message boxes
- metricsExtras: true
  $name: Use XP icon spacing and no minimize animation
  $description: >-
    Desktop icon spacing 75, Tahoma icon labels, and no minimize and maximize
    animation. Only with real sizes.
- customMetrics:
  - captionHeight: 25
    $name: Title bar height
  - captionWidth: 25
    $name: Title bar button width (only reported to apps, real buttons follow the height)
  - smallCaptionHeight: 17
    $name: Small title bar height
  - smallCaptionWidth: 17
    $name: Small title bar button width
  - scrollBarSize: 17
    $name: Scroll bar size
  - menuHeight: 19
    $name: Menu bar height
  - borderWidth: 1
    $name: Border width
  - paddedBorder: 0
    $name: Extra border padding (Windows 10 uses 4)
  $name: Custom metrics
  $description: Pixels at 100% scaling. Used only with the Custom preset.
- whitelistMode: false
  $name: Whitelist mode
  $description: Only affect the processes in the whitelist
- blacklist: [""]
  $name: Blacklist
  $description: Processes to skip. A file name (app.exe) or a full path. The * and ? wildcards are supported.
- whitelist: [""]
  $name: Whitelist
  $description: Processes to affect in whitelist mode. Same format as the blacklist.
- safeMode: true
  $name: Safe mode
  $description: Stop loading in a program after it crashes within 10 seconds of the mod loading. A program which is only closed hard isn't counted.
- crashLimit: 2
  $name: Failures before safe mode
  $description: How many failed starts in a row are needed (1 to 10)
- safeModeReset: 0
  $name: Reset safe mode records
  $description: Change this to any other number to clear all safe mode records
*/
// ==/WindhawkModSettings==

// -----------------------------------------------------------------------------
// How it works
// -----------------------------------------------------------------------------
//
// The same DLL plays one of two roles, chosen in Wh_ModInit:
//
//  1. APP ROLE, in ordinary desktop programs.
//     - Asks DWM to stop drawing the frame of each window which has a native
//       caption (DWMWA_NCRENDERING_POLICY). uxtheme.dll then paints the frame in
//       process, as Windows 7 did with the Basic theme.
//     - Repaints that frame by hooking the exported DrawThemeBackground(Ex) and
//       DrawThemeTextEx for the "WINDOW" theme class. GetThemePartSize is hooked
//       to make the buttons square. Hit testing, button tracking, layout and
//       buffering all stay in Windows' own code. No window is subclassed.
//     - Repaints the common controls and menus through the same hooks. comctl32.dll
//       and uxtheme.dll draw them, and native scroll bars, with these exports.
//
//  2. METRICS HOST ROLE, in a dedicated windhawk.exe process.
//     - Applies the XP metrics with SPI_SETNONCLIENTMETRICS, without
//       SPIF_UPDATEINIFILE, so nothing is saved to the user profile. The icon
//       spacing, icon font and minimize animation are handled in the same way, and
//       so are XP's system colors, with SetSysColors.
//
// Why spoofing GetSystemMetrics alone isn't the default: the kernel computes the
// real frame (WM_NCCALCSIZE in win32k) from its own metrics and never asks the
// user mode API. Hooks change what an app is told, not what it gets.
//
// The uxtheme behavior relied on here was checked against uxtheme.dll
// 10.0.19041.5794 with public symbols: CThemeWnd::NcPaint and NcPaintCaption
// paint every frame part through these exports. For controls it was comctl32.dll
// 6.10 of the same Windows version: DrawScrollBar, CCDrawNonClientTheme and others.

#include <windows.h>

#include <dwmapi.h>
#include <sddl.h>
#include <shellapi.h>
#include <uxtheme.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <cwctype>
#include <span>
#include <string>
#include <type_traits>
#include <vector>

////////////////////////////////////////////////////////////////////////////////
// Settings
////////////////////////////////////////////////////////////////////////////////

enum class Scheme { kLuna10, kOlive, kSilver, kClassic, kStock };
enum class MetricsMode { kSession, kHooks, kOff };
enum class Contents { kFull, kControls, kOff };

// Pixels at 96 DPI, named after the NONCLIENTMETRICS fields.
struct MetricsPreset {
    int borderWidth;
    int scrollWidth, scrollHeight;
    int captionWidth, captionHeight;
    int smCaptionWidth, smCaptionHeight;
    int menuWidth, menuHeight;
    int paddedBorderWidth;
    PCWSTR captionFont;
    int captionFontPoints;
};

// The Windows XP metrics, as in "Control Panel\\Desktop\\WindowMetrics". One pixel
// is 15 twips there, with a minus sign:
//   BorderWidth -15, ScrollWidth/Height -255, CaptionWidth/Height -375,
//   SmCaptionWidth/Height -255, MenuWidth/Height -285, PaddedBorderWidth 0.
// The fonts are Trebuchet MS (height -13, bold) and Tahoma (height -11).
constexpr MetricsPreset kPresetLuna = {
    1, 17, 17, 25, 25, 17, 17, 19, 19, 0, L"Trebuchet MS", 10};
// Windows Classic, from the same place: CaptionWidth/Height -270, MenuWidth/Height
// -270, ScrollWidth/Height -240, SmCaptionWidth -180, SmCaptionHeight -225.
constexpr MetricsPreset kPresetClassic = {
    1, 16, 16, 18, 18, 12, 15, 18, 18, 0, L"Tahoma", 8};

// IconSpacing and IconVerticalSpacing, -1125 twips.
constexpr int kIconSpacing = 75;

struct Settings {
    Scheme scheme = Scheme::kLuna10;
    bool roundedCorners = true;
    bool everyWindow = true;
    Contents contents = Contents::kControls;
    bool includeExplorer = false;
    bool includeGames = false;
    bool disableAnimations = false;
    MetricsMode metricsMode = MetricsMode::kSession;
    MetricsPreset metrics = kPresetLuna;
    bool metricsFonts = true;
    bool metricsExtras = true;
    bool whitelistMode = false;
    std::vector<std::wstring> blacklist;
    std::vector<std::wstring> whitelist;
    bool safeMode = true;
    int crashLimit = 2;
    int safeModeReset = 0;
};

// In the app role this is written only by Wh_ModInit, before any hook is active.
// A settings change reloads the mod, so hooks can read it without locking. In
// the metrics host only the host thread touches it.
Settings g_settings;

// Wh_GetStringSetting returns an empty string, never NULL.
std::wstring GetStringSettingCopy(PCWSTR name, int index = 0) {
    PCWSTR value = Wh_GetStringSetting(name, index);
    std::wstring copy = value;
    Wh_FreeStringSetting(value);
    return copy;
}

std::vector<std::wstring> GetListSetting(PCWSTR nameFormat) {
    std::vector<std::wstring> list;
    // The bound only guards against a broken settings store.
    for (int i = 0; i < 1000; i++) {
        std::wstring item = GetStringSettingCopy(nameFormat, i);
        if (item.empty()) {
            break;
        }

        WCHAR expanded[1024];
        DWORD length = ExpandEnvironmentStringsW(item.c_str(), expanded,
                                                 ARRAYSIZE(expanded));
        if (length > 0 && length <= ARRAYSIZE(expanded)) {
            item = expanded;
        }
        list.push_back(std::move(item));
    }
    return list;
}

void LoadSettings() {
    Settings s;

    std::wstring scheme = GetStringSettingCopy(L"frameStyle");
    s.scheme = scheme == L"olive"     ? Scheme::kOlive
               : scheme == L"silver"  ? Scheme::kSilver
               : scheme == L"classic" ? Scheme::kClassic
               : scheme == L"stock"   ? Scheme::kStock
                                      : Scheme::kLuna10;
    s.roundedCorners = Wh_GetIntSetting(L"roundCorners") != 0;
    s.everyWindow = GetStringSettingCopy(L"windows") != L"standard";
    std::wstring contents = GetStringSettingCopy(L"contents");
    s.contents = s.scheme == Scheme::kStock || contents == L"off"
                     ? Contents::kOff
                 : contents == L"controls" ? Contents::kControls
                                           : Contents::kFull;
    s.includeExplorer = Wh_GetIntSetting(L"includeExplorer") != 0;
    s.includeGames = Wh_GetIntSetting(L"includeGames") != 0;
    s.disableAnimations = Wh_GetIntSetting(L"disableAnimations") != 0;

    std::wstring mode = GetStringSettingCopy(L"metricsMode");
    s.metricsMode = mode == L"hooks" ? MetricsMode::kHooks
                    : mode == L"off" ? MetricsMode::kOff
                                     : MetricsMode::kSession;

    std::wstring preset = GetStringSettingCopy(L"metricsPreset");
    // Classic has its own numbers: an 18 high title bar and menu bar, 16
    // scroll bars, a small title bar 15 high and 12 wide, a 1 wide border
    // and Tahoma 8 pt. The style decides them, so a preset left over from
    // an older setting can't give a Classic frame a 25 high Luna title bar
    // with Trebuchet MS. Only custom values are allowed to differ.
    if (preset == L"classic" || s.scheme == Scheme::kClassic) {
        s.metrics = kPresetClassic;
    }
    if (preset == L"custom") {
        // Clamped, so that a typo can't make windows unusable.
        auto get = [](PCWSTR name, int min, int max) {
            return std::clamp(Wh_GetIntSetting(name), min, max);
        };
        s.metrics.captionHeight = get(L"customMetrics.captionHeight", 14, 64);
        s.metrics.captionWidth = get(L"customMetrics.captionWidth", 12, 64);
        s.metrics.smCaptionHeight =
            get(L"customMetrics.smallCaptionHeight", 12, 48);
        s.metrics.smCaptionWidth =
            get(L"customMetrics.smallCaptionWidth", 10, 48);
        s.metrics.scrollWidth = s.metrics.scrollHeight =
            get(L"customMetrics.scrollBarSize", 8, 48);
        s.metrics.menuHeight = get(L"customMetrics.menuHeight", 14, 48);
        s.metrics.borderWidth = get(L"customMetrics.borderWidth", 1, 16);
        s.metrics.paddedBorderWidth = get(L"customMetrics.paddedBorder", 0, 16);
    }
    s.metricsFonts = Wh_GetIntSetting(L"metricsFonts") != 0;
    s.metricsExtras = Wh_GetIntSetting(L"metricsExtras") != 0;

    s.whitelistMode = Wh_GetIntSetting(L"whitelistMode") != 0;
    s.blacklist = GetListSetting(L"blacklist[%d]");
    s.whitelist = GetListSetting(L"whitelist[%d]");

    s.safeMode = Wh_GetIntSetting(L"safeMode") != 0;
    s.crashLimit = std::clamp(Wh_GetIntSetting(L"crashLimit"), 1, 10);
    s.safeModeReset = Wh_GetIntSetting(L"safeModeReset");

    g_settings = std::move(s);
}

////////////////////////////////////////////////////////////////////////////////
// Process checks
////////////////////////////////////////////////////////////////////////////////

// Full path and file name of the current executable, filled by Wh_ModInit.
WCHAR g_exePath[1024];
PCWSTR g_exeName = L"";

bool InitExePath() {
    DWORD length =
        GetModuleFileNameW(nullptr, g_exePath, ARRAYSIZE(g_exePath));
    if (!length || length >= ARRAYSIZE(g_exePath)) {
        return false;
    }
    PCWSTR slash = wcsrchr(g_exePath, L'\\');
    g_exeName = slash ? slash + 1 : g_exePath;
    return true;
}

// Case-insensitive match with * and ?. Iterative, so no input can blow the
// stack.
bool WildcardMatch(PCWSTR text, PCWSTR pattern) {
    auto lower = [](WCHAR c) {
        return static_cast<WCHAR>(reinterpret_cast<ULONG_PTR>(
            CharLowerW(reinterpret_cast<PWSTR>(static_cast<ULONG_PTR>(c)))));
    };
    PCWSTR star = nullptr;
    PCWSTR retry = nullptr;
    while (*text) {
        if (*pattern == L'*') {
            star = ++pattern;
            retry = text;
        } else if (*pattern == L'?' || lower(*pattern) == lower(*text)) {
            pattern++;
            text++;
        } else if (star) {
            pattern = star;
            text = ++retry;
        } else {
            return false;
        }
    }
    while (*pattern == L'*') {
        pattern++;
    }
    return !*pattern;
}

bool IsExeInList(const std::vector<std::wstring>& list) {
    for (const auto& item : list) {
        bool isPath = item.find(L'\\') != item.npos;
        if (WildcardMatch(isPath ? g_exePath : g_exeName, item.c_str())) {
            return true;
        }
    }
    return false;
}

bool IsExeName(std::initializer_list<PCWSTR> names) {
    for (PCWSTR name : names) {
        if (_wcsicmp(g_exeName, name) == 0) {
            return true;
        }
    }
    return false;
}

// Refused in code as well as in the metadata: with Windhawk's "custom process
// inclusion list only" option the @exclude lines above are ignored.
bool IsNeverTouchedProcess() {
    return IsExeName({
        L"dwm.exe",
        L"csrss.exe",
        L"winlogon.exe",
        L"wininit.exe",
        L"services.exe",
        L"lsass.exe",
        L"svchost.exe",
        L"fontdrvhost.exe",
        L"sihost.exe",
        L"ctfmon.exe",
        L"taskhostw.exe",
        L"RuntimeBroker.exe",
        L"ApplicationFrameHost.exe",
        L"ShellExperienceHost.exe",
        L"StartMenuExperienceHost.exe",
        L"SearchApp.exe",
        L"SearchUI.exe",
        L"SystemSettings.exe",
        L"TextInputHost.exe",
        L"LockApp.exe",
        L"WerFault.exe",
    });
}

// explorer.exe is only used on request. Without that, Wh_ModInit leaves it before
// anything is hooked.
bool g_isExplorer;

// Games get their frame in the most careful way: see TakesOverComposition.
bool g_isGame;

bool PathExists(const std::wstring& path) {
    return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
}

// By location and by the files next to the program, so it's known before the game
// has loaded anything. A wrong "yes" is harmless.
bool IsGame() {
    for (PCWSTR pattern : {
             L"*\\steamapps\\common\\*",
             L"?:\\Program Files*\\Epic Games\\*",
             L"?:\\Program Files*\\EA Games\\*",
             L"?:\\Program Files*\\GOG Galaxy\\Games\\*",
             L"?:\\Program Files*\\Ubisoft\\*",
             L"?:\\Program Files*\\Rockstar Games\\*",
             L"?:\\Epic Games\\*",
             L"?:\\GOG Games\\*",
             L"?:\\Games\\*",
             L"?:\\XboxGames\\*",
             L"*-Win64-Shipping.exe",  // Unreal Engine.
             L"*-Win32-Shipping.exe",
         }) {
        if (WildcardMatch(g_exePath, pattern)) {
            return true;
        }
    }

    // With the trailing backslash.
    std::wstring folder(g_exePath, g_exeName - g_exePath);
    if (PathExists(folder + L"UnityPlayer.dll") ||
        PathExists(folder + L"steam_api64.dll") ||
        PathExists(folder + L"steam_api.dll")) {
        return true;
    }
    // Every Unity game has its data in "<name>_Data". Before Unity 2017.2 there's
    // no UnityPlayer.dll.
    std::wstring data(g_exePath);
    size_t dot = data.find_last_of(L'.');
    if (dot == data.npos || dot < folder.size()) {
        return false;
    }
    data.resize(dot);
    data += L"_Data\\";
    return PathExists(data + L"globalgamemanagers") ||
           PathExists(data + L"data.unity3d") || PathExists(data + L"mainData");
}

// Whether the game comes with an anti-cheat system. Those can treat any loaded code
// as a cheat. The game's folder and up to three above are checked, because Unreal
// games start from "<game>\\Binaries\\Win64".
bool HasAntiCheat() {
    if (IsExeName({L"cs2.exe", L"csgo.exe", L"dota2.exe", L"hl.exe", L"hl2.exe",
                   L"tf.exe", L"tf_win64.exe", L"left4dead.exe",
                   L"left4dead2.exe", L"gmod.exe"}) ||
        WildcardMatch(g_exePath, L"*\\Riot Games\\*") ||
        WildcardMatch(g_exePath, L"*\\Riot Vanguard\\*") ||
        WildcardMatch(g_exePath, L"*\\World of Warcraft\\*") ||
        WildcardMatch(g_exeName, L"*_BE.exe") ||
        WildcardMatch(g_exeName, L"*_EAC.exe")) {
        return true;
    }

    std::wstring folder(g_exePath, g_exeName - g_exePath);
    for (int level = 0; level < 4 && folder.size() > 3; level++) {
        for (PCWSTR name : {L"EasyAntiCheat", L"EasyAntiCheat_EOS", L"BattlEye",
                            L"start_protected_game.exe", L"AntiCheatExpert",
                            L"EAAntiCheat.GameServiceLauncher.exe", L"GameGuard",
                            L"XIGNCODE", L"HShield"}) {
            if (PathExists(folder + name)) {
                return true;
            }
        }
        // One folder up, but never into a folder which holds many games.
        folder.pop_back();
        size_t slash = folder.find_last_of(L'\\');
        if (slash == folder.npos) {
            break;
        }
        folder.resize(slash + 1);
        for (PCWSTR shared : {L"*\\common\\", L"*\\Games\\", L"*\\Epic Games\\",
                              L"*\\EA Games\\", L"*\\GOG Games\\",
                              L"*\\XboxGames\\", L"*\\Program Files\\",
                              L"*\\Program Files (x86)\\"}) {
            if (WildcardMatch(folder.c_str(), shared)) {
                return false;
            }
        }
    }
    return false;
}

bool IsGuiExecutable() {
    auto base = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
    if (!base) {
        return false;
    }
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return dos->e_magic == IMAGE_DOS_SIGNATURE &&
           nt->Signature == IMAGE_NT_SIGNATURE &&
           nt->OptionalHeader.Subsystem == IMAGE_SUBSYSTEM_WINDOWS_GUI;
}

// Browser renderers, Store apps and other sandboxes. They have no classic
// frames, and can't write the safe mode files.
bool IsSandboxedProcess() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return true;
    }

    bool sandboxed = false;
    DWORD isAppContainer = 0;
    DWORD size;
    if (GetTokenInformation(token, TokenIsAppContainer, &isAppContainer,
                            sizeof(isAppContainer), &size) &&
        isAppContainer) {
        sandboxed = true;
    }

    alignas(TOKEN_MANDATORY_LABEL)
        BYTE buffer[sizeof(TOKEN_MANDATORY_LABEL) + SECURITY_MAX_SID_SIZE];
    if (!sandboxed && GetTokenInformation(token, TokenIntegrityLevel, buffer,
                                          sizeof(buffer), &size)) {
        PSID sid = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(buffer)->Label.Sid;
        DWORD level =
            *GetSidSubAuthority(sid, *GetSidSubAuthorityCount(sid) - 1);
        sandboxed = level < SECURITY_MANDATORY_MEDIUM_RID;
    }

    CloseHandle(token);
    return sandboxed;
}

////////////////////////////////////////////////////////////////////////////////
// Hook lifetime
////////////////////////////////////////////////////////////////////////////////

// Set before hooks are removed. From then on hooks only forward.
std::atomic<bool> g_unloading;

// Threads currently inside a hook. A hook can stay on the stack for a long time,
// for example CreateWindowEx when the app shows a message box from WM_CREATE.
// Unloading the DLL under such a thread would crash the process.
std::atomic<int> g_activeHooks;

struct HookScope {
    HookScope() { g_activeHooks++; }
    ~HookScope() { g_activeHooks--; }
    HookScope(const HookScope&) = delete;
    HookScope& operator=(const HookScope&) = delete;
};

// Extra work in a hook must not change the error code the app sees.
struct KeepLastError {
    DWORD error = GetLastError();
    ~KeepLastError() { SetLastError(error); }
};

// A bounded wait only: the mod must be unloadable when Wh_ModUninit returns, so
// pinning the DLL here is not an option. The known case this waits for is a
// thread inside CreateWindowExW_Hook while WM_CREATE shows a modal dialog, which
// every mod that hooks CreateWindowExW has.
void WaitForActiveHooks() {
    for (int i = 0; i < 100 && g_activeHooks > 0; i++) {
        Sleep(50);
    }
    if (g_activeHooks > 0) {
        Wh_Log(L"%d hook call(s) still running at unload", g_activeHooks.load());
    }
}

template <typename T>
bool SetHook(T target, T hook, T* original, PCWSTR name) {
    if (!target) {
        Wh_Log(L"%s not found", name);
        return false;
    }
    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(target),
                            reinterpret_cast<void*>(hook),
                            reinterpret_cast<void**>(original))) {
        Wh_Log(L"Can't hook %s", name);
        return false;
    }
    return true;
}

template <typename T>
T GetProc(HMODULE module, PCSTR name) {
    return module ? reinterpret_cast<T>(
                        reinterpret_cast<void*>(GetProcAddress(module, name)))
                  : nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Safe mode
////////////////////////////////////////////////////////////////////////////////
//
// While the mod is new in a process, a flag file exists in the mod's storage
// folder and this process keeps it open. It's deleted when the process survives
// 10 seconds, exits normally, or the mod is unloaded. A process which dies any
// other way leaves the file behind, but Windows closes the handle.
//
// So on the next start, a flag which can be opened exclusively belongs to a dead
// process. That needs no process IDs, and is correct with several copies of a
// program running. The failure count is kept in a small record file per program.
//
// A crashed process can stay in memory for a while, behind an error dialog or a
// crash reporter, with its other threads still running. To keep it from being
// counted as a survivor, unhandled exceptions are noted when they happen and the
// flag can't be removed afterwards.
//
// The file also holds the last stage reached, which is logged on the next start.
// A process which is killed instead of crashing, from Task Manager, by a job
// object or by TerminateProcess, leaves a flag without the crash marker, and is
// not counted: only the marker makes a stale flag a failure.

namespace SafeMode {

constexpr DWORD kWatchMs = 10 * 1000;

struct Record {
    DWORD magic;
    int reset;     // Value of the safeModeReset setting when written.
    int failures;  // Failures in a row.
};
constexpr DWORD kRecordMagic = 0x31425058;

WCHAR g_folder[MAX_PATH];
WCHAR g_key[96];
std::atomic<HANDLE> g_flag{INVALID_HANDLE_VALUE};
std::atomic<bool> g_crashing;
PTP_TIMER g_timer;

// "name_xxxxxxxx", with a hash of the path to tell apart programs which share a
// file name.
void BuildKey(PCWSTR role) {
    DWORD hash = 2166136261u;
    for (PCWSTR p = g_exePath; *p; p++) {
        hash = (hash ^ towlower(*p)) * 16777619u;
    }
    WCHAR name[48];
    lstrcpynW(name, *role ? role : g_exeName, ARRAYSIZE(name));
    _snwprintf_s(g_key, _TRUNCATE, L"%s_%08x", name, hash);
}

void RecordPath(WCHAR (&path)[MAX_PATH]) {
    _snwprintf_s(path, _TRUNCATE, L"%s\\record_%s.bin", g_folder, g_key);
}

int ReadFailures() {
    WCHAR path[MAX_PATH];
    RecordPath(path);
    HANDLE file = CreateFileW(path, GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    Record record{};
    DWORD read = 0;
    BOOL ok = ReadFile(file, &record, sizeof(record), &read, nullptr);
    CloseHandle(file);
    // Records made under another reset number don't count.
    return ok && read == sizeof(record) && record.magic == kRecordMagic &&
                   record.reset == g_settings.safeModeReset
               ? record.failures
               : 0;
}

void WriteFailures(int failures) {
    WCHAR path[MAX_PATH];
    RecordPath(path);
    if (failures <= 0) {
        DeleteFileW(path);
        return;
    }
    HANDLE file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                              CREATE_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Can't write the safe mode record: %u", GetLastError());
        return;
    }
    Record record{kRecordMagic, g_settings.safeModeReset, failures};
    DWORD written;
    WriteFile(file, &record, sizeof(record), &written, nullptr);
    CloseHandle(file);
}

constexpr WCHAR kCrashStage[] = L"Unhandled exception";

// Counts and deletes the flags left by dead copies of this program.
int CollectStaleFlags() {
    WCHAR pattern[MAX_PATH];
    _snwprintf_s(pattern, _TRUNCATE, L"%s\\run_%s_*.flag", g_folder, g_key);

    int stale = 0;
    WIN32_FIND_DATAW found;
    HANDLE find = FindFirstFileW(pattern, &found);
    if (find == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        WCHAR path[MAX_PATH];
        _snwprintf_s(path, _TRUNCATE, L"%s\\%s", g_folder, found.cFileName);
        // No sharing: fails while the owner is alive.
        HANDLE file = CreateFileW(path, GENERIC_READ | DELETE, 0, nullptr,
                                  OPEN_EXISTING, FILE_FLAG_DELETE_ON_CLOSE,
                                  nullptr);
        if (file == INVALID_HANDLE_VALUE) {
            continue;
        }
        WCHAR stage[64]{};
        DWORD read = 0;
        ReadFile(file, stage, sizeof(stage) - sizeof(WCHAR), &read, nullptr);
        CloseHandle(file);
        if (wcscmp(stage, kCrashStage) != 0) {
            Wh_Log(L"A previous %s was closed or killed. Last stage: %s",
                   g_exeName, stage);
            continue;
        }
        stale++;
        Wh_Log(L"A previous %s crashed. Last stage: %s", g_exeName, stage);
    } while (FindNextFileW(find, &found));
    FindClose(find);
    return stale;
}

// Records how far the mod got, for the log of the next start.
void Stage(PCWSTR text) {
    HANDLE flag = g_flag.load();
    if (flag == INVALID_HANDLE_VALUE) {
        return;
    }
    WCHAR stage[64]{};
    lstrcpynW(stage, text, ARRAYSIZE(stage));
    OVERLAPPED start{};
    DWORD written;
    WriteFile(flag, stage, sizeof(stage), &written, &start);
}

// Written over the stage by the unhandled exception hook, so that a flag left by
// a crash can be told apart from one left by a killed process.
void MarkCrash() {
    HANDLE flag = g_flag.load();
    if (flag == INVALID_HANDLE_VALUE) {
        return;
    }
    // A single write, in a process which is in an unknown state.
    WCHAR stage[64]{};
    lstrcpynW(stage, kCrashStage, ARRAYSIZE(stage));
    OVERLAPPED start{};
    DWORD written;
    WriteFile(flag, stage, sizeof(stage), &written, &start);
}

// Removes the flag. Also runs during process exit, where other threads are
// already gone and may have died holding the heap lock. That's why it makes only
// two plain system calls and allocates nothing.
bool ClearFlag() {
    if (g_crashing) {
        return false;
    }
    HANDLE flag = g_flag.exchange(INVALID_HANDLE_VALUE);
    if (flag == INVALID_HANDLE_VALUE) {
        return false;
    }
    FILE_DISPOSITION_INFO info{TRUE};
    SetFileInformationByHandle(flag, FileDispositionInfo, &info, sizeof(info));
    CloseHandle(flag);
    return true;
}

void CALLBACK OnSurvived(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
    if (ClearFlag()) {
        Wh_Log(L"%s is stable", g_exeName);
        WriteFailures(0);
    }
}

// Returns false if the mod should stay out of this process.
bool Enter(PCWSTR role, int crashLimit) {
    if (!g_settings.safeMode) {
        return true;
    }

    size_t length = Wh_GetModStoragePath(g_folder, ARRAYSIZE(g_folder));
    if (!length || length > MAX_PATH - 160) {
        Wh_Log(L"No storage folder, continuing without safe mode");
        return true;
    }
    BuildKey(role);

    int failures = ReadFailures();
    if (int stale = CollectStaleFlags()) {
        failures += stale;
        WriteFailures(failures);
    }
    if (failures >= crashLimit) {
        Wh_Log(L"SAFE MODE: skipping %s after %d failed start(s). Change the "
               L"\"Reset safe mode records\" setting to try again.",
               g_exeName, failures);
        return false;
    }

    WCHAR path[MAX_PATH];
    _snwprintf_s(path, _TRUNCATE, L"%s\\run_%s_%u.flag", g_folder, g_key,
                 GetCurrentProcessId());
    HANDLE flag = CreateFileW(
        path, GENERIC_WRITE | DELETE,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (flag == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Can't create the safe mode flag: %u", GetLastError());
        return true;
    }
    g_flag = flag;
    Stage(L"Init");

    g_timer = CreateThreadpoolTimer(OnSurvived, nullptr, nullptr);
    if (g_timer) {
        ULARGE_INTEGER due;
        due.QuadPart = static_cast<ULONGLONG>(
            -static_cast<LONGLONG>(kWatchMs) * 10000);
        FILETIME dueTime{due.LowPart, due.HighPart};
        SetThreadpoolTimer(g_timer, &dueTime, 0, 1000);
    } else {
        // Without the timer a later crash would be counted as an early one.
        ClearFlag();
    }
    return true;
}

using UnhandledExceptionFilter_t = LONG(WINAPI*)(EXCEPTION_POINTERS*);
UnhandledExceptionFilter_t UnhandledExceptionFilter_Original;
LONG WINAPI UnhandledExceptionFilter_Hook(EXCEPTION_POINTERS* info) {
    HookScope scope;
    // Nothing but a flag and the marker: the process is in an unknown state.
    g_crashing = true;
    MarkCrash();
    LONG result = UnhandledExceptionFilter_Original(info);
    if (result == EXCEPTION_CONTINUE_EXECUTION) {
        g_crashing = false;  // The program repaired the problem.
    }
    return result;
}

void HookCrashes(bool pending) {
    if (pending || g_flag.load() != INVALID_HANDLE_VALUE) {
        SetHook(GetProc<UnhandledExceptionFilter_t>(
                    GetModuleHandleW(L"kernelbase.dll"),
                    "UnhandledExceptionFilter"),
                UnhandledExceptionFilter_Hook,
                &UnhandledExceptionFilter_Original,
                L"UnhandledExceptionFilter");
    }
}

// Must run before the DLL can be unloaded: the timer callback is in this DLL.
void Leave() {
    if (g_timer) {
        SetThreadpoolTimer(g_timer, nullptr, 0, 0);
        WaitForThreadpoolTimerCallbacks(g_timer, TRUE);
        CloseThreadpoolTimer(g_timer);
        g_timer = nullptr;
    }
    ClearFlag();
}

// Windhawk doesn't call Wh_ModUninit when a process exits, but static destructors
// do run on a normal exit. They don't run on a crash, which is the difference
// that matters here.
struct ExitGuard {
    ~ExitGuard() { ClearFlag(); }
} g_exitGuard;

}  // namespace SafeMode

////////////////////////////////////////////////////////////////////////////////
// Frame painting
////////////////////////////////////////////////////////////////////////////////
//
// Plain GDI and arithmetic: no bitmaps, no files, no allocations that outlive a
// call. Every function returns false when it can't do the job, and the caller
// then lets Windows paint the part.

// The frame that Windows really uses, also in the "API hooks only" mode.
int RealMetric(int index, UINT dpi);
UINT RealSystemDpi();

namespace Paint {

// Parts of the "WINDOW" theme class (vsstyle.h).
enum Part {
    kCaption = 1,
    kSmallCaption,
    kMinCaption,
    kSmallMinCaption,
    kMaxCaption,
    kSmallMaxCaption,
    kFrameLeft,
    kFrameRight,
    kFrameBottom,
    kSmallFrameLeft,
    kSmallFrameRight,
    kSmallFrameBottom,
    kSysButton,
    kMdiSysButton,
    kMinButton,
    kMdiMinButton,
    kMaxButton,
    kCloseButton,
    kSmallCloseButton,
    kMdiCloseButton,
    kRestoreButton,
    kMdiRestoreButton,
    kHelpButton,
    kMdiHelpButton,
};

struct Color {
    float r, g, b;
};

constexpr Color Hex(unsigned rgb) {
    return {static_cast<float>((rgb >> 16) & 255),
            static_cast<float>((rgb >> 8) & 255),
            static_cast<float>(rgb & 255)};
}

constexpr Color Mix(Color a, Color b, float t) {
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t,
            a.b + (b.b - a.b) * t};
}

COLORREF ToColorRef(Color c) {
    return RGB(static_cast<BYTE>(c.r + 0.5f), static_cast<BYTE>(c.g + 0.5f),
               static_cast<BYTE>(c.b + 0.5f));
}

// The text colors, and what Classic needs. The Luna10 styles have their own code below.
struct FrameColors {
    Color top{}, base{};  // The two ends of Classic's title bar.
    Color border{};
    Color text{}, textShadow{};
};

struct Palette {
    FrameColors active, inactive;
};

constexpr Color kWhite = {255, 255, 255};

constexpr Palette kPaletteBlue = {
    .active = {.text = Hex(0xFFFFFF), .textShadow = Hex(0x000262)},
    .inactive = {.text = Hex(0xD8E4F8)}};
constexpr Palette kPaletteOlive = {
    .active = {.text = Hex(0xFFFFFF), .textShadow = Hex(0x41400A)},
    .inactive = {.text = Hex(0xFFFFFF)}};
constexpr Palette kPaletteSilver = {
    .active = {.text = Hex(0x0E1010)},
    .inactive = {.text = Hex(0xA2A1A1)}};
constexpr Palette kPaletteClassic = {
    .active = {.top = Hex(0x0A246A),
               .base = Hex(0xA6CAF0),
               .border = Hex(0xD4D0C8),
               .text = Hex(0xFFFFFF)},
    .inactive = {.top = Hex(0x808080),
                 .base = Hex(0xC0C0C0),
                 .border = Hex(0xD4D0C8),
                 .text = Hex(0xD4D0C8)}};

const Palette& GetPalette() {
    switch (g_settings.scheme) {
        case Scheme::kOlive:
            return kPaletteOlive;
        case Scheme::kSilver:
            return kPaletteSilver;
        case Scheme::kClassic:
            return kPaletteClassic;
        default:
            return kPaletteBlue;
    }
}

bool IsCaptionPart(int part) {
    return part >= kCaption && part <= kSmallMaxCaption;
}

// The caption icon (kSysButton) isn't here, Windows draws the window's own icon.
bool IsPaintedPart(int part) {
    return part >= kCaption && part <= kMdiHelpButton && part != kSysButton &&
           part != kMdiSysButton;
}

// Restores clipping, brush color and everything else in the DC.
class DcState {
   public:
    explicit DcState(HDC dc) : dc_(dc), id_(SaveDC(dc)) {}
    ~DcState() {
        if (id_) {
            RestoreDC(dc_, id_);
        }
    }
    DcState(const DcState&) = delete;
    DcState& operator=(const DcState&) = delete;
    explicit operator bool() const { return id_ != 0; }

   private:
    HDC dc_;
    int id_;
};

// The stock DC brush, so nothing is allocated and nothing can leak.
void Fill(HDC dc, int left, int top, int right, int bottom, Color color) {
    if (left >= right || top >= bottom) {
        return;
    }
    RECT rect{left, top, right, bottom};
    SetDCBrushColor(dc, ToColorRef(color));
    FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
}

int CornerRadius(int captionHeight) {
    return std::clamp(MulDiv(captionHeight, 7, 30), 3, 24);
}

// How far the rounded outline is from the side of the caption at row y.
int CornerInset(int captionHeight, int y) {
    // The exact Luna shape at 100% scaling. A computed circle is slightly off.
    constexpr int kLunaInsets[] = {5, 3, 2, 1, 1};
    if (captionHeight >= 28 && captionHeight <= 33) {
        return y < static_cast<int>(ARRAYSIZE(kLunaInsets)) ? kLunaInsets[y] : 0;
    }

    int radius = CornerRadius(captionHeight);
    if (y >= radius) {
        return 0;
    }
    float dy = radius - y - 0.5f;
    return static_cast<int>(
        std::ceil(radius - std::sqrt(radius * radius - dy * dy) - 0.5f));
}

// Where a point of a caption button is in the caption, from 0 (top) to 1. Windows
// centers the button in the caption, below the 4 pixel frame.
//
// Hovering can repaint a button alone. If its corners were blended with what's on
// the screen, they'd get brighter each time, so the background is computed.
float ButtonRowInCaption(int part, int y, int height) {
    float unit = height / (part == kSmallCloseButton ? 13.0f : 21.0f);
    return (6 * unit + y + 0.5f) / (height + 8 * unit + 1);
}

bool IsMdiButton(int part) {
    return part == kMdiMinButton || part == kMdiRestoreButton ||
           part == kMdiCloseButton || part == kMdiHelpButton;
}

// Calls shade(x, y, color) for each pixel of rc, with x and y relative to it.
// color comes in with what's already on the screen, so shapes can blend into it.
template <typename Shade>
bool PaintPixels(HDC dc, const RECT& rc, Shade shade) {
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width <= 0 || height <= 0 || width > 512 || height > 512) {
        return false;
    }

    HDC memory = CreateCompatibleDC(dc);
    if (!memory) {
        return false;
    }
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(memory, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (bitmap && bits) {
        HGDIOBJ old = SelectObject(memory, bitmap);
        if (BitBlt(memory, 0, 0, width, height, dc, rc.left, rc.top, SRCCOPY)) {
            GdiFlush();
            auto pixel = static_cast<RGBQUAD*>(bits);
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++, pixel++) {
                    Color color{static_cast<float>(pixel->rgbRed),
                                static_cast<float>(pixel->rgbGreen),
                                static_cast<float>(pixel->rgbBlue)};
                    shade(x, y, color);
                    auto byte = [](float value) {
                        return static_cast<BYTE>(
                            std::clamp(value, 0.0f, 255.0f) + 0.5f);
                    };
                    *pixel = {byte(color.b), byte(color.g), byte(color.r), 255};
                }
            }
            ok = BitBlt(dc, rc.left, rc.top, width, height, memory, 0, 0,
                        SRCCOPY);
        }
        SelectObject(memory, old);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    DeleteDC(memory);
    return ok;
}

// Distance helpers for the anti-aliased buttons. Negative is inside.
float BoxDistance(float x, float y, float halfW, float halfH, float radius) {
    float dx = std::fabs(x) - halfW + radius;
    float dy = std::fabs(y) - halfH + radius;
    float ox = std::max(dx, 0.0f);
    float oy = std::max(dy, 0.0f);
    return std::sqrt(ox * ox + oy * oy) + std::min(std::max(dx, dy), 0.0f) -
           radius;
}

float LineDistance(float x, float y, float x1, float y1, float x2, float y2) {
    float vx = x2 - x1;
    float vy = y2 - y1;
    float t = std::clamp(
        ((x - x1) * vx + (y - y1) * vy) / (vx * vx + vy * vy), 0.0f, 1.0f);
    float dx = x - x1 - vx * t;
    float dy = y - y1 - vy * t;
    return std::sqrt(dx * dx + dy * dy);
}

float Coverage(float distance) {
    return std::clamp(0.5f - distance, 0.0f, 1.0f);
}

// A question mark: three quarters of a ring, a stem and a dot. (x, y) is relative to the
// button's center and size is its shorter side.
float HelpGlyph(float x, float y, float size) {
    float g = size * 0.22f;                         // Half size of the glyph.
    float pen = std::max(1.7f, size * 0.10f) / 2;  // Half of the stroke.
    float r = g * 0.62f;
    float cy = -g * 0.52f;
    float dy = y - cy;
    float ring = std::fabs(std::sqrt(x * x + dy * dy) - r) - pen * 0.8f;
    if (x < 0 && dy > 0) {
        ring = size;
    }
    float stem = LineDistance(x, y, 0, cy + r, 0, g * 0.55f);
    float dot = LineDistance(x, y, 0, g * 1.1f, 0, g * 1.12f);
    return Coverage(std::min(ring, std::min(stem, dot) - pen * 0.8f));
}

// -----------------------------------------------------------------------------
// The Luna10 styles: Blue, Olive Green and Silver
// -----------------------------------------------------------------------------
//
// Matches the look of "Luna10" by vaporvance, a port of the Windows XP theme:
// https://www.deviantart.com/vaporvance/art/Luna10-for-Windows-10-1903-22H2-907548273
//
// No file or bitmap of that theme is included. The shading is computed by the
// formulas below, which were fitted to the colors in the author's preview image. That
// image has no inactive windows and only the title bars of Olive Green and Silver. The
// rest of these two is fitted to screenshots of Windows XP, and to the xfwm4 port in
// https://github.com/B00merang-Project/Windows-XP, whose active title bars have the
// same colors as the ones in the preview image.
// Unlike the original theme, which is made for 100% scaling, it's sharp at any
// scaling.
//
// All sizes are in design pixels: a caption is 30 of them high (with the border),
// a button 21 and a frame side 4. At 100% scaling these are real pixels.

namespace Luna10 {

struct Stop {
    float at;
    unsigned color;
};

Color Gradient(std::span<const Stop> stops, float at) {
    for (size_t i = 1; i < stops.size(); i++) {
        if (at <= stops[i].at) {
            float t = (at - stops[i - 1].at) / (stops[i].at - stops[i - 1].at);
            return Mix(Hex(stops[i - 1].color), Hex(stops[i].color),
                       std::max(t, 0.0f));
        }
    }
    return Hex(stops.back().color);
}

template <size_t N>
float Curve(const float (&values)[N], float at) {
    int i = static_cast<int>(at);
    if (at <= 0) {
        return values[0];
    }
    if (i + 1 >= static_cast<int>(N)) {
        return values[N - 1];
    }
    return values[i] + (values[i + 1] - values[i]) * (at - i);
}

// Caption colors by row.
constexpr Stop kBlueActive[] = {
    {0, 0x0058EE},  {1, 0x3F97FF},  {2, 0x2B90FF},  {3, 0x0372FF},
    {4, 0x0365F1},  {5, 0x005CE9},  {7, 0x0054E3},  {14, 0x0055E6},
    {17, 0x0058EE}, {20, 0x0060F9}, {22, 0x026AFE}, {25, 0x026AFE},
    {27, 0x0060FC}, {28, 0x004DE3}, {29, 0x0043CF}};
constexpr Stop kBlueInactive[] = {
    {0, 0x7697E7},     {0.9f, 0x7E9EE3},  {1.7f, 0x94AFE8},  {2.3f, 0x97B4E9},
    {4, 0x82A5E4},     {5, 0x7C9FE2},     {7.3f, 0x7996DE},  {16.2f, 0x7B99E1},
    {23.5f, 0x82A9E9}, {25.8f, 0x80A5E7}, {27.3f, 0x7B96E1}, {28.1f, 0x7A93DF},
    {29, 0xABBAE3}};

constexpr Stop kOliveActive[] = {
    {0, 0x8BA169},  {1, 0xEAF5C9},  {2, 0xE0E7B8},  {3, 0xC2CD95},
    {5, 0xAFBC84},  {7, 0xA8B680},  {13, 0xAAB883}, {15, 0xADBD85},
    {21, 0xBBC88F}, {22, 0xC2CD95}, {24, 0xC2CD95}, {27, 0xBBC98F},
    {28, 0xA7B680}, {29, 0x96A867}};
constexpr Stop kOliveInactive[] = {
    {0, 0xD6D8BB}, {1, 0xF1F1DA},  {2, 0xEDEBD3},  {3, 0xDFE0C2},
    {5, 0xD6D8BB}, {13, 0xD4D7BB}, {23, 0xE0E1C3}, {27, 0xDCDEC0},
    {28, 0xD0D5B9}, {29, 0xCBCEB6}};
constexpr Stop kSilverActive[] = {
    {0, 0x66667E},  {1, 0xA8A7BF},  {2, 0xFFFFFF},  {3, 0xD7D8E2},
    {4, 0xBCBCCF},  {5, 0xA8A7BF},  {6, 0xA4A3BE},  {7, 0xACABC4},
    {13, 0xBABCCC}, {16, 0xC4C8D4}, {22, 0xEAECF0}, {26, 0xFFFFFF},
    {27, 0xE4E3E3}, {28, 0xBCBDCD}, {29, 0x777792}};
constexpr Stop kSilverInactive[] = {
    {0, 0xBABAC5},  {1, 0xECEEF5},  {2, 0xFFFFFF},  {3, 0xECEEF5},
    {5, 0xD7D7E3},  {7, 0xD9D9E5},  {10, 0xDEE0E6}, {12, 0xDEDFEA},
    {13, 0xE3E6E8}, {16, 0xE8E9F1}, {17, 0xEEEEEE}, {19, 0xF4F3F5},
    {25, 0xFEFDFE}, {27, 0xFDFFFC}, {28, 0xEAEDF5}, {29, 0xCCCBD9}};

struct Skin {
    std::span<const Stop> caption[2];  // Inactive, active.
    // The four lines of the frame, from the outside in. In Blue and Olive Green the
    // light comes from the top left, so the right and bottom sides are darker.
    unsigned left[2][4];
    unsigned right[2][4];
};
constexpr Skin kBlue = {{kBlueInactive, kBlueActive},
                        {{0x7088E8, 0x6582F5, 0x8FA9F2, 0x7B96E1},
                         {0x0019CF, 0x0831D9, 0x166AEE, 0x0855DD}},
                        {{0x5A74D8, 0x6582F5, 0x7B96E1, 0x7B99E1},
                         {0x00138C, 0x001EA0, 0x003BDA, 0x0048DC}}};
constexpr Skin kOlive = {{kOliveInactive, kOliveActive},
                         {{0xC8D0B7, 0xCFD6BC, 0xDFE1C7, 0xD6D8BE},
                          {0x758D5E, 0x8BA169, 0xABBD85, 0xA4B27F}},
                         {{0xB7BDAB, 0xBEC3AF, 0xD7DBC1, 0xDDE2C5},
                          {0x5E764F, 0x899B6D, 0xBAC891, 0xCBD798}}};
constexpr Skin kSilver = {{kSilverInactive, kSilverActive},
                          {{0xC9C9D7, 0xFBFCFD, 0xE8EBED, 0xC9C9D7},
                           {0x66667E, 0xFBFCFD, 0xA8A9BB, 0x66667E}},
                          {{0xC9C9D7, 0xFBFCFD, 0xE8EBED, 0xC9C9D7},
                           {0x66667E, 0xFBFCFD, 0xA8A9BB, 0x66667E}}};

const Skin& GetSkin() {
    switch (g_settings.scheme) {
        case Scheme::kOlive:
            return kOlive;
        case Scheme::kSilver:
            return kSilver;
        default:
            return kBlue;
    }
}

// One pixel near the left or right end of a caption. x is the distance from that end,
// column is the same in real pixels, and inset is where the rounded corner starts.
Color BluePixel(bool active, bool rounded, float x, float y, bool left, int column,
                int inset) {
    Color base = Gradient(kBlue.caption[active], y);
    // Outside the curve. Windows cuts this off through the window region. If it
    // doesn't, the result is a clean square corner.
    Color outline = Hex((left ? kBlue.left : kBlue.right)[active][0]);
    if (column < inset) {
        return outline;
    }

    if (active) {
        // The bright line on top fades out towards the corners.
        if (y > 0.5f && y < 2.5f) {
            base = Mix(base, Hex(0x0667F4),
                       std::clamp(1 - (x - 4) / 12, 0.0f, 1.0f));
        }
        // A soft glow behind the icon.
        if (left && y > 2.5f) {
            base = Mix(base, Hex(0x0580F8),
                       0.4f * std::max(0.0f, 1 - std::fabs(x - 13.5f) / 15));
        }
    }

    // The sides get darker towards the edge.
    constexpr float kLeftShade[] = {1, 0.62f, 0.42f, 0.25f, 0.1f, 0.05f, 0};
    constexpr float kRightShade[] = {1, 0.68f, 0.55f, 0.47f, 0.4f, 0.34f};
    float shade = left ? Curve(kLeftShade, x)
                       : Curve(kRightShade, x) *
                             std::clamp(1 - (x - 5) / 21, 0.0f, 1.0f);
    if (y < 5) {
        shade *= 0.45f;
    } else if (y > 21) {
        shade *= x < 1 ? 1.0f : 0.7f;
    }
    Color dark = !active ? outline : left ? Hex(0x0019A8) : Hex(0x00128C);
    base = Mix(base, dark, active ? shade : shade * 0.7f);

    // The outline along the curve.
    if (rounded && inset > 0 && column == inset) {
        base = Mix(base, active ? Hex(0x0041CA) : outline, 0.85f);
    }
    return base;
}

Color OlivePixel(bool active, bool rounded, float x, float y, bool left, int column,
                 int inset) {
    const unsigned* lines = (left ? kOlive.left : kOlive.right)[active];
    Color curve = Hex(active ? 0x8BA169 : 0xCDD0B7);
    if (column < inset || (rounded && inset > 0 && column == inset)) {
        return column < inset ? Hex(lines[0]) : curve;
    }
    Color base = Gradient(kOlive.caption[active], y);
    // The bright line on top fades out towards the corners.
    if (y > 0.5f && y < 2.5f) {
        base = Mix(base, Hex(active ? 0xBDC992 : 0xDEDFC2),
                   std::clamp(1 - (x - 4) / 12, 0.0f, 1.0f));
    }

    // The sides get darker towards the edge.
    constexpr float kShade[2][2][6] = {{{1, 0.46f, 0.25f, 0.2f, 0.16f, 0.14f},
                                        {1, 0.58f, 0.42f, 0.28f, 0.17f, 0.13f}},
                                       {{1, 0.49f, 0.27f, 0.22f, 0.18f, 0.16f},
                                        {1, 0.69f, 0.3f, 0.21f, 0.12f, 0.08f}}};
    constexpr float kMoreOnTop[2][2] = {{0.7f, 1.1f}, {0.75f, 0.05f}};
    constexpr unsigned kDark[2][2] = {{0xAEB3A3, 0xC5CDB4}, {0x5E764F, 0x758D5E}};
    float shade = Curve(kShade[active][left], x) *
                  std::clamp(1 - (x - 5) / (left ? 5 : 21), 0.0f, 1.0f);
    if (y >= 5) {
        shade *= 0.95f + kMoreOnTop[active][left] *
                             std::max(1 - (y - 5) / (left ? 9 : 16), 0.0f);
    } else if (x >= 1) {
        shade *= 0.8f;
    }
    base = Mix(base, Hex(kDark[active][left]), x < 0.5f ? 1 : std::min(shade, 1.0f));

    // The lowest rows run into the lines of the frame.
    constexpr unsigned kEnd[2][2] = {{0xCDD3B9, 0xCFD5B9}, {0xA8BD85, 0x9DB27F}};
    if (x < 3.5f && y > 25) {
        const int i = std::clamp(static_cast<int>(x + 0.5f), 0, 3);
        base = Mix(base, Hex(left || i < 2 ? lines[i] : kEnd[active][i - 2]),
                   std::min((y - 25) / 3, 1.0f));
    }
    return base;
}

Color SilverPixel(bool active, bool rounded, float x, float y, bool, int column,
                  int inset) {
    // The second column, from the end of the corner to the frame.
    constexpr Stop kSide[2][8] = {
        {{5, 0xD0D0DC}, {6, 0xDCDDE5}, {7, 0xE8E9EE}, {8, 0xEAEDF5},
         {26, 0xEAEDF5}, {27, 0xEAEDF5}, {28, 0xEAEDF5}, {29, 0xEAEDF5}},
        {{5, 0xA8A7BF}, {6, 0xC0C1D1}, {8, 0xC6C8D7}, {12, 0xC7C9D7},
         {20, 0xD7D8DE}, {25, 0xE2E1E2}, {26, 0xF0F1F4}, {27, 0xF7F7F9}}};
    const std::span<const Stop> caption = kSilver.caption[active];
    const Color outline = Gradient(caption, 0);
    if (column <= inset || y < 0.5f) {
        return outline;
    }
    Color base = Gradient(caption, y);
    if (x < 1.5f && (y > 4.5f || !rounded)) {
        base = Mix(Gradient(kSide[active], y), base, std::max(x - 1, 0.0f));
    } else if (x < 2.5f && y > 28) {
        base = Hex(kSilver.left[active][2]);
    }

    // The lines on top follow the curve, and get weaker on the way down.
    constexpr float kRadius = 8;
    float dx = kRadius - x - 0.5f;
    float dy = kRadius - y - 0.5f;
    if (rounded && dx > 0 && dy > 0) {
        float depth = kRadius - std::sqrt(dx * dx + dy * dy) -
                      (active ? 0.1f : 0.6f);
        base = Mix(base, Gradient(caption, std::max(depth, 0.0f)),
                   std::clamp(2.4f * dy / (dx + dy), 0.0f, 1.0f));
    }
    return base;
}

bool PaintCaption(HDC dc, int part, bool active, const RECT& rc) {
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    float scale = height / 30.0f;
    auto toDesign = [scale](int pixel) { return (pixel + 0.5f) / scale - 0.5f; };
    const Skin& skin = GetSkin();
    const auto pixelColor = &skin == &kOlive    ? OlivePixel
                            : &skin == &kSilver ? SilverPixel
                                                : BluePixel;

    for (int y = 0; y < height; y++) {
        float at = toDesign(y);
        Fill(dc, rc.left, rc.top + y, rc.right, rc.top + y + 1,
             Gradient(skin.caption[active], at));
    }
    if (part == kMaxCaption || part == kSmallMaxCaption) {
        return true;
    }

    bool rounded =
        g_settings.roundedCorners && (part == kCaption || part == kSmallCaption);
    int side = std::min({static_cast<int>(30 * scale) + 1, (width + 1) / 2, 512});
    for (bool left : {true, false}) {
        RECT rect{left ? rc.left : rc.right - side, rc.top,
                  left ? rc.left + side : rc.right, rc.bottom};
        PaintPixels(dc, rect, [&](int x, int y, Color& color) {
            int column = left ? x : side - 1 - x;
            color = pixelColor(active, rounded, toDesign(column), toDesign(y),
                               left, column,
                               rounded ? CornerInset(height, y) : 0);
        });
    }
    if (part == kMinCaption || part == kSmallMinCaption) {
        int line = std::max(1, static_cast<int>(scale));
        Fill(dc, rc.left, rc.bottom - line, rc.right, rc.bottom,
             Hex(skin.right[active][0]));
    }
    return true;
}

bool PaintFrame(HDC dc, int part, bool active, const RECT& rc) {
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    const Skin& skin = GetSkin();
    if (part == kFrameLeft || part == kSmallFrameLeft) {
        for (int i = 0; i < width; i++) {
            Fill(dc, rc.left + i, rc.top, rc.left + i + 1, rc.bottom,
                 Hex(skin.left[active][i * 4 / width]));
        }
        return true;
    }
    if (part == kFrameRight || part == kSmallFrameRight) {
        for (int i = 0; i < width; i++) {
            Fill(dc, rc.right - i - 1, rc.top, rc.right - i, rc.bottom,
                 Hex(skin.right[active][i * 4 / width]));
        }
        return true;
    }
    // The bottom spans the whole width, so the lines of both sides end here.
    for (int i = 0; i < height; i++) {
        Color side = Hex(skin.left[active][i * 4 / height]);
        Color color = Hex(skin.right[active][i * 4 / height]);
        Fill(dc, rc.left, rc.bottom - i - 1, rc.right, rc.bottom - i, color);
        if (i < width) {
            Fill(dc, rc.right - i - 1, rc.top, rc.right - i, rc.bottom - i,
                 color);
            Fill(dc, rc.left + i, rc.top, rc.left + i + 1, rc.bottom - i, side);
        }
    }
    return true;
}

// The body of a button is a smooth surface plus a bevel on each side:
//   c0 + c1 u + c2 v + c3 uv + c4 u^2 + c5 v^2 + left + top + right + bottom
// where u and v go from -1 to 1. The mean error against the preview image is
// about 5 of 255 levels.
struct ButtonSurface {
    Color terms[10];
};
constexpr ButtonSurface kBlueButton = {{{55.8f, 117.4f, 245.8f},
                                        {-46.1f, -22.7f, 0},
                                        {-45.2f, -22.1f, -0.9f},
                                        {21.8f, 24.8f, 5.2f},
                                        {5.6f, 4.6f, 1.1f},
                                        {19.9f, 13.2f, -0.6f},
                                        {-44.6f, -28.9f, -2.3f},
                                        {-42.4f, -26.3f, -1.3f},
                                        {-2.6f, -31.2f, -56},
                                        {-17.8f, -41.1f, -54.4f}}};
constexpr ButtonSurface kRedButton = {{{229.7f, 95.5f, 58.8f},
                                       {-1.6f, -31.8f, -46.1f},
                                       {-2.5f, -31.3f, -45.1f},
                                       {9.4f, 22.8f, 21.2f},
                                       {1.1f, 0.4f, 0},
                                       {1.1f, 14.6f, 18},
                                       {-4.9f, -33.4f, -42.9f},
                                       {-4.2f, -33.5f, -43},
                                       {-53.8f, -18.3f, -1},
                                       {-53.8f, -32.3f, -18.6f}}};
// The same for Olive Green, in the order normal, hot, pressed, inactive window. The mean
// error is 2 to 6 of 255 levels.
constexpr ButtonSurface kOliveButton[] = {
    {{{153.1f, 168.2f, 119.9f}, {-22.2f, -20.9f, -32.8f}, {-21.6f, -20.2f,
      -32.1f}, {18.3f, 14.7f, 20.7f}, {0, -2.7f, 2.2f}, {8.9f, 4.9f, 12},
      {-22.3f, -18.4f, -31.5f}, {-21.5f, -17.7f, -29.5f}, {-18, -14.6f,
      -11.4f}, {-23.6f, -19.5f, -19.4f}}},
    {{{188.6f, 208.1f, 142.5f}, {-23.3f, -22.2f, -35.4f}, {-22.7f, -21.4f,
      -34.7f}, {18.3f, 15.5f, 24.1f}, {0, -2.3f, 4.7f}, {8.7f, 6.2f, 15.1f},
      {-23, -19.7f, -35.4f}, {-22, -19.2f, -33.4f}, {-16.6f, -14.9f,
      -12.2f}, {-22.2f, -20.3f, -20.6f}}},
    {{{107.1f, 113, 82.3f}, {8.3f, 8.2f, 4.9f}, {8.5f, 8.4f, 5}, {-4.5f,
      -5.5f, -3.7f}, {-3.6f, -4.1f, -1.7f}, {-4.3f, -5, -2.1f}, {-15.1f,
      -16.8f, -8.8f}, {-13.9f, -15.7f, -8.2f}, {-3, -2.2f, -0.5f}, {-2.8f,
      -1.9f, -0.3f}}},
    {{{202.6f, 215.4f, 180.2f}, {-16.2f, -15.2f, -20.8f}, {-8.4f, -8.6f,
      -14.6f}, {11.3f, 9.6f, 11.6f}, {3.8f, 3.3f, 3.8f}, {11.8f, 9.6f,
      12.3f}, {-16.2f, -15.3f, -20.3f}, {-13.7f, -12.9f, -18.4f}, {-25.9f,
      -26, -19.7f}, {-30.7f, -30.3f, -26.3f}}}};
constexpr ButtonSurface kOliveRed[] = {
    {{{213.6f, 110.9f, 74}, {-5.7f, -28.5f, -41.9f}, {-6.4f, -28.2f,
      -41.1f}, {10.7f, 21, 20.1f}, {1, 0.4f, 0}, {2.5f, 13, 16.5f}, {-8.4f,
      -29.8f, -39.3f}, {-7.9f, -29.9f, -39.4f}, {-48.7f, -21.9f, -5.8f},
      {-50.5f, -34.2f, -21.8f}}},
    {{{242, 133.5f, 86.9f}, {3.6f, -8.5f, -24.5f}, {3, -7.9f, -23.1f},
      {2.6f, 35.2f, 35}, {-0.1f, -10.9f, -11.4f}, {-2.3f, 0.5f, 6}, {3.7f,
      -18.6f, -30.7f}, {4.2f, -18.6f, -31.4f}, {-42.2f, -35.8f, -19.7f},
      {-39.8f, -46.3f, -36.4f}}},
    {{{186.4f, 81.1f, 40.2f}, {6.7f, -3.9f, -8.1f}, {1.3f, -14.5f, -18.3f},
      {5.2f, 21.1f, 19.8f}, {-8.6f, -2.3f, 0.1f}, {10.8f, 32, 32.9f},
      {-35.9f, -9.1f, -2.8f}, {-38.9f, -23.7f, -17.6f}, {-3.3f, -1.9f,
      1.5f}, {-9.5f, -12.2f, -8.4f}}},
    {{{188.5f, 154.4f, 155.7f}, {-2.4f, -10.8f, -17.4f}, {0.2f, -3.1f,
      -10.9f}, {5.1f, 11, 12.1f}, {1.8f, 2.6f, 2.2f}, {3.8f, 13.1f, 13.3f},
      {-3.8f, -11, -16.9f}, {-3, -10.1f, -16.3f}, {-19.8f, -13.5f, -4.8f},
      {-20.2f, -19.4f, -12.7f}}}};

// Silver's buttons change from row to row. These are the colors of the middle and of
// the first column, at some of the 21 rows.
constexpr int kSilverRows[] = {1, 2, 3, 4, 6, 10, 14, 16, 17, 18, 19};
struct SilverSurface {
    unsigned outline;
    unsigned middle[ARRAYSIZE(kSilverRows)];
    unsigned side[ARRAYSIZE(kSilverRows)];
};
constexpr SilverSurface kSilverButton[] = {
    {0x6B758F,
     {0xFFFFFF, 0xF2F1F7, 0xE9E8F1, 0xE0DFEA, 0xD8D8E6, 0xCBCBDC,
      0xB8B9CE, 0xADAEC6, 0xA7A8C2, 0x9C9EBE, 0x8589B0},
     {0xCCCBDD, 0xD2D1E3, 0xEDEBF3, 0xD5D4E3, 0xD6D6E4, 0xD0D1E0,
      0xBFC1D6, 0xB6B9D1, 0xB2B5D0, 0x8589B0, 0x8589B0}},
    {0x5F6A85,
     {0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFAF9FE, 0xF1F1FD, 0xDFDFF1,
      0xC6C8DD, 0xB7B9D2, 0xB0B1CD, 0xA2A4C6, 0x8488B1},
     {0xE0DFF3, 0xE9E7FB, 0xFFFFFF, 0xECEBFB, 0xEEEEFD, 0xE6E7F7,
      0xD0D1E8, 0xC4C8E1, 0xBFC2DF, 0x8488B1, 0x8488B1}},
    {0x4F596F,
     {0xECE9F8, 0x8D90AE, 0x9C9EB5, 0xA1A3BB, 0xAEB0C3, 0xC0C0D4,
      0xCDCDE1, 0xD8D7E9, 0xECE9F8, 0xFEFBFF, 0xFFFFFF},
     {0xD8D7E9, 0xD8D7E9, 0x8387AD, 0x8B8FB2, 0x9DA0BD, 0xC6C7DB,
      0xDBDBE9, 0xDBDBE9, 0xFEFBFF, 0xD8D7E9, 0xD8D7E9}},
    {0xA9ADB9,
     {0xFFFFFF, 0xF3F2F6, 0xF0EFF4, 0xE9E9EF, 0xE5E5EC, 0xDEDEE7,
      0xD4D5DE, 0xCECEDA, 0xCACBD8, 0xC3C5D4, 0xBDBED2},
     {0xE1E1E9, 0xE1E1E9, 0xF4F3F7, 0xE5E5EC, 0xE6E6ED, 0xE0E0E9,
      0xD4D6E0, 0xD0D0DC, 0xCCCEDB, 0xCBCCDA, 0xBDBED2}}};
constexpr SilverSurface kSilverRed[] = {
    {0xA63944,
     {0xF9E9B6, 0xF2B89E, 0xEDB49B, 0xEB988B, 0xE4746F, 0xE06A68,
      0xD65F63, 0xD05A5F, 0xCD595E, 0xC6555C, 0xAA3C55},
     {0xFF9F8D, 0xF48A7D, 0xF18075, 0xEA7973, 0xE46E6D, 0xDB6464,
      0xCD595E, 0xCD595E, 0xC2525B, 0xAA3C55, 0xAA3C55}},
    {0xBE3F3B,
     {0xF9E9B6, 0xFFCBA4, 0xFEC59C, 0xFFAD8F, 0xFE8A71, 0xFF826A,
      0xF17062, 0xEA6A5D, 0xE7685C, 0xDF6157, 0xC23F4B},
     {0xFFC3AA, 0xFFAB90, 0xFFA186, 0xFF947C, 0xFF8470, 0xF67A67,
      0xE7685C, 0xE7685C, 0xDB5B54, 0xC23F4B, 0xC23F4B}},
    {0xBE3F3B,
     {0xC23F4B, 0xFAE9B6, 0xEB695C, 0xEF6F5F, 0xF27063, 0xFD7F67,
      0xFE8A71, 0xFFAE91, 0xFFC7A2, 0xFFCBA4, 0xF9E9B6},
     {0xC23F4B, 0xC23F4B, 0xFFAF97, 0xE7685C, 0xE7685C, 0xF67A67,
      0xFF8470, 0xFF947C, 0xFFA186, 0xFFAB90, 0xFFC3AA}},
    {0xC19095,
     {0xF6EFD8, 0xF0D6CB, 0xEED4C9, 0xEBC6C0, 0xE6B4B2, 0xE4AFAD,
      0xDDA8A9, 0xDAA5A7, 0xD8A4A6, 0xD4A1A4, 0xC3929D},
     {0xF6CBC3, 0xEFC0BA, 0xEDBAB5, 0xE9B7B4, 0xE6B1B0, 0xE0ABAB,
      0xD8A4A6, 0xD8A4A6, 0xD19FA3, 0xC3929D, 0xC3929D}}};

// x and y go from 0 to 21.
Color ButtonPixel(const ButtonSurface& surface, float x, float y) {
    auto bevel = [](float distance) {
        constexpr float kBevel[] = {1, 0.3f, 0.05f, 0};
        return Curve(kBevel, distance - 1.5f);
    };
    float u = (x - 10.5f) / 10.5f;
    float v = (y - 10.5f) / 10.5f;
    const float factors[] = {1,        u,        v,
                             u * v,    u * u,    v * v,
                             bevel(x), bevel(y), bevel(21 - x),
                             bevel(21 - y)};
    Color sum{};
    for (size_t i = 0; i < ARRAYSIZE(factors); i++) {
        sum.r += surface.terms[i].r * factors[i];
        sum.g += surface.terms[i].g * factors[i];
        sum.b += surface.terms[i].b * factors[i];
    }
    return {std::clamp(sum.r, 0.0f, 255.0f), std::clamp(sum.g, 0.0f, 255.0f),
            std::clamp(sum.b, 0.0f, 255.0f)};
}

// Whether a pixel of a square of the given size is in a box, which is in design
// pixels. Its edges are rounded to whole pixels, so it's never blurry.
bool InBox(int x, int y, int size, int left, int top, int right, int bottom) {
    auto edge = [scale = size / 21.0f](int at) {
        return static_cast<int>(at * scale + 0.5f);
    };
    return x >= edge(left) && x < edge(right) && y >= edge(top) && y < edge(bottom);
}

// The symbols are made of such boxes.
float Glyph(int part, int x, int y, int size) {
    float scale = size / 21.0f;
    auto inBox = [&](int left, int top, int right, int bottom) {
        return InBox(x, y, size, left, top, right, bottom);
    };
    // A small window: a thick title, and a thin line around the rest.
    auto inWindow = [&](int left, int top, int right, int bottom, int title) {
        return inBox(left, top, right, bottom) &&
               !inBox(left + 1, top + title, right - 1, bottom - 1);
    };

    switch (part) {
        case kMinButton:
        case kMdiMinButton:
            return inBox(5, 13, 12, 16);
        case kMaxButton:
            return inWindow(5, 5, 16, 16, 3);
        case kRestoreButton:
        case kMdiRestoreButton:
            // With a gap between the front window and the one behind it.
            return inBox(5, 8, 12, 15)   ? inWindow(5, 8, 12, 15, 2)
                   : inBox(5, 7, 13, 15) ? false
                                         : inWindow(8, 5, 15, 12, 2);
        case kHelpButton:
        case kMdiHelpButton:
            return HelpGlyph(x + 0.5f - size / 2.0f, y + 0.5f - size / 2.0f,
                             static_cast<float>(size));
        default: {
            if (!inBox(5, 5, 16, 16)) {
                return 0;
            }
            // Two diagonals, with slightly soft ends.
            float u = (x + 0.5f) / scale - 10.5f;
            float v = (y + 0.5f) / scale - 10.5f;
            float across = std::min(std::fabs(u - v), std::fabs(u + v));
            float along = std::max(std::fabs(u - v), std::fabs(u + v));
            return std::clamp(0.5f + scale * (1.5f - across), 0.0f, 1.0f) *
                   std::clamp(0.5f + scale * (10.2f - along), 0.0f, 1.0f);
        }
    }
}

Color SilverBody(const SilverSurface& surface, bool close, float x, float y) {
    const float row = std::clamp(y - 0.5f, 1.0f, 19.0f);
    size_t i = 1;
    while (i + 1 < ARRAYSIZE(kSilverRows) && row > kSilverRows[i]) {
        i++;
    }
    const float t = (row - kSilverRows[i - 1]) / (kSilverRows[i] - kSilverRows[i - 1]);
    const Color middle = Mix(Hex(surface.middle[i - 1]), Hex(surface.middle[i]), t);
    const Color side = Mix(Hex(surface.side[i - 1]), Hex(surface.side[i]), t);
    // The close button is round on the sides, the others have a one pixel edge.
    const float column = std::min(x, 21 - x) - 1.5f;
    return Mix(side, middle, std::clamp(close ? column / 4 : column, 0.0f, 1.0f));
}

// Silver's symbols are dark, with a white shadow on the lower left. The cross is white,
// with a dark one above it.
Color SilverGlyph(Color color, int part, bool close, int x, int y, int size,
                  Color light, Color dark, Color fill) {
    const int step = std::max(1, static_cast<int>(size / 21.0f + 0.5f));
    const float shape = Glyph(part, x, y, size);
    if (close) {
        color = Mix(color, dark, Glyph(part, x, y + step, size) * (1 - shape));
        return Mix(color, light, shape);
    }
    const float shadow = std::max({Glyph(part, x + step, y - step, size),
                                   Glyph(part, x + step, y, size),
                                   Glyph(part, x, y - step, size)});
    color = Mix(color, light, shadow * (1 - shape));

    // The title of the small window is filled, below and next to its outline.
    auto inTitle = [&](int px, int py) {
        switch (part) {
            case kMinButton:
            case kMdiMinButton:
                return InBox(px, py, size, 5, 13, 12, 16);
            case kMaxButton:
                return InBox(px, py, size, 5, 5, 16, 8);
            case kRestoreButton:
            case kMdiRestoreButton:
                return InBox(px, py, size, 8, 5, 15, 7) ||
                       InBox(px, py, size, 6, 8, 12, 10);
            default:
                return false;
        }
    };
    return Mix(color, inTitle(x, y) && inTitle(x + step, y - step) ? fill : dark,
               shape);
}

bool PaintButton(HDC dc, int part, int state, const RECT& rc) {
    const bool active = state <= 4;
    const int look = (state - 1) % 4;  // Normal, hot, pressed, disabled.
    const bool close = part == kCloseButton || part == kSmallCloseButton ||
                       part == kMdiCloseButton;
    const Skin& skin = GetSkin();
    const bool olive = &skin == &kOlive;
    const bool silver = &skin == &kSilver;
    const Color behind = Gradient(skin.caption[active], 15);
    // Which surface, for Olive Green and Silver.
    const int kind = look == 1 || look == 2 ? look : active ? 0 : 3;

    Color outline = kWhite, glyph = kWhite, dark{}, fill{};
    if (silver) {
        outline = Hex((close ? kSilverRed : kSilverButton)[kind].outline);
        if (kind == 3) {
            glyph = Hex(close ? 0xF9EEEE : 0xE6E6EC);
            dark = Hex(close ? 0x683F3B : 0x7D7E8B);
            fill = Hex(0xA1A1B6);
        } else {
            dark = Hex(close ? 0x461E1A : 0x252536);
            fill = Hex(0x6E6D8F);
        }
    } else if (olive && kind == 3) {
        glyph = Hex(close ? 0xF1EAEB : 0xF6F8F2);
    }
    if (look == 3) {
        glyph = Mix(glyph, behind, 0.55f);
        dark = Mix(dark, behind, 0.55f);
        fill = Mix(fill, behind, 0.55f);
    }
    if (!active && !olive && !silver) {
        outline = Mix(outline, behind, 0.3f);
        glyph = Mix(glyph, behind, 0.15f);
    }

    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    int size = std::min(width, height);
    float scale = size / 21.0f;
    return PaintPixels(dc, rc, [&](int x, int y, Color& color) {
        const float atX = (x + 0.5f) * 21 / width;
        const float atY = (y + 0.5f) * 21 / height;
        Color body;
        if (silver) {
            body = SilverBody((close ? kSilverRed : kSilverButton)[kind], close, atX,
                              atY);
        } else if (olive) {
            body = ButtonPixel((close ? kOliveRed : kOliveButton)[kind], atX, atY);
        } else {
            body = ButtonPixel(close ? kRedButton : kBlueButton, atX, atY);
            if (look == 1) {
                body = Mix(body, kWhite, 0.2f);
            } else if (look == 2) {
                body = Mix(body, Color{}, 0.28f);
            }
        }
        if (look == 3) {
            body = Mix(body, behind, 0.6f);
        }
        if (!active && !olive && !silver) {
            body = Mix(body, behind, 0.4f);
        }

        float edge = BoxDistance(x + 0.5f - width / 2.0f,
                                 y + 0.5f - height / 2.0f, width / 2.0f,
                                 height / 2.0f, 3 * scale);
        if (!IsMdiButton(part)) {
            float at = ButtonRowInCaption(part, y, height) * 30 - 0.5f;
            color = Gradient(skin.caption[active], at);
        }
        color = Mix(color, outline, Coverage(edge));
        color = Mix(color, body, Coverage(edge + std::max(1.0f, scale)));
        const int glyphX = x - (width - size) / 2;
        const int glyphY = y - (height - size) / 2;
        color = silver ? SilverGlyph(color, part, close, glyphX, glyphY, size, glyph,
                                     dark, fill)
                       : Mix(color, glyph, Glyph(part, glyphX, glyphY, size));
    });
}

bool Paint(HDC dc, int part, int state, const RECT& rc) {
    if (IsCaptionPart(part)) {
        return PaintCaption(dc, part, state == 1, rc);
    }
    if (part <= kSmallFrameBottom) {
        return PaintFrame(dc, part, state == 1, rc);
    }
    return PaintButton(dc, part, state, rc);
}

}  // namespace Luna10

// The classic look: GDI's own 3D edges and caption buttons.
// Not DrawFrameControl and DrawEdge: these take the current system colors, and
// uxtheme.dll can replace the first one with Windows 10's look. Defined below.
bool PaintClassicButton(HDC dc, int part, int state, const RECT& rc);

// The frame around a classic title bar: 4 pixels, but 3 in dialogs which can't be
// resized. uxtheme.dll passes a rectangle of the frame plus SM_CYCAPTION and paints
// into a memory DC, so the DPI isn't known and is found from the height.
// The thin frame is painted as 4 pixels too, see kThinFrame.
constexpr int kThinFrame = 3;

int ClassicFrameWidth(int height, bool small) {
    const UINT dpis[] = {RealSystemDpi(), 96,  120, 144, 168, 192,
                         216,             240, 288, 336, 384, 480};
    const int caption = small ? SM_CYSMCAPTION : SM_CYCAPTION;
    for (UINT dpi : dpis) {
        int rest = height - RealMetric(caption, dpi);
        if (rest > 0 && (rest == RealMetric(SM_CXFIXEDFRAME, dpi) ||
                         rest == RealMetric(SM_CXSIZEFRAME, dpi) +
                                     RealMetric(SM_CXPADDEDBORDER, dpi))) {
            return rest;
        }
    }
    int rest = height - RealMetric(caption, dpis[0]);
    return rest >= 1 && rest <= 40 ? rest : std::max(3, MulDiv(height, 4, 23));
}

void ClassicEdge(HDC dc, const RECT& rc, bool left, bool top, bool right,
                 bool bottom) {
    constexpr Color kFace = Hex(0xD4D0C8), kShadow = Hex(0x808080),
                    kDark = Hex(0x404040);
    for (int i = 0; i < 2; i++) {
        int l = rc.left + (left ? i : 0), t = rc.top + (top ? i : 0);
        int r = rc.right - (right ? i : 0), b = rc.bottom - (bottom ? i : 0);
        Color light = i ? kWhite : kFace;
        Color dark = i ? kShadow : kDark;
        if (left) {
            Fill(dc, l, t, l + 1, b, light);
        }
        if (top) {
            Fill(dc, l, t, r, t + 1, light);
        }
        if (right) {
            Fill(dc, r - 1, t, r, b, dark);
        }
        if (bottom) {
            Fill(dc, l, b - 1, r, b, dark);
        }
    }
}

void ClassicGradient(HDC dc, const RECT& rc, bool active) {
    const auto& c = active ? GetPalette().active : GetPalette().inactive;
    const int width = rc.right - rc.left;
    const int steps = std::clamp(width, 2, 256);
    for (int i = 0; width > 0 && i < steps; i++) {
        Fill(dc, rc.left + MulDiv(width, i, steps), rc.top,
             rc.left + MulDiv(width, i + 1, steps), rc.bottom,
             Mix(c.top, c.base, i / (steps - 1.0f)));
    }
}

// Classic starts the text 2 pixels after the frame or the icon, and centers it in the
// title bar. uxtheme.dll puts it lower and more to the right.
void PlaceClassicText(HDC dc, int part, RECT* text) {
    // The buffer that uxtheme.dll paints into is as large as the title bar.
    BITMAP buffer{};
    if (GetObjectType(dc) != OBJ_MEMDC ||
        !GetObjectW(GetCurrentObject(dc, OBJ_BITMAP), sizeof(buffer), &buffer) ||
        part == kMinCaption || part == kSmallMinCaption) {
        return;
    }
    const bool small = part == kSmallCaption || part == kSmallMaxCaption;
    const int bufferHeight = std::abs(buffer.bmHeight);
    int frame = ClassicFrameWidth(bufferHeight, small);
    const int height = bufferHeight - frame - 1;
    const int lines = text->bottom - text->top;
    if (height < 8 || height > 200 || lines <= 0 || text->top < frame ||
        text->bottom > bufferHeight) {
        return;
    }
    frame += frame == kThinFrame;
    OffsetRect(text, 0, frame + (height - lines) / 2 - text->top);
    // With an icon, there's a square for it first.
    int left = frame + 2;
    if (text->left >= frame + 16) {
        left += height;
    }
    if (left < text->right && text->left - left <= 24) {
        text->left = left;
    }
}

bool PaintClassic(HDC dc, int part, int state, RECT rc) {
    bool caption = IsCaptionPart(part);
    bool active = caption || part <= kSmallFrameBottom ? state == 1 : state <= 4;
    const auto& c = active ? GetPalette().active : GetPalette().inactive;
    int height = rc.bottom - rc.top;

    if (caption) {
        bool thin = false;
        if (part != kMaxCaption && part != kSmallMaxCaption) {
            bool minimized = part == kMinCaption || part == kSmallMinCaption;
            Fill(dc, rc.left, rc.top, rc.right, rc.bottom, c.border);
            ClassicEdge(dc, rc, true, true, true, minimized);
            bool small = part == kSmallCaption || part == kSmallMinCaption;
            int inset = minimized ? std::max(3, MulDiv(height, 4, 23))
                                  : ClassicFrameWidth(height, small);
            // The title bar moves down by one pixel, over the line below it. So
            // the frame is 4 pixels everywhere and the title bar keeps its height.
            thin = !minimized && inset == kThinFrame;
            inset += thin;
            rc.left += inset;
            rc.top += inset;
            rc.right -= inset;
            if (minimized) {
                rc.bottom -= inset;
            }
        }
        // The line between the title bar and the window contents.
        if (part != kMinCaption && part != kSmallMinCaption && !thin) {
            Fill(dc, rc.left, rc.bottom - 1, rc.right, rc.bottom, c.border);
            rc.bottom--;
        }
        ClassicGradient(dc, rc, active);
        return true;
    }

    if (part <= kSmallFrameBottom) {
        Fill(dc, rc.left, rc.top, rc.right, rc.bottom, c.border);
        bool left = part == kFrameLeft || part == kSmallFrameLeft;
        bool right = part == kFrameRight || part == kSmallFrameRight;
        ClassicEdge(dc, rc, !right, false, !left, !left && !right);
        return true;
    }

    return PaintClassicButton(dc, part, state, rc);
}

// Paints one part of the frame. Returns false to let Windows do it.
bool DrawPart(HDC dc, int part, int state, const RECT& rc, const RECT* clip) {
    if (!dc || !IsPaintedPart(part) || state < 1 || state > 8) {
        return false;
    }
    // The limit rejects garbage. No monitor setup gets near it.
    LONGLONG width = static_cast<LONGLONG>(rc.right) - rc.left;
    LONGLONG height = static_cast<LONGLONG>(rc.bottom) - rc.top;
    if (width <= 0 || height <= 0 || width > 32767 || height > 32767) {
        return false;
    }
    if (IsCaptionPart(part) && height > 400) {
        return false;
    }

    DcState saved(dc);
    if (!saved) {
        return false;
    }
    if (clip) {
        IntersectClipRect(dc, clip->left, clip->top, clip->right, clip->bottom);
    }

    if (g_settings.scheme == Scheme::kClassic) {
        return PaintClassic(dc, part, state, rc);
    }
    return Luna10::Paint(dc, part, state, rc);
}

// The outline used when the corners are rounded. The caller owns the region.
HRGN CreateCaptionRegion(const RECT& rc) {
    int height = rc.bottom - rc.top;
    HRGN region = CreateRectRgnIndirect(&rc);
    if (!region) {
        return nullptr;
    }
    for (int y = 0; y < height; y++) {
        int inset = CornerInset(height, y);
        if (inset <= 0) {
            break;
        }
        const RECT cuts[] = {
            {rc.left, rc.top + y, rc.left + inset, rc.top + y + 1},
            {rc.right - inset, rc.top + y, rc.right, rc.top + y + 1}};
        for (const RECT& cut : cuts) {
            if (HRGN cutRegion = CreateRectRgnIndirect(&cut)) {
                CombineRgn(region, region, cutRegion, RGN_DIFF);
                DeleteObject(cutRegion);
            }
        }
    }
    return region;
}

}  // namespace Paint

////////////////////////////////////////////////////////////////////////////////
// Window contents: buttons, boxes, scroll bars, tabs, menus and so on
////////////////////////////////////////////////////////////////////////////////
//
// Every part is drawn into a small 32-bit bitmap with real transparency and then
// blended onto the target. Plain GDI drawing would leave holes in the buffers of
// apps which use transparency themselves. Large parts are drawn small, and their
// middle is stretched, so the cost doesn't depend on the size of a window.

namespace Controls {

using namespace Paint;

enum class Kind : BYTE {
    kUnknown,  // Not looked up yet.
    kOther,    // Left to Windows.
    kWindow,   // Frames, handled above.
    kButton,
    kScrollBar,
    kEdit,
    kList,
    kTree,
    kCombo,
    kTab,
    kProgress,
    kTrackBar,
    kHeader,
    kSpin,
    kToolbar,
    kRebar,
    kStatus,
    kMenu,
    kTooltip,
};

struct Look {
    unsigned buttonBorder, buttonMid, buttonEnd;
    unsigned fieldBorder, disabledBorder;
    unsigned hotLight, hotDark;                // Ring of a hovered button.
    unsigned focusLight, focusDark;            // Ring of the default button.
    unsigned barLight, barDark, barBorder;     // Scroll bar pieces.
    unsigned barRing, barInk;                  // Their inner line, darkest color.
    unsigned barHotLight, barHotDark;
    unsigned barDownLight, barDownDark;
    unsigned glyph;
    unsigned select, selectText, shadow, groupText;
};

constexpr Look kLookBlue = {
    0x003C74, 0xECEBE5, 0xD8D0C4, 0x7F9DB9, 0xC9C7BA, 0xFFF0CF,
    0xE5A01A, 0xCEE7FF, 0x89ADE4, 0xE1EAFE, 0xB9CCF9, 0xA9BFF0, 0xFFFFFF,
    0x4D6185, 0xFDFFFF, 0xB9DAFB, 0x8FAEF6, 0xD2DEFD, 0x4D6185, 0x316AC5, 0xFFFFFF, 0xACA899,
    0x0046D5};
constexpr Look kLookOlive = {
    0x376206, 0xF6F3E4, 0xE0D7BE, 0xA4B97F, 0xC9C7BA, 0xFCC57E,
    0xE3914F, 0xC2D18F, 0x90A95C, 0xACBC96, 0x94A674, 0x8E997D, 0xC2D0AF,
    0x4A5730, 0xC6D4B0, 0xA9BC87, 0x7F9160, 0x9BAD7C, 0xFFFFFF, 0x93A070, 0xFFFFFF, 0xACA899,
    0x99540A};
constexpr Look kLookSilver = {
    0x003C74, 0xEEEDF2, 0xC6C5D7, 0xA5ACB2, 0xC4C3BF, 0xFFF0CF,
    0xE5A01A, 0xCEE7FF, 0x89ADE4, 0xFFFFFF, 0xC5C5D3, 0x94959B, 0xFFFFFF,
    0x3F3D3D, 0xFFFFFF, 0xD9DAE6, 0xA8A7B8, 0xDCDCE6, 0x3F3D3D, 0xB2B4BF, 0x000000, 0x9D9DA1,
    0x0046D5};
constexpr Look kLookClassic = {
    0x404040, 0xD4D0C8, 0xD4D0C8, 0x808080, 0x808080, 0xD4D0C8,
    0xD4D0C8, 0xD4D0C8, 0xD4D0C8, 0xD4D0C8, 0xD4D0C8, 0x808080, 0xFFFFFF,
    0x000000, 0xD4D0C8, 0xD4D0C8, 0xD4D0C8, 0xD4D0C8, 0x000000, 0x0A246A, 0xFFFFFF, 0x808080,
    0x000000};

const Look& GetLook() {
    switch (g_settings.scheme) {
        case Scheme::kOlive:
            return kLookOlive;
        case Scheme::kSilver:
            return kLookSilver;
        case Scheme::kClassic:
            return kLookClassic;
        default:
            return kLookBlue;
    }
}

// A bitmap which is reused by later calls. Memory DCs belong to threads, so those
// are made for each call.
struct Surface {
    std::atomic<bool> busy;
    HBITMAP bitmap;
    DWORD* bits;
    int width, height;

    bool Reserve(int w, int h) {
        if (bitmap && width >= w && height >= h) {
            return true;
        }
        w = std::max((w + 63) & ~63, width);
        h = std::max((h + 31) & ~31, height);
        Free();
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* memory = nullptr;
        bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &memory,
                                  nullptr, 0);
        if (!bitmap || !memory) {
            Free();
            return false;
        }
        bits = static_cast<DWORD*>(memory);
        width = w;
        height = h;
        return true;
    }
    void Free() {
        if (bitmap) {
            DeleteObject(bitmap);
        }
        bitmap = nullptr;
        bits = nullptr;
        width = height = 0;
    }
};
constinit Surface g_surfaces[4]{};

// Once no hook can run anymore.
void FreeSurfaces() {
    for (Surface& surface : g_surfaces) {
        if (!surface.busy.exchange(true)) {
            surface.Free();
            surface.busy = false;
        }
    }
}

// Coordinates are in pixels, and pixel (x, y) covers x to x+1 and y to y+1.
class Canvas {
   public:
    Canvas(DWORD* bits, int stride, int width, int height)
        : w(width), h(height), bits_(bits), stride_(stride) {
        for (int y = 0; y < h; y++) {
            memset(bits_ + y * stride_, 0, w * sizeof(DWORD));
        }
    }

    const int w, h;

    void Blend(int x, int y, Color c, float alpha = 1) {
        if (x < 0 || y < 0 || x >= w || y >= h || alpha <= 0.004f) {
            return;
        }
        DWORD& pixel = bits_[y * stride_ + x];
        if (alpha >= 0.996f) {
            pixel = 0xFF000000 | Byte(c.r) << 16 | Byte(c.g) << 8 | Byte(c.b);
            return;
        }
        float rest = 1 - alpha;
        auto mix = [&](float value, int shift) {
            return Byte(value * alpha + ((pixel >> shift) & 255) * rest) << shift;
        };
        pixel = mix(255, 24) | mix(c.r, 16) | mix(c.g, 8) | mix(c.b, 0);
    }

    void Rect(int left, int top, int right, int bottom, Color c) {
        for (int y = std::max(top, 0); y < std::min(bottom, h); y++) {
            for (int x = std::max(left, 0); x < std::min(right, w); x++) {
                Blend(x, y, c);
            }
        }
    }
    void Rect(int left, int top, int right, int bottom, unsigned rgb) {
        Rect(left, top, right, bottom, Hex(rgb));
    }

    // color(x, y) gives the color of a pixel.
    template <typename F>
    void Round(int left, int top, int right, int bottom, float radius, F color) {
        for (int y = std::max(top, 0); y < std::min(bottom, h); y++) {
            for (int x = std::max(left, 0); x < std::min(right, w); x++) {
                Blend(x, y, color(x, y),
                      Cover(left, top, right, bottom, radius, x, y));
            }
        }
    }

    // Only the outline, line pixels wide.
    template <typename F>
    void Ring(int left, int top, int right, int bottom, float radius, int line,
              F color) {
        for (int y = std::max(top, 0); y < std::min(bottom, h); y++) {
            for (int x = std::max(left, 0); x < std::min(right, w); x++) {
                float inner =
                    Cover(left + line, top + line, right - line, bottom - line,
                          std::max(radius - line, 0.0f), x, y);
                if (inner < 1) {
                    float outer = Cover(left, top, right, bottom, radius, x, y);
                    Blend(x, y, color(x, y), outer * (1 - inner));
                }
            }
        }
    }

    // The two-pixel edges of the classic look.
    void Bevel(int left, int top, int right, int bottom, unsigned outerLight,
               unsigned outerDark, unsigned innerLight, unsigned innerDark) {
        Rect(left, top, right - 1, top + 1, outerLight);
        Rect(left, top, left + 1, bottom - 1, outerLight);
        Rect(left, bottom - 1, right, bottom, outerDark);
        Rect(right - 1, top, right, bottom, outerDark);
        left++, top++, right--, bottom--;
        Rect(left, top, right - 1, top + 1, innerLight);
        Rect(left, top, left + 1, bottom - 1, innerLight);
        Rect(left, bottom - 1, right, bottom, innerDark);
        Rect(right - 1, top, right, bottom, innerDark);
    }

   private:
    static DWORD Byte(float value) {
        return static_cast<DWORD>(std::clamp(value, 0.0f, 255.0f) + 0.5f);
    }

    static float Cover(int left, int top, int right, int bottom, float radius,
                       int x, int y) {
        if (x < left || y < top || x >= right || y >= bottom) {
            return 0;
        }
        radius = std::min(
            {radius, (right - left) / 2.0f, (bottom - top) / 2.0f});
        float px = x + 0.5f, py = y + 0.5f;
        float dx = std::max({left + radius - px, px - (right - radius), 0.0f});
        float dy = std::max({top + radius - py, py - (bottom - radius), 0.0f});
        if (dx <= 0 || dy <= 0) {
            return 1;
        }
        return std::clamp(radius + 0.5f - std::sqrt(dx * dx + dy * dy), 0.0f,
                          1.0f);
    }

    DWORD* bits_;
    int stride_;
};

// Draws a part through a canvas. If a limit is given, a part larger than that is
// drawn at the limit, and the row or column in its middle is stretched.
template <typename F>
bool Render(HDC dc, const RECT& rc, int limitX, int limitY, F draw) {
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    int w = limitX ? std::min(width, limitX) : width;
    int h = limitY ? std::min(height, limitY) : height;
    if (w > 4096 || h > 4096 || w * h > 1024 * 1024) {
        return false;
    }

    Surface own{};
    Surface* surface = &own;
    for (Surface& candidate : g_surfaces) {
        if (!candidate.busy.exchange(true)) {
            surface = &candidate;
            break;
        }
    }
    bool ok = false;
    HDC memory = surface->Reserve(w, h) ? CreateCompatibleDC(dc) : nullptr;
    if (memory) {
        GdiFlush();
        Canvas canvas(surface->bits, surface->width, w, h);
        draw(canvas);

        HGDIOBJ old = SelectObject(memory, surface->bitmap);
        // The parts before, in and after the stretched middle.
        const int midX = w / 2, midY = h / 2;
        const int fromX[] = {0, midX, midX + 1, w};
        const int fromY[] = {0, midY, midY + 1, h};
        const int toX[] = {0, midX, width - (w - midX - 1), width};
        const int toY[] = {0, midY, height - (h - midY - 1), height};
        const int stepX = w == width ? 3 : 1;
        const int stepY = h == height ? 3 : 1;
        constexpr BLENDFUNCTION kBlend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = true;
        for (int j = 0; j < 3; j += stepY) {
            for (int i = 0; i < 3; i += stepX) {
                int sw = fromX[i + stepX] - fromX[i];
                int sh = fromY[j + stepY] - fromY[j];
                int dw = toX[i + stepX] - toX[i];
                int dh = toY[j + stepY] - toY[j];
                if (sw > 0 && sh > 0 && dw > 0 && dh > 0) {
                    ok &= GdiAlphaBlend(dc, rc.left + toX[i], rc.top + toY[j],
                                        dw, dh, memory, fromX[i], fromY[j], sw,
                                        sh, kBlend) != FALSE;
                }
            }
        }
        SelectObject(memory, old);
        DeleteDC(memory);
    }
    if (surface == &own || surface->width * surface->height > 512 * 512) {
        surface->Free();
    }
    surface->busy = false;
    return ok;
}

enum class Arrow { kUp, kDown, kLeft, kRight };

// thick 0 gives a filled triangle, otherwise it's a chevron like in XP's scroll
// bars. size is half the width.
void DrawArrow(Canvas& c, float cx, float cy, Arrow direction, float size,
               float thick, Color color) {
    float depth = thick > 0 ? size + thick : size + 1;
    bool upright = direction == Arrow::kUp || direction == Arrow::kDown;
    bool flip = direction == Arrow::kUp || direction == Arrow::kLeft;
    int reach = static_cast<int>(size + thick) + 3;
    for (int y = static_cast<int>(cy) - reach; y <= cy + reach; y++) {
        for (int x = static_cast<int>(cx) - reach; x <= cx + reach; x++) {
            float across = std::abs((upright ? x - cx : y - cy) + 0.5f);
            float along = (upright ? y - cy : x - cx) + 0.5f;
            along = (flip ? -along : along) + depth / 2;
            float tip = depth - across;
            float base = thick > 0 ? tip - thick - 0.5f : 0;
            float cover = std::clamp(size + 1 - across, 0.0f, 1.0f) *
                          std::clamp(tip - along + 0.5f, 0.0f, 1.0f) *
                          std::clamp(along - base + 0.5f, 0.0f, 1.0f);
            c.Blend(x, y, color, cover);
        }
    }
}

class Painter {
   public:
    Painter(HDC dc, const RECT& rc, float scale, COLORREF page)
        : dc_(dc),
          rc_(rc),
          s_(scale),
          line_(std::max(1, static_cast<int>(scale + 0.3f))),
          k_(GetLook()),
          face_(FromColorRef(GetSysColor(COLOR_3DFACE))),
          page_(page == CLR_INVALID ? Hex(0xF9F9F9) : FromColorRef(page)),
          classic_(g_settings.scheme == Scheme::kClassic) {}

    bool Button(int part, int state) {
        switch (part) {
            case 1:   // BP_PUSHBUTTON
            case 11:  // BP_PUSHBUTTONDROPDOWN
                return PushButton(state);
            case 2:  // BP_RADIOBUTTON
                return state <= 8 && Box(state, true);
            case 3:  // BP_CHECKBOX
                return state <= 12 && Box(state, false);
            case 4:  // BP_GROUPBOX
                return Render(dc_, rc_, 32, 32, [&](Canvas& c) {
                    if (classic_) {
                        c.Ring(1, 1, c.w, c.h, 0, 1, Flat(0xFFFFFF));
                        c.Ring(0, 0, c.w - 1, c.h - 1, 0, 1, Flat(0x808080));
                    } else {
                        c.Ring(0, 0, c.w, c.h, 4 * s_, line_, Flat(0xD0D0BF));
                    }
                });
        }
        return false;
    }

    bool ScrollBar(int part, int state) {
        switch (part) {
            case 1: {  // SBP_ARROWBTN
                if (state > 20) {
                    return false;
                }
                int kind = state > 16 ? state - 17 : (state - 1) / 4;
                int look = state > 16 ? 1 : (state - 1) % 4 + 1;
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    Track(c, kind < 2);
                    BarPiece(c, 0, 0, c.w, c.h, look, kind < 2);
                    BarArrow(c, c.w / 2.0f, c.h / 2.0f,
                             static_cast<Arrow>(kind), look);
                });
            }
            case 2:    // SBP_THUMBBTNHORZ
            case 3: {  // SBP_THUMBBTNVERT
                bool vertical = part == 3;
                int length = vertical ? Height() : Width();
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    Track(c, vertical);
                    BarPiece(c, 0, 0, c.w, c.h, state, vertical);
                    if (!classic_ && length >= 18 * s_) {
                        Grip(c, vertical, state);
                    }
                });
            }
            case 4:  // Tracks
            case 5:
                return Render(dc_, rc_, classic_ ? 0 : 8, 0, [&](Canvas& c) {
                    Track(c, false, state == 3);
                });
            case 6:
            case 7:
                return Render(dc_, rc_, 0, classic_ ? 0 : 8, [&](Canvas& c) {
                    Track(c, true, state == 3);
                });
            case 8:  // The grip is part of the thumb here.
            case 9:
                return true;
            case 10:  // SBP_SIZEBOX
                return SizeGrip(state != 2 && state != 6, true);
            case 11:
                return Plain(face_);
        }
        return false;
    }

    bool Edit(int part, int state) {
        if (part < 0 || part > 9 || part == 2) {
            return false;
        }
        bool border = part != 3 && part != 4;
        // The disabled state has different numbers in each part.
        bool disabled = part == 1 ? state == 4 : part == 5 ? state == 3
                                    : part >= 6 && state == 4;
        return Field(border, disabled);
    }

    bool Combo(int part, int state) {
        switch (part) {
            case 1:    // CP_DROPDOWNBUTTON
            case 6:    // CP_DROPDOWNBUTTONRIGHT
            case 7: {  // CP_DROPDOWNBUTTONLEFT
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    int inset = part == 1 ? line_ : 2 * line_;
                    int left = part == 7 ? inset : 0;
                    int right = c.w - (part == 6 ? inset : part == 1 ? line_ : 0);
                    if (part == 1) {
                        left = line_;
                    }
                    BarPiece(c, left, inset, right, c.h - inset, state, true);
                    BarArrow(c, (left + right) / 2.0f, c.h / 2.0f, Arrow::kDown,
                             state);
                });
            }
            case 4:  // CP_BORDER
            case 5:  // CP_READONLY
                return Field(true, state == 4);
        }
        return false;
    }

    bool Tab(int part, int state) {
        if (part == 9) {  // TABP_PANE
            return Render(dc_, rc_, 8, 8, [&](Canvas& c) {
                Page(c);
                if (classic_) {
                    c.Bevel(0, 0, c.w, c.h, 0xFFFFFF, 0x404040, 0xD4D0C8,
                            0x808080);
                } else {
                    c.Ring(0, 0, c.w, c.h, 0, line_, Flat(0x919B9C));
                }
            });
        }
        if (part == 10) {  // TABP_BODY
            return Render(dc_, rc_, 8, 8, [&](Canvas& c) { Page(c); });
        }
        if (part < 1 || part > 8) {
            return false;
        }
        bool selected = state == 3 || state == 5;
        return Render(dc_, rc_, 32, 0, [&](Canvas& c) {
            if (classic_) {
                c.Round(0, 0, c.w, c.h + 4, 2, Flat(0xD4D0C8));
                c.Rect(2, 0, c.w - 2, 1, 0xFFFFFF);
                c.Rect(0, 2, 1, c.h, 0xFFFFFF);
                c.Rect(c.w - 1, 2, c.w, c.h, 0x404040);
                c.Rect(c.w - 2, 1, c.w - 1, c.h, 0x808080);
                return;
            }
            int bottom = c.h + static_cast<int>(4 * s_);  // No lower corners.
            auto edge = Flat(selected ? 0x919B9C : 0x91A7B4);
            c.Round(0, 0, c.w, bottom, 3 * s_, edge);
            c.Round(line_, line_, c.w - line_, bottom, 2 * s_,
                    [&](int, int y) {
                        constexpr Luna10::Stop kStops[] = {{0, 0xFFFFFF},
                                                           {0.26f, 0xFAFAF9},
                                                           {0.95f, 0xF0F0EA},
                                                           {1, 0xECEBE5}};
                        return selected ? page_
                               : state == 4
                                   ? Hex(0xF5F4EA)
                                   : Luna10::Gradient(kStops, At(y, c.h));
                    });
            if (selected || state == 2) {
                int accent = 3 * line_;
                c.Round(0, 0, c.w, bottom, 3 * s_, [&](int x, int y) {
                    return y < line_ ? Hex(0xE68B2C)
                           : y < accent ? Hex(0xFFC73C)
                           : x < line_ || x >= c.w - line_ ? edge(x, y)
                           : selected ? page_ : Hex(0xFCFCFE);
                });
            }
        });
    }

    bool Progress(int part, int state) {
        bool vertical = part == 2 || part == 4 || part == 6 || part == 12;
        switch (part) {
            case 1:  // PP_BAR
            case 2:
            case 11:  // PP_TRANSPARENTBAR
            case 12:
                return Render(dc_, rc_, 32, 32, [&](Canvas& c) {
                    if (classic_) {
                        c.Rect(0, 0, c.w, c.h, 0xD4D0C8);
                        c.Bevel(0, 0, c.w, c.h, 0x808080, 0xFFFFFF, 0xD4D0C8,
                                0xD4D0C8);
                        return;
                    }
                    c.Round(0, 0, c.w, c.h, 3 * s_, Flat(0x686868));
                    c.Round(line_, line_, c.w - line_, c.h - line_, 2 * s_,
                            Flat(0xBEBEBE));
                    c.Round(2 * line_, 2 * line_, c.w - line_, c.h - line_,
                            2 * s_, Flat(0xFFFFFF));
                });
            case 3:  // PP_CHUNK, PP_FILL and the upright versions
            case 4:
            case 5:
            case 6:
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    Chunks(c, vertical, part >= 5 ? state : 1);
                });
        }
        return false;
    }

    bool TrackBar(int part, int state) {
        if (part == 1 || part == 2) {
            return Render(dc_, rc_, 16, 16, [&](Canvas& c) {
                if (classic_) {
                    c.Rect(0, 0, c.w, c.h, 0xFFFFFF);
                    c.Bevel(0, 0, c.w, c.h, 0x808080, 0xFFFFFF, 0x404040,
                            0xD4D0C8);
                } else {
                    c.Round(0, 0, c.w, c.h, s_, Flat(0x9D9C99));
                    c.Round(line_, line_, c.w - line_, c.h - line_, 0,
                            Flat(0xF0F0EA));
                }
            });
        }
        if (part < 3 || part > 8) {
            return false;
        }
        return Render(dc_, rc_, 0, 0,
                      [&](Canvas& c) { Slider(c, part, state); });
    }

    bool Header(int part, int state) {
        if (part == 4) {  // HP_HEADERSORTARROW
            return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                DrawArrow(c, c.w / 2.0f, c.h / 2.0f,
                          state == 1 ? Arrow::kUp : Arrow::kDown, 3 * s_, 0,
                          Hex(k_.shadow));
            });
        }
        if (part > 3) {
            return false;
        }
        int look = state < 1 ? 1 : (state - 1) % 3 + 1;
        return Render(dc_, rc_, 16, 24, [&](Canvas& c) {
            if (classic_) {
                c.Rect(0, 0, c.w, c.h, 0xD4D0C8);
                if (look == 3) {
                    c.Ring(0, 0, c.w, c.h, 0, 1, Flat(0x808080));
                } else {
                    c.Bevel(0, 0, c.w, c.h, 0xFFFFFF, 0x404040, 0xD4D0C8,
                            0x808080);
                }
                return;
            }
            Color face = Hex(g_settings.scheme == Scheme::kSilver ? 0xF0EFF4
                                                                  : 0xEBEADB);
            Color fill = look == 2   ? Hex(0xFAF8F3)
                         : look == 3 ? Mix(face, Hex(0xC5C3B2), 0.45f)
                                     : face;
            c.Rect(0, 0, c.w, c.h, fill);
            const unsigned normal[] = {0xCBC7B8, 0xD6D2C2, 0xE2DECD};
            const unsigned hot[] = {0xE79717, 0xF9B119, 0xFCD06C};
            for (int i = 0; i < 3 && look != 3; i++) {
                c.Rect(0, c.h - (i + 1) * line_, c.w, c.h - i * line_,
                       look == 2 ? hot[i] : normal[i]);
            }
            if (look == 1) {
                int top = 4 * line_, bottom = c.h - 6 * line_;
                c.Rect(c.w - 2 * line_, top, c.w - line_, bottom, 0xC7C5B2);
                c.Rect(c.w - line_, top, c.w, bottom, 0xFFFFFF);
            }
        });
    }

    bool Spin(int part, int state) {
        if (part < 1 || part > 4) {
            return false;
        }
        const Arrow arrows[] = {Arrow::kUp, Arrow::kDown, Arrow::kRight,
                                Arrow::kLeft};
        return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
            BarPiece(c, 0, 0, c.w, c.h, state, true);
            float size = std::min({3 * s_, c.w / 4.0f, c.h / 4.0f + 0.5f});
            DrawArrow(c, c.w / 2.0f, c.h / 2.0f, arrows[part - 1],
                      std::floor(size), 0, GlyphColor(state));
        });
    }

    bool Toolbar(int part, int state) {
        if (part == 5 || part == 6) {  // Separators
            return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                if (part == 5) {
                    int x = c.w / 2 - line_;
                    c.Rect(x, 2, x + line_, c.h - 2, k_.shadow);
                    if (classic_) {
                        c.Rect(x + line_, 2, x + 2 * line_, c.h - 2, 0xFFFFFF);
                    }
                } else {
                    int y = c.h / 2 - line_;
                    c.Rect(2, y, c.w - 2, y + line_, k_.shadow);
                }
            });
        }
        if (part < 1 || part > 7) {
            return false;
        }
        bool pressed = state == 3 || state == 5 || state == 6;
        bool raised = state == 2 || state == 8;
        if (part != 7 && (pressed || raised)) {
            bool ok = Render(dc_, rc_, 24, 0, [&](Canvas& c) {
                if (classic_) {
                    unsigned light = pressed ? 0x808080 : 0xFFFFFF;
                    unsigned dark = pressed ? 0xFFFFFF : 0x808080;
                    c.Rect(0, 0, c.w, c.h,
                           state == 5 ? 0xEAE8E4 : 0xD4D0C8);
                    c.Rect(0, 0, c.w, 1, light);
                    c.Rect(0, 0, 1, c.h, light);
                    c.Rect(0, c.h - 1, c.w, c.h, dark);
                    c.Rect(c.w - 1, 0, c.w, c.h, dark);
                    return;
                }
                c.Round(0, 0, c.w, c.h, 3 * s_,
                        Flat(pressed ? 0x9D9D92 : 0xCECEC3));
                Color top = Hex(state == 3   ? 0xDCDBCE
                                : state == 5 ? 0xFDFDFB
                                             : 0xFDFDFC);
                Color bottom = Hex(state == 3   ? 0xE6E5DA
                                   : state == 5 ? 0xF4F3EE
                                                : 0xECEBDF);
                c.Round(line_, line_, c.w - line_, c.h - line_, 2 * s_,
                        [&](int, int y) { return Mix(top, bottom, At(y, c.h)); });
            });
            if (!ok) {
                return false;
            }
        }
        if (part == 4 || part == 7) {  // TP_SPLITBUTTONDROPDOWN and the glyph
            return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                DrawArrow(c, c.w / 2.0f, c.h / 2.0f, Arrow::kDown, 2 * s_, 0,
                          Hex(state == 4 ? k_.shadow : 0x000000));
            });
        }
        return true;
    }

    bool Rebar(int part, int state) {
        switch (part) {
            case 0:
            case 6:  // RP_BACKGROUND
                return Render(dc_, rc_, 8, 0, [&](Canvas& c) {
                    Color end = face_;
                    Color start = classic_ ? end : Mix(end, kWhite, 0.55f);
                    c.Round(0, 0, c.w, c.h, 0, [&](int, int y) {
                        return Mix(start, end, At(y, c.h));
                    });
                });
            case 3:  // RP_BAND
                return true;
            case 1:  // RP_GRIPPER
            case 2:
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    if (classic_) {
                        bool upright = part == 1;
                        int w = upright ? std::min(c.w, 3) : c.w;
                        int h = upright ? c.h : std::min(c.h, 3);
                        c.Rect(0, 0, w, h, 0xD4D0C8);
                        c.Rect(0, 0, w, 1, 0xFFFFFF);
                        c.Rect(0, 0, 1, h, 0xFFFFFF);
                        c.Rect(w - 1, 0, w, h, 0x808080);
                        c.Rect(0, h - 1, w, h, 0x808080);
                        return;
                    }
                    int step = 4 * line_;
                    for (int at = step / 2;
                         at + 2 * line_ < (part == 1 ? c.h : c.w); at += step) {
                        int x = part == 1 ? line_ : at;
                        int y = part == 1 ? at : line_;
                        Dot(c, x, y);
                    }
                });
            case 4:  // RP_CHEVRON
            case 5:
                return Toolbar(1, state) && Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    float x = c.w / 2.0f;
                    float y = std::min(c.h / 2.0f, 7 * s_);
                    for (int i : {-2, 2}) {
                        DrawArrow(c, part == 4 ? x + i * s_ : x,
                                  part == 4 ? y : y + i * s_,
                                  part == 4 ? Arrow::kRight : Arrow::kDown,
                                  2 * s_, s_, Hex(0));
                    }
                });
        }
        return false;
    }

    bool Status(int part) {
        if (part == 0) {
            return Render(dc_, rc_, 8, 0, [&](Canvas& c) {
                c.Rect(0, 0, c.w, c.h, face_);
                if (!classic_) {
                    c.Rect(0, 0, c.w, line_, Mix(face_, Hex(0), 0.18f));
                    c.Rect(0, line_, c.w, 2 * line_,
                           Mix(face_, kWhite, 0.6f));
                }
            });
        }
        if (part == 1 || part == 2) {  // SP_PANE, SP_GRIPPERPANE
            return Render(dc_, rc_, 8, 0, [&](Canvas& c) {
                if (classic_) {
                    c.Rect(0, 0, c.w, 1, 0x808080);
                    c.Rect(0, 0, 1, c.h, 0x808080);
                    c.Rect(0, c.h - 1, c.w, c.h, 0xFFFFFF);
                    c.Rect(c.w - 1, 0, c.w, c.h, 0xFFFFFF);
                } else if (part == 1) {
                    c.Rect(c.w - 2 * line_, 2, c.w - line_, c.h - 2, k_.shadow);
                    c.Rect(c.w - line_, 2, c.w, c.h - 2, 0xFFFFFF);
                }
            });
        }
        return part == 3 && SizeGrip(true, false);
    }

    bool Menu(int part, int state) {
        // The thread which is drawing a selected item. Its check mark and arrow
        // are separate parts, which don't tell.
        static constinit std::atomic<DWORD> selectedOn{0};
        const DWORD thread = GetCurrentThreadId();
        bool selected = selectedOn == thread;
        Color text = Hex(selected ? k_.selectText : 0x000000);
        Color gray = Hex(k_.shadow);
        switch (part) {
            case 7:  // MENU_BARBACKGROUND
                return Plain(face_);
            case 8:  // MENU_BARITEM
                return state == 2 || state == 3 ? Plain(k_.select) : true;
            case 9:  // MENU_POPUPBACKGROUND
                return Plain(MenuColor());
            case 10:  // MENU_POPUPBORDERS
                return Render(dc_, rc_, 8, 8, [&](Canvas& c) {
                    c.Rect(0, 0, c.w, c.h, MenuColor());
                    if (classic_) {
                        c.Bevel(0, 0, c.w, c.h, 0xD4D0C8, 0x404040, 0xFFFFFF,
                                0x808080);
                    } else {
                        c.Ring(0, 0, c.w, c.h, 0, line_, Flat(k_.shadow));
                    }
                });
            case 11:  // MENU_POPUPCHECK
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    Color color = state == 2 || state == 4 ? gray : text;
                    if (state <= 2) {
                        Tick(c, color,
                             std::min(s_, std::min(c.w, c.h) / 13.0f));
                    } else {
                        Disc(c, 3 * s_, color);
                    }
                });
            case 12:  // MENU_POPUPCHECKBACKGROUND, only visible behind bitmaps
                return state != 3 || Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    c.Rect(0, 0, c.w, c.h, k_.select);
                    c.Rect(line_, line_, c.w - line_, c.h - line_,
                           Mix(Hex(k_.select), kWhite, 0.7f));
                });
            case 13:  // MENU_POPUPGUTTER
                return true;
            case 14:  // MENU_POPUPITEM
                selected = state == 2 || state == 4;
                selectedOn = selected ? thread : 0;
                return !selected || Plain(k_.select);
            case 15:  // MENU_POPUPSEPARATOR
                return Render(dc_, rc_, 8, 0, [&](Canvas& c) {
                    int y = (c.h - line_) / 2;
                    c.Rect(line_, y, c.w - line_, y + line_, k_.shadow);
                    if (classic_) {
                        c.Rect(1, y + 1, c.w - 1, y + 2, 0xFFFFFF);
                    }
                });
            case 16:  // MENU_POPUPSUBMENU
                return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
                    DrawArrow(c, c.w / 2.0f, c.h / 2.0f, Arrow::kRight, 3 * s_,
                              0, state == 2 ? gray : text);
                });
        }
        return false;
    }

    bool Tooltip(int part) {
        return part == 1 && Render(dc_, rc_, 8, 8, [&](Canvas& c) {
            c.Rect(0, 0, c.w, c.h, 0x000000);
            c.Rect(line_, line_, c.w - line_, c.h - line_, 0xFFFFE1);
        });
    }

    bool Tree(int part, int state) {
        if (part == 0) {
            return Field(true, false);
        }
        if (part != 2 && part != 4) {  // TVP_GLYPH, TVP_HOTGLYPH
            return false;
        }
        return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
            int size = static_cast<int>(9 * s_) | 1;
            int x = (c.w - size) / 2, y = (c.h - size) / 2;
            int end = size - line_, mid = (size - line_) / 2;
            c.Rect(x, y, x + size, y + size, classic_ ? 0x808080 : 0x7898B5);
            for (int j = line_; j < end; j++) {
                for (int i = line_; i < end; i++) {
                    float at = (i + j - 2.0f * line_) / (2 * (end - line_));
                    c.Blend(x + i, y + j,
                            classic_ ? kWhite
                                     : Mix(kWhite, Hex(0xC0B8A8), at * at));
                }
            }
            int pad = 2 * line_;
            c.Rect(x + pad, y + mid, x + size - pad, y + mid + line_, 0u);
            if (state == 1) {  // Closed
                c.Rect(x + mid, y + pad, x + mid + line_, y + size - pad, 0u);
            }
        });
    }

   private:
    struct Flat {
        explicit Flat(unsigned rgb) : color(Hex(rgb)) {}
        Color operator()(int, int) const { return color; }
        Color color;
    };

    int Width() const { return rc_.right - rc_.left; }
    int Height() const { return rc_.bottom - rc_.top; }
    static float At(int y, int size) {
        return size > 1 ? static_cast<float>(y) / (size - 1) : 0;
    }
    Color MenuColor() const { return Hex(classic_ ? 0xD4D0C8 : 0xFFFFFF); }
    Color GlyphColor(int state) const {
        return state == 4 ? Hex(classic_ ? 0x808080 : 0xC9C9C2)
                          : Hex(k_.glyph);
    }

    static Color FromColorRef(COLORREF c) {
        return {static_cast<float>(GetRValue(c)),
                static_cast<float>(GetGValue(c)),
                static_cast<float>(GetBValue(c))};
    }

    bool Plain(unsigned rgb) { return Plain(Hex(rgb)); }
    bool Plain(Color color) {
        return Render(dc_, rc_, 2, 2, [&](Canvas& c) {
            c.Rect(0, 0, c.w, c.h, color);
        });
    }

    bool PushButton(int state) {
        bool pressed = state == 3, disabled = state == 4;
        return Render(dc_, rc_, 32, 0, [&](Canvas& c) {
            if (classic_) {
                int edge = state >= 5 ? 1 : 0;  // The default button.
                c.Rect(0, 0, c.w, c.h, 0u);
                c.Rect(edge, edge, c.w - edge, c.h - edge, 0xD4D0C8);
                if (pressed) {
                    c.Ring(0, 0, c.w, c.h, 0, 1, Flat(0x808080));
                } else {
                    c.Bevel(edge, edge, c.w - edge, c.h - edge, 0xFFFFFF,
                            0x404040, 0xD4D0C8, 0x808080);
                }
                return;
            }
            const Luna10::Stop normal[] = {
                {0, 0xFFFFFF}, {0.86f, k_.buttonMid}, {1, k_.buttonEnd}};
            constexpr Luna10::Stop kPressed[] = {{0, 0xCDCAC3},
                                                 {0.08f, 0xE3E3DB},
                                                 {0.94f, 0xE5E5DE},
                                                 {1, 0xF2F2F1}};
            c.Round(0, 0, c.w, c.h, 3 * s_,
                    Flat(disabled ? k_.disabledBorder : k_.buttonBorder));
            c.Round(line_, line_, c.w - line_, c.h - line_, 2 * s_,
                    [&](int, int y) {
                        float at = At(y - line_, c.h - 2 * line_);
                        return disabled  ? Hex(0xF5F4EA)
                               : pressed ? Luna10::Gradient(kPressed, at)
                                         : Luna10::Gradient(normal, at);
                    });
            if (state == 2 || state >= 5) {
                Color light = Hex(state == 2 ? k_.hotLight : k_.focusLight);
                Color dark = Hex(state == 2 ? k_.hotDark : k_.focusDark);
                c.Ring(line_, line_, c.w - line_, c.h - line_, 2 * s_, 2 * line_,
                       [&](int, int y) { return Mix(light, dark, At(y, c.h)); });
            }
        });
    }

    // Check boxes and radio buttons. The shapes are in units of XP's 13x13 box.
    bool Box(int state, bool round) {
        int look = (state - 1) % 4 + 1;
        int mark = (state - 1) / 4;  // 0 none, 1 checked, 2 mixed
        int size = std::min(Width(), Height());
        RECT box{rc_.left + (Width() - size) / 2, rc_.top + (Height() - size) / 2,
                 0, 0};
        box.right = box.left + size;
        box.bottom = box.top + size;
        return Render(dc_, box, 0, 0, [&](Canvas& c) {
            float unit = size / 13.0f;
            float radius = round ? size / 2.0f : 0;
            Color green = Hex(look == 4 ? 0xCAC8BB : 0x21A121);
            if (classic_) {
                Color back = Hex(look >= 3 ? 0xD4D0C8 : 0xFFFFFF);
                if (round) {
                    c.Round(0, 0, size, size, radius, [&](int x, int y) {
                        return Hex(x + y < size ? 0x808080 : 0xFFFFFF);
                    });
                    c.Round(1, 1, size - 1, size - 1, radius - 1,
                            [&](int x, int y) {
                                return Hex(x + y < size ? 0x404040 : 0xD4D0C8);
                            });
                    c.Round(2, 2, size - 2, size - 2, radius - 2,
                            [&](int, int) { return back; });
                } else {
                    c.Rect(0, 0, size, size, back);
                    c.Bevel(0, 0, size, size, 0x808080, 0xFFFFFF, 0x404040,
                            0xD4D0C8);
                }
                green = Hex(look == 4 || mark == 2 ? 0x808080 : 0x000000);
            } else {
                c.Round(0, 0, size, size, radius,
                        Flat(look == 4 ? 0xCAC8BB
                             : g_settings.scheme == Scheme::kOlive ? 0x4E6B1F
                                                                   : 0x1C5180));
                Color from = Hex(look == 3   ? 0xB0B0A7
                                 : look == 4 ? 0xFFFFFF
                                             : 0xDCDCD7);
                Color to = Hex(look == 3 ? 0xE3E1D2 : 0xFFFFFF);
                c.Round(line_, line_, size - line_, size - line_,
                        std::max(radius - line_, 0.0f), [&](int x, int y) {
                            return Mix(from, to, (x + y) / (2.0f * size));
                        });
                if (look == 2) {
                    c.Ring(line_, line_, size - line_, size - line_,
                           std::max(radius - line_, 0.0f), 2 * line_,
                           [&](int x, int y) {
                               return Mix(Hex(0xFEDF9C), Hex(0xF8B636),
                                          (x + y) / (2.0f * size));
                           });
                }
            }
            if (mark == 1 && round) {
                Disc(c, 2.6f * unit, green);
            } else if (mark == 1) {
                Tick(c, green, unit);
            } else if (mark == 2) {
                int inset = static_cast<int>(3 * unit + 0.5f);
                c.Rect(inset, inset, size - inset, size - inset,
                       Mix(green, kWhite, look == 4 || classic_ ? 0 : 0.35f));
            }
        });
    }

    // XP's check mark: 7 columns, each 3 pixels high, centered.
    void Tick(Canvas& c, Color color, float unit) {
        float left = (c.w - 13 * unit) / 2, top = (c.h - 13 * unit) / 2;
        for (int y = 0; y < c.h; y++) {
            for (int x = 0; x < c.w; x++) {
                float u = (x + 0.5f - left) / unit - 0.5f;
                float v = (y + 0.5f - top) / unit;
                float half = 0.5f / unit;
                float from = u < 5 ? u + 2 : 12 - u;
                float cover = std::clamp((std::min(v + half, from + 3) -
                                          std::max(v - half, from)) /
                                             (2 * half),
                                         0.0f, 1.0f) *
                              std::clamp((std::min(u + half, 9.5f) -
                                          std::max(u - half, 2.5f)) /
                                             (2 * half),
                                         0.0f, 1.0f);
                c.Blend(x, y, color, cover);
            }
        }
    }

    void Disc(Canvas& c, float radius, Color color) {
        for (int y = 0; y < c.h; y++) {
            for (int x = 0; x < c.w; x++) {
                float dx = x + 0.5f - c.w / 2.0f, dy = y + 0.5f - c.h / 2.0f;
                c.Blend(x, y, color,
                        std::clamp(radius + 0.5f - std::sqrt(dx * dx + dy * dy),
                                   0.0f, 1.0f));
            }
        }
    }

    bool Field(bool border, bool disabled) {
        return Render(dc_, rc_, 8, 8, [&](Canvas& c) {
            c.Rect(0, 0, c.w, c.h,
                   disabled ? Mix(face_, kWhite, classic_ ? 0 : 0.5f)
                            : kWhite);
            if (border && classic_) {
                c.Bevel(0, 0, c.w, c.h, 0x808080, 0xFFFFFF, 0x404040, 0xD4D0C8);
            } else if (border) {
                c.Ring(0, 0, c.w, c.h, 0, line_,
                       Flat(disabled ? k_.disabledBorder : k_.fieldBorder));
            }
        });
    }

    // The color that Windows itself uses for the dialogs inside a tab control. It
    // reads that from the theme without any function which could be hooked.
    void Page(Canvas& c) { c.Rect(0, 0, c.w, c.h, page_); }

    void Track(Canvas& c, bool vertical, bool pressed = false) {
        c.Round(0, 0, c.w, c.h, 0, [&](int x, int y) {
            if (classic_) {
                // The dither pattern of classic scroll bars.
                Color color = Hex((x + y) & 1 ? 0xFFFFFF : 0xD4D0C8);
                return pressed ? Mix(color, Hex(0), 0.5f) : color;
            }
            int at = vertical ? x : y, size = vertical ? c.w : c.h;
            Color color = at < line_ || at >= size - line_
                              ? Hex(0xEEEDE5)
                              : Mix(Hex(0xF3F1EC), Hex(0xFEFEFB), At(at, size));
            return pressed ? Mix(color, Hex(k_.shadow), 0.4f) : color;
        });
    }

    // The common shape of scroll bar buttons, thumbs, combo box and spin buttons.
    void BarPiece(Canvas& c, int left, int top, int right, int bottom, int state,
                  bool vertical) {
        if (classic_) {
            c.Rect(left, top, right, bottom, 0xD4D0C8);
            if (state == 3) {
                c.Ring(left, top, right, bottom, 0, 1, Flat(0x808080));
            } else {
                c.Bevel(left, top, right, bottom, 0xD4D0C8, 0x404040, 0xFFFFFF,
                        0x808080);
            }
            return;
        }
        bool hot = state == 2, pressed = state == 3, disabled = state == 4;
        Color light = Hex(disabled  ? 0xF7F6F0
                          : pressed ? k_.barDownLight
                          : hot     ? k_.barHotLight
                                    : k_.barLight);
        Color dark = Hex(disabled  ? 0xECEBE2
                         : pressed ? k_.barDownDark
                         : hot     ? k_.barHotDark
                                   : k_.barDark);
        Color edge = disabled ? Hex(0xDAD8CB)
                     : pressed ? Mix(Hex(k_.barBorder), Hex(k_.barInk), 0.35f)
                               : Hex(k_.barBorder);
        c.Round(left, top, right, bottom, 2.5f * s_,
                [&](int, int) { return edge; });
        c.Round(left + line_, top + line_, right - line_, bottom - line_,
                1.5f * s_, Flat(disabled ? 0xFFFFFF : k_.barRing));
        float size = static_cast<float>(vertical ? right - left : bottom - top);
        c.Round(left + 2 * line_, top + 2 * line_, right - line_, bottom - line_,
                s_, [&](int x, int y) {
                    float at = (vertical ? x - left : y - top) / size;
                    // Buttons are shaded from corner to corner.
                    if (bottom - top < 1.6f * (right - left) &&
                        right - left < 1.6f * (bottom - top)) {
                        at = (static_cast<float>(x - left) / (right - left) +
                              static_cast<float>(y - top) / (bottom - top)) /
                             2;
                    }
                    return Mix(light, dark, at);
                });
    }

    void BarArrow(Canvas& c, float x, float y, Arrow direction, int state) {
        if (state == 3 && classic_) {
            x++, y++;
        }
        // Small bars get a smaller arrow.
        float size = std::min(3 * s_, std::min(c.w, c.h) / 5.0f);
        DrawArrow(c, x, y, direction, size, classic_ ? 0 : 1.5f * s_,
                  GlyphColor(state));
    }

    void Grip(Canvas& c, bool vertical, int state) {
        if (state == 4) {
            return;
        }
        Color light = Mix(Hex(k_.barLight), kWhite, 0.7f);
        Color dark = Mix(Hex(k_.barBorder), Hex(k_.barInk), 0.15f);
        int across = vertical ? c.w : c.h, along = vertical ? c.h : c.w;
        int length = static_cast<int>(6 * s_);
        int from = (across - length) / 2, start = along / 2 - 4 * line_;
        for (int i = 0; i < 4; i++) {
            int at = start + 2 * i * line_;
            for (int j = 0; j < 2; j++) {
                int shift = j * line_, first = at + shift;
                Color color = j ? dark : light;
                if (vertical) {
                    c.Rect(from + shift, first, from + length + shift,
                           first + line_, color);
                } else {
                    c.Rect(first, from + shift, first + line_,
                           from + length + shift, color);
                }
            }
        }
    }

    void Dot(Canvas& c, int x, int y) {
        c.Rect(x + line_, y + line_, x + 3 * line_, y + 3 * line_, 0xFFFFFF);
        c.Rect(x, y, x + 2 * line_, y + 2 * line_,
               Mix(face_, Hex(0), 0.22f));
    }

    bool SizeGrip(bool right, bool background) {
        return Render(dc_, rc_, 0, 0, [&](Canvas& c) {
            if (background) {
                c.Rect(0, 0, c.w, c.h, face_);
            }
            int step = 4 * line_;
            for (int row = 0; row < 3; row++) {
                for (int column = 0; column < 3 - row; column++) {
                    int x = right ? c.w - (column + 1) * step
                                  : column * step + line_;
                    Dot(c, x, c.h - (row + 1) * step);
                }
            }
        });
    }

    void Chunks(Canvas& c, bool vertical, int state) {
        constexpr Luna10::Stop kGreen[] = {
            {0, 0xC4E9C4},     {0.14f, 0x7BE47D}, {0.28f, 0x4CDA50},
            {0.42f, 0x2ED330}, {0.57f, 0x42D845}, {0.71f, 0x76E275},
            {0.85f, 0x8FE791}, {1, 0xD2F5D2}};
        int across = vertical ? c.w : c.h, along = vertical ? c.h : c.w;
        int inset = classic_ || across < 10 * line_ ? line_ : 2 * line_;
        int chunk = static_cast<int>(8 * s_), gap = 2 * line_;
        for (int at = 0; at < along; at++) {
            // Upright bars grow from the bottom.
            int from = at - inset;
            if (from < 0 || from % (chunk + gap) >= chunk) {
                continue;
            }
            for (int i = inset; i < across - inset; i++) {
                Color color =
                    classic_ ? Hex(k_.select)
                             : Luna10::Gradient(
                                   kGreen, At(i - inset, across - 2 * inset));
                if (!classic_ && (state == 2 || state == 3)) {
                    // Failed is red and paused is yellow, unknown in XP.
                    color = state == 2 ? Color{color.g, color.r, color.b}
                                       : Color{color.g, color.g, color.b};
                }
                c.Blend(vertical ? i : at, vertical ? c.h - 1 - at : i, color);
            }
        }
    }

    // Slider thumbs: a box, or one with a point. Computed for a thumb which points
    // down, the others are turned.
    void Slider(Canvas& c, int part, int state) {
        bool side = part >= 6;  // Of an upright slider.
        bool pointed = part != 3 && part != 6;
        bool flip = part == 5 || part == 7;
        float w = static_cast<float>(side ? c.h : c.w);
        float h = static_cast<float>(side ? c.w : c.h);
        bool disabled = state == 5;
        Color accent = Hex(disabled                     ? 0xD0CEBF
                           : state == 2 || state == 3 ? 0xF8B636
                                                      : 0x21C621);
        Color edge = Hex(disabled ? 0xC9C7BA : 0x778892);
        Color fill = Hex(disabled ? 0xF5F4EA : state == 3 ? 0xE3E1D8 : 0xF4F4F0);
        for (int y = 0; y < c.h; y++) {
            for (int x = 0; x < c.w; x++) {
                float u = (side ? y : x) + 0.5f;
                float v = (side ? x : y) + 0.5f;
                if (flip) {
                    v = h - v;
                }
                // Distance to the nearest edge, positive inside.
                float distance = std::min({u, w - u, v});
                float tip = pointed ? (h - v - std::abs(u - w / 2)) * 0.707f
                                    : h - v;
                distance = std::min(distance, tip);
                float cover = std::clamp(distance + 0.5f, 0.0f, 1.0f);
                bool atEnd = v < 3 * s_ || (pointed ? tip < 2 * s_
                                                    : h - v < 3 * s_);
                Color color;
                if (classic_) {
                    float ends = pointed ? tip : h - v;
                    color = distance >= line_ ? Hex(0xD4D0C8)
                            : u == distance || v == distance
                                ? kWhite
                                : Hex(ends == distance || w - u == distance
                                          ? 0x404040
                                          : 0x808080);
                } else if (distance < line_) {
                    color = atEnd ? Mix(accent, Hex(0), 0.2f) : edge;
                } else if (atEnd) {
                    color = accent;
                } else {
                    color = Mix(kWhite, fill, u / w);
                }
                c.Blend(x, y, color, cover);
            }
        }
    }

    HDC dc_;
    RECT rc_;
    float s_;   // 1 at 100% scaling.
    int line_;  // Line width in pixels.
    const Look& k_;
    // The system color, so that parts match the window around them.
    Color face_;
    Color page_;  // Of tab pages.
    bool classic_;
};

bool Draw(Kind kind, HDC dc, int part, int state, const RECT& rc,
          const RECT* clip, UINT dpi, COLORREF page) {
    LONGLONG width = static_cast<LONGLONG>(rc.right) - rc.left;
    LONGLONG height = static_cast<LONGLONG>(rc.bottom) - rc.top;
    if (!dc || part < 0 || state < 0 || width > 32767 || height > 32767) {
        return false;
    }
    if (width <= 0 || height <= 0) {
        return true;  // Nothing to see, common for collapsed controls.
    }
    // Printers, metafiles and monochrome bitmaps are left to Windows.
    if (GetDeviceCaps(dc, TECHNOLOGY) != DT_RASDISPLAY ||
        GetDeviceCaps(dc, BITSPIXEL) < 16) {
        return false;
    }

    DcState saved(dc);
    if (!saved) {
        return false;
    }
    if (clip) {
        IntersectClipRect(dc, clip->left, clip->top, clip->right, clip->bottom);
    }
    Painter painter(dc, rc, std::clamp(dpi / 96.0f, 1.0f, 5.0f), page);
    switch (kind) {
        case Kind::kButton:
            return painter.Button(part, std::max(state, 1));
        case Kind::kScrollBar:
            return painter.ScrollBar(part, std::max(state, 1));
        case Kind::kEdit:
            return painter.Edit(part, state);
        case Kind::kCombo:
            return painter.Combo(part, state);
        case Kind::kTab:
            return painter.Tab(part, state);
        case Kind::kProgress:
            return painter.Progress(part, state);
        case Kind::kTrackBar:
            return painter.TrackBar(part, state);
        case Kind::kHeader:
            return painter.Header(part, state);
        case Kind::kSpin:
            return painter.Spin(part, state);
        case Kind::kToolbar:
            return painter.Toolbar(part, state);
        case Kind::kRebar:
            return painter.Rebar(part, state);
        case Kind::kStatus:
            return painter.Status(part);
        case Kind::kMenu:
            return painter.Menu(part, state);
        case Kind::kTooltip:
            return painter.Tooltip(part);
        case Kind::kTree:
            return painter.Tree(part, state);
        case Kind::kList:
            return part == 0 && painter.Edit(0, 0);
        default:
            return false;
    }
}

// The few texts whose color differs from Windows 10's.
bool GetTextColor(Kind kind, int part, int state, COLORREF* color) {
    const Look& look = GetLook();
    if (kind == Kind::kMenu && ((part == 14 && state == 2) ||
                                (part == 8 && (state == 2 || state == 3)))) {
        *color = ToColorRef(Hex(look.selectText));
        return true;
    }
    if (kind == Kind::kButton && part == 4 && state != 2) {
        *color = ToColorRef(Hex(look.groupText));
        return true;
    }
    if (kind == Kind::kTooltip && part == 1) {
        *color = RGB(0, 0, 0);
        return true;
    }
    return false;
}

// Which control a theme handle is for. Handles carry a counter in their upper half,
// so a reused one has another value. The entries still expire, to be safe.
struct Theme {
    HTHEME handle;
    Kind kind;
    COLORREF page;
    ULONGLONG time;
};
constinit SRWLOCK g_themesLock = SRWLOCK_INIT;
constinit Theme g_themes[64]{};

using IsAllowed_t = bool(WINAPI*)();
IsAllowed_t g_isDarkAllowed;
IsAllowed_t g_isDarkWanted;
constinit std::atomic<bool> g_sawDark{false};

using DrawBackground_t =
    HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, LPCRECT);

// The color which Windows' own theme has in a part, or CLR_INVALID if the part is
// transparent. draw is the original DrawThemeBackground.
COLORREF Sample(DrawBackground_t draw, HTHEME theme, int part, int state) {
    constexpr int kSize = 24;
    constexpr COLORREF kKey = RGB(128, 129, 130);
    COLORREF color = CLR_INVALID;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = kSize;
    info.bmiHeader.biHeight = -kSize;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap =
        dc ? CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0)
           : nullptr;
    if (bitmap) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        const RECT rect{0, 0, kSize, kSize};
        Fill(dc, 0, 0, kSize, kSize, {128, 129, 130});
        // Away from the edges, and from a symbol in the middle.
        if (SUCCEEDED(draw(theme, dc, part, state, &rect, nullptr))) {
            color = GetPixel(dc, 5, 5);
        }
        SelectObject(dc, old);
        DeleteObject(bitmap);
    }
    if (dc) {
        DeleteDC(dc);
    }
    return color == kKey ? CLR_INVALID : color;
}

// Apps in dark mode use dark versions of the same classes, and the class name
// doesn't tell. Light XP controls would be unreadable there, so look at what
// Windows would draw.
bool IsDark(DrawBackground_t draw, HTHEME theme, Kind kind, COLORREF* page) {
    int part = 1, state = 1;
    switch (kind) {
        case Kind::kScrollBar:
        case Kind::kEdit:
        case Kind::kRebar:
            part = 6;  // SBP_LOWERTRACKVERT, EP_EDITBORDER_NOSCROLL, RP_BACKGROUND
            break;
        case Kind::kCombo:
            part = 5;  // CP_READONLY
            break;
        case Kind::kTab:
            part = 10;  // TABP_BODY
            break;
        case Kind::kMenu:
            part = 9;  // MENU_POPUPBACKGROUND
            break;
        case Kind::kList:
        case Kind::kTree:
        case Kind::kStatus:
            part = state = 0;
            break;
        default:
            break;
    }
    COLORREF color = Sample(draw, theme, part, state);
    if (color != CLR_INVALID) {
        int light = (GetRValue(color) * 3 + GetGValue(color) * 6 +
                     GetBValue(color)) / 10;
        if (light < 100) {
            g_sawDark = true;
            return true;
        }
        if (light > 150) {
            if (kind == Kind::kTab) {
                *page = color;
            }
            return false;
        }
    }
    return g_sawDark || (g_isDarkAllowed && g_isDarkWanted &&
                         g_isDarkAllowed() && g_isDarkWanted());
}

// Parts which don't cover their whole rectangle.
bool HasGaps(Kind kind, int part) {
    switch (kind) {
        case Kind::kButton:
            return part >= 1 && part <= 4;
        case Kind::kTab:
            return part >= 1 && part <= 8;
        case Kind::kProgress:
        case Kind::kTrackBar:
        case Kind::kToolbar:
        case Kind::kSpin:
            return true;
        default:
            return false;
    }
}

Kind KindFromClass(PCWSTR name) {
    constexpr struct {
        PCWSTR name;
        Kind kind;
    } kClasses[] = {
        {L"WINDOW", Kind::kWindow},       {L"BUTTON", Kind::kButton},
        {L"SCROLLBAR", Kind::kScrollBar}, {L"EDIT", Kind::kEdit},
        {L"LISTVIEW", Kind::kList},       {L"TREEVIEW", Kind::kTree},
        {L"COMBOBOX", Kind::kCombo},      {L"TAB", Kind::kTab},
        {L"PROGRESS", Kind::kProgress},   {L"TRACKBAR", Kind::kTrackBar},
        {L"HEADER", Kind::kHeader},       {L"SPIN", Kind::kSpin},
        {L"TOOLBAR", Kind::kToolbar},     {L"REBAR", Kind::kRebar},
        {L"STATUS", Kind::kStatus},       {L"MENU", Kind::kMenu},
        {L"TOOLTIP", Kind::kTooltip}};
    for (const auto& entry : kClasses) {
        if (_wcsicmp(name, entry.name) == 0) {
            return entry.kind;
        }
    }
    return Kind::kOther;
}

}  // namespace Controls

// The title bar buttons of the classic style: 16x14 in a title bar of 18, and 15x15 in
// small ones. The order and the gap are those of Windows Classic. Window metrics
// ask for a 17 wide button in an 18 high bar, which is the one size Windows does
// not draw: its own buttons are 16 wide, 14 high, 2 pixels below the top edge of
// the bar, and the close button has a 2 pixel gap before it.
bool Paint::PaintClassicButton(HDC dc, int part, int state, const RECT& place) {
    RECT rc = place;
    const bool inTitleBar = part == kMinButton || part == kMaxButton ||
                            part == kRestoreButton || part == kCloseButton ||
                            part == kHelpButton || part == kSmallCloseButton;
    if (inTitleBar) {
        constexpr int kMargin = 2;  // Around the button, in uxtheme.dll's layout.
        const bool thin = place.top == kThinFrame + kMargin;
        const bool active = state <= 4;
        const int height = place.bottom - place.top + 2 * kMargin;  // Title bar.
        const bool full = part == kSmallCloseButton;
        const int buttonWidth = full ? height : MulDiv(height, 16, 18);
        const int buttonHeight = full ? height : MulDiv(height, 14, 18);
        const int pitch = place.right - place.left + kMargin;

        // The width of the given place isn't used for the button: an app which was
        // opened with other settings can still have an old one. So this finds the
        // number of the button from the right, and from that its real place.
        int barWidth = 0;
        int index = part == kMinButton ? 2
                    : part == kCloseButton || part == kSmallCloseButton ? 0
                                                                        : 1;
        BITMAP buffer{};
        if (GetObjectType(dc) == OBJ_MEMDC &&
            GetObjectW(GetCurrentObject(dc, OBJ_BITMAP), sizeof(buffer), &buffer)) {
            barWidth = buffer.bmWidth;
            // The buffer is as wide as the window, and the frame has the same width
            // at the top and on the sides.
            int rest = buffer.bmWidth - (place.top - kMargin) - kMargin - place.right;
            if (rest > -pitch && rest < 4 * pitch) {
                index = std::max(0, (rest + pitch / 2) / pitch);
            }
        }
        rc.right = place.right + index * (pitch - buttonWidth) - thin;
        if (index > 0) {
            rc.right -= kMargin;  // Only before close. The others touch.
        }
        rc.left = rc.right - buttonWidth;
        const int top = place.top - kMargin + thin;  // Its frame is painted wider.
        rc.top = top + (height - buttonHeight) / 2;
        rc.bottom = rc.top + buttonHeight;

        // Only the margin around this button belongs to it. Repainting the bar to
        // its left re-ramped the gradient across the whole title bar, which wiped
        // the title text, and the buttons already painted, whenever Windows asked
        // for one button alone (a hover) or for the buttons in another order.
        // The margin gets the colour the gradient has at that place instead.
        const auto& colors =
            active ? GetPalette().active : GetPalette().inactive;
        const int barLeft = place.top - kMargin;
        const int barRight = barWidth > barLeft + 1 ? barWidth - barLeft : 0;
        auto behindAt = [&](int x) -> Color {
            if (barRight > barLeft + 1) {
                const float t = std::clamp(
                    (x - barLeft) / static_cast<float>(barRight - barLeft - 1),
                    0.0f, 1.0f);
                return Mix(colors.top, colors.base, t);
            }
            return colors.base;
        };
        const int firstGap = std::max(0, static_cast<int>(rc.left) - kMargin);
        for (int x = firstGap; x < rc.left; x++) {
            Fill(dc, x, top, x + 1, top + height, behindAt(x));
        }
        for (int x = rc.right; x < rc.right + (index < 2 ? kMargin : 0); x++) {
            Fill(dc, x, top, x + 1, top + height, behindAt(x));
        }
    }
    constexpr PCSTR kClose[] = {"##....##", ".##..##.", "..####..", "...##...",
                                "..####..", ".##..##.", "##....##"};
    constexpr PCSTR kSmallClose[] = {"##..##", ".####.", "..##..", ".####.",
                                     "##..##"};
    constexpr PCSTR kMin[] = {"........", "........", "........", "........",
                              "........", "........", "######..", "######.."};
    constexpr PCSTR kMax[] = {"#########", "#########", "#.......#",
                              "#.......#", "#.......#", "#.......#",
                              "#.......#", "#.......#", "#########"};
    constexpr PCSTR kRestore[] = {"..######", "..######", "..#....#",
                                  "######.#", "######.#", "#....###",
                                  "#....#..", "#....#..", "######.."};
    constexpr PCSTR kHelp[] = {".####.", "##..##", "##..##", "...##.", "..##..",
                               "..##..", "......", "..##..", "..##.."};
    int width = rc.right - rc.left, height = rc.bottom - rc.top;
    if (width < 5 || height < 5) {
        return true;
    }
    const PCSTR* rows = kClose;
    int count = ARRAYSIZE(kClose);
    bool small = width < 14;
    switch (part) {
        case kMinButton:
        case kMdiMinButton:
            rows = kMin, count = ARRAYSIZE(kMin);
            break;
        case kMaxButton:
            rows = kMax, count = ARRAYSIZE(kMax);
            break;
        case kRestoreButton:
        case kMdiRestoreButton:
            rows = kRestore, count = ARRAYSIZE(kRestore);
            break;
        case kHelpButton:
        case kMdiHelpButton:
            rows = kHelp, count = ARRAYSIZE(kHelp);
            break;
        default:
            if (small) {
                rows = kSmallClose, count = ARRAYSIZE(kSmallClose);
            }
            break;
    }
    const int columns = static_cast<int>(strlen(rows[0]));
    const int look = (state - 1) % 4;
    return Controls::Render(dc, rc, 0, 0, [&](Controls::Canvas& c) {
        c.Rect(0, 0, c.w, c.h, 0xD4D0C8);
        if (look == 2) {
            c.Bevel(0, 0, c.w, c.h, 0x404040, 0xFFFFFF, 0x808080, 0xD4D0C8);
        } else {
            c.Bevel(0, 0, c.w, c.h, 0xFFFFFF, 0x404040, 0xD4D0C8, 0x808080);
        }
        // Windows never stretches its caption icons, and never blends them:
        // the 8x7 close, the 9x9 maximize box and the 8x8 minimize bitmap
        // with its 6x2 bar are the same 1 bit pixels at every caption height.
        // Scaled with the button they came out oversized, and antialiased
        // they came out soft; this is the place and the coverage Windows
        // paints, pixel for pixel, in an 18 high title bar.
        const int left = static_cast<int>((c.w - columns) / 2);
        const int top = static_cast<int>((c.h - count) / 2);
        auto draw = [&](int offset, unsigned rgb) {
            for (int y = 0; y < count; y++) {
                for (int x = 0; x < columns; x++) {
                    if (rows[y][x] != '#') {
                        continue;
                    }
                    const int at = left + x + offset;
                    const int down = top + y + offset;
                    if (at >= 0 && down >= 0 && at < c.w && down < c.h) {
                        c.Blend(at, down, Hex(rgb), 1.0f);
                    }
                }
            }
        };
        if (look == 3) {
            draw(1, 0xFFFFFF);
            draw(0, 0x808080);
        } else {
            draw(look == 2 ? 1 : 0, 0x000000);
        }
    });
}

////////////////////////////////////////////////////////////////////////////////
// uxtheme.dll hooks: repaint the "WINDOW" class and the control classes
////////////////////////////////////////////////////////////////////////////////

using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
GetDpiForWindow_t g_getDpiForWindow;

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, PWSTR, int);
GetThemeClass_t g_getThemeClass;

using GetCurrentThemeName_t =
    HRESULT(WINAPI*)(LPWSTR, int, LPWSTR, int, LPWSTR, int);
GetCurrentThemeName_t g_getCurrentThemeName;

std::atomic<bool> g_firstPaintLogged;

// If Luna10 itself is the active Windows theme, its own bitmaps are the best
// possible Luna10, and Windows paints them without help from this mod.
bool IsRealLuna10Active() {
    static constinit std::atomic<ULONGLONG> checkedAt{0};
    static constinit std::atomic<bool> active{false};
    PCWSTR names[2] = {L"*luna10*", L"*luna10*"};
    if (g_settings.scheme == Scheme::kOlive) {
        names[0] = L"*luna10*olive*", names[1] = L"*luna10*homestead*";
    } else if (g_settings.scheme == Scheme::kSilver) {
        names[0] = L"*luna10*silver*", names[1] = L"*luna10*metallic*";
    } else if (g_settings.scheme != Scheme::kLuna10) {
        return false;
    }
    if (!g_getCurrentThemeName) {
        return false;
    }
    ULONGLONG now = GetTickCount64();
    if (!checkedAt || now - checkedAt >= 2000) {
        checkedAt = now;
        // The file, followed by the name of its color scheme.
        WCHAR path[MAX_PATH]{}, color[64]{};
        bool found = SUCCEEDED(g_getCurrentThemeName(path, ARRAYSIZE(path), color,
                                                     ARRAYSIZE(color), nullptr, 0));
        if (found) {
            const std::wstring name = std::wstring(path) + L"|" + color;
            found = WildcardMatch(name.c_str(), names[0]) ||
                    WildcardMatch(name.c_str(), names[1]);
        }
        if (active.exchange(found) != found) {
            Wh_Log(L"Real Luna10 theme %s", found ? L"found, using it" : L"gone");
        }
    }
    return active;
}

bool IsWindowThemeClass(HTHEME theme) {
    WCHAR name[32]{};
    return theme && g_getThemeClass &&
           SUCCEEDED(g_getThemeClass(theme, name, ARRAYSIZE(name))) &&
           _wcsicmp(name, L"WINDOW") == 0;
}

using DrawThemeBackground_t =
    HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, LPCRECT);
DrawThemeBackground_t DrawThemeBackground_Original;

// Set when the painting hooks are. False in games.
bool g_controls;

bool IsHighContrast() {
    HIGHCONTRASTW info{};
    info.cbSize = sizeof(info);
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(info), &info, 0) &&
           (info.dwFlags & HCF_HIGHCONTRASTON);
}

bool InFolderThread();

// The control that a theme handle is for, kOther if it isn't ours to paint.
Controls::Kind ControlKind(HTHEME theme, COLORREF* page = nullptr) {
    using Controls::Kind;
    if (!g_controls || g_unloading || !theme || IsRealLuna10Active()) {
        return Kind::kOther;
    }
    // In Explorer only folder windows. The taskbar uses some of the same classes.
    if (g_isExplorer && !InFolderThread()) {
        return Kind::kOther;
    }

    auto& slot = Controls::g_themes[reinterpret_cast<ULONG_PTR>(theme) %
                                    ARRAYSIZE(Controls::g_themes)];
    ULONGLONG now = GetTickCount64();
    AcquireSRWLockShared(&Controls::g_themesLock);
    Controls::Theme found = slot;
    ReleaseSRWLockShared(&Controls::g_themesLock);

    if (found.handle != theme || now - found.time > 5000) {
        KeepLastError keep;
        WCHAR name[32]{};
        found = {theme, Kind::kOther, CLR_INVALID, now};
        if (SUCCEEDED(g_getThemeClass(theme, name, ARRAYSIZE(name)))) {
            found.kind = Controls::KindFromClass(name);
        }
        if (found.kind != Kind::kOther && found.kind != Kind::kWindow &&
            (IsHighContrast() ||
             Controls::IsDark(DrawThemeBackground_Original, theme, found.kind,
                              &found.page))) {
            found.kind = Kind::kOther;
        }
        AcquireSRWLockExclusive(&Controls::g_themesLock);
        slot = found;
        ReleaseSRWLockExclusive(&Controls::g_themesLock);
    }
    if (page) {
        *page = found.page;
    }
    return found.kind == Kind::kWindow ? Kind::kOther : found.kind;
}

bool TryPaintControl(HTHEME theme, HDC dc, int part, int state, const RECT* rect,
                     const RECT* clip) {
    COLORREF page = CLR_INVALID;
    auto kind = rect ? ControlKind(theme, &page) : Controls::Kind::kOther;
    if (kind == Controls::Kind::kOther) {
        return false;
    }
    static constinit std::atomic<bool> logged{false};
    if (!logged.exchange(true)) {
        SafeMode::Stage(L"First control paint");
        Wh_Log(L"Painting the first control: kind %d, part %d, state %d",
               static_cast<int>(kind), part, state);
    }
    KeepLastError keep;
    HWND window = WindowFromDC(dc);
    UINT dpi = window && g_getDpiForWindow ? g_getDpiForWindow(window) : 0;
    if (!dpi) {
        dpi = GetDeviceCaps(dc, LOGPIXELSX);
    }
    return Controls::Draw(kind, dc, part, state, *rect, clip, dpi, page);
}

bool TryPaint(HTHEME theme, HDC dc, int part, int state, const RECT* rect,
              const RECT* clip) {
    if (TryPaintControl(theme, dc, part, state, rect, clip)) {
        return true;
    }
    // The cheap checks come first, controls call these APIs all the time.
    if (g_unloading || !rect || !Paint::IsPaintedPart(part) ||
        !IsWindowThemeClass(theme) || IsRealLuna10Active()) {
        return false;
    }
    if (!g_firstPaintLogged.exchange(true)) {
        SafeMode::Stage(L"First frame paint");
        Wh_Log(L"Painting the first frame part: %d, state %d", part, state);
    }
    return Paint::DrawPart(dc, part, state, *rect, clip);
}

HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme, HDC dc, int part,
                                        int state, LPCRECT rect, LPCRECT clip) {
    HookScope scope;
    if (TryPaint(theme, dc, part, state, rect, clip)) {
        return S_OK;
    }
    return DrawThemeBackground_Original(theme, dc, part, state, rect, clip);
}

using DrawThemeBackgroundEx_t =
    HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, const DTBGOPTS*);
DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original;
HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME theme, HDC dc, int part,
                                          int state, LPCRECT rect,
                                          const DTBGOPTS* options) {
    HookScope scope;
    const RECT* clip = options && options->dwSize >= sizeof(DTBGOPTS) &&
                               (options->dwFlags & DTBG_CLIPRECT)
                           ? &options->rcClip
                           : nullptr;
    if (TryPaint(theme, dc, part, state, rect, clip)) {
        return S_OK;
    }
    return DrawThemeBackgroundEx_Original(theme, dc, part, state, rect,
                                          options);
}

// Windows picks the caption text color to suit its own frame, so it has to be
// replaced to stay readable on ours.
using DrawThemeTextEx_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCWSTR, int,
                                           DWORD, LPRECT, const DTTOPTS*);
DrawThemeTextEx_t DrawThemeTextEx_Original;
HRESULT WINAPI DrawThemeTextEx_Hook(HTHEME theme, HDC dc, int part, int state,
                                    LPCWSTR text, int length, DWORD format,
                                    LPRECT rect, const DTTOPTS* options) {
    HookScope scope;
    COLORREF color;
    if (rect && !(format & DT_CALCRECT) &&
        (!options || (options->dwSize == sizeof(DTTOPTS) &&
                      !(options->dwFlags & (DTT_CALCRECT | DTT_COMPOSITED |
                                            DTT_TEXTCOLOR)))) &&
        Controls::GetTextColor(ControlKind(theme), part, state, &color)) {
        DTTOPTS custom{};
        if (options) {
            custom = *options;
        }
        custom.dwSize = sizeof(custom);
        custom.dwFlags |= DTT_TEXTCOLOR;
        custom.crText = color;
        return DrawThemeTextEx_Original(theme, dc, part, state, text, length,
                                        format, rect, &custom);
    }
    // Measuring calls are forwarded, and so is text on glass, which has its own
    // background.
    if (g_unloading || !rect || !Paint::IsCaptionPart(part) ||
        (format & DT_CALCRECT) ||
        (options && (options->dwSize != sizeof(DTTOPTS) ||
                     (options->dwFlags & (DTT_CALCRECT | DTT_COMPOSITED)))) ||
        !IsWindowThemeClass(theme) || IsRealLuna10Active()) {
        return DrawThemeTextEx_Original(theme, dc, part, state, text, length,
                                        format, rect, options);
    }

    DTTOPTS custom{};
    if (options) {
        custom = *options;
    }
    custom.dwSize = sizeof(custom);
    custom.dwFlags |= DTT_TEXTCOLOR;

    const auto& palette = Paint::GetPalette();
    const auto& colors = state == 1 ? palette.active : palette.inactive;
    // The Windows 10 theme centers titles in basic frames. In XP they are on the left.
    format &= ~static_cast<DWORD>(DT_CENTER);
    if (state == 1 && (g_settings.scheme == Scheme::kLuna10 ||
                       g_settings.scheme == Scheme::kOlive)) {
        RECT shadow = *rect;
        OffsetRect(&shadow, 1, 1);
        custom.crText = Paint::ToColorRef(colors.textShadow);
        DrawThemeTextEx_Original(theme, dc, part, state, text, length, format,
                                 &shadow, &custom);
    }
    custom.crText = Paint::ToColorRef(colors.text);
    RECT place = *rect;
    if (g_settings.scheme == Scheme::kClassic) {
        Paint::PlaceClassicText(dc, part, &place);
    }
    return DrawThemeTextEx_Original(theme, dc, part, state, text, length,
                                    format, &place, &custom);
}

// Menus and group boxes use the older function.
using DrawThemeText_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCWSTR, int,
                                         DWORD, DWORD, LPCRECT);
DrawThemeText_t DrawThemeText_Original;
HRESULT WINAPI DrawThemeText_Hook(HTHEME theme, HDC dc, int part, int state,
                                  LPCWSTR text, int length, DWORD format,
                                  DWORD format2, LPCRECT rect) {
    HookScope scope;
    COLORREF color;
    if (rect && !(format & DT_CALCRECT) &&
        Controls::GetTextColor(ControlKind(theme), part, state, &color)) {
        RECT copy = *rect;
        DTTOPTS custom{};
        custom.dwSize = sizeof(custom);
        custom.dwFlags = DTT_TEXTCOLOR;
        custom.crText = color;
        return DrawThemeTextEx_Original(theme, dc, part, state, text, length,
                                        format, &copy, &custom);
    }
    return DrawThemeText_Original(theme, dc, part, state, text, length, format,
                                  format2, rect);
}

// Windows makes caption buttons as high as the caption allows, 25 - 4 = 21 for
// XP. The width isn't taken from the metrics: Windows scales it from the size of
// the button in the active theme, and Windows 10's own buttons are wide. This is
// where it asks for that size, once per process and DPI, and only the proportion
// matters. With the right answer, painting and clicking stay in agreement.
using GetThemePartSize_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT,
                                            THEMESIZE, SIZE*);
GetThemePartSize_t GetThemePartSize_Original;
HRESULT WINAPI GetThemePartSize_Hook(HTHEME theme, HDC dc, int part, int state,
                                     LPCRECT rect, THEMESIZE kind, SIZE* size) {
    HookScope scope;
    if (!g_unloading && size && kind == TS_TRUE &&
        (part == Paint::kCloseButton || part == Paint::kSmallCloseButton) &&
        IsWindowThemeClass(theme) && !IsRealLuna10Active()) {
        // Windows scales this to the height of the title bar, then takes 4 pixels off
        // both sides. So this gives widths of 17 and 15.
        bool classic = g_settings.scheme == Scheme::kClassic;
        *size = !classic                        ? SIZE{21, 21}
                : part == Paint::kCloseButton ? SIZE{21, 18}
                                                : SIZE{19, 15};
        return S_OK;
    }
    return GetThemePartSize_Original(theme, dc, part, state, rect, kind, size);
}

// The shape of the corners. uxtheme gives a basic
// frame a window region when the theme says that the caption is partly
// transparent, and builds it from GetThemeBackgroundRegion. Answering these two
// questions is enough. Windows creates, resizes and removes the region itself,
// and only for windows which DWM doesn't draw.
//
// Windows 10's own theme cuts the corners too, so sharp ones have to be forced, by
// answering "not transparent" and "a plain rectangle" for all parts of the frame. The
// first answer is only asked for once per app. The second one also works in apps
// which still remember an older first answer.
bool WantsSharpCorners(HTHEME theme, int part) {
    return !g_unloading && part >= Paint::kCaption &&
           part <= Paint::kSmallFrameBottom &&
           g_settings.scheme != Scheme::kStock &&
           (g_settings.scheme == Scheme::kClassic ||
            !g_settings.roundedCorners) &&
           IsWindowThemeClass(theme) && !IsRealLuna10Active();
}

using IsThemeBackgroundPartiallyTransparent_t = BOOL(WINAPI*)(HTHEME, int, int);
IsThemeBackgroundPartiallyTransparent_t
    IsThemeBackgroundPartiallyTransparent_Original;
BOOL WINAPI IsThemeBackgroundPartiallyTransparent_Hook(HTHEME theme, int part,
                                                       int state) {
    HookScope scope;
    // Controls ask this to know if they have to paint what is behind them first.
    if (Controls::HasGaps(ControlKind(theme), part)) {
        return TRUE;
    }
    if (!g_unloading && g_settings.roundedCorners &&
        g_settings.scheme != Scheme::kClassic &&
        (part == Paint::kCaption || part == Paint::kSmallCaption) &&
        IsWindowThemeClass(theme) && !IsRealLuna10Active()) {
        return TRUE;
    }
    if (WantsSharpCorners(theme, part)) {
        return FALSE;
    }
    return IsThemeBackgroundPartiallyTransparent_Original(theme, part, state);
}

using GetThemeBackgroundRegion_t =
    HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, HRGN*);
GetThemeBackgroundRegion_t GetThemeBackgroundRegion_Original;
HRESULT WINAPI GetThemeBackgroundRegion_Hook(HTHEME theme, HDC dc, int part,
                                             int state, LPCRECT rect,
                                             HRGN* region) {
    HookScope scope;
    if (rect && region && WantsSharpCorners(theme, part)) {
        if (HRGN sharp = CreateRectRgnIndirect(rect)) {
            *region = sharp;
            return S_OK;
        }
    } else if (!g_unloading && rect && region && g_settings.roundedCorners &&
               g_settings.scheme != Scheme::kClassic &&
        (part == Paint::kCaption || part == Paint::kSmallCaption) &&
        rect->bottom - rect->top <= 400 && IsWindowThemeClass(theme) &&
        !IsRealLuna10Active()) {
        if (HRGN custom = Paint::CreateCaptionRegion(*rect)) {
            *region = custom;
            return S_OK;
        }
    }
    return GetThemeBackgroundRegion_Original(theme, dc, part, state, rect,
                                             region);
}

// GetVersionEx answers according to the app's manifest, this doesn't.
DWORD WindowsBuild() {
    using RtlGetNtVersionNumbers_t = void(WINAPI*)(DWORD*, DWORD*, DWORD*);
    DWORD major = 0, minor = 0, build = 0;
    if (auto get = GetProc<RtlGetNtVersionNumbers_t>(
            GetModuleHandleW(L"ntdll.dll"), "RtlGetNtVersionNumbers")) {
        get(&major, &minor, &build);
    }
    return build & 0xFFFF;
}

bool HookPainting(HMODULE uxtheme) {
    // Exported by ordinal only, unchanged since Windows Vista.
    g_getThemeClass = GetProc<GetThemeClass_t>(uxtheme, MAKEINTRESOURCEA(74));
    if (!g_getThemeClass) {
        Wh_Log(L"GetThemeClass not found, using the stock basic frame");
        return false;
    }

    g_getCurrentThemeName =
        GetProc<GetCurrentThemeName_t>(uxtheme, "GetCurrentThemeName");

    // Everything below depends on this one, also the dark mode check, which
    // draws with the original.
    bool hookedBackground = SetHook(
        GetProc<DrawThemeBackground_t>(uxtheme, "DrawThemeBackground"),
        DrawThemeBackground_Hook, &DrawThemeBackground_Original,
        L"DrawThemeBackground");
    bool ok = hookedBackground;
    ok &= SetHook(
        GetProc<DrawThemeBackgroundEx_t>(uxtheme, "DrawThemeBackgroundEx"),
        DrawThemeBackgroundEx_Hook, &DrawThemeBackgroundEx_Original,
        L"DrawThemeBackgroundEx");
    ok &= SetHook(GetProc<DrawThemeTextEx_t>(uxtheme, "DrawThemeTextEx"),
                  DrawThemeTextEx_Hook, &DrawThemeTextEx_Original,
                  L"DrawThemeTextEx");
    ok &= SetHook(GetProc<GetThemePartSize_t>(uxtheme, "GetThemePartSize"),
                  GetThemePartSize_Hook, &GetThemePartSize_Original,
                  L"GetThemePartSize");

    // Not in games, where only the title bar changes. Without the original of
    // DrawThemeBackground the dark mode check has nothing to draw with, so the
    // controls are left alone.
    g_controls = hookedBackground && !g_isGame &&
                 g_settings.contents != Contents::kOff;
    if (g_controls) {
        SetHook(GetProc<DrawThemeText_t>(uxtheme, "DrawThemeText"),
                DrawThemeText_Hook, &DrawThemeText_Original, L"DrawThemeText");
        // By ordinal only. They have this meaning since version 1903.
        if (WindowsBuild() >= 18362) {
            Controls::g_isDarkWanted = GetProc<Controls::IsAllowed_t>(
                uxtheme, MAKEINTRESOURCEA(132));
            Controls::g_isDarkAllowed = GetProc<Controls::IsAllowed_t>(
                uxtheme, MAKEINTRESOURCEA(139));
        }
    }

    if (g_controls || g_settings.scheme != Scheme::kStock) {
        SetHook(GetProc<IsThemeBackgroundPartiallyTransparent_t>(
                    uxtheme, "IsThemeBackgroundPartiallyTransparent"),
                IsThemeBackgroundPartiallyTransparent_Hook,
                &IsThemeBackgroundPartiallyTransparent_Original,
                L"IsThemeBackgroundPartiallyTransparent");
    }
    if (g_settings.scheme != Scheme::kStock) {
        SetHook(GetProc<GetThemeBackgroundRegion_t>(uxtheme,
                                                    "GetThemeBackgroundRegion"),
                GetThemeBackgroundRegion_Hook,
                &GetThemeBackgroundRegion_Original,
                L"GetThemeBackgroundRegion");
    }
    return ok;
}

////////////////////////////////////////////////////////////////////////////////
// Basic frames: which windows, and when
////////////////////////////////////////////////////////////////////////////////

// Window properties need no bookkeeping, they disappear with the window.
constexpr WCHAR kBasicProp[] = L"XpBasicThemer.Basic";
constexpr WCHAR kExtendedProp[] = L"XpBasicThemer.ExtendedFrame";
constexpr WCHAR kRefusedProp[] = L"XpBasicThemer.RefusedFrame";

// The margins of an extended frame as a property value, one byte per side. 255
// stands for -1, the whole window.
HANDLE PackMargins(const MARGINS& m) {
    auto pack = [](int value) {
        return static_cast<ULONG_PTR>(value < 0 ? 255 : std::min(value, 254));
    };
    return reinterpret_cast<HANDLE>(
        pack(m.cxLeftWidth) | pack(m.cxRightWidth) << 8 |
        pack(m.cyTopHeight) << 16 | pack(m.cyBottomHeight) << 24);
}

MARGINS UnpackMargins(HANDLE packed) {
    auto bits = reinterpret_cast<ULONG_PTR>(packed);
    auto unpack = [bits](int shift) {
        int value = static_cast<int>(bits >> shift & 255);
        return value == 255 ? -1 : value;
    };
    return {unpack(0), unpack(8), unpack(16), unpack(24)};
}

using DwmSetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
DwmSetWindowAttribute_t g_dwmSetWindowAttribute;

using GetDpiForSystem_t = UINT(WINAPI*)();
GetDpiForSystem_t g_getDpiForSystem;

std::atomic<bool> g_firstWindowLogged;

// Programs also move and show windows of other programs. Those must be left alone,
// or an ordinary app could change a blacklisted app's window, or Explorer's.
bool IsOwnWindow(HWND hwnd) {
    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hwnd, &processId)) {
        return false;
    }
    if (processId == GetCurrentProcessId()) {
        return true;
    }
    // Windows says that a console window belongs to the program running in it, but
    // it's conhost.exe which owns and paints it. Only the real owner can read the
    // window procedure.
    static const bool isConsoleHost =
        IsExeName({L"conhost.exe", L"OpenConsole.exe"});
    return isConsoleHost && GetWindowLongPtrW(hwnd, GWLP_WNDPROC);
}

// Whether the window really shows a system caption. Many apps have the
// WS_CAPTION style, but cover the caption with their own (browsers, Office,
// Electron, Ribbon apps). Turning off DWM rendering for those breaks them, so
// the actual geometry is checked and not only the style.
bool HasNativeCaption(HWND hwnd) {
    RECT window;
    POINT client{0, 0};
    if (!GetWindowRect(hwnd, &window) || !ClientToScreen(hwnd, &client)) {
        return false;
    }
    UINT dpi = g_getDpiForWindow ? g_getDpiForWindow(hwnd) : 96;
    // The smallest real caption, a tool window's, is about 18 at 96 DPI. A
    // custom one leaves 0 to 9.
    return client.y - window.top >= MulDiv(14, dpi ? dpi : 96, 96);
}

using DwmExtendFrameIntoClientArea_t = HRESULT(WINAPI*)(HWND, const MARGINS*);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original;

// The hook of DwmSetWindowAttribute recognizes this mod's own calls by the
// address of these.
constexpr DWMNCRENDERINGPOLICY kPolicyOff = DWMNCRP_DISABLED;
constexpr DWMNCRENDERINGPOLICY kPolicyDefault = DWMNCRP_USEWINDOWSTYLE;

// Console programs start often and rarely have windows, and COM surrogates are
// routinely killed. In those, safe mode begins with the first window.
std::atomic<bool> g_safeModePending;

// Some games end themselves the hard way when they quit, which looks like a crash.
// One such exit shouldn't cost them the frame.
int CrashLimit() {
    return g_isGame ? std::max(g_settings.crashLimit, 2) : g_settings.crashLimit;
}

// Whether apps are made to stop using DWM for their frame. Never in games: they use
// DWM's state to decide how to present frames, and a wrong answer costs smoothness.
bool TakesOverComposition() {
    return g_settings.everyWindow && !g_isGame;
}

void SetBasicFrame(HWND hwnd, bool enable) {
    if (enable && g_safeModePending.exchange(false) &&
        !SafeMode::Enter(L"", CrashLimit())) {
        g_unloading = true;  // From now on every hook only forwards.
        return;
    }
    if (enable) {
        // The property goes first. If it can't be set, the change couldn't be
        // undone later, so it isn't made.
        if (!SetPropW(hwnd, kBasicProp, reinterpret_cast<HANDLE>(1))) {
            return;
        }
    } else {
        RemovePropW(hwnd, kBasicProp);
    }

    // An extended frame needs DWM. Without it the extended area would be black.
    if (enable && TakesOverComposition() && !g_isExplorer) {
        MARGINS none{};
        DwmExtendFrameIntoClientArea_Original(hwnd, &none);
        if (HANDLE margins = RemovePropW(hwnd, kExtendedProp)) {
            SetPropW(hwnd, kRefusedProp, margins);
        }
    }

    HRESULT hr = g_dwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY,
                                         enable ? &kPolicyOff : &kPolicyDefault,
                                         sizeof(kPolicyOff));
    if (g_settings.disableAnimations) {
        BOOL disable = enable;
        g_dwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disable,
                                sizeof(disable));
    }
    if (FAILED(hr)) {
        Wh_Log(L"DwmSetWindowAttribute failed for %p: 0x%08X", hwnd, hr);
        RemovePropW(hwnd, kBasicProp);
        return;
    }
    // On this change uxtheme refreshes the frame by itself. Nothing is redrawn
    // from here, which avoids re-entering the app's window procedure.

    if (enable && !g_firstWindowLogged.exchange(true)) {
        SafeMode::Stage(L"First basic window");
        Wh_Log(L"First window with a basic frame: %p", hwnd);
    }
}

// Decides about a window from its current state. Can be called any number of
// times, and also reverts a window which no longer qualifies.
void UpdateFrame(HWND hwnd) {
    if (g_unloading || !hwnd || !IsOwnWindow(hwnd)) {
        return;
    }

    DWORD style = static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_STYLE));
    // A minimized window has no geometry to judge.
    if (!style || (style & (WS_CHILD | WS_MINIMIZE))) {
        return;
    }

    bool isBasic = GetPropW(hwnd, kBasicProp) != nullptr;
    bool wanted = (style & WS_CAPTION) == WS_CAPTION &&
                  ((TakesOverComposition() && !g_isExplorer) ||
                   !GetPropW(hwnd, kExtendedProp)) &&
                  HasNativeCaption(hwnd);
    if (wanted != isBasic) {
        SetBasicFrame(hwnd, wanted);
    }
    // An app can extend the frame first and replace the title bar afterwards. Such
    // a window gets its extension back, its shadow depends on it.
    if (!wanted && (style & WS_CAPTION) == WS_CAPTION) {
        if (HANDLE packed = RemovePropW(hwnd, kRefusedProp)) {
            MARGINS margins = UnpackMargins(packed);
            DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
            SetPropW(hwnd, kExtendedProp, packed);
        }
    }
}

// Set for threads of folder windows, only used in explorer.exe.
DWORD g_folderThread = TLS_OUT_OF_INDEXES;

bool InFolderThread() {
    KeepLastError keep;
    return TlsGetValue(g_folderThread) != nullptr;
}

// "Every native title bar" tells apps that DWM is off. Dialogs, wizards and Ribbon
// apps then use the layout they have for basic frames, with a real title bar. In
// explorer.exe only folder windows are told so. The taskbar shares the process,
// and would lose its thumbnails.
bool HideComposition() {
    KeepLastError keep;
    return !g_unloading && TakesOverComposition() &&
           (!g_isExplorer || TlsGetValue(g_folderThread));
}

using DwmIsCompositionEnabled_t = HRESULT(WINAPI*)(BOOL*);
DwmIsCompositionEnabled_t DwmIsCompositionEnabled_Original;
HRESULT WINAPI DwmIsCompositionEnabled_Hook(BOOL* enabled) {
    HookScope scope;
    HRESULT hr = DwmIsCompositionEnabled_Original(enabled);
    if (SUCCEEDED(hr) && enabled && HideComposition()) {
        *enabled = FALSE;
    }
    return hr;
}

using IsCompositionActive_t = BOOL(WINAPI*)();
IsCompositionActive_t IsCompositionActive_Original;
BOOL WINAPI IsCompositionActive_Hook() {
    HookScope scope;
    return HideComposition() ? FALSE : IsCompositionActive_Original();
}

// Keeps an app from turning DWM's frame back on in a window with a basic one.
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attribute,
                                          LPCVOID value, DWORD size) {
    HookScope scope;
    if (!g_unloading && attribute == DWMWA_NCRENDERING_POLICY &&
        value != &kPolicyOff && value != &kPolicyDefault) {
        KeepLastError keep;
        if (GetPropW(hwnd, kBasicProp)) {
            return S_OK;
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, attribute, value, size);
}

using CreateWindowExW_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int,
                                        int, int, int, HWND, HMENU, HINSTANCE,
                                        LPVOID);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className,
                                 LPCWSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    HookScope scope;
    if (g_isExplorer && !IS_INTRESOURCE(className) &&
        _wcsicmp(className, L"CabinetWClass") == 0) {
        // Each folder window has a thread of its own.
        TlsSetValue(g_folderThread, reinterpret_cast<void*>(1));
    }
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style,
                                         x, y, width, height, parent, menu,
                                         instance, param);
    // A window which is created hidden is handled when it's shown. By then the
    // app has finished setting it up.
    if (hwnd && (style & (WS_VISIBLE | WS_CHILD)) == WS_VISIBLE) {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    return hwnd;
}

using CreateWindowExA_t = HWND(WINAPI*)(DWORD, LPCSTR, LPCSTR, DWORD, int, int,
                                        int, int, HWND, HMENU, HINSTANCE,
                                        LPVOID);
CreateWindowExA_t CreateWindowExA_Original;
HWND WINAPI CreateWindowExA_Hook(DWORD exStyle, LPCSTR className,
                                 LPCSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu,
                                 HINSTANCE instance, LPVOID param) {
    HookScope scope;
    HWND hwnd = CreateWindowExA_Original(exStyle, className, windowName, style,
                                         x, y, width, height, parent, menu,
                                         instance, param);
    if (hwnd && (style & (WS_VISIBLE | WS_CHILD)) == WS_VISIBLE) {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    return hwnd;
}

// A minimized window has no title bar to judge, and the taskbar restores it inside
// the kernel, where no hook of this mod sees it. So the window's thread is watched
// until the window is restored or closed, and only then.
constexpr WCHAR kWaitingProp[] = L"XpBasicThemer.Waiting";
constexpr WCHAR kFolderClass[] = L"CabinetWClass";

struct Watch {
    DWORD thread;
    HHOOK hook;
    int windows;
};
std::vector<Watch> g_watches;
SRWLOCK g_watchLock = SRWLOCK_INIT;
UINT g_adoptMessage;  // Marks the thread of an open folder window.

bool IsFolderWindow(HWND hwnd) {
    WCHAR name[32]{};
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, kFolderClass) == 0;
}

void StopWatching(DWORD thread) {
    HHOOK done = nullptr;
    AcquireSRWLockExclusive(&g_watchLock);
    for (auto it = g_watches.begin(); it != g_watches.end(); ++it) {
        if (it->thread == thread) {
            if (--it->windows <= 0) {
                done = it->hook;
                g_watches.erase(it);
            }
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_watchLock);
    if (done) {
        UnhookWindowsHookEx(done);
    }
}

void StopAllWatching() {
    AcquireSRWLockExclusive(&g_watchLock);
    std::vector<Watch> watches;
    watches.swap(g_watches);
    ReleaseSRWLockExclusive(&g_watchLock);
    for (const Watch& watch : watches) {
        UnhookWindowsHookEx(watch.hook);
    }
}

LRESULT CALLBACK WatchProc(int code, WPARAM wParam, LPARAM lParam) {
    HookScope scope;
    if (code == HC_ACTION && !g_unloading) {
        auto sent = reinterpret_cast<const CWPRETSTRUCT*>(lParam);
        HWND hwnd = sent->hwnd;
        bool adopt = g_adoptMessage && sent->message == g_adoptMessage;
        bool closed = sent->message == WM_NCDESTROY;
        if (adopt || closed || sent->message == WM_WINDOWPOSCHANGED) {
            KeepLastError keep;
            if (adopt && g_isExplorer) {
                TlsSetValue(g_folderThread, reinterpret_cast<void*>(1));
            }
            if (GetPropW(hwnd, kWaitingProp) && (closed || !IsIconic(hwnd))) {
                RemovePropW(hwnd, kWaitingProp);
                StopWatching(GetCurrentThreadId());
                if (!closed) {
                    UpdateFrame(hwnd);
                }
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool WatchWindow(HWND hwnd) {
    if (g_unloading || !IsOwnWindow(hwnd) || GetPropW(hwnd, kWaitingProp) ||
        GetPropW(hwnd, kBasicProp)) {
        return false;
    }
    DWORD thread = GetWindowThreadProcessId(hwnd, nullptr);
    AcquireSRWLockExclusive(&g_watchLock);
    auto it = std::find_if(g_watches.begin(), g_watches.end(),
                           [thread](const Watch& w) { return w.thread == thread; });
    if (it == g_watches.end()) {
        // Only this one thread of this process, so nothing is injected anywhere.
        HHOOK hook =
            SetWindowsHookExW(WH_CALLWNDPROCRET, WatchProc, nullptr, thread);
        if (hook) {
            it = g_watches.insert(it, {thread, hook, 0});
        }
    }
    bool ok = it != g_watches.end() &&
              SetPropW(hwnd, kWaitingProp, reinterpret_cast<HANDLE>(1));
    if (ok) {
        it->windows++;
    }
    ReleaseSRWLockExclusive(&g_watchLock);
    return ok;
}

// The common path to the screen. user32 uses this for ShowWindow, and also for
// dialogs and message boxes, which never go through CreateWindowEx.
using NtUserShowWindow_t = BOOL(WINAPI*)(HWND, int);
NtUserShowWindow_t NtUserShowWindow_Original;
BOOL WINAPI NtUserShowWindow_Hook(HWND hwnd, int command) {
    HookScope scope;
    bool showing = command != SW_HIDE && command != SW_MINIMIZE &&
                   command != SW_SHOWMINIMIZED &&
                   command != SW_SHOWMINNOACTIVE && command != SW_FORCEMINIMIZE;
    bool wasMinimized = false;
    bool wasHidden = !IsWindowVisible(hwnd);
    if (showing) {
        KeepLastError keep;
        wasMinimized = IsIconic(hwnd);
        // Before the call, so the window never appears with the wrong frame.
        UpdateFrame(hwnd);
    }
    BOOL result = NtUserShowWindow_Original(hwnd, command);
    if (wasMinimized) {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    if (wasHidden && !g_unloading) {
        // Started minimized, for example from a shortcut.
        KeepLastError keep;
        if (IsIconic(hwnd) &&
            (GetWindowLongPtrW(hwnd, GWL_STYLE) & (WS_CAPTION | WS_CHILD)) ==
                WS_CAPTION) {
            WatchWindow(hwnd);
        }
    }
    return result;
}

// Two more ways to show a window. SetWindowPos also ends every frame change, which
// is when an app takes over its caption or gives it back.
using NtUserSetWindowPos_t =
    BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
NtUserSetWindowPos_t NtUserSetWindowPos_Original;
BOOL WINAPI NtUserSetWindowPos_Hook(HWND hwnd, HWND after, int x, int y,
                                    int width, int height, UINT flags) {
    HookScope scope;
    if ((flags & SWP_SHOWWINDOW) && !(flags & SWP_HIDEWINDOW)) {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    BOOL result =
        NtUserSetWindowPos_Original(hwnd, after, x, y, width, height, flags);
    // Hidden windows are left for when they are shown. This can't loop: uxtheme
    // answers a policy change with a frame change of its own, but by then the
    // window is already in the wanted state. Games also switch between a window and
    // full screen by changing the style and then only the size.
    if ((flags & SWP_FRAMECHANGED) ||
        (g_isGame && (flags & (SWP_NOSIZE | SWP_NOMOVE)) == 0)) {
        KeepLastError keep;
        if (IsWindowVisible(hwnd)) {
            UpdateFrame(hwnd);
        }
    }
    return result;
}

using NtUserSetWindowPlacement_t = BOOL(WINAPI*)(HWND, const WINDOWPLACEMENT*);
NtUserSetWindowPlacement_t NtUserSetWindowPlacement_Original;
BOOL WINAPI NtUserSetWindowPlacement_Hook(HWND hwnd,
                                          const WINDOWPLACEMENT* placement) {
    HookScope scope;
    {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    return NtUserSetWindowPlacement_Original(hwnd, placement);
}

using NtUserShowWindowAsync_t = BOOL(WINAPI*)(HWND, int);
NtUserShowWindowAsync_t NtUserShowWindowAsync_Original;
BOOL WINAPI NtUserShowWindowAsync_Hook(HWND hwnd, int command) {
    HookScope scope;
    if (command != SW_HIDE) {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    return NtUserShowWindowAsync_Original(hwnd, command);
}

using DeferWindowPos_t =
    HDWP(WINAPI*)(HDWP, HWND, HWND, int, int, int, int, UINT);
DeferWindowPos_t DeferWindowPos_Original;
HDWP WINAPI DeferWindowPos_Hook(HDWP batch, HWND hwnd, HWND after, int x, int y,
                                int width, int height, UINT flags) {
    HookScope scope;
    if ((flags & SWP_SHOWWINDOW) && !(flags & SWP_HIDEWINDOW)) {
        KeepLastError keep;
        UpdateFrame(hwnd);
    }
    return DeferWindowPos_Original(batch, hwnd, after, x, y, width, height,
                                   flags);
}

// An app which extends the DWM frame relies on DWM drawing it. With a native title
// bar, it gets the answer it would get without DWM. Windows with a title bar of
// their own (browsers, Office) keep the extension, or they'd lose their shadow.
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hwnd,
                                                 const MARGINS* margins) {
    HookScope scope;
    if (margins && HideComposition()) {
        KeepLastError keep;
        DWORD style = static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_STYLE));
        if ((style & (WS_CAPTION | WS_CHILD | WS_MINIMIZE)) == WS_CAPTION &&
            IsOwnWindow(hwnd) && HasNativeCaption(hwnd)) {
            if (HANDLE packed = PackMargins(*margins)) {
                SetPropW(hwnd, kRefusedProp, packed);
            } else {
                RemovePropW(hwnd, kRefusedProp);
            }
            return static_cast<HRESULT>(0x80263001);  // DWM_E_COMPOSITIONDISABLED
        }
    }
    HRESULT hr = DwmExtendFrameIntoClientArea_Original(hwnd, margins);
    if (!g_unloading && margins && SUCCEEDED(hr) && IsOwnWindow(hwnd)) {
        KeepLastError keep;
        if (margins->cxLeftWidth || margins->cxRightWidth ||
            margins->cyTopHeight || margins->cyBottomHeight) {
            SetPropW(hwnd, kExtendedProp, PackMargins(*margins));
            UpdateFrame(hwnd);
        } else {
            RemovePropW(hwnd, kExtendedProp);
        }
    }
    return hr;
}

////////////////////////////////////////////////////////////////////////////////
// Windows which are already open when the mod is loaded or unloaded
////////////////////////////////////////////////////////////////////////////////

// uxtheme asks for the size of the title bar buttons and the corner shape once per
// process and keeps the answers until the theme changes. This makes it ask again.
//
// The function for that has no name, but the export with ordinal 115 is a tiny
// wrapper whose machine code is the same in all Windows 10 versions from 2004 to
// 22H2. It's compared byte by byte, and with any difference nothing is called.
// Then the buttons of apps which are already open keep their old width.
bool ReloadThemeMetrics() {
#if defined(__x86_64__)
    constexpr short kCode[] = {
        0x48, 0x83, 0xEC, 0x28,                    // sub  rsp, 28h
        0x48, 0x83, 0x3D, -1, -1, -1, -1, 0x00,    // cmp  [g_pAppInfo], 0
        0x74, 0x0A,                                // je   end
        0x33, 0xD2,                                // xor  edx, edx
        0x83, 0xC9, 0xFF,                          // or   ecx, -1
        0xE8, -1, -1, -1, -1,                      // call NewThemeCheck
        0x48, 0x83, 0xC4, 0x28, 0xC3};             // end: add rsp, 28h; ret
    constexpr int kAppInfo = 7, kTarget = 20;
#elif defined(__i386__)
    constexpr short kCode[] = {
        0x83, 0x3D, -1, -1, -1, -1, 0x00,          // cmp  [g_pAppInfo], 0
        0x74, 0x0A,                                // je   end
        0x33, 0xD2,                                // xor  edx, edx
        0x83, 0xC9, 0xFF,                          // or   ecx, -1
        0xE9, -1, -1, -1, -1,                      // jmp  NewThemeCheck
        0xC3};                                     // end: ret
    constexpr int kAppInfo = 2, kTarget = 15;
#else
    constexpr short kCode[] = {-1};
    constexpr int kAppInfo = 0, kTarget = 0;
    return false;
#endif
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    auto code = reinterpret_cast<const BYTE*>(
        uxtheme ? GetProcAddress(uxtheme, MAKEINTRESOURCEA(115)) : nullptr);
    if (!code) {
        return false;
    }
    for (size_t i = 0; i < ARRAYSIZE(kCode); i++) {
        if (kCode[i] >= 0 && code[i] != kCode[i]) {
            Wh_Log(L"Unknown uxtheme version, button sizes aren't reloaded");
            return false;
        }
    }

    INT32 appInfo, target;
    memcpy(&appInfo, code + kAppInfo, sizeof(appInfo));
    memcpy(&target, code + kTarget, sizeof(target));
#if defined(__x86_64__)
    auto appInfoAddress = code + kAppInfo + 5 + appInfo;
#else
    auto appInfoAddress =
        reinterpret_cast<const BYTE*>(static_cast<UINT_PTR>(static_cast<UINT32>(appInfo)));
#endif
    auto function = code + kTarget + 4 + target;

    auto isInUxtheme = [uxtheme](const void* address, DWORD protection) {
        MEMORY_BASIC_INFORMATION info{};
        return VirtualQuery(address, &info, sizeof(info)) &&
               info.AllocationBase == uxtheme && info.State == MEM_COMMIT &&
               (info.Protect & protection);
    };
    if (!isInUxtheme(appInfoAddress, PAGE_READWRITE | PAGE_WRITECOPY) ||
        !isInUxtheme(function, PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                                   PAGE_EXECUTE_WRITECOPY) ||
        !*reinterpret_cast<void* const*>(appInfoAddress)) {
        return false;
    }

    // The wrapper passes -1, "look up the current theme number", and nothing
    // happens if that's unchanged. 0 is never current, so this always reloads.
    // Windows does the same in every app when the user changes the theme.
    using NewThemeCheck_t = BOOL(__fastcall*)(int number, BOOL applied);
    reinterpret_cast<NewThemeCheck_t>(const_cast<BYTE*>(function))(0, FALSE);
    return true;
}

BOOL CALLBACK CollectWindow(HWND hwnd, LPARAM param) {
    if (IsWindowVisible(hwnd) && IsOwnWindow(hwnd) &&
        (GetWindowLongPtrW(hwnd, GWL_STYLE) & (WS_CAPTION | WS_CHILD)) ==
            WS_CAPTION) {
        reinterpret_cast<std::vector<HWND>*>(param)->push_back(hwnd);
    }
    return TRUE;
}

// Makes open windows adapt to the changes. The messages are the ones which Windows
// sends itself in this case. SendNotifyMessage doesn't wait, so an app which hangs
// can't hold up anything.
void NotifyWindows(const std::vector<HWND>& windows,
                   const std::vector<HWND>& changed, bool themeReloaded) {
    if (themeReloaded) {
        for (HWND hwnd : changed) {
            SendNotifyMessageW(hwnd, WM_THEMECHANGED, 0, 1);  // 1: theme active
        }
    }
    if (TakesOverComposition()) {
        for (HWND hwnd : windows) {
            // The taskbar shares explorer.exe and must not be bothered.
            if (!g_isExplorer || IsFolderWindow(hwnd)) {
                SendNotifyMessageW(hwnd, WM_DWMCOMPOSITIONCHANGED, 0, 0);
            }
        }
    }
}

void ApplyToOpenWindows() {
    std::vector<HWND> windows;
    EnumWindows(CollectWindow, reinterpret_cast<LPARAM>(&windows));
    if (windows.empty()) {
        return;  // Always the case in a new process.
    }

    std::vector<HWND> changed;
    for (HWND hwnd : windows) {
        if (g_isExplorer && IsFolderWindow(hwnd)) {
            if (!g_adoptMessage) {
                g_adoptMessage =
                    RegisterWindowMessageW(L"XpBasicThemer.FolderThread");
            }
            if (WatchWindow(hwnd)) {
                SendNotifyMessageW(hwnd, g_adoptMessage, 0, 0);
                changed.push_back(hwnd);
            }
        } else if (IsIconic(hwnd)) {
            if (WatchWindow(hwnd)) {
                changed.push_back(hwnd);
            }
        } else {
            UpdateFrame(hwnd);
            if (GetPropW(hwnd, kBasicProp)) {
                changed.push_back(hwnd);
            }
        }
    }
    if (g_unloading) {
        return;  // Safe mode refused.
    }

    bool reloaded = !changed.empty() && ReloadThemeMetrics();
    Wh_Log(L"Open windows: %d, changed or waiting: %d, button sizes reloaded: %d",
           static_cast<int>(windows.size()), static_cast<int>(changed.size()),
           reloaded);
    NotifyWindows(windows, changed, reloaded);
}

BOOL CALLBACK RestoreExistingFrame(HWND hwnd, LPARAM param) {
    if (IsOwnWindow(hwnd)) {
        if (GetPropW(hwnd, kBasicProp)) {
            SetBasicFrame(hwnd, false);
            reinterpret_cast<std::vector<HWND>*>(param)->push_back(hwnd);
        }
        RemovePropW(hwnd, kExtendedProp);
        // The frame extension which was taken away from the window comes back,
        // as in UpdateFrame: an app doesn't repeat it on its own before
        // WM_DWMCOMPOSITIONCHANGED, and would keep a flat frame until restarted.
        if (HANDLE packed = RemovePropW(hwnd, kRefusedProp)) {
            MARGINS margins = UnpackMargins(packed);
            DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
        }
        RemovePropW(hwnd, kWaitingProp);
    }
    return TRUE;
}

void RestoreOpenWindows() {
    std::vector<HWND> windows, changed;
    EnumWindows(RestoreExistingFrame, reinterpret_cast<LPARAM>(&changed));
    EnumWindows(CollectWindow, reinterpret_cast<LPARAM>(&windows));
    bool reloaded = !changed.empty() && ReloadThemeMetrics();
    NotifyWindows(windows, changed, reloaded);
}

////////////////////////////////////////////////////////////////////////////////
// Window metrics
////////////////////////////////////////////////////////////////////////////////

namespace Metrics {

template <typename LogFont>
void SetFont(LogFont& font, PCWSTR face, int points, int weight, UINT dpi) {
    font.lfHeight = -MulDiv(points, dpi, 72);
    font.lfWidth = 0;
    font.lfEscapement = 0;
    font.lfOrientation = 0;
    font.lfWeight = weight;
    font.lfItalic = font.lfUnderline = font.lfStrikeOut = 0;
    font.lfCharSet = DEFAULT_CHARSET;
    font.lfOutPrecision = font.lfClipPrecision = 0;
    font.lfQuality = font.lfPitchAndFamily = 0;
    // The face names are ASCII, so this works for LOGFONTA and LOGFONTW.
    size_t i = 0;
    for (; face[i] && i < LF_FACESIZE - 1; i++) {
        font.lfFaceName[i] = static_cast<
            std::remove_reference_t<decltype(font.lfFaceName[0])>>(face[i]);
    }
    font.lfFaceName[i] = 0;
}

// Overwrites the size fields, and the fonts if enabled. Everything else keeps
// the values Windows filled in. Works for the A and W structs.
template <typename NonClientMetrics>
void Fill(NonClientMetrics& ncm, UINT dpi) {
    const MetricsPreset& m = g_settings.metrics;
    auto scale = [dpi](int value) { return MulDiv(value, dpi, 96); };

    ncm.iBorderWidth = std::max(1, scale(m.borderWidth));
    ncm.iScrollWidth = scale(m.scrollWidth);
    ncm.iScrollHeight = scale(m.scrollHeight);
    ncm.iCaptionWidth = scale(m.captionWidth);
    ncm.iCaptionHeight = scale(m.captionHeight);
    ncm.iSmCaptionWidth = scale(m.smCaptionWidth);
    ncm.iSmCaptionHeight = scale(m.smCaptionHeight);
    ncm.iMenuWidth = scale(m.menuWidth);
    ncm.iMenuHeight = scale(m.menuHeight);
    // This field was added in Vista. A caller built for XP passes a smaller
    // struct, and writing the field would then corrupt its stack.
    if (ncm.cbSize >= sizeof(NonClientMetrics)) {
        ncm.iPaddedBorderWidth = scale(m.paddedBorderWidth);
    }

    if (g_settings.metricsFonts) {
        SetFont(ncm.lfCaptionFont, m.captionFont, m.captionFontPoints, FW_BOLD,
                dpi);
        SetFont(ncm.lfSmCaptionFont, L"Tahoma", 8, FW_BOLD, dpi);
        SetFont(ncm.lfMenuFont, L"Tahoma", 8, FW_NORMAL, dpi);
        SetFont(ncm.lfStatusFont, L"Tahoma", 8, FW_NORMAL, dpi);
        SetFont(ncm.lfMessageFont, L"Tahoma", 8, FW_NORMAL, dpi);
    }
}

bool SameFont(const LOGFONTW& a, const LOGFONTW& b) {
    return a.lfHeight == b.lfHeight && a.lfWeight == b.lfWeight &&
           _wcsnicmp(a.lfFaceName, b.lfFaceName, LF_FACESIZE) == 0;
}

bool Same(const NONCLIENTMETRICSW& a, const NONCLIENTMETRICSW& b) {
    return a.iBorderWidth == b.iBorderWidth &&
           a.iScrollWidth == b.iScrollWidth &&
           a.iScrollHeight == b.iScrollHeight &&
           a.iCaptionWidth == b.iCaptionWidth &&
           a.iCaptionHeight == b.iCaptionHeight &&
           a.iSmCaptionWidth == b.iSmCaptionWidth &&
           a.iSmCaptionHeight == b.iSmCaptionHeight &&
           a.iMenuWidth == b.iMenuWidth && a.iMenuHeight == b.iMenuHeight &&
           a.iPaddedBorderWidth == b.iPaddedBorderWidth &&
           SameFont(a.lfCaptionFont, b.lfCaptionFont) &&
           SameFont(a.lfSmCaptionFont, b.lfSmCaptionFont) &&
           SameFont(a.lfMenuFont, b.lfMenuFont) &&
           SameFont(a.lfStatusFont, b.lfStatusFont) &&
           SameFont(a.lfMessageFont, b.lfMessageFont);
}

////////////////////////////////////////
// "API hooks only" mode
////////////////////////////////////////

using GetSystemMetrics_t = int(WINAPI*)(int);
GetSystemMetrics_t GetSystemMetrics_Original;
using GetSystemMetricsForDpi_t = int(WINAPI*)(int, UINT);
GetSystemMetricsForDpi_t GetSystemMetricsForDpi_Original;
using SystemParametersInfo_t = BOOL(WINAPI*)(UINT, UINT, PVOID, UINT);
SystemParametersInfo_t SystemParametersInfoW_Original;
SystemParametersInfo_t SystemParametersInfoA_Original;
using SystemParametersInfoForDpi_t = BOOL(WINAPI*)(UINT, UINT, PVOID, UINT,
                                                   UINT);
SystemParametersInfoForDpi_t SystemParametersInfoForDpi_Original;

ULONG_PTR g_uxthemeStart;
ULONG_PTR g_uxthemeEnd;

// uxtheme paints the real frame, so it needs the real numbers. It also compares
// its cached metrics with this API on each paint, and with a spoofed answer the
// cache would never be valid.
bool CallerNeedsRealValues(void* returnAddress) {
    auto address = reinterpret_cast<ULONG_PTR>(returnAddress);
    return g_unloading || (address >= g_uxthemeStart && address < g_uxthemeEnd);
}

int Spoof(int index, UINT dpi, int real) {
    const MetricsPreset& m = g_settings.metrics;
    auto scale = [dpi](int value) { return MulDiv(value, dpi, 96); };
    switch (index) {
        case SM_CYCAPTION:  // Includes the line below the caption.
            return scale(m.captionHeight) + 1;
        case SM_CXSIZE:
            return scale(m.captionWidth);
        case SM_CYSIZE:
            return scale(m.captionHeight);
        case SM_CYSMCAPTION:
            return scale(m.smCaptionHeight) + 1;
        case SM_CXSMSIZE:
            return scale(m.smCaptionWidth);
        case SM_CYSMSIZE:
            return scale(m.smCaptionHeight);
        case SM_CXSIZEFRAME:  // The fixed dialog frame is 3, plus the border.
        case SM_CYSIZEFRAME:
            return 3 + std::max(1, scale(m.borderWidth));
        case SM_CXPADDEDBORDER:
            return scale(m.paddedBorderWidth);
        case SM_CXVSCROLL:
        case SM_CXHSCROLL:
        case SM_CXHTHUMB:
            return scale(m.scrollWidth);
        case SM_CYHSCROLL:
        case SM_CYVSCROLL:
        case SM_CYVTHUMB:
            return scale(m.scrollHeight);
        case SM_CYMENU:
            return scale(m.menuHeight) + 1;
        case SM_CXMENUSIZE:
            return scale(m.menuWidth);
        case SM_CYMENUSIZE:
            return scale(m.menuHeight);
    }
    return real;
}

UINT SystemDpi() {
    UINT dpi = g_getDpiForSystem ? g_getDpiForSystem() : 96;
    return dpi ? dpi : 96;
}

int WINAPI GetSystemMetrics_Hook(int index) {
    HookScope scope;
    int real = GetSystemMetrics_Original(index);
    return CallerNeedsRealValues(__builtin_return_address(0))
               ? real
               : Spoof(index, SystemDpi(), real);
}

int WINAPI GetSystemMetricsForDpi_Hook(int index, UINT dpi) {
    HookScope scope;
    int real = GetSystemMetricsForDpi_Original(index, dpi);
    return CallerNeedsRealValues(__builtin_return_address(0)) || !dpi
               ? real
               : Spoof(index, dpi, real);
}

// Only reading is changed. Setting, and all other parameters, are forwarded. A
// successful return means that Windows accepted the pointer and its cbSize.
BOOL WINAPI SystemParametersInfoW_Hook(UINT action, UINT param, PVOID data,
                                       UINT flags) {
    HookScope scope;
    BOOL ok = SystemParametersInfoW_Original(action, param, data, flags);
    if (ok && action == SPI_GETNONCLIENTMETRICS && data &&
        !CallerNeedsRealValues(__builtin_return_address(0))) {
        Fill(*static_cast<NONCLIENTMETRICSW*>(data), SystemDpi());
    }
    return ok;
}

BOOL WINAPI SystemParametersInfoA_Hook(UINT action, UINT param, PVOID data,
                                       UINT flags) {
    HookScope scope;
    BOOL ok = SystemParametersInfoA_Original(action, param, data, flags);
    if (ok && action == SPI_GETNONCLIENTMETRICS && data &&
        !CallerNeedsRealValues(__builtin_return_address(0))) {
        Fill(*static_cast<NONCLIENTMETRICSA*>(data), SystemDpi());
    }
    return ok;
}

BOOL WINAPI SystemParametersInfoForDpi_Hook(UINT action, UINT param, PVOID data,
                                            UINT flags, UINT dpi) {
    HookScope scope;
    BOOL ok =
        SystemParametersInfoForDpi_Original(action, param, data, flags, dpi);
    if (ok && action == SPI_GETNONCLIENTMETRICS && data && dpi &&
        !CallerNeedsRealValues(__builtin_return_address(0))) {
        Fill(*static_cast<NONCLIENTMETRICSW*>(data), dpi);
    }
    return ok;
}

void HookApis(HMODULE user32, HMODULE uxtheme) {
    if (uxtheme) {
        auto base = reinterpret_cast<const BYTE*>(uxtheme);
        auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        auto nt =
            reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
        g_uxthemeStart = reinterpret_cast<ULONG_PTR>(uxtheme);
        g_uxthemeEnd = g_uxthemeStart + nt->OptionalHeader.SizeOfImage;
    }

    SetHook(GetProc<GetSystemMetrics_t>(user32, "GetSystemMetrics"),
            GetSystemMetrics_Hook, &GetSystemMetrics_Original,
            L"GetSystemMetrics");
    SetHook(GetProc<GetSystemMetricsForDpi_t>(user32, "GetSystemMetricsForDpi"),
            GetSystemMetricsForDpi_Hook, &GetSystemMetricsForDpi_Original,
            L"GetSystemMetricsForDpi");
    SetHook(GetProc<SystemParametersInfo_t>(user32, "SystemParametersInfoW"),
            SystemParametersInfoW_Hook, &SystemParametersInfoW_Original,
            L"SystemParametersInfoW");
    SetHook(GetProc<SystemParametersInfo_t>(user32, "SystemParametersInfoA"),
            SystemParametersInfoA_Hook, &SystemParametersInfoA_Original,
            L"SystemParametersInfoA");
    SetHook(GetProc<SystemParametersInfoForDpi_t>(user32,
                                                  "SystemParametersInfoForDpi"),
            SystemParametersInfoForDpi_Hook,
            &SystemParametersInfoForDpi_Original,
            L"SystemParametersInfoForDpi");
}

}  // namespace Metrics

UINT RealSystemDpi() {
    return Metrics::SystemDpi();
}

int RealMetric(int index, UINT dpi) {
    static const auto forDpi = GetProc<Metrics::GetSystemMetricsForDpi_t>(
        GetModuleHandleW(L"user32.dll"), "GetSystemMetricsForDpi");
    if (Metrics::GetSystemMetricsForDpi_Original) {
        return Metrics::GetSystemMetricsForDpi_Original(index, dpi);
    }
    return forDpi ? forDpi(index, dpi) : GetSystemMetrics(index);
}

namespace Metrics {

////////////////////////////////////////
// "Real sizes" mode: runs in the metrics host process only
////////////////////////////////////////

constexpr WCHAR kStateValue[] = L"metricsState";
constexpr WCHAR kExtrasValue[] = L"extrasState";
constexpr WCHAR kColorsValue[] = L"colorsState";

// The mod's storage is machine-wide in a regular install (HKLM\SOFTWARE\
// Windhawk), and every signed-in user runs a host of their own, so the records of
// one user must not be visible to another one: a host would otherwise adopt, and
// later "restore", the values of the other session.
WCHAR g_stateValue[256];
WCHAR g_extrasValue[256];
WCHAR g_colorsValue[256];
WCHAR g_hostRole[64];

DWORD HashString(PCWSTR text) {
    DWORD hash = 2166136261u;
    for (; *text; text++) {
        hash = (hash ^ static_cast<DWORD>(towlower(*text))) * 16777619u;
    }
    return hash;
}

// The SID of the signed-in user as a string. Empty if it can't be read, in which
// case the records are shared, as before.
bool UserSid(WCHAR* out, int count) {
    out[0] = L'\0';
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    BYTE buffer[SECURITY_MAX_SID_SIZE]{};
    DWORD length = 0;
    bool ok = GetTokenInformation(token, TokenUser, buffer, sizeof(buffer),
                                  &length);
    CloseHandle(token);
    if (!ok) {
        return false;
    }
    LPWSTR text = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid,
                                &text)) {
        return false;
    }
    lstrcpynW(out, text, count);
    LocalFree(text);
    return out[0] != L'\0';
}

// Called once, on the host thread, before any record is read or written.
void InitUserValues() {
    WCHAR sid[184];
    if (!UserSid(sid, ARRAYSIZE(sid))) {
        lstrcpynW(sid, L"unknown", ARRAYSIZE(sid));
    }
    _snwprintf_s(g_stateValue, _TRUNCATE, L"%s_%s", kStateValue, sid);
    _snwprintf_s(g_extrasValue, _TRUNCATE, L"%s_%s", kExtrasValue, sid);
    _snwprintf_s(g_colorsValue, _TRUNCATE, L"%s_%s", kColorsValue, sid);
    _snwprintf_s(g_hostRole, _TRUNCATE, L"metrics-host-2_%08x",
                 HashString(sid));
}

constexpr WCHAR kHostClass[] = L"XpBasicThemer.MetricsHost";
constexpr DWORD kStateVersion = 1;
constexpr UINT kMsgReload = WM_APP + 1;
constexpr UINT kMsgStop = WM_APP + 2;
constexpr UINT_PTR kCheckTimer = 1;

// Kept in the mod's local storage while the XP metrics are active. If the host
// dies, the next one can still find the user's own values.
struct State {
    DWORD version;
    DWORD size;
    NONCLIENTMETRICSW original;
    NONCLIENTMETRICSW applied;
};

constexpr WCHAR kHostMutex[] = L"windhawk-tool-mod_" WH_MOD_ID;

HANDLE g_thread;
HANDLE g_ready;
HANDLE g_stop;
HANDLE g_mutex;
HWND g_window;
bool g_isApplied;
State g_state;
ULONGLONG g_reapplyWindowStart;
int g_reapplyCount;

bool Read(NONCLIENTMETRICSW& ncm) {
    ncm = {};
    ncm.cbSize = sizeof(ncm);
    return SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
}

bool Write(NONCLIENTMETRICSW ncm) {
    ncm.cbSize = sizeof(ncm);
    // CRITICAL: SPIF_UPDATEINIFILE must never be added here. Without it the
    // change is temporary: the registry keeps the user's own metrics, and they
    // come back at the next sign-in whatever happens to this process.
    // SPIF_SENDCHANGE only tells running apps to refresh.
    return SystemParametersInfoW(SPI_SETNONCLIENTMETRICS, sizeof(ncm), &ncm,
                                 SPIF_SENDCHANGE);
}

// The rest of the XP "WindowMetrics" values: icon spacing, icon font and the
// minimize animation. They have their own record, so a problem with them can't
// affect the metrics above. The same rules apply: nothing is written to the
// registry, and the user's own values are saved before a change.

struct Extras {
    DWORD version;
    DWORD size;
    ICONMETRICSW originalIcons;
    ICONMETRICSW appliedIcons;
    int originalAnimate;
    int appliedAnimate;
};

bool g_extrasApplied;
Extras g_extras;

bool ReadExtras(ICONMETRICSW& icons, int& animate) {
    icons = {};
    icons.cbSize = sizeof(icons);
    ANIMATIONINFO animation{sizeof(animation), 0};
    if (!SystemParametersInfoW(SPI_GETICONMETRICS, sizeof(icons), &icons, 0) ||
        !SystemParametersInfoW(SPI_GETANIMATION, sizeof(animation), &animation,
                               0)) {
        return false;
    }
    animate = animation.iMinAnimate;
    return true;
}

// CRITICAL: no SPIF_UPDATEINIFILE here either.
bool WriteIcons(ICONMETRICSW icons) {
    icons.cbSize = sizeof(icons);
    return SystemParametersInfoW(SPI_SETICONMETRICS, sizeof(icons), &icons,
                                 SPIF_SENDCHANGE);
}

bool WriteAnimate(int animate) {
    ANIMATIONINFO animation{sizeof(animation), animate};
    return SystemParametersInfoW(SPI_SETANIMATION, sizeof(animation), &animation,
                                 SPIF_SENDCHANGE);
}

bool SameIcons(const ICONMETRICSW& a, const ICONMETRICSW& b) {
    return a.iHorzSpacing == b.iHorzSpacing && a.iVertSpacing == b.iVertSpacing &&
           !a.iTitleWrap == !b.iTitleWrap && SameFont(a.lfFont, b.lfFont);
}

void AdoptSavedExtras() {
    Extras saved{};
    ICONMETRICSW icons;
    int animate;
    if (Wh_GetBinaryValue(g_extrasValue, &saved, sizeof(saved)) !=
            sizeof(saved) ||
        saved.version != 1 || saved.size != sizeof(saved)) {
        return;
    }
    if (ReadExtras(icons, animate) && SameIcons(icons, saved.appliedIcons)) {
        g_extras = saved;
        g_extrasApplied = true;
    } else {
        Wh_DeleteValue(g_extrasValue);
    }
}

// Restores each value only if it's still the one that this mod set.
void RestoreExtras() {
    if (!g_extrasApplied) {
        return;
    }
    g_extrasApplied = false;

    ICONMETRICSW icons;
    int animate;
    if (ReadExtras(icons, animate)) {
        if (SameIcons(icons, g_extras.appliedIcons) &&
            !SameIcons(icons, g_extras.originalIcons)) {
            WriteIcons(g_extras.originalIcons);
        }
        if (animate == g_extras.appliedAnimate &&
            animate != g_extras.originalAnimate) {
            WriteAnimate(g_extras.originalAnimate);
        }
        Wh_Log(L"Original icon metrics and animation restored");
    }
    Wh_DeleteValue(g_extrasValue);
}

void ApplyExtras() {
    if (!g_settings.metricsExtras) {
        RestoreExtras();
        return;
    }

    ICONMETRICSW icons;
    int animate;
    if (!ReadExtras(icons, animate)) {
        Wh_Log(L"Can't read the icon metrics: %u", GetLastError());
        return;
    }
    Extras extras{1, sizeof(Extras), icons, icons, animate, 0};
    if (g_extrasApplied) {
        if (SameIcons(icons, g_extras.appliedIcons)) {
            extras.originalIcons = g_extras.originalIcons;
        }
        if (animate == g_extras.appliedAnimate) {
            extras.originalAnimate = g_extras.originalAnimate;
        }
    }

    UINT dpi = SystemDpi();
    extras.appliedIcons = extras.originalIcons;
    extras.appliedIcons.iHorzSpacing = MulDiv(kIconSpacing, dpi, 96);
    extras.appliedIcons.iVertSpacing = MulDiv(kIconSpacing, dpi, 96);
    extras.appliedIcons.iTitleWrap = TRUE;
    if (g_settings.metricsFonts) {
        SetFont(extras.appliedIcons.lfFont, L"Tahoma", 8, FW_NORMAL, dpi);
    }

    // Saved before the change, as above.
    Wh_SetBinaryValue(g_extrasValue, &extras, sizeof(extras));
    if (!SameIcons(icons, extras.appliedIcons)) {
        WriteIcons(extras.appliedIcons);
    }
    if (animate != extras.appliedAnimate) {
        WriteAnimate(extras.appliedAnimate);
    }
    // What Windows made of it.
    if (ReadExtras(icons, animate)) {
        extras.appliedIcons = icons;
        extras.appliedAnimate = animate;
        Wh_SetBinaryValue(g_extrasValue, &extras, sizeof(extras));
    }
    g_extras = extras;
    g_extrasApplied = true;
    Wh_Log(L"XP icon metrics applied: spacing %dx%d (was %dx%d), font %s (was "
           L"%s), minimize animation %d (was %d)",
           extras.appliedIcons.iHorzSpacing, extras.appliedIcons.iVertSpacing,
           extras.originalIcons.iHorzSpacing, extras.originalIcons.iVertSpacing,
           extras.appliedIcons.lfFont.lfFaceName,
           extras.originalIcons.lfFont.lfFaceName, extras.appliedAnimate,
           extras.originalAnimate);
}

// XP's system colors, for everything that isn't painted through a theme: dialog
// backgrounds, selections, disabled text. SetSysColors only changes the current
// session. The Luna styles only set the first group, Classic sets all of them.
constexpr int kColorIndex[] = {
    COLOR_3DFACE,      COLOR_3DSHADOW,      COLOR_3DHIGHLIGHT,
    COLOR_3DLIGHT,     COLOR_3DDKSHADOW,    COLOR_GRAYTEXT,
    COLOR_HIGHLIGHT,   COLOR_HIGHLIGHTTEXT, COLOR_MENU,
    COLOR_MENUHILIGHT, COLOR_MENUBAR,       COLOR_INFOBK,
    COLOR_INFOTEXT,    COLOR_SCROLLBAR,     COLOR_APPWORKSPACE,
    // The second group. 25 is ButtonAlternateFace, which has no name in the SDK.
    COLOR_ACTIVEBORDER,   COLOR_ACTIVECAPTION,         COLOR_DESKTOP,
    25,                   COLOR_BTNTEXT,               COLOR_GRADIENTACTIVECAPTION,
    COLOR_HOTLIGHT,       COLOR_GRADIENTINACTIVECAPTION, COLOR_INACTIVEBORDER,
    COLOR_INACTIVECAPTION, COLOR_INACTIVECAPTIONTEXT,  COLOR_MENUTEXT,
    COLOR_CAPTIONTEXT,    COLOR_WINDOW,                COLOR_WINDOWFRAME,
    COLOR_WINDOWTEXT};
constexpr size_t kColors = ARRAYSIZE(kColorIndex);
constexpr size_t kLunaColors = 15;
constexpr unsigned kColorsBlue[kLunaColors] = {
    0xECE9D8, 0xACA899, 0xFFFFFF, 0xF1EFE2, 0x716F64,
    0xACA899, 0x316AC5, 0xFFFFFF, 0xFFFFFF, 0x316AC5,
    0xECE9D8, 0xFFFFE1, 0x000000, 0xD4D0C8, 0x808080};
constexpr unsigned kColorsOlive[kLunaColors] = {
    0xECE9D8, 0xACA899, 0xFFFFFF, 0xF1EFE2, 0x716F64,
    0xACA899, 0x93A070, 0xFFFFFF, 0xFFFFFF, 0x93A070,
    0xECE9D8, 0xFFFFE1, 0x000000, 0xD4D0C8, 0x808080};
constexpr unsigned kColorsSilver[kLunaColors] = {
    0xE0DFE3, 0x9D9DA1, 0xFFFFFF, 0xF1EFE2, 0x716F64,
    0xACA899, 0xB2B4BF, 0x000000, 0xFFFFFF, 0xB2B4BF,
    0xE0DFE3, 0xFFFFE1, 0x000000, 0xD4D0C8, 0x808080};
constexpr unsigned kColorsClassic[kColors] = {
    0xD4D0C8, 0x808080, 0xFFFFFF, 0xD4D0C8, 0x404040,
    0x808080, 0x0A246A, 0xFFFFFF, 0xD4D0C8, 0x0A246A,
    0xD4D0C8, 0xFFFFE1, 0x000000, 0xD4D0C8, 0x808080,
    0xD4D0C8, 0x0A246A, 0x3A6EA5, 0xB5B5B5, 0x000000,
    0xA6CAF0, 0x000080, 0xC0C0C0, 0xD4D0C8, 0x808080,
    0xD4D0C8, 0x000000, 0xFFFFFF, 0xFFFFFF, 0x000000,
    0x000000};


struct ColorState {
    DWORD version;
    DWORD size;
    DWORD count;  // How many of the colors the style sets.
    COLORREF original[kColors];
    COLORREF applied[kColors];
};

bool g_colorsApplied;
bool g_colorsGivenUp;
ColorState g_colors;

bool WantsColors() {
    return g_settings.contents == Contents::kFull && !IsHighContrast();
}

bool SameColors(const COLORREF (&colors)[kColors], size_t count) {
    for (size_t i = 0; i < count; i++) {
        if (GetSysColor(kColorIndex[i]) != colors[i]) {
            return false;
        }
    }
    return true;
}

void AdoptSavedColors() {
    ColorState saved{};
    if (Wh_GetBinaryValue(g_colorsValue, &saved, sizeof(saved)) !=
            sizeof(saved) ||
        saved.version != 2 || saved.size != sizeof(saved) ||
        saved.count > kColors) {
        return;
    }
    if (SameColors(saved.applied, saved.count)) {
        g_colors = saved;
        g_colorsApplied = true;
    } else {
        Wh_DeleteValue(g_colorsValue);
    }
}

// Restores each color only if it's still the one that this mod set.
void RestoreColors() {
    if (!g_colorsApplied) {
        return;
    }
    g_colorsApplied = false;
    int index[kColors];
    COLORREF colors[kColors];
    int count = 0;
    for (size_t i = 0; i < kColors; i++) {
        if (GetSysColor(kColorIndex[i]) == g_colors.applied[i] &&
            g_colors.applied[i] != g_colors.original[i]) {
            index[count] = kColorIndex[i];
            colors[count++] = g_colors.original[i];
        }
    }
    if (count > 0) {
        SetSysColors(count, index, colors);
    }
    Wh_DeleteValue(g_colorsValue);
    Wh_Log(L"Original system colors restored (%d)", count);
}

void ApplyColors() {
    if (!WantsColors()) {
        RestoreColors();
        return;
    }
    const unsigned* wanted =
        g_settings.scheme == Scheme::kOlive     ? kColorsOlive
        : g_settings.scheme == Scheme::kSilver  ? kColorsSilver
        : g_settings.scheme == Scheme::kClassic ? kColorsClassic
                                                : kColorsBlue;
    const size_t count =
        g_settings.scheme == Scheme::kClassic ? kColors : kLunaColors;
    ColorState state{2, sizeof(ColorState), static_cast<DWORD>(count), {}, {}};
    for (size_t i = 0; i < kColors; i++) {
        COLORREF current = GetSysColor(kColorIndex[i]);
        state.original[i] = g_colorsApplied && current == g_colors.applied[i]
                                ? g_colors.original[i]
                                : current;
        // The rest goes back to the user's own color, if Classic was active.
        state.applied[i] = i < count ? Paint::ToColorRef(Paint::Hex(wanted[i]))
                                     : state.original[i];
    }
    // Saved before the change, as above.
    Wh_SetBinaryValue(g_colorsValue, &state, sizeof(state));
    g_colors = state;
    g_colorsApplied = true;
    if (!SameColors(state.applied, kColors) &&
        !SetSysColors(kColors, kColorIndex, state.applied)) {
        Wh_Log(L"Can't set the system colors: %u", GetLastError());
        RestoreColors();
        return;
    }
    Wh_Log(L"XP system colors applied, window color %06X (was %06X)", wanted[0],
           GetBValue(state.original[0]) | GetGValue(state.original[0]) << 8 |
               GetRValue(state.original[0]) << 16);
}

bool IsWanted() {
    return g_settings.metricsMode == MetricsMode::kSession;
}

// If an earlier host was killed, the XP metrics are still active. This takes over
// from it, so that they can be restored later.
void AdoptSavedState() {
    State saved{};
    NONCLIENTMETRICSW current;
    if (Wh_GetBinaryValue(g_stateValue, &saved, sizeof(saved)) !=
            sizeof(saved) ||
        saved.version != kStateVersion || saved.size != sizeof(saved)) {
        return;
    }
    if (Read(current) && Same(current, saved.applied)) {
        Wh_Log(L"Taking over from a previous metrics host");
        g_state = saved;
        g_isApplied = true;
    } else {
        // From before a sign-out. Windows already restored the metrics.
        Wh_DeleteValue(g_stateValue);
    }
}

void Apply() {
    NONCLIENTMETRICSW current;
    if (!Read(current)) {
        Wh_Log(L"Can't read the window metrics: %u", GetLastError());
        return;
    }

    // Find the user's own metrics. If the current values are the ones that this
    // mod applied, the originals are in the state. Otherwise the current values
    // are the originals.
    State state{kStateVersion, sizeof(State), current, current};
    if (g_isApplied && Same(current, g_state.applied)) {
        state.original = g_state.original;
    }

    // Start from the originals, so a font that was changed under an earlier
    // setting doesn't stick.
    state.applied = state.original;
    state.applied.cbSize = sizeof(state.applied);
    Fill(state.applied, SystemDpi());
    if (!Same(state.applied, current)) {
        // Saved before the change, so there's no moment without a way back.
        Wh_SetBinaryValue(g_stateValue, &state, sizeof(state));
        if (!Write(state.applied)) {
            Wh_Log(L"Can't set the window metrics: %u", GetLastError());
            Wh_DeleteValue(g_stateValue);
            return;
        }
        // Windows may adjust a value, for example to fit the caption font.
        const int asked = state.applied.iCaptionHeight;
        Read(state.applied);
        if (state.applied.iCaptionHeight != asked) {
            Wh_Log(L"Windows changed the caption height from %d to %d",
                   asked, state.applied.iCaptionHeight);
        }
        const int live = GetSystemMetrics(SM_CYCAPTION);
        if (live != state.applied.iCaptionHeight) {
            Wh_Log(L"The live caption height is %d, not %d", live,
                   state.applied.iCaptionHeight);
        }
    }
    Wh_SetBinaryValue(g_stateValue, &state, sizeof(state));

    g_state = state;
    g_isApplied = true;
    Wh_Log(L"XP metrics applied: caption %d (was %d), border %d+%d (was "
           L"%d+%d), scroll bar %d (was %d), DPI %u",
           state.applied.iCaptionHeight, state.original.iCaptionHeight,
           state.applied.iBorderWidth, state.applied.iPaddedBorderWidth,
           state.original.iBorderWidth, state.original.iPaddedBorderWidth,
           state.applied.iScrollWidth, state.original.iScrollWidth,
           SystemDpi());
}

void Restore() {
    if (!g_isApplied) {
        return;
    }
    g_isApplied = false;

    NONCLIENTMETRICSW current;
    if (Read(current) && !Same(current, g_state.applied)) {
        Wh_Log(L"Something else changed the metrics, leaving them alone");
    } else if (!Write(g_state.original)) {
        Wh_Log(L"Can't restore the metrics: %u. Signing out restores them.",
               GetLastError());
        return;
    } else {
        Wh_Log(L"Original metrics restored");
    }
    Wh_DeleteValue(g_stateValue);
}

// Applying a Windows theme resets the metrics. Put them back, but don't fight
// another program over them.
void CheckAfterChange() {
    NONCLIENTMETRICSW current;
    bool metricsChanged =
        g_isApplied && Read(current) && !Same(current, g_state.applied);
    // The animation isn't part of a theme. If it changed, the user did that.
    ICONMETRICSW icons;
    int animate;
    bool iconsChanged = g_extrasApplied && ReadExtras(icons, animate) &&
                        !SameIcons(icons, g_extras.appliedIcons);
    // Unlike the others this also applies them, after high contrast is turned off.
    bool colorsChanged = !g_colorsGivenUp && WantsColors() &&
                         !(g_colorsApplied && SameColors(g_colors.applied, g_colors.count));
    if (!metricsChanged && !iconsChanged && !colorsChanged) {
        return;
    }

    ULONGLONG now = GetTickCount64();
    if (now - g_reapplyWindowStart > 60 * 1000) {
        g_reapplyWindowStart = now;
        g_reapplyCount = 0;
    }
    if (++g_reapplyCount > 5) {
        Wh_Log(L"Another program keeps changing the metrics, giving up");
        if (metricsChanged) {
            g_isApplied = false;
            Wh_DeleteValue(g_stateValue);
        }
        if (iconsChanged) {
            RestoreExtras();
        }
        if (colorsChanged) {
            g_colorsGivenUp = true;
            RestoreColors();
        }
        return;
    }
    Wh_Log(L"The metrics were changed externally, applying again");
    if (metricsChanged) {
        Apply();
    }
    if (iconsChanged) {
        ApplyExtras();
    }
    if (colorsChanged) {
        ApplyColors();
    }
}

LRESULT CALLBACK HostWindowProc(HWND hwnd, UINT message, WPARAM wParam,
                                LPARAM lParam) {
    switch (message) {
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
        case WM_DISPLAYCHANGE:
            // These come in bursts, so act once it's quiet.
            SetTimer(hwnd, kCheckTimer, 1500, nullptr);
            return 0;
        case WM_TIMER:
            if (wParam == kCheckTimer) {
                KillTimer(hwnd, kCheckTimer);
                CheckAfterChange();
            }
            return 0;
        case kMsgReload:
            LoadSettings();
            g_reapplyCount = 0;
            if (IsWanted()) {
                Apply();
                ApplyExtras();
            } else {
                Restore();
                RestoreExtras();
            }
            g_colorsGivenUp = false;
            ApplyColors();
            return 0;
        case kMsgStop:
            Restore();
            RestoreExtras();
            RestoreColors();
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// The metrics must be read and written in one fixed DPI context, or the values
// would be scaled in one direction only.
void UseSystemDpiContext() {
    using SetThreadDpiAwarenessContext_t = HANDLE(WINAPI*)(HANDLE);
    if (auto setContext = GetProc<SetThreadDpiAwarenessContext_t>(
            GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext")) {
        // DPI_AWARENESS_CONTEXT_SYSTEM_AWARE
        setContext(reinterpret_cast<HANDLE>(static_cast<LONG_PTR>(-2)));
    }
}

// CRITICAL: when the mod is compiled again or updated, Windhawk unloads the old
// host and starts the new one at the same moment. The old one needs a while to put
// the user's metrics back, so the new one has to wait for it. If it quit instead,
// no host would be left, and title bars would keep the user's own height.
bool WaitForPreviousHost() {
    const ULONGLONG start = GetTickCount64();
    bool logged = false;
    while (true) {
        // Only its existence counts. An older version's host doesn't hold it.
        g_mutex = CreateMutexW(nullptr, TRUE, kHostMutex);
        if (g_mutex && GetLastError() != ERROR_ALREADY_EXISTS) {
            return true;
        }
        if (g_mutex) {
            CloseHandle(g_mutex);
            g_mutex = nullptr;
        }
        if (!logged) {
            logged = true;
            Wh_Log(L"Waiting for the previous metrics host to finish");
        }
        if (WaitForSingleObject(g_stop, 100) != WAIT_TIMEOUT) {
            return false;
        }
        if (GetTickCount64() - start > 60 * 1000) {
            Wh_Log(L"The metrics host is already running");
            ExitProcess(1);
        }
    }
}

DWORD WINAPI HostThread(LPVOID) {
    UseSystemDpiContext();
    InitUserValues();
    if (!WaitForPreviousHost()) {
        return 0;
    }

    // More tolerant than in apps. A failure here can't take down anything of the
    // user's, and being killed early, by an update or a restart, isn't a crash.
    if (!SafeMode::Enter(g_hostRole, std::max(g_settings.crashLimit, 3))) {
        // Don't leave the metrics of the failed host behind.
        AdoptSavedState();
        Restore();
        AdoptSavedExtras();
        RestoreExtras();
        AdoptSavedColors();
        RestoreColors();
        ExitProcess(1);
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = HostWindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kHostClass;
    RegisterClassExW(&windowClass);
    // A hidden top-level window. A message-only one gets no broadcasts.
    g_window =
        CreateWindowExW(WS_EX_TOOLWINDOW, kHostClass, L"", WS_POPUP, 0, 0, 0, 0,
                        nullptr, nullptr, instance, nullptr);
    HWND window = g_window;
    SetEvent(g_ready);
    if (!window) {
        Wh_Log(L"Can't create the host window: %u", GetLastError());
        return 1;
    }

    // They may have changed while waiting. Later changes come as kMsgReload.
    LoadSettings();
    AdoptSavedState();
    AdoptSavedExtras();
    AdoptSavedColors();
    if (IsWanted()) {
        SafeMode::Stage(L"Applying metrics");
        Apply();
        ApplyExtras();
        SafeMode::Stage(L"Metrics applied");
    } else {
        Restore();
        RestoreExtras();
    }
    ApplyColors();

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        DispatchMessageW(&message);
    }
    UnregisterClassW(kHostClass, instance);
    return 0;
}

}  // namespace Metrics

////////////////////////////////////////////////////////////////////////////////
// Metrics host process
////////////////////////////////////////////////////////////////////////////////

// These three names are part of Windhawk's tool mod convention. Windhawk 2.0
// recognizes the mod by the WhTool_ModInit export.
BOOL WhTool_ModInit() {
    g_getDpiForSystem = GetProc<GetDpiForSystem_t>(
        GetModuleHandleW(L"user32.dll"), "GetDpiForSystem");

    Metrics::g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    Metrics::g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!Metrics::g_ready || !Metrics::g_stop) {
        return FALSE;
    }
    Metrics::g_thread =
        CreateThread(nullptr, 0, Metrics::HostThread, nullptr, 0, nullptr);
    return Metrics::g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    // If the window isn't there yet, the host thread is still going to load them.
    if (WaitForSingleObject(Metrics::g_ready, 0) == WAIT_OBJECT_0 &&
        Metrics::g_window) {
        PostMessageW(Metrics::g_window, Metrics::kMsgReload, 0, 0);
    }
}

void WhTool_ModUninit() {
    SetEvent(Metrics::g_stop);
    HANDLE either[] = {Metrics::g_ready, Metrics::g_thread};
    WaitForMultipleObjects(2, either, FALSE, 5000);
    if (Metrics::g_window) {
        PostMessageW(Metrics::g_window, Metrics::kMsgStop, 0, 0);
    }
    if (WaitForSingleObject(Metrics::g_thread, 10000) != WAIT_OBJECT_0) {
        Wh_Log(L"The metrics host didn't stop in time");
    }
    SafeMode::Leave();
}

// An implementation of the convention described in "Mods as tools: Running mods
// in a dedicated process" in the Windhawk wiki. The flag, the mutex name and the
// order of steps are given by it.
namespace ToolHost {

enum class Role { kNone, kLauncher, kHost };
Role g_role = Role::kNone;

bool IsHostProgram() {
    return IsExeName({L"windhawk.exe", L"windhawk-mod.exe"});
}

Role GetRole() {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session) || !session) {
        return Role::kNone;
    }

    int count = 0;
    LPWSTR* args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) {
        return Role::kNone;
    }
    Role role = Role::kLauncher;
    for (int i = 1; i < count; i++) {
        if (wcscmp(args[i], L"-tool-mod") == 0) {
            // A host process, for this mod or for another one.
            role = i + 1 < count && wcscmp(args[i + 1], WH_MOD_ID) == 0
                       ? Role::kHost
                       : Role::kNone;
            break;
        }
        if (wcscmp(args[i], L"-service") == 0 ||
            wcscmp(args[i], L"-service-start") == 0 ||
            wcscmp(args[i], L"-service-stop") == 0) {
            role = Role::kNone;
            break;
        }
    }
    LocalFree(args);
    return role;
}

// The new process must not run Windhawk's own startup code. Its main thread ends
// here and the host thread keeps the process alive.
void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

BOOL Init() {
    g_role = GetRole();
    if (g_role == Role::kNone) {
        return FALSE;
    }
    if (g_role == Role::kLauncher) {
        return TRUE;
    }

    LoadSettings();
    if (!WhTool_ModInit()) {
        ExitProcess(1);
    }

    auto base = reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr));
    auto dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    Wh_SetFunctionHook(base + nt->OptionalHeader.AddressOfEntryPoint,
                       reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
    return TRUE;
}

DWORD WINAPI SuperviseThread(LPVOID);

void AfterInit() {
    if (g_role != Role::kLauncher) {
        return;
    }

    std::wstring command = L"\"";
    command += g_exePath;
    command += L"\" -tool-mod \"" WH_MOD_ID L"\"";

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION process{};

    // The convention uses this function rather than CreateProcessW.
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION,
        PHANDLE);
    auto createProcess = GetProc<CreateProcessInternalW_t>(
        GetModuleHandleW(L"kernelbase.dll"), "CreateProcessInternalW");
    BOOL ok = createProcess
                  ? createProcess(nullptr, g_exePath, command.data(), nullptr,
                                  nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                  nullptr, nullptr, &startup, &process, nullptr)
                  : CreateProcessW(g_exePath, command.data(), nullptr, nullptr,
                                   FALSE, NORMAL_PRIORITY_CLASS, nullptr,
                                   nullptr, &startup, &process);
    if (!ok) {
        Wh_Log(L"Can't start the metrics host: %u", GetLastError());
        return;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);

    static bool supervising;
    if (!supervising) {
        supervising = true;
        if (HANDLE thread =
                CreateThread(nullptr, 0, SuperviseThread, nullptr, 0, nullptr)) {
            CloseHandle(thread);
        }
    }
}

// A host left over from an earlier version keeps the metrics it applied, and a
// newer caller can't make it reload them. When the live title bar isn't the
// height these settings ask for, the host is replaced. Without this, updating
// the mod can leave a title bar of the old size until the next sign-in.
DWORD WINAPI SuperviseThread(LPVOID) {
    if (!Metrics::IsWanted()) {
        return 0;
    }
    const int want =
        MulDiv(g_settings.metrics.captionHeight, Metrics::SystemDpi(), 96);
    for (int attempt = 0; attempt < 3; attempt++) {
        Sleep(attempt ? 5000 : 3000);
        const int live = GetSystemMetrics(SM_CYCAPTION);
        if (live == want) {
            return 0;
        }
        Wh_Log(L"The title bar is %d high, these settings ask for %d", live,
               want);
        HWND host = FindWindowW(Metrics::kHostClass, nullptr);
        if (host) {
            Wh_Log(L"Replacing the metrics host");
            PostMessageW(host, Metrics::kMsgStop, 0, 0);
            for (int i = 0; i < 50; i++) {
                HANDLE mutex =
                    OpenMutexW(SYNCHRONIZE, FALSE, Metrics::kHostMutex);
                if (!mutex) {
                    break;
                }
                CloseHandle(mutex);
                Sleep(100);
            }
        }
        AfterInit();
    }
    return 0;
}

// Starts the host again if something ended it.
void EnsureHost() {
    HANDLE mutex = OpenMutexW(SYNCHRONIZE, FALSE, Metrics::kHostMutex);
    if (mutex) {
        CloseHandle(mutex);
    } else if (GetLastError() == ERROR_FILE_NOT_FOUND) {
        Wh_Log(L"The metrics host isn't running, starting it");
        AfterInit();
    }
}

void Uninit() {
    if (g_role == Role::kHost) {
        WhTool_ModUninit();
        ExitProcess(0);
    }
}

}  // namespace ToolHost

////////////////////////////////////////////////////////////////////////////////
// Windhawk callbacks
////////////////////////////////////////////////////////////////////////////////

bool g_isToolHost;

// Every reason to stay out is checked before anything is hooked. Returning FALSE
// unloads the mod from the process.
bool ShouldLoadInApp() {
    if (IsNeverTouchedProcess()) {
        return false;
    }

    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session) || !session) {
        return false;  // A service.
    }

    LoadSettings();

    if ((g_isExplorer && !g_settings.includeExplorer) ||
        (IsExeName({L"dllhost.exe"}) && !g_settings.everyWindow)) {
        return false;
    }

    if (IsExeInList(g_settings.blacklist)) {
        Wh_Log(L"%s is blacklisted", g_exeName);
        return false;
    }
    bool whitelisted =
        g_settings.whitelistMode && IsExeInList(g_settings.whitelist);
    if (g_settings.whitelistMode && !whitelisted) {
        return false;
    }

    // Windows' own programs are skipped here to save time.
    WCHAR windows[MAX_PATH];
    UINT length = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (length && length < ARRAYSIZE(windows) &&
        _wcsnicmp(g_exePath, windows, length) != 0) {
        // The probe is up to about 40 file checks, so it only runs when games
        // are wanted at all.
        if (g_settings.includeGames) {
            g_isGame = IsGame();
            if (g_isGame) {
                Wh_Log(L"%s looks like a game", g_exePath);
            }
        }
        if (HasAntiCheat()) {
            Wh_Log(L"%s comes with anti-cheat software, leaving it alone",
                   g_exePath);
            return false;
        }
    }

    // "Standard" skips console programs, unless the user asked for this one by
    // name.
    return (whitelisted || g_settings.everyWindow || IsGuiExecutable()) &&
           !IsSandboxedProcess();
}

BOOL Wh_ModInit() {
    if (!InitExePath()) {
        return FALSE;
    }

    g_isToolHost = ToolHost::IsHostProgram();
    if (g_isToolHost) {
        return ToolHost::Init();
    }

    g_isExplorer = IsExeName({L"explorer.exe"});
    if (!ShouldLoadInApp()) {
        return FALSE;
    }
    // Games are often started by a small program which ends right away.
    g_safeModePending =
        g_isGame || !IsGuiExecutable() || IsExeName({L"dllhost.exe"});
    if (!g_safeModePending && !SafeMode::Enter(L"", CrashLimit())) {
        return FALSE;
    }
    if (g_isExplorer && g_folderThread == TLS_OUT_OF_INDEXES) {
        g_folderThread = TlsAlloc();  // Freed in Wh_ModUninit.
    }
    Wh_Log(L"Loading in %s%s", g_exePath, g_isGame ? L" (game)" : L"");

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    HMODULE win32u = GetModuleHandleW(L"win32u.dll");
    HMODULE uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
    HMODULE dwmapi =
        LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    g_getDpiForWindow = GetProc<GetDpiForWindow_t>(user32, "GetDpiForWindow");
    g_getDpiForSystem = GetProc<GetDpiForSystem_t>(user32, "GetDpiForSystem");
    g_dwmSetWindowAttribute =
        GetProc<DwmSetWindowAttribute_t>(dwmapi, "DwmSetWindowAttribute");

    // Required. Without all of these the mod can't work properly, so it doesn't
    // work halfway.
    if (!g_dwmSetWindowAttribute ||
        !SetHook(GetProc<NtUserShowWindow_t>(win32u, "NtUserShowWindow"),
                 NtUserShowWindow_Hook, &NtUserShowWindow_Original,
                 L"NtUserShowWindow") ||
        !SetHook(GetProc<CreateWindowExW_t>(user32, "CreateWindowExW"),
                 CreateWindowExW_Hook, &CreateWindowExW_Original,
                 L"CreateWindowExW") ||
        !SetHook(GetProc<CreateWindowExA_t>(user32, "CreateWindowExA"),
                 CreateWindowExA_Hook, &CreateWindowExA_Original,
                 L"CreateWindowExA") ||
        !SetHook(GetProc<DwmExtendFrameIntoClientArea_t>(
                     dwmapi, "DwmExtendFrameIntoClientArea"),
                 DwmExtendFrameIntoClientArea_Hook,
                 &DwmExtendFrameIntoClientArea_Original,
                 L"DwmExtendFrameIntoClientArea")) {
        Wh_Log(L"This Windows version isn't supported, unloading");
        SafeMode::Leave();
        return FALSE;
    }

    SafeMode::HookCrashes(g_safeModePending);

    // Optional. Without these, some windows keep the normal frame.
    SetHook(GetProc<NtUserSetWindowPos_t>(win32u, "NtUserSetWindowPos"),
            NtUserSetWindowPos_Hook, &NtUserSetWindowPos_Original,
            L"NtUserSetWindowPos");
    SetHook(
        GetProc<NtUserSetWindowPlacement_t>(win32u, "NtUserSetWindowPlacement"),
        NtUserSetWindowPlacement_Hook, &NtUserSetWindowPlacement_Original,
        L"NtUserSetWindowPlacement");

    SetHook(
        GetProc<NtUserShowWindowAsync_t>(win32u, "NtUserShowWindowAsync"),
        NtUserShowWindowAsync_Hook, &NtUserShowWindowAsync_Original,
        L"NtUserShowWindowAsync");
    SetHook(GetProc<DeferWindowPos_t>(user32, "DeferWindowPos"),
            DeferWindowPos_Hook, &DeferWindowPos_Original, L"DeferWindowPos");
    SetHook(g_dwmSetWindowAttribute, DwmSetWindowAttribute_Hook,
            &DwmSetWindowAttribute_Original, L"DwmSetWindowAttribute");
    if (TakesOverComposition()) {
        SetHook(GetProc<DwmIsCompositionEnabled_t>(dwmapi,
                                                   "DwmIsCompositionEnabled"),
                DwmIsCompositionEnabled_Hook, &DwmIsCompositionEnabled_Original,
                L"DwmIsCompositionEnabled");
        SetHook(GetProc<IsCompositionActive_t>(uxtheme, "IsCompositionActive"),
                IsCompositionActive_Hook, &IsCompositionActive_Original,
                L"IsCompositionActive");
    }

    // Optional. If these fail, windows get the stock basic frame.
    if (g_settings.scheme != Scheme::kStock) {
        HookPainting(uxtheme);
    }
    if (g_settings.metricsMode == MetricsMode::kHooks && !g_isExplorer) {
        Metrics::HookApis(user32, uxtheme);
    }

    SafeMode::Stage(L"Hooks set");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_isToolHost) {
        ToolHost::AfterInit();
        return;
    }
    SafeMode::Stage(L"Hooks active");
    ApplyToOpenWindows();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    if (g_isToolHost) {
        if (ToolHost::g_role == ToolHost::Role::kHost) {
            WhTool_ModSettingsChanged();
        } else {
            ToolHost::EnsureHost();
        }
        return TRUE;
    }
    // A clean restart in this process. It re-checks the lists and leaves no mix
    // of old and new settings.
    *bReload = TRUE;
    return TRUE;
}

void Wh_ModBeforeUninit() {
    // Hooks are still active here. Make them forward only.
    g_unloading = true;
    StopAllWatching();
}

void Wh_ModUninit() {
    if (g_isToolHost) {
        ToolHost::Uninit();
        return;
    }
    // Hooks are removed by now, but calls which started earlier can still be
    // running.
    WaitForActiveHooks();
    if (g_activeHooks == 0) {
        Controls::FreeSurfaces();
    }
    RestoreOpenWindows();
    // The function hooks and the WH_CALLWNDPROCRET hooks are gone by now, so
    // nothing can use the index any more. Not freeing it would leak one index
    // per reload.
    if (g_folderThread != TLS_OUT_OF_INDEXES) {
        TlsFree(g_folderThread);
        g_folderThread = TLS_OUT_OF_INDEXES;
    }
    SafeMode::Leave();
}
