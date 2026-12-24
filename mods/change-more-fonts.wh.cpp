// ==WindhawkMod==
// @id              change-more-fonts
// @name            Change More Fonts
// @description     Use an installed font for Windows 11 text in Explorer, Start, Settings, and other shell surfaces, plus apps and title bars you pick.
// @version         1.3.0
// @author          xh1le
// @github          https://github.com/xh1le
// @license         MIT
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @include         TextInputHost.exe
// @include         SystemSettings.exe
// @include         dwm.exe
// @include         Notepad.exe
// @include         mspaint.exe
// @include         Taskmgr.exe
// @include         regedit.exe
// @include         mmc.exe
// @include         charmap.exe
// @include         msinfo32.exe
// @compilerOptions -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Change More Fonts

Pick an installed font under **Settings > Font > Font family**. The default is
Tahoma. The mod keeps the size and weight each app asks for unless you set your
own. Some fonts take up more room, so labels may wrap or cut off sooner.

## Quick start

| I want to | Do this |
| --- | --- |
| Change Explorer, the taskbar, Start, and Settings | Set **Font family**. Nothing else is needed. |
| Change Notepad, Paint, Task Manager, and other Windows apps | Tick them under **Apps**. |
| Change only one app and leave Explorer alone | Turn on **Apps > Only change the apps I pick**, then tick the app. See **Only some apps** below. |
| Change every app | Add `*` to this mod's **Advanced > Process inclusion list**. See **Other apps** below. |
| Change window title bars | Turn on **Change title bar text** and follow **Title bars** below. |
| Change Arial, Calibri, and other document fonts | Turn on **Fonts to replace > Replace all eligible fonts**. |
| Use a different font in one app, or leave one alone | Add a row under **Process overrides**. |
| Make text bigger or smaller | Set **Text size (%)**, for example 110. For one app, set **Text size (%)** in its **Process overrides** row. |
| Use a different font in classic dialogs, such as Delete File and Run | Set **Font > Font for classic dialogs**. |
| Use a different font for one family | Add a row under **Font replacement rules**. |

## Apps

By default the mod changes the Windows shell and Settings, listed below. Under
**Settings > Apps**, tick the Windows apps that should use your font too:
Notepad, Paint, Task Manager, Registry Editor, management consoles such as
Device Manager and Event Viewer, Character Map, and System Information. Reopen
an app after ticking it.

### Only some apps

To use your font in one app and leave File Explorer, the taskbar, Start, and
Settings alone:

1. Turn on **Apps > Only change the apps I pick**.
2. Tick the app under **Apps**. For an app that isn't listed there, add it as
   described under **Other apps**.
3. Save. Open shell windows switch back to their usual font. Reopen the app
   to see your font.

To keep one shell part, such as File Explorer, add `explorer.exe` under
**Process overrides**.

### Other apps

To use your font in any other app, add its executable, such as `wordpad.exe`,
under this mod's **Advanced > Process inclusion list** in Windhawk. Add `*` to
use it in every app. The mod then skips console programs, Windows background
processes, and the helper processes of Chromium-based browsers and Electron
apps. The apps under **Apps** still follow their checkboxes. Windhawk
leaves critical system processes alone either way.

The mod covers 32-bit and 64-bit desktop apps that draw text with GDI or system
DirectWrite. Icon, emoji, and symbol fonts keep their look. Document fonts such
as Arial and Calibri change only if you also turn on **Replace all eligible
fonts**. Printed pages and PDFs made with **Microsoft Print to PDF** from
classic apps use the replacement too, since Windows creates printer fonts the
same way as screen fonts. To keep one app's fonts, add it under **Process
overrides** with **Turn off replacement**, or add it to the mod's exclusion
list under **Advanced**.

## Where it applies

| Area | Text the mod can change |
| --- | --- |
| File Explorer | File names, details, navigation pane, address bar, and context menus |
| Desktop | Icon labels and menus |
| Taskbar | Labels, tooltips, and menus |
| Start | Menu text, app labels, and the search box |
| Windows Search | Native labels only. On recent builds the search panel is web content and keeps its font |
| Quick Settings and notification center | Labels and buttons |
| Windows Settings | Page headings, row labels, and descriptions |
| Touch keyboard and input UI | Labels drawn by the Windows input host |
| Classic controls in these processes | Menus, tooltips, status bars, and dialogs such as Delete File, Run, and Properties |
| Apps ticked under **Apps**, and apps you add | Text drawn with GDI or system DirectWrite |

Coverage depends on how each control draws text. Web content and text
rendered as images are outside the supported paths. Title bars need their own
switch, described below. The mod skips icon
fonts, emoji, and some fonts used for specific scripts. With classic controls,
pick a font that has the characters you need, since GDI fallback is limited.

## Title bars

Windows draws the title bars of most windows in the Desktop Window Manager
(`dwm.exe`), a system process that Windhawk leaves alone by default. Instead of
patching each app, the mod can run inside DWM and change the text there, which
covers every window that uses the standard title bar at once.

1. Install the font for all users. DWM runs under its own account and doesn't
   see fonts installed only for you. In File Explorer, right-click the font
   file and choose **Install for all users**.
2. In Windhawk, open **Settings > Advanced settings > More advanced settings**
   and add `dwm.exe` to the **Process inclusion list**.
3. Turn on **Settings > Font > Change title bar text**.
4. Sign out and back in so DWM loads the mod.

Apps that draw their own title bar, such as browsers and many modern apps, use
their own font there. The mod changes those in the apps it runs in, where the
app uses GDI or system DirectWrite.

## Screenshots

### Windows Settings

| Mod off | Zen Maru Gothic |
| --- | --- |
| ![Windows Settings with the mod off](https://raw.githubusercontent.com/xh1le/windhawk-mods/b44a0888305a411b432af67fb948b54ea8408cc8/screenshots/change-more-fonts/settings-before.png) | ![Windows Settings with Zen Maru Gothic](https://raw.githubusercontent.com/xh1le/windhawk-mods/b44a0888305a411b432af67fb948b54ea8408cc8/screenshots/change-more-fonts/settings-after.png) |

### Explorer details view

| Mod off | Tahoma |
| --- | --- |
| ![Explorer details with the mod off](https://raw.githubusercontent.com/xh1le/windhawk-mods/b44a0888305a411b432af67fb948b54ea8408cc8/screenshots/change-more-fonts/explorer-before.png) | ![Explorer details with Tahoma](https://raw.githubusercontent.com/xh1le/windhawk-mods/b44a0888305a411b432af67fb948b54ea8408cc8/screenshots/change-more-fonts/explorer-after.png) |

## Changing more fonts

The default list covers the usual Windows UI families. Add specific families
under **Also replace these fonts** or turn on **Replace all eligible fonts**
to include document fonts such as Arial and Calibri. Turn on **Include
monospace fonts** if you want the same rules to apply to fonts such as Consolas.
The **Keep these fonts** list takes priority. End a name with `*` to match
every family that starts with it. For example, `Segoe UI Variable*` covers
the Text, Display, and Small variants.

Turn on **Replace only listed fonts** to use **Also replace these fonts** as an
allowlist alongside **Font replacement rules**. This takes priority over
**Replace all eligible fonts**. **Keep these fonts** and the built-in font
protections still apply.

Add a row to **Font replacement rules** to give a source family its own
replacement. For example, set `Segoe UI` to `Arial` and `Consolas` to
`Cascadia Mono`. A rule can target a specific monospace font while the broader
**Include monospace fonts** option is off. A source such as `Cascadia*` matches
every family that starts with that name. The first matching rule wins.
If a renderer can't find that
row's replacement, it keeps the original font. Rules use the active process's
weight settings and apply wherever the mod is active.

A rule's destination takes priority if another rule or list includes it as
a source. This keeps the replacement family when an app creates a bold or
underlined font from it.

## Use different fonts or sizes in different apps

Add a row under **Process overrides** and enter an executable name such as
`notepad.exe`, or several names separated by commas. Choose **Custom font
settings** or **Turn off replacement**.
For example, to make Notepad's text bigger, enter `notepad.exe`, choose
**Custom font settings**, and set **Text size (%)** to 130.
A blank family, weight -1, and text size 0 inherit the global values. Weight 0
keeps the original weight. If a renderer can't find the override family, it
uses the global family with the override's weight and size. The first
matching row wins. An override for `explorer.exe` also applies to the desktop
and taskbar hosted by that process.

A row with **Use global settings** or **Custom font settings** also turns the
mod on for an app under **Apps** whose checkbox is off, and for a shell
process while **Only change the apps I pick** is on. For an app the mod
doesn't load into, add it to the **Process inclusion list** as described under
**Other apps**.

## Use a different font in classic dialogs

Some fonts look good in Explorer but cramped in older dialogs such as Delete
File, Run, and Properties. Set **Font > Font for classic dialogs** to give
those dialogs their own font. Enter `Segoe UI` to keep their usual font. Your
**Text size (%)** and **Font weight** still apply to it, and some text, such as
links, can still use your main font. A **Process overrides** row with its own
font family uses that font for the app's dialogs too. Reopen a dialog to see
the change.

## Compatibility

Run one font replacement mod at a time. If you use Explorer Font Changer,
disable it before enabling Change More Fonts.

Taskbar, Start menu, and notification center stylers can assign fonts to
individual controls. If a theme's font should stay, add its family to
**Keep these fonts**. To use your chosen family on that control, update the
theme's font rule or add its family to **Also replace these fonts**.

Explorer Translucent Menus and Translucent Windows also hook classic text
drawing. If menu text looks wrong with either mod enabled, try **Rendering >
Keep cached GDI fonts**. Font creation and DirectWrite changes
still work with that option on.

Windows font substitutions you set separately can still affect GDI text
with Change More Fonts paused.

## Refresh the text

With **Rendering > Refresh open windows** on, the mod asks open windows to
reload their fonts when it starts, stops, or its settings change. Classic
windows and the taskbar usually update right away. Restart the affected app if
it still shows the old font. Signing out and back
in refreshes Start and other shell processes. Restarting also helps if text
is clipped because the app measured it with a cached font. Turning the mod
off and restarting the affected app restores its usual font.

The mod runs in 32-bit and 64-bit processes on Windows 11 and changes fonts
in memory. It leaves font files and the registry alone, so turning it off
restores every app after a restart.

## Font didn't change?

Copy the family name from **Windows Settings > Personalization > Fonts**. If
the font isn't available yet, such as right after you sign in or before you
install it, the mod applies it once Windows reports it. If the name has a typo,
the mod's log suggests the closest installed family, such as
`Did you mean 'Zen Maru Gothic'?`. If only some text changes,
open the mod's logs in Windhawk. Look for the requested family and the GDI and
DirectWrite status for the affected process. If the log shows the expected
family and an active renderer, reopen the affected app to refresh existing text.
Check **Process overrides** and **Keep these fonts** if the original font persists.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
  - FontFamily: "Tahoma"
    $name: Font family
    $description: Enter the family name shown in Windows Settings under Personalization > Fonts.
  - FontWeight: 0
    $name: Font weight
    $description: Use 0 to keep the requested weight, or enter a value from 100 to 900. 400 is Regular and 500 is Medium.
  - DialogFontFamily: ""
    $name: Font for classic dialogs
    $description: Use another font in classic dialogs such as Delete File, Run, and Properties. Leave blank to use the font above.
  - TextSize: 100
    $name: Text size (%)
    $description: Scale text that switches to your font, from 50 to 200. 100 keeps the size each app asks for. Larger text can clip in the taskbar and Start. To size one app differently, use Process overrides.
  - ChangeTitleBars: false
    $name: Change title bar text
    $description: Use the font for window title bars too. Windows draws them in dwm.exe, so also add dwm.exe to Windhawk's Process inclusion list under Settings > Advanced settings > More advanced settings, and install the font for all users.
  - ForceBaseWeight: false
    $name: Use the chosen weight for bold text too
    $description: Applies when you set a weight. Some controls set their own weight after choosing a font.
  - DisableMod: false
    $name: Pause font changes
    $description: Apps use their usual font the next time they create or lay out text.
  $name: Font
- Apps:
  - OnlyPickedApps: false
    $name: Only change the apps I pick
    $description: Leave File Explorer, the taskbar, Start, Search, and Settings alone, and use your font only in the apps you tick below or add yourself.
  - Notepad: false
    $name: Notepad
  - Paint: false
    $name: Paint
  - TaskManager: false
    $name: Task Manager
  - RegistryEditor: false
    $name: Registry Editor
  - ManagementConsoles: false
    $name: Management consoles
    $description: Device Manager, Disk Management, Event Viewer, Services, and other mmc.exe tools.
  - CharacterMap: false
    $name: Character Map
  - SystemInformation: false
    $name: System Information
  $name: Apps
  $description: The font is used in the Windows shell and Settings, plus the Windows apps you tick here. For other apps, see Other apps in the readme.
- Rendering:
  - DisableGdi: false
    $name: Disable GDI replacement
    $description: Use the app's original fonts in classic Windows controls.
  - DisableGdiDrawing: false
    $name: Keep cached GDI fonts
    $description: Keep the font already selected when classic text is drawn. Try this if another mod changes menu text drawing.
  - DisableDirectWrite: false
    $name: Disable DirectWrite replacement
    $description: Use the app's original fonts for DirectWrite text, including most XAML controls.
  - RefreshWindows: true
    $name: Refresh open windows
    $description: Ask open windows to reload their fonts when the mod starts, stops, or its settings change. Classic windows and the taskbar usually update right away. Turn off if a window flickers.
  $name: Rendering
- Exclusions:
  - ReplaceAllFonts: false
    $name: Replace all eligible fonts
    $description: Includes document fonts such as Arial and Calibri in the apps this mod targets.
  - ReplaceListedOnly: false
    $name: Replace only listed fonts
    $description: Use the list below and any font replacement rules. Takes priority over Replace all eligible fonts.
  - ReplaceMonospace: false
    $name: Include monospace fonts
    $description: Include monospace fonts in list and all-font replacements. A rule can target a specific monospace family while this is off.
  - AdditionalFonts: ""
    $name: Also replace these fonts
    $description: Enter family names separated by commas. End a name with * to match every family that starts with it, such as Segoe UI*.
  - ExcludedFonts: ""
    $name: Keep these fonts
    $description: Enter family names separated by commas. End a name with * to match every family that starts with it. This list takes priority over the replacement lists.
  $name: Fonts to replace
- FontReplacementRules:
  - - Mode: replace
      $name: Rule status
      $options:
      - replace: Replace this family
      - disabled: Skip this rule
    - SourceFamily: ""
      $name: Original font family
      $description: Enter a family name such as Segoe UI. End it with * to match every family that starts with it, such as Segoe UI Variable*.
    - ReplacementFamily: ""
      $name: Replacement font family
      $description: Enter an installed family such as Arial.
  $name: Font replacement rules
  $description: Set a different replacement for a specific source family. The first matching row wins.
- ProcessOverrides:
  - - Process: ""
      $name: Executable name
      $description: Enter a name such as notepad.exe or explorer.exe. Separate several names with commas. A row turns the mod on for that app even if its checkbox under Apps is off. Apps not listed under Apps also need the mod's Process inclusion list. The first matching row wins.
    - Mode: inherit
      $name: Font settings for this process
      $options:
      - inherit: Use global settings
      - custom: Custom font settings
      - disabled: Turn off replacement
    - FontFamily: ""
      $name: Font family
      $description: Leave blank to use the global font family.
    - FontWeight: -1
      $name: Font weight
      $description: Use -1 for the global weight, 0 to keep the original weight, or 100 to 900 to set a weight.
    - TextSize: 0
      $name: Text size (%)
      $description: Use 0 for the global text size, or 50 to 200 to set this app's size.
  $name: Process overrides
  $description: Set a different font or text size, or turn off replacement, for individual executables. Choose Custom font settings to use the family, weight, and size below.
*/
// ==/WindhawkModSettings==

#include <dwrite.h>
#include <dwrite_2.h>
#include <dwrite_3.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Microsoft::WRL::ComPtr;

constexpr wchar_t kDefaultFamily[] = L"Tahoma";
constexpr int kGdiSampleWeights[] = {100, 200, 300, 350, 400, 500,
                                     600, 700, 800, 900, 1000};

constexpr const wchar_t* kDefaultReplaceFamilies[] = {
    // Windows 11 / Windows 10 shell families.
    L"Segoe UI",
    L"Segoe UI Variable",
    L"Segoe UI VF",
    L"Segoe UI Variable Text",
    L"Segoe UI Variable Display",
    L"Segoe UI Variable Small",
    L"Segoe UI Variable Text Semibold",
    L"Segoe UI Variable Display Semibold",
    L"Segoe UI Variable Small Semibold",
    L"Segoe UI Variable Text Light",
    L"Segoe UI Variable Display Light",
    L"Segoe UI Variable Text Semilight",
    L"Segoe UI Variable Display Semilight",
    L"Segoe UI Semibold",
    L"Segoe UI Semilight",
    L"Segoe UI Light",
    L"Segoe UI Bold",
    L"Segoe UI Black",
    // Classic Win32 UI faces.
    L"Tahoma",
    L"Microsoft Sans Serif",
    L"MS Shell Dlg",
    L"MS Shell Dlg 2",
    L"MS Sans Serif",
    // Japanese UI faces (document faces are intentionally excluded).
    L"Yu Gothic UI",
    L"Meiryo UI",
    L"MS UI Gothic",
};

constexpr const wchar_t* kProtectedScriptFamilies[] = {
    // Japanese document faces.
    L"Yu Gothic",
    L"Yu Mincho",
    L"Meiryo",
    L"MS Gothic",
    L"MS Mincho",
    L"MS PGothic",
    L"MS PMincho",
    // CJK faces with distinct glyph coverage.
    L"Microsoft YaHei",
    L"Microsoft YaHei UI",
    L"Microsoft JhengHei",
    L"SimSun",
    L"NSimSun",
    L"SimHei",
    L"KaiTi",
    L"FangSong",
    L"MingLiU",
    L"PMingLiU",
    L"Malgun Gothic",
    L"Gulim",
    L"Batang",
    L"Dotum",
    L"Leelawadee",
    L"Leelawadee UI",
    // Fonts used for particular writing systems.
    L"Nirmala UI",
    L"Mangal",
    L"Kokila",
    L"Utsaah",
    L"Aparajita",
    L"Sangam MN",
    L"Gautami",
    L"Vrinda",
    L"Shonar Bangla",
    L"Bangla UI",
    L"Iskoola Pota",
    L"Kartika",
    L"Raavi",
    L"Latha",
    L"Tunga",
    L"Shruti",
    L"Kalinga",
    L"Myanmar Text",
    L"Myanmar UI",
    L"Khmer UI",
    L"Lao UI",
    L"DokChampa",
    L"Ebrima",
    L"Gadugi",
    L"Microsoft Himalaya",
    // Arabic and Hebrew faces.
    L"Arabic Typesetting",
    L"Traditional Arabic",
    L"Simplified Arabic",
    L"Sakkal Majalla",
    L"Aldhabi",
    L"Urdu Typesetting",
    L"Andalus",
    L"Arabic Transparent",
    L"David",
    L"Narkisim",
    L"FrankRuehl",
    L"Miriam",
    L"Miriam Fixed",
    L"Rod",
    L"Arial Hebrew",
    L"Arial Unicode MS",
};

struct Settings {
    std::wstring fontFamily = kDefaultFamily;
    std::wstring processFontFamily;
    // Used in classic dialogs instead of fontFamily when it isn't empty.
    std::wstring dialogFontFamily;
    int fontWeight = 0;
    // Percentage applied to text that switches to a replacement family.
    int fontScale = 100;
    bool forceBaseWeight = false;
    bool refreshWindows = true;
    bool disableMod = false;
    bool disableGdi = false;
    bool disableGdiDrawing = false;
    bool disableDirectWrite = false;
    bool replaceAllFonts = false;
    bool replaceListedOnly = false;
    bool replaceMonospace = false;
    std::vector<std::wstring> additionalFamilies;
    std::vector<std::wstring> extraExcludedFamilies;
};

struct ReplacementFont {
    std::wstring family;
    std::wstring dwFamily;
    std::array<std::wstring, std::size(kGdiSampleWeights)> gdiFaces;
};

struct FontReplacementRule {
    std::wstring source;
    ReplacementFont replacement;
};

struct Runtime {
    Settings settings;
    ReplacementFont defaultFont;
    // GDI faces for classic dialogs. Empty when they use the default font.
    ReplacementFont dialogFont;
    std::vector<FontReplacementRule> fontRules;
    // Configured families an enabled renderer couldn't find. A font installed
    // for one user can become available after the shell has started.
    std::vector<std::wstring> missingGdiFamilies;
    std::vector<std::wstring> missingDwFamilies;
    // Neither renderer found one of the families, so it isn't installed yet.
    bool awaitingInstall = false;
    bool dwValid = false;
    bool gdiValid = false;
    std::vector<std::wstring> replaceFamilies;
    std::vector<std::wstring> excludedFamilies;
    // The system collection used to resolve the families above. Fallback
    // hooks map text against it when the caller's collection lacks the
    // replacement, so they never touch the factory from a hook.
    ComPtr<IDWriteFontCollection> dwCollection;
};

std::shared_ptr<const Runtime> g_runtime;
SRWLOCK g_runtimeLock = SRWLOCK_INIT;
std::atomic<bool> g_runtimeAvailable{false};
thread_local bool t_internal = false;

// Declared early because GDI face verification uses it before the hook
// section below.
using CreateFontIndirectW_t = decltype(&CreateFontIndirectW);
CreateFontIndirectW_t g_origCreateFontIndirectW = nullptr;

struct InternalScope {
    bool previous;
    InternalScope() : previous(t_internal) { t_internal = true; }
    ~InternalScope() { t_internal = previous; }
    InternalScope(const InternalScope&) = delete;
    InternalScope& operator=(const InternalScope&) = delete;
};

std::shared_ptr<const Runtime> GetRuntimeSnapshot() {
    if (!g_runtimeAvailable.load(std::memory_order_acquire)) {
        return nullptr;
    }
    AcquireSRWLockShared(&g_runtimeLock);
    auto runtime = g_runtime;
    ReleaseSRWLockShared(&g_runtimeLock);
    return runtime;
}

void PublishRuntime(std::shared_ptr<const Runtime> runtime) noexcept {
    AcquireSRWLockExclusive(&g_runtimeLock);
    g_runtime.swap(runtime);
    g_runtimeAvailable.store(g_runtime != nullptr, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_runtimeLock);
}

// ---------------------------------------------------------------------------
// String helpers
// ---------------------------------------------------------------------------

std::wstring ReadStringSetting(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(L"%s", name).get();
}

std::wstring ReadIndexedStringSetting(PCWSTR format, int index) {
    return WindhawkUtils::StringSetting::make(format, index).get();
}

std::wstring Trim(std::wstring value) {
    size_t begin = 0;
    while (begin < value.size() && iswspace(value[begin])) {
        begin++;
    }
    size_t end = value.size();
    while (end > begin && iswspace(value[end - 1])) {
        end--;
    }
    return value.substr(begin, end - begin);
}

std::wstring ToLower(std::wstring value) {
    for (auto& ch : value) {
        ch = static_cast<wchar_t>(towlower(ch));
    }
    return value;
}

bool EqualsCI(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
        if (towlower(a[i]) != towlower(b[i])) {
            return false;
        }
    }
    return true;
}

bool StartsWithCI(std::wstring_view text, std::wstring_view prefix) {
    if (text.size() < prefix.size()) {
        return false;
    }
    return EqualsCI(text.substr(0, prefix.size()), prefix);
}

bool ContainsCI(std::wstring_view text, std::wstring_view needle) {
    if (needle.empty() || text.size() < needle.size()) {
        return false;
    }
    for (size_t i = 0; i + needle.size() <= text.size(); i++) {
        if (EqualsCI(text.substr(i, needle.size()), needle)) {
            return true;
        }
    }
    return false;
}

std::vector<std::wstring> SplitList(std::wstring_view text) {
    std::vector<std::wstring> result;
    std::wstring current;
    for (wchar_t ch : text) {
        if (ch == L',' || ch == L';' || ch == L'\r' || ch == L'\n') {
            auto item = Trim(current);
            if (!item.empty()) {
                result.push_back(std::move(item));
            }
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    auto item = Trim(current);
    if (!item.empty()) {
        result.push_back(std::move(item));
    }
    return result;
}

void AddUnique(std::vector<std::wstring>& list, std::wstring value) {
    value = ToLower(Trim(std::move(value)));
    if (value.empty()) {
        return;
    }
    if (std::find(list.begin(), list.end(), value) == list.end()) {
        list.push_back(std::move(value));
    }
}

std::wstring GetProcessPath() {
    std::vector<wchar_t> path(32768);
    DWORD length = GetModuleFileNameW(nullptr, path.data(),
                                      static_cast<DWORD>(path.size()));
    if (!length || length >= path.size()) {
        return {};
    }
    return std::wstring(path.data(), length);
}

std::wstring GetProcessBaseName() {
    auto path = GetProcessPath();
    size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        path = path.substr(slash + 1);
    }
    return ToLower(path);
}

// ---------------------------------------------------------------------------
// Process scope
// ---------------------------------------------------------------------------

// The mod always changes fonts in these processes.
constexpr const wchar_t* kShellProcesses[] = {
    L"explorer.exe",       L"startmenuexperiencehost.exe",
    L"searchhost.exe",     L"shellexperiencehost.exe",
    L"shellhost.exe",      L"textinputhost.exe",
    L"systemsettings.exe",
};

// Draws window title bars. Runs only with Change title bar text on.
constexpr wchar_t kTitleBarProcess[] = L"dwm.exe";

// Windows apps in @include that the user turns on under Apps.
struct OptionalApp {
    const wchar_t* process;
    const wchar_t* setting;
};
constexpr OptionalApp kOptionalApps[] = {
    {L"notepad.exe", L"Apps.Notepad"},
    {L"mspaint.exe", L"Apps.Paint"},
    {L"taskmgr.exe", L"Apps.TaskManager"},
    {L"regedit.exe", L"Apps.RegistryEditor"},
    {L"mmc.exe", L"Apps.ManagementConsoles"},
    {L"charmap.exe", L"Apps.CharacterMap"},
    {L"msinfo32.exe", L"Apps.SystemInformation"},
};

// Windows processes that draw no app text. They are skipped when the user adds
// a pattern such as * to the mod's process inclusion list. Windhawk already
// keeps patterns out of critical processes such as csrss.exe and svchost.exe.
constexpr const wchar_t* kBackgroundProcesses[] = {
    L"audiodg.exe",          L"backgroundtaskhost.exe",
    L"msmpeng.exe",          L"runtimebroker.exe",
    L"searchfilterhost.exe",
};

template <size_t N>
bool IsNamedProcess(std::wstring_view processName,
                    const wchar_t* const (&names)[N]) {
    return std::any_of(std::begin(names), std::end(names),
                       [processName](PCWSTR name) { return EqualsCI(processName, name); });
}

// Console programs, such as command-line tools started by scripts, have no
// windows of their own. Skipping them keeps their startup cost unchanged.
bool IsConsoleProcess() {
    auto* base = reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
    if (!base) {
        return false;
    }
    auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        return false;
    }
    auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return nt->Signature == IMAGE_NT_SIGNATURE &&
           nt->OptionalHeader.Subsystem == IMAGE_SUBSYSTEM_WINDOWS_CUI;
}

// Chromium and Electron start renderer, GPU, and utility processes with a
// --type= switch. Their text is web content, which the mod doesn't change.
bool IsChromiumChildProcess() {
    PCWSTR commandLine = GetCommandLineW();
    return commandLine && wcsstr(commandLine, L" --type=") != nullptr;
}

// Returns the mode of the first process override row naming this process,
// or an empty string when no row names it.
std::wstring FindProcessOverrideMode(std::wstring_view processName, int* rowIndex) {
    for (int i = 0; !processName.empty(); i++) {
        auto mode = ReadIndexedStringSetting(L"ProcessOverrides[%d].Mode", i);
        if (mode.empty()) {
            break;
        }
        // A row can name several executables, such as
        // "SearchHost.exe, StartMenuExperienceHost.exe".
        auto processes = SplitList(ReadIndexedStringSetting(L"ProcessOverrides[%d].Process", i));
        if (std::any_of(processes.begin(), processes.end(), [processName](const auto& process) {
                return EqualsCI(process, processName);
            })) {
            if (rowIndex) {
                *rowIndex = i;
            }
            return mode;
        }
    }
    return {};
}

// Decides from a few settings whether the mod should change fonts in this
// process. Called before any font work so unaffected apps stay cheap.
bool ShouldRunInProcess(std::wstring_view processName) {
    if (processName.empty()) {
        return false;
    }
    auto mode = FindProcessOverrideMode(processName, nullptr);
    if (!mode.empty()) {
        return mode != L"disabled";
    }
    // With Only change the apps I pick on, the shell needs a process
    // override row, which was checked above.
    if (IsNamedProcess(processName, kShellProcesses)) {
        return Wh_GetIntSetting(L"Apps.OnlyPickedApps") == 0;
    }
    // DWM draws the title bars of most windows. Changing its text is a
    // separate choice because it reaches every window on the desktop.
    if (EqualsCI(processName, kTitleBarProcess)) {
        return Wh_GetIntSetting(L"General.ChangeTitleBars") != 0;
    }
    for (const auto& app : kOptionalApps) {
        if (EqualsCI(processName, app.process)) {
            return Wh_GetIntSetting(app.setting) != 0;
        }
    }
    // Any other process is here because the user added it, or a pattern such
    // as *, to the mod's process inclusion list.
    return !IsNamedProcess(processName, kBackgroundProcesses) && !IsConsoleProcess() &&
           !IsChromiumChildProcess();
}

// ---------------------------------------------------------------------------
// Font classification
// ---------------------------------------------------------------------------

bool IsMonospaceName(std::wstring_view lowerName) {
    static constexpr const wchar_t* kExact[] = {
        L"consolas",
        L"courier",
        L"courier new",
        L"lucida console",
        L"lucida sans typewriter",
        L"cascadia mono",
        L"cascadia code",
        L"fira code",
        L"fira mono",
        L"source code pro",
        L"inconsolata",
        L"anonymous pro",
        L"hack",
        L"iosevka",
        L"cousine",
        L"terminal",
        L"fixedsys",
        L"ms gothic",
        L"ms mincho",
        L"nsimsun",
        L"simsun",
        L"mingliu",
        L"pmingliu",
        L"batang",
        L"gulim",
        L"dotum",
    };
    for (auto exact : kExact) {
        if (EqualsCI(lowerName, exact)) {
            return true;
        }
    }
    // "Monotype" is a vendor prefix, not a monospace marker. Keep the common
    // proportional Monotype faces out of the false-positive set before the
    // broad "mono" substring check below.
    if (ContainsCI(lowerName, L"monotype") &&
        !ContainsCI(lowerName, L"mono ") && !ContainsCI(lowerName, L" mono")) {
        return false;
    }
    static constexpr const wchar_t* kParts[] = {
        L"mono", L"console", L"courier", L"fixed", L"terminal",
    };
    for (auto part : kParts) {
        if (ContainsCI(lowerName, part)) {
            return true;
        }
    }
    return false;
}

bool IsSymbolName(std::wstring_view lowerName) {
    static constexpr const wchar_t* kExact[] = {
        L"symbol",
        L"marlett",
        L"wingdings",
        L"wingdings 2",
        L"wingdings 3",
        L"webdings",
        L"segoe ui symbol",
        L"segoe ui emoji",
        L"segoe ui historic",
        L"segoe fluent icons",
        L"segoe mdl2 assets",
        L"cambria math",
    };
    for (auto exact : kExact) {
        if (EqualsCI(lowerName, exact)) {
            return true;
        }
    }
    static constexpr const wchar_t* kParts[] = {
        L"symbol",  L"emoji",     L"mdl2",     L"fluent icons",
        L"marlett", L"wingdings", L"webdings",
    };
    for (auto part : kParts) {
        if (ContainsCI(lowerName, part)) {
            return true;
        }
    }
    return false;
}

bool IsProtectedScriptName(std::wstring_view lowerName) {
    for (auto exact : kProtectedScriptFamilies) {
        if (EqualsCI(lowerName, exact)) {
            return true;
        }
    }
    static constexpr const wchar_t* kPrefixes[] = {
        L"microsoft yahei", L"microsoft jhenghei", L"malgun gothic",
        L"noto sans cjk",   L"noto serif cjk",     L"source han",
        L"dengxian",
    };
    for (auto prefix : kPrefixes) {
        if (StartsWithCI(lowerName, prefix)) {
            return true;
        }
    }
    return false;
}

bool IsUnsupportedCharset(BYTE charset) {
    switch (charset) {
        case SYMBOL_CHARSET:
        case OEM_CHARSET:
        case MAC_CHARSET:
        case THAI_CHARSET:
        case HEBREW_CHARSET:
        case ARABIC_CHARSET:
        case VIETNAMESE_CHARSET:
        case GB2312_CHARSET:
        case CHINESEBIG5_CHARSET:
        case HANGEUL_CHARSET:
        case JOHAB_CHARSET:
            return true;
        default:
            return false;
    }
}

// A family pattern is an exact name, or a prefix followed by a single '*'
// such as "Segoe UI Variable*".
bool IsFamilyPattern(std::wstring_view pattern) {
    return pattern.size() > 1 && pattern.back() == L'*';
}

bool MatchesFamilyPattern(std::wstring_view family, std::wstring_view pattern) {
    if (IsFamilyPattern(pattern)) {
        return StartsWithCI(family, pattern.substr(0, pattern.size() - 1));
    }
    return EqualsCI(family, pattern);
}

// Rejects patterns that would match every family, such as "*".
bool IsUsableFamilyPattern(std::wstring_view pattern) {
    return pattern.find_first_not_of(L"* \t") != std::wstring_view::npos;
}

bool IsExcludedFamily(const std::wstring& lowerName, const Runtime& rt) {
    for (const auto& excluded : rt.excludedFamilies) {
        if (MatchesFamilyPattern(lowerName, excluded)) {
            return true;
        }
    }
    return false;
}

bool IsProtectedFamily(const std::wstring& lowerName, BYTE charset,
                       bool fixedPitch, const Runtime& rt, bool explicitRule) {
    return lowerName.empty() || lowerName[0] == L'@' ||
           IsUnsupportedCharset(charset) ||
           (!explicitRule && !rt.settings.replaceMonospace &&
            (fixedPitch || IsMonospaceName(lowerName))) ||
           IsSymbolName(lowerName) || IsProtectedScriptName(lowerName) ||
           IsExcludedFamily(lowerName, rt);
}

bool IsTargetFamily(std::wstring_view name, const ReplacementFont& font) {
    return !name.empty() &&
           (EqualsCI(name, font.family) ||
            EqualsCI(name, font.dwFamily) ||
            std::any_of(font.gdiFaces.begin(), font.gdiFaces.end(),
                        [name](const auto& face) { return EqualsCI(name, face); }));
}

const ReplacementFont* FindRuleReplacement(std::wstring_view family,
                                           const Runtime& rt) {
    for (const auto& rule : rt.fontRules) {
        if (MatchesFamilyPattern(family, rule.source)) {
            return &rule.replacement;
        }
    }
    return nullptr;
}

bool IsListedSourceFamily(std::wstring_view family, const Runtime& rt) {
    return std::any_of(rt.replaceFamilies.begin(), rt.replaceFamilies.end(),
                       [family](const auto& name) {
                           return MatchesFamilyPattern(family, name);
                       });
}

const ReplacementFont* SelectReplacement(std::wstring_view family,
                                         const Runtime& rt, bool latePass) {
    // Apps can create another font from a LOGFONT that already has the
    // replacement face. Keep rule destinations on creation and draw paths.
    for (const auto& rule : rt.fontRules) {
        if (IsTargetFamily(family, rule.replacement)) {
            return nullptr;
        }
    }
    bool isDefaultFont = IsTargetFamily(family, rt.defaultFont);
    if (const auto* ruleFont = FindRuleReplacement(family, rt)) {
        return latePass && isDefaultFont ? nullptr : ruleFont;
    }
    if (IsListedSourceFamily(family, rt) ||
        (!rt.settings.replaceListedOnly && (rt.settings.replaceAllFonts || isDefaultFont))) {
        return &rt.defaultFont;
    }
    return nullptr;
}

const std::wstring& GdiFaceForWeight(const ReplacementFont& font, int weight) {
    weight = weight == FW_DONTCARE ? FW_NORMAL : std::clamp(weight, 100, 1000);
    auto begin = std::begin(kGdiSampleWeights);
    auto above = std::lower_bound(begin, std::end(kGdiSampleWeights), weight);
    if (above != begin && weight - above[-1] < *above - weight) {
        above--;
    }
    return font.gdiFaces[above - begin];
}

struct FamilySuffix {
    std::wstring_view text;
    int weight;
};

const FamilySuffix* FindFamilySuffix(std::wstring_view family) {
    static constexpr FamilySuffix suffixes[] = {
        {L" extra light", 200}, {L" extralight", 200},
        {L" ultra light", 200}, {L" ultralight", 200},
        {L" semi light", 350},  {L" semilight", 350},
        {L" semi bold", 600},   {L" semibold", 600},
        {L" demi bold", 600},   {L" demibold", 600},
        {L" extra bold", 800},  {L" extrabold", 800},
        {L" ultra bold", 800},  {L" ultrabold", 800},
        {L" extra black", 950}, {L" extrablack", 950},
        {L" thin", 100},        {L" light", 300},
        {L" regular", 400},     {L" normal", 400},
        {L" book", 400},        {L" medium", 500},
        {L" bold", 700},        {L" black", 900},
        {L" heavy", 900},       {L" italic", 0},
        {L" oblique", 0},
    };
    for (const auto& suffix : suffixes) {
        if (family.size() > suffix.text.size() && family.ends_with(suffix.text)) {
            return &suffix;
        }
    }
    return nullptr;
}

int NamedFontWeight(std::wstring_view lowerFamily) {
    const auto* suffix = FindFamilySuffix(lowerFamily);
    return suffix ? suffix->weight : 0;
}

int SourceWeight(int namedWeight, int requestedWeight) {
    if (namedWeight && (requestedWeight == FW_DONTCARE || requestedWeight == FW_NORMAL)) {
        return namedWeight;
    }
    return requestedWeight;
}

int ChooseGdiWeight(int originalWeight, const Runtime& rt) {
    if (rt.settings.fontWeight == 0 ||
        (originalWeight >= 600 && !rt.settings.forceBaseWeight)) {
        return originalWeight;
    }
    return rt.settings.fontWeight;
}

DWRITE_FONT_WEIGHT ChooseDWriteWeight(DWRITE_FONT_WEIGHT originalWeight,
                                      int namedWeight,
                                      const Runtime& rt) {
    return static_cast<DWRITE_FONT_WEIGHT>(
        ChooseGdiWeight(SourceWeight(namedWeight, originalWeight), rt));
}

// ---------------------------------------------------------------------------
// Logging
// ---------------------------------------------------------------------------

void LogInitInfo(const Runtime& rt, const std::wstring& processName) {
    Wh_Log(L"Change More Fonts in %s", processName.c_str());
    Wh_Log(L"Requested family='%s' weight=%d forceBaseWeight=%d size=%d%%",
           rt.defaultFont.family.c_str(), rt.settings.fontWeight,
           rt.settings.forceBaseWeight ? 1 : 0, rt.settings.fontScale);
    Wh_Log(L"DirectWrite family='%s' active=%d", rt.defaultFont.dwFamily.c_str(),
           rt.dwValid && !rt.settings.disableMod && !rt.settings.disableDirectWrite);
    Wh_Log(L"GDI regular face='%s' bold face='%s' active=%d",
           GdiFaceForWeight(rt.defaultFont, FW_NORMAL).c_str(),
           GdiFaceForWeight(rt.defaultFont, FW_BOLD).c_str(),
           rt.gdiValid && !rt.settings.disableMod && !rt.settings.disableGdi);
    if (!GdiFaceForWeight(rt.dialogFont, FW_NORMAL).empty()) {
        Wh_Log(L"Classic dialog face='%s'",
               GdiFaceForWeight(rt.dialogFont, FW_NORMAL).c_str());
    }
    for (const auto& rule : rt.fontRules) {
        Wh_Log(L"Rule '%s' -> '%s' (GDI='%s', DirectWrite='%s')",
               rule.source.c_str(), rule.replacement.family.c_str(),
               GdiFaceForWeight(rule.replacement, FW_NORMAL).c_str(),
               rule.replacement.dwFamily.c_str());
    }
    Wh_Log(
        L"Known limits: WebView2 content and layout ranges with custom font "
        L"collections lacking the target family. Window title bars change "
        L"only with Change title bar text on.");
}

// ---------------------------------------------------------------------------
// GDI face resolution
// ---------------------------------------------------------------------------

struct GdiCandidate {
    std::wstring name;
    std::wstring base;
    bool italic;
};

struct GdiFontCatalog {
    HDC dc;
    std::unordered_map<std::wstring, GdiCandidate> candidates;
    bool failed = false;

    explicit GdiFontCatalog(bool enabled)
        : dc(enabled ? CreateCompatibleDC(nullptr) : nullptr) {}
    ~GdiFontCatalog() {
        if (dc) {
            DeleteDC(dc);
        }
    }
    GdiFontCatalog(const GdiFontCatalog&) = delete;
    GdiFontCatalog& operator=(const GdiFontCatalog&) = delete;
};

int CALLBACK GdiEnumProc(const LOGFONTW* logFont,
                         const TEXTMETRICW*, DWORD, LPARAM lParam) {
    auto& catalog = *reinterpret_cast<GdiFontCatalog*>(lParam);
    try {
        std::wstring name(logFont->lfFaceName,
                          wcsnlen(logFont->lfFaceName, LF_FACESIZE));
        if (name.empty() || name[0] == L'@') {
            return 1;
        }
        auto lower = ToLower(name);
        auto [entry, inserted] = catalog.candidates.try_emplace(lower);
        if (inserted) {
            auto* suffix = FindFamilySuffix(lower);
            entry->second = {std::move(name),
                             suffix ? lower.substr(0, lower.size() - suffix->text.size())
                                    : std::wstring(),
                             logFont->lfItalic != 0};
        } else if (!logFont->lfItalic) {
            entry->second.italic = false;
        }
        return 1;
    } catch (...) {
        catalog.failed = true;
        return 0;
    }
}

void EnumerateGdiFonts(GdiFontCatalog& catalog) {
    LOGFONTW filter{};
    filter.lfCharSet = DEFAULT_CHARSET;
    int result = EnumFontFamiliesExW(catalog.dc, &filter, GdiEnumProc,
                                     reinterpret_cast<LPARAM>(&catalog), 0);
    if (!result || catalog.failed) {
        catalog.failed = true;
        Wh_Log(L"GDI font enumeration did not complete");
    }
}

int GetRealizedGdiWeight(HDC dc, const std::wstring& face, int weight) {
    LOGFONTW logFont = {};
    logFont.lfHeight = -16;
    logFont.lfWeight = weight;
    logFont.lfCharSet = DEFAULT_CHARSET;
    wcsncpy_s(logFont.lfFaceName, face.c_str(), _TRUNCATE);

    HFONT font = nullptr;
    if (g_origCreateFontIndirectW) {
        font = g_origCreateFontIndirectW(&logFont);
    } else {
        font = CreateFontIndirectW(&logFont);
    }
    if (!font) {
        return -1;
    }

    int realizedWeight = -1;
    HGDIOBJ old = SelectObject(dc, font);
    if (old && old != HGDI_ERROR) {
        wchar_t selected[LF_FACESIZE] = {};
        TEXTMETRICW metrics{};
        if (GetTextFaceW(dc, LF_FACESIZE, selected) > 0 &&
            EqualsCI(selected, face) && GetTextMetricsW(dc, &metrics)) {
            realizedWeight = metrics.tmWeight;
        }
        SelectObject(dc, old);
    }
    DeleteObject(font);
    return realizedWeight;
}

std::wstring ChooseGdiFace(HDC dc, const std::vector<const GdiCandidate*>& candidates,
                           int targetWeight, const std::wstring& family) {
    int weight = GetRealizedGdiWeight(dc, family, targetWeight);
    std::wstring best = weight >= 0 ? family : L"";
    int bestDistance = weight >= 0 ? std::abs(weight - targetWeight) : INT_MAX;
    for (const auto& candidate : candidates) {
        if (!bestDistance) {
            break;
        }
        if (candidate->italic || EqualsCI(candidate->name, family)) {
            continue;
        }
        weight = GetRealizedGdiWeight(dc, candidate->name, targetWeight);
        if (weight >= 0 && std::abs(weight - targetWeight) < bestDistance) {
            best = candidate->name;
            bestDistance = std::abs(weight - targetWeight);
        }
    }
    return best;
}

bool ResolveGdiFaces(ReplacementFont& font, const GdiFontCatalog& catalog) {
    if (font.family.size() >= LF_FACESIZE) {
        Wh_Log(L"Font family '%s' is too long for GDI (maximum %d characters)",
               font.family.c_str(), LF_FACESIZE - 1);
        return false;
    }
    if (!catalog.dc || catalog.failed) {
        return false;
    }

    auto lower = ToLower(font.family);
    std::vector<const GdiCandidate*> candidates;
    for (const auto& [name, candidate] : catalog.candidates) {
        if (name == lower || candidate.base == lower) {
            candidates.push_back(&candidate);
        }
    }
    if (candidates.empty()) {
        Wh_Log(L"No GDI face matching '%s' was found", font.family.c_str());
        return false;
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const auto* a, const auto* b) { return a->name < b->name; });

    auto regular = ChooseGdiFace(catalog.dc, candidates, FW_NORMAL, font.family);
    if (regular.empty()) {
        Wh_Log(L"Could not verify a GDI face for '%s'", font.family.c_str());
        return false;
    }

    for (size_t i = 0; i < font.gdiFaces.size(); i++) {
        int weight = kGdiSampleWeights[i];
        auto face = weight == FW_NORMAL
                        ? regular
                        : ChooseGdiFace(catalog.dc, candidates, weight, font.family);
        font.gdiFaces[i] = face.empty() ? regular : std::move(face);
    }
    return true;
}

// ---------------------------------------------------------------------------
// DirectWrite helpers
// ---------------------------------------------------------------------------

IDWriteFactory* g_dwFactory = nullptr;
HMODULE g_dwModule = nullptr;
bool g_gdiHooksInstalled = false;
bool g_dwHooksInstalled = false;

std::wstring GetLocalizedFamilyName(IDWriteLocalizedStrings* names) {
    if (!names) {
        return {};
    }
    UINT32 index = 0;
    BOOL exists = FALSE;
    names->FindLocaleName(L"en-us", &index, &exists);
    if (!exists) {
        index = 0;
    }
    UINT32 length = 0;
    if (FAILED(names->GetStringLength(index, &length)) || length == 0 ||
        length > 256) {
        return {};
    }
    std::wstring result(length + 1, L'\0');
    if (FAILED(names->GetString(index, result.data(), length + 1))) {
        return {};
    }
    result.resize(length);
    return result;
}

std::wstring GetFamilyName(IDWriteFontFamily* family) {
    ComPtr<IDWriteLocalizedStrings> names;
    if (!family || FAILED(family->GetFamilyNames(names.GetAddressOf()))) {
        return {};
    }
    return GetLocalizedFamilyName(names.Get());
}

bool FindDWriteFamilyExact(IDWriteFontCollection* collection,
                           const std::wstring& name,
                           std::wstring* result) {
    if (!collection || name.empty()) {
        return false;
    }
    UINT32 index = 0;
    BOOL exists = FALSE;
    if (FAILED(collection->FindFamilyName(name.c_str(), &index, &exists)) ||
        !exists) {
        return false;
    }
    IDWriteFontFamily* family = nullptr;
    if (FAILED(collection->GetFontFamily(index, &family)) || !family) {
        return false;
    }
    auto actual = GetFamilyName(family);
    family->Release();
    if (actual.empty()) {
        actual = name;
    }
    *result = std::move(actual);
    return true;
}

std::wstring StripWeightSuffix(const std::wstring& name) {
    auto lower = ToLower(name);
    auto* suffix = FindFamilySuffix(lower);
    return suffix ? Trim(name.substr(0, name.size() - suffix->text.size())) : name;
}

// Finds a family by name, or by name without a weight suffix such as Medium.
bool FindDWriteFamily(IDWriteFontCollection* collection, const std::wstring& name,
                      std::wstring* result) {
    if (FindDWriteFamilyExact(collection, name, result)) {
        return true;
    }
    auto stripped = StripWeightSuffix(name);
    return !EqualsCI(stripped, name) &&
           FindDWriteFamilyExact(collection, stripped, result);
}

bool ResolveDWriteFamily(ReplacementFont& target, IDWriteFontCollection* collection,
                         int fontWeight) {
    if (!collection) {
        return false;
    }

    std::wstring resolved;
    if (!FindDWriteFamily(collection, target.family, &resolved)) {
        Wh_Log(L"DirectWrite family '%s' was not found", target.family.c_str());
        return false;
    }

    int baseWeight = fontWeight ? fontWeight : FW_NORMAL;
    IDWriteTextFormat* testFormat = nullptr;
    HRESULT hr = g_dwFactory->CreateTextFormat(
        resolved.c_str(), nullptr, static_cast<DWRITE_FONT_WEIGHT>(baseWeight),
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"en-us",
        &testFormat);
    if (FAILED(hr) || !testFormat) {
        hr = g_dwFactory->CreateTextFormat(
            resolved.c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f,
            L"en-us", &testFormat);
    }
    if (FAILED(hr) || !testFormat) {
        Wh_Log(L"DirectWrite CreateTextFormat failed for '%s' (hr=0x%08X)",
               resolved.c_str(), static_cast<unsigned>(hr));
        return false;
    }
    testFormat->Release();

    UINT32 familyIndex = 0;
    BOOL exists = FALSE;
    if (SUCCEEDED(collection->FindFamilyName(resolved.c_str(), &familyIndex,
                                             &exists)) &&
        exists) {
        IDWriteFontFamily* family = nullptr;
        if (SUCCEEDED(collection->GetFontFamily(familyIndex, &family)) &&
            family) {
            std::vector<int> weights;
            UINT32 fontCount = family->GetFontCount();
            for (UINT32 i = 0; i < fontCount && i < 32; i++) {
                IDWriteFont* font = nullptr;
                if (SUCCEEDED(family->GetFont(i, &font)) && font) {
                    int weight = static_cast<int>(font->GetWeight());
                    if (std::find(weights.begin(), weights.end(), weight) ==
                        weights.end()) {
                        weights.push_back(weight);
                    }
                    font->Release();
                }
            }
            family->Release();
            std::wstring weightList;
            for (int weight : weights) {
                if (!weightList.empty()) {
                    weightList += L",";
                }
                weightList += std::to_wstring(weight);
            }
            Wh_Log(L"DirectWrite family '%s' weights=[%s]", resolved.c_str(),
                   weightList.c_str());
        }
    }

    target.dwFamily = std::move(resolved);
    return true;
}

// ---------------------------------------------------------------------------
// Family name suggestions
// ---------------------------------------------------------------------------

// Case-insensitive edit distance, capped to keep the search cheap.
size_t FamilyNameDistance(std::wstring_view a, std::wstring_view b, size_t limit) {
    if ((a.size() > b.size() ? a.size() - b.size() : b.size() - a.size()) > limit) {
        return limit + 1;
    }
    std::vector<size_t> previous(b.size() + 1), current(b.size() + 1);
    for (size_t j = 0; j <= b.size(); j++) {
        previous[j] = j;
    }
    for (size_t i = 1; i <= a.size(); i++) {
        current[0] = i;
        size_t rowMin = current[0];
        for (size_t j = 1; j <= b.size(); j++) {
            size_t cost = towlower(a[i - 1]) == towlower(b[j - 1]) ? 0 : 1;
            current[j] = std::min({previous[j] + 1, current[j - 1] + 1,
                                   previous[j - 1] + cost});
            rowMin = std::min(rowMin, current[j]);
        }
        if (rowMin > limit) {
            return limit + 1;
        }
        std::swap(previous, current);
    }
    return previous[b.size()];
}

// Finds the installed family closest to a name that didn't resolve, such as
// "Zen Maru Gothic" for "zen maru gothik" or "Cascadia Code" for "Cascadia".
std::wstring SuggestFamily(const std::wstring& requested, const GdiFontCatalog& catalog,
                           IDWriteFontCollection* collection) {
    std::vector<std::wstring> names;
    for (const auto& [lower, candidate] : catalog.candidates) {
        names.push_back(candidate.name);
    }
    if (collection) {
        UINT32 count = collection->GetFontFamilyCount();
        for (UINT32 i = 0; i < count; i++) {
            ComPtr<IDWriteFontFamily> family;
            if (SUCCEEDED(collection->GetFontFamily(i, family.GetAddressOf()))) {
                auto name = GetFamilyName(family.Get());
                if (!name.empty()) {
                    names.push_back(std::move(name));
                }
            }
        }
    }
    const size_t limit = std::max<size_t>(2, requested.size() / 4);
    std::wstring best;
    size_t bestScore = SIZE_MAX;
    for (const auto& name : names) {
        // Prefer a family that starts with the request, then the shortest.
        size_t score = requested.size() >= 3 && StartsWithCI(name, requested)
                           ? name.size() - requested.size()
                           : (FamilyNameDistance(requested, name, limit) + 1) * 100;
        if (score <= limit * 100 + 100 && score < bestScore) {
            best = name;
            bestScore = score;
        }
    }
    return best;
}

// ---------------------------------------------------------------------------
// Settings and runtime construction
// ---------------------------------------------------------------------------

std::wstring FirstFontFamily(std::wstring_view value) {
    auto parts = SplitList(value);
    // If a fallback list was pasted, use its first family.
    return parts.empty() ? L"" : std::move(parts.front());
}

int NormalizeFontWeight(int weight) {
    return weight == 0 ? 0 : std::clamp(weight, 100, 900);
}

int NormalizeFontScale(int scale) {
    return scale <= 0 ? 100 : std::clamp(scale, 50, 200);
}

void ApplyProcessOverride(Settings& settings, std::wstring_view processName) {
    int i = 0;
    auto mode = FindProcessOverrideMode(processName, &i);
    if (mode == L"disabled") {
        settings.disableMod = true;
    } else if (mode == L"custom") {
        settings.processFontFamily = FirstFontFamily(
            ReadIndexedStringSetting(L"ProcessOverrides[%d].FontFamily", i));
        if (!settings.processFontFamily.empty()) {
            // The app's own font covers its dialogs too.
            settings.dialogFontFamily.clear();
        }
        int weight = Wh_GetIntSetting(L"ProcessOverrides[%d].FontWeight", i);
        if (weight >= 0) {
            settings.fontWeight = NormalizeFontWeight(weight);
        }
        int scale = Wh_GetIntSetting(L"ProcessOverrides[%d].TextSize", i);
        if (scale > 0) {
            settings.fontScale = NormalizeFontScale(scale);
        }
    }
}

Settings LoadSettings(std::wstring_view processName) {
    Settings settings;
    auto family = FirstFontFamily(ReadStringSetting(L"General.FontFamily"));
    if (!family.empty()) {
        settings.fontFamily = std::move(family);
    }
    settings.dialogFontFamily =
        FirstFontFamily(ReadStringSetting(L"General.DialogFontFamily"));
    settings.fontWeight = NormalizeFontWeight(Wh_GetIntSetting(L"General.FontWeight"));
    settings.fontScale = NormalizeFontScale(Wh_GetIntSetting(L"General.TextSize"));
    settings.forceBaseWeight =
        Wh_GetIntSetting(L"General.ForceBaseWeight") != 0;
    settings.disableMod = Wh_GetIntSetting(L"General.DisableMod") != 0;

    settings.disableGdi = Wh_GetIntSetting(L"Rendering.DisableGdi") != 0;
    settings.disableGdiDrawing =
        Wh_GetIntSetting(L"Rendering.DisableGdiDrawing") != 0;
    settings.disableDirectWrite =
        Wh_GetIntSetting(L"Rendering.DisableDirectWrite") != 0;
    settings.refreshWindows = Wh_GetIntSetting(L"Rendering.RefreshWindows") != 0;

    settings.replaceAllFonts =
        Wh_GetIntSetting(L"Exclusions.ReplaceAllFonts") != 0;
    settings.replaceListedOnly =
        Wh_GetIntSetting(L"Exclusions.ReplaceListedOnly") != 0;
    settings.replaceMonospace =
        Wh_GetIntSetting(L"Exclusions.ReplaceMonospace") != 0;

    settings.additionalFamilies =
        SplitList(ReadStringSetting(L"Exclusions.AdditionalFonts"));
    settings.extraExcludedFamilies =
        SplitList(ReadStringSetting(L"Exclusions.ExcludedFonts"));

    ApplyProcessOverride(settings, processName);
    return settings;
}

std::shared_ptr<Runtime> BuildRuntime(Settings settings, bool refreshFonts) {
    InternalScope internalScope;

    auto runtime = std::make_shared<Runtime>();
    runtime->settings = std::move(settings);

    if (!runtime->settings.replaceListedOnly) {
        for (auto family : kDefaultReplaceFamilies) {
            AddUnique(runtime->replaceFamilies, family);
        }
    }
    auto addPatterns = [](std::vector<std::wstring>& list,
                          const std::vector<std::wstring>& patterns) {
        for (const auto& pattern : patterns) {
            if (IsUsableFamilyPattern(pattern)) {
                AddUnique(list, pattern);
            } else {
                Wh_Log(L"Ignored font pattern '%s' because it matches every family",
                       pattern.c_str());
            }
        }
    };
    addPatterns(runtime->replaceFamilies, runtime->settings.additionalFamilies);
    addPatterns(runtime->excludedFamilies, runtime->settings.extraExcludedFamilies);

    ComPtr<IDWriteFontCollection>& collection = runtime->dwCollection;
    if (!runtime->settings.disableDirectWrite && g_dwFactory &&
        FAILED(g_dwFactory->GetSystemFontCollection(
                           collection.GetAddressOf(), refreshFonts))) {
        Wh_Log(L"Could not read the DirectWrite system font collection");
    }
    GdiFontCatalog catalog(!runtime->settings.disableGdi);
    if (catalog.dc) {
        EnumerateGdiFonts(catalog);
    } else if (!runtime->settings.disableGdi) {
        Wh_Log(L"Could not create a device context for GDI font resolution");
    }
    std::unordered_map<std::wstring, ReplacementFont> resolvedFonts;
    auto resolveFont = [&](const std::wstring& family) -> const ReplacementFont& {
        auto [entry, inserted] = resolvedFonts.try_emplace(ToLower(family));
        auto& font = entry->second;
        if (inserted) {
            font.family = family;
            if (!runtime->settings.disableGdi) {
                runtime->gdiValid |= ResolveGdiFaces(font, catalog);
            }
            runtime->dwValid |= ResolveDWriteFamily(font, collection.Get(),
                                                   runtime->settings.fontWeight);
            if (!runtime->settings.disableGdi && family.size() < LF_FACESIZE &&
                GdiFaceForWeight(font, FW_NORMAL).empty()) {
                runtime->missingGdiFamilies.push_back(family);
            }
            if (!runtime->settings.disableDirectWrite && font.dwFamily.empty()) {
                runtime->missingDwFamilies.push_back(family);
            }
            if (GdiFaceForWeight(font, FW_NORMAL).empty() && font.dwFamily.empty()) {
                runtime->awaitingInstall = true;
                auto suggestion = SuggestFamily(family, catalog, collection.Get());
                if (!suggestion.empty() && !EqualsCI(suggestion, family)) {
                    Wh_Log(L"Font family '%s' isn't installed. Did you mean '%s'?",
                           family.c_str(), suggestion.c_str());
                }
            }
        }
        return font;
    };
    auto& defaultFont = runtime->defaultFont;
    const auto& globalFamily = runtime->settings.fontFamily;
    const auto& processFamily = runtime->settings.processFontFamily;
    defaultFont = resolveFont(processFamily.empty() ? globalFamily : processFamily);
    if (!processFamily.empty() && !EqualsCI(processFamily, globalFamily)) {
        bool needGdi = !runtime->settings.disableGdi &&
                       GdiFaceForWeight(defaultFont, FW_NORMAL).empty();
        bool needDw = !runtime->settings.disableDirectWrite && defaultFont.dwFamily.empty();
        const auto* fallback = needGdi || needDw ? &resolveFont(globalFamily) : nullptr;
        if (needGdi && !GdiFaceForWeight(*fallback, FW_NORMAL).empty()) {
            defaultFont.gdiFaces = fallback->gdiFaces;
            Wh_Log(L"GDI uses global family '%s' because process family '%s' is unavailable",
                   globalFamily.c_str(), processFamily.c_str());
        }
        if (needDw && !fallback->dwFamily.empty()) {
            defaultFont.dwFamily = fallback->dwFamily;
            Wh_Log(L"DirectWrite uses global family '%s' because process family '%s' is unavailable",
                   globalFamily.c_str(), processFamily.c_str());
        }
    }

    // Classic dialogs draw with GDI, so the family only needs GDI faces.
    const auto& dialogFamily = runtime->settings.dialogFontFamily;
    if (!dialogFamily.empty() && !runtime->settings.disableGdi) {
        const auto& font = resolveFont(dialogFamily);
        if (!GdiFaceForWeight(font, FW_NORMAL).empty()) {
            runtime->dialogFont = font;
        } else {
            Wh_Log(L"Classic dialogs use '%s' because '%s' is unavailable",
                   defaultFont.family.c_str(), dialogFamily.c_str());
        }
    }

    for (int i = 0;; i++) {
        auto mode = ReadIndexedStringSetting(L"FontReplacementRules[%d].Mode", i);
        if (mode.empty()) {
            break;
        }
        if (mode != L"replace") {
            continue;
        }
        auto source = Trim(ReadIndexedStringSetting(L"FontReplacementRules[%d].SourceFamily", i));
        auto family = FirstFontFamily(
            ReadIndexedStringSetting(L"FontReplacementRules[%d].ReplacementFamily", i));
        if (source.empty() || family.empty() || FindRuleReplacement(source, *runtime)) {
            continue;
        }
        if (!IsUsableFamilyPattern(source)) {
            Wh_Log(L"Skipped font rule for '%s' because it matches every family",
                   source.c_str());
            continue;
        }
        if (IsProtectedFamily(ToLower(source), DEFAULT_CHARSET, false, *runtime, true)) {
            Wh_Log(L"Skipped font rule for protected or excluded source '%s'", source.c_str());
            continue;
        }
        runtime->fontRules.push_back({std::move(source), resolveFont(family)});
    }
    return runtime;
}

// ---------------------------------------------------------------------------
// GDI hooks
// ---------------------------------------------------------------------------

using CreateFontIndirectA_t = decltype(&CreateFontIndirectA);
using CreateFontIndirectExW_t = decltype(&CreateFontIndirectExW);
using CreateFontIndirectExA_t = decltype(&CreateFontIndirectExA);
using CreateFontW_t = decltype(&CreateFontW);
using CreateFontA_t = decltype(&CreateFontA);
using DrawTextW_t = decltype(&DrawTextW);
using DrawTextExW_t = decltype(&DrawTextExW);

CreateFontIndirectA_t g_origCreateFontIndirectA = nullptr;
CreateFontIndirectExW_t g_origCreateFontIndirectExW = nullptr;
CreateFontIndirectExA_t g_origCreateFontIndirectExA = nullptr;
CreateFontW_t g_origCreateFontW = nullptr;
CreateFontA_t g_origCreateFontA = nullptr;
DrawTextW_t g_origDrawTextW = nullptr;
DrawTextExW_t g_origDrawTextExW = nullptr;

// Scales a GDI height or width, keeping its sign and a nonzero result.
int ScaleFontDimension(int value, int scale) {
    if (!value || scale == 100) {
        return value;
    }
    int scaled = MulDiv(value, scale, 100);
    return scaled ? scaled : (value > 0 ? 1 : -1);
}

// Some apps copy tmPitchAndFamily into a font request. Its low bits mean other
// things there, and proportional TrueType fonts set both, so only an exact
// FIXED_PITCH counts.
bool IsFixedPitch(DWORD pitchAndFamily) {
    return (pitchAndFamily & 3) == FIXED_PITCH;
}

// Where a GDI font request comes from.
enum class GdiFontUse {
    create,  // An app creates a font.
    dialog,  // user32 creates the font of a classic dialog.
    draw,    // Text is drawn with a font that already exists.
};

const ReplacementFont* SelectGdiReplacement(std::wstring_view family,
                                            const Runtime& rt, GdiFontUse use) {
    const bool listed = IsListedSourceFamily(family, rt);
    if (!GdiFaceForWeight(rt.dialogFont, FW_NORMAL).empty()) {
        const bool ruled = FindRuleReplacement(family, rt) != nullptr;
        if (use == GdiFontUse::dialog &&
            (listed || ruled ||
             (rt.settings.replaceAllFonts && !rt.settings.replaceListedOnly))) {
            return &rt.dialogFont;
        }
        // Keep the dialog font when an app derives a bold or underlined font
        // from it, unless the family is also one the user replaces elsewhere.
        if (!listed && !ruled && IsTargetFamily(family, rt.dialogFont)) {
            return nullptr;
        }
    }
    return SelectReplacement(family, rt, use == GdiFontUse::draw);
}

void ApplyGdiFaceDecision(const Runtime& rt,
                          const std::wstring& face,
                          BYTE charset,
                          bool fixedPitch,
                          int& weight,
                          int& height,
                          int& width,
                          std::wstring& newFace,
                          bool& changed,
                          GdiFontUse use = GdiFontUse::create) {
    changed = false;
    std::wstring lower = ToLower(Trim(face));
    const auto* font = SelectGdiReplacement(lower, rt, use);
    if (!font || IsProtectedFamily(lower, charset, fixedPitch, rt,
                                   font != &rt.defaultFont && font != &rt.dialogFont)) {
        return;
    }

    // Listed sources can also be faces of the chosen replacement, as with
    // Segoe UI Semibold when the user has selected the classic Segoe UI family.
    int namedWeight = !IsTargetFamily(lower, *font) || IsListedSourceFamily(lower, rt)
                          ? NamedFontWeight(lower)
                          : 0;
    int newWeight = ChooseGdiWeight(SourceWeight(namedWeight, weight), rt);
    const auto& replacement = GdiFaceForWeight(*font, newWeight);
    if (replacement.empty()) {
        return;
    }
    if (!EqualsCI(replacement, face)) {
        newFace = replacement;
        changed = true;
    }
    if (weight != newWeight) {
        weight = newWeight;
        changed = true;
    }
    // Size applies when a font is created from another family. A font
    // derived from an existing replacement already has the scaled size, and
    // fonts selected before the mod loaded keep theirs while drawing.
    // A dialog always asks for its own font, so its size isn't scaled yet.
    if (use != GdiFontUse::draw && rt.settings.fontScale != 100 &&
        (use == GdiFontUse::dialog || !IsTargetFamily(lower, *font))) {
        int newHeight = ScaleFontDimension(height, rt.settings.fontScale);
        int newWidth = ScaleFontDimension(width, rt.settings.fontScale);
        if (newHeight != height || newWidth != width) {
            height = newHeight;
            width = newWidth;
            changed = true;
        }
    }
}

bool ApplyToLogFontW(const Runtime& rt, LOGFONTW* logFont,
                     GdiFontUse use = GdiFontUse::create) {
    if (!logFont) {
        return false;
    }
    std::wstring face(logFont->lfFaceName,
                      wcsnlen(logFont->lfFaceName, LF_FACESIZE));
    int weight = logFont->lfWeight;
    int height = logFont->lfHeight;
    int width = logFont->lfWidth;
    std::wstring newFace;
    bool changed = false;
    ApplyGdiFaceDecision(rt, face, logFont->lfCharSet,
                         IsFixedPitch(logFont->lfPitchAndFamily), weight,
                         height, width, newFace, changed, use);
    if (!changed) {
        return false;
    }
    if (!newFace.empty()) {
        wcsncpy_s(logFont->lfFaceName, newFace.c_str(), _TRUNCATE);
    }
    logFont->lfWeight = weight;
    logFont->lfHeight = height;
    logFont->lfWidth = width;
    return true;
}

// ---------------------------------------------------------------------------
// Classic dialog fonts
// ---------------------------------------------------------------------------

// user32 creates the font of a dialog template with CreateFontIndirectW, then
// calls GetTextFaceAliasW to check that it got the family it asked for. If the
// names differ, it drops the font and the dialog uses the bold System bitmap
// font. The hooks remember the last dialog font on the thread and answer that
// check with the requested name.
using GetTextFaceAliasW_t = int(WINAPI*)(HDC, int, LPWSTR);
GetTextFaceAliasW_t g_origGetTextFaceAliasW = nullptr;

struct DialogFontRequest {
    HFONT font;
    wchar_t face[LF_FACESIZE];
};
thread_local DialogFontRequest t_dialogFont = {};

uintptr_t g_user32Begin = 0;
uintptr_t g_user32End = 0;

void SetUser32Range(HMODULE user32) {
    if (!user32) {
        return;
    }
    auto* base = reinterpret_cast<const BYTE*>(user32);
    auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    g_user32Begin = reinterpret_cast<uintptr_t>(base);
    g_user32End = g_user32Begin + nt->OptionalHeader.SizeOfImage;
}

bool IsUser32Address(void* address) {
    const auto value = reinterpret_cast<uintptr_t>(address);
    return value >= g_user32Begin && value < g_user32End;
}

// Dialogs that use their own font are drawn through the same DrawText calls as
// other text. Remember their fonts so drawing doesn't replace them again.
SRWLOCK g_dialogFontsLock = SRWLOCK_INIT;
std::unordered_set<HFONT> g_dialogFonts;
std::atomic<bool> g_haveDialogFonts{false};

void TrackDialogFont(HFONT font, bool isDialogFont) {
    if (!font || (!isDialogFont && !g_haveDialogFonts.load(std::memory_order_acquire))) {
        return;
    }
    AcquireSRWLockExclusive(&g_dialogFontsLock);
    try {
        if (isDialogFont) {
            g_dialogFonts.insert(font);
            g_haveDialogFonts.store(true, std::memory_order_release);
        } else {
            // Windows reused the handle of a deleted dialog font.
            g_dialogFonts.erase(font);
        }
    } catch (...) {
        // Out of memory. The dialog may be drawn in the default font.
    }
    ReleaseSRWLockExclusive(&g_dialogFontsLock);
}

bool IsTrackedDialogFont(HGDIOBJ font) {
    if (!g_haveDialogFonts.load(std::memory_order_acquire)) {
        return false;
    }
    AcquireSRWLockShared(&g_dialogFontsLock);
    const bool found = g_dialogFonts.contains(static_cast<HFONT>(font));
    ReleaseSRWLockShared(&g_dialogFontsLock);
    return found;
}

int WINAPI GetTextFaceAliasW_Hook(HDC dc, int count, LPWSTR face) {
    const auto& request = t_dialogFont;
    if (request.font && GetRuntimeSnapshot() &&
        GetCurrentObject(dc, OBJ_FONT) == request.font) {
        const int length = static_cast<int>(wcsnlen(request.face, LF_FACESIZE)) + 1;
        if (!face) {
            return length;
        }
        if (count >= length) {
            wmemcpy(face, request.face, length);
            return length;
        }
    }
    return g_origGetTextFaceAliasW(dc, count, face);
}

// Explorer can paint with an HFONT cached before the mod was loaded or
// created inside a system component that bypassed the public creation APIs.
std::shared_ptr<const Runtime> GetGdiDrawRuntime() {
    if (t_internal) {
        return nullptr;
    }
    auto rt = GetRuntimeSnapshot();
    if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
        rt->settings.disableGdiDrawing || !rt->gdiValid) {
        return nullptr;
    }
    return rt;
}

class ScopedDrawFont {
   public:
    ScopedDrawFont(HDC dc, const Runtime& rt) : dc_(dc) {
        if (GetDeviceCaps(dc, TECHNOLOGY) != DT_RASDISPLAY) {
            return;
        }

        LOGFONTW logFont = {};
        HGDIOBJ selected = GetCurrentObject(dc, OBJ_FONT);
        if (IsTrackedDialogFont(selected)) {
            return;
        }
        if (GetObjectW(selected, sizeof(logFont), &logFont) != sizeof(logFont)) {
            return;
        }
        try {
            if (!ApplyToLogFontW(rt, &logFont, GdiFontUse::draw)) {
                return;
            }
        } catch (...) {
            return;
        }
        font_ = CreateFontIndirectW(&logFont);
        if (font_) {
            original_ = SelectObject(dc, font_);
        }
    }

    ~ScopedDrawFont() {
        if (original_ && original_ != HGDI_ERROR) {
            SelectObject(dc_, original_);
        }
        if (font_) {
            DeleteObject(font_);
        }
    }

    ScopedDrawFont(const ScopedDrawFont&) = delete;
    ScopedDrawFont& operator=(const ScopedDrawFont&) = delete;

   private:
    HDC dc_;
    HFONT font_ = nullptr;
    HGDIOBJ original_ = nullptr;
};

int WINAPI DrawTextW_Hook(HDC dc, LPCWSTR text, int count, LPRECT rect,
                         UINT format) {
    auto rt = GetGdiDrawRuntime();
    if (!rt) {
        return g_origDrawTextW(dc, text, count, rect, format);
    }
    InternalScope scope;
    ScopedDrawFont drawFont(dc, *rt);
    return g_origDrawTextW(dc, text, count, rect, format);
}

int WINAPI DrawTextExW_Hook(HDC dc, LPWSTR text, int count, LPRECT rect,
                           UINT format, LPDRAWTEXTPARAMS params) {
    auto rt = GetGdiDrawRuntime();
    if (!rt) {
        return g_origDrawTextExW(dc, text, count, rect, format, params);
    }
    InternalScope scope;
    ScopedDrawFont drawFont(dc, *rt);
    return g_origDrawTextExW(dc, text, count, rect, format, params);
}

bool ConvertGdiFaceToAnsi(PCWSTR face, char (&result)[LF_FACESIZE]) {
    wchar_t roundTrip[LF_FACESIZE] = {};
    return WideCharToMultiByte(CP_ACP, 0, face, -1, result, LF_FACESIZE,
                               nullptr, nullptr) &&
           MultiByteToWideChar(CP_ACP, 0, result, -1, roundTrip, LF_FACESIZE) &&
           wcscmp(roundTrip, face) == 0;
}

void ApplyToLogFontA(const Runtime& rt, LOGFONTA* logFont) {
    if (!logFont || strnlen(logFont->lfFaceName, LF_FACESIZE) == LF_FACESIZE) {
        return;
    }
    LOGFONTW wide = {};
    wide.lfHeight = logFont->lfHeight;
    wide.lfWidth = logFont->lfWidth;
    wide.lfEscapement = logFont->lfEscapement;
    wide.lfOrientation = logFont->lfOrientation;
    wide.lfWeight = logFont->lfWeight;
    wide.lfItalic = logFont->lfItalic;
    wide.lfUnderline = logFont->lfUnderline;
    wide.lfStrikeOut = logFont->lfStrikeOut;
    wide.lfCharSet = logFont->lfCharSet;
    wide.lfOutPrecision = logFont->lfOutPrecision;
    wide.lfClipPrecision = logFont->lfClipPrecision;
    wide.lfQuality = logFont->lfQuality;
    wide.lfPitchAndFamily = logFont->lfPitchAndFamily;
    wchar_t originalWide[LF_FACESIZE] = {};
    if (!MultiByteToWideChar(CP_ACP, 0, logFont->lfFaceName, -1, originalWide,
                            LF_FACESIZE)) {
        return;
    }
    wcscpy_s(wide.lfFaceName, originalWide);
    if (!ApplyToLogFontW(rt, &wide)) {
        return;
    }
    if (!EqualsCI(wide.lfFaceName, originalWide)) {
        char face[LF_FACESIZE] = {};
        if (!ConvertGdiFaceToAnsi(wide.lfFaceName, face)) {
            return;
        }
        strncpy_s(logFont->lfFaceName, face, _TRUNCATE);
    }
    logFont->lfWeight = wide.lfWeight;
    logFont->lfHeight = wide.lfHeight;
    logFont->lfWidth = wide.lfWidth;
}

HFONT WINAPI CreateFontIndirectW_Hook(const LOGFONTW* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectW(logFont);
    }
    const bool fromDialog = IsUser32Address(__builtin_return_address(0));
    t_dialogFont.font = nullptr;
    if (fromDialog && !g_origGetTextFaceAliasW) {
        // user32 would reject a changed font and use the System bitmap font.
        return g_origCreateFontIndirectW(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectW(logFont);
        }
        LOGFONTW copy = *logFont;
        InternalScope scope;
        const bool changed = ApplyToLogFontW(
            *rt, &copy, fromDialog ? GdiFontUse::dialog : GdiFontUse::create);
        HFONT font = g_origCreateFontIndirectW(&copy);
        if (fromDialog && changed && font) {
            t_dialogFont.font = font;
            wcsncpy_s(t_dialogFont.face, logFont->lfFaceName, _TRUNCATE);
        }
        TrackDialogFont(font, fromDialog &&
                                  !GdiFaceForWeight(rt->dialogFont, FW_NORMAL).empty());
        return font;
    } catch (...) {
        return g_origCreateFontIndirectW(logFont);
    }
}

HFONT WINAPI CreateFontIndirectA_Hook(const LOGFONTA* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectA(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectA(logFont);
        }
        LOGFONTA copy = *logFont;
        InternalScope scope;
        ApplyToLogFontA(*rt, &copy);
        return g_origCreateFontIndirectA(&copy);
    } catch (...) {
        return g_origCreateFontIndirectA(logFont);
    }
}

template <typename T>
bool CopyExtendedLogFont(const T& original, T& copy) {
    const DWORD axes = original.elfDesignVector.dvNumAxes;
    if (axes > MM_MAX_NUMAXES) {
        return false;
    }
    const size_t size = offsetof(T, elfDesignVector) +
                        offsetof(DESIGNVECTOR, dvValues) + axes * sizeof(LONG);
    memcpy(&copy, &original, size);
    return true;
}

HFONT WINAPI CreateFontIndirectExW_Hook(const ENUMLOGFONTEXDVW* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectExW(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectExW(logFont);
        }
        ENUMLOGFONTEXDVW copy = {};
        if (!CopyExtendedLogFont(*logFont, copy)) {
            return g_origCreateFontIndirectExW(logFont);
        }
        InternalScope scope;
        ApplyToLogFontW(*rt, &copy.elfEnumLogfontEx.elfLogFont);
        return g_origCreateFontIndirectExW(&copy);
    } catch (...) {
        return g_origCreateFontIndirectExW(logFont);
    }
}

HFONT WINAPI CreateFontIndirectExA_Hook(const ENUMLOGFONTEXDVA* logFont) {
    if (t_internal) {
        return g_origCreateFontIndirectExA(logFont);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !logFont) {
            return g_origCreateFontIndirectExA(logFont);
        }
        ENUMLOGFONTEXDVA copy = {};
        if (!CopyExtendedLogFont(*logFont, copy)) {
            return g_origCreateFontIndirectExA(logFont);
        }
        InternalScope scope;
        ApplyToLogFontA(*rt, &copy.elfEnumLogfontEx.elfLogFont);
        return g_origCreateFontIndirectExA(&copy);
    } catch (...) {
        return g_origCreateFontIndirectExA(logFont);
    }
}

HFONT WINAPI CreateFontW_Hook(int height,
                              int width,
                              int escapement,
                              int orientation,
                              int weight,
                              DWORD italic,
                              DWORD underline,
                              DWORD strikeOut,
                              DWORD charset,
                              DWORD outPrecision,
                              DWORD clipPrecision,
                              DWORD quality,
                              DWORD pitchAndFamily,
                              LPCWSTR faceName) {
    if (t_internal) {
        return g_origCreateFontW(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !faceName) {
            return g_origCreateFontW(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }

        std::wstring face = faceName;
        std::wstring newFace;
        int newWeight = weight;
        int newHeight = height;
        int newWidth = width;
        bool changed = false;
        InternalScope scope;
        ApplyGdiFaceDecision(*rt, face, static_cast<BYTE>(charset),
                             IsFixedPitch(pitchAndFamily), newWeight,
                             newHeight, newWidth, newFace, changed);
        if (!changed) {
            return g_origCreateFontW(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }
        return g_origCreateFontW(
            newHeight, newWidth, escapement, orientation, newWeight, italic,
            underline, strikeOut, charset, outPrecision, clipPrecision, quality,
            pitchAndFamily, newFace.empty() ? faceName : newFace.c_str());
    } catch (...) {
        return g_origCreateFontW(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
}

HFONT WINAPI CreateFontA_Hook(int height,
                              int width,
                              int escapement,
                              int orientation,
                              int weight,
                              DWORD italic,
                              DWORD underline,
                              DWORD strikeOut,
                              DWORD charset,
                              DWORD outPrecision,
                              DWORD clipPrecision,
                              DWORD quality,
                              DWORD pitchAndFamily,
                              LPCSTR faceName) {
    if (t_internal) {
        return g_origCreateFontA(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
    try {
        auto rt = GetRuntimeSnapshot();
        if (!rt || rt->settings.disableMod || rt->settings.disableGdi ||
            !rt->gdiValid || !faceName) {
            return g_origCreateFontA(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }

        std::wstring face;
        {
            wchar_t wide[LF_FACESIZE] = {};
            if (!MultiByteToWideChar(CP_ACP, 0, faceName, -1, wide,
                                     LF_FACESIZE)) {
                return g_origCreateFontA(height, width, escapement, orientation,
                                         weight, italic, underline, strikeOut,
                                         charset, outPrecision, clipPrecision,
                                         quality, pitchAndFamily, faceName);
            }
            face = wide;
        }

        std::wstring newFace;
        int newWeight = weight;
        int newHeight = height;
        int newWidth = width;
        bool changed = false;
        InternalScope scope;
        ApplyGdiFaceDecision(*rt, face, static_cast<BYTE>(charset),
                             IsFixedPitch(pitchAndFamily), newWeight,
                             newHeight, newWidth, newFace, changed);
        char ansiFace[LF_FACESIZE] = {};
        if (!changed || (!newFace.empty() &&
                         !ConvertGdiFaceToAnsi(newFace.c_str(), ansiFace))) {
            return g_origCreateFontA(height, width, escapement, orientation,
                                     weight, italic, underline, strikeOut,
                                     charset, outPrecision, clipPrecision,
                                     quality, pitchAndFamily, faceName);
        }

        return g_origCreateFontA(
            newHeight, newWidth, escapement, orientation, newWeight, italic,
            underline, strikeOut, charset, outPrecision, clipPrecision, quality,
            pitchAndFamily, newFace.empty() ? faceName : ansiFace);
    } catch (...) {
        return g_origCreateFontA(height, width, escapement, orientation, weight,
                                 italic, underline, strikeOut, charset,
                                 outPrecision, clipPrecision, quality,
                                 pitchAndFamily, faceName);
    }
}

// ---------------------------------------------------------------------------
// DirectWrite hooks
// ---------------------------------------------------------------------------

using CreateTextFormat_t = HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory*,
                                                       const WCHAR*,
                                                       IDWriteFontCollection*,
                                                       DWRITE_FONT_WEIGHT,
                                                       DWRITE_FONT_STYLE,
                                                       DWRITE_FONT_STRETCH,
                                                       FLOAT,
                                                       const WCHAR*,
                                                       IDWriteTextFormat**);

using CreateTextFormat6_t =
    HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory6*,
                                const WCHAR*,
                                IDWriteFontCollection*,
                                const DWRITE_FONT_AXIS_VALUE*,
                                UINT32,
                                FLOAT,
                                const WCHAR*,
                                IDWriteTextFormat3**);

using MapCharacters_t = HRESULT(STDMETHODCALLTYPE*)(
    IDWriteFontFallback*, IDWriteTextAnalysisSource*, UINT32, UINT32,
    IDWriteFontCollection*, const WCHAR*, DWRITE_FONT_WEIGHT,
    DWRITE_FONT_STYLE, DWRITE_FONT_STRETCH, UINT32*, IDWriteFont**, FLOAT*);

using MapCharacters1_t = HRESULT(STDMETHODCALLTYPE*)(
    IDWriteFontFallback1*, IDWriteTextAnalysisSource*, UINT32, UINT32,
    IDWriteFontCollection*, const WCHAR*, const DWRITE_FONT_AXIS_VALUE*,
    UINT32, UINT32*, FLOAT*, IDWriteFontFace5**);

using SetFontFamilyName_t = HRESULT(STDMETHODCALLTYPE*)(
    IDWriteTextLayout*, const WCHAR*, DWRITE_TEXT_RANGE);

CreateTextFormat_t g_origCreateTextFormat = nullptr;
CreateTextFormat6_t g_origCreateTextFormat6 = nullptr;
MapCharacters_t g_origMapCharacters = nullptr;
MapCharacters1_t g_origMapCharacters1 = nullptr;
SetFontFamilyName_t g_origSetFontFamilyName = nullptr;

struct DWriteReplacement {
    const ReplacementFont* font = nullptr;
    int namedWeight = 0;
    // Size factor for text switching from another family. A request that
    // already names the replacement keeps its size, so derived formats and
    // fallback for replaced formats aren't scaled twice.
    float scale = 1.0f;
};

DWriteReplacement SelectDWriteReplacement(std::wstring_view family,
                                           const Runtime& rt,
                                           bool latePass = false) {
    std::wstring lower;
    if (family.find_first_of(L",;\r\n") == std::wstring_view::npos) {
        // Most requests name one family. Skip the list split on this hot path.
        lower = ToLower(Trim(std::wstring(family)));
    } else {
        auto segments = SplitList(family);
        if (segments.empty()) {
            return {};
        }
        // Keep the whole fallback list when a later entry is protected or kept.
        for (size_t i = 1; i < segments.size(); i++) {
            const auto segment = ToLower(segments[i]);
            if (IsSymbolName(segment) || IsProtectedScriptName(segment) ||
                IsExcludedFamily(segment, rt)) {
                return {};
            }
        }
        lower = ToLower(std::move(segments.front()));
    }
    if (lower.empty()) {
        return {};
    }
    const auto* font = SelectReplacement(lower, rt, latePass);
    if (!font || font->dwFamily.empty() ||
        IsProtectedFamily(lower, DEFAULT_CHARSET, false, rt,
                          font != &rt.defaultFont)) {
        return {};
    }
    float scale = rt.settings.fontScale != 100 && !IsTargetFamily(lower, *font)
                      ? rt.settings.fontScale / 100.0f
                      : 1.0f;
    return {font, NamedFontWeight(lower), scale};
}

std::shared_ptr<const Runtime> GetDirectWriteRuntime(PCWSTR family) {
    if (t_internal || !family || !*family) {
        return nullptr;
    }
    auto rt = GetRuntimeSnapshot();
    if (!rt || rt->settings.disableMod || rt->settings.disableDirectWrite ||
        !rt->dwValid) {
        return nullptr;
    }
    return rt;
}

std::atomic<bool> g_loggedDwSuccess{false};
std::atomic<bool> g_loggedDwMapping{false};
std::atomic<bool> g_loggedDwLayout{false};

std::vector<DWRITE_FONT_AXIS_VALUE> ChooseDWriteAxes(
    const DWRITE_FONT_AXIS_VALUE* axisValues, UINT32 axisCount,
    int namedWeight, const Runtime& rt) {
    std::vector<DWRITE_FONT_AXIS_VALUE> axes;
    if (axisCount) {
        axes.assign(axisValues, axisValues + axisCount);
    }
    if (rt.settings.fontWeight == 0 && !namedWeight) {
        return axes;
    }
    auto weightAxis = std::find_if(axes.begin(), axes.end(), [](const auto& axis) {
        return axis.axisTag == DWRITE_FONT_AXIS_TAG_WEIGHT;
    });
    if (weightAxis == axes.end()) {
        axes.push_back({DWRITE_FONT_AXIS_TAG_WEIGHT, static_cast<float>(
                            ChooseGdiWeight(SourceWeight(namedWeight, FW_NORMAL), rt))});
    } else {
        if (namedWeight && (weightAxis->value == 0.0f || weightAxis->value == 400.0f)) {
            weightAxis->value = static_cast<float>(namedWeight);
        }
        if (rt.settings.fontWeight &&
            (rt.settings.forceBaseWeight || weightAxis->value < 600.0f)) {
            weightAxis->value = static_cast<float>(rt.settings.fontWeight);
        }
    }
    return axes;
}

IDWriteFontCollection* SelectDWriteCollection(IDWriteFontCollection* collection,
                                             const wchar_t* family) {
    if (collection) {
        UINT32 index = 0;
        BOOL exists = FALSE;
        if (SUCCEEDED(collection->FindFamilyName(family, &index, &exists)) &&
            exists) {
            return collection;
        }
    }
    // DirectWrite accepts a name even when the supplied collection cannot
    // resolve it. Let the factory use its system collection in that case.
    return nullptr;
}

HRESULT STDMETHODCALLTYPE
CreateTextFormat_Hook(IDWriteFactory* self,
                      const WCHAR* familyName,
                      IDWriteFontCollection* collection,
                      DWRITE_FONT_WEIGHT weight,
                      DWRITE_FONT_STYLE style,
                      DWRITE_FONT_STRETCH stretch,
                      FLOAT size,
                      const WCHAR* locale,
                      IDWriteTextFormat** textFormat) {
    if (t_internal || !familyName) {
        return g_origCreateTextFormat(self, familyName, collection, weight,
                                      style, stretch, size, locale, textFormat);
    }
    try {
        auto rt = GetDirectWriteRuntime(familyName);
        const auto [font, namedWeight, scale] =
            rt ? SelectDWriteReplacement(familyName, *rt) : DWriteReplacement{};
        if (!font) {
            return g_origCreateTextFormat(self, familyName, collection, weight,
                                          style, stretch, size, locale,
                                          textFormat);
        }

        InternalScope scope;
        DWRITE_FONT_WEIGHT newWeight = ChooseDWriteWeight(weight, namedWeight, *rt);
        auto* targetCollection =
            SelectDWriteCollection(collection, font->dwFamily.c_str());
        HRESULT hr = g_origCreateTextFormat(self, font->dwFamily.c_str(),
                                            targetCollection, newWeight, style,
                                            stretch, size * scale, locale, textFormat);
        if (SUCCEEDED(hr)) {
            if (!g_loggedDwSuccess) {
                g_loggedDwSuccess = true;
                Wh_Log(L"DirectWrite created a format for '%s' as '%s' (weight %d -> %d)",
                       familyName, font->dwFamily.c_str(),
                       static_cast<int>(weight), static_cast<int>(newWeight));
            }
            return hr;
        }

        // Keep the caller's original format if creating the substitute fails.
        HRESULT retryHr =
            g_origCreateTextFormat(self, familyName, collection, weight, style,
                                   stretch, size, locale, textFormat);
        if (SUCCEEDED(retryHr)) {
            Wh_Log(L"DirectWrite fallback to original family '%s' (hr=0x%08X)",
                   familyName, static_cast<unsigned>(hr));
            return retryHr;
        }
        return hr;
    } catch (...) {
        return g_origCreateTextFormat(self, familyName, collection, weight,
                                      style, stretch, size, locale, textFormat);
    }
}

HRESULT STDMETHODCALLTYPE
CreateTextFormat6_Hook(IDWriteFactory6* self,
                       const WCHAR* familyName,
                       IDWriteFontCollection* collection,
                       const DWRITE_FONT_AXIS_VALUE* axisValues,
                       UINT32 axisCount,
                       FLOAT size,
                       const WCHAR* locale,
                       IDWriteTextFormat3** textFormat) {
    if (t_internal || !familyName || (axisCount && !axisValues)) {
        return g_origCreateTextFormat6(self, familyName, collection, axisValues,
                                       axisCount, size, locale, textFormat);
    }
    try {
        auto rt = GetDirectWriteRuntime(familyName);
        const auto [font, namedWeight, scale] =
            rt ? SelectDWriteReplacement(familyName, *rt) : DWriteReplacement{};
        if (!font) {
            return g_origCreateTextFormat6(self, familyName, collection,
                                           axisValues, axisCount, size, locale,
                                           textFormat);
        }

        InternalScope scope;
        auto axes = ChooseDWriteAxes(axisValues, axisCount, namedWeight, *rt);

        auto* targetCollection =
            SelectDWriteCollection(collection, font->dwFamily.c_str());
        HRESULT hr = g_origCreateTextFormat6(
            self, font->dwFamily.c_str(), targetCollection, axes.data(),
            static_cast<UINT32>(axes.size()), size * scale, locale, textFormat);
        if (SUCCEEDED(hr)) {
            return hr;
        }

        HRESULT retryHr =
            g_origCreateTextFormat6(self, familyName, collection, axisValues,
                                    axisCount, size, locale, textFormat);
        if (SUCCEEDED(retryHr)) {
            Wh_Log(L"DirectWrite6 fallback to original family '%s'",
                   familyName);
            return retryHr;
        }
        return hr;
    } catch (...) {
        return g_origCreateTextFormat6(self, familyName, collection, axisValues,
                                       axisCount, size, locale, textFormat);
    }
}

// XAML can create a default text format, then select the face for each
// actual text run through font fallback without using the format's family.
IDWriteFontCollection* GetMappingCollection(IDWriteFontCollection* collection,
                                            const ReplacementFont& font,
                                            const Runtime& rt) {
    if (auto* result = SelectDWriteCollection(collection, font.dwFamily.c_str())) {
        return result;
    }
    return rt.dwCollection.Get();
}

void LogMappedFamily(PCWSTR family, const std::wstring& mappedFamily) {
    if (!g_loggedDwMapping.exchange(true, std::memory_order_relaxed)) {
        Wh_Log(L"DirectWrite selected '%s' to render text requested in '%s'",
               mappedFamily.c_str(), family);
    }
}

HRESULT STDMETHODCALLTYPE MapCharacters_Hook(
    IDWriteFontFallback* self, IDWriteTextAnalysisSource* source,
    UINT32 position, UINT32 length, IDWriteFontCollection* collection,
    const WCHAR* family, DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
    DWRITE_FONT_STRETCH stretch, UINT32* mappedLength, IDWriteFont** mappedFont,
    FLOAT* scale) {
    try {
        auto rt = GetDirectWriteRuntime(family);
        const auto [font, namedWeight, sizeScale] =
            rt ? SelectDWriteReplacement(family, *rt, true) : DWriteReplacement{};
        if (font && length && mappedLength && mappedFont && scale) {
            InternalScope scope;
            auto* target = GetMappingCollection(collection, *font, *rt);
            ComPtr<IDWriteFont> candidate;
            UINT32 candidateLength = 0;
            FLOAT candidateScale = 1.0f;
            if (target && SUCCEEDED(g_origMapCharacters(
                              self, source, position, length, target,
                              font->dwFamily.c_str(),
                              ChooseDWriteWeight(weight, namedWeight, *rt),
                              style, stretch, &candidateLength,
                              candidate.GetAddressOf(), &candidateScale)) &&
                candidate && candidateLength) {
                ComPtr<IDWriteFontFamily> actual;
                if (SUCCEEDED(candidate->GetFontFamily(actual.GetAddressOf()))) {
                    auto name = GetFamilyName(actual.Get());
                    if (IsTargetFamily(name, *font)) {
                        LogMappedFamily(family, name);
                        *mappedLength = candidateLength;
                        // DirectWrite applies this factor to the run's size,
                        // which also covers XAML text that only uses fallback.
                        *scale = candidateScale * sizeScale;
                        *mappedFont = candidate.Detach();
                        return S_OK;
                    }
                }
            }
        }
    } catch (...) {
        // Preserve the original mapping if the substitute is unavailable.
    }
    return g_origMapCharacters(self, source, position, length, collection,
                                family, weight, style, stretch, mappedLength,
                                mappedFont, scale);
}

HRESULT STDMETHODCALLTYPE MapCharacters1_Hook(
    IDWriteFontFallback1* self, IDWriteTextAnalysisSource* source,
    UINT32 position, UINT32 length, IDWriteFontCollection* collection,
    const WCHAR* family, const DWRITE_FONT_AXIS_VALUE* axisValues,
    UINT32 axisCount, UINT32* mappedLength, FLOAT* scale,
    IDWriteFontFace5** mappedFace) {
    try {
        auto rt = GetDirectWriteRuntime(family);
        const auto [font, namedWeight, sizeScale] =
            rt ? SelectDWriteReplacement(family, *rt, true) : DWriteReplacement{};
        if (font && length && (!axisCount || axisValues) && mappedLength &&
            mappedFace && scale) {
            InternalScope scope;
            auto* target = GetMappingCollection(collection, *font, *rt);
            auto axes = ChooseDWriteAxes(axisValues, axisCount, namedWeight, *rt);
            ComPtr<IDWriteFontFace5> candidate;
            UINT32 candidateLength = 0;
            FLOAT candidateScale = 1.0f;
            if (target && SUCCEEDED(g_origMapCharacters1(
                              self, source, position, length, target,
                              font->dwFamily.c_str(), axes.data(),
                              static_cast<UINT32>(axes.size()), &candidateLength,
                              &candidateScale, candidate.GetAddressOf())) &&
                candidate && candidateLength) {
                ComPtr<IDWriteLocalizedStrings> names;
                if (SUCCEEDED(candidate->GetFamilyNames(names.GetAddressOf()))) {
                    auto name = GetLocalizedFamilyName(names.Get());
                    if (IsTargetFamily(name, *font)) {
                        LogMappedFamily(family, name);
                        *mappedLength = candidateLength;
                        // DirectWrite applies this factor to the run's size,
                        // which also covers XAML text that only uses fallback.
                        *scale = candidateScale * sizeScale;
                        *mappedFace = candidate.Detach();
                        return S_OK;
                    }
                }
            }
        }
    } catch (...) {
        // Preserve the original mapping if the substitute is unavailable.
    }
    return g_origMapCharacters1(self, source, position, length, collection,
                                 family, axisValues, axisCount, mappedLength,
                                 scale, mappedFace);
}

// Applies the implied weight of a named source and the configured weight to
// each weight run in the range, using the same rules as text formats.
void ApplyLayoutWeight(IDWriteTextLayout* layout, DWRITE_TEXT_RANGE range,
                       int namedWeight, const Runtime& rt) {
    if (!rt.settings.fontWeight && (!namedWeight || namedWeight == FW_NORMAL)) {
        return;
    }
    const UINT64 end = static_cast<UINT64>(range.startPosition) + range.length;
    for (UINT64 position = range.startPosition; position < end;) {
        DWRITE_FONT_WEIGHT current{};
        DWRITE_TEXT_RANGE run{};
        const auto start = static_cast<UINT32>(position);
        if (FAILED(layout->GetFontWeight(start, &current, &run))) {
            return;
        }
        UINT64 next = std::min(end, static_cast<UINT64>(run.startPosition) + run.length);
        if (next <= position) {
            return;
        }
        const auto weight = ChooseDWriteWeight(current, namedWeight, rt);
        if (weight != current &&
            FAILED(layout->SetFontWeight(
                weight, {start, static_cast<UINT32>(next - position)}))) {
            return;
        }
        position = next;
    }
}

struct LayoutSizeRun {
    DWRITE_TEXT_RANGE range;
    FLOAT size;
};

// Returns the scaled size of each run in the range whose family isn't
// already a replacement. Read before the family changes.
std::vector<LayoutSizeRun> CollectLayoutSizes(IDWriteTextLayout* layout,
                                              DWRITE_TEXT_RANGE range,
                                              const ReplacementFont& font,
                                              float scale) {
    std::vector<LayoutSizeRun> runs;
    if (scale == 1.0f) {
        return runs;
    }
    const UINT64 end = static_cast<UINT64>(range.startPosition) + range.length;
    std::wstring name;
    for (UINT64 position = range.startPosition; position < end;) {
        const auto start = static_cast<UINT32>(position);
        FLOAT size = 0.0f;
        UINT32 nameLength = 0;
        DWRITE_TEXT_RANGE sizeRun{};
        DWRITE_TEXT_RANGE familyRun{};
        if (FAILED(layout->GetFontSize(start, &size, &sizeRun)) ||
            FAILED(layout->GetFontFamilyNameLength(start, &nameLength, &familyRun))) {
            return {};
        }
        name.assign(nameLength + 1, L'\0');
        if (FAILED(layout->GetFontFamilyName(start, name.data(), nameLength + 1))) {
            return {};
        }
        name.resize(nameLength);
        UINT64 next = std::min({end,
                                static_cast<UINT64>(sizeRun.startPosition) + sizeRun.length,
                                static_cast<UINT64>(familyRun.startPosition) + familyRun.length});
        if (next <= position) {
            return {};
        }
        if (!IsTargetFamily(name, font)) {
            runs.push_back({{start, static_cast<UINT32>(next - position)}, size * scale});
        }
        position = next;
    }
    return runs;
}

HRESULT STDMETHODCALLTYPE SetFontFamilyName_Hook(
    IDWriteTextLayout* self, const WCHAR* family, DWRITE_TEXT_RANGE range) {
    try {
        auto rt = GetDirectWriteRuntime(family);
        const auto [font, namedWeight, scale] =
            rt ? SelectDWriteReplacement(family, *rt) : DWriteReplacement{};
        if (font && range.length) {
            // Check every collection used by the affected text range before
            // replacing a family name, since a custom collection may lack it.
            UINT64 end = static_cast<UINT64>(range.startPosition) + range.length;
            UINT64 position = range.startPosition;
            while (position < end && position < UINT32_MAX) {
                ComPtr<IDWriteFontCollection> collection;
                DWRITE_TEXT_RANGE collectionRange{};
                if (FAILED(self->GetFontCollection(
                        static_cast<UINT32>(position), collection.GetAddressOf(),
                        &collectionRange)) ||
                    !SelectDWriteCollection(collection.Get(), font->dwFamily.c_str())) {
                    break;
                }
                UINT64 next = static_cast<UINT64>(collectionRange.startPosition) +
                              collectionRange.length;
                if (next <= position) {
                    break;
                }
                position = next;
            }
            if (position >= end) {
                InternalScope scope;
                auto sizes = CollectLayoutSizes(self, range, *font, scale);
                HRESULT hr = g_origSetFontFamilyName(self, font->dwFamily.c_str(), range);
                if (SUCCEEDED(hr)) {
                    for (const auto& run : sizes) {
                        self->SetFontSize(run.size, run.range);
                    }
                    ApplyLayoutWeight(self, range, namedWeight, *rt);
                    if (!g_loggedDwLayout.exchange(true, std::memory_order_relaxed)) {
                        Wh_Log(L"DirectWrite set a layout range from '%s' to '%s'",
                               family, font->dwFamily.c_str());
                    }
                    return hr;
                }
            }
        }
    } catch (...) {
        // Fall back to the family's original value.
    }
    return g_origSetFontFamilyName(self, family, range);
}

// ---------------------------------------------------------------------------
// Hook installation
// ---------------------------------------------------------------------------

template <typename T>
bool InstallFunctionHook(HMODULE module,
                         const char* name,
                         T hook,
                         T* original) {
    if (!module || !name || !hook || !original) {
        return false;
    }
    auto target = reinterpret_cast<T>(GetProcAddress(module, name));
    if (!target) {
        Wh_Log(L"GetProcAddress failed for %S", name);
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(target, hook, original)) {
        Wh_Log(L"SetFunctionHook failed for %S", name);
        return false;
    }
    return true;
}

template <typename T>
bool InstallVtableHook(void** vtable, size_t index, T hook, T* original) {
    if (!vtable || !hook || !original) {
        return false;
    }
    auto target = reinterpret_cast<T>(vtable[index]);
    if (!target) {
        Wh_Log(L"Vtable entry %zu is null", index);
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(target, hook, original)) {
        Wh_Log(L"SetFunctionHook failed for vtable entry %zu", index);
        return false;
    }
    return true;
}

void InstallGdiHooks(const Runtime& rt) {
    if (rt.settings.disableGdi || g_gdiHooksInstalled) {
        return;
    }
    if (!rt.gdiValid) {
        Wh_Log(L"GDI replacement disabled: no verified GDI face");
        return;
    }

    HMODULE gdi32 = GetModuleHandleW(L"gdi32.dll");
    // Windhawk can load the mod before an app loads
    // user32.dll. Load it so the drawing hooks have a target. The reference
    // is kept for the life of the process, since user32 doesn't support
    // being unloaded.
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        user32 = LoadLibraryExW(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }

    SetUser32Range(user32);
    InstallFunctionHook(gdi32, "GetTextFaceAliasW", GetTextFaceAliasW_Hook,
                        &g_origGetTextFaceAliasW);
    InstallFunctionHook(gdi32, "CreateFontIndirectW", CreateFontIndirectW_Hook,
                        &g_origCreateFontIndirectW);
    InstallFunctionHook(gdi32, "CreateFontIndirectA", CreateFontIndirectA_Hook,
                        &g_origCreateFontIndirectA);
    InstallFunctionHook(gdi32, "CreateFontIndirectExW",
                        CreateFontIndirectExW_Hook,
                        &g_origCreateFontIndirectExW);
    InstallFunctionHook(gdi32, "CreateFontIndirectExA",
                        CreateFontIndirectExA_Hook,
                        &g_origCreateFontIndirectExA);
    InstallFunctionHook(gdi32, "CreateFontW", CreateFontW_Hook,
                        &g_origCreateFontW);
    InstallFunctionHook(gdi32, "CreateFontA", CreateFontA_Hook,
                        &g_origCreateFontA);
    InstallFunctionHook(user32, "DrawTextW", DrawTextW_Hook, &g_origDrawTextW);
    InstallFunctionHook(user32, "DrawTextExW", DrawTextExW_Hook,
                        &g_origDrawTextExW);

    g_gdiHooksInstalled = true;
}

void InstallDirectWriteHooks(const Runtime& rt) {
    if (rt.settings.disableDirectWrite || g_dwHooksInstalled) {
        return;
    }
    if (!rt.dwValid || !g_dwFactory) {
        Wh_Log(L"DirectWrite replacement disabled: no verified family");
        return;
    }

    void** vtable = *reinterpret_cast<void***>(g_dwFactory);
    if (!InstallVtableHook(vtable, 15, CreateTextFormat_Hook,
                           &g_origCreateTextFormat)) {
        Wh_Log(L"Failed to hook IDWriteFactory::CreateTextFormat");
    }

    ComPtr<IDWriteTextFormat> testFormat;
    ComPtr<IDWriteTextLayout> testLayout;
    const auto* testFamily = &rt.defaultFont.dwFamily;
    if (testFamily->empty()) {
        for (const auto& rule : rt.fontRules) {
            if (!rule.replacement.dwFamily.empty()) {
                testFamily = &rule.replacement.dwFamily;
                break;
            }
        }
    }
    if (SUCCEEDED(g_dwFactory->CreateTextFormat(
            testFamily->c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f,
            L"en-us", testFormat.GetAddressOf())) &&
        SUCCEEDED(g_dwFactory->CreateTextLayout(
            L"x", 1, testFormat.Get(), 100.0f, 100.0f, testLayout.GetAddressOf()))) {
        auto** layoutVtable = *reinterpret_cast<void***>(testLayout.Get());
        InstallVtableHook(layoutVtable, 31, SetFontFamilyName_Hook,
                          &g_origSetFontFamilyName);
    } else {
        Wh_Log(L"Could not create a DirectWrite layout to install font hooks");
    }

    IDWriteFactory6* factory6 = nullptr;
    if (SUCCEEDED(g_dwFactory->QueryInterface(
            __uuidof(IDWriteFactory6), reinterpret_cast<void**>(&factory6))) &&
        factory6) {
        void** vtable6 = *reinterpret_cast<void***>(factory6);
        // IDWriteFactory6::CreateTextFormat (variable-axis overload).
        if (!InstallVtableHook(vtable6, 54, CreateTextFormat6_Hook,
                               &g_origCreateTextFormat6)) {
            Wh_Log(L"Failed to hook IDWriteFactory6::CreateTextFormat");
        }
        factory6->Release();
    } else {
        Wh_Log(
            L"IDWriteFactory6 is unavailable; variable-axis formats are not "
            L"hooked");
    }

    ComPtr<IDWriteFactory2> factory2;
    ComPtr<IDWriteFontFallback> fallback;
    if (SUCCEEDED(g_dwFactory->QueryInterface(IID_PPV_ARGS(factory2.GetAddressOf()))) &&
        SUCCEEDED(factory2->GetSystemFontFallback(fallback.GetAddressOf())) &&
        fallback) {
        auto** fallbackVtable = *reinterpret_cast<void***>(fallback.Get());
        InstallVtableHook(fallbackVtable, 3, MapCharacters_Hook,
                          &g_origMapCharacters);
        ComPtr<IDWriteFontFallback1> fallback1;
        if (SUCCEEDED(fallback.As(&fallback1))) {
            auto** fallback1Vtable = *reinterpret_cast<void***>(fallback1.Get());
            InstallVtableHook(fallback1Vtable, 4, MapCharacters1_Hook,
                              &g_origMapCharacters1);
        }
    } else {
        Wh_Log(L"Could not get the DirectWrite system font fallback");
    }

    g_dwHooksInstalled = true;
}

bool CreateDWriteFactory() {
    if (!g_dwModule) {
        g_dwModule =
            LoadLibraryExW(L"dwrite.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!g_dwModule) {
        Wh_Log(L"Failed to load dwrite.dll");
        return false;
    }
    using DWriteCreateFactory_t =
        HRESULT(WINAPI*)(DWRITE_FACTORY_TYPE, REFIID, IUnknown**);
    auto createFactory = reinterpret_cast<DWriteCreateFactory_t>(
        GetProcAddress(g_dwModule, "DWriteCreateFactory"));
    if (!createFactory) {
        Wh_Log(L"DWriteCreateFactory was not found");
        return false;
    }
    HRESULT hr =
        createFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                      reinterpret_cast<IUnknown**>(&g_dwFactory));
    if (FAILED(hr) || !g_dwFactory) {
        if (g_dwFactory) {
            g_dwFactory->Release();
            g_dwFactory = nullptr;
        }
        Wh_Log(L"DWriteCreateFactory failed (hr=0x%08X)",
               static_cast<unsigned>(hr));
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Refreshing open windows
// ---------------------------------------------------------------------------

std::atomic<bool> g_refreshWindows{false};

using GetWindowThreadProcessId_t = decltype(&GetWindowThreadProcessId);

struct WindowCollector {
    DWORD processId;
    GetWindowThreadProcessId_t getWindowProcess;
    std::vector<HWND> windows;
};

BOOL CALLBACK CollectProcessWindow(HWND window, LPARAM param) {
    auto& collector = *reinterpret_cast<WindowCollector*>(param);
    DWORD owner = 0;
    collector.getWindowProcess(window, &owner);
    if (owner == collector.processId) {
        collector.windows.push_back(window);
    }
    return TRUE;
}

// The thread that finishes startup later, and the event that stops it.
HANDLE g_followUpThread = nullptr;
HANDLE g_followUpStop = nullptr;

bool IsFollowUpStopping() {
    return g_followUpStop && WaitForSingleObject(g_followUpStop, 0) == WAIT_OBJECT_0;
}

struct WindowRefresher {
    decltype(&EnumWindows) enumWindows = nullptr;
    GetWindowThreadProcessId_t getWindowProcess = nullptr;
    decltype(&SendMessageTimeoutW) sendTimeout = nullptr;
    decltype(&SendNotifyMessageW) sendNotify = nullptr;

    // user32 functions are looked up here, keeping user32.dll out of processes
    // the mod skips.
    bool Load() {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (!user32) {
            return false;
        }
        enumWindows = reinterpret_cast<decltype(enumWindows)>(
            GetProcAddress(user32, "EnumWindows"));
        getWindowProcess = reinterpret_cast<GetWindowThreadProcessId_t>(
            GetProcAddress(user32, "GetWindowThreadProcessId"));
        sendTimeout = reinterpret_cast<decltype(sendTimeout)>(
            GetProcAddress(user32, "SendMessageTimeoutW"));
        sendNotify = reinterpret_cast<decltype(sendNotify)>(
            GetProcAddress(user32, "SendNotifyMessageW"));
        return enumWindows && getWindowProcess && sendTimeout && sendNotify;
    }

    bool OwnsWindow(HWND window) const {
        DWORD owner = 0;
        getWindowProcess(window, &owner);
        return owner == GetCurrentProcessId();
    }

    // Sends the notifications Windows sends when the user changes text
    // metrics, so the window creates its fonts again through the hooks.
    // Windows drops WM_SETTINGCHANGE unless it is sent synchronously, so it
    // goes out with a short timeout that skips hung windows; WM_FONTCHANGE is
    // sent without waiting. Returns false if the window was too busy.
    bool Refresh(HWND window) const {
        constexpr UINT kSendFlags = SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT;
        constexpr UINT kSendTimeoutMs = 200;
        // SystemParametersInfo names the changed section in lParam, and some
        // apps ignore the message without it. The windows belong to this
        // process, so the pointer stays valid for the synchronous send.
        const auto section = reinterpret_cast<LPARAM>(L"WindowMetrics");
        for (WPARAM change : {SPI_SETNONCLIENTMETRICS, SPI_SETICONTITLELOGFONT}) {
            DWORD_PTR result = 0;
            if (!sendTimeout(window, WM_SETTINGCHANGE, change, section, kSendFlags,
                             kSendTimeoutMs, &result)) {
                return !OwnsWindow(window);
            }
        }
        sendNotify(window, WM_FONTCHANGE, 0, 0);
        return true;
    }
};

// Asks this process's windows to reload their fonts and returns the ones that
// were too busy to answer.
std::vector<HWND> RefreshOpenWindows() {
    std::vector<HWND> busy;
    WindowRefresher refresher;
    if (!refresher.Load()) {
        return busy;
    }
    try {
        WindowCollector collector{GetCurrentProcessId(), refresher.getWindowProcess, {}};
        refresher.enumWindows(CollectProcessWindow, reinterpret_cast<LPARAM>(&collector));
        for (HWND window : collector.windows) {
            if (IsFollowUpStopping()) {
                return {};
            }
            if (!refresher.Refresh(window)) {
                busy.push_back(window);
            }
        }
        if (!collector.windows.empty()) {
            Wh_Log(L"Asked %zu open windows to reload their fonts (%zu busy)",
                   collector.windows.size(), busy.size());
        }
    } catch (...) {
        // A refresh is a convenience. Skip it if memory runs out.
    }
    return busy;
}

// ---------------------------------------------------------------------------
// Finishing startup later
// ---------------------------------------------------------------------------

// Right after sign-in, a font installed for one user may not be available yet,
// and shell windows can be too busy to answer a refresh. A thread finishes both
// jobs. It only runs while there is something left to do.

void ApplyRuntime(std::shared_ptr<const Runtime> runtime,
                  const std::wstring& processName) {
    PublishRuntime(runtime);
    LogInitInfo(*runtime, processName);
    const bool hadGdiHooks = g_gdiHooksInstalled;
    const bool hadDwHooks = g_dwHooksInstalled;
    InstallGdiHooks(*runtime);
    InstallDirectWriteHooks(*runtime);
    if ((g_gdiHooksInstalled != hadGdiHooks || g_dwHooksInstalled != hadDwHooks) &&
        !Wh_ApplyHookOperations()) {
        Wh_Log(L"Failed to apply newly installed font hooks");
    }
}

bool HasMissingFonts(const Runtime& rt) {
    return !rt.missingGdiFamilies.empty() || !rt.missingDwFamilies.empty();
}

// Checks whether a family that was missing can be found now.
bool MissingFontAppeared(const Runtime& rt) {
    InternalScope internalScope;
    if (!rt.missingGdiFamilies.empty()) {
        GdiFontCatalog catalog(true);
        if (catalog.dc) {
            EnumerateGdiFonts(catalog);
            for (const auto& family : rt.missingGdiFamilies) {
                const auto lower = ToLower(family);
                for (const auto& [name, candidate] : catalog.candidates) {
                    if (name == lower || candidate.base == lower) {
                        return true;
                    }
                }
            }
        }
    }
    if (!rt.missingDwFamilies.empty() && (g_dwFactory || CreateDWriteFactory())) {
        ComPtr<IDWriteFontCollection> collection;
        if (SUCCEEDED(g_dwFactory->GetSystemFontCollection(collection.GetAddressOf(),
                                                           TRUE))) {
            std::wstring resolved;
            for (const auto& family : rt.missingDwFamilies) {
                if (FindDWriteFamily(collection.Get(), family, &resolved)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Signals an event when a font is installed. Windows lists installed fonts in
// the registry, per computer and per user. The mod only reads these keys.
class FontListWatcher {
public:
    explicit FontListWatcher(HKEY root) : m_root(root) {}
    FontListWatcher(const FontListWatcher&) = delete;
    FontListWatcher& operator=(const FontListWatcher&) = delete;
    ~FontListWatcher() {
        // Closing the key signals the event, so close the event last.
        CloseKey();
        if (m_event) {
            CloseHandle(m_event);
        }
    }

    // Starts watching for the next change. Returns null when it can't.
    HANDLE Watch() {
        if (!m_event) {
            m_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (!m_event) {
                return nullptr;
            }
        }
        if (!m_isFontsKey) {
            CloseKey();
            m_isFontsKey = Open(L"Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts");
            // Windows creates the user's key with their first font. Until then,
            // watch for new keys next to it.
            if (!m_isFontsKey && !Open(L"Software\\Microsoft\\Windows NT\\CurrentVersion")) {
                return nullptr;
            }
        }
        const DWORD filter =
            REG_NOTIFY_CHANGE_NAME | (m_isFontsKey ? REG_NOTIFY_CHANGE_LAST_SET : 0);
        if (RegNotifyChangeKeyValue(m_key, FALSE, filter, m_event, TRUE) != ERROR_SUCCESS) {
            CloseKey();
            return nullptr;
        }
        // Closing a watched key signals the event too.
        ResetEvent(m_event);
        return m_event;
    }

private:
    bool Open(PCWSTR path) {
        if (RegOpenKeyExW(m_root, path, 0, KEY_NOTIFY, &m_key) != ERROR_SUCCESS) {
            m_key = nullptr;
        }
        return m_key != nullptr;
    }

    void CloseKey() {
        if (m_key) {
            RegCloseKey(m_key);
            m_key = nullptr;
        }
        m_isFontsKey = false;
    }

    HKEY m_root;
    HKEY m_key = nullptr;
    bool m_isFontsKey = false;
    HANDLE m_event = nullptr;
};

DWORD WINAPI FollowUpThread(void* param) {
    std::unique_ptr<std::vector<HWND>> windows(static_cast<std::vector<HWND>*>(param));
    constexpr DWORD kDelaysMs[] = {2000, 3000, 5000, 10000, 20000, 30000, 60000};
    size_t attempt = 0;
    FontListWatcher watchers[] = {FontListWatcher(HKEY_CURRENT_USER),
                                  FontListWatcher(HKEY_LOCAL_MACHINE)};
    HANDLE fontListChanged[std::size(watchers)] = {};
    try {
        while (true) {
            auto rt = GetRuntimeSnapshot();
            const bool fontsMissing = rt && HasMissingFonts(*rt);
            if (!fontsMissing && windows->empty()) {
                break;
            }

            HANDLE handles[1 + std::size(watchers)] = {g_followUpStop};
            DWORD handleCount = 1;
            if (fontsMissing) {
                for (size_t i = 0; i < std::size(watchers); ++i) {
                    if (!fontListChanged[i]) {
                        fontListChanged[i] = watchers[i].Watch();
                    }
                    if (fontListChanged[i]) {
                        handles[handleCount++] = fontListChanged[i];
                    }
                }
            }
            const bool attemptsLeft = attempt < std::size(kDelaysMs);
            // Some installed fonts only ever work in one renderer, such as
            // bitmap fonts in GDI. Don't keep waiting for the other one.
            if (!attemptsLeft && (handleCount == 1 || !rt->awaitingInstall)) {
                break;
            }
            const DWORD wait = WaitForMultipleObjects(
                handleCount, handles, FALSE, attemptsLeft ? kDelaysMs[attempt] : INFINITE);
            if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) {
                break;
            }
            if (wait != WAIT_TIMEOUT) {
                // The font is listed just before it can be used, and several
                // are often installed together, so start the delays again.
                for (auto& changed : fontListChanged) {
                    if (changed == handles[wait - WAIT_OBJECT_0]) {
                        changed = nullptr;
                    }
                }
                attempt = 0;
                continue;
            }
            ++attempt;

            if (fontsMissing && MissingFontAppeared(*rt)) {
                auto processName = GetProcessBaseName();
                Wh_Log(L"A missing font is available now; applying it");
                std::shared_ptr<const Runtime> updated =
                    BuildRuntime(LoadSettings(processName), true);
                ApplyRuntime(updated, processName);
                if (updated->missingGdiFamilies.size() + updated->missingDwFamilies.size() <
                    rt->missingGdiFamilies.size() + rt->missingDwFamilies.size()) {
                    // Keep looking for the rest.
                    attempt = 0;
                }
                if (g_refreshWindows) {
                    *windows = RefreshOpenWindows();
                }
                continue;
            }
            WindowRefresher refresher;
            if (!refresher.Load()) {
                windows->clear();
            }
            std::erase_if(*windows, [&](HWND window) {
                if (IsFollowUpStopping()) {
                    return false;
                }
                if (!refresher.OwnsWindow(window)) {
                    return true;
                }
                if (!refresher.Refresh(window)) {
                    return false;
                }
                Wh_Log(L"A window that was busy has reloaded its fonts");
                return true;
            });
            if (attempt == std::size(kDelaysMs)) {
                windows->clear();
            }
        }
    } catch (...) {
        Wh_Log(L"Stopped waiting for fonts after an exception");
    }
    return 0;
}

// Waits for the thread, so call it before changing or removing anything the
// thread uses.
void StopFollowUp() {
    if (g_followUpThread) {
        SetEvent(g_followUpStop);
        WaitForSingleObject(g_followUpThread, INFINITE);
        CloseHandle(g_followUpThread);
        g_followUpThread = nullptr;
    }
    if (g_followUpStop) {
        CloseHandle(g_followUpStop);
        g_followUpStop = nullptr;
    }
}

void StartFollowUp(std::vector<HWND> busyWindows) {
    auto rt = GetRuntimeSnapshot();
    if (!rt || (busyWindows.empty() && !HasMissingFonts(*rt))) {
        return;
    }
    try {
        auto windows = std::make_unique<std::vector<HWND>>(std::move(busyWindows));
        g_followUpStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_followUpStop) {
            return;
        }
        g_followUpThread = CreateThread(nullptr, 0, FollowUpThread, windows.get(), 0, nullptr);
        if (g_followUpThread) {
            windows.release();
        }
    } catch (...) {
        // Without the thread, changing a setting still tries again.
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk callbacks
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    std::wstring processName;
    try {
        processName = GetProcessBaseName();
        // Windhawk loads the mod again after a settings change, so an app
        // can opt in later without a restart of Windhawk.
        if (!ShouldRunInProcess(processName)) {
            return FALSE;
        }
    } catch (...) {
        return FALSE;
    }

    std::shared_ptr<const Runtime> runtime;
    try {
        auto settings = LoadSettings(processName);
        if (settings.disableMod) {
            Wh_Log(L"Font replacement is off in '%s'", processName.c_str());
            return FALSE;
        }
        g_refreshWindows = settings.refreshWindows;
        if (!settings.disableDirectWrite) {
            CreateDWriteFactory();
        }
        runtime = BuildRuntime(std::move(settings), false);
    } catch (...) {
        Wh_Log(L"Exception while resolving fonts; mod will stay pass-through");
        return TRUE;
    }
    PublishRuntime(runtime);
    LogInitInfo(*runtime, processName);

    if (runtime->gdiValid || runtime->dwValid) {
        InstallGdiHooks(*runtime);
        InstallDirectWriteHooks(*runtime);
    } else if (!runtime->settings.disableGdi || !runtime->settings.disableDirectWrite) {
        // Stay loaded. The follow-up thread applies the font once Windows
        // reports it.
        Wh_Log(
            L"Font family '%s' is unavailable. Check the name and installation. "
            L"The mod applies it once it's available.", runtime->defaultFont.family.c_str());
    }

    Wh_Log(L"Initialization complete (GDI=%d DirectWrite=%d)",
           runtime->gdiValid ? 1 : 0, runtime->dwValid ? 1 : 0);
    return TRUE;
}

// Runs once the hooks are active. A process that was already running when
// the mod was turned on gets its open windows refreshed; a new process has
// none yet.
void Wh_ModAfterInit() {
    if (!GetRuntimeSnapshot()) {
        return;
    }
    StartFollowUp(g_refreshWindows ? RefreshOpenWindows() : std::vector<HWND>());
}

// The follow-up thread can install hooks, which isn't allowed after this.
void Wh_ModBeforeUninit() {
    StopFollowUp();
}

// Returning FALSE unloads the mod from this process until the settings change
// again. Wh_ModUninit then refreshes open windows after the hooks are gone, and
// Wh_ModInit decides afresh on the next change.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = FALSE;
    Wh_Log(L"Settings changed; rebuilding runtime");
    StopFollowUp();
    auto processName = GetProcessBaseName();
    g_refreshWindows = Wh_GetIntSetting(L"Rendering.RefreshWindows") != 0;
    std::shared_ptr<Runtime> runtime;
    try {
        if (!ShouldRunInProcess(processName)) {
            PublishRuntime(nullptr);
            Wh_Log(L"'%s' is outside the mod's apps; unloading",
                   processName.c_str());
            return FALSE;
        }
        auto settings = LoadSettings(processName);
        if (settings.disableMod) {
            PublishRuntime(nullptr);
            Wh_Log(L"Font replacement is off in '%s'; unloading", processName.c_str());
            return FALSE;
        }
        if (!settings.disableDirectWrite && !g_dwFactory) {
            CreateDWriteFactory();
        }
        runtime = BuildRuntime(std::move(settings), true);
    } catch (...) {
        Wh_Log(
            L"Exception while rebuilding settings; keeping the previous "
            L"runtime");
        StartFollowUp({});
        return TRUE;
    }
    ApplyRuntime(runtime, processName);
    std::vector<HWND> busyWindows;
    if (g_refreshWindows) {
        busyWindows = RefreshOpenWindows();
    } else {
        Wh_Log(
            L"Settings applied. Existing text may keep the old font until the "
            L"app creates it again; reopen the app for a full refresh.");
    }
    StartFollowUp(std::move(busyWindows));
    return TRUE;
}

void Wh_ModUninit() {
    StopFollowUp();
    PublishRuntime(nullptr);
    g_gdiHooksInstalled = false;
    g_dwHooksInstalled = false;
    // Windhawk has removed the hooks, so refreshed windows get their
    // original fonts back.
    if (g_refreshWindows) {
        RefreshOpenWindows();
    }
    if (g_dwFactory) {
        g_dwFactory->Release();
        g_dwFactory = nullptr;
    }
    if (g_dwModule) {
        FreeLibrary(g_dwModule);
        g_dwModule = nullptr;
    }
    Wh_Log(L"Uninitialized");
}
