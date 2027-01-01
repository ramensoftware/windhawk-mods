// ==WindhawkMod==
// @id              winv-panel-tweaks
// @name            Win+V Panel Tweaks
// @description     Theme, resize or center the Win+V panel, scale clipboard items, search clipboard history, quick-paste with Alt+1-9, label pinned previews, show pinned items, keep it open after pasting, and optionally include browser copies excluded from local history
// @version         1.8.0
// @author          jayll1303
// @github          https://github.com/jayll1303
// @license         MIT
// @include         TextInputHost.exe
// @include         windhawk.exe
// @include         chrome.exe
// @include         msedge.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lshell32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Win+V Panel Tweaks

The Win+V clipboard panel and the Win+. emoji panel are the same panel, with
tabs for Most recently used, Emoji, GIF, Kaomoji, Symbols and Clipboard. This
mod makes the panel bigger or smaller, can center it, hides the tabs you turn
off, scales clipboard items, labels pinned previews, offers six themes
(Command, Compact, Terminal, OLED, Paper and Neo Brutalism), and adds
keyboard-first clipboard filtering, Alt+1-9 quick-paste, and a pinned-only
view.

![The Win+V clipboard panel with only the Clipboard tab left](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-panel-tweaks-taller-clipboard-only.png)

## Clipboard themes

Choose **Clipboard theme** in Windhawk settings. **Windows default**, the
default, leaves the panel exactly as Windows draws it. **Command** restyles
the Clipboard view as a keyboard-first list: a search bar with a "..." menu
button, **All** and **Pinned** tabs, one line per clip with an icon for its
type (image, link, labeled pin, command, color, email or text), and key hints
at the bottom. Hex colors such as `#E97752` show a swatch, and a pinned clip
shows a pin after its name. Pin and the "..." menu appear on hover or keyboard
focus.

**Compact** fits more clips: rows about half as high as Command's, small
colored type icons and plain "Alt 1" labels, without key hints. It is always
light, also when Windows is in dark mode; Emoji, GIF and the other tabs turn
light with it. A color clip shows an eyedropper in its color, darkened where it
would not show, and an image shows a picture icon beside its file name, or a small
thumbnail when Windows knows no name. When the label editor needs more height
than a panel fitted to a few items has, the panel grows while it is open.

**Terminal** draws the same list as an old green-on-black screen: a monospace
font, one double frame around the whole panel, a three-letter code for each
clip's type (IMG, URL, PIN, CMD, HEX, FIL or TXT), a fully inverted selected
row and "Enter Paste" and "Esc Close" at the bottom. It stays green on black
when Windows is in light mode.

**OLED** is white on true black: large text, white outline icons, a gray
thumbnail for images and no lines between the clips. The selected clip is a
solid white block with round corners.

**Paper** shows the clips as cards in two columns on warm paper: an image fills
its card, a link has its icon above it, a command is a dark line of code, a color
fills its card, and a short text is written on ruled lines.

**Neo Brutalism** uses the same two columns with flat colors, one for each type
of clip, thick black borders and hard shadows. The selected card has a yellow
frame.

In both, the arrow keys move between the cards in every direction. A narrow
panel shows one column. Paper and Neo Brutalism are always light, OLED always
black.

A theme changes how the panel looks, not what it can do. Windows' tabs
(Emoji, GIF, Symbols and the rest) stay, in the theme's colors, and the tabs
you hide stay hidden, including the hidden tab row. The "Emoji and more" title
row takes the theme's color and shows its own title with the shortcut:
"Clipboard" and Win+V, or "Emoji and more" and Win+. on the other tabs;
Terminal writes a prompt there. The title row's close button stays.

Every other setting keeps its meaning with a theme: panel width and position,
item limits, text lines, clip size, tabs, pinned labels, the pinned view and its
shortcut, search and quick-paste. "Maximum visible items" counts whole clips,
also in a theme with cards: when it is an odd number, that clip takes the whole
width, so no other clip shows beside it. With automatic
[text lines](#panel-size) a theme shows its own rows: one line, or cards with up
to two lines. Any number you enter counts as it does without a theme, 3
included: a row reserves the minimum and wraps up to the maximum, and so does a
label.

Themes also show what Windows keeps but its rows hide: the name of a copied
file and the file name of an image copied from a browser. These are read
inside the panel and never leave it; protected and labeled clips are never
read.

A text clip gets its icon from what it says. A link starts with `https://`,
`http://` or `www.`, or is an address with a common ending such as `.com`. A
command starts with a prompt such as `$`, or reads like a call of a command line
tool, as `git status` does. Ordinary text and file names stay text, such as "Make
sure to call" or `notes.txt`.

The "..." and Pin buttons never move the text of a clip. On a card they stand in
a strip the text does not reach. In a list, a text too long to fit beside them
ends with an ellipsis before them while the clip is selected or under the pointer.
They can still cover the end of a text in a narrow panel, at a large clip size or
in a right-to-left panel.

A clip's "..." (or a right-click on the clip) opens its menu as a popup
beside the row, without moving the clips, their scroll position or their
shortcut numbers. It holds Windows' own actions plus Pin or Unpin, and for a
pinned text clip Edit label and Show original; the label editor opens in the
same place. Arrow keys move through the menu, and Escape or a click elsewhere
closes it. The menu opens in place with a short movement of its own, or with
none in Terminal, and after a deletion the other clips move straight to their
new places. In Windows default the clip slides aside for its menu, as Windows
does it.

Turn on **Clipboard search box** for the search bar and **Quick-paste with
Alt+1 to Alt+9** for the "Alt 1" shortcut labels. **Clear all** stands at the
end of the row with All and Pinned, or shows as an icon where its text doesn't
fit. It is Windows' own button: it keeps pinned clips and is hidden in the Pinned
view.

When a narrow panel or a large clip size leaves a clip's text too little
room, a theme gives the text space back in steps, only as far as needed: it
shortens the "Alt 1" labels to their number, then tightens the padding
and shrinks the type marks and thumbnails, then hides them. At the default
width and clip size the rows look as described above.

Each theme has one fixed look; only Command follows Windows' light or dark mode.
High contrast uses Windows' own colors, and nothing moves or fades when
animations are turned off in Windows.

These pictures are test renders in EdgeHTML with Windows' clipboard styles and
sample clips, not screenshots of the live panel.

![Command theme, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-170-theme-command.png)

![Compact theme, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-170-theme-compact.png)

![Terminal theme, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-170-theme-terminal.png)

![OLED theme, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-170-theme-oled.png)

![Paper theme, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-170-theme-paper.png)

![Neo Brutalism theme, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-170-theme-neo.png)

## Panel size

Panel width is a percentage of the normal 360 display-scaled pixels.
By default the Clipboard tab keeps the Windows panel height. Set "Maximum
visible items" above 0 to fit the first visible items after search or Pinned
filtering instead, and scroll for more. "Minimum visible items" reserves space
when there are fewer entries; missing items use the minimum text height.
Equal item limits reserve a fixed count, but taller previews still need more
space. The usable screen area limits the panel size, and other tabs retain
their Windows height.

"Minimum text lines" and "Maximum text lines" are 0 by default, which is
automatic: Windows default shows Windows' normal three-line card, and a theme
its own rows. Enter a number to reserve more space (minimum) or to show longer
previews (maximum); every number is used as it is, with a theme too:

- Only a maximum: the minimum is 1.
- Only a minimum: the maximum is 3, or the minimum if that is more.
- A minimum above the maximum: the minimum is used for both.

These limits do not change pasted text or image card size.

In version 1.6 and older both settings started at 3. If you kept that, you now
have automatic; for rows of exactly three lines, enter 3 in both. Other values
you had set stay in use, though the settings show 0, until you enter a number.
To change from those old values to automatic, enter any number, save, then set
both settings back to 0 and save again.

"Scale content with the panel" follows panel width so fitting additional
rows does not enlarge the content. Panel height (%) is no longer used; set
"Maximum visible items" to 0 to keep the Windows height.

## Panel position

"Panel position" set to "Center of the screen" asks Windows to open the panel
in the middle of the screen, like a command palette, instead of next to the
text cursor. Windows places it and keeps it inside the usable screen area. The
default keeps the Windows position. Windows usually offers the panel no size
for the centered position, so the mod gives it the size of the position next to
the text cursor. If that size is missing too, the panel opens at the Windows
position, and the mod log says why.

## Clipboard item size

"Clipboard item size (%)" scales the text, buttons and height of each clipboard
item. The item's width stays fixed. The setting applies only to clipboard
items, including their See more, Paste as Text and Delete actions.

This percentage is relative to the panel's content scale. With "Scale content
with the panel" off, the items keep the size chosen here when the panel is
resized. With it on, panel scaling applies first, then this percentage. At
100%, this setting leaves the panel's content scale unchanged.

![Win+V clipboard items shown at a reduced scale](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/df1dfefe33c1e842d7098e8d8058b8ae5ed7fe1d/images/winv-panel-tweaks-clipboard-item-scaling.png)

## Private browser copies

Chrome Incognito and Edge InPrivate mark copied content to keep it out of local
Windows clipboard history. "Include browser copies excluded from local history"
overrides that marker for Chrome and Edge, so those copies can appear in Win+V.
It is off by default. The mod does not detect private-browsing mode, so this
also applies to any other copy from those browsers that carries the same
marker. It does not override cloud-sync or explicit confidential-content
exclusions. Items already in Win+V history remain there after this setting is
turned off or the mod is disabled; remove them from clipboard history
separately.

This is narrower than the `forceIncludeAll` setting in
[Expanded Clipboard (Win+V)](https://windhawk.net/mods/expanded-clipboard),
which forces the clipboard-history service to include every item it checks.
This setting changes only Chrome/Edge's local-history marker, leaving other
apps' excluded items and the separate cloud-sync and confidential-content
markers alone.

## Tabs

The Clipboard tab is always kept. Hiding a tab only removes its button: a
shortcut that opens a view directly still opens it (e.g. Win+. still opens
Emoji even when the Emoji tab is hidden).

With all five tabs hidden, the tab row is hidden as well while Clipboard is
shown, and the list moves up into its space. Win+. still opens Emoji; the row
then shows the Clipboard tab so you can switch back. Turning a tab back on
restores the row without reopening the panel.

## Pinned items

A "Pinned" button next to "Clear all" shows only your pinned clipboard items,
so they're easy to reach even when they're far down the list. Click it again
to show everything. "Clear all" is hidden while only pinned items are shown,
since it never removes pinned items.

![The Win+V panel with a Pinned button next to Clear all, test render with sample clips](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-pinned-button.png)

Win+Alt+V opens the panel with only the pinned items shown; Win+V still opens
it with everything. The shortcut can be changed or turned off in the settings.
It has to be one that Windows and other programs don't already use (Win+Shift+V
and Win+Ctrl+V are taken, for example). The button can be turned off too; the
shortcut keeps working without it.

To label a pinned text item, open its "..." menu and click the pencil icon next
to the native actions, type the label and press Enter. The same icon edits a
label (typing continues after the current one); Clear in the editor,
or saving an empty field, removes it. Once a row has a label, an eye icon in the
menu shows the original text instead, and clicking it again brings the label
back. Escape, Cancel or a click elsewhere discards the draft. Changing the mod's
settings closes the editor but keeps the draft for that item, until you open its
editor again and save or discard it. While editing, the form
fills the card and the native actions come back when it closes. A labeled row
shows a small tag before the label, and long labels end with an ellipsis. The
label is kept for that specific Windows history item while it remains pinned.
Labels are saved as plain text in Windhawk's mod storage, which is shared by
the whole PC: labels are kept apart per Windows account, but other accounts on
the PC can usually read them. Up to 256 labels of 160 characters each are kept,
and they remain while the mod is disabled. Labels and item fitting work only
on the panel page the mod knows; if Windows changes that page, the other
tweaks keep working.
Unpinning or deleting an item clears its label while the mod runs; if you do
that while it is disabled, stale labels are cleaned up after it is enabled and
loads the complete history again. Save and Clear close the editor only after
the stored change is confirmed; a failed write keeps the editor open to retry.
The label only masks the row's
preview: selecting or pasting the row still uses the original clipboard item
and its full content. Screen readers get the label too, not the original text,
until you show the original. This is masking only, not encryption or protection
from Windows or other applications that can access clipboard history.

## Clipboard search

Search is off by default so Win+V keeps its usual keyboard navigation.
Turn on **Clipboard search box** to start typing as soon as the panel opens.
The box clears and takes focus each time you open the Clipboard view.
Search ignores case and works in the Pinned view.

- Press **Enter** to paste the first matching item.
- Press **Down** from the search box to focus the first visible item.
- Press **Esc** to clear the filter (press **Esc** again when empty to close the panel).
- Press **Ctrl+F** from the list to jump back to search. On US layouts,
  you can also press `/`. The shortcut key varies by keyboard layout.

Search covers the previews Windows has loaded so far. Text beyond a
truncated preview isn't searched. For a labeled item, both the visible
label and the underlying preview can match, even while the label hides
the original.

## Keep the panel open after pasting

Off by default. Turn on **Keep the panel open after pasting** to paste several
clips one after another: place the cursor, press **Win+V** and choose each clip
in turn, by click, Enter or Alt+1 to Alt+9. Windows still does each paste. Close
the panel with **Esc**, its close button, or a click outside it.

Do not turn this option on together with the **Win+V Multi Paste** mod. Both
change how the panel closes, and running them together is untested. Use one of
the two.

**Close on a click outside** closes the panel on a click that neither its page
nor its title row received. It is armed after the first paste, and only on the
panel page the mod knows. Turn it off to leave closing to Windows.

With the clipboard search box on, a paste takes typing away from the search box
and gives it back to the app; click the box to search again.

The mod does not send keys to reopen the panel. If a Windows update stops this
option from working, the panel closes after a paste as it does without it.

This feature is adapted from
[Win+V Multi Paste](https://github.com/ramensoftware/windhawk-mods/pull/9565)
by [MBdr](https://github.com/iiMBdr), MIT License.

## Quick-paste (Alt+1 to Alt+9)

The first nine visible clipboard items show **1–9** badges that update as
you filter or toggle Pinned. Hold **Alt**, press a single number from **1**
to **9** on the top row or numeric keypad, then release **Alt** to paste
the matching item. This keeps Alt out of the Ctrl+V sent to the target app.
Quick-paste is on by default and works with search turned off. Turn it off
in the settings to remove the badges and shortcuts.

## How it works

The panel is drawn by TextInputHost.exe. Its size is computed in
`InputApp.dll`, and capped by a limit that `TextInput.dll` reports (360 x 418
by default), so a bigger panel needs that limit raised too. The mod hooks both
using Microsoft's public symbols, so the first start after installing, and the
first start after a Windows update, may take a moment while Windhawk downloads
them. With "Keep the panel open after pasting" on, it also hooks the clipboard
selection and collapse methods in `SuggestionUIUndocked.dll`.

The tab strip lives in a web page hosted in a WebView inside the panel. The same
hook finds that WebView each time the panel opens and runs a small script in the
page, which marks the chosen tabs as hidden in the page's own view model,
re-applying it whenever the page resets them. The same script adds the Pinned
button, custom preview labels, the clipboard search box, Alt+1-9 quick-paste
badges and the theme's styles. Tweaks therefore show up the next time the panel
opens after the mod is enabled. While a theme is active the panel's native
"Emoji and more" title row keeps its place, height and close button, hides its
other contents and takes the theme's background color, which the page sends. The
mod draws the theme's own title there, and for Terminal the top of the frame.
Windows default and disabling the mod bring back its contents.

The pinned view shortcut is registered as a global hotkey from a small
windhawk.exe process the mod starts for it, because TextInputHost.exe isn't
allowed to register one. When it's pressed, the mod presses Win+V and the
panel that opens switches to the pinned view.

When "Include browser copies excluded from local history" is enabled, the mod
also loads into the main `chrome.exe` and `msedge.exe` processes and hooks
`SetClipboardData` to adjust the local-history marker before the copy is
written. Browser child processes are skipped.

That page ships with Windows but Microsoft can update it separately. If it
changes in a way the mod doesn't recognize, the mod leaves it alone and the
panel keeps working as usual.

Tested on Windows 11 25H2 (build 26200).

Source and research notes: https://github.com/jayll1303/WindowsClipboardMods
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- clipboardTheme: native
  $name: Clipboard theme
  $description: >-
    Choose a look for Win+V. Windows default keeps the native panel. Command
    follows Windows' light or dark mode; Compact, Paper and Neo Brutalism are
    always light, OLED and Terminal always dark. Paper and Neo Brutalism show
    clips as cards in two columns.
  $options:
  - native: Windows default
  - command: Command
  - compact: Compact
  - terminal: Terminal
  - oled: OLED
  - paper: Paper
  - neo: Neo Brutalism
- panelPosition: default
  $name: Panel position
  $description: >-
    Where Win+V and Win+. open. Windows default places the panel near the text
    cursor. Center asks Windows to center it on the screen it opens on.
  $options:
  - default: Windows default
  - center: Center of the screen
- panelWidth: 100
  $name: Panel width (%)
  $description: >-
    Percent of the default width (360). Between 50 and 300.
- minimumVisibleItems: 1
  $name: Minimum visible items
  $description: Reserve space for at least this many clipboard items (1 to 100). Missing items use Minimum text lines. Used when Maximum visible items is above 0.
- maximumVisibleItems: 0
  $name: Maximum visible items
  $description: Fit up to this many items before scrolling (1 to 100), subject to screen space. Values below the minimum use the minimum. 0 keeps the Windows panel height.
- textLinesMinimum: 0
  $name: Minimum text lines
  $description: >-
    Reserve at least this many lines per text preview (1 to 100). 0 is
    automatic: Windows default keeps its three lines and a theme its own rows.
    If only the maximum has a number, automatic reserves one line. Numbers you
    set in version 1.6 or older stay in use until you enter a number here or
    below.
- textLinesMaximum: 0
  $name: Maximum text lines
  $description: >-
    Limit wrapped text to this many lines (1 to 100). Values below the minimum
    use the minimum. 0 is automatic: Windows default keeps its three lines and a
    theme its own rows. If only the minimum has a number, automatic allows three
    lines, or the minimum if that is more.
- scaleContent: false
  $name: Scale content with the panel
  $description: >-
    Off: items keep their normal size.
    On: items grow and shrink with panel width.
- clipboardItemScale: 100
  $name: Clipboard item size (%)
  $description: >-
    Scales the text, buttons and height of each clipboard item without changing
    its width. Between 50 and 200. Applied after "Scale content with the panel";
    100% keeps that content scale unchanged.
- includePrivateBrowserClipboard: false
  $name: Include browser copies excluded from local history
  $description: >-
    Allow Chrome and Edge copies marked to exclude them from local Windows
    clipboard history to appear in Win+V. This also applies outside private
    browsing. Cloud-sync and confidential-content exclusions are unchanged.
- hideRecent: false
  $name: Hide "Most recently used" tab
- hideEmoji: false
  $name: Hide "Emoji" tab
- hideGif: true
  $name: Hide "GIF" tab
- hideKaomoji: true
  $name: Hide "Kaomoji" tab
- hideSymbols: false
  $name: Hide "Symbols" tab
  $description: >-
    When all five tabs are hidden, the tab row is hidden too while the
    Clipboard view is shown.
- pinnedView:
  - button: true
    $name: Pinned button
    $description: >-
      Shows a "Pinned" button next to "Clear all" that switches the clipboard
      list to only the pinned items.
  - hotkey: Win+Alt+V
    $name: Shortcut
    $description: >-
      Opens the Win+V panel showing only pinned clipboard items. Win, Ctrl, Alt
      and Shift joined with + to a letter, a digit or F1 to F24, e.g. Win+Alt+V
      or Ctrl+Alt+V, not already used by Windows or another program. Leave
      empty to turn the shortcut off.
  $name: Pinned items
- clipboardSearch: false
  $name: Clipboard search box
  $description: >-
    Focuses the search box when Win+V opens. Type to filter items, press
    Enter to paste the first match, Down to focus the first result, or
    Esc to clear the filter.
- quickPaste: true
  $name: Quick-paste with Alt+1 to Alt+9
  $description: >-
    Shows 1-9 badges on the first nine visible clipboard items and lets you
    paste the matching item when you release Alt.
- keepOpen:
  - afterPaste: false
    $name: Keep the panel open after pasting
    $description: >-
      Paste several clips one after another. Close the panel with Esc, its
      close button or a click outside it.
  - closeOnOutsideClick: true
    $name: Close on a click outside
    $description: >-
      Applies while the panel is kept open after a paste. Turn off to leave
      closing to Windows.
  $name: Keep open
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <windhawk_utils.h>

#include <shellscalingapi.h>
#include <sddl.h>

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <chrono>
#include <climits>
#include <cmath>
#include <cwctype>
#include <mutex>
#include <optional>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wj = winrt::Windows::Data::Json;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

////////////////////////////////////////////////////////////////////////////////
// Settings and the page script.

// Tab ids as the page names them (the part before any '/').
struct TabSetting {
    PCWSTR settingName;
    PCWSTR tabId;
};

constexpr TabSetting kTabSettings[] = {
    {L"hideRecent", L"recent"},   {L"hideEmoji", L"emoji"},
    {L"hideGif", L"gif"},         {L"hideKaomoji", L"kaomoji"},
    {L"hideSymbols", L"symbol"},
};

// The panel's default size, in DIPs, as set by InputApp.dll: 360 wide, and the
// title row (32) plus 368 for the web content high.
constexpr float kDefaultPanelWidth = 360;
constexpr float kDefaultPanelHeight = 400;
constexpr float kDefaultContentHeight = 368;

constexpr int kMinPanelPercent = 50;
constexpr int kMaxPanelPercent = 300;
constexpr int kMinClipboardItemScalePercent = 50;
constexpr int kMaxClipboardItemScalePercent = 200;

std::atomic<int> g_panelWidthPercent = 100;
std::atomic<bool> g_centerPanel;
std::atomic<bool> g_includePrivateBrowserClipboard;
// Read once when the mod loads, because it decides which functions are hooked;
// changing the setting reloads the mod.
std::atomic<bool> g_keepOpen;
std::atomic<bool> g_closeOnOutsideClick;

// Chromium-based browsers use this registered format to say that clipboard
// data must not be saved to local clipboard history. The setting below only
// changes a zero DWORD in this format; it leaves cloud-sync and confidential
// clipboard formats untouched.
UINT g_canIncludeInClipboardHistoryFormat;

std::mutex g_settingsMutex;
// The page script's configuration, as a JavaScript object literal.
std::wstring g_pageConfig;
std::wstring g_theme;

int GetPanelPercentSetting(PCWSTR name) {
    int value = Wh_GetIntSetting(name);
    if (value <= 0) {
        // Unset or invalid: keep the default size.
        return 100;
    }
    return std::clamp(value, kMinPanelPercent, kMaxPanelPercent);
}

int GetClipboardItemScaleSetting() {
    int value = Wh_GetIntSetting(L"clipboardItemScale");
    if (value <= 0) {
        return 100;
    }
    return std::clamp(value, kMinClipboardItemScalePercent,
                      kMaxClipboardItemScalePercent);
}

// The configuration that undoes everything the script changed.
constexpr wchar_t kRestorePageConfig[] =
    L"{hidden:[],keepScale:false,contentWidth:0,contentHeight:0,itemScale:100,"
    L"pinnedView:false,pinnedButton:false,clipboardSearch:false,"
    L"quickPaste:false}";

// The pinned view shortcut, as MOD_* flags and a virtual-key code. A key of 0
// means the shortcut is off.
std::atomic<UINT> g_hotkeyModifiers;
std::atomic<UINT> g_hotkeyVk;

std::wstring TrimSpaces(std::wstring_view text) {
    size_t begin = text.find_first_not_of(L" \t");
    if (begin == text.npos) {
        return {};
    }
    size_t end = text.find_last_not_of(L" \t");
    return std::wstring(text.substr(begin, end - begin + 1));
}

// Parses e.g. "Win+Alt+V". At least one modifier is required, so that the
// shortcut can't take over plain typing.
bool ParseHotkey(std::wstring_view text, UINT* modifiers, UINT* vk) {
    *modifiers = 0;
    *vk = 0;
    while (!text.empty()) {
        size_t plus = text.find(L'+');
        std::wstring part = TrimSpaces(text.substr(0, plus));
        text = plus == text.npos ? std::wstring_view() : text.substr(plus + 1);
        if (part.empty() || *vk) {
            return false;
        }
        if (_wcsicmp(part.c_str(), L"Win") == 0 ||
            _wcsicmp(part.c_str(), L"Windows") == 0) {
            *modifiers |= MOD_WIN;
        } else if (_wcsicmp(part.c_str(), L"Ctrl") == 0 ||
                   _wcsicmp(part.c_str(), L"Control") == 0) {
            *modifiers |= MOD_CONTROL;
        } else if (_wcsicmp(part.c_str(), L"Alt") == 0) {
            *modifiers |= MOD_ALT;
        } else if (_wcsicmp(part.c_str(), L"Shift") == 0) {
            *modifiers |= MOD_SHIFT;
        } else if (part.size() == 1 && iswalnum(part[0]) && part[0] < 0x80) {
            *vk = towupper(part[0]);
        } else if ((part[0] == L'F' || part[0] == L'f') && part.size() <= 3) {
            int n = _wtoi(part.c_str() + 1);
            if (n < 1 || n > 24 || std::to_wstring(n) != part.substr(1)) {
                return false;
            }
            *vk = VK_F1 + n - 1;
        } else {
            return false;
        }
    }
    return *vk && *modifiers;
}

// Themes this release offers. The page script holds each theme's look; a
// saved value that is not listed here (an older or future preset) keeps the
// native panel.
constexpr std::wstring_view kThemes[] = {L"command", L"compact", L"terminal", L"oled", L"paper", L"neo"};

bool IsTheme(std::wstring_view name) {
    return std::find(std::begin(kThemes), std::end(kThemes), name) != std::end(kThemes);
}

struct TextLines {
    int least, most;
};

// The text line limits; both are 0 for automatic. Versions up to 1.6 had these
// settings under other names with 3 and 3 as defaults, and Windhawk stores
// defaults like any value and keeps the settings a mod no longer declares. So an
// old 3 and 3 says nothing about what the user wants, while any other old pair
// was chosen and holds until a number is entered in the new settings.
TextLines LoadTextLines() {
    constexpr WCHAR kEntered[] = L"TextLinesEntered";
    int least = Wh_GetIntSetting(L"textLinesMinimum");
    int most = Wh_GetIntSetting(L"textLinesMaximum");
    if (least > 0 || most > 0) {
        if (!Wh_GetIntValue(kEntered, 0)) {
            Wh_SetIntValue(kEntered, 1);
        }
    } else if (!Wh_GetIntValue(kEntered, 0)) {
        least = Wh_GetIntSetting(L"minimumTextLines");
        most = Wh_GetIntSetting(L"maximumTextLines");
        if (least <= 0 || most <= 0 || (least == 3 && most == 3)) {
            least = most = 0;
        }
    }
    if (least <= 0 && most <= 0) {
        return {0, 0};
    }
    least = std::clamp(least, 1, 100);
    most = most <= 0 ? std::max(least, 3) : std::clamp(most, least, 100);
    return {least, most};
}

void LoadSettings() {
    auto preset = WindhawkUtils::StringSetting::make(L"clipboardTheme");
    std::wstring theme = IsTheme(preset.get()) ? preset.get() : L"";
    int widthPercent = GetPanelPercentSetting(L"panelWidth");
    int itemScalePercent = GetClipboardItemScaleSetting();
    int minItems = std::clamp(Wh_GetIntSetting(L"minimumVisibleItems"), 1, 100);
    int maxItems = Wh_GetIntSetting(L"maximumVisibleItems");
    maxItems = maxItems <= 0 ? 0 : std::clamp(maxItems, minItems, 100);
    auto [minLines, maxLines] = LoadTextLines();
    bool keepScale = (widthPercent != 100 || maxItems > 0) &&
                     !Wh_GetIntSetting(L"scaleContent");
    g_panelWidthPercent = widthPercent;
    {
        auto position = WindhawkUtils::StringSetting::make(L"panelPosition");
        g_centerPanel = wcscmp(position.get(), L"center") == 0;
    }
    std::wstring hidden;
    // With only Clipboard left, the tab row has nothing to switch to.
    bool onlyClipboard = true;
    for (auto const& tab : kTabSettings) {
        if (!Wh_GetIntSetting(tab.settingName)) {
            onlyClipboard = false;
        } else {
            if (!hidden.empty()) {
                hidden += L",";
            }
            hidden += L"'";
            hidden += tab.tabId;
            hidden += L"'";
        }
    }

    WCHAR sizeConfig[256];
    swprintf_s(sizeConfig, L"keepScale:%s,contentWidth:%g,contentHeight:%g",
               keepScale ? L"true" : L"false", kDefaultPanelWidth,
               kDefaultContentHeight);

    std::wstring config =
        L"{hidden:[" + hidden + L"]," + sizeConfig +
        L",itemScale:" + std::to_wstring(itemScalePercent) +
        L",minItems:" + std::to_wstring(minItems) +
        L",maxItems:" + std::to_wstring(maxItems) +
        L",minLines:" + std::to_wstring(minLines) +
        L",maxLines:" + std::to_wstring(maxLines) +
        L",hideTabRow:" + (onlyClipboard ? L"true" : L"false") +
        (theme.empty() ? L"" : L",theme:'" + theme + L"'") +
        L",pinnedView:true," +
        L"pinnedButton:" +
        (Wh_GetIntSetting(L"pinnedView.button") ? L"true" : L"false") +
        L",clipboardSearch:" +
        (Wh_GetIntSetting(L"clipboardSearch") ? L"true" : L"false") +
        L",quickPaste:" +
        (Wh_GetIntSetting(L"quickPaste") ? L"true" : L"false");
    g_closeOnOutsideClick = Wh_GetIntSetting(L"keepOpen.closeOnOutsideClick");
    if (g_keepOpen) {
        config += L",keepOpen:true";
        if (g_closeOnOutsideClick) {
            config += L",reportPresses:true";
        }
    }
    config += L"}";

    UINT modifiers = 0, vk = 0;
    auto hotkey = WindhawkUtils::StringSetting::make(L"pinnedView.hotkey");
    if (*hotkey.get() && !ParseHotkey(hotkey.get(), &modifiers, &vk)) {
        Wh_Log(L"Invalid pinned view shortcut: %s", hotkey.get());
    }
    Wh_Log(L"Pinned view shortcut: %s (modifiers %X, key %X)", hotkey.get(),
           modifiers, vk);
    g_hotkeyModifiers = modifiers;
    g_hotkeyVk = vk;

    std::lock_guard lock(g_settingsMutex);
    g_pageConfig = config;
    g_theme = theme;
    Wh_Log(L"Panel width %d%%, centered %d, page config: %s", widthPercent,
           g_centerPanel.load(), config.c_str());
}

// Installs the page tweaks, or removes them with kRestorePageConfig.
// Idempotent: state lives in window.__winvPanelTweaks and every run replaces
// the previous configuration. Waits for the page's Knockout bindings if they
// aren't ready yet, and gives up quietly if the page doesn't look as expected.
//
// Tabs: the chosen tabs are marked hidden in the page's view model, and kept
// hidden whenever the page resets them; tabs this script hid but which are no
// longer chosen are shown again.
//
// Content scale: the page scales its content to the size of its area in the
// panel. With keepScale, the page is told the default size of that area when
// it computes the scale, so the content keeps its normal scale and a bigger
// panel shows more of it. The layout itself still uses the real size.
//
// Pinned view (pinnedView): S.pinnedOnly hides the unpinned items, and with
// pinnedButton a "Pinned" button next to "Clear all" in the clipboard list's
// header toggles it (the shortcut sets it too). The items stay in the page's
// view model (the page edits that list by index); their rows are hidden and
// lose their tabindex attributes, which is how the page's keyboard navigation
// finds what it can focus. "Clear all" is hidden while the view is on. A
// MutationObserver keeps this applied as the page re-renders, and a computed
// tracks the items' pinned state.
constexpr wchar_t kScriptTemplate[] = LR"JS((function (config) {
  var S = window.__winvPanelTweaks || (window.__winvPanelTweaks = { subs: [], changed: {} });
  // Applying settings runs this script again, which closes the label editor.
  // What was typed is kept for that clip until its editor opens again.
  S.previewDrafts = S.previewDrafts || Object.create(null);
  if (S.previewEditor) {
    if (S.previewEditor.keepDraft) S.previewEditor.keepDraft();
    S.previewEditor.close();
  }
  S.subs.forEach(function (s) { s.dispose(); });
  S.subs = [];
  if (S.timer) { clearInterval(S.timer); S.timer = 0; }
  S.config = config;
  S.pasteChord = null;
  if (typeof S.query !== 'string') S.query = '';
  var hidden = config.hidden;

  // Keep Windows' panel scale as the baseline, then vary it only for clipboard
  // cards. The cards' inner text, actions and height all use this CSS variable;
  // their width in the floating Win+V list is not tied to it.
  var itemScaleStyle = document.getElementById('winv-panel-tweaks-item-scale-style');
  if (config.itemScale && config.itemScale !== 100) {
    if (!itemScaleStyle) {
      itemScaleStyle = document.createElement('style');
      itemScaleStyle.id = 'winv-panel-tweaks-item-scale-style';
      (document.head || document.documentElement).appendChild(itemScaleStyle);
    }
    itemScaleStyle.textContent = [
      'html{--winv-panel-tweaks-base-scale:var(--expanded-view-scale-ratio,1)}',
      '.clipboard-history-items-list .clipboard-history-items-list-item{' +
        '--expanded-view-scale-ratio:calc(var(--winv-panel-tweaks-base-scale,1) * ' + (config.itemScale / 100) + ')}'
    ].join('\n');
  } else if (itemScaleStyle) {
    itemScaleStyle.parentNode.removeChild(itemScaleStyle);
  }

  function baseId(id) { id = String(id || ''); var i = id.indexOf('/'); return i < 0 ? id : id.substring(0, i); }
  function isTarget(id) { return hidden.indexOf(baseId(id)) >= 0; }

  var style = document.getElementById('winv-panel-tweaks-style');
  if (hidden.length) {
    if (!style) {
      style = document.createElement('style');
      style.id = 'winv-panel-tweaks-style';
      (document.head || document.documentElement).appendChild(style);
    }
    style.textContent = hidden.map(function (h) {
      return '[id^="navigation-menu-item-container-' + h + '"]{display:none!important}';
    }).join('\n') + (config.hideTabRow ? '\n.expanded-view-navigation[data-winv-hidden-row]{display:none!important}' : '');
  } else if (style) {
    style.parentNode.removeChild(style);
  }

  function hookSizeInfo(provider) {
    if (!provider || typeof provider.onContainerViewSizeInfoUpdated !== 'function') return;
    var original = Object.getPrototypeOf(provider).onContainerViewSizeInfoUpdated;
    if (typeof original !== 'function') return;
    if (S.provider && (S.provider !== provider || (!config.keepScale && !config.maxItems))) {
      var previous = S.provider;
      delete previous.onContainerViewSizeInfoUpdated;
      // Give the page Windows' own scale now, not at the next resize.
      if (S.sizeInfo) Object.getPrototypeOf(previous).onContainerViewSizeInfoUpdated.call(previous, S.sizeInfo);
      // Unwrapped, the page gets sizes the mod does not see, so the cached
      // size would go stale. A new wrapper rebuilds it from the provider.
      S.provider = null;
      S.sizeInfo = null;
    }
    if (!config.keepScale && !config.maxItems) return;
    if (S.provider !== provider) {
      // The page may have received its size before this script ran. Rebuild
      // that size from Windows' scale so the first open is already correct.
      S.sizeInfo = nativeSizeInfo(provider);
      provider.onContainerViewSizeInfoUpdated = wrapSizeInfo(original);
      S.provider = provider;
    }
    if (S.sizeInfo) provider.onContainerViewSizeInfoUpdated(S.sizeInfo);
  }

  function nativeSizeInfo(provider) {
    var Provider = Object.getPrototypeOf(provider).constructor;
    var scaling = typeof provider.scalingInfo === 'function' && provider.scalingInfo();
    var reference = typeof provider.referenceDimensions === 'function' && provider.referenceDimensions();
    if (!scaling || !reference || (Provider && scaling === Provider.initialScalingInfo)) return null;
    var collapsed = (reference.collapsedViewHeight || 0) * (scaling.collapsedViewFactor || 1);
    return {
      totalViewWidth: reference.totalViewWidth * scaling.viewWidthFactor,
      collapsedViewHeight: collapsed,
      totalViewHeight: collapsed + reference.expandedViewHeight * scaling.expandedViewFactor
    };
  }

  function wrapSizeInfo(original) {
    return function (info) {
      var s = window.__winvPanelTweaks;
      if (s && info) s.sizeInfo = info;
      var c = s && s.config;
      if (c && (c.keepScale || c.maxItems) && info) {
        info = Object.assign({}, info);
        if (c.keepScale && typeof info.totalViewWidth === 'number') info.totalViewWidth = c.contentWidth;
        if (typeof info.totalViewHeight === 'number') {
          // Height follows the rows, so it cannot also drive their scale.
          var ratio = (info.totalViewWidth || c.contentWidth) / c.contentWidth;
          info.totalViewHeight = (info.collapsedViewHeight || 0) + c.contentHeight * ratio;
        }
      }
      return original.call(this, info);
    };
  }

  function stopSearchDelegation() {
    var dm = S.delegationModel;
    var wasMine = !!(dm && S.delegationTarget && dm.htmlDelegationTarget === S.delegationTarget);
    if (wasMine && typeof dm.stopDelegationAsync === 'function') {
      try {
        var p = dm.stopDelegationAsync(0);
        if (p && typeof p.catch === 'function') p.catch(function () {});
      } catch (err) {}
    }
    if (S.forcedSearchBoxVisible && dm && typeof dm.isSearchBoxVisible === 'function') {
      S.forcedSearchBoxVisible = false;
      if (wasMine) dm.isSearchBoxVisible(false);
    }
    if (S.searchInput && S.searchInput.classList) {
      S.searchInput.classList.remove('winv-search-input-hide-text');
    }
    S.delegationTarget = null;
  }

  function startSearchDelegation(input) {
    if (S.previewEditor) return;
    var dm = S.delegationModel;
    if (!dm || typeof dm.startDelegationAsync !== 'function' || !input) return;
    if (!S.clipboardHeader || !isElementVisible(S.clipboardHeader)) return;
    if (!S.queryObs && typeof ko !== 'undefined' && typeof ko.observable === 'function') {
      S.queryObs = ko.observable(S.query || '');
      S.queryObsSub = S.queryObs.subscribe(function (val) {
        var s = window.__winvPanelTweaks;
        if (!s) return;
        var next = String(val == null ? '' : val);
        if (s.query === next) return;
        s.query = next;
        s.focusSearch = false;
        if (s.searchInput && s.searchInput.value !== next) s.searchInput.value = next;
        if (s.runPassSync) s.runPassSync();
        else if (s.pinnedPass) s.pinnedPass();
      });
    }
    if (!S.queryObs) return;
    if (S.queryObs.peek ? S.queryObs.peek() !== S.query : S.queryObs() !== S.query) {
      S.queryObs(S.query || '');
    }
    if (typeof dm.isSearchBoxVisible === 'function' && !dm.isSearchBoxVisible()) {
      dm.isSearchBoxVisible(true);
      S.forcedSearchBoxVisible = true;
    }
    var alreadyActive = S.delegationTarget &&
      dm.htmlDelegationTarget === S.delegationTarget &&
      S.delegationTarget.htmlTextBox === input &&
      typeof dm.isDelegationStartedExpectedState === 'function' &&
      dm.isDelegationStartedExpectedState();
    if (alreadyActive) return;
    if (input.classList) input.classList.remove('winv-search-input-hide-text');
    S.delegationTarget = { htmlTextBinding: S.queryObs, htmlTextBox: input };
    try {
      var p = dm.startDelegationAsync(S.delegationTarget, 0);
      if (p && typeof p.catch === 'function') p.catch(function () {});
    } catch (err) {}
  }

  function unhookDelegationModel() {
    stopSearchDelegation();
    if (S.hideTextSub) { S.hideTextSub.dispose(); S.hideTextSub = null; }
    if (S.queryObsSub) { S.queryObsSub.dispose(); S.queryObsSub = null; }
    S.queryObs = null;
    if (S.delegationModel) {
      var listeners = S.delegationModel.keyEventNotificationListeners;
      if (S.keyListener && listeners && typeof listeners.remove === 'function') {
        listeners.remove(S.keyListener);
      } else if (S.keyListener && Array.isArray(listeners)) {
        var index = listeners.indexOf(S.keyListener);
        if (index >= 0) listeners.splice(index, 1);
      }
      if (S.wrappedStopRequested) {
        delete S.delegationModel.keyNotificationStopRequested;
        S.wrappedStopRequested = false;
      }
      S.keyListener = null;
      S.delegationModel = null;
      S.skipUnhandledStop = false;
      S.pasteChord = null;
    }
  }

  function clipboardAcceptsShortcuts() {
    var dm = S.delegationModel;
    return !S.previewEditor && isElementVisible(S.clipboardHeader) &&
      (!dm || typeof dm.isViewPresentedToUsers !== 'function' || dm.isViewPresentedToUsers());
  }

  function queueQuickPaste(code, key) {
    var digit = code >= 48 && code <= 57 ? code - 48 :
      code >= 96 && code <= 105 ? code - 96 :
      key && /^[0-9]$/.test(key) ? Number(key) : -1;
    if (digit < 0) return false;
    // Both the host and DOM may report the same press. Another digit
    // during this Alt hold is an Alt code, including a leading zero.
    if (S.pasteChord) {
      if (S.pasteChord.held !== digit) S.pasteChord.row = null;
      return !!S.pasteChord.row;
    }
    if (S.runPassSync) S.runPassSync();
    S.pasteChord = { held: digit, row: digit && S.visibleItems && S.visibleItems[digit - 1] };
    return !!S.pasteChord.row;
  }

  function releaseQuickPaste(code) {
    if (!S.pasteChord) return;
    if (code !== 18 && code !== 164 && code !== 165) {
      S.pasteChord.held = null;
      return;
    }
    var li = S.pasteChord.row;
    S.pasteChord = null;
    if (!li || !S.config.quickPaste || !clipboardAcceptsShortcuts()) return;
    if (S.runPassSync) S.runPassSync();
    if (S.visibleItems.indexOf(li) >= 0 && isElementVisible(li)) triggerPaste(li);
  }

  function hookDelegationModel(dm) {
    if (!dm || !dm.keyEventNotificationListeners || typeof dm.keyEventNotificationListeners.push !== 'function') return;
    if (!config.quickPaste && !config.clipboardSearch) {
      unhookDelegationModel();
      return;
    }
    if (S.delegationModel === dm) return;
    unhookDelegationModel();

    // The host can request an UnhandledKeyboardInput stop synchronously after
    // notifying listeners. A delegated key may produce no stop request at all.
    function handledShortcut() {
      S.skipUnhandledStop = true;
      Promise.resolve().then(function () { S.skipUnhandledStop = false; });
    }

    // Native text delegation reports shortcuts here even when the page
    // doesn't receive a DOM keydown. The page handler covers ordinary focus.
    var listener = {
      onKeyEventNotified: function (t) {
        S.skipUnhandledStop = false;
        var s = window.__winvPanelTweaks;
        var c = s && s.config;
        if (!c || !clipboardAcceptsShortcuts()) {
          S.pasteChord = null;
          return;
        }
        if (!t || typeof t.virtualKey !== 'number') return;
        var vk = t.virtualKey;
        var mods = t.modifierFlags || 0;
        var isAlt = !!(448 & mods) || !!t.isMenuKeyDown;
        var isCtrl = !!(56 & mods);
        var isShift = !!(7 & mods);

        // Defer Alt+1..9 paste until Alt is released so Windows's injected
        // Ctrl+V isn't received as Ctrl+Alt+V by the target application.
        if (!t.isKeyDown) {
          releaseQuickPaste(vk);
          return;
        }

        if (c.quickPaste && isAlt && !isCtrl && !isShift && queueQuickPaste(vk)) {
          handledShortcut();
          return;
        }
        if (s.pasteChord) s.pasteChord.row = null;

        if (c.clipboardSearch && s.searchInput) {
          var isCtrlF = isCtrl && !isAlt && !isShift && vk === 70;
          var isSlash = !isCtrl && !isAlt && !isShift && vk === 191 && !isEditable(document.activeElement);
          if (isCtrlF || isSlash) {
            handledShortcut();
            if (typeof s.searchInput.focus === 'function') s.searchInput.focus();
            if (typeof s.searchInput.select === 'function') s.searchInput.select();
            startSearchDelegation(s.searchInput);
          }
        }
      }
    };

    dm.keyEventNotificationListeners.push(listener);
    S.keyListener = listener;
    S.delegationModel = dm;

    if (typeof dm.shouldHtmlDelegationTargetHideText === 'function' &&
        typeof dm.shouldHtmlDelegationTargetHideText.subscribe === 'function') {
      S.hideTextSub = dm.shouldHtmlDelegationTargetHideText.subscribe(function (hide) {
        var s = window.__winvPanelTweaks;
        if (!s || !s.searchInput || !s.searchInput.classList) return;
        var mine = s.delegationTarget && dm.htmlDelegationTarget === s.delegationTarget;
        if (mine && hide) {
          s.searchInput.classList.add('winv-search-input-hide-text');
          if (typeof s.searchInput.setSelectionRange === 'function') {
            var len = (s.searchInput.value || '').length;
            try { s.searchInput.setSelectionRange(len, len); } catch (err) {}
          }
        } else {
          s.searchInput.classList.remove('winv-search-input-hide-text');
        }
      });
    }

    var origStop = Object.getPrototypeOf(dm).keyNotificationStopRequested;
    if (typeof origStop === 'function') {
      dm.keyNotificationStopRequested = function (reason) {
        var s = window.__winvPanelTweaks;
        if (s && s.skipUnhandledStop && reason === 1 /* UnhandledKeyboardInput */) {
          s.skipUnhandledStop = false;
          return;
        }
        return origStop.call(this, reason);
      };
      S.wrappedStopRequested = true;
    }
  }

  // Every paste the mod starts, or sees start, goes through here.
  function releaseSearchForPaste() {
    S.focusSearch = false;
    stopSearchDelegation();
  }

  var kClipboardHeader = 'clipboard-history-list-header-template';
  var kItemSelector = 'li[ux-test-class="expanded-view-list-item"]';
  var pinnedStyle = document.getElementById('winv-panel-tweaks-pinned-style');
  function each(selector, root, f) { Array.prototype.forEach.call((root || document).querySelectorAll(selector), f); }

  function isElementVisible(el) {
    if (!el) return false;
    if (typeof el.getClientRects === 'function') {
      return el.getClientRects().length > 0;
    }
    var cur = el;
    while (cur && cur.nodeType === 1) {
      if (cur.style && cur.style.display === 'none') return false;
      cur = cur.parentNode;
    }
    return true;
  }

  function isEditable(el) {
    if (!el) return false;
    var tag = el.tagName ? String(el.tagName).toUpperCase() : '';
    return tag === 'INPUT' || tag === 'TEXTAREA' || !!el.isContentEditable;
  }

  function getItemText(li) {
    var preview = li.querySelector('.clipboard-history-items-list-item-text');
    var label = li.querySelector('.winv-preview-label');
    return ((preview ? preview.textContent : '') + ' ' + (label ? label.textContent : '')).replace(/\s+/g, ' ').trim();
  }

  function triggerPaste(li) {
    if (!li) return;
    if (document.body && typeof document.body.contains === 'function' && !document.body.contains(li)) return;
    var s = window.__winvPanelTweaks;
    if (s) s.focusSearch = false;
    if (typeof li.focus === 'function') li.focus();
    if (typeof li.click === 'function') li.click();
  }

  function hideItem(li) {
    if (!li.hasAttribute('data-winv-hidden')) li.setAttribute('data-winv-hidden', '');
    if (li.hasAttribute('data-winv-unpinned')) li.removeAttribute('data-winv-unpinned');
    if (li.hasAttribute('data-winv-index')) li.removeAttribute('data-winv-index');
    [li].concat(Array.prototype.slice.call(li.querySelectorAll('[tabindex]'))).forEach(function (e) {
      if (!e.hasAttribute('tabindex')) return;
      e.setAttribute('data-winv-tabindex', e.getAttribute('tabindex'));
      e.removeAttribute('tabindex');
    });
  }
  function showItem(li) {
    if (li.hasAttribute('data-winv-hidden')) li.removeAttribute('data-winv-hidden');
    if (li.hasAttribute('data-winv-unpinned')) li.removeAttribute('data-winv-unpinned');
    [li].concat(Array.prototype.slice.call(li.querySelectorAll('[data-winv-tabindex]'))).forEach(function (e) {
      if (!e.hasAttribute('data-winv-tabindex')) return;
      if (!e.hasAttribute('tabindex')) e.setAttribute('tabindex', e.getAttribute('data-winv-tabindex'));
      e.removeAttribute('data-winv-tabindex');
    });
  }
  // Windows' own method for a row's name, also while the mod has wrapped it.
  function nameMethod(item) {
    var method = item && item.getAriaLabel;
    return typeof method === 'function' ? method.winvNative || method : null;
  }
  // Gives a row that was masked the name Windows has for it.
  function restoreRowName(li) {
    var kept = li.__winvRowName;
    if (!kept) return;
    delete li.__winvRowName;
    // Any other name is one Windows has set since.
    if (li.getAttribute('aria-label') !== kept.masked) return;
    var name = kept.native;
    try {
      var item = ko.dataFor(li), method = nameMethod(item);
      if (method && name !== null) name = method.call(item);
    } catch (e) {
      // One failing row must not keep the others masked. Without the name the
      // row had before, it gets one that tells nothing about the clip.
      if (name === undefined) name = 'Clipboard item';
    }
    if (typeof name === 'string') li.setAttribute('aria-label', name); else li.removeAttribute('aria-label');
  }
  // Windows' methods stay wrapped while this script runs again, see wrapNameMethod.
  function releaseNameMethods() {
    (S.nameHooks || []).forEach(function (hook) {
      if (hook.owner.getAriaLabel === hook.wrapper) Object.defineProperty(hook.owner, 'getAriaLabel', hook.saved);
    });
    S.nameHooks = null; S.rowName = null;
  }
  function clearPinned() {
    if (S.previewEditor) S.previewEditor.close();
    S.previewDrafts = Object.create(null);
    releaseNameMethods();
    each(kItemSelector, null, restoreRowName);
    each(kItemSelector, null, restorePreviewActionCount);
    each('.winv-pinned-action,.winv-pinned-empty,.winv-search-wrap', null, function (e) {
      if (e.parentNode) e.parentNode.removeChild(e);
    });
    each('.winv-pinned-mode', null, function (e) { e.classList.remove('winv-pinned-mode'); });
    each('[data-winv-labeled]', null, function (e) { e.removeAttribute('data-winv-labeled'); });
    each('.winv-preview-label,.winv-preview-editor,.winv-preview-menu-actions', null,
      function (e) { if (e.parentNode) e.parentNode.removeChild(e); });
    each('.winv-text-card', null, function (e) { e.classList.remove('winv-text-card'); });
    each('.winv-preview-editing', null, function (e) { e.classList.remove('winv-preview-editing'); });
    each('li[data-winv-hidden],li[data-winv-unpinned],li[data-winv-index],li [data-winv-tabindex]', null, function (e) {
      var li = (typeof e.closest === 'function' ? e.closest(kItemSelector) : null) || e;
      showItem(li);
      if (li.hasAttribute('data-winv-index')) li.removeAttribute('data-winv-index');
    });
    if (pinnedStyle && pinnedStyle.parentNode) { pinnedStyle.parentNode.removeChild(pinnedStyle); pinnedStyle = null; }
    unhookDelegationModel();
    S.query = '';
    S.focusSearch = false;
    S.visibleItems = [];
    S.clipboardHeader = null;
    S.searchInput = null;
  }

  // Save the inline value as well as the count: Windows may own it through a
  // binding, or inherit it from elsewhere. Disable must restore that ownership.
  function restorePreviewActionCount(li) {
    li.classList.remove('winv-preview-menu-open');
    li.style.removeProperty('--winv-preview-strip');
    var saved = li.__winvPreviewActionCount;
    if (!saved) return;
    if (saved.value) li.style.setProperty('--secondary-view-item-count', saved.value, saved.priority);
    else li.style.removeProperty('--secondary-view-item-count');
    delete li.__winvPreviewActionCount;
  }

  // Automatic limits are 0: Windows' three lines, or a theme's own rows.
  var minLines = config.minLines || 3, maxLines = config.maxLines || 3;
  var customLines = config.theme ? !!config.minLines : minLines !== 3 || maxLines !== 3;
  function installPinned(expandedView, delegation) {
    if ((config.quickPaste || config.theme) && delegation && ko.isObservable(delegation.isViewPresentedToUsers)) {
      S.subs.push(delegation.isViewPresentedToUsers.subscribe(function (visible) {
        if (!visible) S.pasteChord = null;
      }));
    }
    // A kept-open panel still has the search box's text delegation when a clip
    // is chosen, which would take the paste and the next keys. Give it up as the
    // choice starts: on the press, before the click or Enter that pastes.
    if (config.keepOpen) {
      // A row also holds controls that paste nothing: pin, delete, its menu and
      // the label editor. Of those, only "Paste as Text" (action 6) pastes.
      var kRowControls = 'button,.winv-preview-editor,.clipboard-history-items-list-item-action,' +
        '.clipboard-history-items-list-item-actions-primary-view,.clipboard-history-items-list-item-actions-secondary-view';
      var choosing = function (e) {
        if (e.type === 'keydown' && e.keyCode !== 13 && e.key !== 'Enter') return;
        if (e.button > 0) return;
        var t = e.target;
        if (!t || !t.closest || !t.closest(kItemSelector)) return;
        if (t.closest(kRowControls)) {
          var action = ko.dataFor(t);
          if (!action || action.id !== 6) return;
        }
        releaseSearchForPaste();
      };
      var choiceEvents = ['mousedown', 'click', 'keydown'];
      choiceEvents.forEach(function (n) { document.addEventListener(n, choosing, true); });
      S.subs.push({ dispose: function () {
        choiceEvents.forEach(function (n) { document.removeEventListener(n, choosing, true); });
      } });
    }
    if (!config.clipboardSearch) {
      S.query = '';
      S.focusSearch = false;
      S.searchInput = null;
    }
    if (!pinnedStyle) {
      pinnedStyle = document.createElement('style');
      pinnedStyle.id = 'winv-panel-tweaks-pinned-style';
      (document.head || document.documentElement).appendChild(pinnedStyle);
    }
    var textCard = '.suggestion-ui-floating .clipboard-history-items-list .clipboard-history-items-list-item.winv-text-card';
    function lineHeight(lines) {
      return 'calc(' + (20 * lines) + 'px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor))';
    }
    pinnedStyle.textContent = [
        // Windows sizes the page from the panel height it last reported,
        // which can lag a resize. A fitted panel's page fills the WebView, so
        // a fit never measures that lag.
        config.maxItems ? '.suggestion-ui-floating.content-root{height:100vh!important}' : '',
        customLines ? textCard + ':not(.winv-preview-editing){height:auto}' +
          textCard + ' .clipboard-history-items-list-item-text,' + textCard + ' .winv-preview-label{' +
          'display:-webkit-box;-webkit-box-orient:vertical;-webkit-line-clamp:' + maxLines +
          ';height:auto;min-height:' + lineHeight(minLines) + ';max-height:' + lineHeight(maxLines) +
          ';overflow:hidden;align-self:flex-start}' : '',
        'li[data-winv-hidden],li[data-winv-unpinned]{display:none!important}',
        '.winv-pinned-action{margin-left:auto;margin-right:calc(var(--expanded-view-scale-ratio, 1) * 0.25rem)}',
        'body[dir=rtl] .winv-pinned-action{margin-right:auto;margin-left:calc(var(--expanded-view-scale-ratio, 1) * 0.25rem)}',
        '.category-header .category-header-action-content.winv-pinned-on{background:var(--system-accent-color)!important;color:var(--text-on-accent-color)!important}',
        '@media (-ms-high-contrast:active){.category-header .category-header-action-content.winv-pinned-on{background:highlight!important;color:highlighttext!important}}',
        '.clipboard-history-items-list .clipboard-history-items-list-item[data-winv-labeled] .clipboard-history-items-list-item-text{display:none!important}',
        '.clipboard-history-items-list .clipboard-history-items-list-item .winv-preview-label{flex:1 1 auto;display:-webkit-box;-webkit-box-orient:vertical;-webkit-line-clamp:3;overflow:hidden;word-break:break-word;white-space:pre-wrap;font-size:calc(14 * 1px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));line-height:calc(20 * 1px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor))}',
        // Same box as the native text, so a label sits where the text was.
        '.suggestion-ui-floating .clipboard-history-items-list .clipboard-history-items-list-item .winv-preview-label{height:calc(60 * 1px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));margin:calc(var(--expanded-view-scale-ratio) * calc(9 * (1 / 16) * 1rem)) calc(var(--expanded-view-scale-ratio) * calc(4 * (1 / 16) * 1rem)) calc(var(--expanded-view-scale-ratio) * calc(9 * (1 / 16) * 1rem)) calc(var(--expanded-view-scale-ratio) * calc(9 * (1 / 16) * 1rem))}',
        'body[dir=rtl] .suggestion-ui-floating .clipboard-history-items-list .clipboard-history-items-list-item .winv-preview-label{margin:calc(var(--expanded-view-scale-ratio) * calc(9 * (1 / 16) * 1rem)) calc(var(--expanded-view-scale-ratio) * calc(9 * (1 / 16) * 1rem)) calc(var(--expanded-view-scale-ratio) * calc(9 * (1 / 16) * 1rem)) calc(var(--expanded-view-scale-ratio) * calc(4 * (1 / 16) * 1rem))}',
        // A quiet tag glyph tells a label apart from real clipboard text.
        '.clipboard-history-items-list .winv-preview-label:before{content:"\\E8EC";font-family:"Segoe Fluent Icons","Segoe MDL2 Assets",sans-serif;font-size:calc(12 * 1px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));color:var(--foreground-secondary-rest-color,inherit);margin-right:calc(6px * var(--expanded-view-scale-ratio))}',
        'body[dir=rtl] .clipboard-history-items-list .winv-preview-label:before{margin-right:0;margin-left:calc(6px * var(--expanded-view-scale-ratio))}',
        '.clipboard-history-items-list .winv-preview-icon{font-family:"Segoe Fluent Icons","Segoe MDL2 Assets",sans-serif}',
        // Let an open custom menu grow in height when narrow cells wrap native
        // text labels.
        '.suggestion-ui-floating .clipboard-history-items-list .clipboard-history-items-list-item.winv-preview-menu-open{height:auto;min-height:calc(78 * 1px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor))}',
        // Like Windows, the menu takes 81 scaled pixels per action and pushes the
        // full-width content left. Cap it so the content's strip with the "..."
        // button stays visible to close the menu. Cells share the rest equally
        // and wrap onto another row only when they would be too narrow to hit.
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-menu-open .clipboard-history-items-list-item-actions-secondary-view{flex:0 0 var(--secondary-view-width);min-width:0;max-width:calc(100% - var(--winv-preview-strip,calc(32px * var(--expanded-view-scale-ratio))) - calc(16px * var(--expanded-view-scale-ratio)));box-sizing:border-box;display:grid;grid-template-columns:repeat(auto-fit,minmax(calc(40px * var(--expanded-view-scale-ratio)),1fr));grid-gap:0;align-items:stretch;align-content:stretch}',
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-menu-open .clipboard-history-items-list-item-actions-secondary-view>.clipboard-history-items-list-item-action{min-width:0;box-sizing:border-box;justify-content:center;margin:0;word-break:break-word}',
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-menu-open .clipboard-history-items-list-item-action-icon{flex:0 0 auto}',
        // EdgeHTML ignores word-break:break-word. word-wrap breaks a native text
        // label only when one word cannot fit its narrow cell.
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-menu-open .clipboard-history-items-list-item-action-textlabel{max-width:100%;min-width:0;word-wrap:break-word;overflow-wrap:break-word;text-align:center}',
        // Outrank Windows' secondary-view separator rule, including :not().
        // Otherwise its separators become grid cells and displace real actions.
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-menu-open .clipboard-history-items-list-item-actions-secondary-view>.clipboard-history-items-list-item-action-separator{display:none}',
        // Reuse the clipboard's theme tokens. Keep editor sizes on one scaled
        // four-pixel rhythm and avoid flex gap, which this EdgeHTML host omits.
        '.clipboard-history-items-list .winv-preview-menu-open{--winv-preview-space:calc(4px * var(--expanded-view-scale-ratio));--winv-preview-gap:calc(2 * var(--winv-preview-space));--winv-preview-pad:calc(3 * var(--winv-preview-space));--winv-preview-radius:calc(4px * var(--expanded-view-scale-ratio));--winv-preview-stroke:1px;--winv-preview-focus:2px;--winv-preview-control-height:calc(32px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));--winv-preview-button-width:calc(72px * var(--expanded-view-scale-ratio));--winv-preview-font:calc(14px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));--winv-preview-label-font:calc(12px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));--winv-preview-line:calc(20px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));--winv-preview-label-line:calc(16px * var(--expanded-view-scale-ratio) * var(--debug-text-scale-factor));--winv-preview-motion:120ms;--winv-preview-foreground:var(--foreground-primary-rest-color,inherit);--winv-preview-surface:var(--history-card-item-content-floating-background,transparent);--winv-preview-field:var(--search-box-background,transparent);--winv-preview-border:var(--input-stroke-color-default,currentColor);--winv-preview-accent:var(--system-accent-color,Highlight);--winv-preview-on-accent:var(--text-on-accent-color,HighlightText)}',
        '.clipboard-history-items-list .clipboard-history-items-list-item.winv-preview-editing{position:relative}',
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-editing .clipboard-history-items-list-item-actions-secondary-view{flex:0 0 100%;width:100%;max-width:100%;grid-template-columns:minmax(0,1fr);grid-gap:0;animation:none!important;transform:none!important}',
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-editing .clipboard-history-items-list-item-actions-secondary-view>.clipboard-history-items-list-item-action:not(.winv-preview-edit-cell){display:none}',
        '.suggestion-ui-floating .clipboard-history-items-list .winv-preview-editing .clipboard-history-items-list-item-actions-secondary-view>.winv-preview-edit-cell{grid-column:1 / -1;align-items:stretch;justify-content:flex-start;width:100%;padding:var(--winv-preview-pad);border:0;background:var(--winv-preview-surface);box-shadow:none;cursor:default;animation:none!important;transform:none!important}',
        '.clipboard-history-items-list .winv-preview-editing .winv-preview-edit-cell>.winv-preview-icon{display:none}',
        '.winv-preview-editor{position:relative;z-index:5;box-sizing:border-box;width:100%;min-width:0;padding:0;display:flex;flex-direction:column;background:transparent;color:var(--winv-preview-foreground);font-family:inherit;font-size:var(--winv-preview-font);line-height:var(--winv-preview-line);animation:none!important;transform:none!important}',
        // Windows draws its native textbox over the input's border box with its
        // own text inset, like the search box. Keep padding and borders on the
        // field around the input, or native text shifts up and to the left.
        '.winv-preview-editor .winv-preview-field{display:flex;align-items:stretch;box-sizing:border-box;width:100%;height:var(--winv-preview-control-height);min-width:0;flex:0 0 auto;padding:0 var(--winv-preview-gap);margin:0;border:var(--winv-preview-stroke) solid var(--search-box-border,var(--winv-preview-border));border-bottom-width:var(--winv-preview-focus);border-radius:var(--winv-preview-radius);background:var(--winv-preview-field);cursor:text}',
        '.winv-preview-editor .winv-preview-field.winv-preview-field-focus{border-bottom-color:var(--winv-preview-accent)}',
        '.clipboard-history-items-list .winv-preview-editor input.winv-preview-menu-input{box-sizing:border-box;flex:1 1 auto;width:100%;height:100%;min-width:0;min-height:0;font:inherit;padding:0;margin:0;border:0;border-radius:0;background:transparent;color:var(--winv-preview-foreground);outline:none;box-shadow:none;white-space:nowrap;word-break:normal;text-align:left;cursor:text}',
        '.winv-preview-editor input::-ms-input-placeholder{color:var(--search-box-placeholder,inherit)}',
        '.winv-preview-editor input::placeholder{color:var(--search-box-placeholder,inherit)}',
        // EdgeHTML's own clear glyph would empty the HTML field behind the native textbox.
        '.winv-preview-editor input::-ms-clear{display:none}',
        '.clipboard-history-items-list .winv-preview-editor input.winv-preview-menu-input.winv-native-text{color:transparent;caret-color:transparent}',
        '.clipboard-history-items-list .winv-preview-editor input.winv-preview-menu-input.winv-native-text::selection{color:transparent;background:transparent}',
        '.winv-preview-editor button{box-sizing:border-box;-webkit-appearance:none;appearance:none;flex:0 1 auto;width:var(--winv-preview-button-width);min-height:var(--winv-preview-control-height);max-width:100%;min-width:0;padding:var(--winv-preview-space) var(--winv-preview-gap);margin:var(--winv-preview-space) 0 0 var(--winv-preview-gap);font:inherit;font-size:var(--winv-preview-label-font);line-height:var(--winv-preview-label-line);color:var(--winv-preview-foreground);background:var(--input-button-fill-color-default,transparent);border:var(--winv-preview-stroke) solid var(--winv-preview-border);border-bottom:0;border-radius:var(--winv-preview-radius);box-shadow:0 var(--winv-preview-stroke) 0 var(--input-stroke-color-secondary,var(--winv-preview-border));cursor:pointer;transition:background-color var(--winv-preview-motion),border-color var(--winv-preview-motion)}',
        '.winv-preview-editor button:first-child{margin-left:0}',
        '.winv-preview-editor .winv-preview-clear{margin-right:auto}',
        'body[dir=rtl] .winv-preview-editor .winv-preview-clear{margin-left:auto}',
        '.winv-preview-editor button:hover{background:var(--input-button-fill-color-hover,var(--input-button-fill-color-default,transparent))}',
        '.winv-preview-editor button:active{background:var(--input-button-fill-color-pressed,var(--input-button-fill-color-default,transparent))}',
        '.winv-preview-editor button:focus{outline:var(--winv-preview-focus) solid var(--winv-preview-foreground);outline-offset:var(--winv-preview-focus)}',
        '.winv-preview-editor button:disabled{opacity:.45;cursor:default}',
        '.winv-preview-editor .winv-preview-save{background:var(--winv-preview-accent);color:var(--winv-preview-on-accent);border-color:transparent;box-shadow:none;font-weight:600}',
        '.winv-preview-editor .winv-preview-save:hover{background:var(--winv-preview-accent);filter:brightness(.94)}',
        '.winv-preview-editor .winv-preview-save:active{background:var(--winv-preview-accent);filter:brightness(.88)}',
        '.winv-preview-editor-buttons{display:flex;flex-wrap:wrap;align-items:center;justify-content:flex-end;margin-top:var(--winv-preview-space)}',
        'body[dir=rtl] .winv-preview-editor button{margin-right:var(--winv-preview-gap);margin-left:0}',
        'body[dir=rtl] .winv-preview-editor button:first-child{margin-right:0}',
        '@media (prefers-reduced-motion:reduce){.winv-preview-editor button{transition:none}}',
        '.animations-disabled .winv-preview-editor button{transition:none}',
        // "Clear all" keeps pinned items, so in the pinned view it would seem to
        // do nothing while it erases everything else.
        '.winv-pinned-mode > .category-header-action:not(.winv-pinned-action){display:none!important}',
        '.winv-pinned-empty{flex-basis:100%;opacity:.7;font-size:calc(12px * var(--expanded-view-scale-ratio, 1));padding:calc(var(--expanded-view-scale-ratio, 1) * 0.5rem) 0}',
        '.winv-search-wrap{flex-basis:100%;display:flex;align-items:center;position:relative;box-sizing:border-box;height:calc(30px * var(--expanded-view-scale-ratio, 1));margin-top:calc(8px * var(--expanded-view-scale-ratio, 1));margin-bottom:calc(4px * var(--expanded-view-scale-ratio, 1));padding:0 calc(4px * var(--expanded-view-scale-ratio, 1)) 0 calc(10px * var(--expanded-view-scale-ratio, 1));border-radius:calc(4px * var(--expanded-view-scale-ratio, 1));background-color:var(--search-box-background, rgba(128,128,128,0.12));border-style:solid;border-width:calc(1px * var(--expanded-view-scale-ratio, 1));border-color:var(--search-box-border, rgba(128,128,128,0.22)) var(--search-box-border, rgba(128,128,128,0.22)) var(--search-box-border-underline-rest, rgba(128,128,128,0.48)) var(--search-box-border, rgba(128,128,128,0.22))}',
        'body[dir=rtl] .winv-search-wrap{padding:0 calc(10px * var(--expanded-view-scale-ratio, 1)) 0 calc(4px * var(--expanded-view-scale-ratio, 1))}',
        '.winv-search-wrap::before{content:"\\e721";font-family:"Segoe Fluent Icons","Segoe MDL2 Assets",sans-serif;font-size:calc(13px * var(--expanded-view-scale-ratio, 1));line-height:1;color:var(--foreground-secondary-rest-color, currentColor);opacity:.8;margin-right:calc(8px * var(--expanded-view-scale-ratio, 1));flex:0 0 auto;pointer-events:none}',
        'body[dir=rtl] .winv-search-wrap::before{margin-right:0;margin-left:calc(8px * var(--expanded-view-scale-ratio, 1))}',
        '.winv-search-wrap.winv-search-focused{border-bottom-color:var(--system-accent-color);box-shadow:inset 0 calc(-1px * var(--expanded-view-scale-ratio, 1)) 0 0 var(--system-accent-color)}',
        '.winv-search-input{box-sizing:border-box;flex:1 1 auto;min-width:0;width:100%;height:auto;max-height:100%;padding:0;margin:0;border:0;border-radius:0;background:transparent;color:var(--foreground-primary-rest-color, inherit);font-family:"Segoe UI Variable","Segoe UI Variable Text","Segoe UI",sans-serif;font-size:calc(14px * var(--expanded-view-scale-ratio, 1));line-height:normal;outline:none;box-shadow:none}',
        '.winv-search-input.winv-search-input-hide-text{color:transparent;caret-color:transparent}',
        '.winv-search-input.winv-search-input-hide-text::selection{color:transparent;background:transparent}',
        '.winv-search-input::-ms-input-placeholder{color:var(--search-box-placeholder, rgba(128,128,128,0.75))}',
        '.winv-search-input::placeholder{color:var(--search-box-placeholder, rgba(128,128,128,0.75))}',
        '.winv-search-input::-ms-clear{display:none}',
        '.winv-search-clear{flex:0 0 auto;display:flex;align-items:center;justify-content:center;width:calc(22px * var(--expanded-view-scale-ratio, 1));height:calc(22px * var(--expanded-view-scale-ratio, 1));border:none;border-radius:calc(4px * var(--expanded-view-scale-ratio, 1));background:transparent;color:var(--foreground-secondary-rest-color, inherit);opacity:.75;cursor:pointer;font-size:calc(13px * var(--expanded-view-scale-ratio, 1));line-height:1;padding:0}',
        '.winv-search-clear:hover{opacity:1;background:var(--transparent-button-hover, rgba(128,128,128,0.18))}',
        // Note: .clipboard-history-items-list-item:before is already used by
        // Windows for the card's border overlay (top/right/bottom/left: 0), so
        // badges must use ::after to avoid colliding with it.
        'li[data-winv-index]{position:relative}',
        'li[data-winv-index]:not(.winv-preview-editing) .clipboard-history-items-list-item-content{padding-left:calc(26px * var(--expanded-view-scale-ratio, 1))}',
        'body[dir=rtl] li[data-winv-index]:not(.winv-preview-editing) .clipboard-history-items-list-item-content{padding-left:0;padding-right:calc(26px * var(--expanded-view-scale-ratio, 1))}',
        'li[data-winv-index]:not(.winv-preview-editing)::after{content:attr(data-winv-index);position:absolute;top:calc(10px * var(--expanded-view-scale-ratio, 1));left:calc(8px * var(--expanded-view-scale-ratio, 1));box-sizing:border-box;min-width:calc(18px * var(--expanded-view-scale-ratio, 1));height:calc(18px * var(--expanded-view-scale-ratio, 1));line-height:calc(16px * var(--expanded-view-scale-ratio, 1));padding:0 calc(4px * var(--expanded-view-scale-ratio, 1));border-radius:calc(4px * var(--expanded-view-scale-ratio, 1));font-family:"Segoe UI Variable","Segoe UI",sans-serif;font-size:calc(11px * var(--expanded-view-scale-ratio, 1));font-weight:600;text-align:center;background:var(--search-box-background, rgba(128,128,128,0.16));color:var(--foreground-secondary-rest-color, inherit);border:1px solid var(--history-card-item-border-color, rgba(128,128,128,0.28));pointer-events:none;z-index:21}',
        'body[dir=rtl] li[data-winv-index]:not(.winv-preview-editing)::after{left:auto;right:calc(8px * var(--expanded-view-scale-ratio, 1))}',
        'li[data-winv-index]:not(.winv-preview-editing):hover::after,li[data-winv-index]:not(.winv-preview-editing):focus::after{background:var(--system-accent-color);color:var(--text-on-accent-color);border-color:transparent}',
        '@media (-ms-high-contrast:active){.clipboard-history-items-list .winv-preview-editing .winv-preview-edit-cell{background:Window}.winv-preview-editor .winv-preview-field{background:Window;border-color:WindowText}.clipboard-history-items-list .winv-preview-editor input.winv-preview-menu-input{background:Window;color:WindowText}.winv-preview-editor button{background:ButtonFace;color:ButtonText;border-color:ButtonText}.winv-preview-editor .winv-preview-save{background:Highlight;color:HighlightText}.winv-preview-editor button:focus{outline-color:Highlight}li[data-winv-index]:not(.winv-preview-editing)::after{background:highlight!important;color:highlighttext!important;border-color:highlighttext!important}.winv-search-wrap{border:1px solid windowtext!important;background:window!important;color:windowtext!important}}'
      ].join('\n');

    var list = null, pinWatch = null, itemWatch = null, timer = 0, focusTimer = 0, earlyPasses = 0;
    function schedule() { if (!timer) timer = setTimeout(function () { timer = 0; earlyPasses = 0; pass(); }, 0); }
    // Windows builds the clipboard's list again on every open. A frame can be
    // painted before the scheduled pass, but not before this observer, so rows
    // a theme has not drawn yet are drawn here. The scheduled pass still runs
    // and does the rest; the limit keeps a row that can never be drawn, or a
    // pass that fails, from holding up the page.
    function markTextCard(row) {
      row.classList.toggle('winv-text-card', customLines && !!row.querySelector('.clipboard-history-items-list-item-text'));
    }
    function observed() {
      schedule();
      maskLabeledRows();
      if (theme) theme.settle();
      // Windows sets a row's classes again together with its name, without the
      // one that gives it its text lines.
      if (customLines) each(kItemSelector, null, markTextCard);
      // The label editor closes when its field moves, so its row is restored right away.
      var edited = S.previewEditor && S.previewEditor.row;
      if (edited && document.documentElement.contains(edited) && !edited.classList.contains('winv-preview-editing')) {
        edited.classList.add('winv-preview-editing');
        pass();
        return;
      }
      if (!theme || earlyPasses >= 4 || !theme.undrawn()) return;
      earlyPasses++;
      pass();
    }
    // Windows empties its lists before it fetches the history again.
    function reloading() {
      return !!expandedView && ko.isObservable(expandedView.viewLists) &&
        !(expandedView.viewLists.peek() || []).length && !(S.otherTab && S.otherTab());
    }
    // Whether Windows shows the panel. The page stays loaded while it is closed.
    function panelShown() {
      var shown = expandedView && expandedView.parentViewModel && expandedView.parentViewModel.isLastShowHideEventShow;
      return !shown || !!ko.unwrap(shown);
    }
    function armFocusRetry() {
      if (focusTimer) return;
      focusTimer = setTimeout(function () {
        focusTimer = 0;
        var s = window.__winvPanelTweaks;
        if (!s || !s.focusSearch || s.previewEditor) return;
        if (s.searchInput && isElementVisible(s.clipboardHeader)) {
          if (document.activeElement !== s.searchInput && typeof s.searchInput.focus === 'function') {
            s.searchInput.focus();
          }
          startSearchDelegation(s.searchInput);
        }
        if (Date.now() < (s.focusSearchUntil || 0)) {
          armFocusRetry();
        } else {
          s.focusSearch = false;
        }
      }, 60);
    }
    function watch(newList) {
      if (newList === list) return;
      if (pinWatch) pinWatch.dispose();
      if (itemWatch) itemWatch.dispose();
      list = newList;
      pinWatch = null;
      itemWatch = null;
      if (list && ko.isObservable(list.items)) {
        pinWatch = ko.computed(function () {
          (list.items() || []).forEach(function (item) {
            ko.unwrap(item.isPinned);
            if (ko.isObservable(item.previewType)) ko.unwrap(item.previewType);
          });
          schedule();
        });
        try {
          itemWatch = list.items.subscribe(function (changes) {
            if (!Array.isArray(changes)) return;
            // Emptying several items at once can be a reload, not a deletion.
            // Reconcile and the empty-history message own deletions then.
            var emptied = !(ko.unwrap(list.items) || []).length && changes.filter(function (change) {
              return change && change.status === 'deleted';
            }).length > 1;
            changes.forEach(function (change) {
              if (!change || change.status !== 'deleted') return;
              var id = itemId(change.value);
              // Windows' applyDiff also reports retained-item refreshes as a
              // deleted/added pair, including the very same object. Only an ID
              // absent from the current array is an authoritative removal.
              if (id && (ko.unwrap(list.items) || []).some(function (item) { return itemId(item) === id; })) {
                if (S.previewEditor && S.previewEditor.id === id &&
                    !document.documentElement.contains(S.previewEditor.element)) S.previewEditor.reattach();
                return;
              }
              if (id && !emptied) { dropDraft(id); setPreviewLabel(id, ''); }
              if (S.previewEditor && S.previewEditor.id === id) S.previewEditor.close();
            });
            schedule();
          }, null, 'arrayChange');
        } catch (e) {
          // A changed Windows binding must not stop the panel from working.
          itemWatch = null;
        }
      }
    }
  function isPinned(item) { return !!ko.unwrap(item && item.isPinned); }
  // ClipboardHistoryItem's installed enum is PartiallyInitialized=0,
  // NoPreview=1, Text=2, Image=3. Keep this numeric check guarded: if a
  // Windows update changes the binding, the row gets no custom action.
  function previewType(item) {
    try { return item && ko.isObservable(item.previewType) ? ko.unwrap(item.previewType) : -1; }
    catch (e) { return -1; }
  }
  function isTextHistoryItem(item) { return previewType(item) === 2; }
  function isReadyNonTextHistoryItem(item) {
    var type = previewType(item);
    return type === 1 || type === 3;
  }
  function itemId(item) {
    try {
      return item && item.id !== undefined && item.id !== null ? String(ko.unwrap(item.id)) : '';
    } catch (e) { return ''; }
  }

  // The native side owns persistence; the page keeps a working snapshot.
  // Native passes labels (and the bridge token) only to the known panel page,
  // so labels are off elsewhere while the other tweaks keep working.
  var labelsEnabled = !!config.labels && !!config.labelToken;
  // What the store holds as far as this run knows, and what masks the clips.
  // A mask comes off only once the store has confirmed that its label is gone,
  // so masks stay while settings are applied and until a write is answered.
  var acknowledgedLabels = storedLabels(config.labels);
  S.previewLabels = Object.assign(Object.create(null), labelsEnabled ? S.previewLabels : null, acknowledgedLabels);
  var storeSession = String(Date.now()) + ':' + String(Math.random());
  var storeRequests = Object.create(null), storeSerial = 0, failedDeletes = Object.create(null);
  var storeQueue = Promise.resolve(), storeDisposed = false;
  var pendingMutations = Object.create(null);
  function notifyPreviewStore(op, id, label, height) {
    var operation = storeQueue.then(function () { return new Promise(function (resolve) {
      if (storeDisposed || !labelsEnabled) { resolve({ ok: false }); return; }
      var serial = ++storeSerial;
      var timer = setTimeout(function () { delete storeRequests[serial]; resolve({ ok: false }); }, 2000);
      storeRequests[serial] = function (reply) { clearTimeout(timer); resolve(reply); };
      try {
        // A hidden frame carries the message, so the panel's own document never
        // starts a navigation. The tracked WebView cancels the frame navigation;
        // the fragment carries the payload, and nothing goes over the network.
        storeFrame().src = 'about:blank#winv-panel-tweaks.preview:' + encodeURIComponent(JSON.stringify({
          token: config.labelToken, session: storeSession, request: serial, op: op, id: id || '', label: label || '', height: height
        }));
      } catch (e) {
        clearTimeout(timer); delete storeRequests[serial]; resolve({ ok: false });
      }
    }); });
    storeQueue = operation;
    return operation;
  }
  S.previewStoreResult = function (reply) {
    if (!reply || reply.session !== storeSession || !storeRequests[reply.request]) return;
    var finish = storeRequests[reply.request]; delete storeRequests[reply.request]; finish(reply);
  };
  var receiveStoreResult = S.previewStoreResult;
  function storeFrame() {
    if (!S.previewStoreFrame || !document.documentElement.contains(S.previewStoreFrame)) {
      var frame = document.createElement('iframe');
      frame.className = 'winv-preview-store-frame';
      frame.setAttribute('aria-hidden', 'true');
      frame.tabIndex = -1;
      frame.style.display = 'none';
      (document.body || document.documentElement).appendChild(frame);
      S.previewStoreFrame = frame;
    }
    return S.previewStoreFrame;
  }
  function stopPreviewStore() {
    storeDisposed = true;
    if (S.previewStoreFrame && S.previewStoreFrame.parentNode) S.previewStoreFrame.parentNode.removeChild(S.previewStoreFrame);
    S.previewStoreFrame = null;
    Object.keys(storeRequests).forEach(function (serial) { storeRequests[serial]({ ok: false }); });
    storeRequests = Object.create(null);
    if (S.previewStoreResult === receiveStoreResult) delete S.previewStoreResult;
    if (S.previewStoreStop === stopPreviewStore) delete S.previewStoreStop;
  }
  S.previewStoreStop = stopPreviewStore;
  S.subs.push({ dispose: stopPreviewStore });
  // While the panel is kept open, the mod closes it on a click outside. Screen
  // coordinates don't tell which clicks those are, so the page reports the ones
  // it receives. A frame of its own keeps a report from replacing a label
  // request that is still on its way.
  if (config.reportPresses && config.labelToken) {
    var pressFrame = document.createElement('iframe'), pressSerial = 0;
    pressFrame.className = 'winv-press-frame';
    pressFrame.setAttribute('aria-hidden', 'true');
    pressFrame.tabIndex = -1;
    pressFrame.style.display = 'none';
    (document.body || document.documentElement).appendChild(pressFrame);
    var sendPress = function (op) {
      pressFrame.src = 'about:blank#winv-panel-tweaks.preview:' + encodeURIComponent(JSON.stringify({
        token: config.labelToken, session: storeSession, request: ++pressSerial, op: op
      }));
    };
    var onPanelPress = function () { sendPress('press'); };
    // A touch pan raises only the pointer event.
    var pressEvents = ['pointerdown', 'mousedown'];
    pressEvents.forEach(function (n) { window.addEventListener(n, onPanelPress, true); });
    S.subs.push({ dispose: function () {
      pressEvents.forEach(function (n) { window.removeEventListener(n, onPanelPress, true); });
      if (pressFrame.parentNode) pressFrame.parentNode.removeChild(pressFrame);
    } });
    sendPress('presses');
  }
  // Rows whose label is temporarily set aside to show the original text.
  S.previewRevealed = S.previewRevealed || Object.create(null);
  function isPreviewRevealed(id) { return !!S.previewRevealed[previewCacheKey(id)]; }
  function previewCacheKey(id) { return 'id:' + id; }
  function getPreviewLabel(id) {
    return S.previewLabels[previewCacheKey(id)] || null;
  }
  // Drafts belong to one clip. A label that was being saved when the script ran
  // again may still have been stored, and then its draft is done.
  function dropDraft(id) { delete S.previewDrafts[previewCacheKey(id)]; }
  function dropSavedDrafts() {
    Object.keys(S.previewDrafts).forEach(function (key) {
      if (S.previewDrafts[key].saving === (acknowledgedLabels[key] || '')) delete S.previewDrafts[key];
    });
  }
  function storedLabels(labels) {
    var stored = Object.create(null);
    Object.keys(labels || {}).forEach(function (id) { stored[previewCacheKey(id)] = labels[id]; });
    return stored;
  }
  // Takes over what the store reports, except where a newer request is waiting.
  function followStore(labels) {
    acknowledgedLabels = storedLabels(labels);
    Object.keys(Object.assign({}, S.previewLabels, acknowledgedLabels)).forEach(function (key) {
      if (!pendingMutations[key]) showStoredLabel(key);
    });
    dropSavedDrafts();
    each(kItemSelector, null, function (li) { if (!maskOf(ko.dataFor(li))) clearPreviewDisplay(li); });
    schedule();
  }
  function showStoredLabel(key) {
    if (acknowledgedLabels[key]) S.previewLabels[key] = acknowledgedLabels[key];
    else { delete S.previewLabels[key]; delete S.previewRevealed[key]; }
  }
  function askStore() {
    notifyPreviewStore('hello').then(function (reply) { if (reply.ok && !storeDisposed) followStore(reply.labels); });
  }
  // With retry the user asks, and the request is always sent: an earlier one may
  // have reached the store unnoticed. Otherwise the clip is gone or unpinned.
  function setPreviewLabel(id, label, retry) {
    var key = previewCacheKey(id), pending = pendingMutations[key], before = S.previewLabels[key];
    if (!labelsEnabled) return Promise.resolve(false);
    if (retry) delete failedDeletes[key];
    if (pending && pending.label === label) return pending.promise;
    if (!retry && !before && !acknowledgedLabels[key]) return Promise.resolve(true);
    if (!label && failedDeletes[key]) return Promise.resolve(false);
    if (label) { S.previewLabels[key] = label; delete S.previewRevealed[key]; }
    var mutation = pendingMutations[key] = { label: label };
    mutation.promise = notifyPreviewStore('set', id, label).then(function (reply) {
      if (storeDisposed) return !!reply.ok;
      if (reply.ok) { if (label) acknowledgedLabels[key] = label; else delete acknowledgedLabels[key]; }
      if (pendingMutations[key] !== mutation) return !!reply.ok;
      delete pendingMutations[key];
      if (reply.ok || acknowledgedLabels[key]) showStoredLabel(key);
      else if (before) S.previewLabels[key] = before;
      // The store refused a first label. Without an answer it may have it.
      else if (reply.session) delete S.previewLabels[key];
      if (!reply.ok) {
        if (!label) failedDeletes[key] = true;
        // Failed, or stored without an answer: only the store knows.
        askStore();
        schedule();
      }
      return !!reply.ok;
    });
    return mutation.promise;
  }
  // The history is empty, but its last rows can still be on screen.
  function clearAllPreviewLabels() {
    S.previewDrafts = Object.create(null);
    if (S.previewEditor) S.previewEditor.close();
    notifyPreviewStore('clear').then(function (reply) {
      if (storeDisposed) return;
      if (reply.ok) followStore(); else askStore();
    });
  }
  dropSavedDrafts();
  askStore();
  function reconcilePreviewLabels(views) {
    // A native full-list refresh replaces viewLists without deleting from the
    // old items array. Only a complete, populated clipboard snapshot proves an
    // ID absent: empty, deferred, incremental and category views may be partial.
    var clipboardViews = views.filter(function (view) {
      return view && view.config && ko.unwrap(view.config.datasource) === 7;
    });
    if (clipboardViews.length !== 1) return;
    var view = clipboardViews[0], items = ko.unwrap(view.items);
    if (ko.unwrap(view.messageViewModel) || view.category ||
        !view.config.header || ko.unwrap(view.config.header.template) !== kClipboardHeader ||
        ko.unwrap(view.isItemsBindingDeferred) || ko.unwrap(view.isIncrementalLoading) ||
        !Array.isArray(view.itemsToBind) || !Array.isArray(items) || !items.length ||
        items.length !== view.itemsToBind.length || ko.unwrap(view.totalCategoryItemCount) > items.length) return;
    var ids = Object.create(null);
    if (!items.every(function (item) {
      var id = itemId(item); if (!id) return false;
      ids[previewCacheKey(id)] = true; return true;
    }) || !view.itemsToBind.every(function (item) { return ids[previewCacheKey(itemId(item))]; })) return;
    var removed = Object.create(null);
    Object.keys(S.previewLabels).forEach(function (key) {
      if (!ids[key]) removed[key.substring(3)] = true;
    });
    Object.keys(removed).forEach(function (id) { setPreviewLabel(id, ''); });
    Object.keys(S.previewDrafts).forEach(function (key) { if (!ids[key]) delete S.previewDrafts[key]; });
    if (S.previewEditor && !ids[previewCacheKey(S.previewEditor.id)]) S.previewEditor.close();
  }
  function showPreviewDisplay(li, id) {
    var label = getPreviewLabel(id);
    if (label && !isPreviewRevealed(id)) updatePreviewDisplay(li, label);
    else clearPreviewDisplay(li);
  }

  function clearPreviewDisplay(li) {
    if (!li) return;
    li.removeAttribute('data-winv-labeled');
    each('.winv-preview-label', li,
      function (e) { if (e.parentNode) e.parentNode.removeChild(e); });
    restoreRowName(li);
  }

  // Windows names a row for screen readers with the clip's text, adds that it
  // is pinned, and sets the name again whenever it refreshes the row. A masked
  // row gets the name Windows builds when the clip's text is the label.
  // Windows' method is wrapped, so its binding never receives the text.
  function maskOf(item) {
    if (!labelsEnabled || !item || !ko.isObservable(item.isPinned)) return null;
    // Windows can draw a clip again before it knows its type, which is then 0.
    var id = itemId(item), text = isTextHistoryItem(item) || previewType(item) === 0;
    return id && isPinned(item) && text && !isPreviewRevealed(id) ? getPreviewLabel(id) : null;
  }
  var kNameToken = '\uE000winv\uE000';
  function maskedName(item, label, method, args) {
    try {
      // The stand-in reads the item but keeps what Windows writes to itself.
      var name = method.apply(Object.create(item, {
        label: { value: kNameToken }, lastAriaLabel: { value: kNameToken, writable: true }
      }), args || []);
      if (typeof name === 'string' && name.indexOf(kNameToken) >= 0) return name.split(kNameToken).join(label);
    } catch (e) { /* A changed Windows method: the label alone is the name. */ }
    return label;
  }
  // Wrapped once per page and kept while the script runs again, because Windows
  // can set a name at any time in between. The wrapper asks the latest run, so
  // wrappers never nest, and only clearPinned takes it away.
  S.rowName = function (item, method, args) {
    var label = maskOf(item);
    if (!label) return method.apply(item, args);
    // Called all the same, so Windows' binding follows what it followed before.
    try { method.apply(item, args); } catch (e) {}
    return maskedName(item, label, method, args);
  };
  function wrapNameMethod(item) {
    var method = item && item.getAriaLabel, owner = item;
    if (typeof method !== 'function' || method.winvNative) return;
    while (owner && !Object.prototype.hasOwnProperty.call(owner, 'getAriaLabel')) owner = Object.getPrototypeOf(owner);
    var saved = owner && Object.getOwnPropertyDescriptor(owner, 'getAriaLabel');
    if (!saved || !saved.configurable || !saved.value) return;
    var wrapper = function () {
      return S.rowName ? S.rowName(this, method, arguments) : method.apply(this, arguments);
    };
    wrapper.winvNative = method;
    Object.defineProperty(owner, 'getAriaLabel', { value: wrapper, configurable: true, enumerable: saved.enumerable, writable: true });
    (S.nameHooks = S.nameHooks || []).push({ owner: owner, wrapper: wrapper, saved: saved });
  }
  // Knockout tells 'spectate' subscribers of new lists and items before it
  // draws them, so their methods are wrapped by the time a row gets its name.
  var nameWatches = [];
  function unwatchNames() { nameWatches.forEach(function (watch) { watch.dispose(); }); nameWatches = []; }
  function wrapNames(items) { if (Array.isArray(items)) items.forEach(wrapNameMethod); }
  function wrapNamesOf(views) {
    unwatchNames();
    (views || []).forEach(function (view) {
      if (!view || !view.config || ko.unwrap(view.config.datasource) !== 7) return;
      wrapNames(view.itemsToBind);
      if (!ko.isObservable(view.items)) return;
      wrapNames(view.items.peek());
      nameWatches.push(view.items.subscribe(wrapNames, null, 'spectate'));
    });
  }
  function maskRowName(li, label) {
    var item = ko.dataFor(li), current = li.getAttribute('aria-label'), kept = li.__winvRowName;
    wrapNameMethod(item);
    var method = nameMethod(item), name = method ? maskedName(item, label, method) : label;
    // A new row can have the masked name from the start; its own is not known then.
    if (!kept || current !== kept.masked) kept = li.__winvRowName = { native: method && current === name ? undefined : current };
    kept.masked = name;
    if (current !== name) li.setAttribute('aria-label', name);
  }
  // Rows Windows has just drawn or refreshed are masked before they are shown.
  function maskLabeledRows() {
    if (!Object.keys(S.previewLabels).length) return;
    each(kItemSelector, null, function (li) {
      var label = maskOf(ko.dataFor(li));
      if (label) updatePreviewDisplay(li, label);
    });
  }

  function updatePreviewDisplay(li, label) {
    var content = li.querySelector('.clipboard-history-items-list-item-content');
    if (!content) return;
    var preview = content.querySelector('.winv-preview-label');
    if (!preview) {
      preview = document.createElement('div');
      preview.className = 'winv-preview-label';
      preview.setAttribute('aria-hidden', 'true');
      var actions = content.querySelector('.clipboard-history-items-list-item-actions-primary-view');
      content.insertBefore(preview, actions || null);
    }
    if (preview.textContent !== label) preview.textContent = label;
    li.setAttribute('data-winv-labeled', '');
    maskRowName(li, label);
  }

  function stopPreviewEvent(e) { e.stopPropagation(); }

  function registerPreviewControl(element) {
    element.tabIndex = 0;
    // Win+V's tabindex binding adds this separately. Native focus validation
    // does not recognize a plain tabindex on a dynamically inserted control.
    element.setAttribute('data-suggestionui-clickable', String(element.tabIndex));
    element.setAttribute('data-custom-tabindex', '2');
  }

  function nativeCompletion(operation) {
    // Host promises can reject or never acknowledge focus on unsupported
    // versions. Bound our cleanup queue without allowing an unhandled rejection.
    return new Promise(function (resolve) {
      var timer = setTimeout(resolve, 1500);
      Promise.resolve(operation).then(done, done);
      function done() { clearTimeout(timer); resolve(); }
    });
  }

  function previewInputPalette(editor) {
    var canvas = document.createElement('canvas'); canvas.width = canvas.height = 1;
    var context = canvas.getContext('2d');
    function color(value) {
      if (!value) return null;
      context.fillStyle = '#010203'; context.fillStyle = value; var first = context.fillStyle;
      context.fillStyle = '#040506'; context.fillStyle = value;
      if (first !== context.fillStyle) return null;
      context.clearRect(0, 0, 1, 1); context.fillRect(0, 0, 1, 1);
      var rgba = context.getImageData(0, 0, 1, 1).data;
      return { r: rgba[0], g: rgba[1], b: rgba[2], a: rgba[3] / 255 };
    }
    function over(front, back) {
      var alpha = front.a + back.a * (1 - front.a), result = { a: alpha };
      ['r', 'g', 'b'].forEach(function (key) {
        result[key] = alpha ? Math.round((front[key] * front.a + back[key] * back.a * (1 - front.a)) / alpha) : 0;
      });
      return result;
    }
    function luminance(c) {
      var channels = [c.r, c.g, c.b].map(function (value) {
        value /= 255; return value <= .04045 ? value / 12.92 : Math.pow((value + .055) / 1.055, 2.4);
      });
      return channels[0] * .2126 + channels[1] * .7152 + channels[2] * .0722;
    }
    function contrast(a, b) {
      var x = luminance(a), y = luminance(b);
      return (Math.max(x, y) + .05) / (Math.min(x, y) + .05);
    }
    var style = getComputedStyle(editor), host = editor.closest('.suggestion-ui-floating,.suggestion-ui-docked') || document.body;
    // A theme's menu sets the editor's own colors; otherwise follow Windows' tokens.
    function token(name) { return color(style.getPropertyValue(name).trim()); }
    var foreground = token('--winv-preview-foreground') || token('--foreground-primary-rest-color') ||
      color(getComputedStyle(host).color) || { r: 0, g: 0, b: 0, a: 1 };
    var white = { r: 255, g: 255, b: 255, a: 1 }, black = { r: 0, g: 0, b: 0, a: 1 };
    var background = { r: 0, g: 0, b: 0, a: 0 };
    for (var element = editor; element && background.a < .999; element = element.parentElement) {
      var layer = color(getComputedStyle(element).backgroundColor);
      if (layer) background = over(background, layer);
    }
    background = over(background, luminance(foreground) > .5 ? black : white);
    var field = token('--winv-preview-field') || token('--search-box-background');
    if (field) background = over(field, background);
    foreground = over(foreground, background);
    if (contrast(foreground, background) < 4.5) {
      foreground = contrast(black, background) >= contrast(white, background) ? black : white;
    }
    return { foreground: foreground, background: background };
  }

  function previewColorCss(color) { return 'rgb(' + color.r + ',' + color.g + ',' + color.b + ')'; }

  function delegatePreviewInput(editor, input) {
    var d = delegation, closed = false, saved = null, subs = [], positionFrame = 0, focusedControl = input;
    var target = { htmlTextBinding: ko.observable(input.value), htmlTextBox: input };
    var palette = previewInputPalette(editor), restoreNativeColors = null;
    function paintColors() {
      input.style.backgroundColor = previewColorCss(palette.background);
      if (input.parentNode && input.parentNode.classList.contains('winv-preview-field')) input.parentNode.style.backgroundColor = input.style.backgroundColor;
      input.style.color = input.classList.contains('winv-native-text') ? 'transparent' : previewColorCss(palette.foreground);
    }
    paintColors();
    function owns() { return d && d.htmlDelegationTarget === target; }
    function call(method, args) {
      try { return nativeCompletion(d[method].apply(d, args || [])); }
      catch (e) { return Promise.resolve(); }
    }
    function usable() {
      return d && d.bridge1 && typeof d.startDelegationAsync === 'function' &&
        typeof d.stopDelegationAsync === 'function' && typeof d.setTextBoxContent === 'function' &&
        ko.isWriteableObservable(d.isSearchBoxVisible) && ko.isWriteableObservable(d.isDelegationRequested) &&
        ko.isWriteableObservable(d.isUserWorkingOnDelegationTextBox) &&
        (!d.isNativeBridgeCapableOfInputDelegation || ko.unwrap(d.isNativeBridgeCapableOfInputDelegation));
    }
    function checkPosition() {
      if (closed || !owns() || !ko.unwrap(d.isDelegationTextBoxOpen) ||
          typeof d.getTextBoxPositionAndSize !== 'function' || !d.textBoxPositionAndSize) return;
      // Knockout may recreate a retained item's row. Reattach the same input
      // before comparing geometry, so a temporary detached rectangle is not
      // mistaken for a scroll/filter movement.
      if (!document.documentElement.contains(input) &&
          (!S.previewEditor || S.previewEditor.element !== editor || !S.previewEditor.reattach())) return;
      // A retained ID's new row initializes its preview asynchronously. Keep
      // the editor/draft until that row has a final type and stable geometry.
      if (S.previewEditor && S.previewEditor.element === editor &&
          previewType(ko.dataFor(S.previewEditor.row)) === 0) return;
      // This is the same geometry Windows caches when it configures its native
      // overlay (including RTL/text scaling). Scroll/filter changes do not call
      // native onWindowResize. Close instead of repainting from hidden HTML text.
      var current, configured = d.textBoxPositionAndSize;
      try { current = d.getTextBoxPositionAndSize(); }
      catch (e) {
        if (S.previewEditor && S.previewEditor.element === editor) S.previewEditor.close();
        return;
      }
      if (['left', 'top', 'width', 'height'].some(function (key) {
        return Math.abs(current[key] - configured[key]) >= 1;
      }) && S.previewEditor && S.previewEditor.element === editor) S.previewEditor.close();
    }
    function watchPosition() {
      positionFrame = 0;
      if (closed) return;
      checkPosition();
      if (!closed) positionFrame = requestAnimationFrame(watchPosition);
    }
    // Element scroll events do not bubble. Capture them at document/window,
    // and also check frames for layout shifts without a scrolling event.
    document.addEventListener('scroll', checkPosition, true);
    window.addEventListener('scroll', checkPosition, true);
    positionFrame = requestAnimationFrame(watchPosition);
    function focus(event) {
      if (closed) return;
      // Native empty-text handling focuses a default list item. Keep this modal
      // editor's focus bounded, including that host callback and mouse focus.
      if (!editor.contains(event.target)) { input.focus(); return; }
      focusedControl = event.target;
      if (owns()) d.isUserWorkingOnDelegationTextBox(event.target === input);
    }
    document.addEventListener('focusin', focus, true);
    function outsidePointer(event) {
      if (closed || editor.contains(event.target) || !S.previewEditor || S.previewEditor.element !== editor) return;
      dropDraft(S.previewEditor.id);
      S.previewEditor.close();
    }
    document.addEventListener('pointerdown', outsidePointer, true);
    document.addEventListener('mousedown', outsidePointer, true);
    subs.push(target.htmlTextBinding.subscribe(function (text) {
      if (closed) return;
      input.value = String(text).substring(0, input.maxLength);
      if (input.value !== text && owns()) {
        try { d.setTextBoxContent(input.value); } catch (e) {}
      }
    }));
    input.addEventListener('input', function () {
      target.htmlTextBinding(input.value);
      if (owns()) { try { d.setTextBoxContent(input.value); } catch (e) {} }
    });
    var ready = Promise.resolve();
    var supported = usable();
    if (supported) {
      // The host paints a separate native textbox. Its empty-text background
      // must be opaque too; a CSS-only preview cannot verify that surface.
      if (typeof d.openDelegationTextBox === 'function') {
        var nativeOpen = d.openDelegationTextBox;
        var nativeOpenOwn = Object.getOwnPropertyDescriptor(d, 'openDelegationTextBox');
        var openForPreview = function (options) {
          if (this === d && owns()) {
            palette = previewInputPalette(editor); paintColors();
            options = Object.assign({}, options, { foreground: palette.foreground,
              background: palette.background, backgroundWithEmptyText: palette.background });
          }
          return nativeOpen.call(this, options);
        };
        d.openDelegationTextBox = openForPreview;
        restoreNativeColors = function () {
          if (d.openDelegationTextBox !== openForPreview) return;
          if (nativeOpenOwn) Object.defineProperty(d, 'openDelegationTextBox', nativeOpenOwn);
          else delete d.openDelegationTextBox;
        };
      }
      ready = Promise.resolve(d.__winvPreviewPending).then(function () {
        if (closed) return;
        saved = { target: d.htmlDelegationTarget, visible: d.isSearchBoxVisible(),
          requested: d.isDelegationRequested(), working: d.isUserWorkingOnDelegationTextBox(),
          keys: ko.unwrap(d.isKeyNotificationRequested) };
        return saved.requested ? call('stopDelegationAsync', [7]) : null;
      }).then(function () {
        if (closed || !saved) return;
        // SearchViewModel passes this exact target to startDelegationAsync.
        // DelegationEvent.TextBoxFocusChange=7; its expected-state computed also
        // requires isSearchBoxVisible, even for a clipboard-only text editor.
        d.isSearchBoxVisible(true);
        return call('startDelegationAsync', [target, 7]);
      }).then(function () {
        if (!closed && owns() && ko.isObservable(d.shouldHtmlDelegationTargetHideText)) {
          function hideText(hide) {
            input.classList.toggle('winv-native-text', !!hide); paintColors();
            // The native textbox does not receive the HTML selection, and EdgeHTML
            // paints selected text even when it is transparent. Collapse it so
            // only the native text shows and typing continues after the label.
            if (hide) { try { input.setSelectionRange(input.value.length, input.value.length); } catch (e) {} }
          }
          hideText(d.shouldHtmlDelegationTargetHideText());
          subs.push(d.shouldHtmlDelegationTargetHideText.subscribe(hideText));
        }
      }).catch(function () { /* Unsupported host: retain ordinary HTML editing. */ });
      if (ko.isObservable(d.isViewPresentedToUsers)) {
        subs.push(d.isViewPresentedToUsers.subscribe(function (visible) {
          if (!visible && S.previewEditor && S.previewEditor.element === editor) S.previewEditor.close();
        }));
      }
    }
    function release() {
      if (closed) return;
      closed = true;
      if (positionFrame) cancelAnimationFrame(positionFrame);
      document.removeEventListener('scroll', checkPosition, true);
      window.removeEventListener('scroll', checkPosition, true);
      document.removeEventListener('focusin', focus, true);
      document.removeEventListener('pointerdown', outsidePointer, true);
      document.removeEventListener('mousedown', outsidePointer, true);
      subs.forEach(function (sub) { sub.dispose(); });
      input.classList.remove('winv-native-text'); paintColors();
      if (restoreNativeColors) restoreNativeColors();
      if (!supported) return;
      // Stop synchronously to invalidate a pending start before the DOM goes
      // away. Serialize acknowledgements/restoration before another editor.
      var stopped = owns() ? call('stopDelegationAsync', [7]) : Promise.resolve();
      var pending = ready.then(function () { return stopped; }).then(function () {
        if (!saved) return;
        if (owns()) return call('stopDelegationAsync', [7]);
      }).then(function () {
        if (!saved || d.htmlDelegationTarget) return;
        d.isSearchBoxVisible(saved.visible);
        var restore = saved.requested && saved.target &&
          document.documentElement.contains(saved.target.htmlTextBox) && ko.unwrap(d.isViewPresentedToUsers);
        return (restore ? call('startDelegationAsync', [saved.target, 7]) : Promise.resolve()).then(function () {
          d.isUserWorkingOnDelegationTextBox(restore ? saved.working : false);
          if (saved.keys === false && typeof d.stopKeyNotification === 'function') d.stopKeyNotification();
        });
      }).catch(function () { /* Cleanup must not affect native panel operations. */ });
      d.__winvPreviewPending = pending;
      pending.then(function () { if (d.__winvPreviewPending === pending) delete d.__winvPreviewPending; });
    }
    release.checkPosition = checkPosition;
    release.restoreFocus = function () { (editor.contains(focusedControl) ? focusedControl : input).focus(); };
    return release;
  }

  function consumeKeyRelease(key) {
    // The host synthesizes keyup on the *new* active element after save/cancel.
    // In particular native Escape keyup would otherwise collapse the panel.
    var timer = setTimeout(remove, 1500);
    function remove() { clearTimeout(timer); document.removeEventListener('keyup', release, true); }
    function release(e) {
      if (e.key !== key) return;
      e.preventDefault(); e.stopImmediatePropagation(); remove();
    }
    document.addEventListener('keyup', release, true);
  }

  function closePreviewEditor(li) {
    if (S.previewEditor && S.previewEditor.row === li) { S.previewEditor.close(); return; }
    each('.winv-preview-editor', li, function (e) {
      if (e.parentNode) e.parentNode.removeChild(e);
    });
    li.classList.remove('winv-preview-editing');
  }

  function openPreviewEditor(li, id, currentLabel, group) {
    if (S.previewEditor && S.previewEditor.row === li) return;
    if (S.previewEditor) S.previewEditor.close();
    S.pasteChord = null;
    stopSearchDelegation();
    S.focusSearch = false;
    var draftKey = previewCacheKey(id), saving = false, sent = null;
    var editor = document.createElement('div');
    editor.className = 'winv-preview-editor';
    editor.setAttribute('role', 'group');
    editor.setAttribute('aria-label', 'Custom preview label');
    var input = document.createElement('input');
    input.className = 'winv-preview-menu-input';
    input.type = 'text';
    input.maxLength = 160;
    input.value = S.previewDrafts[draftKey] ? S.previewDrafts[draftKey].text : currentLabel || '';
    input.placeholder = 'Preview label';
    input.setAttribute('aria-label', 'Custom preview label');
    registerPreviewControl(input);
    var buttons = document.createElement('div');
    buttons.className = 'winv-preview-editor-buttons';
    function button(text, action, className) {
      var b = document.createElement('button');
      b.type = 'button';
      b.className = className || '';
      b.textContent = text;
      registerPreviewControl(b);
      b.addEventListener('click', function (e) {
        e.preventDefault();
        stopPreviewEvent(e);
        action();
      });
      return b;
    }
    var error = document.createElement('div');
    error.className = 'winv-preview-save-error'; error.setAttribute('role', 'alert');
    function commit(label) {
      if (saving) return;
      saving = true; sent = label; save.disabled = true; if (clear) clear.disabled = true;
      error.textContent = '';
      setPreviewLabel(id, label, true).then(function (ok) {
        saving = false; save.disabled = false; if (clear) clear.disabled = false;
        if (S.previewEditor !== session) return;
        if (!ok) {
          error.textContent = 'Could not save the label. Try again.';
          // Inside a scrolling buttons area (a theme's popup), show the message.
          var area = error.parentNode;
          if (area && area !== editor && area.scrollHeight > area.clientHeight) area.scrollTop = area.scrollHeight;
          return;
        }
        dropDraft(id);
        showPreviewDisplay(li, id);
        closePreviewEditor(li);
        refreshPreviewMenu(li, id, label || null);
      });
    }
    var save = button('Save', function () { commit(input.value.replace(/^\s+|\s+$/g, '')); }, 'winv-preview-save');
    var clear = currentLabel ? button('Clear', function () { commit(''); }, 'winv-preview-clear') : null;
    function discard() { dropDraft(id); closePreviewEditor(li); }
    var cancel = button('Cancel', discard, 'winv-preview-cancel');
    if (clear) buttons.appendChild(clear);
    buttons.appendChild(save);
    buttons.appendChild(cancel);
    var field = document.createElement('div');
    field.className = 'winv-preview-field';
    field.appendChild(input);
    input.addEventListener('focus', function () { field.classList.add('winv-preview-field-focus'); });
    input.addEventListener('blur', function () { field.classList.remove('winv-preview-field-focus'); });
    editor.appendChild(field);
    editor.appendChild(buttons);
    editor.appendChild(error);
    // Only the Set/Edit cell opens the full-width form. Opening the native menu
    // does not create or focus a textbox, or request native text delegation.
    li.classList.add('winv-preview-editing');
    group.appendChild(editor);
    var releaseDelegation = delegatePreviewInput(editor, input);
    var session = { row: li, id: id, element: editor, group: group, checkPosition: releaseDelegation.checkPosition, keepDraft: function () {
      if (input.value === (currentLabel || '') && !saving) dropDraft(id);
      else S.previewDrafts[draftKey] = { text: input.value, saving: saving ? sent : null };
    }, reattach: function () {
      if (!list || !(ko.unwrap(list.items) || []).some(function (item) { return itemId(item) === id; })) return false;
      var replacement = null;
      each(kItemSelector, null, function (row) {
        if (replacement) return;
        var item = ko.dataFor(row);
        if (itemId(item) === id && isPinned(item) &&
            (isTextHistoryItem(item) || previewType(item) === 0)) replacement = row;
      });
      if (!replacement) return false;
      var secondary = replacement.querySelector('.clipboard-history-items-list-item-actions-secondary-view');
      if (!secondary) return false;
      removePreviewCells(secondary, group);
      li.classList.remove('winv-preview-editing');
      li = replacement; session.row = li;
      li.classList.add('winv-preview-editing');
      if (group.parentNode !== secondary) secondary.appendChild(group);
      updatePreviewActionCount(li, secondary, true);
      releaseDelegation.restoreFocus();
      return true;
    }, close: function () {
      // An editor that opened with a kept draft keeps it until Save or Cancel.
      if (S.previewDrafts[draftKey]) session.keepDraft();
      releaseDelegation();
      if (editor.parentNode) editor.parentNode.removeChild(editor);
      li.classList.remove('winv-preview-editing');
      if (S.previewEditor === session) S.previewEditor = null;
      group.__winvPreviewLabel = undefined;
      if (document.documentElement.contains(li)) refreshPreviewMenu(li, id, getPreviewLabel(id));
      if (li.contains(document.activeElement) || document.activeElement === document.body) li.focus();
    } };
    S.previewEditor = session;
    editor.addEventListener('click', stopPreviewEvent);
    editor.addEventListener('keydown', function (e) {
      stopPreviewEvent(e);
      if (e.isComposing || e.keyCode === 229 ||
          delegation && ko.unwrap(delegation.isCompositionStartedOnDelegationTextBox)) return;
      if (e.key === 'Tab' && !e.altKey && !e.ctrlKey) {
        e.preventDefault(); consumeKeyRelease(e.key);
        var controls = Array.prototype.slice.call(editor.querySelectorAll('input,button:not(:disabled)'));
        var next = (controls.indexOf(document.activeElement) + (e.shiftKey ? -1 : 1) + controls.length) % controls.length;
        controls[next].focus();
      } else if (e.key === 'Enter' && (e.target === input || e.target.tagName === 'BUTTON')) {
        e.preventDefault(); consumeKeyRelease(e.key);
        (e.target === input ? save : e.target).click();
      } else if (e.key === 'Escape') {
        e.preventDefault(); consumeKeyRelease(e.key); discard();
      }
    });
    editor.addEventListener('keyup', stopPreviewEvent);
    input.focus();
    input.select();
  }

  function updatePreviewActionCount(li, secondary, customAction) {
      var cellCount = 0;
      Array.prototype.forEach.call(secondary.children, function (child) {
        if (child.classList.contains('clipboard-history-items-list-item-action')) cellCount++;
      });
      if (!customAction) { restorePreviewActionCount(li); return; }
      li.classList.add('winv-preview-menu-open');
      if (!li.__winvPreviewActionCount) {
        li.__winvPreviewActionCount = {
          value: li.style.getPropertyValue('--secondary-view-item-count'),
          priority: li.style.getPropertyPriority('--secondary-view-item-count')
        };
      }
      var count = String(cellCount);
      if (li.style.getPropertyValue('--secondary-view-item-count') !== count) {
        li.style.setProperty('--secondary-view-item-count', count);
      }
      // Width of the content's "..." column (and border), which the open menu
      // must leave visible so it can be closed again, at whatever item scale.
      var content = li.querySelector('.clipboard-history-items-list-item-content');
      var primary = content && content.querySelector('.clipboard-history-items-list-item-actions-primary-view');
      if (primary && primary.offsetWidth) {
        var strip = Math.ceil(primary.offsetWidth + content.offsetWidth - content.clientWidth) + 'px';
        if (li.style.getPropertyValue('--winv-preview-strip') !== strip) li.style.setProperty('--winv-preview-strip', strip);
      }
  }

  function refreshPreviewMenu(li, id, label) {
    var secondary = li.querySelector('.clipboard-history-items-list-item-actions-secondary-view');
    var existing = secondary && secondary.querySelector('.winv-preview-menu-actions');
    var currentLabel = label || '';
    // Cells of an earlier run of this script save to its store, which is closed.
    var menuKey = storeSession + '|' + currentLabel + (label && isPreviewRevealed(id) ? '|revealed' : '');
    if (!secondary) {
      restorePreviewActionCount(li);
      return;
    }
    if (existing && (existing.__winvPreviewLabel === menuKey ||
        S.previewEditor && S.previewEditor.group === existing)) {
      updatePreviewActionCount(li, secondary, true);
      return;
    }
    removePreviewCells(secondary, null);
    if (!isPinned(ko.dataFor(li)) || !isTextHistoryItem(ko.dataFor(li))) {
      updatePreviewActionCount(li, secondary, false);
      return;
    }
    // Icon cells that match the native actions: one opens the editor (Set or
    // Edit), and a saved label adds a second that toggles the original preview.
    function cell(glyph, text, className, action) {
      var c = document.createElement('li');
      c.className = 'clipboard-history-items-list-item-action winv-preview-menu-actions ' + className;
      c.setAttribute('role', 'cell');
      c.setAttribute('aria-label', text);
      c.setAttribute('data-tooltip', text);
      registerPreviewControl(c);
      var icon = document.createElement('span');
      icon.className = 'clipboard-history-items-list-item-action-icon winv-preview-icon';
      icon.setAttribute('aria-hidden', 'true');
      icon.textContent = glyph;
      c.appendChild(icon);
      c.addEventListener('click', function (event) {
        stopPreviewEvent(event);
        if (S.previewEditor && S.previewEditor.group === c) return;
        event.preventDefault(); action();
      });
      c.addEventListener('keydown', function (event) {
        if (S.previewEditor && S.previewEditor.group === c) return;
        if (event.key === 'Enter' || event.key === ' ' || event.key === 'Spacebar') {
          event.preventDefault(); stopPreviewEvent(event); consumeKeyRelease(event.key); c.click();
        }
      });
      return c;
    }
    var group = cell('\uE70F', label ? 'Edit preview label' : 'Set preview label', 'winv-preview-edit-cell', function () {
      openPreviewEditor(li, id, getPreviewLabel(id), group);
    });
    group.__winvPreviewLabel = menuKey;
    secondary.appendChild(group);
    if (label) {
      var revealed = isPreviewRevealed(id);
      secondary.appendChild(cell(revealed ? '\uED1A' : '\uE890', revealed ? 'Show preview label' : 'Show original text',
        'winv-preview-reveal-cell', function () {
          var key = previewCacheKey(id);
          if (revealed) delete S.previewRevealed[key]; else S.previewRevealed[key] = true;
          showPreviewDisplay(li, id);
          refreshPreviewMenu(li, id, label);
          // Close the menu like a native action, so the row shows the result.
          var item = ko.dataFor(li);
          if (item && typeof item.hideSecondaryViewAsync === 'function') {
            try { Promise.resolve(item.hideSecondaryViewAsync()).catch(function () {}); } catch (e) {}
          }
        }));
    }
    updatePreviewActionCount(li, secondary, true);
  }

  function removePreviewCells(secondary, keep) {
    each('.winv-preview-menu-actions', secondary, function (e) {
      if (e !== keep && e.parentNode) e.parentNode.removeChild(e);
    });
  }

  function syncPreviewLabels(items) {
    if (!labelsEnabled) return;
    (items || []).forEach(function (item) {
      var id = itemId(item);
      if (!id || !ko.isObservable(item.isPinned)) return;
      if (!isPinned(item) || isReadyNonTextHistoryItem(item)) { dropDraft(id); setPreviewLabel(id, ''); }
    });

    each(kItemSelector, null, function (li) {
      var item = ko.dataFor(li);
      if (!item || !ko.isObservable(item.isPinned)) {
        clearPreviewDisplay(li);
        closePreviewEditor(li);
        each('.winv-preview-menu-actions', li, function (e) { e.parentNode.removeChild(e); });
        restorePreviewActionCount(li);
        return;
      }
      var id = itemId(item);
      if (!id || !isPinned(item) || !isTextHistoryItem(item)) {
        if (!maskOf(item)) clearPreviewDisplay(li);
        if (id && isPinned(item) && previewType(item) === 0 &&
            S.previewEditor && S.previewEditor.id === id && S.previewEditor.row === li) return;
        closePreviewEditor(li);
        each('.winv-preview-menu-actions', li, function (e) {
          if (e.parentNode) e.parentNode.removeChild(e);
        });
        restorePreviewActionCount(li);
        return;
      }
      showPreviewDisplay(li, id);
      refreshPreviewMenu(li, id, getPreviewLabel(id));
    });
  }

    function clearSearch(input) {
      S.query = '';
      S.focusSearch = false;
      input.value = '';
      if (S.queryObs) S.queryObs('');
      stopSearchDelegation();
      if (typeof input.focus === 'function') input.focus();
      startSearchDelegation(input);
      if (S.runPassSync) S.runPassSync();
      else if (S.pinnedPass) S.pinnedPass();
    }

    var kSearchPlaceholder = 'Search clipboard...';
    function ensureSearchBox(header) {
      var wrap = header.querySelector('.winv-search-wrap');
      if (!config.clipboardSearch) {
        if (wrap && wrap.parentNode) wrap.parentNode.removeChild(wrap);
        stopSearchDelegation();
        S.query = '';
        S.focusSearch = false;
        S.searchInput = null;
        return null;
      }
      var input, clearBtn;
      if (!wrap) {
        wrap = document.createElement('div');
        wrap.className = 'winv-search-wrap';
        input = document.createElement('input');
        input.type = 'text';
        input.className = 'winv-search-input js-exclude-default-focus js-exclude-up-down-focus';
        input.setAttribute('placeholder', kSearchPlaceholder);
        input.setAttribute('aria-label', 'Search clipboard');
        input.setAttribute('autocomplete', 'off');
        input.setAttribute('spellcheck', 'false');
        input.addEventListener('focus', function () {
          wrap.classList.add('winv-search-focused');
          startSearchDelegation(input);
        });
        input.addEventListener('mousedown', function () {
          startSearchDelegation(input);
        });
        input.addEventListener('blur', function () {
          wrap.classList.remove('winv-search-focused');
        });
        input.addEventListener('input', function () {
          var s = window.__winvPanelTweaks;
          if (!s) return;
          s.query = input.value;
          s.focusSearch = false;
          if (s.runPassSync) s.runPassSync();
          else if (s.pinnedPass) s.pinnedPass();
        });
        input.addEventListener('keydown', function (e) {
          var s = window.__winvPanelTweaks;
          if (!s) return;
          // Let Alt+1..9 bubble/capture to the quick-paste handler.
          if (e.altKey) return;
          var kc = e.keyCode || 0;
          if (kc === 13 || e.key === 'Enter') {
            e.preventDefault();
            e.stopPropagation();
            if (s.runPassSync) s.runPassSync();
            if (s.visibleItems && s.visibleItems.length > 0) {
              triggerPaste(s.visibleItems[0]);
            }
            return;
          }
          if (kc === 40 || e.key === 'ArrowDown' || e.key === 'Down') {
            e.preventDefault();
            e.stopPropagation();
            s.focusSearch = false;
            if (s.runPassSync) s.runPassSync();
            if (s.visibleItems && s.visibleItems.length > 0 && typeof s.visibleItems[0].focus === 'function') {
              s.visibleItems[0].focus();
            }
            return;
          }
          if (kc === 27 || e.key === 'Escape' || e.key === 'Esc') return;
          // Keep typing keys inside the input so the page doesn't intercept Space, letters, etc.
          if (!e.ctrlKey && !e.metaKey) {
            e.stopPropagation();
          }
        });
        clearBtn = document.createElement('button');
        clearBtn.type = 'button';
        clearBtn.className = 'winv-search-clear js-exclude-default-focus js-exclude-up-down-focus';
        clearBtn.setAttribute('aria-label', 'Clear filter');
        clearBtn.setAttribute('tabindex', '-1');
        clearBtn.textContent = '\u00D7';
        clearBtn.addEventListener('click', function (e) {
          e.stopPropagation();
          clearSearch(input);
        });
        wrap.appendChild(input);
        wrap.appendChild(clearBtn);
        var empty = header.querySelector('.winv-pinned-empty');
        header.insertBefore(wrap, empty || null);
      } else {
        input = wrap.querySelector('.winv-search-input');
        clearBtn = wrap.querySelector('.winv-search-clear');
      }
      if (input && input.value !== S.query) {
        input.value = S.query;
      }
      if (clearBtn) {
        clearBtn.style.display = S.query ? '' : 'none';
      }
      S.searchInput = input;
      return input;
    }

    function updateHeader(header, evl) {
      if (header.classList.contains('winv-pinned-mode') !== !!S.pinnedOnly) header.classList.toggle('winv-pinned-mode');

      var action = header.querySelector('.winv-pinned-action');
      if (action && !config.pinnedButton) {
        action.parentNode.removeChild(action);
        action = null;
      } else if (!action && config.pinnedButton) {
        action = document.createElement('div');
        action.className = 'category-header-action winv-pinned-action';
        var button = document.createElement('button');
        button.className = 'category-header-action-content js-exclude-default-focus js-exclude-up-down-focus';
        button.setAttribute('tabindex', '0');
        button.setAttribute('data-custom-tabindex', '3');
        var text = document.createElement('div');
        text.className = 'category-header-action-content-text';
        text.textContent = 'Pinned';
        button.appendChild(text);
        button.addEventListener('click', function (e) {
          e.stopPropagation();
          var s = window.__winvPanelTweaks;
          if (s) {
            s.focusSearch = false;
            s.pinnedOnly = !s.pinnedOnly;
            if (s.runPassSync) s.runPassSync();
            else if (s.pinnedPass) s.pinnedPass();
          }
        });
        action.appendChild(button);
        // Right after the header text, outside the page's Knockout blocks.
        var label = header.querySelector('.category-header-text');
        header.insertBefore(action, label ? label.nextSibling : header.firstChild);
      }
      if (action) {
        var b = action.firstChild;
        if (b.classList.contains('winv-pinned-on') !== !!S.pinnedOnly) b.classList.toggle('winv-pinned-on');
        if (b.getAttribute('aria-pressed') !== String(!!S.pinnedOnly)) b.setAttribute('aria-pressed', String(!!S.pinnedOnly));
      }

      return ensureSearchBox(header);
    }

    function updateEmptyState(header, evl, visibleCount) {
      var empty = header.querySelector('.winv-pinned-empty');
      var hasAnyPinned = (ko.unwrap(evl.items) || []).some(isPinned);
      var msg = '';
      if (S.pinnedOnly && !hasAnyPinned) {
        msg = 'No pinned items';
      } else if (config.clipboardSearch && S.query && visibleCount === 0) {
        msg = 'No matching items';
      }
      if (msg) {
        if (!empty) {
          empty = document.createElement('div');
          empty.className = 'winv-pinned-empty';
          header.appendChild(empty);
        }
        if (empty.textContent !== msg) empty.textContent = msg;
      } else if (empty && empty.parentNode) {
        empty.parentNode.removeChild(empty);
      }
    }

    var lastHeight = -1, ruler;
    function missingHeight(count, hasRows) {
      // Measure native spacing and scaled minimum text height outside the bound list.
      if (!ruler) {
        ruler = document.createElement('div');
        ruler.className = 'suggestion-ui-floating';
        ruler.style.cssText = 'position:fixed;visibility:hidden;pointer-events:none;left:0;top:0;width:1px;height:0;overflow:hidden';
        ruler.setAttribute('aria-hidden', 'true');
        var card = '<div class="clipboard-history-items-list-item' + (theme && !customLines ? '' : ' winv-text-card') + '">' +
          '<div class="clipboard-history-items-list-item-content"><span class="clipboard-history-items-list-item-text"></span></div></div>';
        ruler.innerHTML = theme ? theme.rulerMarkup(card) :
          '<div class="clipboard-history-items-list" style="display:flex;flex-direction:column">' + card + card + '</div>';
        document.body.appendChild(ruler);
      }
      var first = ruler.firstChild.firstChild.getBoundingClientRect();
      var step = ruler.firstChild.lastChild.getBoundingClientRect().top - first.top;
      return hasRows ? count * step : first.height + (count - 1) * step;
    }
    // True while another view's items show, such as Emoji. Between views and
    // while the panel closes nothing shows.
    function otherViewShown() {
      return Array.prototype.some.call(document.querySelectorAll('.expanded-view-content .expanded-view-list-item'), isElementVisible);
    }
    function fitPanel(header, rows) {
      if (!labelsEnabled) return;
      var height = 0, parts = '';
      if (config.maxItems && isElementVisible(header)) {
        var count = Math.min(rows.length, config.maxItems);
        var anchor = count ? rows[count - 1] : header;
        var bottom = anchor.getBoundingClientRect().bottom, last = bottom, missing = 0, hints = 0, scrolled = 0, below = 0;
        // Clips stand side by side in a theme's grid.
        var short = theme ? theme.linesOf(Math.max(config.minItems, count)) - theme.linesOf(count) : config.minItems - count;
        if (short > 0) bottom += missing = missingHeight(short, count > 0);
        // A theme's key hints cover the bottom of the list.
        if (theme) bottom += hints = theme.reserved();
        // Account for scrolling, space below the viewport and the title row,
        // which Windows keeps above the page.
        var viewport = anchor.parentNode;
        while (viewport && viewport !== document.body && !viewport.classList.contains('expanded-view-content')) {
          viewport = viewport.parentNode;
        }
        if (viewport && viewport !== document.body) {
          scrolled = viewport.scrollTop;
          // Less than a pixel is only Windows rounding the page's height. Adding
          // it would ask for one pixel more and one less in turn, without end.
          below = window.innerHeight - viewport.getBoundingClientRect().bottom;
          if (below < 1) below = 0;
          bottom += scrolled + below;
        }
        // An open label editor of a theme can need a higher panel than one clip.
        if (theme) bottom = Math.max(bottom, theme.editorRoom());
        height = Math.min(2147483647, Math.ceil(32 + bottom));
        var n = function (v) { return String(Math.round(v * 10) / 10); };
        // Only sizes, for the native log.
        parts = 'title 32 rows ' + count + ' end ' + n(last) + ' missing ' + n(missing) + ' hints ' + n(hints) +
          ' scroll ' + n(scrolled) + ' below ' + n(below) + ' page ' + n(window.innerHeight);
      } else if (config.maxItems && !otherViewShown()) {
        // Keep the clipboard's height, so the panel opens at it again.
        return;
      }
      if (height === lastHeight) return;
      lastHeight = height;
      notifyPreviewStore('height', '', parts, height);
    }
    if (config.maxItems) {
      window.addEventListener('resize', schedule);
      S.subs.push({ dispose: function () {
        window.removeEventListener('resize', schedule);
        if (ruler && ruler.parentNode) ruler.parentNode.removeChild(ruler);
      } });
    }

    function isEmptyHistory(view) {
      var message = view && ko.unwrap(view.messageViewModel);
      return view && view.config && ko.unwrap(view.config.datasource) === 7 &&
        message && ko.unwrap(message.resultStatus) === 2;
    }

    // Restyles the clipboard area as the chosen theme: a search bar with a
    // menu, All and Pinned tabs, one typed row per clip and Alt shortcut chips.
    // Native rows stay in place, so Knockout keeps their order for paste,
    // pinning and deletion, including while a search hides some of them.
    function installTheme() {
      var name = config.theme;
      // Each theme's look. light and dark hold its colors; sel is the selected
      // row and onAccent the text on the accent. A theme without light colors
      // stays dark. row is the height of a one-line row and font the text size; mark, gap and
      // margin the width of the type mark, the space after it and the list's
      // side margin; end the row end kept for the Alt label and act where the
      // hover actions end; radius the corners. thumbs shows images as thumbnails
      // as tall as the row. hints holds the key hints under the list; without
      // them a blank band ends it. kinds replaces some type icons. fade fades the
      // list in. pop moves a clip's menu in and out: its time in ms, where it starts
      // from in x and y and its opacity there; a theme without it moves nothing,
      // also when a clip is deleted. codes replaces the icons with a three-letter code per kind of
      // clip. frame draws a square double line around the whole panel, title row
      // included, and is the space it takes, in pixels at any panel scale,
      // because the title row does not scale. title is what that row shows: its
      // style, its text over the clipboard and over Windows' other tabs, and a
      // cursor while search has none. inset is how far its texts, Windows' tabs
      // and the header's texts stand from the list's sides. pad is the space at
      // both ends of a row, 10 unless given. imageRow is the height of an image
      // row that is higher than the others. grid lays the clips out as cards in
      // two columns: row is then the height of a card, image that of a card with
      // an image, gap the space between cards and edge a card's border. hover and
      // press are the accent's shades on Windows' own controls in a theme with
      // light colors only. A theme that is not listed keeps the native panel.
      var presets = {
        command: {
          light: {bg:'#f4f5fb',card:'#ffffff',ink:'#1b1e2b',muted:'#5d6380',line:'#dfe2ee',sel:'#e5e8f8',accent:'#4f5bd5',onAccent:'#ffffff'},
          dark: {bg:'#151926',card:'#1d2233',ink:'#eceef8',muted:'#9aa1bd',line:'#262b3b',sel:'#2a3047',accent:'#a5b4fc',onAccent:'#111111'},
          row: 48, font: 14, mark: 24, gap: 10, margin: 16, inset: 26, end: 58, act: 54, radius: 6, menuRow: 34, thumbs: true, fade: true, pop: [140, 0, -4, 0],
          title: { style:'caps', text:'Clipboard', other:'Emoji and more' },
          hints: '<span><kbd>↑</kbd><kbd>↓</kbd> Navigate</span><span><kbd>Enter</kbd> Paste</span><span><kbd>Esc</kbd> Close</span>'
        },
        // The concept is a light panel, so Compact is light in Windows' dark mode too.
        compact: {
          light: {bg:'#e6effc',card:'#f1f6fe',ink:'#0c0f14',muted:'#4f5969',line:'#cad4e5',sel:'#c4dcfb',accent:'#0060e8',onAccent:'#ffffff',hover:'#0056d0',press:'#004bb5'},
          row: 26, font: 13, mark: 24, gap: 12, margin: 8, inset: 22, end: 52, act: 48, radius: 6, menuRow: 28, pop: [90, 0, -2, 0],
          kinds: { cmd:'>_', hex:0xEF3C, note:0xE90A, txt:0xF000, file:0xF000 },
          placeholder: 'Search clipboard',
          title: { style:'plain', text:'Clipboard', other:'Emoji and more' }
        },
        // One phosphor green on near-black, also in Windows' light mode.
        terminal: {
          dark: {bg:'#010f0b',card:'#010f0b',ink:'#58f985',muted:'#37b863',line:'#58f985',sel:'#58f985',accent:'#58f985',onAccent:'#010f0b'},
          row: 38, font: 14, mark: 26, gap: 16, margin: 3, inset: 13, end: 58, act: 54, radius: 0, menuRow: 34, frame: 9,
          codes: { img:'IMG', url:'URL', pin:'PIN', cmd:'CMD', hex:'HEX', mail:'TXT', file:'FIL', note:'TXT', txt:'TXT' },
          hints: '<span>Enter Paste</span><span>Esc Close</span>',
          placeholder: 'Search clipboard\u2588',
          title: { style:'frame', text:'C:\\> clipboard', other:'C:\\>', cursor:true }
        },
        // White on true black in both Windows modes. No rules: the selected row
        // is a solid white block.
        oled: {
          dark: {bg:'#000000',card:'#000000',ink:'#ffffff',muted:'#a3a3a3',line:'#4a4a4a',sel:'#ffffff',accent:'#ffffff',onAccent:'#000000'},
          row: 42, imageRow: 56, font: 15, mark: 24, gap: 16, margin: 8, inset: 26, end: 66, act: 62, pad: 18, radius: 12, menuRow: 36, thumbs: true, pop: [110, 0, 0, 0],
          kinds: { cmd:0xE756, note:0xE70B, txt:0xE8A4, pin:0xE718 },
          placeholder: 'Search clipboard',
          title: { style:'plain', text:'Clipboard', other:'Emoji and more' }
        },
        // Cards on warm paper, light in both Windows modes, as the concept is.
        paper: {
          light: {bg:'#f8f0e7',card:'#fffdf9',ink:'#2b2118',muted:'#6b5a4b',line:'#dfd1c1',sel:'#f1e2d2',accent:'#c4501b',onAccent:'#ffffff',hover:'#ad4415',press:'#963a10'},
          row: 74, font: 14, mark: 22, gap: 10, margin: 12, inset: 22, end: 12, act: 5, radius: 8, menuRow: 34, thumbs: true, pop: [150, 0, 6, 0],
          grid: { gap: 8, image: 92, edge: 0, beside: [50, 31, 18] },
          kinds: { cmd:'1', note:0xE70B, pin:0xE718 },
          placeholder: 'Search clipboard',
          title: { style:'plain', text:'Clipboard', other:'Emoji and more' }
        },
        // Flat colors, thick black borders and hard shadows, light in both modes.
        neo: {
          light: {bg:'#fdf6ea',card:'#ffffff',ink:'#111111',muted:'#4a4a4a',line:'#111111',sel:'#ffe600',accent:'#111111',onAccent:'#ffffff',hover:'#333333',press:'#000000'},
          row: 76, font: 14, mark: 22, gap: 8, margin: 14, inset: 22, end: 8, act: 6, radius: 0, menuRow: 34, thumbs: true, pop: [90, -4, -4, 1],
          grid: { gap: 11, image: 106, edge: 2, beside: [58, 35, 15] },
          kinds: { cmd:'>_', note:0xE70B, pin:0xE718 },
          placeholder: 'Search clipboard',
          title: { style:'caps', text:'Clipboard', other:'Emoji and more' }
        }
      };
      var preset = presets[name];
      if (!preset) return null;
      var grid = preset.grid, pad = preset.pad || 10, columns = 1;
      // Segoe Fluent Icons code points for each kind of clip.
      var kinds = preset.codes || Object.assign({ img:0xE91B, url:0xE71B, pin:0xE8EC, cmd:'</>', hex:0xE790, mail:0xE715, file:0xE7C3, note:0xE8E4, txt:0xE8E4 }, preset.kinds);
      // Commands and links read like ordinary text, so a clip needs more than a
      // first word that names a tool: a prompt, a name that is no word, one of
      // the tool's own subcommands, or something that looks like an argument.
      var isCommand = (function () {
        var plain = /^(sudo|npx|pwsh|kubectl|winget|choco|ssh|scp|grep|mkdir|rmdir|chmod|chown|ls|cp|mv|rm|cls|ipconfig|apt|apt-get|brew|pip3?|python3|pnpm|cmake|wget)(\s|$)/;
        var tools = /^(git|npm|yarn|cargo|go|dotnet|docker|scoop|make|gh|node|python|py|deno|bun)\s+(add|apply|bisect|blame|branch|build|checkout|cherry-pick|clean|clone|commit|compose|config|diff|exec|fetch|fmt|images|init|install|log|logs|merge|mod|pr|publish|ps|pull|push|rebase|remote|remove|repo|reset|restore|revert|run|show|stash|stats|status|switch|tag|test|uninstall|update|upgrade|vet)(\s|$)/;
        var words = /^(git|npm|yarn|cargo|go|dotnet|docker|scoop|make|gh|node|python|py|deno|bun|cd|dir|cat|curl|powershell|cmd|echo|del|code|start|set|export|type|touch)\s+(.+)$/;
        // An option, a path, a file name, an assignment, a pipe or a variable.
        var argument = /(^|\s)(--?[a-z?]|\/[a-z?](\s|$)|\.{1,2}([\/\\]|$)|~|["'$%&|<>])|[\w.-][\/\\][\w.-]|[a-z]:\\|\w\.[a-z]\w{0,4}(\s|$)|^\w+=\S/i;
        return function (text) {
          if (/^(\$|>|PS [^\n>]*>)\s+[a-z.\/~]\S*/i.test(text) || /^#!\//.test(text)) return true;
          var line = text.split('\n')[0], call = words.exec(line);
          return plain.test(line) || tools.test(line) || !!call && argument.test(call[2]) || /^cd \S+$/.test(text);
        };
      })();
      // Without a scheme or www. only a well-known ending makes a link, so file
      // names such as notes.txt stay text.
      var linkPattern = /^((https?:\/\/|www\.)\S+|([a-z0-9-]+\.)+(com|org|net|edu|gov|io|dev|app|ai|co|me|info|biz|cloud|site|online|tech|store|shop|blog|xyz|gg|tv|to|vn|uk|de|fr|jp|cn|eu|us|ca|au|nl|ch|se|no|es|it|in|br|kr)(:\d+)?([\/?#]\S*)?)$/i;
      var iconFont = '"Segoe Fluent Icons","Segoe MDL2 Assets",sans-serif';
      var header, listNode, rows = [];
      var style = document.createElement('style');
      var all = document.createElement('button'), footer = document.createElement('div'), footerBase = 0;
      var disposed = false, active = false, contrast = false, painted = '', surface = null, waiting = 0, overdue = false;
      style.id = 'winv-theme-style';
      document.head.appendChild(style);
      registerPreviewControl(all);
      all.type = 'button';
      all.onkeydown = activate;
      all.className = 'category-header-action-content winv-theme-all js-exclude-default-focus js-exclude-up-down-focus';
      all.textContent = 'All';
      all.onclick = function (e) {
        stopPreviewEvent(e);
        if (!S.pinnedOnly) return;
        S.focusSearch = false;
        S.pinnedOnly = false;
        if (S.runPassSync) S.runPassSync();
      };
      footer.className = 'winv-theme-footer';
      footer.setAttribute('aria-hidden', 'true');
      footer.innerHTML = preset.hints || '';

      function activate(e) {
        if (e.key === 'Enter' || e.key === ' ' || e.key === 'Spacebar') {
          e.preventDefault(); stopPreviewEvent(e); consumeKeyRelease(e.key); e.target.click();
        }
      }
      function flag(el, name, on) {
        if (el && el.classList.contains(name) !== !!on) el.classList.toggle(name);
      }
      function attr(el, name, value) {
        if (!el) return;
        if (value == null) { if (el.hasAttribute(name)) el.removeAttribute(name); }
        else if (el.getAttribute(name) !== value) el.setAttribute(name, value);
      }
      function remove(node) { if (node && node.parentNode) node.parentNode.removeChild(node); }

      // The WCAG relative luminance of a #rrggbb color.
      function luminance(hex) {
        return [1, 3, 5].map(function (i) {
          var v = parseInt(hex.substr(i, 2), 16) / 255;
          return v <= .03928 ? v / 12.92 : Math.pow((v + .055) / 1.055, 2.4);
        }).reduce(function (sum, v, i) { return sum + v * [.2126, .7152, .0722][i]; }, 0);
      }
      // A clip's color for an icon on the panel: moved toward the text color
      // until it reaches 3:1, also on the selected row, so a pale eyedropper
      // still shows on a pale panel and keeps as much of its color as it can.
      function iconColor(hex, c) {
        function mix(t) {
          return '#' + [1, 3, 5].map(function (i) {
            var v = parseInt(hex.substr(i, 2), 16), w = parseInt(c.ink.substr(i, 2), 16);
            return ('0' + Math.round(v + (w - v) * t).toString(16)).slice(-2);
          }).join('');
        }
        var color = hex, shows = function (back) {
          var l = luminance(color) + .05, b = luminance(back) + .05;
          return Math.max(l, b) / Math.min(l, b) >= 3.05;
        };
        for (var t = 0; t <= 50; t++) {
          color = mix(t / 50);
          if (shows(c.bg) && shows(c.sel)) break;
        }
        return color;
      }
      function translucent(color, amount) {
        var m = /^#([0-9a-f]{2})([0-9a-f]{2})([0-9a-f]{2})$/i.exec(color);
        return m ? 'rgba(' + parseInt(m[1],16) + ',' + parseInt(m[2],16) + ',' + parseInt(m[3],16) + ',' + amount + ')' : color;
      }
      function colors() {
        return preset.light && (config.lightTheme || !preset.dark) ? preset.light : preset.dark;
      }
      function highContrast() {
        return !!(window.matchMedia && window.matchMedia('(-ms-high-contrast:active)').matches);
      }
      // Windows' own content, as on Emoji, GIF and Symbols, takes every color
      // from variables on the page's root that follow Windows' mode. A theme
      // with one light look sets them all, so nothing dark is left on it.
      function windowsColors(c) {
        var edge = translucent(c.muted, .45), hover = translucent(c.accent, .1), pressed = translucent(c.accent, .18), none = 'transparent';
        var values = {
          'foreground-primary-rest-color': c.ink, 'foreground-primary-pressed-color': c.muted,
          'foreground-secondary-rest-color': c.muted, 'foreground-secondary-hover-color': c.ink,
          'foreground-secondary-pressed-color': c.muted, 'foreground-secondary-disabled-color': translucent(c.ink, .4),
          'caption-foreground-color': c.muted, 'collapsed-view-foreground-rest-color': c.ink,
          'system-accent-color': c.accent, 'system-accent-secondary-color': c.press, 'text-on-accent-color': c.onAccent,
          'fill-accent-hover': c.hover, 'fill-accent-pressed': c.press,
          'default-button-rest': c.card, 'default-button-hover': '#ffffff', 'default-button-pressed': c.sel,
          'transparent-button-hover': hover, 'transparent-button-pressed': pressed,
          'input-button-hover': hover, 'input-button-pressed': pressed,
          'input-button-fill-color-default': c.card, 'input-button-fill-color-hover': '#ffffff', 'input-button-fill-color-pressed': c.sel,
          'input-stroke-color-default': c.line, 'input-stroke-color-secondary': edge, 'input-acrylic-background-modifier-color': none,
          'inner-border-hover-color': edge, 'inner-border-selected-hover-color': c.card,
          'history-card-item-background': c.card, 'history-card-item-content-floating-background': c.card,
          'history-card-item-action-background': c.card, 'history-card-item-action-floating-background': c.card,
          'history-card-item-action-separator': c.line, 'history-card-item-border-color': c.line,
          'inline-message-card-background': c.card, 'inline-message-card-border-color': c.line,
          'sticky-footer-background': c.card, 'flyout-action-menu-border-color': c.line,
          'tooltip-background-color': '#ffffff', 'tooltip-border-color': c.line,
          'scrollbar-background-color': c.card, 'scrollbar-foreground-color-rest': c.muted,
          'scrollbar-foreground-color-hover': c.ink, 'scrollbar-foreground-color-pressed': c.ink,
          'search-box-background': c.card, 'search-box-border': edge, 'search-box-border-underline-rest': c.muted,
          'search-box-placeholder': c.muted, 'skintonepicker-color-swatch-border-color': edge
        };
        return Object.keys(values).map(function (name) { return '--' + name + ':' + values[name]; }).join(';');
      }

      function pinAction(row) {
        var found = null;
        if (row) each('.clipboard-history-items-list-item-actions-primary-view .clipboard-history-items-list-item-action', row, function (a) {
          var data = ko.dataFor(a);
          if (data && (data.id === 2 || data.id === 3)) found = a;
        });
        return found;
      }
      // A clip's "..." opens Windows' own action list for it. Themes show that
      // list as a popup beside the row instead of sliding it into the row, so
      // the clips, their scroll position and their shortcut numbers stay put.
      // The actions stay Windows' own; the menu only adds Pin or Unpin.
      var kMenu = '.clipboard-history-items-list-item-actions-secondary-view';
      // The classes Windows animates rows with.
      var kSlide = '.clipboard-history-items-list-item-slide-', kRemoved = '.clipboard-history-items-list-item-remove-item-target-item',
        kSubsequent = '.clipboard-history-items-list-item-remove-item-move-up-subsequent-item',
        kCleared = '.clipboard-history-items-list-item-clear-all-items', kShifted = kCleared + '-shift-not-cleared';
      // Where the clips that stay will stand once these are gone, for the animation
      // of a deletion. Measured with them out of the flow, before the next frame.
      var leaving = [];
      function planMoves(gone) {
        if (!listNode || listNode.querySelector(kRemoved + ',' + kCleared)) return;
        var scrolled = [], stay = rows.filter(function (row) { return gone.indexOf(row) < 0; });
        for (var n = listNode.parentNode; n && n.nodeType === 1; n = n.parentNode) if (n.scrollTop) scrolled.push([n, n.scrollTop]);
        function places() {
          var from = listNode.getBoundingClientRect();
          return stay.map(function (row) { var r = row.getBoundingClientRect(); return [r.left - from.left, r.top - from.top]; });
        }
        var before = places();
        gone.forEach(function (row) { row.style.setProperty('position', 'absolute', 'important'); });
        if (grid) widen(stay);
        var after = places();
        gone.forEach(function (row) { row.style.removeProperty('position'); });
        if (grid) widen(rows);
        scrolled.forEach(function (one) { one[0].scrollTop = one[1]; });
        stay.forEach(function (row, i) {
          row.style.setProperty('--winv-move-x', after[i][0] - before[i][0] + 'px');
          row.style.setProperty('--winv-move-y', after[i][1] - before[i][1] + 'px');
        });
      }
      // Windows takes its classes off the rows half a second after a clip is gone.
      // The next deletion can start before that: its rows would then have the old
      // classes, which start no animation, and lose them in the middle of the new
      // one. Windows waits two seconds for an animation that never ends. So the rows
      // move by marks of their own, set as a deletion starts and gone with the clip.
      function startMoves() {
        if (disposed || !listNode) return;
        function mark(way, selector) {
          each(selector, listNode, function (row) {
            attr(row, 'data-winv-moving', way);
            if ((way === 'away' || way === 'clear') && leaving.indexOf(row) < 0) leaving.push(row);
          });
        }
        var starts = false;
        each(kRemoved, listNode, function (row) { starts = starts || leaving.indexOf(row) < 0; });
        if (starts) { mark('up', kSubsequent); mark('away', kRemoved); }
        // The pinned clips move after the others have left.
        if (listNode.querySelector(kCleared)) { mark('clear', kCleared); mark('shift', kShifted); }
      }
      function settleMoves() {
        if (!leaving.some(function (row) { return !document.documentElement.contains(row); })) return;
        leaving = [];
        if (listNode) each('[data-winv-moving]', listNode, function (row) { attr(row, 'data-winv-moving', null); });
      }
      var moveWatch = new MutationObserver(startMoves);
      function moreAction(row) {
        var found = null, pin = pinAction(row);
        if (row) each('.clipboard-history-items-list-item-actions-primary-view>li', row, function (li) {
          var a = li.classList.contains('clipboard-history-items-list-item-action') ? li : li.querySelector('button,.clipboard-history-items-list-item-action');
          if (!found && a && a !== pin) found = a;
        });
        return found;
      }
      function openMenus() {
        var open = [];
        rows.forEach(function (row) { var m = row.querySelector(kMenu); if (m) open.push(m); });
        return open;
      }
      function closeItemMenu(row, refocus) {
        var item = ko.dataFor(row);
        if (S.previewEditor && S.previewEditor.row === row) { dropDraft(S.previewEditor.id); S.previewEditor.close(); }
        if (item && typeof item.hideSecondaryViewAsync === 'function') {
          try { Promise.resolve(item.hideSecondaryViewAsync()).catch(function () {}); } catch (e) {}
        }
        if (refocus) row.focus();
      }
      function unplace(menu) {
        ['left','top','width','height','max-height','min-width','max-width'].forEach(function (n) { menu.style.removeProperty(n); });
        attr(menu, 'data-winv-place', null);
        flag(menu, 'winv-theme-tight', false); menu.__winvTightFor = null; menu.__winvSizedFor = null; menu.__winvRoom = 0;
        each('.winv-theme-pin-cell', menu, function (c) { remove(c); });
        // The save message goes back under the editor's buttons.
        each('.winv-preview-editor-buttons>.winv-preview-save-error', menu, function (e) { e.parentNode.parentNode.appendChild(e); });
        each('.clipboard-history-items-list-item-action', menu, function (a) { attr(a, 'data-winv-label', null); attr(a, 'data-winv-danger', null); });
      }
      function pinCell(row, menu) {
        var pin = pinAction(row), cell = menu.querySelector('.winv-theme-pin-cell');
        if (!pin) { remove(cell); return; }
        var item = ko.dataFor(row), pinned = item && ko.isObservable(item.isPinned) && item.isPinned.peek();
        if (!cell) {
          cell = document.createElement('li');
          cell.className = 'clipboard-history-items-list-item-action winv-theme-pin-cell';
          cell.setAttribute('role', 'cell'); cell.tabIndex = -1;
          cell.innerHTML = '<span class="clipboard-history-items-list-item-action-icon"></span>';
          registerPreviewControl(cell);
          cell.onclick = function (e) {
            stopPreviewEvent(e);
            var action = pinAction(row);
            closeItemMenu(row, true);
            if (action) action.click();
          };
          cell.onkeydown = activate;
          menu.appendChild(cell);
        }
        var text = pinned ? 'Unpin' : 'Pin', glyph = String.fromCharCode(pinned ? 0xE77A : 0xE718);
        if (cell.firstChild.textContent !== glyph) cell.firstChild.textContent = glyph;
        attr(cell, 'aria-label', text);
      }
      // Places each open menu under the row's end, or above the row near the
      // bottom. It is hidden until placed, so it never jumps.
      function scrollerOf() { return listNode && listNode.closest && listNode.closest('.expanded-view-content'); }
      // The visible part of the list, above the key hints. Popups stay inside
      // it and scroll when they are taller, as in a panel fitted to one clip.
      // They may cover a blank band; rows may not end under it. The room a label
      // editor asked for is its own, although the hints' area starts above it.
      function viewBounds(forRow) {
        var covered = !footer.parentNode || !(preset.hints || forRow) ? 0 : roomOf() ? footerBase : footer.offsetHeight;
        var top = 0, bottom = window.innerHeight - covered, scroller = scrollerOf();
        if (scroller) {
          var v = scroller.getBoundingClientRect();
          top = Math.max(top, v.top); bottom = Math.min(bottom, v.bottom);
        }
        return { top: top, bottom: Math.max(top, bottom) };
      }
      // Windows' arrow keys move focus to the next row that shows anywhere in
      // the list, also under the key hints or the sticky header, and scroll
      // only when it is out of the list. Such a row is scrolled clear of both.
      function revealRow(row) {
        var scroller = scrollerOf(), view = viewBounds(true), host = header && header.parentNode;
        // A row with its menu or label editor open keeps its place (see placeMenus).
        if (!scroller || row.querySelector(kMenu)) return;
        if (host && host.classList.contains('winv-theme-header-host')) view.top = Math.max(view.top, host.getBoundingClientRect().bottom);
        var r = row.getBoundingClientRect(), below = Math.floor(r.top - view.top);
        // A row taller than the list shows its top. Not while a mouse button is
        // down on it, or the click would end on something else.
        if (r.height > view.bottom - view.top) { if (below < 0 || !pressed) scroller.scrollTop += below; }
        else if (r.bottom > view.bottom + 0.5) scroller.scrollTop += Math.ceil(r.bottom - view.bottom);
        else if (r.top < view.top - 0.5) scroller.scrollTop -= Math.ceil(view.top - r.top);
      }
      var pressed = false;
      function press(e) { pressed = e.type === 'mousedown'; }
      // Keyboard focus inside a scrolling popup is kept in view.
      function revealFocus(e) {
        rows.forEach(function (row) {
          var bar = row.querySelector('.clipboard-history-items-list-item-actions-primary-view');
          attr(row, 'data-winv-held', bar && bar.contains(e.target) ? '' : null);
        });
        if (rows.indexOf(e.target) >= 0) {
          var row = e.target;
          revealRow(row);
          // Page Up and Page Down scroll right after they focus the row.
          Promise.resolve().then(function () { if (!disposed && document.activeElement === row) revealRow(row); });
          return;
        }
        var t = e.target, box = t && t.closest && t.closest('.winv-preview-editor-buttons,' + kMenu + '[data-winv-place]');
        if (!box || box === t) return;
        // The label editor's popup keeps its field in place (see placeMenus).
        if (box.parentNode && box.parentNode.classList && box.parentNode.classList.contains('winv-preview-editing')) return;
        var b = box.getBoundingClientRect(), r = t.getBoundingClientRect();
        if (r.bottom > b.bottom) box.scrollTop += Math.ceil(r.bottom - b.bottom) + 2;
        else if (r.top < b.top) box.scrollTop -= Math.ceil(b.top - r.top) + 2;
      }
      function placeMenus() {
        var box = panelBox(), gap = 4, view = viewBounds(), top0 = view.top, bottom0 = view.bottom;
        rows.forEach(function (row) { if (!row.querySelector(kMenu)) flag(row, 'winv-theme-acting', false); });
        openMenus().forEach(function (menu) {
          var row = menu.parentNode;
          flag(row, 'winv-theme-acting', true);
          pinCell(row, menu);
          each('.clipboard-history-items-list-item-action', menu, function (a) {
            var t = a.querySelector('.clipboard-history-items-list-item-action-textlabel');
            var label = (t && t.textContent) || a.getAttribute('aria-label') || a.getAttribute('data-tooltip') || '';
            attr(a, 'data-winv-label', label.replace(/^\s+|\s+$/g, ''));
            var icon = a.querySelector('.clipboard-history-items-list-item-action-icon');
            attr(a, 'data-winv-danger', icon && icon.textContent.indexOf('\uE74D') >= 0 ? '' : null);
          });
          var fresh = menu.getAttribute('data-winv-place') !== 'pop';
          attr(menu, 'data-winv-place', 'pop');
          var s = menu.style, a = row.getBoundingClientRect();
          s.maxHeight = Math.max(40, Math.floor(bottom0 - top0 - 2 * gap)) + 'px';
          // The menu and its label editor are sized in clip units, which a large
          // clip size or a narrow panel can make wider than the panel: they then
          // take the panel's width, and their items shrink or wrap. Measured
          // only when the panel width or the editor changes, because measuring
          // re-wraps the items and resets where the user scrolled them.
          var avail = Math.max(40, Math.floor(box.width - 2 * gap));
          var sized = avail + (row.classList.contains('winv-preview-editing') ? 'e' : '');
          if (menu.__winvSizedFor !== sized) {
            menu.__winvSizedFor = sized;
            ['width','height','min-width','max-width'].forEach(function (n) { s.removeProperty(n); });
            if (menu.offsetWidth > avail) {
              s.setProperty('min-width', '0px', 'important');
              s.setProperty('width', avail + 'px', 'important');
            }
            s.setProperty('max-width', avail + 'px', 'important');
          }
          // The label editor drops its heading and hint when the field and a
          // row of buttons would not fit; decided once per available height,
          // so the field does not move while the editor is open.
          var space = Math.floor(bottom0 - top0 - 2 * gap);
          if (!row.classList.contains('winv-preview-editing')) {
            if (menu.__winvTightFor != null) { menu.__winvTightFor = null; menu.__winvRoom = 0; flag(menu, 'winv-theme-tight', false); s.removeProperty('height'); }
          } else {
            menu.scrollTop = 0;
            // A failed save's message scrolls with the buttons, and the popup
            // keeps the height it opened with, so the message neither moves the
            // field nor takes the buttons' room.
            var region = menu.querySelector('.winv-preview-editor-buttons'), error = menu.querySelector('.winv-preview-save-error');
            if (region && error && error.parentNode !== region) region.appendChild(error);
            if (menu.__winvTightFor !== space || !s.height) {
              menu.__winvTightFor = space;
              // Once it asked for room the editor keeps its short form, so its
              // field stays in place when the panel grows.
              flag(menu, 'winv-theme-tight', !!menu.__winvRoom);
              s.removeProperty('height');
              // Measured as laid out: the buttons' area must hold one whole button.
              var first = region && region.querySelector('button');
              if (first) {
                var m = getComputedStyle(first);
                var need = first.offsetHeight + (parseFloat(m.marginTop) || 0) + (parseFloat(m.marginBottom) || 0);
                var lack = function () { return Math.ceil(Math.max(0, need - region.clientHeight) + Math.max(0, menu.scrollHeight - menu.clientHeight - 1)); };
                if (lack()) flag(menu, 'winv-theme-tight', true);
                // A panel fitted to fewer clips than the editor needs grows while it is open.
                if (config.maxItems && !menu.__winvRoom && lack()) menu.__winvRoom = window.innerHeight + lack();
              }
              s.setProperty('height', menu.offsetHeight + 'px', 'important');
            }
          }
          var w = menu.offsetWidth, h = menu.offsetHeight;
          var rtl = document.body.dir === 'rtl', inset = 6;
          var left = rtl ? a.left + inset : a.right - w - inset;
          left = Math.max(box.left + gap, Math.min(left, box.right - w - gap));
          var top = a.bottom + gap;
          if (top + h > bottom0 - gap) top = a.top - h - gap;
          if (top < top0 + gap) top = menu.__winvRoom ? top0 + gap : Math.max(top0 + gap, bottom0 - h - gap);
          if (menu.__winvRoom) top = Math.min(top, top0 + gap);
          s.left = left + 'px'; s.top = top + 'px';
          // A menu that just opened shows its focused item. Later passes (a
          // scroll, a wheel) keep the position the user scrolled to.
          var focused = document.activeElement;
          if (fresh && focused && focused !== menu && menu.contains(focused)) revealFocus({ target: focused });
          var planned = rows.length + ' ' + listNode.clientWidth;
          if (menu.__winvPlanned !== planned && !row.matches(kSlide + 'out-secondary-view')) { menu.__winvPlanned = planned; planMoves([row]); }
        });
      }
      // Arrow keys move through the open menu, Escape closes it, and Tab
      // stays inside it. Returns true when the key was handled.
      function menuKeys(e, k) {
        var menu = e.target && e.target.closest && e.target.closest(kMenu);
        var row = menu ? menu.parentNode : rows.indexOf(e.target) >= 0 && e.target.querySelector(kMenu) ? e.target : null;
        if (!row || rows.indexOf(row) < 0) return false;
        menu = row.querySelector(kMenu);
        if (k === 27 || e.key === 'Escape' || e.key === 'Esc') {
          e.preventDefault(); e.stopPropagation(); consumeKeyRelease(e.key);
          closeItemMenu(row, true);
          return true;
        }
        if (k < 37 || k > 40 || e.altKey || e.ctrlKey) return false;
        var items = Array.prototype.filter.call(menu.querySelectorAll('.clipboard-history-items-list-item-action'), function (a) {
          return a.parentNode === menu && a.offsetWidth > 0;
        }).sort(function (x, y) {
          var a = x.getBoundingClientRect(), b = y.getBoundingClientRect();
          return a.top - b.top || a.left - b.left;
        });
        if (!items.length) return false;
        var i = items.indexOf(e.target), back = k === 37 || k === 38;
        var next = items[i < 0 ? (back ? items.length - 1 : 0) : (i + (back ? -1 : 1) + items.length) % items.length];
        e.preventDefault(); e.stopPropagation();
        next.focus();
        return true;
      }
      function contextMenu(e) {
        var row = e.target && e.target.closest && e.target.closest(kItemSelector);
        if (!active || rows.indexOf(row) < 0 || isEditable(e.target)) return;
        e.preventDefault();
        if (row.querySelector(kMenu)) return;
        openMenus().forEach(function (m) { closeItemMenu(m.parentNode); });
        var more = moreAction(row);
        if (more) { row.focus(); more.click(); }
      }
      function outsideClick(e) {
        openMenus().forEach(function (menu) {
          var row = menu.parentNode, more = moreAction(row);
          if (menu.contains(e.target) || (more && more.contains(e.target))) return;
          closeItemMenu(row);
        });
      }
      // Windows keeps more about each clip than its rows show: the files that
      // were copied and the file name of an image copied from a page. The
      // page's own bridge reads them, only for the image and no-preview rows
      // shown in the history. Protected and labeled clips, and clips search or
      // Pinned hide, are never read: the check runs again before each read and
      // when each result arrives, and a clip is read once it shows again.
      var meta = {}, metaAsked = {}, metaWanted = {}, metaLoading = false, historyNode = null;
      function masked(id) { return !!getPreviewLabel(id); }
      function filtered(row) { return row.hasAttribute('data-winv-hidden') || row.hasAttribute('data-winv-unpinned'); }
      // The clip must still be in the history, as the same clip, with no label.
      function metaAllowed(key) {
        var row = metaWanted[key];
        if (disposed || !row || !document.documentElement.contains(row) || filtered(row)) return false;
        var data = ko.dataFor(row), id = data ? itemId(data) : '';
        return itemKey(id) === key && !masked(id);
      }
      function forgetMeta(key) { delete meta[key]; delete metaAsked[key]; delete metaWanted[key]; }
      // Drops what is known about clips that left the history or got a label.
      function pruneMeta(present) {
        Object.keys(metaWanted).concat(Object.keys(meta), Object.keys(metaAsked)).forEach(function (key) {
          // The same clip can be in a new row since the last open.
          if (present && present[key] && metaWanted[key]) metaWanted[key] = present[key];
          if (!present || !present[key] || !metaAllowed(key)) forgetMeta(key);
        });
      }
      function itemKey(id) { return String(id == null ? '' : id).replace(/[{}]/g, '').toLowerCase(); }
      function nativeBridge() {
        for (var v = 12; v >= 0; v--) if (window['NativeBridge_' + v]) return window['NativeBridge_' + v];
        return null;
      }
      function count(list) { return list ? (list.size != null ? list.size : list.length) || 0 : 0; }
      function fileOf(url) {
        var m = /\/([^\/?#]+\.(?:png|jpe?g|gif|webp|bmp|svg|avif|tiff?))(?:[?#]|$)/i.exec(String(url || ''));
        if (!m) return '';
        try { return decodeURIComponent(m[1]); } catch (e) { return m[1]; }
      }
      function readMeta(item) {
        var key = itemKey(item && item.id);
        if (!key || meta[key] || item.isDataProtected) return;
        if (!metaAllowed(key)) { forgetMeta(key); return; }
        var m = meta[key] = {}, data = item.data, formats = [];
        try { var f = data.availableFormats; for (var i = 0; i < count(f); i++) formats.push(f[i]); } catch (e) { return; }
        function read(format, call, use) {
          if (formats.indexOf(format) < 0 || meta[key] !== m) return;
          if (!metaAllowed(key)) { forgetMeta(key); return; }
          try {
            call().then(function (value) {
              if (meta[key] !== m) return;
              // A result for a clip that got a label meanwhile is dropped.
              if (!metaAllowed(key)) { forgetMeta(key); return; }
              use(value); schedule();
            }, function () {});
          } catch (e) {}
        }
        read('StorageItems', function () { return data.getStorageItemsAsync(); }, function (files) {
          if (count(files)) { m.file = String(files[0].name); m.files = count(files); }
        });
        read('HTML Format', function () { return data.getHtmlFormatAsync(); }, function (html) {
          var image = /<img[^>]+src="([^"]+)"/i.exec(html);
          m.name = m.name || fileOf(image && image[1]);
        });
        read('UniformResourceLocatorW', function () { return data.getUriAsync(); }, function (uri) {
          var url = uri && (uri.absoluteUri || uri.rawUri);
          m.name = m.name || fileOf(url);
        });
      }
      function loadMeta() {
        var bridge = nativeBridge();
        if (metaLoading || disposed || !bridge || typeof bridge.getClipboardItemsAsync !== 'function') return;
        metaLoading = true;
        try {
          bridge.getClipboardItemsAsync().then(function (items) {
            metaLoading = false;
            if (disposed) return;
            for (var i = 0; i < count(items); i++) readMeta(items[i]);
          }, function () { metaLoading = false; });
        } catch (e) { metaLoading = false; }
      }
      function metaFor(row) {
        var data = ko.dataFor(row), id = data ? itemId(data) : '', key = itemKey(id);
        if (!key) return {};
        if (masked(id) || !row.querySelector('.clipboard-history-items-list-item-imageframe,.clipboard-history-items-list-item-no-preview')) {
          forgetMeta(key);
          return {};
        }
        if (filtered(row)) return meta[key] || {};
        metaWanted[key] = row;
        if (!meta[key] && !metaAsked[key]) { metaAsked[key] = true; loadMeta(); }
        return meta[key] || {};
      }
      function imageSize(row) {
        var img = row && row.querySelector('.clipboard-history-items-list-item-imageframe img');
        return img && img.naturalWidth ? img.naturalWidth + ' × ' + img.naturalHeight : '';
      }
      function classify(row) {
        if (row.querySelector('.winv-preview-label')) return { kind:'pin' };
        var m = metaFor(row);
        var frame = row.querySelector('.clipboard-history-items-list-item-imageframe');
        if (frame) {
          var name = m.name || m.file;
          return { kind:'img', named: !!name, caption: name || imageSize(row) || frame.getAttribute('data-tooltip') || 'Image' };
        }
        if (m.file) return { kind:'file', caption: m.file + (m.files > 1 ? '  +' + (m.files - 1) : '') };
        var node = row.querySelector('.clipboard-history-items-list-item-text');
        var text = node ? node.textContent.replace(/^\s+|\s+$/g, '') : '';
        var hex = /^#([0-9a-f]{6}|[0-9a-f]{3})$/i.exec(text);
        if (hex) {
          var h = hex[1].length === 3 ? hex[1].replace(/(.)/g, '$1$1') : hex[1];
          return { kind:'hex', swatch: preset.kinds && !grid ? iconColor('#' + h, colors()) : '#' + h };
        }
        if (linkPattern.test(text)) return { kind:'url' };
        if (/^[^\s@]+@[^\s@]+\.[a-z]{2,}$/i.test(text)) return { kind:'mail' };
        if (isCommand(text)) return { kind:'cmd', word: /^\S+/.exec(text)[0].length };
        // A short single line reads as a note; longer text stays plain.
        return { kind: text.length <= 40 && text.indexOf('\n') < 0 ? 'note' : 'txt', solid: !/\s/.test(text) };
      }
      function decorate(row) {
        var info = classify(row), data = ko.dataFor(row);
        var content = row.querySelector('.clipboard-history-items-list-item-content');
        var pinned = data && ko.isObservable(data.isPinned) && data.isPinned.peek();
        attr(row, 'data-winv-row', info.kind);
        attr(row, 'data-winv-pinned', pinned ? '' : null);
        // Without thumbnails a named image shows only its type mark; one Windows
        // has no name for shows itself, to tell screenshots apart.
        attr(row, 'data-winv-named', info.named && !preset.thumbs ? '' : null);
        if (info.swatch) {
          if (row.style.getPropertyValue('--winv-swatch') !== info.swatch) row.style.setProperty('--winv-swatch', info.swatch);
        } else if (row.style.getPropertyValue('--winv-swatch')) {
          row.style.removeProperty('--winv-swatch');
        }
        if (grid) {
          // A card filled with the clip's color takes the text that shows on it.
          attr(row, 'data-winv-tone', info.swatch && luminance(info.swatch) < .18 ? 'dark' : null);
          // A path has no space to wrap at, and would break in the middle of a word.
          attr(row, 'data-winv-solid', info.solid ? '' : null);
          if (info.word) row.style.setProperty('--winv-word', info.word + 'ch');
          else row.style.removeProperty('--winv-word');
        }
        var glyph = kinds[preset.codes && pinned ? 'pin' : info.kind];
        attr(content, 'data-winv-glyph', typeof glyph === 'string' ? glyph : String.fromCharCode(glyph));
        attr(content, 'data-winv-caption', info.caption || null);
      }
      // One clip unit in pixels: the panel scale times the clip size.
      function unitOf(row) {
        var image = row.getAttribute('data-winv-row') === 'img', least = parseFloat(getComputedStyle(row).minHeight) || 0;
        if (row.classList.contains('winv-text-card')) return least / (preset.row + 20 * (minLines - 1));
        // Cards in one line of a grid are as high as the highest of them.
        if (grid) return least / (image ? grid.image : preset.row);
        return row.getBoundingClientRect().height / (image && preset.imageRow || preset.row);
      }
      // Cards stand in two columns, or in one in a panel too narrow for the text
      // of two; the clip size does not change that. A maximum of an odd number of
      // clips would show one more beside the last, so that clip takes the whole
      // width. Cards with little room drop the icon beside their text and the
      // word on their Alt label.
      function widen(shown) {
        shown.forEach(function (row, i) { attr(row, 'data-winv-wide', columns === 2 && config.maxItems % 2 && i === config.maxItems - 1 ? '' : null); });
      }
      function fitGrid() {
        var shown = rows.filter(function (row) { return row.offsetHeight; })[0];
        if (!shown) return;
        var unit = unitOf(shown) || 1, panel = unit * 100 / (config.itemScale || 100), width = listNode.clientWidth;
        columns = width / panel >= 300 ? 2 : 1;
        attr(listNode, 'data-winv-columns', String(columns));
        attr(listNode, 'data-winv-narrow', (width - (columns - 1) * grid.gap * panel) / columns / unit < 112 ? '' : null);
        widen(rows);
        rows.forEach(function (row) {
          // The end of a cut command is drawn in the text's own color only.
          var text = row.getAttribute('data-winv-row') === 'cmd' && row.querySelector('.clipboard-history-items-list-item-text');
          attr(row, 'data-winv-cut', text && text.scrollWidth > text.clientWidth ? '' : null);
        });
      }
      // How many rows or lines of cards the first clips take.
      function linesOf(clips) { return Math.ceil(clips / columns); }
      // The last clip beside this one.
      function lineEnd(i) {
        if (!grid) return i;
        var top = rows[i].getBoundingClientRect().top + 1;
        while (i + 1 < rows.length && rows[i + 1].getBoundingClientRect().top < top) i++;
        return i;
      }
      // The text of a clip keeps at least four times its font size, about
      // eight characters, and a hovered or focused clip keeps twice its font
      // size beside its ... and Pin. Rows narrower than that step down (see
      // paint) only as far as the widest decorated row needs. The widths are
      // those paint draws, in units of the clip's own scale. Returns undefined
      // while no row is shown, so a filtered list keeps its step.
      function fitLevel() {
        var rh = preset.row, shown = null;
        for (var i = 0; i < rows.length && !shown; i++) if (rows[i].offsetHeight) shown = rows[i];
        if (!shown) return undefined;
        var k = unitOf(shown) || 1, w = shown.getBoundingClientRect().width / k;
        // The actions' own content, without the padding each step draws.
        var bar = shown.querySelector('.clipboard-history-items-list-item-actions-primary-view');
        var n = bar ? bar.querySelectorAll('.clipboard-history-items-list-item-action').length : 0;
        var current = +(listNode.getAttribute('data-winv-fit') || 0);
        var glyphs = bar ? bar.getBoundingClientRect().width / k - n * (current >= 2 ? 8 : 14) : 0;
        // What a line of text leaves free for them.
        if (bar) listNode.style.setProperty('--winv-actions', Math.ceil(glyphs + n * 14 + 4) + 'px');
        var room = 99;
        for (var level = 0; level < 3; level++) {
          var fits = true;
          rows.forEach(function (row) {
            var img = !!row.querySelector('.clipboard-history-items-list-item-imageframe');
            var index = row.hasAttribute('data-winv-index');
            // Codes keep their letters at every step but the last; a picture
            // beside one shows at the first step only.
            var lead = preset.codes ? (level >= 2 ? 28 : pad + preset.mark + preset.gap) +
              (level === 0 && img && !row.hasAttribute('data-winv-named') ? 56 : 0) :
              (level >= 2 ? 4 : pad) + (img && preset.thumbs ? (level >= 2 ? rh - 4 : (preset.imageRow || rh) * 1.25 + 10) : (level >= 2 ? 20 : preset.mark + preset.gap));
            if (level >= 3) lead = 4;
            // Image and file rows show their caption where the pin mark goes.
            var caption = img || row.getAttribute('data-winv-row') === 'file';
            var end = (index ? [preset.end, 22, 14][level] : level >= 2 ? 4 : pad) + (!caption && !preset.codes && row.hasAttribute('data-winv-pinned') ? (level >= 2 ? 22 : 30) : 0);
            var actions = (index ? [preset.act, 20, 13][level] : level >= 2 ? 2 : 6) + glyphs + n * (level >= 2 ? 8 : 14);
            if (w - lead - end < 4 * preset.font || w - lead - actions < 2 * preset.font) fits = false;
            if (!level && !caption) room = Math.min(room, (w - lead - actions) / preset.font);
          });
          if (fits) break;
        }
        // Several lines of text end before the actions if that leaves them about
        // sixteen characters.
        attr(listNode, 'data-winv-roomy', customLines && maxLines > 1 && room >= 8 ? '' : null);
        return level ? String(level) : null;
      }
      function undecorate(row) {
        attr(row, 'data-winv-held', null); attr(row, 'data-winv-row', null); attr(row, 'data-winv-pinned', null); attr(row, 'data-winv-named', null);
        each(kMenu, row, unplace);
        flag(row, 'winv-theme-acting', false);
        ['data-winv-moving','data-winv-tone','data-winv-wide','data-winv-solid','data-winv-cut'].forEach(function (n) { attr(row, n, null); });
        ['--winv-swatch','--winv-word','--winv-move-x','--winv-move-y'].forEach(function (n) { row.style.removeProperty(n); });
        var content = row.querySelector('.clipboard-history-items-list-item-content');
        ['data-winv-glyph','data-winv-caption'].forEach(function (n) { attr(content, n, null); });
      }

      function paint() {
        contrast = highContrast();
        var c = colors(), light = c === preset.light, only = light && !preset.dark, fade = preset.fade && config.animations, popIn = config.animations && preset.pop;
        var on = 'body.winv-theme-on';
        var list = '.winv-theme-list';
        var normal = list + ' .clipboard-history-items-list-item';
        var rowSel = function (suffix) { return normal + (suffix || ''); };
        var moving = function (way) { return rowSel('[data-winv-moving="' + way + '"]'); };
        var fitAt = function (from, suffix) {
          return [1,2,3].filter(function (l) { return l >= from; }).map(function (l) {
            return list + '[data-winv-fit="' + l + '"] .clipboard-history-items-list-item' + suffix;
          }).join(',');
        };
        var rtlFitAt = function (from, suffix) { return fitAt(from, suffix).split(',').map(function (s) { return 'body[dir=rtl] ' + s; }).join(','); };
        var lit = rowSel(':focus') + ',' + rowSel(':hover');
        var content = normal + ' .clipboard-history-items-list-item-content';
        var text = normal + ' .clipboard-history-items-list-item-text,' + normal + ' .winv-preview-label';
        var actions = normal + ' .clipboard-history-items-list-item-actions-primary-view';
        var action = normal + ' .clipboard-history-items-list-item-action';
        var chip = normal + '[data-winv-index]:after', tall = normal + '.winv-text-card';
        var scale = ' * var(--expanded-view-scale-ratio,1) * var(--debug-text-scale-factor,1))';
        var u = function (n) { return 'calc(' + n + 'px' + scale; };
        // A length plus the room of a row's actions (see fitLevel).
        var past = function (n) { return 'calc((' + n + 'px + var(--winv-actions,64px))' + scale; };
        var r = u(preset.radius);
        // From the panel's edge, inside the theme's frame.
        var side = function (n) { return preset.frame ? 'calc(' + preset.frame + 'px + ' + n + 'px' + scale : u(n); };
        var rowHeight = preset.row;
        var popFrom = popIn && 'opacity:' + popIn[3] + ';transform:translate(' + u(popIn[1]) + ',' + u(popIn[2]) + ')';
        var moveTo = 'transform:translate(var(--winv-move-x,0px),var(--winv-move-y,0px))';
        var pop = on + ' ' + list + ' .clipboard-history-items-list-item ' + kMenu;
        var popHover = translucent(c.accent, light ? .18 : .28);
        var danger = light ? '#c42b1c' : '#ff99a4';
        // The label editor takes its colors from the menu, not from Windows' light or dark mode.
        var editorVars = '--winv-preview-foreground:' + c.ink + ';--winv-preview-field:' + (light ? '#ffffff' : 'rgba(0,0,0,.28)') +
          ';--winv-preview-border:' + (light ? 'rgba(0,0,0,.28)' : 'rgba(255,255,255,.32)') + ';--search-box-border:' + (light ? 'rgba(0,0,0,.28)' : 'rgba(255,255,255,.32)') +
          ';--search-box-placeholder:' + c.muted + ';--input-stroke-color-secondary:transparent;--input-button-fill-color-default:' + (light ? 'rgba(0,0,0,.04)' : 'rgba(255,255,255,.06)') +
          ';--input-button-fill-color-hover:' + popHover + ';--input-button-fill-color-pressed:' + popHover +
          ';--winv-preview-accent:' + c.accent + ';--winv-preview-on-accent:' + c.onAccent + ';';
        var mono = 'Consolas,"Cascadia Mono",monospace';
        var clear = '.winv-theme-header>.category-header-action:not(.winv-pinned-action)', clearButton = clear + ' .category-header-action-content', clearText = clearButton + ' .category-header-action-content-text';
        var css = [
          // Panel surface and the native tokens the tabs and header text use. A
          // theme restyles the panel, not what it offers: Windows' own tabs
          // (Emoji, GIF, Symbols, ...) stay, in the theme's colors, and the
          // "Hide tabs" settings still apply to them.
          only && contrast ? '' : 'body.winv-theme{background:' + c.bg + '!important;color:' + c.ink + ';' + (only ? windowsColors(c) : '--foreground-primary-rest-color:' + c.ink +
            ';--foreground-secondary-rest-color:' + c.muted +
            ';--system-accent-color:' + c.accent + ';--text-on-accent-color:' + c.onAccent) + '}',
          'body.winv-theme .expanded-view-top-container{background:transparent!important;padding-bottom:' + u(22) + '!important}',
          // Windows' tabs sit in 12 units of padding with 14 under them; the
          // theme keeps them as close to its header as to the title row. On the
          // other tabs they stay in the same place and Windows' lists do too.
          on + ' .expanded-view-top-container{padding-bottom:0!important}',
          'body.winv-theme .expanded-view-navigation .navigation-menu-item{padding-top:' + u(8) + '!important;padding-bottom:' + u(8) + '!important}',
          'body.winv-theme .expanded-view-navigation .navigation-menu-item-selected-highlight{top:' + u(5) + '!important}',
          '.winv-theme-header{flex-shrink:0!important;display:grid!important;grid-template-columns:auto auto minmax(0,1fr);align-items:center;justify-content:stretch!important;color:' + c.ink + ';padding:' + u(2) + ' 0 0;margin:0!important;box-sizing:border-box;max-width:100%}',
          '.winv-theme-header.winv-theme-tabs>.category-header-text{display:none}',
          '.winv-theme-header .category-header-text{grid-row:2;grid-column:1 / 3;font-weight:600;line-height:' + u(29) + '}',
          // Search with a magnifier, then a rule under it.
          '.winv-theme-header .winv-search-wrap{grid-row:1;grid-column:1 / 4;min-width:0;margin:0 0 ' + u(13) + ';height:' + u(36) +
            ';padding-left:' + u(34) + ';background:' + c.card + '!important;border:1px solid ' + c.line + '!important;border-radius:' + r +
            ';position:relative;overflow:visible;box-shadow:none}',
          '.winv-theme-header .winv-search-wrap:after{content:"";position:absolute;left:0;right:0;bottom:' + u(-8) + ';height:1px;background:' + c.line + ';pointer-events:none}',
          '.winv-theme-header .winv-search-wrap:before{content:"\\E721";font-family:' + iconFont + ';position:absolute;left:' + u(11) +
            ';top:50%;transform:translateY(-50%);font-size:' + u(15) + ';color:' + c.muted + '}',
          '.winv-theme-header .winv-search-wrap.winv-search-focused{border-color:' + c.accent + '!important}',
          '.winv-theme-header .winv-search-input{font-size:' + u(14) + '}',
          '.winv-theme-header .winv-search-input::-ms-input-placeholder{color:' + c.muted + ';opacity:1}',
          '.winv-theme-header .category-header-text,.winv-theme-header .winv-search-clear,.winv-theme-header .winv-search-input:not(.winv-search-input-hide-text){color:' + c.ink + '!important}',
          '.winv-theme-header:not(.winv-theme-search)>*{grid-row:1!important}',
          // Windows leaves room above and below its header; the tabs sit close to the rows.
          // The list can start between two device pixels; the shadow hides the
          // line of a row that would show above the header there.
          '.winv-theme-header-host{flex-shrink:0!important;position:-webkit-sticky;position:sticky;top:0;z-index:30;background:' + c.bg + ';margin:0 ' + u(16) + ' ' + u(4) + '!important;padding-top:' + u(14) + ';box-shadow:0 -2px 0 ' + c.bg + '}',
          // Without search, All and Pinned are a tab bar on a rule.
          '.winv-theme-header-host.winv-theme-header-plain{padding-top:0;border-bottom:1px solid ' + c.line + ';margin-bottom:' + u(6) + '!important}',
          // All and Pinned tabs with an accent underline.
          '.winv-theme-header>.winv-pinned-action{grid-row:2;grid-column:2;margin:0!important}',
          '.winv-theme-header .winv-theme-all{grid-row:2;grid-column:1}',
          '.winv-theme-header .winv-theme-all,.winv-theme-header .winv-pinned-action .category-header-action-content{background:transparent!important;color:' + c.muted +
            '!important;border:0!important;border-radius:0!important;box-shadow:none!important;padding:' + u(6) + ' ' + u(10) + ' ' + u(7) + '!important;margin:0 ' + u(4) + ' 0 0;font-size:' + u(14) + ';cursor:pointer;min-width:0;position:relative}',
          '.winv-theme-header .winv-theme-all.winv-tab-on,.winv-theme-header .winv-pinned-action .category-header-action-content.winv-pinned-on{color:' + c.ink + '!important;font-weight:600}',
          '.winv-theme-header .winv-theme-all.winv-tab-on:after,.winv-theme-header .winv-pinned-action .category-header-action-content.winv-pinned-on:after{content:"";position:absolute;left:' + u(8) +
            ';right:' + u(8) + ';bottom:0;height:' + u(3) + ';border-radius:' + u(2) + ';background:' + c.accent + '}',
          '.winv-theme-header .winv-pinned-action .category-header-action-content:before{content:"\\E718";display:inline-block;font:' + u(14) + '/1 ' + iconFont + ';margin-right:' + u(7) + ';vertical-align:' + u(-2) + '}',
          '.winv-theme-header .winv-pinned-empty{grid-row:3!important;grid-column:1 / 4;color:' + c.muted + '}',
          // Windows' own Clear all, quieter than the tabs, at the end of their row.
          clear + '{grid-row:2;grid-column:3;justify-self:end;min-width:0;max-width:100%;margin:0!important}',
          clearButton + '{box-sizing:border-box;max-width:100%;position:relative;overflow:hidden;background:transparent!important;color:' + c.muted +
            '!important;border:0!important;border-radius:' + u(4) + '!important;box-shadow:none!important;padding:' + u(6) + ' ' + u(6) + ' ' + u(7) + '!important;margin:0;font-size:' + u(13) + '!important;line-height:' + u(16) + '!important;cursor:pointer}',
          clearButton + ':hover{color:' + c.ink + '!important}',
          clearText + '{min-width:0;overflow:hidden;text-overflow:ellipsis;padding:0!important}',
          // The text stays in place to be measured again.
          '.winv-theme-short' + clearText + '{position:absolute;visibility:hidden}',
          '.winv-theme-short' + clearButton + ':after{content:"\\E74D";font:' + u(14) + '/' + u(16) + ' ' + iconFont + '}',
          // Rows: icon, text, hover actions and the Alt chip.
          // Windows centers the list in two wrappers and sizes it from the
          // panel width; rows take the header's margins instead, so their
          // edges line up with the search field at any width and scale.
          on + ' .expanded-view-content-lists-item,' + on + ' .expanded-view-content-lists-item-font-size-container{justify-content:flex-start!important}',
          on + ' .expanded-view-content-lists-item-font-size-container{flex:1 1 auto!important;min-width:0}',
          list + '{flex:1 1 auto!important;box-sizing:border-box;padding:' + u(4) + ' 0!important;margin:0 ' + side(preset.margin) + '!important;width:auto!important;min-width:0;max-width:none!important;background:transparent}',
          normal + '{box-sizing:border-box;position:relative;background:transparent!important;color:' + c.ink + '!important;border-radius:' + r +
            '!important;margin:0!important;height:' + u(rowHeight) + '!important;min-height:0!important;width:auto!important;min-width:0;box-shadow:none!important;overflow:hidden;outline:none}',
          normal + ':before{display:none!important}',
          content + '{display:flex!important;flex-direction:row;align-items:center;min-width:0;box-sizing:border-box;height:100%;background:transparent!important;border:0!important;box-shadow:none!important;border-radius:inherit!important;padding:0 ' + u(pad) + '!important;color:inherit}',
          content + ':before{content:attr(data-winv-glyph);flex:0 0 auto;width:' + u(preset.mark) + ';margin-right:' + u(preset.gap) + ';text-align:center;font:' + u(16) + '/1 ' + iconFont + ';color:' + c.muted + '}',
          normal + '[data-winv-row="hex"] .clipboard-history-items-list-item-content:before{content:"";height:' + u(20) + ';width:' + u(20) + ';margin-left:' + u(2) + ';margin-right:' + u(12) + ';border-radius:' + u(5) + ';background:var(--winv-swatch)}',
          normal + '[data-winv-row="img"] .clipboard-history-items-list-item-content:before{display:none}',
          text + '{display:block!important;flex:0 1 auto;order:1;min-width:0;height:auto!important;min-height:0!important;max-height:none!important;margin:0!important;white-space:nowrap!important;overflow:hidden;text-overflow:ellipsis;word-break:normal!important;color:inherit!important;' +
            'font-size:' + u(preset.font) + ';line-height:' + u(20) + ';-webkit-line-clamp:none;align-self:center!important}',
          // With automatic limits a theme keeps its one-line row. Any numbers hold
          // as they do in Windows' list: a row reserves the minimum and its text or
          // label wraps up to the maximum, with the same space around it. The marks
          // stay centered on the row.
          customLines ? tall + '{height:auto!important;min-height:' + u(rowHeight + 20 * (minLines - 1)) + '!important}' +
            tall + ' .clipboard-history-items-list-item-content{height:auto!important}' +
            tall + ':not([data-winv-labeled]) .clipboard-history-items-list-item-text,' + tall + ' .winv-preview-label{display:-webkit-box!important;-webkit-box-orient:vertical;-webkit-line-clamp:' + maxLines +
            '!important;max-height:' + u(20 * maxLines) + '!important;margin:' + u((rowHeight - 20) / 2) + ' 0!important;white-space:pre-wrap!important;word-wrap:break-word;overflow-wrap:break-word}' : '',
          // Several lines end before the actions, which would hide the end of each
          // one. A narrow row (see fitLevel) needs that room for the text.
          customLines && maxLines > 1 && !grid ? ['', '[data-winv-index]', '[data-winv-pinned]', '[data-winv-index][data-winv-pinned]'].map(function (state, i) {
            return ['.clipboard-history-items-list-item-text', '.winv-preview-label'].map(function (part, label) {
              // The pin after a pinned clip's text takes 30, unless the theme draws
              // none there: a label may have it as its icon.
              var pin = i > 1 && !preset.codes && !(label && preset.kinds && preset.kinds.pin);
              return list + '[data-winv-roomy] .clipboard-history-items-list-item.winv-text-card' + state + ':not(.winv-preview-editing) .clipboard-history-items-list-item-content ' + part +
                '{margin-right:' + past((i % 2 ? preset.act - preset.end : 6 - pad) - (pin ? 30 : 0)) + '!important}';
            }).join('');
          }).join('') : '',
          // A line of text on the selected row ends with an ellipsis before the
          // actions. It starts where it did, and the pin after it takes no room, so
          // only its end changes. The narrowest rows (see fitLevel) keep theirs.
          grid ? '' : (function () {
            function lit(prefix, index, part) {
              return [':hover', ':focus', '[data-winv-held]'].map(function (state) {
                return 'body:not([dir=rtl]) ' + list + prefix + ' .clipboard-history-items-list-item' + index + state + ':not(.winv-preview-editing)' + (customLines && maxLines > 1 ? ':not(.winv-text-card)' : '') + part;
              }).join(',');
            }
            var box = ' .clipboard-history-items-list-item-content', wide = ':not([data-winv-fit])', tight = '[data-winv-fit="1"]';
            return lit(wide, '', box) + ',' + lit(tight, '', box) + '{padding-right:' + past(6) + '!important}' +
              lit(wide, '[data-winv-index]', box) + '{padding-right:' + past(preset.act) + '!important}' +
              lit(tight, '[data-winv-index]', box) + '{padding-right:' + past(20) + '!important}' +
              lit('', '[data-winv-pinned]:not([data-winv-row="img"]):not([data-winv-row="file"])', box + ':after') + '{margin-right:' + u(-22) + '}';
          })(),
          normal + ' .winv-preview-label:before{display:none}',
          // A label masks the original text.
          list + ' [data-winv-labeled] .clipboard-history-items-list-item-text{display:none!important}',
          normal + '[data-winv-row="cmd"] .clipboard-history-items-list-item-text{font-family:' + mono + '}',
          // Icon fonts have no angle-bracket code glyph, so the code mark is text.
          normal + '[data-winv-row="cmd"] .clipboard-history-items-list-item-content:before{font:' + u(14) + '/1 ' + mono + ';letter-spacing:' + u(-1) + '}',
          normal + '[data-winv-pinned] .clipboard-history-items-list-item-content:after{content:"\\E841";order:2;flex:0 0 auto;margin:0 ' + u(8) + ';font:' + u(14) + '/1 ' + iconFont + ';color:' + c.accent + '}',
          // An image becomes a thumbnail with its name or size beside it.
          normal + ' .clipboard-history-items-list-item-imageframe{flex:0 0 auto;order:0;width:' + u(rowHeight * 1.25) + ';height:' + u(rowHeight - 10) + ';margin:0 ' + u(10) + ' 0 0;border-radius:' + u(5) + ';overflow:hidden;display:flex}',
          normal + ' .clipboard-history-items-list-item-imageframe img{width:100%!important;height:100%!important;max-width:none!important;max-height:none!important;object-fit:cover;border-radius:0}',
          normal + '[data-winv-row="img"] .clipboard-history-items-list-item-content:after,' + normal + '[data-winv-row="file"] .clipboard-history-items-list-item-content:after{content:attr(data-winv-caption);order:1;flex:1 1 auto;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;font-size:' + u(preset.font) + '}',
          normal + '[data-winv-row="file"] .clipboard-history-items-list-item-no-preview{display:none!important}',
          actions + '{order:3;flex:0 0 auto!important;flex-direction:row!important;align-items:center;justify-content:flex-end;color:inherit}',
          action + '{opacity:0;color:inherit!important;margin:0 ' + u(1) + '!important;padding:' + u(4) + ' ' + u(6) + '!important' + (popIn ? ';transition:opacity 80ms' : '') + '}',
          normal + ':hover .clipboard-history-items-list-item-action,' + normal + ':focus .clipboard-history-items-list-item-action,' + action + ':focus{opacity:1}',
          // The actions float over the row end, so text keeps the full width.
          rowSel(' .clipboard-history-items-list-item-actions-primary-view') + '{position:absolute;top:0;bottom:0;right:' + u(6) + ';z-index:22;border-radius:' + r + '}',
          rowSel('[data-winv-index] .clipboard-history-items-list-item-actions-primary-view') + '{right:' + u(preset.act) + '}',
          rowSel(':hover .clipboard-history-items-list-item-actions-primary-view') + ',' + rowSel(':focus .clipboard-history-items-list-item-actions-primary-view') + '{background:' + c.sel + '}',
          action + ':hover{background:' + translucent(c.ink, .12) + '!important;border-color:transparent!important}',
          normal + '[data-winv-index] .clipboard-history-items-list-item-content{padding-left:' + u(pad) + '!important;padding-right:' + u(preset.end) + '!important}',
          // The base badge rule skips rows whose label is being edited; themes keep the badge in place.
          chip + '{content:"Alt " attr(data-winv-index)!important;position:absolute!important;box-sizing:border-box;white-space:nowrap;pointer-events:none;font-family:inherit;left:auto!important;right:' + u(pad) + '!important;top:50%!important;transform:translateY(-50%);height:auto!important;min-width:0!important;padding:0!important;line-height:' + u(20) +
            '!important;font-size:' + u(13) + '!important;font-weight:400!important;background:transparent!important;color:' + c.muted + '!important;border:0!important;border-radius:' + u(5) + '!important;z-index:21}',
          'body[dir=rtl] ' + chip + '{right:auto!important;left:' + u(pad) + '!important}',
          // Narrow rows (see fitLevel) give their decoration back to the text:
          // 1 shortens the Alt chip to its digit, 2 tightens padding, the type
          // icon and the thumbnail, 3 drops the icon and thumbnail.
          fitAt(1, '[data-winv-index]:after') + '{content:attr(data-winv-index)!important;right:' + u(8) + '!important;padding:0!important;border:0!important}',
          rtlFitAt(1, '[data-winv-index]:after') + '{right:auto!important;left:' + u(8) + '!important}',
          fitAt(1, '[data-winv-index] .clipboard-history-items-list-item-content') + '{padding-right:' + u(22) + '!important}',
          fitAt(1, '[data-winv-index] .clipboard-history-items-list-item-actions-primary-view') + '{right:' + u(20) + '}',
          fitAt(2, '[data-winv-index]:after') + '{right:' + u(4) + '!important}',
          rtlFitAt(2, '[data-winv-index]:after') + '{left:' + u(4) + '!important}',
          fitAt(2, ' .clipboard-history-items-list-item-content') + '{padding:0 ' + u(4) + '!important}',
          fitAt(2, '[data-winv-index] .clipboard-history-items-list-item-content') + '{padding:0 ' + u(14) + ' 0 ' + u(4) + '!important}',
          fitAt(2, ' .clipboard-history-items-list-item-content:before') + '{width:' + u(16) + ';margin-right:' + u(4) + ';font-size:' + u(12) + '}',
          fitAt(2, '[data-winv-row="hex"] .clipboard-history-items-list-item-content:before') + '{width:' + u(14) + ';height:' + u(14) + ';margin-left:0;margin-right:' + u(4) + '}',
          fitAt(2, ' .clipboard-history-items-list-item-imageframe') + '{width:' + u(rowHeight - 10) + ';margin:0 ' + u(6) + ' 0 0}',
          fitAt(2, '[data-winv-pinned] .clipboard-history-items-list-item-content:after') + '{margin:0 ' + u(4) + '}',
          fitAt(2, ' .clipboard-history-items-list-item-action') + '{padding:' + u(4) + ' ' + u(3) + '!important}',
          fitAt(2, ' .clipboard-history-items-list-item-actions-primary-view') + '{right:' + u(2) + '}',
          fitAt(2, '[data-winv-index] .clipboard-history-items-list-item-actions-primary-view') + '{right:' + u(13) + '}',
          fitAt(3, '[data-winv-index]:after') + '{right:' + u(2) + '!important}',
          rtlFitAt(3, '[data-winv-index]:after') + '{left:' + u(2) + '!important}',
          fitAt(3, '[data-winv-index] .clipboard-history-items-list-item-content') + '{padding-right:' + u(12) + '!important}',
          fitAt(3, '[data-winv-index] .clipboard-history-items-list-item-actions-primary-view') + '{right:' + u(11) + '}',
          fitAt(3, '[data-winv-index][data-winv-pinned] .clipboard-history-items-list-item-content:after') + '{margin:0 ' + u(1) + '}',
          fitAt(3, ' .clipboard-history-items-list-item-content:before') + ',' + fitAt(3, ' .clipboard-history-items-list-item-imageframe') + '{display:none!important}',
          lit + '{background:' + c.sel + '!important}',
          rowSel(':hover[data-winv-index]:after') + ',' + rowSel(':focus[data-winv-index]:after') + '{background:transparent!important;color:inherit!important}',
          // Footer key hints.
          '.winv-theme-footer{position:fixed;left:0;right:0;bottom:0;z-index:30;display:flex;justify-content:space-between;align-items:center;box-sizing:border-box;height:' + u(32) +
            ';padding:0 ' + u(16) + ';border-top:1px solid ' + c.line + ';background:' + c.bg + ';color:' + c.muted + ';font-size:' + u(12) + '}',
          '.winv-theme-footer kbd{display:inline-block;font:inherit;color:' + c.ink + ';border:1px solid ' + c.line + ';border-radius:' + u(4) + ';padding:0 ' + u(5) + ';margin-right:' + u(4) + ';line-height:' + u(18) + '}',
          on + ' .winv-theme-list.winv-theme-footed{padding-bottom:' + u(44) + '!important}',
          // Windows' scrollbar runs beside the rows only, inside the panel edge.
          on + ' .expanded-view-content>.scrollbar{position:fixed!important;top:var(--winv-theme-top,0px)!important;bottom:calc(var(--winv-theme-bottom,0px) + ' + u(2) +
            ')!important;height:auto!important;right:' + u(2) + '!important;left:auto!important}',
          // A clip's own menu (see placeMenus), drawn in the theme's colors.
          // Windows' separators give way to a rule above Delete, and the menu
          // stays hidden until it is placed.
          pop + '{position:fixed!important;z-index:45;display:flex!important;flex-direction:column!important;flex-wrap:nowrap!important;align-items:stretch!important;justify-content:flex-start!important;' +
            'flex:none!important;box-sizing:border-box;min-width:' + u(184) + ';max-width:calc(100vw - 8px)!important;height:auto;margin:0!important;padding:' + u(4) + '!important;overflow-x:hidden!important;overflow-y:auto!important;' +
            editorVars + 'background:' + c.card + '!important;color:' + c.ink + '!important;border:1px solid ' + c.line + ';border-radius:' + u(6) + ';box-shadow:0 ' + u(8) + ' ' + u(24) + ' rgba(0,0,0,.28);' +
            'font-family:inherit;animation:' + (popIn ? 'winv-pop ' + popIn[0] + 'ms ease-out both' : 'none') + '!important}',
          on + ' ' + rowSel(kSlide + 'out-secondary-view>' + kMenu) + '[data-winv-place]{pointer-events:none;animation:' + (popIn ? 'winv-pop-out 70ms linear both' : 'none') + '!important}',
          '.animations-disabled ' + pop + '{animation:none!important}',
          // Windows slides the whole row aside for its menu, and waits for the end
          // of that animation before it moves the focus or takes the menu away.
          // Beside a popup nothing slides: the animation stays, without a movement
          // and as short as the popup's own.
          rowSel(kSlide + 'in-secondary-view>*') + '{animation:clipboardHistorySecondaryViewHorizontallySlideIn 1ms linear!important}',
          rowSel(kSlide + 'out-secondary-view>*') + '{animation:clipboardHistorySecondaryViewHorizontallySlideOut ' + (popIn ? 70 : 1) + 'ms linear!important}',
          ['In','Out'].map(function (way) { return '@keyframes clipboardHistorySecondaryViewHorizontallySlide' + way + '{from{opacity:1}to{opacity:1}}'; }).join(''),
          // Windows moves the clips under a deleted one up by the height of its own
          // card. A theme's clips go where they will stand (see planMoves), in a
          // grid all at once, because their ways cross.
          '@keyframes clipboardHistoryRemoveItemMoveUpSubsequentItems{to{' + moveTo + '}}@keyframes clipboardHistoryClearAllItemsShiftNotClearedVertically{to{' + moveTo + '}}',
          // They move by the marks of startMoves, whose names and times are Windows'.
          rowSel(kSubsequent + ':not([data-winv-moving])') + ',' + rowSel(kShifted + ':not([data-winv-moving])') + '{animation-name:none!important}',
          moving('away') + '{animation-name:clipboardHistoryRemoveItemTargetItemShrink,clipboardHistoryRemoveItemTargetItemFadeOut!important;animation-duration:.333s!important;animation-fill-mode:forwards!important}',
          moving('up') + '{animation-name:clipboardHistoryRemoveItemMoveUpSubsequentItems!important;animation-duration:.333s!important;animation-timing-function:cubic-bezier(.17,.17,0,1)!important;animation-fill-mode:forwards!important}',
          moving('clear') + '{animation-name:clipboardHistoryClearAllItemsHorizontally!important;animation-duration:.167s!important;animation-timing-function:cubic-bezier(1,0,.83,.83)!important;animation-fill-mode:forwards!important}',
          moving('shift') + '{animation-name:clipboardHistoryClearAllItemsShiftNotClearedVertically!important;animation-duration:.267s!important;animation-timing-function:cubic-bezier(0,0,0,1)!important;animation-fill-mode:forwards!important}',
          grid || !preset.pop ? '@keyframes clipboardHistoryClearAllItemsHorizontally{to{opacity:0}}' +
            [moving('up'), moving('shift'), moving('clear')].join(',') + '{animation-delay:0s!important}' : '',
          preset.pop ? '' : [moving('up'), moving('shift'), moving('away'), moving('clear')].join(',') + '{animation-duration:1ms!important}',
          // Windows also waits for the animation of clips that search or Pinned
          // hide, which would hold a deletion up for two seconds.
          rowSel('[data-winv-hidden][data-winv-moving]') + ',' + rowSel('[data-winv-unpinned][data-winv-moving]') +
            '{display:block!important;position:absolute!important;visibility:hidden!important;pointer-events:none}',
          pop + ':not([data-winv-place]){visibility:hidden}',
          // EdgeHTML clips a fixed child to a rounded row that hides overflow.
          on + ' ' + list + ' .clipboard-history-items-list-item.winv-theme-acting{overflow:visible!important}',
          pop + '>.clipboard-history-items-list-item-action{display:flex!important;flex:none!important;flex-direction:row!important;align-items:center!important;justify-content:flex-start!important;box-sizing:border-box;' +
            'width:auto!important;min-width:0;height:auto!important;min-height:' + u(preset.menuRow) + ';margin:0!important;padding:0 ' + u(10) + '!important;opacity:1!important;cursor:pointer;color:inherit!important;' +
            'background:transparent!important;border:0!important;border-radius:' + u(4) + '!important;box-shadow:none!important;animation:none!important;transform:none!important;outline:none;order:4}',
          pop + '>.clipboard-history-items-list-item-action:hover,' + pop + '>.clipboard-history-items-list-item-action:focus{background:' + popHover + '!important}',
          pop + ' .clipboard-history-items-list-item-action-icon{flex:0 0 auto!important;display:flex!important;align-items:center;justify-content:center;width:' + u(20) + ';margin:0 ' + u(10) + ' 0 0!important;font-size:' + u(15) + '!important;font-family:' + iconFont + '}',
          pop + ' .clipboard-history-items-list-item-action-textlabel{display:none!important}',
          pop + '>.clipboard-history-items-list-item-action:after{content:attr(data-winv-label);flex:1 1 auto;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;font-size:' + u(preset.font) + ';line-height:' + u(20) + '}',
          pop + '>.clipboard-history-items-list-item-action-separator{display:none!important}',
          pop + '>.winv-preview-edit-cell{order:1}',
          pop + '>.winv-preview-reveal-cell{order:2}',
          pop + '>.winv-theme-pin-cell{order:3}',
          pop + '>[data-winv-danger]{order:9;color:' + danger + '!important;margin-top:' + u(5) + '!important;box-shadow:0 ' + u(-3) + ' 0 ' + u(-2) + ' ' + c.line + '!important}',
          // Label editing happens in the menu: only the form stays.
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '[data-winv-place="pop"]{width:' + u(280) + '}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '>.clipboard-history-items-list-item-action:not(.winv-preview-edit-cell){display:none!important}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '>.winv-preview-edit-cell{display:block!important;cursor:default;padding:' + u(8) + '!important;background:transparent!important}',
          // The label field stays where the native text box is drawn over it:
          // the popup itself never scrolls, only the buttons under the field do.
          // Changing the field's position would close the editor (see
          // checkPosition), so a short popup hides the heading and hint first.
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '{overflow-x:hidden!important;overflow-y:hidden!important}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '>.winv-preview-edit-cell{display:flex!important;flex-direction:column!important;flex:1 1 auto!important;min-height:0!important}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + ' .winv-preview-editor{flex:1 1 auto;min-height:0}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + ' .winv-preview-editor-buttons{flex:0 1 auto;min-height:0;overflow-x:hidden;overflow-y:auto;-ms-scroll-chaining:none;overscroll-behavior:contain;padding:' + u(4) + ';margin:calc(var(--winv-preview-space) - ' + u(4) + ') ' + u(-4) + ' ' + u(-4) + '}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + ' .winv-preview-save-error{flex:0 0 100%}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '.winv-theme-tight>.winv-preview-edit-cell:before,' + on + ' ' + list + ' .winv-preview-editing ' + kMenu + '.winv-theme-tight .winv-preview-editor:before{display:none}',
          // and its buttons take only their text's height, so a whole button
          // fits beside the field at a large clip size.
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '.winv-theme-tight .winv-preview-editor button{min-height:0!important;padding-top:' + u(2) + '!important;padding-bottom:' + u(2) + '!important}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '>.winv-preview-edit-cell>.clipboard-history-items-list-item-action-icon,' + on + ' ' + list + ' .winv-preview-editing ' + kMenu + '>.winv-preview-edit-cell:after{display:none!important}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + '>.winv-preview-edit-cell:before{content:"Edit label";display:block;font-weight:600;font-size:' + u(15) + ';margin-bottom:' + u(2) + '}',
          on + ' ' + list + ' .winv-preview-editing ' + kMenu + ' .winv-preview-editor:before{content:"Only the label is shown in the list.";display:block;color:' + c.muted + ';font-size:' + u(12) + ';margin-bottom:' + u(8) + '}',
          popIn ? '@keyframes winv-pop{from{' + popFrom + '}to{opacity:1;transform:none}}@keyframes winv-pop-out{from{opacity:1;transform:none}to{' + popFrom + '}}' : '',
          '.winv-theme-all:focus{outline:2px solid currentColor}'
        ];
        // The concepts' own touches. Command: ruled rows, an accent bar on the
        // selected row and outlined shortcut chips. Compact: a rule under the tabs
        // instead of the search field, colored type icons and plain Alt labels.
        // Terminal: a double frame, type codes, square corners and inverted
        // selections.
        var tab = '.winv-theme-header .winv-theme-all', pinTab = '.winv-theme-header .winv-pinned-action .category-header-action-content';
        var mark = ' .clipboard-history-items-list-item-content:before';
        var nav = 'body.winv-theme .expanded-view-navigation .navigation-menu-item';
        var inverse = '{background:' + c.accent + '!important;color:' + c.onAccent + '!important}';
        // A line of whole screen pixels, as thick as those of the title row.
        var ratio = window.devicePixelRatio || 1, hair = Math.max(1, Math.floor(ratio)) / ratio + 'px';
        var pick = function (selector) { return selector + ':hover,' + selector + ':focus'; };
        // Rows that start further out than the header, or draw a shadow or a ring
        // around themselves, are covered there too as they scroll behind it, the
        // height of its rule included, up to the panel's edge.
        var beside = grid ? preset.margin : 16;
        var cover = [
          '.winv-theme-header-host:before,.winv-theme-header-host:after{content:"";position:absolute;top:-2px;bottom:-1px;left:' + u(-beside) + ';width:' + u(beside) + ';background:inherit}',
          '.winv-theme-header-host:after{left:auto;right:' + u(-beside) + '}'
        ];
        // EdgeHTML takes no calc() in a box shadow, so theirs are plain pixels.
        // The cards both grid themes share. A card holds up to two lines of text
        // and its Alt label has a corner of its own, away from the actions.
        var kind = function (names, suffix) { return names.split(' ').map(function (k) { return normal + '[data-winv-row="' + k + '"]' + (suffix || ''); }).join(','); };
        var column = kind('url mail file', ' .clipboard-history-items-list-item-content');
        var words = ' .clipboard-history-items-list-item-text', caption = ' .clipboard-history-items-list-item-content:after', frame = ' .clipboard-history-items-list-item-imageframe';
        var bar = normal + ' .clipboard-history-items-list-item-actions-primary-view,' + rowSel('[data-winv-index] .clipboard-history-items-list-item-actions-primary-view') + ',' +
          rowSel(':hover .clipboard-history-items-list-item-actions-primary-view') + ',' + rowSel(':focus .clipboard-history-items-list-item-actions-primary-view');
        var chips = chip + ',' + rowSel(':hover[data-winv-index]:after') + ',' + rowSel(':focus[data-winv-index]:after');
        var narrow = list + '[data-winv-narrow] .clipboard-history-items-list-item';
        var above = '{position:relative;top:' + u(3) + ';flex:0 0 auto;height:0!important;margin-top:0;margin-bottom:0}';
        var cards = !grid ? [] : [
          list + '{display:grid!important;grid-template-columns:minmax(0,1fr) minmax(0,1fr);grid-gap:' + u(grid.gap) + '}',
          list + '[data-winv-columns="1"],.winv-theme-ruler{grid-template-columns:minmax(0,1fr)!important}',
          list + ' .clipboard-history-items-list-item[data-winv-wide]{grid-column:1 / 3}',
          normal + '{display:flex!important;align-items:stretch;height:auto!important;min-height:' + u(rowHeight) + '!important;border:' + (grid.edge ? u(grid.edge) + ' solid ' + c.line : '0') + '!important}',
          rowSel('[data-winv-hidden]') + ',' + rowSel('[data-winv-unpinned]') + '{display:none!important}',
          kind('img') + '{min-height:' + u(grid.image) + '!important}',
          normal + '[data-winv-row]{background:' + c.card + '!important}',
          content + ',' + rowSel('[data-winv-index] .clipboard-history-items-list-item-content') + '{flex:1 1 auto;width:100%;height:auto!important;padding:0 ' + u(preset.end) + '!important}',
          content + ':before{font-size:' + u(20) + ';color:inherit}',
          // Links and files: the icon above the text.
          column + '{flex-direction:column}',
          kind('hex txt', mark) + '{display:none!important}',
          kind('hex') + '{background:var(--winv-swatch)!important}',
          kind('hex', '[data-winv-tone="dark"]') + '{color:#ffffff!important}',
          kind('hex', words) + '{font-size:' + u(18) + '}',
          // Two lines at the default limits, which stand for Windows' own card. A
          // link and a command stay on one, so neither is cut in the middle of a word.
          customLines ? '' : kind('txt note', ':not([data-winv-solid]):not([data-winv-labeled])' + words) + '{display:-webkit-box!important;-webkit-box-orient:vertical;-webkit-line-clamp:2!important;max-height:' + u(40) + '!important;white-space:normal!important;word-wrap:break-word;overflow-wrap:break-word}',
          customLines ? tall + '{min-height:' + u(rowHeight + 20 * (minLines - 1)) + '!important}' +
            tall + ':not([data-winv-labeled])' + words + '{margin:' + u((rowHeight - 20) / 2 - grid.edge) + ' 0!important}' +
            // Their mark stands in the space above the text and adds no height.
            kind('url mail', '.winv-text-card' + mark) + above : '',
          text + ',' + kind('file', caption) + '{max-width:100%}',
          kind('url mail file', words) + ',' + kind('file', caption) + '{flex:0 0 auto}',
          // An image fills its card.
          normal + frame + '{position:absolute;top:0;left:0;right:0;bottom:0;width:auto;height:auto;margin:0;border-radius:0}',
          // The pin of a clip without a label takes a corner.
          kind('url mail cmd hex note txt pin', '[data-winv-pinned]' + caption) + '{position:absolute;margin:0;font-size:' + u(12) + ';color:inherit}',
          bar + '{top:auto;bottom:auto;right:' + u(preset.act) + ';height:auto;background:transparent;color:' + c.ink + '}',
          'body[dir=rtl] ' + bar.split(',').join(',body[dir=rtl] ') + '{right:auto;left:' + u(preset.act) + '}',
          bar + '{height:' + u(grid.beside[2]) + '}',
          action + '{position:relative;box-sizing:border-box;height:100%!important;min-height:0!important;display:flex!important;align-items:center;padding:0 ' + u(5) + '!important}',
          action + ' .clipboard-history-items-list-item-action-icon{font-size:' + u(grid.beside[2] - 3) + '!important;line-height:1!important;height:auto!important}',
          // So low a button also takes clicks a little above and below it.
          action + ':before{content:"";position:absolute;top:' + u(-6) + ';bottom:' + u(-6) + ';left:0;right:0}',
          // The actions stand beside the Alt label, in the strip of the card that no
          // text reaches, and are as high as the label.
          [[normal, grid.beside[0]], [narrow, grid.beside[1]]].map(function (one) {
            var end = one[0] + '[data-winv-index] .clipboard-history-items-list-item-actions-primary-view';
            return end + '{right:' + u(one[1]) + '}body[dir=rtl] ' + end + '{right:auto;left:' + u(one[1]) + '}';
          }).join(''),
          chips + '{top:auto!important;transform:none;color:' + c.ink + '!important}',
          narrow + '[data-winv-index]:after{content:attr(data-winv-index)!important}',
          ['cmd','note'].concat(name === 'paper' ? 'pin' : []).map(function (k) { return narrow + '[data-winv-row="' + k + '"]' + mark; }).join(',') + '{display:none!important}'
        ];
        var themed = {
          command: [
            rowSel(':not(:last-child)') + '{border-bottom:1px solid ' + c.line + '!important;border-radius:0!important}',
            // The rule is part of the row's height, also when lines set it.
            tall + ':not(:last-child):not([data-winv-labeled]) .clipboard-history-items-list-item-text{margin-bottom:calc(' + u((rowHeight - 20) / 2) + ' - 1px)!important}',
            // Room for Clear all in a narrow panel.
            '.winv-theme-narrow' + pinTab + ':before{display:none!important}',
            lit + '{border-radius:' + r + '!important}',
            rowSel(':focus:before') + ',' + rowSel(':hover:before') + '{content:""!important;display:block!important;position:absolute!important;left:0!important;top:' + u(8) + '!important;bottom:' + u(8) +
              '!important;right:auto!important;width:' + u(3) + '!important;height:auto!important;margin:0!important;border:0!important;border-radius:' + u(2) + '!important;background:' + c.accent + '!important;opacity:1!important;z-index:23}',
            chip + '{border:1px solid ' + c.muted + '!important;padding:0 ' + u(6) + '!important;color:' + c.ink + '!important}'
          ],
          compact: [
            // Title, Windows' tabs, header and rows start and end together.
            'body.winv-theme .expanded-view-navigation{padding-left:' + u(8) + '!important}',
            '.winv-theme-header-host{padding-top:' + u(8) + ';border-bottom:1px solid ' + c.line + ';margin-bottom:0!important}',
            '.winv-theme-header-host.winv-theme-header-plain{padding-top:0;margin-bottom:0!important}',
            // Rows start 8 units further out than the header.
            cover[0], cover[1],
            '.winv-theme-header .winv-search-wrap{height:' + u(30) + ';margin-bottom:' + u(4) + ';border-color:' + translucent(c.muted, .45) + '!important}',
            '.winv-theme-header .winv-search-wrap:after{display:none}',
            '.winv-theme-header .winv-search-input{font-size:' + u(preset.font) + '}',
            '.winv-theme-header .category-header-text{line-height:' + u(24) + '}',
            clearButton + '{padding:' + u(3) + ' 0 ' + u(5) + '!important;font-size:' + u(12) + '!important}',
            tab + ',' + pinTab + '{padding:' + u(3) + ' ' + u(6) + ' ' + u(5) + '!important;margin:0;font-size:' + u(preset.font) + '!important}',
            tab + '{margin-right:' + u(14) + '}',
            tab + '.winv-tab-on:after,' + pinTab + '.winv-pinned-on:after{left:0;right:0;height:' + u(2) + '}',
            pinTab + ':before{display:none}',
            rowSel() + '{box-shadow:inset 0 -1px 0 ' + c.line + '!important;border-radius:0!important}',
            lit + '{box-shadow:none!important;border-radius:' + u(4) + '!important}',
            rowSel(':focus:before') + ',' + rowSel(':hover:before') + '{content:""!important;display:block!important;position:absolute!important;left:0!important;top:0!important;bottom:0!important;right:auto!important;width:' + u(4) +
              '!important;height:auto!important;margin:0!important;border:0!important;border-radius:0!important;background:' + c.accent + '!important;opacity:1!important;z-index:23}',
            // Tight rows keep the bar clear of the text.
            fitAt(2, ':focus:before') + ',' + fitAt(2, ':hover:before') + '{width:' + u(2) + '!important}',
            rowSel(':hover[data-winv-index]:after') + ',' + rowSel(':focus[data-winv-index]:after') + '{color:' + c.muted + '!important}',
            chip + '{right:' + u(14) + '!important}',
            'body[dir=rtl] ' + chip + '{left:' + u(14) + '!important}',
            normal + mark + '{color:' + c.accent + '}',
            // A command's icon is a small terminal; an eyedropper takes its color.
            normal + '[data-winv-row="cmd"] .clipboard-history-items-list-item-text{font-family:inherit}',
            normal + '[data-winv-row="cmd"]' + mark + '{box-sizing:border-box;width:' + u(20) + ';height:' + u(15) + ';margin-left:' + u(2) + ';margin-right:' + u(preset.gap + 2) + ';padding-left:' + u(3) +
              ';text-align:left;font:700 ' + u(9) + '/' + u(13) + ' ' + mono + ';letter-spacing:0;border-radius:' + u(2) + ';background:#404040;color:#ffffff}',
            fitAt(2, '[data-winv-row="cmd"]' + mark) + '{width:' + u(16) + ';height:' + u(13) + ';margin-left:0;margin-right:' + u(4) + ';padding-left:' + u(2) + ';font-size:' + u(8) + ';line-height:' + u(11) + '}',
            normal + '[data-winv-row="hex"]' + mark + '{content:attr(data-winv-glyph);width:' + u(24) + ';height:auto;margin-left:0;margin-right:' + u(preset.gap) + ';border-radius:0;background:transparent;color:var(--winv-swatch)}',
            fitAt(2, '[data-winv-row="hex"]' + mark) + '{width:' + u(16) + ';height:auto;margin-right:' + u(4) + '}',
            normal + '[data-winv-named]' + mark + '{display:block}',
            normal + '[data-winv-named] .clipboard-history-items-list-item-imageframe{display:none}',
            normal + ' .clipboard-history-items-list-item-imageframe{width:' + u(preset.mark) + ';height:' + u(16) + ';margin-right:' + u(preset.gap) + '}',
            fitAt(2, ' .clipboard-history-items-list-item-imageframe') + '{width:' + u(16) + ';margin-right:' + u(4) + '}',
            // No key hints: a blank band ends the list under a whole row.
            '.winv-theme-footer{height:' + u(6) + ';padding:0;border-top:0}'
          ],
          terminal: [
            // The frame runs down from the title row, where the mod draws its
            // top. Its lines keep their place at any panel scale.
            // As backgrounds, because EdgeHTML blurs thinner borders than 1px.
            'body.winv-theme:before,body.winv-theme:after{content:"";position:fixed;top:0;pointer-events:none;z-index:10002;background:' + ['0 0/' + hair + ' 100%', '100% 0/' + hair + ' 100%', '0 100%/100% ' + hair].map(function (at) {
              return 'linear-gradient(' + c.line + ',' + c.line + ') ' + at + ' no-repeat';
            }).join(',') + '}',
            'body.winv-theme:before{left:4px;right:4px;bottom:4px}',
            'body.winv-theme:after{left:8px;right:8px;bottom:8px}',
            on + ',' + on + ' input,.winv-theme-header .category-header-action-content,.winv-theme-footer{font-family:' + mono + '!important}',
            'body.winv-theme{--foreground-secondary-hover-color:' + c.ink + ';--foreground-secondary-pressed-color:' + c.ink + '}',
            // Windows' tabs: the open one stands in brackets, as [All] does.
            nav + '{position:relative}',
            nav + '-selected-highlight{visibility:hidden}',
            nav + '-selected-container{height:0}',
            nav + '-text{color:' + c.muted + '!important}',
            nav + '-text:hover,' + nav + '-text-selected{color:' + c.ink + '!important}',
            nav + '-selected:before,' + nav + '-selected:after{content:"[";position:absolute;top:50%;left:' + u(2) + ';transform:translateY(-55%);font:' + u(18) + '/1 ' + mono + ';color:' + c.ink + '}',
            nav + '-selected:after{content:"]";left:auto;right:' + u(2) + '}',
            'body.winv-theme .expanded-view-top-container{padding-top:0!important;padding-bottom:' + u(24) + '!important}',
            on + ' .expanded-view-top-container{padding-bottom:0!important}',
            // Search: a prompt and a block cursor in a square box.
            '.winv-theme-header-host{margin:0 ' + side(preset.margin) + ' ' + u(3) + '!important;padding-top:' + u(2) + ';border-bottom:' + hair + ' solid ' + c.line + '}',
            '.winv-theme-header-host.winv-theme-header-plain{padding-top:0;margin-bottom:' + u(8) + '!important}',
            '.winv-theme-header .winv-search-wrap{background:transparent!important;border:' + hair + ' solid ' + c.line + '!important;border-radius:0!important;height:' + u(32) + ';padding-left:' + u(28) + ';margin-bottom:' + u(8) + '}',
            '.winv-theme-header .winv-search-wrap:before{content:">";font:' + u(14) + '/1 ' + mono + ';color:' + c.ink + '}',
            '.winv-theme-header .winv-search-wrap:after{display:none}',
            '.winv-theme-header .winv-search-input::-ms-input-placeholder{color:' + c.ink + '}',
            // [All] and [Pinned]: the open one is an inverted block.
            tab + ',' + pinTab + '{color:' + c.ink + '!important;padding:' + u(4) + ' ' + u(7) + '!important;margin:0 ' + u(8) + ' ' + u(5) + ' 0;font-size:' + u(14) + '!important;line-height:' + u(18) + '}',
            '.winv-theme-header .category-header-text{line-height:' + u(26) + ';margin-bottom:' + u(5) + '}',
            // [Clear all] is never a block of its own but under the pointer.
            clearButton + '{border-radius:0!important;padding:' + u(4) + ' ' + u(4) + '!important;margin:0 0 ' + u(5) + ';line-height:' + u(18) + '!important}',
            clearButton + ':hover' + inverse,
            clearText + ':before{content:"["}' + clearText + ':after{content:"]"}',
            tab + '.winv-tab-on,' + pinTab + '.winv-pinned-on{background:' + c.accent + '!important;color:' + c.onAccent + '!important;font-weight:400}',
            tab + ':before,' + pinTab + ':before{content:"["!important;margin:0!important;font:inherit!important;vertical-align:baseline!important;visibility:hidden;display:inline!important}',
            tab + ':after,' + pinTab + ':after{content:"]"!important;position:static!important;background:transparent!important;visibility:hidden}',
            tab + '.winv-tab-on:before,' + tab + '.winv-tab-on:after,' + pinTab + '.winv-pinned-on:before,' + pinTab + '.winv-pinned-on:after{visibility:visible}',
            // Rows: a code, the text and a plain shortcut; the selected row is inverted.
            normal + mark + '{font:' + u(14) + '/' + u(20) + ' ' + mono + '!important;letter-spacing:0!important;text-align:left;color:inherit}',
            normal + '[data-winv-row="hex"]' + mark + '{content:attr(data-winv-glyph);width:' + u(preset.mark) + ';height:auto;margin-left:0;margin-right:' + u(preset.gap) + ';border-radius:0;background:transparent}',
            normal + '[data-winv-row="img"]' + mark + '{display:block}',
            fitAt(2, mark) + ',' + fitAt(2, '[data-winv-row="hex"]' + mark) + '{width:' + u(22) + ';margin-right:' + u(6) + ';font-size:' + u(12) + '!important}',
            normal + '[data-winv-pinned]:not([data-winv-row="img"]):not([data-winv-row="file"]) .clipboard-history-items-list-item-content:after{display:none}',
            normal + ' .clipboard-history-items-list-item-imageframe{box-sizing:border-box;width:' + u(46) + ';height:' + u(rowHeight - 10) + ';border:' + hair + ' solid ' + c.line + ';border-radius:0}',
            normal + ' .clipboard-history-items-list-item-imageframe img{filter:grayscale(1) sepia(1) hue-rotate(75deg) saturate(3)}',
            pick(normal).split(',').map(function (s) { return s + ' .clipboard-history-items-list-item-imageframe img'; }).join(',') + '{filter:none}',
            normal + '[data-winv-named] .clipboard-history-items-list-item-imageframe,' + fitAt(1, ' .clipboard-history-items-list-item-imageframe') + '{display:none}',
            chip + '{color:inherit!important;font-size:' + u(14) + '!important}',
            lit + inverse,
            rowSel(':hover .clipboard-history-items-list-item-actions-primary-view') + ',' + rowSel(':focus .clipboard-history-items-list-item-actions-primary-view') + '{background:' + c.accent + '}',
            action + '{border-radius:0!important}',
            action + ':hover{background:rgba(0,0,0,.18)!important}',
            // The key hints end the panel; the space of a row that doesn't fit
            // stays above their rule.
            '.winv-theme-footer{left:' + side(preset.margin) + ';right:' + side(preset.margin) + ';height:' + side(36) + ';padding:0 ' + u(10) + ' ' + preset.frame + 'px;border-top:0;justify-content:flex-start;align-items:flex-end;color:' + c.ink + ';font-size:' + u(13) + ';line-height:' + u(33) + '}',
            '.winv-theme-footer:before{content:"";position:absolute;left:0;right:0;bottom:' + side(33) + ';border-top:' + hair + ' solid ' + c.line + '}',
            '.winv-theme-footer span{margin-right:' + u(26) + ';white-space:nowrap}',
            on + ' .expanded-view-content>.scrollbar{right:' + (preset.frame + 1) + 'px!important}',
            // Popups are boxes of the same kind.
            pop + '{background:' + c.card + '!important;color:' + c.ink + '!important;border:3px double ' + c.line + ';border-radius:0;box-shadow:none;font-family:' + mono + '!important;' +
              '--search-box-border:' + c.line + ';--winv-preview-border:' + c.line + ';--input-stroke-color-secondary:' + c.line + ';--winv-preview-field:transparent;--input-button-fill-color-default:transparent;--input-button-fill-color-hover:' + translucent(c.ink, .2) + ';--input-button-fill-color-pressed:' + translucent(c.ink, .3) + '}',
            // Its thicker border leaves a short label editor less room for buttons.
            on + ' ' + list + ' .winv-preview-editing ' + kMenu + '.winv-theme-tight>.winv-preview-edit-cell{padding-top:' + u(2) + '!important;padding-bottom:' + u(2) + '!important}',
            pop + '>.clipboard-history-items-list-item-action{border-radius:0!important}',
            pop + '>[data-winv-danger]{color:inherit!important}',
            pick(pop + '>.clipboard-history-items-list-item-action:not(.winv-preview-edit-cell)') + ',' + pick(on + ' ' + list + ' .clipboard-history-items-list-item:not(.winv-preview-editing) ' + kMenu + '>.winv-preview-edit-cell') + inverse,
            on + ' ' + list + ' .winv-preview-editor .winv-preview-field,' + on + ' ' + list + ' .winv-preview-editor button{border-radius:0!important;box-shadow:none!important}',
            on + ' ' + list + ' .winv-preview-editor button:not(.winv-preview-save){border-bottom:' + hair + ' solid ' + c.line + '!important}',
            // A panel half as wide as Windows' keeps both tabs and both hints.
            [tab, pinTab].map(function (t) { return '.winv-theme-narrow' + t; }).join(',') + '{padding:' + u(4) + ' ' + u(4) + '!important;margin-right:' + u(4) + '}',
            [tab + ':not(.winv-tab-on)', pinTab + ':not(.winv-pinned-on)'].map(function (t) { return '.winv-theme-narrow' + t + ':before,.winv-theme-narrow' + t + ':after'; }).join(',') + '{display:none!important}',
            '@media (max-width:240px){.winv-theme-footer{padding-left:' + u(4) + ';padding-right:0;font-size:' + u(11) + '}.winv-theme-footer span{margin-right:' + u(12) + '}}',
            '@media (-ms-high-contrast:active){body.winv-theme:before,body.winv-theme:after{display:none}}'
          ],
          oled: cover.concat([
            // Search: a large rounded outline, without a rule under it.
            '.winv-theme-header .winv-search-wrap{height:' + u(40) + ';background:transparent!important;border-color:#8a8a8a!important;border-radius:' + r + ';margin-bottom:' + u(8) + ';padding-left:' + u(42) + '}',
            '.winv-theme-header .winv-search-wrap:before{left:' + u(14) + ';font-size:' + u(17) + ';color:' + c.ink + '}',
            '.winv-theme-header .winv-search-wrap:after{display:none}',
            '.winv-theme-header .winv-search-input{font-size:' + u(preset.font) + '}',
            '.winv-theme-header .winv-search-input::-ms-input-placeholder{color:#d6d6d6}',
            tab + ',' + pinTab + '{font-size:' + u(preset.font) + '!important;padding-bottom:' + u(9) + '!important}',
            tab + ':hover,' + pinTab + ':hover{color:' + c.ink + '!important}',
            pinTab + ':before{display:none}',
            '.winv-theme-header-host.winv-theme-header-plain{border-bottom:0}',
            // Outline icons in white, and images in gray.
            normal + mark + '{color:' + c.ink + ';font-size:' + u(20) + '}',
            kind('cmd', mark) + '{font:' + u(20) + '/1 ' + iconFont + ';letter-spacing:0}',
            kind('cmd', words) + '{font-family:inherit}',
            // Windows' icon fonts have only a filled drop: a box with one square
            // corner, turned to point up.
            kind('hex', mark) + '{content:"";box-sizing:border-box;width:' + u(15) + ';height:' + u(15) + ';margin:' + u(4) + ' ' + u(preset.gap + 5) + ' 0 ' + u(4) + ';border:' + u(1.4) + ' solid;border-radius:0 50% 50% 50%;transform:rotate(45deg);background:transparent}',
            fitAt(2, mark) + '{width:' + u(16) + ';margin-right:' + u(4) + ';font-size:' + u(14) + '}',
            fitAt(2, '[data-winv-row="hex"]' + mark) + '{width:' + u(11) + ';height:' + u(11) + ';margin:' + u(3) + ' ' + u(7) + ' 0 ' + u(2) + '}',
            kind('img') + '{height:' + u(preset.imageRow) + '!important}',
            normal + frame + '{height:' + u(preset.imageRow - 14) + ';width:' + u(preset.imageRow * 1.25 - 4) + ';margin-right:' + u(14) + ';border-radius:0;overflow:visible}',
            normal + frame + ' img{filter:grayscale(1);border-radius:' + u(6) + '!important}',
            // The selected row is a white block; the pointer fills one with gray.
            rowSel(':hover') + '{background:#1f1f1f!important}',
            rowSel(':hover .clipboard-history-items-list-item-actions-primary-view') + '{background:#1f1f1f}',
            rowSel(':focus') + '{background:' + c.accent + '!important;color:' + c.onAccent + '!important}',
            rowSel(':focus' + mark) + ',' + rowSel(':focus' + caption) + '{color:inherit}',
            // A label has the pin as its icon.
            kind('pin', '[data-winv-pinned]' + caption) + '{display:none}',
            rowSel(':focus .clipboard-history-items-list-item-actions-primary-view') + '{background:' + c.accent + '}',
            action + ':hover{background:rgba(128,128,128,.32)!important}',
            '.winv-theme-footer{height:' + u(8) + ';padding:0;border-top:0}',
            pop + '{background:#0d0d0d!important;color:' + c.ink + '!important;border-color:' + c.line + ';border-radius:' + r + '}'
          ]),
          paper: cover.concat([
            // Search is a line of text; the tabs stand on a rule.
            'body.winv-theme .expanded-view-navigation{padding-left:' + u(4) + '!important}',
            '.winv-theme-header-host,.winv-theme-header-host.winv-theme-header-plain{margin:0 ' + u(preset.margin) + ' ' + u(5) + '!important;border-bottom:1px solid ' + c.line + '}',
            '.winv-theme-header-host{padding-top:' + u(4) + '}',
            '.winv-theme-header .winv-search-wrap{background:transparent!important;border-color:transparent!important;margin-bottom:' + u(2) + '}',
            '.winv-theme-header .winv-search-wrap:before{font-size:' + u(17) + ';color:' + c.ink + '}',
            '.winv-theme-header .winv-search-wrap:after{display:none}',
            tab + '.winv-tab-on:after,' + pinTab + '.winv-pinned-on:after{left:' + u(6) + ';right:' + u(6) + ';border-radius:0}',
            pinTab + ':before{display:none}',
            normal + '{box-shadow:0 1px 3px rgba(90,58,28,.28)!important}',
            rowSel(':hover') + '{box-shadow:0 2px 8px rgba(90,58,28,.42)!important}',
            rowSel(':focus') + '{box-shadow:0 0 0 2px ' + c.accent + '!important}',
            column + ',' + kind('url mail file', '[data-winv-index] .clipboard-history-items-list-item-content') + '{justify-content:center;padding-bottom:' + (customLines ? '0' : u(20)) + '!important}',
            kind('url mail file', mark) + '{margin:0 0 ' + u(3) + ';height:' + u(24) + ';width:auto;font-size:' + u(24) + '}',
            kind('pin') + '{background:#fae7b0!important}',
            kind('pin', ' .winv-preview-label') + '{font-size:' + u(15) + '}',
            // Commands are a dark editor line, with its number and the first word
            // in color: a gradient behind the letters, over that word only.
            kind('cmd') + '{background:#2b2b2b!important;color:#f3f3f3!important}',
            kind('cmd', mark) + '{width:auto;padding:0 ' + u(8) + ' 0 ' + u(2) + ';margin-right:' + u(9) + ';border-right:1px solid #6a6a6a;font:' + u(13) + '/' + u(18) + ' ' + mono + ';color:#a6a6a6}',
            customLines ? '' : kind('cmd', ':not([data-winv-cut])' + words) + '{-webkit-background-clip:text;-webkit-text-fill-color:transparent;background-image:linear-gradient(90deg,#cf9bff 0,#cf9bff var(--winv-word,0),#f3f3f3 var(--winv-word,0),#f3f3f3 100%)}',
            // Notes are written on ruled lines.
            kind('note', mark) + '{display:none!important}',
            kind('note txt', ' .clipboard-history-items-list-item-content') + (customLines ? '{align-items:center}' : '{align-items:flex-start}'),
            customLines ? '' : kind('note txt', words) + '{align-self:flex-start!important}' + kind('txt', words) + '{margin-top:' + u(9) + '!important}',
            kind('note', words) + '{font-family:"Ink Free","Segoe Print","Segoe UI",cursive!important;font-size:' + u(16) + '}',
            customLines ? '' : kind('note') + '{background:linear-gradient(' + c.line + ',' + c.line + ') 50% ' + u(30) + '/calc(100% - 20px) 1px no-repeat,linear-gradient(' + c.line + ',' + c.line + ') 50% ' + u(50) + '/calc(100% - 20px) 1px no-repeat,#fdf6e9!important}' +
              kind('note', words) + '{line-height:' + u(20) + ';margin-top:' + u(9) + '!important}',
            chips + '{right:' + u(6) + '!important;bottom:' + u(6) + '!important;padding:0 ' + u(6) + '!important;background:#fbf3e9!important;line-height:' + u(18) + '!important;font-size:' + u(11) + '!important;box-shadow:0 0 0 1px rgba(90,58,28,.14)!important}',
            'body[dir=rtl] ' + chips.split(',').join(',body[dir=rtl] ') + '{right:auto!important;left:' + u(6) + '!important}',
            kind('url mail cmd hex note txt pin', '[data-winv-pinned]' + caption) + '{left:' + u(8) + ';bottom:' + u(9) + '}',
            kind('img', caption) + ',' + kind('pin', '[data-winv-pinned]' + caption) + '{display:none}',
            bar + '{bottom:' + u(6) + ';border-radius:' + u(5) + '}',
            rowSel(':hover .clipboard-history-items-list-item-actions-primary-view') + ',' + rowSel(':focus .clipboard-history-items-list-item-actions-primary-view') + '{background:#fbf3e9;box-shadow:0 0 0 1px rgba(90,58,28,.14)}',
            '.winv-theme-footer{height:' + u(8) + ';padding:0;border-top:0}',
            pop + '{border-radius:' + u(10) + '}'
          ]),
          neo: cover.concat([
            on + ',' + on + ' .winv-search-input{font-weight:700}',
            'body.winv-theme .expanded-view-navigation{padding-left:' + u(6) + '!important}',
            '.winv-theme-header-host,.winv-theme-header-host.winv-theme-header-plain{margin:0 ' + u(preset.margin) + ' ' + u(4) + '!important;border-bottom:0}',
            '.winv-theme-header-host{padding-top:' + u(8) + '}',
            '.winv-theme-header-host.winv-theme-header-plain{padding-top:' + u(2) + '}',
            '.winv-theme-header .winv-search-wrap,.winv-theme-header .winv-search-wrap.winv-search-focused{height:' + u(38) + ';background:#ffffff!important;border:' + u(3) + ' solid #111111!important;margin-bottom:' + u(9) + '}',
            '.winv-theme-header .winv-search-wrap:before{color:#111111;font-size:' + u(18) + ';font-weight:700}',
            '.winv-theme-header .winv-search-wrap:after{display:none}',
            '.winv-theme-header .winv-search-input::-ms-input-placeholder{color:#111111}',
            // All and Pinned: two joined boxes, the open one yellow.
            tab + ',' + pinTab + '{border:' + u(2.5) + ' solid #111111!important;background:#ffffff!important;color:#111111!important;font-weight:700!important;padding:' + u(4) + ' ' + u(16) + '!important;margin:0 0 ' + u(6) + ' 0!important}',
            tab + '{margin-right:' + u(-2.5) + '!important}',
            tab + '.winv-tab-on,' + pinTab + '.winv-pinned-on{background:#ffe600!important}',
            tab + ':after,' + pinTab + ':after,' + pinTab + ':before{display:none!important}',
            '.winv-theme-narrow' + tab + ',.winv-theme-narrow' + pinTab + '{padding-left:' + u(8) + '!important;padding-right:' + u(8) + '!important}',
            '.winv-theme-header .category-header-text{line-height:' + u(23) + ';margin-bottom:' + u(6) + '}',
            // Clear all is a smaller white box beside them.
            clearButton + '{border:' + u(1.5) + ' solid #111111!important;border-radius:0!important;background:#ffffff!important;color:#111111!important;font-size:' + u(12) + '!important;padding:' + u(2) + ' ' + u(7) + '!important;margin:0 0 ' + u(6) + '}',
            clearButton + ':hover{background:#ffe600!important}',
            normal + ',' + rowSel(':hover') + ',' + rowSel(':focus') + '{box-shadow:3px 3px 0 #111111!important}',
            // A yellow frame inside the border, with a black line so that it also
            // shows on a yellow card and over an image.
            rowSel(':focus:before') + ',' + rowSel(':hover:before') + '{content:""!important;display:block!important;position:absolute!important;top:0!important;left:0!important;right:0!important;bottom:0!important;width:auto!important;height:auto!important;margin:0!important;border:' + u(4) +
              ' solid #ffe600!important;border-radius:0!important;background:transparent!important;box-shadow:inset 0 0 0 1.5px #111111!important;opacity:1!important;z-index:20;pointer-events:none}',
            rowSel(':hover:not(:focus):before') + '{border:0!important}',
            column + ',' + kind('url mail file pin', '[data-winv-index] .clipboard-history-items-list-item-content') + ',' + kind('pin', ' .clipboard-history-items-list-item-content') +
              '{flex-direction:column;align-items:flex-start;justify-content:space-between;padding:' + (customLines ? '0 ' + u(9) : u(8) + ' ' + u(9)) + '!important}',
            grid && customLines ? kind('pin', '.winv-text-card .winv-preview-label') + '{flex:0 0 auto!important;margin:' + u((rowHeight - 20) / 2 - grid.edge) + ' 0!important}' + kind('pin', '.winv-text-card' + mark) + above : '',
            kind('url mail file pin', mark) + '{margin:0;width:auto;height:' + u(25) + ';font-size:' + u(22) + ';font-weight:700}',
            text + ',' + kind('url mail file', words) + '{align-self:flex-start!important}',
            kind('url', words) + '{font-size:' + u(13) + ';letter-spacing:' + u(-.2) + '}',
            kind('cmd hex note txt', ' .clipboard-history-items-list-item-content') + '{align-items:' + (customLines ? 'center' : 'flex-end') + ';padding-bottom:' + (customLines ? '0' : u(8)) + '!important}',
            kind('cmd hex note txt', words) + '{align-self:auto!important;line-height:' + u(customLines ? 20 : 18) + '}',
            customLines ? '' : kind('note txt', words) + '{max-height:' + u(36) + '!important}',
            kind('note', mark) + '{align-self:center}',
            kind('cmd', mark) + '{font:700 ' + u(16) + '/' + u(18) + ' ' + mono + ';width:auto;letter-spacing:' + u(-1) + '}',
            kind('url') + '{background:#75c8ff!important}',
            kind('pin') + '{background:#ff92d3!important}',
            kind('cmd') + '{background:#fff04d!important}',
            kind('note txt') + '{background:#d9c4ff!important}',
            kind('mail') + '{background:#8ff0bd!important}',
            kind('file') + '{background:#ffb86b!important}',
            // An image keeps its name on a white strip.
            normal + frame + '{bottom:' + u(27) + ';border-bottom:' + u(2) + ' solid #111111}',
            kind('img', caption) + '{position:absolute;left:0;right:0;bottom:0;height:' + u(27) + ';line-height:' + u(23) + ';padding:0 ' + u(9) + ';font-size:' + u(12) + '}',
            chips + '{right:' + u(7) + '!important;top:' + u(7) + '!important;padding:0 ' + u(5) + '!important;background:#ffffff!important;border:' + u(2) + ' solid #111111!important;border-radius:0!important;font-weight:700!important;line-height:' + u(15) + '!important;font-size:' + u(12) + '!important}',
            'body[dir=rtl] ' + chips.split(',').join(',body[dir=rtl] ') + '{right:auto!important;left:' + u(7) + '!important}',
            kind('url mail cmd hex note txt', '[data-winv-pinned]' + caption) + '{right:' + u(57) + ';top:' + u(11) + '}',
            kind('pin', '[data-winv-pinned]' + caption) + '{display:none}',
            bar + '{top:' + u(9) + ';border-radius:0}',
            // They would cut the mark of a narrow card in half.
            [':hover', ':focus'].map(function (state) { return ['url', 'mail', 'file', 'pin'].map(function (k) { return narrow + '[data-winv-row="' + k + '"]' + state + mark; }).join(','); }).join(',') + '{visibility:hidden}',
            rowSel(':hover .clipboard-history-items-list-item-actions-primary-view') + ',' + rowSel(':focus .clipboard-history-items-list-item-actions-primary-view') + '{background:#ffffff;box-shadow:0 0 0 2px #111111}',
            action + '{border-radius:0!important}',
            action + ':hover{background:#ffe600!important}',
            '.winv-theme-footer{height:' + u(8) + ';padding:0;border-top:0}',
            pop + '{border:' + u(2.5) + ' solid #111111;border-radius:0;box-shadow:4px 4px 0 #111111}',
            pop + '>.clipboard-history-items-list-item-action{border-radius:0!important}',
            pick(pop + '>.clipboard-history-items-list-item-action:not(.winv-preview-edit-cell)') + ',' + pick(on + ' ' + list + ' .clipboard-history-items-list-item:not(.winv-preview-editing) ' + kMenu + '>.winv-preview-edit-cell') + '{background:#ffe600!important}',
            pop + '>[data-winv-danger]{color:#b3140a!important}'
          ])
        }[name];
        css = css.concat(cards, themed);
        if (fade) css.push(list + '{animation:winv-enter 160ms ease-out}', '@keyframes winv-enter{from{opacity:0}to{opacity:1}}');
        css.push('@media (-ms-high-contrast:active){' + on + ',' + list + ',.winv-theme-header,.winv-theme-footer,' +
          normal + ',' + normal + ':hover{background:Window!important;color:WindowText!important}' +
          normal + ':focus{background:Highlight!important;color:HighlightText!important}' + (grid ?
          normal + '[data-winv-row]{background:Window!important;color:WindowText!important;border:1px solid WindowText!important}' + normal + '[data-winv-row]' + words + '{-webkit-text-fill-color:currentColor}' +
          normal + '[data-winv-row]:focus{background:Highlight!important;color:HighlightText!important}' : '') + '}');
        style.textContent = css.join('\n');
        // Windows keeps its title row above the page; it takes the panel's
        // color, except in high contrast, where Windows' colors stay.
        surface = contrast ? null : c;
        // High contrast was turned on: the row gets Windows' colors back.
        if (contrast && painted) { painted = ''; notifyPreviewStore('paint', '', ''); }
        paintTitle();
      }

      function panelScale() {
        var css = getComputedStyle(document.body);
        return ['--expanded-view-scale-ratio', '--debug-text-scale-factor'].reduce(function (k, name) {
          return k * (parseFloat(css.getPropertyValue(name)) || 1);
        }, 1);
      }

      // Sends the title row's colors and texts. They name the clipboard only
      // while it shows; Windows' other tabs open with Win+. instead. A narrow
      // panel has no room for the shortcut.
      function paintTitle() {
        if (!surface) return;
        var look = preset.title, other = !active && (!!(S.otherTab && S.otherTab()) || otherViewShown());
        var title = [look.style, look.style === 'frame' ? surface.line : surface.ink, look.style === 'plain' ? surface.muted : surface.line,
          Math.round((preset.frame || 0) + preset.inset * panelScale()),
          other ? look.other : look.text + (look.cursor && !config.clipboardSearch ? '\u2588' : ''),
          window.innerWidth < 240 ? '' : other ? 'Win+.' : 'Win+V'].join('|');
        if (surface.bg + title === painted) return;
        painted = surface.bg + title;
        notifyPreviewStore('paint', title, surface.bg);
      }

      function clearAllButton() {
        return header && header.querySelector('.category-header-action:not(.winv-pinned-action) .category-header-action-content');
      }
      // The clips that stay move to their places when Windows takes the others.
      function planClear(e) {
        var clear = clearAllButton();
        if (clear && clear.contains(e.target)) planMoves(rows.filter(function (row) { return !row.hasAttribute('data-winv-pinned'); }));
      }
      // Windows' Clear all stands at the end of the tabs. Where its text, in any
      // language, would touch them, an icon takes its place.
      function fitClearAll() {
        // The tabs of a narrow panel are closer together, with or without it.
        flag(header, 'winv-theme-narrow', header.clientWidth < 220 * panelScale());
        var clear = clearAllButton(), text = clear && clear.querySelector('.category-header-action-content-text');
        if (!text || !clear.offsetWidth) return;
        var last = header.querySelector(header.classList.contains('winv-theme-tabs') ? '.winv-pinned-action .category-header-action-content' : '.category-header-text');
        var box = header.getBoundingClientRect(), css = getComputedStyle(clear);
        var end = last ? last.getBoundingClientRect() : { left: box.right, right: box.left };
        var room = document.body.dir === 'rtl' ? end.left - box.left : box.right - end.right;
        var edges = ['paddingLeft', 'paddingRight', 'borderLeftWidth', 'borderRightWidth'].reduce(function (sum, name) { return sum + (parseFloat(css[name]) || 0); }, 0);
        var short = text.scrollWidth + edges + parseFloat(css.fontSize) / 2 > room;
        flag(header, 'winv-theme-short', short);
        attr(clear, 'title', short ? text.textContent : null);
      }

      // The panel's box: Windows wraps the list in shrink-to-fit rows, so the
      // first ancestor outside them is measured, within the window.
      function panelBox() {
        var node = listNode && listNode.parentNode;
        while (node && node.classList && (node.classList.contains('expanded-view-content-lists-item') ||
            node.classList.contains('expanded-view-content-lists-item-font-size-container'))) node = node.parentNode;
        var box = node && node.getBoundingClientRect ? node.getBoundingClientRect() : { left: 0, right: window.innerWidth };
        var left = Math.max(0, box.left), right = Math.min(window.innerWidth, box.right);
        // Popups stay inside a theme's frame.
        if (preset.frame) { left += preset.frame; right -= preset.frame; }
        return { left: left, right: right, width: Math.max(0, right - left) };
      }
      function detach() {
        if (listNode) {
          listNode.classList.remove('winv-theme-list');
          listNode.classList.remove('winv-theme-footed');
          listNode.style.removeProperty('padding-bottom');
          ['data-winv-fit','data-winv-roomy','data-winv-columns','data-winv-narrow'].forEach(function (n) { listNode.removeAttribute(n); });
          listNode.style.removeProperty('--winv-actions');
          each('.clipboard-history-items-list-item', listNode, undecorate);
          moveWatch.disconnect(); leaving = [];
        }
        listNode = null;
      }
      // True while a clipboard row shows that the theme has not drawn yet.
      function undrawn() {
        return !!document.querySelector('.clipboard-history-items-list:not(.winv-theme-ruler) ' +
          '.clipboard-history-items-list-item:not([data-winv-row]):not([data-winv-hidden])');
      }
      function update(h, items) {
        // Between two lists the panel keeps its colors, key hints and what is
        // known about the clips, so nothing flickers when the rows come back.
        // A list that does not come, as when reading the history fails, leaves
        // the panel to Windows after a while. A closed panel can wait.
        if (!h && !disposed && !overdue && reloading()) {
          rows = [];
          if (!waiting) waiting = setTimeout(function () {
            waiting = 0;
            if (!reloading() || !panelShown()) return;
            overdue = true; schedule();
          }, 3000);
          return;
        }
        if (waiting) { clearTimeout(waiting); waiting = 0; }
        if (h) overdue = false;
        if (header !== h) {
          if (header) {
            ['winv-theme-header','winv-theme-tabs','winv-theme-search','winv-theme-narrow','winv-theme-short'].forEach(function (n) { header.classList.remove(n); });
            if (header.parentNode) {
              header.parentNode.classList.remove('winv-theme-header-host');
              header.parentNode.classList.remove('winv-theme-header-plain');
            }
            if (preset.placeholder) attr(header.querySelector('.winv-search-input'), 'placeholder', kSearchPlaceholder);
          }
          attr(clearAllButton(), 'title', null);
          remove(all);
          header = h;
        }
        active = !!header && isElementVisible(header);
        flag(document.body, 'winv-theme-on', active);
        paintTitle();
        if (header) {
          var tabs = !!header.querySelector('.winv-pinned-action');
          header.classList.add('winv-theme-header');
          flag(header, 'winv-theme-tabs', tabs);
          flag(header, 'winv-theme-search', !!header.querySelector('.winv-search-wrap'));
          flag(header.parentNode, 'winv-theme-header-host', true);
          flag(header.parentNode, 'winv-theme-header-plain', !header.querySelector('.winv-search-wrap'));
          if (preset.placeholder) attr(header.querySelector('.winv-search-input'), 'placeholder', preset.placeholder);
          if (tabs && !all.parentNode) header.insertBefore(all, header.querySelector('.winv-pinned-action'));
          if (!tabs) remove(all);
          flag(all, 'winv-tab-on', !S.pinnedOnly);
          attr(all, 'aria-pressed', String(!S.pinnedOnly));
          fitClearAll();
        }
        var footed = active;
        if (footed && !footer.parentNode) document.body.appendChild(footer);
        else if (!footed) remove(footer);
        rows = h ? items.filter(function (row) { return row.classList.contains('clipboard-history-items-list-item'); }) : [];
        var next = rows.length ? rows[0].parentNode : null;
        if (next !== listNode) {
          detach(); listNode = next;
          if (listNode) { moveWatch.observe(listNode, { attributes: true, attributeFilter: ['class'], subtree: true }); startMoves(); }
        }
        // Rows that search or Pinned hide are still in the history.
        if (historyNode && !document.documentElement.contains(historyNode)) historyNode = null;
        var history = listNode || historyNode || (h && h.parentNode && h.parentNode.parentNode &&
          h.parentNode.parentNode.querySelector('.clipboard-history-items-list:not(.winv-theme-ruler)')) || null;
        historyNode = history;
        if (!h) pruneMeta(null);
        else if (history) {
          var present = {};
          each('.clipboard-history-items-list-item', history, function (row) {
            var data = ko.dataFor(row);
            if (data) present[itemKey(itemId(data))] = row;
          });
          pruneMeta(present);
        }
        if (listNode) {
          listNode.classList.add('winv-theme-list');
          flag(listNode, 'winv-theme-footed', footed);
          rows.forEach(decorate);
          if (grid) fitGrid();
          else {
            var fit = fitLevel();
            if (fit !== undefined) attr(listNode, 'data-winv-fit', fit);
          }
        }
        fitFooter(footed);
        placeMenus();
      }
      // The key hints start where the last whole row ends, so they do not cut a
      // row in half when the panel opens. A long clip that would leave more than
      // a one-line row empty stays in view instead, cut as Windows cuts it. Item
      // fitting still counts only the hints' own height (see reserved), so the
      // two do not feed each other. A line of cards is cut too: it is too high to
      // leave empty.
      function fitFooter(footed) {
        var height = '';
        if (footed) footer.style.height = '';
        footerBase = footed ? footer.offsetHeight : 0;
        if (footed && rows.length > 1) {
          var scrolled = 0;
          for (var n = rows[0].parentNode; n && n !== document.body && n.nodeType === 1; n = n.parentNode) scrolled += n.scrollTop || 0;
          // The room only an open label editor asked for shows no more clips.
          var most = config.maxItems && roomOf() ? Math.min(config.maxItems, rows.length) : rows.length;
          // The page's own bottom, because innerHeight is rounded.
          var bottom = footer.getBoundingClientRect().bottom, limit = bottom - footerBase + 1, whole = 0, end = 0;
          while (whole < most) {
            var last = lineEnd(whole);
            var next = last + 1 < rows.length ? rows[last + 1].getBoundingClientRect().top : rows[last].getBoundingClientRect().bottom;
            if (next + scrolled > limit) break;
            end = next + scrolled; whole = last + 1;
          }
          if (whole >= 1 && whole < rows.length) {
            var grown = Math.ceil(bottom - end);
            if (grown > footerBase && (whole >= most || !grid && grown - footerBase <= Math.ceil(preset.row * unitOf(rows[0])))) height = grown + 'px';
          }
        }
        var host = header && header.parentNode;
        document.body.style.setProperty('--winv-theme-top', (active && host ? Math.round(host.getBoundingClientRect().bottom) : 0) + 'px');
        if (footed) {
          footer.style.height = height;
          document.body.style.setProperty('--winv-theme-bottom', footer.offsetHeight + 'px');
          // The list can still scroll its last row clear of the hints.
          if (listNode) listNode.style.setProperty('padding-bottom', (footer.offsetHeight + 8) + 'px', 'important');
        } else if (footer.style.height) footer.style.height = '';
      }
      // Arrow keys in an open clip menu. Rows keep the page's own Up, Down and
      // page keys, which go by where the rows stand, so they work in a grid too.
      // For Left, Right, Home and End the page counts all the clips, also those
      // that search or Pinned hide, and would stop at one; a grid needs them.
      function navigate(e, k) {
        k = k || {ArrowRight:39,ArrowLeft:37,ArrowDown:40,ArrowUp:38,Right:39,Left:37,Down:40,Up:38,Home:36,End:35}[e.key];
        if (active && menuKeys(e, k)) return true;
        var i = rows.indexOf(e.target), last = rows.length - 1;
        if (!active || !grid || i < 0 || !(k >= 35 && k <= 39) || k === 38 || e.altKey || e.ctrlKey || e.metaKey || e.shiftKey) return false;
        var forward = (k === 39) === (document.body.dir !== 'rtl');
        // After the last clip comes the first, as with the page's own keys.
        i = k === 36 ? 0 : k === 35 ? last : forward ? (i < last ? i + 1 : 0) : i > 0 ? i - 1 : last;
        e.preventDefault(); e.stopPropagation();
        rows[i].focus();
        return true;
      }
      // The page height an open label editor asked for, or 0 (see placeMenus).
      function roomOf() {
        var row = S.previewEditor && S.previewEditor.row, menu = row && row.querySelector && row.querySelector(kMenu);
        return menu && menu.__winvRoom || 0;
      }
      // The space the key hints cover at the bottom, which item fitting adds.
      function reserved() {
        return footer.parentNode ? (footerBase || footer.offsetHeight) + 4 : 0;
      }
      // Markup for a row the size of a themed clip, which item fitting
      // measures for missing items.
      function rulerMarkup(card) {
        return '<div class="clipboard-history-items-list winv-theme-list winv-theme-ruler" style="display:flex;flex-direction:column">' + card + card + '</div>';
      }
      // Image sizes are known once the native thumbnails load.
      function loaded(e) { if (e.target && e.target.tagName === 'IMG' && !disposed) schedule(); }
      function moved() { placeMenus(); }
      // A wheel over the label editor scrolls only its buttons; it never
      // reaches the list behind, which would move the field and close it.
      function wheel(e) {
        var t = e.target, menu = t && t.closest && t.closest(kMenu + '[data-winv-place]');
        if (!menu || !menu.parentNode.classList.contains('winv-preview-editing')) return;
        var region = t.closest('.winv-preview-editor-buttons'), dy = e.deltaY || 0;
        if (region && dy && (dy > 0 ? region.scrollTop + region.clientHeight < region.scrollHeight - 1 : region.scrollTop > 0)) return;
        e.preventDefault();
      }
      paint();
      S.themeLight = function (on) {
        var before = colors();
        config.lightTheme = on;
        if (colors() === before && highContrast() === contrast) return;
        paint(); schedule();
      };
      document.body.classList.add('winv-theme');
      document.addEventListener('scroll',moved,true);
      document.addEventListener('load',loaded,true);
      document.addEventListener('contextmenu',contextMenu,true);
      document.addEventListener('mousedown',outsideClick,true);
      document.addEventListener('click',planClear,true);
      ['mousedown','mouseup','keydown'].forEach(function (n) { document.addEventListener(n,press,true); });
      document.addEventListener('focusin',revealFocus,true);
      document.addEventListener('wheel',wheel,{capture:true,passive:false});
      window.addEventListener('resize',schedule);
      S.subs.push({dispose:function () {
        disposed = true;
        S.themeLight = null;
        document.removeEventListener('scroll',moved,true);
        document.removeEventListener('load',loaded,true);
        document.removeEventListener('contextmenu',contextMenu,true);
        document.removeEventListener('mousedown',outsideClick,true);
        document.removeEventListener('click',planClear,true);
        ['mousedown','mouseup','keydown'].forEach(function (n) { document.removeEventListener(n,press,true); });
        document.removeEventListener('focusin',revealFocus,true);
        document.removeEventListener('wheel',wheel,{capture:true,passive:false});
        window.removeEventListener('resize',schedule);
        update(null,[]); remove(style); remove(footer);
        document.body.classList.remove('winv-theme');
        document.body.style.removeProperty('--winv-theme-top');
        document.body.style.removeProperty('--winv-theme-bottom');
      }});
      return {update:update,settle:settleMoves,navigate:navigate,place:placeMenus,reserved:reserved,editorRoom:roomOf,rulerMarkup:rulerMarkup,linesOf:linesOf,undrawn:undrawn};
    }

    var theme = config.theme ? installTheme() : null;

    function pass() {
      var emptyHeader = null;
      var found = null, activeHeader = null, activeEvl = null, searchInput = null;
      each('.category-header-container', null, function (header) {
        // The lists are rendered with foreach ... as: 'expandedViewList', so
        // the list is a context variable (and the data itself).
        var context = ko.contextFor(header);
        var evl = context && (context.expandedViewList || context.$data);
        if (config.maxItems && isEmptyHistory(evl)) emptyHeader = header;
        var headerConfig = evl && evl.config && evl.config.header;
        if (!headerConfig || ko.unwrap(headerConfig.template) !== kClipboardHeader) return;
        found = evl;
        activeHeader = header;
        activeEvl = evl;
        searchInput = updateHeader(header, evl);
      });
      watch(found);
      S.clipboardHeader = activeHeader;
      if (!activeHeader) S.searchInput = null;
      if (S.previewEditor && (!document.documentElement.contains(S.previewEditor.row) ||
          !document.documentElement.contains(S.previewEditor.element)) && !S.previewEditor.reattach()) S.previewEditor.close();

      if (found) syncPreviewLabels(ko.unwrap(found.items) || []);

      var queryLower = (config.clipboardSearch && S.query) ? S.query.toLowerCase() : '';
      var active = document.activeElement, focusLost = false, visibleItems = [];
      each(kItemSelector, null, function (li) {
        var item = ko.dataFor(li);
        if (!item || !ko.isObservable(item.isPinned)) return;
        if (customLines || li.classList.contains('winv-text-card')) markTextCard(li);
        var hideByPin = S.pinnedOnly && !item.isPinned.peek();
        var hideBySearch = queryLower.length > 0 && getItemText(li).toLowerCase().indexOf(queryLower) < 0;
        if (hideByPin || hideBySearch) {
          if (active && typeof li.contains === 'function' && li.contains(active)) focusLost = true;
          hideItem(li);
        } else {
          showItem(li);
          visibleItems.push(li);
          if (config.quickPaste && visibleItems.length <= 9) {
            var idxStr = String(visibleItems.length);
            if (li.getAttribute('data-winv-index') !== idxStr) li.setAttribute('data-winv-index', idxStr);
          } else if (li.hasAttribute('data-winv-index')) {
            li.removeAttribute('data-winv-index');
          }
        }
      });
      S.visibleItems = visibleItems;
      if (theme) theme.update(activeHeader, visibleItems);

      if (activeHeader && activeEvl) {
        updateEmptyState(activeHeader, activeEvl, visibleItems.length);
      }
      fitPanel(activeHeader || emptyHeader, activeHeader ? visibleItems : []);

      if (!activeHeader || !isElementVisible(activeHeader)) {
        S.pasteChord = null;
        stopSearchDelegation();
      }
      if (!S.previewEditor && config.clipboardSearch && S.focusSearch && searchInput && isElementVisible(activeHeader)) {
        if (document.activeElement !== searchInput && typeof searchInput.focus === 'function') {
          searchInput.focus();
        }
        startSearchDelegation(searchInput);
        if (Date.now() < (S.focusSearchUntil || 0)) {
          armFocusRetry();
        } else {
          S.focusSearch = false;
        }
      } else if (clipboardAcceptsShortcuts() && (focusLost || (S.pinnedOnly && S.focusPinned && !config.clipboardSearch))) {
        // A focused row can disappear when unpinned or filtered out.
        S.focusPinned = false;
        var nextFocus = visibleItems[0] || searchInput;
        if (nextFocus && typeof nextFocus.focus === 'function') nextFocus.focus();
      }
      // Menu cells added in this pass change the menu's size.
      if (theme) theme.place();
      if (S.previewEditor) S.previewEditor.checkPosition();
    }

    function onMouseDown(e) {
      var s = window.__winvPanelTweaks;
      if (s && s.focusSearch && e.target !== s.searchInput) {
        s.focusSearch = false;
      }
    }

    function onKeyDown(e) {
      var s = window.__winvPanelTweaks;
      if (!s || !clipboardAcceptsShortcuts()) return;
      var kc = e.keyCode || 0;

      if (theme && theme.navigate(e, kc)) return;

      // Cancel pending auto-focus if the user manually navigates with Tab.
      if (kc === 9 || e.key === 'Tab') {
        s.focusSearch = false;
      }

      // Alt+1 through Alt+9 (top row or Numpad) quick-paste the matching visible item.
      if (config.quickPaste && e.altKey && !e.ctrlKey && !e.metaKey && !e.shiftKey && queueQuickPaste(kc, e.key)) {
        e.preventDefault();
        e.stopPropagation();
        return;
      }
      if (s.pasteChord) s.pasteChord.row = null;

      // Ctrl+F or '/' jumps focus back to the clipboard search input.
      if (config.clipboardSearch && s.searchInput) {
        if (s.query && !e.altKey && (kc === 27 || e.key === 'Escape' || e.key === 'Esc') &&
            (e.target === s.searchInput || s.visibleItems.indexOf(e.target) >= 0)) {
          e.preventDefault();
          e.stopPropagation();
          consumeKeyRelease(e.key);
          clearSearch(s.searchInput);
          return;
        }
        var isCtrlF = e.ctrlKey && !e.altKey && !e.metaKey && !e.shiftKey && (kc === 70 || e.key === 'f' || e.key === 'F');
        var isSlash = !e.ctrlKey && !e.altKey && !e.metaKey && (e.key === '/' || (!e.shiftKey && kc === 191)) && !isEditable(e.target);
        if (isCtrlF || isSlash) {
          e.preventDefault();
          e.stopPropagation();
          if (typeof s.searchInput.focus === 'function') s.searchInput.focus();
          if (typeof s.searchInput.select === 'function') s.searchInput.select();
          startSearchDelegation(s.searchInput);
        }
      }
    }

    function onKeyUp(e) {
      releaseQuickPaste(e.key === 'Alt' ? 18 : e.keyCode);
    }
    document.addEventListener('keydown', onKeyDown, true);
    document.addEventListener('keyup', onKeyUp, true);
    document.addEventListener('mousedown', onMouseDown, true);
    var observer = new MutationObserver(observed);
    observer.observe(document.body, { childList: true, subtree: true, characterData: !!config.clipboardSearch || customLines,
      attributes: true, attributeFilter: ['tabindex', 'aria-label'] });
    S.pinnedPass = schedule;
    S.runPassSync = pass;
    S.subs.push({ dispose: function () {
      // Rows the observer has not been told of yet are recorded as masked too,
      // or unloading would not know that they need their names back.
      if (labelsEnabled) maskLabeledRows();
      document.removeEventListener('keydown', onKeyDown, true);
      document.removeEventListener('keyup', onKeyUp, true);
      document.removeEventListener('mousedown', onMouseDown, true);
      observer.disconnect();
      if (pinWatch) pinWatch.dispose();
      if (itemWatch) itemWatch.dispose();
      if (timer) clearTimeout(timer);
      if (focusTimer) clearTimeout(focusTimer);
      S.pinnedPass = null;
      S.runPassSync = null;
    } });
    // Installed Windows replaces viewLists with a message view for the final
    // deletion, leaving the old list.items intact and resetting its header to
    // the generic template. Its config retains ClipboardHistory datasource=7.
    // ClipboardHistoryEmpty=2 is authoritative; [] and new lists can be reloads.
    // Observe the result instead of wrapping selection/paste or native actions.
    if (labelsEnabled && expandedView && ko.isObservable(expandedView.viewLists)) {
      S.subs.push(ko.computed(function () {
        var views = ko.unwrap(expandedView.viewLists) || [];
        if (views.some(isEmptyHistory)) clearAllPreviewLabels();
        else reconcilePreviewLabels(views);
        schedule();
      }));
    }
    if (labelsEnabled) {
      if (expandedView && ko.isObservable(expandedView.viewLists)) {
        wrapNamesOf(expandedView.viewLists.peek());
        S.subs.push(expandedView.viewLists.subscribe(wrapNamesOf, null, 'spectate'), { dispose: unwatchNames });
      }
      // Rows drawn just before this run were not seen by its observer.
      maskLabeledRows();
    }
    schedule();
  }

  function install() {
    if (typeof ko === 'undefined') return false;
    var container = document.getElementById('navigation-menu-container');
    var root = container && ko.dataFor(container);
    var nav = root && root.navigationMenuViewModel;
    if (!nav || !nav.navigationMenuItems) return false;

    hookSizeInfo(root.viewDimensionsProvider);
    hookDelegationModel(root.delegationModel);
    if (config.maxItems || config.pinnedView || config.clipboardSearch || config.quickPaste || customLines) {
      installPinned(root.expandedViewModel, root.delegationModel);
    } else {
      clearPinned();
    }

    // Hide the tab row while Clipboard is the only tab left and it is the
    // current view. Win+. still selects Emoji, so the row (with Clipboard)
    // comes back there. The hidden attribute also tells the page's keyboard
    // handler to skip the row.
    var row = container.parentNode;
    while (row && row !== document.body && !(row.classList && row.classList.contains('expanded-view-navigation'))) {
      row = row.parentNode;
    }
    if (row === document.body) row = null;
    function otherTab() {
      return (ko.unwrap(nav.navigationMenuItems) || []).some(function (item) {
        return baseId(ko.unwrap(item.id)) !== 'clipboard' && !!ko.unwrap(item.isSelected);
      });
    }
    S.otherTab = otherTab;
    function updateTabRow() {
      if (!row) return;
      var hide = !!config.hideTabRow && !otherTab();
      if (hide === row.hasAttribute('data-winv-hidden-row')) return;
      if (hide) {
        row.setAttribute('data-winv-hidden-row', '');
        row.hidden = true;
      } else {
        row.removeAttribute('data-winv-hidden-row');
        row.hidden = false;
      }
    }

    var itemSubs = [];
    function apply() {
      itemSubs.forEach(function (s) { s.dispose(); });
      itemSubs = [];
      (ko.unwrap(nav.navigationMenuItems) || []).forEach(function (item) {
        var flag = item.shouldBeHidden;
        if (!ko.isWriteableObservable(flag)) return;
        var id = baseId(ko.unwrap(item.id));
        if (isTarget(id)) {
          if (!flag.peek()) { flag(true); S.changed[id] = true; }
          itemSubs.push(flag.subscribe(function (v) { if (!v) flag(true); }));
        } else if (S.changed[id]) {
          flag(false);
          delete S.changed[id];
        }
        if (config.hideTabRow && ko.isObservable(item.isSelected)) {
          itemSubs.push(item.isSelected.subscribe(updateTabRow));
        }
        // A theme's title names the view.
        if (config.theme && ko.isObservable(item.isSelected)) {
          itemSubs.push(item.isSelected.subscribe(function () { if (S.pinnedPass) S.pinnedPass(); }));
        }
      });
      updateTabRow();
    }
    apply();
    S.subs.push({ dispose: function () {
      itemSubs.forEach(function (s) { s.dispose(); });
      itemSubs = [];
      S.otherTab = null;
      if (row && row.hasAttribute('data-winv-hidden-row')) {
        row.removeAttribute('data-winv-hidden-row');
        row.hidden = false;
      }
    } });
    if (ko.isObservable(nav.navigationMenuItems)) {
      S.subs.push(nav.navigationMenuItems.subscribe(apply));
    }
    return true;
  }

  if (!install()) {
    var tries = 0;
    S.timer = setInterval(function () {
      if (install() || ++tries > 100) { clearInterval(S.timer); S.timer = 0; }
    }, 200);
    return 'waiting';
  }
  if (!hidden.length && !config.maxItems && !config.keepScale && !config.pinnedView && !config.clipboardSearch && !config.quickPaste &&
      !customLines && (!config.itemScale || config.itemScale === 100)) {
    // Everything was restored: drop the subscriptions and the state.
    S.subs.forEach(function (s) { s.dispose(); });
    delete window.__winvPanelTweaks;
    return 'removed';
  }
  return 'installed';
})(%CONFIG%))JS";

std::wstring BuildScript(const std::wstring& pageConfig) {
    std::wstring script = kScriptTemplate;
    script.replace(script.find(L"%CONFIG%"), 8, pageConfig);
    return script;
}

////////////////////////////////////////////////////////////////////////////////
// Preview metadata belongs to the mod. Slot names never contain history IDs.
// Each value holds one bounded ID/label pair, below Windhawk's value-size limit.
constexpr int kMaxPreviewLabels = 256;
constexpr size_t kMaxPreviewIdLength = 256;
constexpr size_t kMaxPreviewLabelLength = 160;
constexpr std::wstring_view kPreviewNotifyPrefix = L"winv-panel-tweaks.preview:";
std::mutex g_previewStorageMutex;
std::wstring g_previewStoragePrefix;
// Random per injected script; a bridge message must carry it.
std::wstring g_previewToken;

void InitializePreviewStorage() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return;
    DWORD bytes = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &bytes);
    std::vector<BYTE> data(bytes);
    bool obtained = bytes && GetTokenInformation(token, TokenUser, data.data(), bytes, &bytes);
    CloseHandle(token);
    if (!obtained) return;
    LPWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(data.data())->User.Sid, &sid)) return;
    g_previewStoragePrefix = std::wstring(L"PreviewLabels.") + sid + L".";
    LocalFree(sid);
}

std::wstring PreviewStorageName(std::wstring_view name) {
    return g_previewStoragePrefix + std::wstring(name);
}

struct PreviewLabelRecord {
    int slot;
    std::wstring id;
    std::wstring label;
};

bool IsPreviewString(std::wstring_view text, size_t limit) {
    return !text.empty() && text.size() <= limit &&
           std::none_of(text.begin(), text.end(), [](wchar_t c) {
               return c < L' ' || c == 0x7f;
           });
}

std::wstring PreviewSlotName(int slot) {
    return PreviewStorageName(L"PreviewLabel" + std::to_wstring(slot));
}

std::vector<PreviewLabelRecord> ReadPreviewLabels(int* slotCount) {
    *slotCount = g_previewStoragePrefix.empty() ? 0 : std::clamp(
                            Wh_GetIntValue(PreviewStorageName(L"PreviewLabelSlots").c_str(), 0),
                            0, kMaxPreviewLabels);
    std::vector<PreviewLabelRecord> records;
    for (int i = 0; i < *slotCount; i++) {
        wchar_t value[(kMaxPreviewIdLength + kMaxPreviewLabelLength) * 6 + 32] = {};
        auto name = PreviewSlotName(i);
        if (!Wh_GetStringValue(name.c_str(), value, ARRAYSIZE(value))) continue;
        try {
            auto pair = wj::JsonArray::Parse(value);
            if (pair.Size() != 2) continue;
            std::wstring id(pair.GetStringAt(0)), label(pair.GetStringAt(1));
            if (!IsPreviewString(id, kMaxPreviewIdLength) ||
                !IsPreviewString(label, kMaxPreviewLabelLength)) continue;
            records.push_back({i, std::move(id), std::move(label)});
        } catch (...) { /* Ignore malformed records without affecting the panel. */ }
    }
    return records;
}

bool WritePreviewLabel(std::wstring_view id, std::wstring_view label) {
    if (g_previewStoragePrefix.empty() || !IsPreviewString(id, kMaxPreviewIdLength) ||
        (!label.empty() && !IsPreviewString(label, kMaxPreviewLabelLength))) {
        return false;
    }
    int count;
    auto records = ReadPreviewLabels(&count);
    wj::JsonArray pair;
    pair.Append(wj::JsonValue::CreateStringValue(id));
    pair.Append(wj::JsonValue::CreateStringValue(label));
    auto value = pair.Stringify();
    auto found = std::find_if(records.begin(), records.end(),
                              [&](auto const& record) { return record.id == id; });
    if (found != records.end()) {
        if (found->label == label) return true;
        auto name = PreviewSlotName(found->slot);
        if (label.empty()) return Wh_DeleteValue(name.c_str());
        return Wh_SetStringValue(name.c_str(), value.c_str());
    }
    if (label.empty()) return true;
    int slot = 0;
    while (slot < count && std::any_of(records.begin(), records.end(),
           [&](auto const& record) { return record.slot == slot; })) slot++;
    if (slot == kMaxPreviewLabels) return false;
    auto name = PreviewSlotName(slot);
    if (!Wh_SetStringValue(name.c_str(), value.c_str())) return false;
    if (slot < count || Wh_SetIntValue(PreviewStorageName(L"PreviewLabelSlots").c_str(), count + 1)) return true;
    Wh_DeleteValue(name.c_str());
    return false;
}

bool ClearPreviewLabels() {
    if (g_previewStoragePrefix.empty()) return false;
    int count;
    auto records = ReadPreviewLabels(&count);
    bool ok = true;
    for (auto const& record : records) {
        if (!Wh_DeleteValue(PreviewSlotName(record.slot).c_str())) ok = false;
    }
    return ok && Wh_SetIntValue(PreviewStorageName(L"PreviewLabelSlots").c_str(), 0);
}

wj::JsonObject PreviewLabelsObject() {
    int count;
    wj::JsonObject labels;
    for (auto const& record : ReadPreviewLabels(&count)) {
        labels.Insert(record.id, wj::JsonValue::CreateStringValue(record.label));
    }
    return labels;
}

// JSON is also embedded in an eval argument. Escape JS line separators, which
// are valid JSON characters but terminate string literals in legacy EdgeHTML.
std::wstring PreviewJson(wj::JsonObject const& object) {
    std::wstring result;
    for (wchar_t c : object.Stringify()) {
        if (c == 0x2028) result += L"\\u2028";
        else if (c == 0x2029) result += L"\\u2029";
        else result += c;
    }
    return result;
}

// What a theme draws in the title row: a text at the left and a shortcut at the
// right, inset from the panel's sides. "frame" also draws the top of the
// theme's double frame, "caps" shows the shortcut as key caps and "plain" is
// small text. second is the caps' border or the plain shortcut's color.
struct TitleLook {
    std::wstring style;
    winrt::Windows::UI::Color ink{};
    winrt::Windows::UI::Color second{};
    int inset = 0;
    std::wstring text;
    std::wstring note;
};

// What the page reports about the panel: its fitted height with how it was
// measured (names and numbers only), or the theme's background color and what it
// shows in the title row.
struct PanelReport {
    bool pressed = false, reportsPresses = false;
    int height = -1;
    std::wstring parts;
    std::optional<winrt::Windows::UI::Color> color;
    TitleLook title;
    // High contrast: the title row keeps Windows' colors.
    bool unpainted = false;
};

// A theme color from the page: #rrggbb or rgba(r,g,b,a).
std::optional<winrt::Windows::UI::Color> ParseThemeColor(std::wstring const& text) {
    unsigned r, g, b;
    double alpha = 1;
    int end = -1;
    bool hex = text.size() == 7 && text[0] == L'#' &&
               std::all_of(text.begin() + 1, text.end(), [](wchar_t c) { return std::iswxdigit(c); }) &&
               swscanf_s(text.c_str(), L"#%2x%2x%2x%n", &r, &g, &b, &end) == 3;
    if (!hex && (text.size() > 32 ||
                 swscanf_s(text.c_str(), L"rgba(%u,%u,%u,%lf)%n", &r, &g, &b, &alpha, &end) != 4)) {
        return std::nullopt;
    }
    if (end != static_cast<int>(text.size()) || r > 255 || g > 255 || b > 255 ||
        !(alpha >= 0 && alpha <= 1)) {
        return std::nullopt;
    }
    return winrt::Windows::UI::Color{static_cast<uint8_t>(std::lround(alpha * 255)),
                                     static_cast<uint8_t>(r), static_cast<uint8_t>(g),
                                     static_cast<uint8_t>(b)};
}

// "style|#rrggbb|#rrggbb|inset|text|note", with short texts of printable ASCII or
// a block cursor.
std::optional<TitleLook> ParseTitleLook(std::wstring_view value) {
    if (value.size() > 96) return std::nullopt;
    std::vector<std::wstring> fields(1);
    for (wchar_t c : value) {
        if (c == L'|') fields.emplace_back();
        else if ((c >= 0x20 && c < 0x7F) || c == 0x2588) fields.back() += c;
        else return std::nullopt;
    }
    if (fields.size() != 6 || (fields[0] != L"frame" && fields[0] != L"caps" && fields[0] != L"plain")) {
        return std::nullopt;
    }
    auto ink = ParseThemeColor(fields[1]), second = ParseThemeColor(fields[2]);
    auto const& inset = fields[3];
    if (!ink || !second || inset.empty() || inset.size() > 3 ||
        inset.find_first_not_of(L"0123456789") != inset.npos) {
        return std::nullopt;
    }
    return TitleLook{fields[0], *ink, *second, std::stoi(inset), fields[4], fields[5]};
}

// How the page measured a fitted height: the names below, each followed by a
// number. Nothing else reaches the log.
bool ValidFittedParts(std::wstring_view parts) {
    static constexpr std::wstring_view kNames[] = {L"title", L"rows", L"end", L"missing",
                                                   L"hints", L"scroll", L"below", L"page"};
    if (parts.size() > 200) return false;
    bool name = true;
    while (!parts.empty()) {
        auto space = parts.find(L' ');
        auto word = parts.substr(0, space);
        if (name ? std::find(std::begin(kNames), std::end(kNames), word) == std::end(kNames)
                 : word.empty() || word.find_first_not_of(L"-.0123456789") != word.npos) {
            return false;
        }
        name = !name;
        parts = space == parts.npos ? std::wstring_view() : parts.substr(space + 1);
    }
    return name;
}

std::wstring HandlePreviewStoreMessage(std::wstring_view message, PanelReport* panel = nullptr) {
    if (!message.starts_with(kPreviewNotifyPrefix) || message.size() > 4096) return {};
    try {
        auto request = wj::JsonObject::Parse(message.substr(kPreviewNotifyPrefix.size()));
        double serial = request.GetNamedNumber(L"request");
        if (!(serial >= 1 && serial <= INT_MAX) || serial != static_cast<int>(serial)) return {};
        auto session = request.GetNamedString(L"session");
        if (!IsPreviewString(session, 64)) return {};
        std::lock_guard lock(g_previewStorageMutex);
        // Only the script this mod injected knows the current token.
        if (g_previewToken.empty() || request.GetNamedString(L"token") != g_previewToken) return {};
        auto op = request.GetNamedString(L"op");
        bool ok = false;
        wj::JsonObject reply;
        if ((op == L"press" || op == L"presses") && panel) {
            (op == L"press" ? panel->pressed : panel->reportsPresses) = true;
            return {};
        }
        if (op == L"height" && panel) {
            double height = request.GetNamedNumber(L"height");
            auto parts = request.GetNamedString(L"label");
            if (height >= 0 && height <= INT_MAX && height == static_cast<int>(height) &&
                ValidFittedParts(parts)) {
                panel->height = static_cast<int>(height);
                panel->parts = parts;
                ok = true;
            }
        } else if (op == L"paint" && panel) {
            auto label = request.GetNamedString(L"label"), id = request.GetNamedString(L"id");
            auto color = ParseThemeColor(std::wstring(label));
            auto title = ParseTitleLook(std::wstring(id));
            if (label.empty() && id.empty()) {
                panel->unpainted = ok = true;
            } else if (color && title) {
                ok = true;
                panel->color = color;
                panel->title = *title;
            }
        } else if (op == L"hello") {
            ok = !g_previewStoragePrefix.empty();
            reply.Insert(L"labels", PreviewLabelsObject());
        } else if (op == L"set") {
            ok = WritePreviewLabel(request.GetNamedString(L"id"), request.GetNamedString(L"label"));
        } else if (op == L"clear") {
            ok = ClearPreviewLabels();
        } else {
            return {};
        }
        reply.Insert(L"request", wj::JsonValue::CreateNumberValue(serial));
        reply.Insert(L"session", wj::JsonValue::CreateStringValue(session));
        reply.Insert(L"ok", wj::JsonValue::CreateBooleanValue(ok));
        return L"(function(){if(location.protocol !== 'https:' || "
               L"location.hostname !== 'inputsuggestions.msdxcdn.microsoft.com' || "
               L"!location.pathname.endsWith('/WindowsInternal.ComposableShell.Experiences.SuggestionUI.min.html')) return;"
               L"return window.__winvPanelTweaks && window.__winvPanelTweaks.previewStoreResult && window.__winvPanelTweaks.previewStoreResult(" +
               PreviewJson(reply) + L");})()";
    } catch (...) {
        // Ignore malformed messages and notifications owned by Windows.
        return {};
    }
}

bool IsLightMode() {
    try {
        using namespace winrt::Windows::UI::ViewManagement;
        return UISettings().GetColorValue(UIColorType::Background).R > 127;
    } catch (...) {
        return false;
    }
}

// Labels and the bridge token go only to the known panel page. Elsewhere the
// other tweaks still run, without labels.
std::wstring CurrentScript(bool panelPage) {
    std::lock_guard lock(g_settingsMutex);
    auto config = g_pageConfig;
    if (panelPage) {
        std::lock_guard storageLock(g_previewStorageMutex);
        std::random_device random;
        wchar_t token[33];
        swprintf_s(token, L"%08x%08x%08x%08x", random(), random(), random(), random());
        g_previewToken = token;
        if (!g_theme.empty()) {
            try {
                using namespace winrt::Windows::UI::ViewManagement;
                UISettings ui;
                if (ui.AnimationsEnabled()) config.insert(config.size() - 1, L",animations:true");
            } catch (...) {
                // Without transitions on older hosts.
            }
            if (IsLightMode()) config.insert(config.size() - 1, L",lightTheme:true");
        }
        config.insert(config.size() - 1, std::wstring(L",labelToken:'") + token +
                      L"',labels:" + PreviewJson(PreviewLabelsObject()));
    }
    return BuildScript(config);
}

// Runs each time the panel opens (TryShow): sets whether only pinned items are
// shown, clears any previous search query, and asks the search box to take
// focus when the Clipboard view is open. Windows may have switched between its
// light and dark mode since the panel last opened. May run before the main
// script has installed (both share window.__winvPanelTweaks).
std::wstring PanelOpenScript(bool pinnedOnly) {
    return std::wstring(LR"JS((function (on, light) {
  var S = window.__winvPanelTweaks || (window.__winvPanelTweaks = { subs: [], changed: {} });
  if (S.themeLight) S.themeLight(light);
  S.pinnedOnly = on;
  S.focusPinned = on;
  S.query = '';
  if (S.queryObs) S.queryObs('');
  S.pasteChord = null;
  S.focusSearch = true;
  S.focusSearchUntil = Date.now() + 250;
  if (S.pinnedPass) S.pinnedPass();
})()JS") +
           (pinnedOnly ? L"true" : L"false") + (IsLightMode() ? L",true)" : L",false)");
}

////////////////////////////////////////////////////////////////////////////////
// The panel's WebView.
//
// The WebView is found from the ResetControlSize hook, which InputApp.dll
// calls on the panel's UI thread each time the panel opens. Its state below is
// only touched on that thread; other threads get there through
// RunOnPanelThread.

std::atomic<bool> g_unloading;

// The panel's UI thread, once the WebView was found there.
std::atomic<DWORD> g_panelThreadId;

winrt::weak_ref<wuxc::WebView> g_webView;
winrt::event_token g_navigationCompletedToken;
winrt::event_token g_previewNavigationToken;
winrt::event_token g_sizeChangedToken;

constexpr std::wstring_view kPreviewMessageUri =
    L"about:blank#winv-panel-tweaks.preview:";

bool IsPreviewPanelUri(wf::Uri const& uri) {
    return uri && uri.SchemeName() == L"https" &&
           uri.Host() == L"inputsuggestions.msdxcdn.microsoft.com" &&
           std::wstring_view(uri.Path()).ends_with(
               L"/WindowsInternal.ComposableShell.Experiences.SuggestionUI.min.html");
}

// No completion handler is attached, so nothing from the mod is left on the
// async operation.
void RunScript(wuxc::WebView const& webView, std::wstring const& script) {
    try {
        webView.InvokeScriptAsync(L"eval", {winrt::hstring(script)});
    } catch (...) {
        Wh_Log(L"InvokeScriptAsync error %08X", winrt::to_hresult());
    }
}

// Set once the current page script has said that it reports mouse presses, and
// the time of the last press on the panel, reported by the page or by XAML. Both
// are used only on the panel's thread.
bool g_pageReportsPresses;
ULONGLONG g_panelPressTime;

void ApplyScript(wuxc::WebView const& webView) {
    g_pageReportsPresses = false;
    RunScript(webView, CurrentScript(IsPreviewPanelUri(webView.Source())));
}

wuxc::WebView FindWebView(wux::DependencyObject const& element) {
    if (auto webView = element.try_as<wuxc::WebView>()) {
        return webView;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        if (auto webView =
                FindWebView(wuxm::VisualTreeHelper::GetChild(element, i))) {
            return webView;
        }
    }
    return nullptr;
}

// Themes draw their own header, so Windows' "Emoji and more" title is hidden
// while one is active. InputApp sizes the WebView to the panel's height minus
// that row whether the row is shown or not, so the row keeps its place: its
// contents are collapsed and it takes the theme's background color, which the
// page sends. The theme's title is drawn there in an element of the mod's own
// that is removed again; Windows' elements are only collapsed. The close button
// stays, drawn for a light or dark background as the theme needs; what shares
// its container turns transparent instead, so the button keeps its place. The
// row is found by the names InputApp gives the title text and close button,
// looking at the WebView's ancestors and their other children, so an unknown
// layout leaves the panel alone. The elements are kept, not only weakly
// referenced: XAML recreates the objects of elements nobody holds, and a weak
// reference to one that is still in the tree then finds nothing to restore.
struct HiddenTitlePart {
    wux::FrameworkElement element{nullptr};
    double height;
    wuxm::Brush background{nullptr};
    std::vector<std::pair<wux::UIElement, wux::Visibility>> children;
    std::vector<std::pair<wux::UIElement, double>> faded;
    wux::FrameworkElement close{nullptr};
    wux::ElementTheme closeTheme = wux::ElementTheme::Default;
};
// These references and g_titleFrame belong to the panel's UI thread, which alone
// may release them. No destructor does it: at process exit that thread is gone,
// and on unload it may be out of reach. They are leaked then.
[[clang::no_destroy]] std::optional<std::vector<HiddenTitlePart>> g_hiddenTitle{std::in_place};
// The grid that holds the title row and the WebView, for the layout log.
winrt::weak_ref<wux::FrameworkElement> g_titleGrid;
// The theme's background color, once the page has sent it.
std::optional<winrt::Windows::UI::Color> g_titleColor;
// What the theme shows in the title row, and the mod's element there.
TitleLook g_titleLook;
[[clang::no_destroy]] wuxc::Grid g_titleFrame{nullptr};
// The WebView's own background while a light theme replaces it.
std::optional<winrt::Windows::UI::Color> g_nativePageColor;

bool ContainsTitle(wux::DependencyObject const& element) {
    if (auto named = element.try_as<wux::FrameworkElement>()) {
        auto name = named.Name();
        if (name == L"SuggestionUIContainerTitleTextPanel" ||
            name == L"SuggestionUIContainerTitleText" ||
            name == L"SuggestionUIContainerCloseButton") {
            return true;
        }
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        if (ContainsTitle(wuxm::VisualTreeHelper::GetChild(element, i))) {
            return true;
        }
    }
    return false;
}

wux::FrameworkElement FindCloseButton(wux::DependencyObject const& element) {
    auto named = element.try_as<wux::FrameworkElement>();
    if (named && named.Name() == L"SuggestionUIContainerCloseButton") return named;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        if (auto found = FindCloseButton(wuxm::VisualTreeHelper::GetChild(element, i))) return found;
    }
    return nullptr;
}

// Fades what stands beside the close button, up to the title part's child that
// holds it.
void FadeBesideClose(HiddenTitlePart& part, wux::DependencyObject const& container) {
    int count = wuxm::VisualTreeHelper::GetChildrenCount(container);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(container, i).try_as<wux::UIElement>();
        if (!child || child == part.close) continue;
        if (FindCloseButton(child)) {
            FadeBesideClose(part, child);
            continue;
        }
        if (std::none_of(part.faded.begin(), part.faded.end(),
                         [&](auto const& known) { return known.first == child; })) {
            part.faded.emplace_back(child, child.Opacity());
        }
        child.Opacity(0);
    }
}

// How much of the row's end the close button takes, or 0 while it doesn't show.
double CloseButtonRoom(HiddenTitlePart const& part) {
    auto const& close = part.close;
    if (!close || close.Visibility() == wux::Visibility::Collapsed) return 0;
    if (!(close.ActualWidth() > 0)) part.element.UpdateLayout();
    double width = part.element.ActualWidth();
    double room = width - close.TransformToVisual(part.element).TransformPoint({0, 0}).X;
    return close.ActualWidth() > 0 && room > 0 && room < width / 2 ? room : 0;
}

// The background of a title part that has one: a panel, border or control.
wuxm::Brush PartBackground(wux::FrameworkElement const& element) {
    if (auto panel = element.try_as<wuxc::Panel>()) return panel.Background();
    if (auto border = element.try_as<wuxc::Border>()) return border.Background();
    if (auto control = element.try_as<wuxc::Control>()) return control.Background();
    return nullptr;
}

void SetPartBackground(wux::FrameworkElement const& element, wuxm::Brush const& brush) {
    if (auto panel = element.try_as<wuxc::Panel>()) {
        panel.Background(brush);
    } else if (auto border = element.try_as<wuxc::Border>()) {
        border.Background(brush);
    } else if (auto control = element.try_as<wuxc::Control>()) {
        control.Background(brush);
    }
}

void RemoveTitleFrame() {
    auto frame = std::exchange(g_titleFrame, nullptr);
    if (!frame) return;
    if (auto panel = wuxm::VisualTreeHelper::GetParent(frame).try_as<wuxc::Panel>()) {
        uint32_t index;
        if (panel.Children().IndexOf(frame, index)) panel.Children().RemoveAt(index);
    }
}

wuxc::TextBlock TitleText(std::wstring const& text, wchar_t const* font, double size,
                          winrt::Windows::UI::Color color) {
    wuxc::TextBlock block;
    block.Text(text);
    block.FontFamily(wuxm::FontFamily(font));
    block.FontSize(size);
    block.IsTextScaleFactorEnabled(false);
    block.Foreground(wuxm::SolidColorBrush(color));
    block.VerticalAlignment(wux::VerticalAlignment::Center);
    // Decoration only: screen readers already get the panel's own name.
    wux::Automation::AutomationProperties::SetAccessibilityView(
        block, wux::Automation::Peers::AccessibilityView::Raw);
    return block;
}

// The theme's title, over the whole title row. The page draws the sides and
// the bottom of a frame at the same distances from the panel's edge, with
// lines as many whole screen pixels wide. The shortcut ends before the close
// button, which takes closeRoom of the row's end.
wuxc::Grid MakeTitleFrame(TitleLook const& look, double scale, double closeRoom) {
    wuxc::Grid frame;
    frame.Name(L"WinvPanelTweaksTitle");
    frame.IsHitTestVisible(false);
    bool framed = look.style == L"frame", caps = look.style == L"caps";
    if (framed) {
        double line = std::max(1.0, std::floor(scale)) / scale;
        for (double inset : {4.0, 8.0}) {
            wuxc::Border border;
            border.Margin({inset, inset, inset, 0});
            border.BorderThickness({line, line, line, 0});
            border.BorderBrush(wuxm::SolidColorBrush(look.ink));
            frame.Children().Append(border);
        }
    }
    auto font = framed ? L"Consolas" : L"Segoe UI Variable Text, Segoe UI";
    double size = look.style == L"plain" ? 12 : 14;
    // Lined up with Windows' tabs, the header and the shortcuts in the rows.
    wux::Thickness margin{double(look.inset), framed ? 10.0 : 8.0, double(look.inset), 0};
    auto text = TitleText(look.text, font, size, look.ink);
    if (caps) text.FontWeight({600});
    text.HorizontalAlignment(wux::HorizontalAlignment::Left);
    text.Margin(margin);
    frame.Children().Append(text);
    if (look.note.empty()) return frame;
    if (closeRoom > 0) margin.Right = std::max(margin.Right, closeRoom + 6);
    if (caps) {
        wuxc::StackPanel keys;
        keys.Orientation(wuxc::Orientation::Horizontal);
        keys.Spacing(4);
        keys.HorizontalAlignment(wux::HorizontalAlignment::Right);
        keys.VerticalAlignment(wux::VerticalAlignment::Center);
        keys.Margin(margin);
        for (size_t start = 0; start <= look.note.size();) {
            auto end = std::min(look.note.find(L'+', start), look.note.size());
            auto key = TitleText(look.note.substr(start, end - start), font, 12, look.ink);
            key.HorizontalAlignment(wux::HorizontalAlignment::Center);
            wuxc::Border cap;
            cap.MinWidth(20);
            cap.Height(20);
            cap.Padding({5, 0, 5, 1});
            cap.BorderThickness({1, 1, 1, 1});
            cap.BorderBrush(wuxm::SolidColorBrush(look.second));
            cap.CornerRadius({4, 4, 4, 4});
            cap.Child(key);
            keys.Children().Append(cap);
            start = end + 1;
        }
        frame.Children().Append(keys);
    } else {
        auto note = TitleText(look.note, font, size, framed ? look.ink : look.second);
        note.HorizontalAlignment(wux::HorizontalAlignment::Right);
        note.Margin(margin);
        frame.Children().Append(note);
    }
    // No event handlers: nothing of the mod's code may stay behind on unload.
    return frame;
}

void PaintPanelTitle() {
    if (!g_titleColor) return;
    for (auto& part : *g_hiddenTitle) {
        if (auto element = part.element) {
            SetPartBackground(element, wuxm::SolidColorBrush(*g_titleColor));
        }
        if (part.close) {
            bool light = g_titleColor->R * 299 + g_titleColor->G * 587 + g_titleColor->B * 114 > 127500;
            part.close.RequestedTheme(light ? wux::ElementTheme::Light : wux::ElementTheme::Dark);
        }
    }
    RemoveTitleFrame();
    if (g_titleLook.style.empty()) return;
    for (auto& part : *g_hiddenTitle) {
        auto element = part.element;
        auto panel = element.try_as<wuxc::Panel>();
        if (!panel) continue;
        auto root = element.XamlRoot();
        double scale = root ? root.RasterizationScale() : 1;
        auto frame = MakeTitleFrame(g_titleLook, scale > 0 ? scale : 1, CloseButtonRoom(part));
        panel.Children().Append(frame);
        g_titleFrame = frame;
        break;
    }
}

void UnpaintPanelTitle() {
    RemoveTitleFrame();
    g_titleLook = {};
    g_titleColor.reset();
    for (auto& part : *g_hiddenTitle) {
        if (part.element) SetPartBackground(part.element, part.background);
        if (part.close) part.close.RequestedTheme(part.closeTheme);
    }
}

// The WebView shows its own background where the page has not painted yet, as
// when the panel grows. A light theme gives it the panel's color, or Windows'
// dark panel would show through there for a moment.
template <typename View>
void PaintPageBackground(View const& webView) {
    if (!webView) {
        g_nativePageColor.reset();
        return;
    }
    bool light;
    {
        std::lock_guard lock(g_settingsMutex);
        light = g_theme == L"compact" || g_theme == L"paper" || g_theme == L"neo";
    }
    if (light && g_titleColor && !g_unloading) {
        if (!g_nativePageColor) g_nativePageColor = webView.DefaultBackgroundColor();
        webView.DefaultBackgroundColor(*g_titleColor);
    } else if (g_nativePageColor) {
        webView.DefaultBackgroundColor(*g_nativePageColor);
        g_nativePageColor.reset();
    }
}

void PaintPageBackgroundSafely() {
    try {
        PaintPageBackground(g_webView.get());
    } catch (...) {
        Wh_Log(L"PaintPageBackground error %08X", winrt::to_hresult());
    }
}

void RestorePanelTitle() {
    RemoveTitleFrame();
    g_titleLook = {};
    for (auto& part : *g_hiddenTitle) {
        for (auto& [child, visibility] : part.children) child.Visibility(visibility);
        for (auto& [child, opacity] : part.faded) child.Opacity(opacity);
        if (part.close) part.close.RequestedTheme(part.closeTheme);
        if (part.element) {
            part.element.Height(part.height);
            SetPartBackground(part.element, part.background);
        }
    }
    g_hiddenTitle->clear();
    g_titleGrid = nullptr;
    g_titleColor.reset();
}

// Restores and forgets the title row state of the panel's previous WebView,
// also when its elements are gone. Elements are only touched on the thread
// that found them; on another thread the references are leaked, not released,
// and the new WebView's title row is looked up again.
void ForgetPanelTitle() {
    if (g_panelThreadId == GetCurrentThreadId()) PaintPageBackgroundSafely();
    else g_nativePageColor.reset();
    if (g_hiddenTitle->empty()) return;
    if (g_panelThreadId == GetCurrentThreadId()) {
        try {
            RestorePanelTitle();
        } catch (...) {
            Wh_Log(L"RestorePanelTitle error %08X", winrt::to_hresult());
        }
    } else {
        for (auto& part : *g_hiddenTitle) {
            winrt::detach_abi(part.element);
            winrt::detach_abi(part.background);
            winrt::detach_abi(part.close);
            for (auto& child : part.children) winrt::detach_abi(child.first);
            for (auto& child : part.faded) winrt::detach_abi(child.first);
        }
        winrt::detach_abi(g_titleFrame);
    }
    g_hiddenTitle->clear();
    g_titleGrid = nullptr;
    g_titleColor.reset();
    g_titleLook = {};
    g_titleFrame = nullptr;
}

void UpdatePanelTitle(wuxc::WebView const& webView) {
    bool themed;
    {
        std::lock_guard lock(g_settingsMutex);
        themed = !g_theme.empty();
    }
    if (!themed || g_unloading) {
        RestorePanelTitle();
        return;
    }
    if (g_hiddenTitle->empty()) {
        wux::DependencyObject child = webView;
        for (int depth = 0; depth < 12 && g_hiddenTitle->empty(); depth++) {
            auto parent = wuxm::VisualTreeHelper::GetParent(child);
            if (!parent) break;
            int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
            for (int i = 0; i < count; i++) {
                auto sibling = wuxm::VisualTreeHelper::GetChild(parent, i);
                auto element = sibling.try_as<wux::FrameworkElement>();
                if (sibling == child || !element || !ContainsTitle(sibling)) {
                    continue;
                }
                g_hiddenTitle->push_back({element, element.Height(),
                                          PartBackground(element)});
                if (auto grid = parent.try_as<wux::FrameworkElement>()) {
                    g_titleGrid = winrt::make_weak(grid);
                }
                Wh_Log(L"Hiding the title part %s at depth %d",
                       winrt::get_class_name(sibling).c_str(), depth);
            }
            child = parent;
        }
        if (g_hiddenTitle->empty()) {
            Wh_Log(L"The panel's title wasn't found");
            return;
        }
    }
    // The panel may show the title again when it reopens.
    for (auto& part : *g_hiddenTitle) {
        auto element = part.element;
        if (!element) continue;
        // Collapsed contents must not shrink the row.
        if (std::isnan(element.Height())) {
            double height = element.ActualHeight();
            element.Height(height > 0 ? height : kDefaultPanelHeight - kDefaultContentHeight);
        }
        int count = wuxm::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; i++) {
            auto child = wuxm::VisualTreeHelper::GetChild(element, i).try_as<wux::UIElement>();
            if (!child || child == g_titleFrame ||
                child.Visibility() == wux::Visibility::Collapsed) {
                continue;
            }
            if (auto close = FindCloseButton(child)) {
                if (!part.close) {
                    part.close = close;
                    part.closeTheme = close.RequestedTheme();
                }
                if (child != close) FadeBesideClose(part, child);
                continue;
            }
            // Windows may show a child again; its first state is what is restored.
            if (std::none_of(part.children.begin(), part.children.end(),
                             [&](auto const& known) { return known.first == child; })) {
                part.children.emplace_back(child, child.Visibility());
            }
            child.Visibility(wux::Visibility::Collapsed);
        }
    }
    PaintPanelTitle();
}

void UpdatePanelTitleSafely(wuxc::WebView const& webView) {
    // A panel on another thread must not touch or release this one's elements.
    if (g_panelThreadId != GetCurrentThreadId()) return;
    try {
        UpdatePanelTitle(webView);
    } catch (...) {
        Wh_Log(L"UpdatePanelTitle error %08X", winrt::to_hresult());
    }
    PaintPageBackgroundSafely();
}

// pageAbi is the ExpressiveSuggestionUIPage the hook was called for.
// Only the panel UI thread accesses the page and its last native request.
// Keep the original this pointer for ResetControlSize while the page is alive.
winrt::weak_ref<wux::DependencyObject> g_panelPage;
void* g_panelThis = nullptr;
wf::Size g_nativeSize{};
int g_fittedHeight = 0;
// How the page measured the fitted height, for the layout log.
std::wstring g_fittedParts;
void ApplyFittedHeight(int height);
void LogPanelLayout(wuxc::WebView const& webView);

void TrackPanelWebView(void* pageAbi) {
    if (g_unloading || g_webView.get()) {
        return;
    }
    // The previous WebView went away: its title row state must not carry over.
    ForgetPanelTitle();

    wf::IInspectable page;
    winrt::copy_from_abi(page, pageAbi);
    auto pageElement = page.try_as<wux::DependencyObject>();
    if (!pageElement) {
        return;
    }

    auto webView = FindWebView(pageElement);
    if (!webView) {
        // Not created yet, the next time the panel opens will retry.
        Wh_Log(L"The panel's WebView wasn't found");
        return;
    }

    // ScriptNotify is permission-gated for the panel's HTTPS document. A
    // canceled about:blank navigation in a hidden frame needs no manifest
    // changes or network I/O, and never navigates the panel's own document.
    g_previewNavigationToken = webView.FrameNavigationStarting(
        [](wuxc::WebView const& sender,
           wuxc::WebViewNavigationStartingEventArgs const& args) {
            if (!args.Uri()) return;
            auto absolute = args.Uri().AbsoluteUri();
            std::wstring_view uri(absolute);
            if (!uri.starts_with(kPreviewMessageUri)) return;
            args.Cancel(true);
            if (g_unloading || !IsPreviewPanelUri(sender.Source()) || uri.size() > 24000) return;
            try {
                auto payload = wf::Uri::UnescapeComponent(uri.substr(kPreviewMessageUri.size()));
                PanelReport report;
                auto reply = HandlePreviewStoreMessage(
                    std::wstring(kPreviewNotifyPrefix) + std::wstring(payload), &report);
                if (report.reportsPresses) g_pageReportsPresses = true;
                if (report.pressed) g_panelPressTime = GetTickCount64();
                if (report.color) {
                    g_titleColor = report.color;
                    g_titleLook = report.title;
                    PaintPanelTitle();
                    PaintPageBackgroundSafely();
                } else if (report.unpainted) {
                    UnpaintPanelTitle();
                    PaintPageBackgroundSafely();
                }
                if (report.height >= 0) {
                    g_fittedParts = report.parts;
                    ApplyFittedHeight(report.height);
                    LogPanelLayout(sender);
                }
                if (!reply.empty()) RunScript(sender, reply);
            } catch (...) {
                Wh_Log(L"Preview message rejected");
            }
        });

    // The page is reloaded at times, and every load starts without the tweaks.
    g_navigationCompletedToken = webView.NavigationCompleted(
        [](wuxc::WebView const& sender, auto const& args) {
            if (!g_unloading) ApplyScript(sender);
        });
    g_sizeChangedToken = webView.SizeChanged([](wf::IInspectable const& sender, auto const&) {
        if (auto view = sender.try_as<wuxc::WebView>(); view && !g_unloading) LogPanelLayout(view);
    });
    g_panelPage = winrt::make_weak(pageElement);
    g_panelThis = pageAbi;
    g_webView = winrt::make_weak(webView);
    g_panelThreadId = GetCurrentThreadId();
    Wh_Log(L"Found the panel's WebView on thread %u", GetCurrentThreadId());

    // The page may already be loaded.
    ApplyScript(webView);
    UpdatePanelTitleSafely(webView);
}

void WINAPI ApplyScriptOnPanelThread(PVOID) {
    if (auto webView = g_webView.get()) {
        ApplyScript(webView);
        UpdatePanelTitleSafely(webView);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Keeping the panel open after a paste.
//
// Adapted from Win+V Multi Paste by MBdr (https://github.com/iiMBdr),
// https://github.com/ramensoftware/windhawk-mods/pull/9565, used under the MIT
// License:
//
// Copyright (c) 2026 MBdr
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// Windows asks the panel to collapse after each clip it pastes. This counts the
// selections whose collapse has not arrived yet, so that only those requests are
// ignored: in a quick run, A, B, collapse for A, collapse for B.
struct HeldSelections {
    // How long a selection's collapse request may take. It matters only for a
    // selection that never sends one, as each request uses up its selection.
    static constexpr ULONGLONG kMaxDelayMs = 1000;
    void* bridge = nullptr;  // identity only, never dereferenced
    HWND target = nullptr;
    ULONGLONG time = 0;
    unsigned pending = 0;

    void Selected(void* source, HWND foreground, ULONGLONG now) {
        if (bridge != source || target != foreground || now - time > kMaxDelayMs) {
            pending = 0;
        }
        bridge = source;
        target = foreground;
        time = now;
        if (foreground) ++pending;
    }

    // Whether this collapse request is a selection's own, to be ignored. Any
    // other one, or one while the user is dismissing the panel, goes through
    // and forgets the selections.
    bool Collapse(void* source, HWND foreground, ULONGLONG now, bool dismissing) {
        if (dismissing || !pending || bridge != source || target != foreground ||
            now - time > kMaxDelayMs) {
            *this = {};
            return false;
        }
        --pending;
        return true;
    }
};

// Both methods are called on the panel's UI thread.
thread_local HeldSelections t_heldSelections;

// Tells a click outside the panel from the button state sampled by a timer and
// the presses the panel received. Screen coordinates play no part. A click counts
// only once it is over, and late enough to have been reported if it landed on
// the panel.
struct OutsideClick {
    static constexpr ULONGLONG kSettleMs = 250;
    // A report can arrive before the timer first sees the button down.
    static constexpr ULONGLONG kReportLeadMs = 100;
    bool down = false, pending = false;
    ULONGLONG pressedAt = 0, releasedAt = 0;

    // True once, for a finished click the panel did not receive.
    bool Update(bool buttonDown, ULONGLONG now, ULONGLONG panelPress) {
        if (buttonDown) {
            if (!down) {
                down = pending = true;
                pressedAt = now;
            }
            return false;
        }
        if (down) {
            down = false;
            releasedAt = now;
        }
        if (!pending || now - releasedAt < kSettleMs) return false;
        pending = false;
        return !panelPress || panelPress + kReportLeadMs < pressedAt;
    }
};

// The timer lives on the panel's thread and is stopped there, also when the mod
// unloads (ReleaseWebViewOnPanelThread), so none outlives the mod.
[[clang::no_destroy]] wux::DispatcherTimer g_outsideTimer{nullptr};
winrt::event_token g_outsideTickToken;
OutsideClick g_outsideClick;
// The panel's XAML root while the watch runs, and the handler added to it. It
// tells of presses outside the web page, on the title row above all.
[[clang::no_destroy]] wux::UIElement g_pressRoot{nullptr};
[[clang::no_destroy]] wf::IInspectable g_pressHandler{nullptr};

bool WatchPanelPresses() {
    wux::DependencyObject element = g_panelPage.get();
    if (!element) return false;
    while (auto parent = wuxm::VisualTreeHelper::GetParent(element)) element = parent;
    auto root = element.try_as<wux::UIElement>();
    if (!root) return false;
    auto handler = winrt::box_value(wux::Input::PointerEventHandler([](auto&&, auto&&) {
        g_panelPressTime = GetTickCount64();
        Wh_Log(L"Press on the panel");
    }));
    // Also presses a control has already handled.
    root.AddHandler(wux::UIElement::PointerPressedEvent(), handler, true);
    g_pressRoot = root;
    g_pressHandler = handler;
    return true;
}

using TryHide_t = void(WINAPI*)(void* pThis, bool notify);
TryHide_t TryHide_Original;

void StopOutsideWatch() {
    // A XAML timer and handler can only be released on their own thread.
    if (GetCurrentThreadId() != g_panelThreadId) return;
    try {
        if (g_outsideTimer) {
            g_outsideTimer.Stop();
            g_outsideTimer.Tick(g_outsideTickToken);
        }
        if (g_pressRoot) g_pressRoot.RemoveHandler(wux::UIElement::PointerPressedEvent(), g_pressHandler);
    } catch (...) {
        Wh_Log(L"Stopping the click watch failed %08X", winrt::to_hresult());
    }
    g_outsideTimer = nullptr;
    g_pressRoot = nullptr;
    g_pressHandler = nullptr;
}

bool IsButtonOrKeyDown(int vk) {
    return GetAsyncKeyState(vk) < 0;
}

void CheckOutsideClick() {
    // Escape doesn't stop the watch: in the search box and the label editor it
    // leaves the panel open. When it closes the panel, TryHide or the collapse
    // request stops the watch.
    if (g_unloading || !g_closeOnOutsideClick || !g_pageReportsPresses ||
        !g_panelPage.get()) {
        StopOutsideWatch();
        return;
    }
    bool down = IsButtonOrKeyDown(VK_LBUTTON) || IsButtonOrKeyDown(VK_RBUTTON) ||
                IsButtonOrKeyDown(VK_MBUTTON);
    if (!g_outsideClick.Update(down, GetTickCount64(), g_panelPressTime)) {
        return;
    }
    StopOutsideWatch();
    t_heldSelections = {};
    Wh_Log(L"Click outside, closing the panel");
    // What the title row's close button does. The click itself is untouched.
    TryHide_Original(g_panelThis, false);
}

// Called when a collapse was ignored, so the panel now stays open.
void StartOutsideWatch() {
    if (g_outsideTimer || g_unloading || !g_closeOnOutsideClick || !TryHide_Original ||
        !g_pageReportsPresses || GetCurrentThreadId() != g_panelThreadId) {
        return;
    }
    try {
        // Without its presses, a click on the title row would close the panel.
        if (!WatchPanelPresses()) {
            Wh_Log(L"No XAML root, clicks outside don't close the panel");
            return;
        }
        // The button that chose the clip may still be down; it doesn't count.
        g_outsideClick = {};
        g_outsideClick.down = IsButtonOrKeyDown(VK_LBUTTON);
        g_outsideTimer = wux::DispatcherTimer();
        g_outsideTimer.Interval(std::chrono::milliseconds(25));
        g_outsideTickToken = g_outsideTimer.Tick([](auto&&, auto&&) {
            try {
                CheckOutsideClick();
            } catch (...) {
                Wh_Log(L"Click check failed %08X", winrt::to_hresult());
                StopOutsideWatch();
            }
        });
        g_outsideTimer.Start();
    } catch (...) {
        Wh_Log(L"Starting the click timer failed %08X", winrt::to_hresult());
        StopOutsideWatch();
    }
}

void WINAPI TryHide_Hook(void* pThis, bool notify) {
    if (GetCurrentThreadId() == g_panelThreadId && pThis == g_panelThis) {
        StopOutsideWatch();
        t_heldSelections = {};
    }
    TryHide_Original(pThis, notify);
}

// C++/CX methods of the page's native bridge. A hat is passed as a pointer.
using SelectClipboardItem_t = void*(WINAPI*)(void* pThis, void* id, unsigned int options);
SelectClipboardItem_t SelectClipboardItem_Original;
void* WINAPI SelectClipboardItem_Hook(void* pThis, void* id, unsigned int options) {
    // Counted first: the collapse request may arrive during the call. The item
    // and the paste options are passed on as they are.
    t_heldSelections.Selected(pThis, GetForegroundWindow(), GetTickCount64());
    return SelectClipboardItem_Original(pThis, id, options);
}

using RequestCollapse_t = void(WINAPI*)(void* pThis);
RequestCollapse_t RequestCollapse_Original;
void WINAPI RequestCollapse_Hook(void* pThis) {
    bool dismissing = g_unloading;
    for (int vk : {VK_ESCAPE, VK_RBUTTON, VK_MBUTTON, VK_LWIN, VK_RWIN, VK_TAB}) {
        dismissing = dismissing || IsButtonOrKeyDown(vk);
    }
    if (t_heldSelections.Collapse(pThis, GetForegroundWindow(), GetTickCount64(), dismissing)) {
        Wh_Log(L"Kept the panel open after a paste");
        StartOutsideWatch();
        return;
    }
    // The panel is closing; nothing is left to watch.
    StopOutsideWatch();
    if (g_keepOpen) Wh_Log(L"Collapse passed through");
    RequestCollapse_Original(pThis);
}

using OnTryShow_t = void(WINAPI*)(void* pThis, void* info);
OnTryShow_t OnTryShow_Original;
void WINAPI OnTryShow_Hook(void* pThis, void* info) {
    // A new panel session: earlier selections are over.
    t_heldSelections = {};
    OnTryShow_Original(pThis, info);
}

// Detaches from the WebView and runs the given script, which stops the label
// queue and undoes the page tweaks. A message the page sends after the bridge
// is revoked only navigates the hidden frame, and its request times out.
void WINAPI ReleaseWebViewOnPanelThread(PVOID param) {
    auto const& script = *static_cast<std::wstring const*>(param);
    StopOutsideWatch();
    if (auto webView = g_webView.get()) {
        try {
            webView.NavigationCompleted(g_navigationCompletedToken);
        } catch (...) {
            Wh_Log(L"NavigationCompleted revoke error %08X",
                   winrt::to_hresult());
        }
        RunScript(webView, L"if(window.__winvPanelTweaks && window.__winvPanelTweaks.previewStoreStop)"
                           L"window.__winvPanelTweaks.previewStoreStop();" + script);
        try { webView.FrameNavigationStarting(g_previewNavigationToken); }
        catch (...) { Wh_Log(L"Preview bridge revoke error %08X", winrt::to_hresult()); }
        try { webView.SizeChanged(g_sizeChangedToken); }
        catch (...) { Wh_Log(L"SizeChanged revoke error %08X", winrt::to_hresult()); }
    }
    // Also when the WebView is already gone.
    ForgetPanelTitle();
    g_hiddenTitle.reset();
    g_webView = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Panel size.
//
// ExpressiveSuggestionUIPage::ResetControlSize(Size) in InputApp.dll computes
// the panel's size and hands it to the view position and size manager. Its
// callers, TryShow and OnAvailableSizeChanged, pass Size::Empty, whose negative
// width means "use the default": 360 wide, and the title row (32) plus 368
// high. A non-negative size would be used as is. Either way the result is
// capped by the TextInputViewAvailableSize that the shell reports for the
// panel's position type, which is 360 x 418, so a bigger size needs that cap
// raised too. It is read through the IMapView that TextInput.dll implements,
// both by ResetControlSize and, later, when the shell places the panel.

// When the pinned view shortcut last opened the panel (GetTickCount64), or 0.
// The shortcut lives in the mod's tool process and the panel in
// TextInputHost.exe, so the time is kept in a small named shared memory block
// that both open.
HANDLE g_pinnedViewRequestMapping;
LONG64 volatile* g_pinnedViewRequestTime;

void OpenPinnedViewRequest() {
    g_pinnedViewRequestMapping = CreateFileMapping(
        INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(LONG64),
        L"Local\\" WH_MOD_ID L"_PinnedViewRequest");
    if (!g_pinnedViewRequestMapping) {
        Wh_Log(L"CreateFileMapping error %u", GetLastError());
        return;
    }
    g_pinnedViewRequestTime = static_cast<LONG64 volatile*>(
        MapViewOfFile(g_pinnedViewRequestMapping, FILE_MAP_ALL_ACCESS, 0, 0,
                      sizeof(LONG64)));
    if (!g_pinnedViewRequestTime) {
        Wh_Log(L"MapViewOfFile error %u", GetLastError());
    }
}

void ClosePinnedViewRequest() {
    if (g_pinnedViewRequestTime) {
        UnmapViewOfFile(const_cast<LONG64*>(g_pinnedViewRequestTime));
        g_pinnedViewRequestTime = nullptr;
    }
    if (g_pinnedViewRequestMapping) {
        CloseHandle(g_pinnedViewRequestMapping);
        g_pinnedViewRequestMapping = nullptr;
    }
}

void SetPinnedViewRequest() {
    if (g_pinnedViewRequestTime) {
        InterlockedExchange64(g_pinnedViewRequestTime, GetTickCount64());
    }
}

// True if the panel that is opening was opened by the pinned view shortcut.
// The window is short so that a request the panel never acted on (the
// synthesized Win+V can be dropped, e.g. when an elevated window is in front)
// doesn't apply to a later, unrelated opening.
bool ConsumePinnedViewRequest() {
    constexpr ULONGLONG kMaxDelayMs = 500;
    if (!g_pinnedViewRequestTime) {
        return false;
    }
    ULONGLONG requestTime = InterlockedExchange64(g_pinnedViewRequestTime, 0);
    return requestTime && GetTickCount64() - requestTime < kMaxDelayMs;
}

// The size the last ResetControlSize asked for, or 0 when the panel keeps its
// default size.
std::atomic<float> g_requestedWidth = 0;
std::atomic<float> g_requestedHeight = 0;

// The TextInputViewPositionType the panel asks the limit for. It is read from
// the lookup ResetControlSize makes, so limits of other views in the process,
// such as the touch keyboard, stay as they are.
constexpr int kUnknownPositionType = -1;
std::atomic<int> g_panelPositionType = kUnknownPositionType;
// The position type ResetControlSize sends to the shell. It differs from the
// one above when the panel is centered.
std::atomic<int> g_placedPositionType = kUnknownPositionType;
// What the available sizes ResetControlSize reads say about CenterScreen. When
// the shell is sent a position type it has no size for, it drops the whole
// placement and the panel doesn't open, so CenterScreen is requested only when
// it has a usable size. Windows' own sizes usually have no CenterScreen entry;
// then FollowingCaret's size is used for it (Borrowed), and the HasKey and
// Lookup hooks answer for CenterScreen with that entry.
enum class CenterScreenCheck {
    NotRun,
    NoHasKeySymbol,
    HasKeyFailed,
    NoKey,
    LookupFailed,
    InvalidSize,
    Usable,
    Borrowed,
};
struct CenterScreenSize {
    CenterScreenCheck check = CenterScreenCheck::NotRun;
    HRESULT hr = S_OK;
    wf::Size sizes[2] = {};
};
thread_local CenterScreenSize t_centerScreen;
thread_local bool t_inResetControlSize = false;
thread_local bool t_inTrySetPositionAndSize = false;
// True while the panel is sent CenterScreen with FollowingCaret's size, so the
// shell's own HasKey and Lookup of CenterScreen get that entry.
std::atomic<bool> g_centerSizeBorrowed = false;

// The usable area of the monitor the panel opens on, in DIPs.
wf::Size GetWorkAreaSize() {
    HMONITOR monitor =
        MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {sizeof(info)};
    if (!monitor || !GetMonitorInfo(monitor, &info)) {
        return {FLT_MAX, FLT_MAX};
    }

    UINT dpiX = 96, dpiY = 96;
    switch (GetAwarenessFromDpiAwarenessContext(GetThreadDpiAwarenessContext())) {
        case DPI_AWARENESS_PER_MONITOR_AWARE:
            if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX,
                                        &dpiY))) {
                dpiX = dpiY = GetDpiForSystem();
            }
            break;
        case DPI_AWARENESS_SYSTEM_AWARE:
            dpiX = dpiY = GetDpiForSystem();
            break;
        default:
            break;
    }
    return {(info.rcWork.right - info.rcWork.left) * 96.0f / dpiX,
            (info.rcWork.bottom - info.rcWork.top) * 96.0f / dpiY};
}

using ResetControlSize_t = void(WINAPI*)(void* pThis, wf::Size size);
ResetControlSize_t ResetControlSize_Original;
void ResizePanel(void* pThis, wf::Size size) {
    int widthPercent = g_panelWidthPercent;
    int fitted = g_fittedHeight;
    bool resized = widthPercent != 100 || fitted;
    if (resized) {
        if (size.Width < 0) {
            size = {kDefaultPanelWidth, kDefaultPanelHeight};
        }
        size.Width *= widthPercent / 100.0f;
        if (fitted) {
            // The page counts the title row, which keeps its place with a theme.
            size.Height = std::min(static_cast<float>(fitted), GetWorkAreaSize().Height);
        }
    }

    g_requestedWidth = resized ? size.Width : 0;
    g_requestedHeight = resized ? size.Height : 0;
    t_centerScreen = {};
    t_inResetControlSize = true;
    ResetControlSize_Original(pThis, size);
    t_inResetControlSize = false;
}

// TextInputViewPositionType values, as named by TextInputCommon.dll.
constexpr int kCenterScreenPositionType = 10;
constexpr int kFollowingCaretPositionType = 11;

// Logs a placement decision when it differs from the last one, so opening the
// panel again doesn't repeat it. Windows decides where the panel goes, so the
// log says what was requested, not where the panel opened.
void LogPlacement(int requested, int sent, std::wstring const& reason, float width,
                  float height) {
    static std::wstring last;
    WCHAR line[256];
    _snwprintf_s(line, _TRUNCATE, L"Panel position type %d -> %d (%s), requested size %.0fx%.0f",
                 requested, sent, reason.c_str(), width, height);
    if (last == line) return;
    last = line;
    Wh_Log(L"%s", line);
}

// Why CenterScreen is not requested, from the check of the available sizes.
std::wstring CenterNotRequestedReason(CenterScreenSize const& center) {
    WCHAR text[192];
    switch (center.check) {
        case CenterScreenCheck::NotRun:
            return L"center not requested: no size lookup ran in ResetControlSize";
        case CenterScreenCheck::NoHasKeySymbol:
            return L"center not requested: the HasKey symbol is missing";
        case CenterScreenCheck::HasKeyFailed:
            _snwprintf_s(text, _TRUNCATE, L"center not requested: HasKey(CenterScreen) failed with %08X",
                         static_cast<unsigned>(center.hr));
            return text;
        case CenterScreenCheck::NoKey:
            return L"center not requested: Windows offers neither a CenterScreen nor a "
                   L"FollowingCaret size";
        case CenterScreenCheck::LookupFailed:
            _snwprintf_s(text, _TRUNCATE, L"center not requested: Lookup(CenterScreen) failed with %08X",
                         static_cast<unsigned>(center.hr));
            return text;
        case CenterScreenCheck::InvalidSize:
            _snwprintf_s(text, _TRUNCATE,
                         L"center not requested: CenterScreen sizes %gx%g and %gx%g are not usable",
                         center.sizes[0].Width, center.sizes[0].Height, center.sizes[1].Width,
                         center.sizes[1].Height);
            return text;
        case CenterScreenCheck::Usable:
        case CenterScreenCheck::Borrowed:
            break;
    }
    return L"";
}

// ResetControlSize ends by sending a SizePositionInfo (a copy made for this
// call, starting with the position type, then the requested sizes) to the
// shell. Windows places the panel; only the requested placement changes, and
// only when it is the default caret placement, so other requested positions
// stay as they are. CenterScreen is sent only when it has a usable size, its
// own or FollowingCaret's; otherwise the caret placement is kept so the panel
// still opens.
//
// The shell keeps the info and caps its size by the available size it looks
// up for the info's position type, now or when the panel is next shown. The
// sent type is recorded so that lookup gets the same larger limit.
using TrySetPositionAndSize_t = void(WINAPI*)(void* pThis, int* info);
TrySetPositionAndSize_t TrySetPositionAndSize_Original;
void WINAPI TrySetPositionAndSize_Hook(void* pThis, int* info) {
    if (t_inResetControlSize && info) {
        int requested = *info;
        std::wstring reason;
        if (!g_centerPanel) {
            reason = L"Windows default";
        } else if (requested != kFollowingCaretPositionType) {
            reason = L"center not requested: Windows asked for another position";
        } else if (t_centerScreen.check == CenterScreenCheck::Usable) {
            *info = kCenterScreenPositionType;
            reason = L"requested center";
        } else if (t_centerScreen.check == CenterScreenCheck::Borrowed) {
            *info = kCenterScreenPositionType;
            reason = L"requested center with the FollowingCaret size";
        } else {
            reason = CenterNotRequestedReason(t_centerScreen);
        }
        g_centerSizeBorrowed = *info == kCenterScreenPositionType &&
                               t_centerScreen.check == CenterScreenCheck::Borrowed;
        g_placedPositionType = *info;
        auto* sizes = reinterpret_cast<float*>(info + 1);
        LogPlacement(requested, *info, reason, sizes[0], sizes[1]);
    }
    t_inTrySetPositionAndSize = true;
    TrySetPositionAndSize_Original(pThis, info);
    t_inTrySetPositionAndSize = false;
}

// Logs the panel's layout when it changes: the panel, the title row and each
// element from the WebView up to the grid that holds the title row, then the
// last fitted height and how the page measured it. Sizes are in DIPs.
void LogPanelLayout(wuxc::WebView const& webView) {
    static std::wstring last;
    auto describe = [](wux::FrameworkElement const& e) {
        auto name = winrt::get_class_name(e);
        std::wstring_view type(name);
        if (auto dot = type.rfind(L'.'); dot != type.npos) type.remove_prefix(dot + 1);
        static constexpr PCWSTR kAlign[] = {L"top", L"center", L"bottom", L"stretch"};
        int align = static_cast<int>(e.VerticalAlignment());
        WCHAR text[256];
        _snwprintf_s(text, _TRUNCATE, L"%.*s%s%s h=%g actual=%.1f align=%s max=%g clip=%s row=%d/%d",
                     static_cast<int>(type.size()), type.data(), e.Name().empty() ? L"" : L" ",
                     e.Name().c_str(), e.Height(), e.ActualHeight(),
                     align >= 0 && align < 4 ? kAlign[align] : L"?", e.MaxHeight(),
                     e.Clip() ? L"yes" : L"no", wuxc::Grid::GetRow(e), wuxc::Grid::GetRowSpan(e));
        return std::wstring(text);
    };
    std::vector<std::wstring> lines;
    auto grid = g_titleGrid.get();
    wux::DependencyObject root = webView;
    for (wux::DependencyObject node = webView; node; node = wuxm::VisualTreeHelper::GetParent(node)) {
        root = node;
        auto element = node.try_as<wux::FrameworkElement>();
        if (element && (grid || lines.size() < 13)) {
            lines.push_back(L"  " + describe(element));
        }
        if (grid && node == grid) break;
    }
    // The topmost element is the panel's content, as large as its window.
    for (auto up = wuxm::VisualTreeHelper::GetParent(root); up; up = wuxm::VisualTreeHelper::GetParent(up)) {
        root = up;
    }
    WCHAR head[256];
    auto top = root.try_as<wux::FrameworkElement>();
    _snwprintf_s(head, _TRUNCATE, L"Panel layout: content %.1fx%.1f, requested %.0fx%.0f, title rows:",
                 top ? top.ActualWidth() : -1.0, top ? top.ActualHeight() : -1.0,
                 g_requestedWidth.load(), g_requestedHeight.load());
    std::wstring titles = head;
    for (auto& part : *g_hiddenTitle) {
        if (auto element = part.element) titles += L" " + describe(element);
    }
    if (grid) {
        if (auto rows = grid.try_as<wuxc::Grid>()) {
            titles += L", grid rows";
            for (auto const& row : rows.RowDefinitions()) {
                WCHAR value[32];
                _snwprintf_s(value, _TRUNCATE, L" %.1f", row.ActualHeight());
                titles += value;
            }
        }
    }
    std::wstring all = titles;
    for (auto& line : lines) all += L"\n" + line;
    all += L"\n  fitted " + std::to_wstring(g_fittedHeight) + L": " + g_fittedParts;
    if (all == last) return;
    last = all;
    Wh_Log(L"%s", titles.c_str());
    for (auto& line : lines) Wh_Log(L"%s", line.c_str());
    Wh_Log(L"  fitted %d: %s", g_fittedHeight, g_fittedParts.c_str());
}

void ApplyFittedHeight(int height) {
    if (height == g_fittedHeight) return;
    g_fittedHeight = height;
    if (auto page = g_panelPage.get()) ResizePanel(g_panelThis, g_nativeSize);
}

void WINAPI ResetControlSize_Hook(void* pThis, wf::Size size) {
    if (g_fittedHeight && (pThis != g_panelThis || !g_panelPage.get())) g_fittedHeight = 0;
    g_nativeSize = size;
    ResizePanel(pThis, size);

    try {
        TrackPanelWebView(pThis);
        if (auto webView = g_webView.get(); webView && !g_unloading) {
            UpdatePanelTitleSafely(webView);
        }
    } catch (...) {
        Wh_Log(L"TrackPanelWebView error %08X", winrt::to_hresult());
    }
}

// TryShow runs each time the panel opens (ResetControlSize also runs when the
// available size changes), so the view is set only here: a size change while
// the panel is open keeps the view the user chose.
using TryShow_t = void(WINAPI*)(void* pThis);
TryShow_t TryShow_Original;
void WINAPI TryShow_Hook(void* pThis) {
    TryShow_Original(pThis);
    StopOutsideWatch();

    try {
        if (auto webView = g_webView.get(); webView && !g_unloading) {
            RunScript(webView, PanelOpenScript(ConsumePinnedViewRequest()));
            UpdatePanelTitleSafely(webView);
        }
    } catch (...) {
        Wh_Log(L"TryShow error %08X", winrt::to_hresult());
    }
}

// TextInputViewAvailableSize is 0x40 bytes and starts with two
// Windows::Foundation::Size, both holding the available size.
struct AvailableSize {
    wf::Size size[2];
    BYTE rest[0x30];
};
static_assert(sizeof(AvailableSize) == 0x40);

using AvailableSizeHasKey_t = HRESULT(WINAPI*)(void* pThis, int key, bool* found);
AvailableSizeHasKey_t AvailableSizeHasKey_Original;

using AvailableSizeLookup_t = HRESULT(WINAPI*)(void* pThis,
                                               int key,
                                               AvailableSize* result);
AvailableSizeLookup_t AvailableSizeLookup_Original;

bool IsUsableSize(wf::Size size) {
    return std::isfinite(size.Width) && std::isfinite(size.Height) && size.Width > 0 &&
           size.Height > 0;
}

// GetPlacement and ResetControlSize cap the panel by the second size. Both
// sizes must be finite and positive, so neither can make the panel empty.
// Without a CenterScreen entry, FollowingCaret's entry is checked instead.
CenterScreenSize CheckCenterScreen(void* sizes) {
    CenterScreenSize center;
    if (!AvailableSizeHasKey_Original) {
        center.check = CenterScreenCheck::NoHasKeySymbol;
        return center;
    }
    bool found = false;
    center.hr = AvailableSizeHasKey_Original(sizes, kCenterScreenPositionType, &found);
    if (FAILED(center.hr)) {
        center.check = CenterScreenCheck::HasKeyFailed;
        return center;
    }
    int key = kCenterScreenPositionType;
    if (!found) {
        key = kFollowingCaretPositionType;
        if (FAILED(AvailableSizeHasKey_Original(sizes, key, &found)) || !found) {
            center.check = CenterScreenCheck::NoKey;
            return center;
        }
    }
    AvailableSize available{};
    center.hr = AvailableSizeLookup_Original(sizes, key, &available);
    if (FAILED(center.hr)) {
        center.check = CenterScreenCheck::LookupFailed;
        return center;
    }
    center.sizes[0] = available.size[0];
    center.sizes[1] = available.size[1];
    if (!IsUsableSize(available.size[0]) || !IsUsableSize(available.size[1])) {
        center.check = CenterScreenCheck::InvalidSize;
    } else {
        center.check = key == kCenterScreenPositionType ? CenterScreenCheck::Usable
                                                        : CenterScreenCheck::Borrowed;
    }
    return center;
}

// Logs once that the shell asked for the borrowed CenterScreen entry, so the
// log shows the shell's placement went through these hooks.
void LogBorrowedAnswer(PCWSTR call) {
    static std::atomic<bool> hasKeyLogged, lookupLogged;
    auto& logged = call[0] == L'H' ? hasKeyLogged : lookupLogged;
    if (!logged.exchange(true)) {
        Wh_Log(L"%s(CenterScreen) answered with the FollowingCaret size", call);
    }
}

// True when a CenterScreen lookup should get FollowingCaret's entry: the panel
// was sent CenterScreen with that size, and the map has no entry of its own.
bool BorrowsCenterSize(int key) {
    return key == kCenterScreenPositionType && g_centerSizeBorrowed &&
           g_placedPositionType == kCenterScreenPositionType;
}

HRESULT WINAPI AvailableSizeHasKey_Hook(void* pThis, int key, bool* found) {
    HRESULT hr = AvailableSizeHasKey_Original(pThis, key, found);
    if (SUCCEEDED(hr) && found && !*found && BorrowsCenterSize(key)) {
        hr = AvailableSizeHasKey_Original(pThis, kFollowingCaretPositionType, found);
        if (SUCCEEDED(hr) && *found) LogBorrowedAnswer(L"HasKey");
    }
    return hr;
}

HRESULT WINAPI AvailableSizeLookup_Hook(void* pThis,
                                        int key,
                                        AvailableSize* result) {
    HRESULT hr = AvailableSizeLookup_Original(pThis, key, result);
    if (FAILED(hr) && BorrowsCenterSize(key)) {
        hr = AvailableSizeLookup_Original(pThis, kFollowingCaretPositionType, result);
        if (SUCCEEDED(hr)) LogBorrowedAnswer(L"Lookup");
    }
    if (t_inResetControlSize && !t_inTrySetPositionAndSize) {
        g_panelPositionType = key;
        // The same sizes are sent to the shell right after, so check here
        // whether they offer CenterScreen with a size the panel can open at.
        t_centerScreen = CheckCenterScreen(pThis);
    }
    if (FAILED(hr) || g_requestedWidth <= 0 ||
        (key != g_panelPositionType && key != g_placedPositionType)) {
        return hr;
    }
    // The layout of the struct comes from reverse engineering. Both sizes hold
    // the same limit, so leave the result alone if they don't.
    if (result->size[0].Width != result->size[1].Width ||
        result->size[0].Height != result->size[1].Height) {
        return hr;
    }

    wf::Size workArea = GetWorkAreaSize();
    float width = std::min(g_requestedWidth.load(), workArea.Width);
    float height = std::min(g_requestedHeight.load(), workArea.Height);
    for (auto& size : result->size) {
        size.Width = std::max(size.Width, width);
        size.Height = std::max(size.Height, height);
    }
    return hr;
}

bool HookTextInput(HMODULE module) {
    // clang-format off
    WindhawkUtils::SYMBOL_HOOK textInputDllHooks[] = {
        {
            {LR"(?__abi_Windows_Foundation_Collections_?$IMapView@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@VTextInputViewAvailableSize@23456@____abi_Lookup@?Q?$IMapView@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@VTextInputViewAvailableSize@23456@@Collections@Foundation@Windows@@?$MapView@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@VTextInputViewAvailableSize@23456@U?$less@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@@std@@$00$00@2Platform@@UE$AAAJW4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@PEAVTextInputViewAvailableSize@89Experiences@ComposableShell@WindowsInternal@@@Z)"},
            &AvailableSizeLookup_Original,
            AvailableSizeLookup_Hook,
        },
        {
            {LR"(?__abi_Windows_Foundation_Collections_?$IMapView@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@VTextInputViewAvailableSize@23456@____abi_HasKey@?Q?$IMapView@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@VTextInputViewAvailableSize@23456@@Collections@Foundation@Windows@@?$MapView@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@VTextInputViewAvailableSize@23456@U?$less@W4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@@std@@$00$00@2Platform@@UE$AAAJW4TextInputViewPositionType@Common@TextInput@Experiences@ComposableShell@WindowsInternal@@PEA_N@Z)"},
            &AvailableSizeHasKey_Original,
            AvailableSizeHasKey_Hook,
            // Optional: without it the panel is never centered.
            true,
        },
    };
    // clang-format on
    if (!WindhawkUtils::HookSymbols(module, textInputDllHooks,
                                    ARRAYSIZE(textInputDllHooks))) {
        Wh_Log(L"Couldn't hook TextInput.dll, the panel can't grow past its "
               L"default size");
        return false;
    }
    Wh_Log(L"TextInput.dll hooked, CenterScreen check %s",
           AvailableSizeHasKey_Original ? L"found" : L"missing");
    return true;
}

std::atomic<bool> g_inputAppHooked;

bool HookInputApp(HMODULE module) {
    // clang-format off
    WindhawkUtils::SYMBOL_HOOK inputAppDllHooks[] = {
        {
            {LR"(private: void __cdecl WindowsInternal::ComposableShell::Experiences::TextInputUndocked::InputApp::ExpressiveSuggestionUIPage::ResetControlSize(class Windows::Foundation::Size))"},
            &ResetControlSize_Original,
            ResetControlSize_Hook,
        },
        {
            {LR"(private: void __cdecl WindowsInternal::ComposableShell::Experiences::TextInputUndocked::InputApp::ExpressiveSuggestionUIPage::TryShow(void))"},
            &TryShow_Original,
            TryShow_Hook,
            // Optional: without it only the shortcut's pinned view is lost,
            // and resizing keeps working.
            true,
        },
        {
            {LR"(public: virtual void __cdecl WindowsInternal::ComposableShell::Experiences::TextInput::Common::IViewPositionAndSizeManager::TrySetPositionAndSize(class WindowsInternal::ComposableShell::Experiences::TextInput::Common::SizePositionInfo))"},
            &TrySetPositionAndSize_Original,
            TrySetPositionAndSize_Hook,
            // Optional: without it the panel keeps the Windows position.
            true,
        },
        {
            {LR"(private: void __cdecl WindowsInternal::ComposableShell::Experiences::TextInputUndocked::InputApp::ExpressiveSuggestionUIPage::TryHide(bool))"},
            &TryHide_Original,
            TryHide_Hook,
            // Optional: without it a click outside doesn't close the panel.
            true,
        },
    };
    // clang-format on
    // TryHide is last, so that it is left out while the panel isn't kept open.
    if (!WindhawkUtils::HookSymbols(module, inputAppDllHooks,
                                    ARRAYSIZE(inputAppDllHooks) - (g_keepOpen ? 0 : 1))) {
        Wh_Log(L"Couldn't hook InputApp.dll, the panel can't be changed");
        return false;
    }
    Wh_Log(L"InputApp.dll hooked, TryShow %s, TrySetPositionAndSize %s",
           TryShow_Original ? L"found" : L"missing",
           TrySetPositionAndSize_Original ? L"found" : L"missing");
    return true;
}

constexpr wchar_t kSuggestionUIDll[] =
    L"WindowsInternal.ComposableShell.Experiences.SuggestionUIUndocked.dll";

// Only while the panel is to be kept open after pasting.
bool HookSuggestionUI(HMODULE module) {
    // clang-format off
    WindhawkUtils::SYMBOL_HOOK suggestionUIDllHooks[] = {
        {
            {LR"(public: virtual struct Windows::Foundation::IAsyncAction ^ __cdecl WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::NativeBridge::[WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::INativeBridge_2]::SelectClipboardItemAsync(class Platform::String ^,unsigned int))"},
            &SelectClipboardItem_Original,
            SelectClipboardItem_Hook,
        },
        {
            {LR"(public: virtual void __cdecl WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::NativeBridge::[WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::INativeBridge_1]::RequestCollapse(void))"},
            &RequestCollapse_Original,
            RequestCollapse_Hook,
        },
        {
            {LR"(public: virtual void __cdecl WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::NativeBridge::[WindowsInternal::ComposableShell::Experiences::SuggestionUIUndocked::ISuggestionUIContainerViewModel]::OnTryShow(class WindowsInternal::ComposableShell::Experiences::TextInput::Common::ShellViewShowRequestInfo ^))"},
            &OnTryShow_Original,
            OnTryShow_Hook,
            true,
        },
    };
    // clang-format on
    if (!WindhawkUtils::HookSymbols(module, suggestionUIDllHooks,
                                    ARRAYSIZE(suggestionUIDllHooks))) {
        Wh_Log(L"Couldn't hook SuggestionUIUndocked.dll, the panel closes after a paste");
        return false;
    }
    Wh_Log(L"SuggestionUIUndocked.dll hooked, OnTryShow %s",
           OnTryShow_Original ? L"found" : L"missing");
    return true;
}

bool IsModuleNamed(HMODULE module, PCWSTR moduleName) {
    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileName(module, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) {
        return false;
    }
    PCWSTR name = wcsrchr(path, L'\\');
    return name && _wcsicmp(name + 1, moduleName) == 0;
}

std::atomic<bool> g_textInputHooked;
std::atomic<bool> g_suggestionUIHooked;

// Hooks InputApp.dll once, from whichever path sees it loaded first. Hooks set
// after Wh_ModInit need to be applied.
void HookInputAppOnce(HMODULE module, bool applyHookOperations) {
    if (g_inputAppHooked.exchange(true)) {
        return;
    }
    if (HookInputApp(module) && applyHookOperations) {
        Wh_ApplyHookOperations();
    }
}

// The same for TextInput.dll, which loads on its own schedule.
void HookTextInputOnce(HMODULE module, bool applyHookOperations) {
    if (g_textInputHooked.exchange(true)) {
        return;
    }
    if (HookTextInput(module) && applyHookOperations) {
        Wh_ApplyHookOperations();
    }
}

// Looks the module up by name, as it can also arrive with another library.
void HookSuggestionUIOnce(bool applyHookOperations) {
    if (!g_keepOpen || g_suggestionUIHooked) {
        return;
    }
    HMODULE module = GetModuleHandle(kSuggestionUIDll);
    if (!module || g_suggestionUIHooked.exchange(true)) {
        return;
    }
    if (HookSuggestionUI(module) && applyHookOperations) {
        Wh_ApplyHookOperations();
    }
}

// InputApp.dll and TextInput.dll are usually loaded after the mod, when the
// app activates.
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_inputAppHooked && IsModuleNamed(module, L"InputApp.dll")) {
        Wh_Log(L"InputApp.dll loaded");
        HookInputAppOnce(module, true);
    }
    if (module && !g_textInputHooked &&
        IsModuleNamed(module, L"TextInput.dll")) {
        Wh_Log(L"TextInput.dll loaded");
        HookTextInputOnce(module, true);
    }
    if (module) {
        DWORD error = GetLastError();
        HookSuggestionUIOnce(true);
        SetLastError(error);
    }
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Browser processes.
//
// Only the main Chrome/Edge process writes clipboard data; child processes
// such as renderers and GPU processes have a --type= command-line switch. The
// browser hook is installed only when the user enables its opt-in setting.

// Chrome and Edge write this format when a page copy should not be added to
// clipboard history. The opt-in setting changes only the local-history DWORD;
// Chromium's separate cloud-upload format (and any explicit exclusion marker)
// remains unchanged.
using SetClipboardData_t = decltype(&SetClipboardData);
SetClipboardData_t SetClipboardData_Original;

HANDLE WINAPI SetClipboardData_Hook(UINT format, HANDLE data) {
    if (g_includePrivateBrowserClipboard &&
        format == g_canIncludeInClipboardHistoryFormat && data) {
        void* value = GlobalLock(static_cast<HGLOBAL>(data));
        if (value) {
            if (GlobalSize(static_cast<HGLOBAL>(data)) >= sizeof(DWORD) &&
                *static_cast<DWORD*>(value) == 0) {
                *static_cast<DWORD*>(value) = 1;
            }
            GlobalUnlock(static_cast<HGLOBAL>(data));
        }
    }

    return SetClipboardData_Original(format, data);
}

bool IsSupportedBrowserProcess() {
    return IsModuleNamed(nullptr, L"chrome.exe") ||
           IsModuleNamed(nullptr, L"msedge.exe");
}

bool IsBrowserMainProcess() {
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return false;
    }

    bool isMainProcess = true;
    for (int i = 1; i < argc; i++) {
        if (wcsncmp(argv[i], L"--type=", sizeof("--type=") - 1) == 0) {
            isMainProcess = false;
            break;
        }
    }

    LocalFree(argv);
    return isMainProcess;
}

bool IsBrowserClipboardHistoryOverrideEnabled() {
    return Wh_GetIntSetting(L"includePrivateBrowserClipboard") != 0;
}

bool g_isBrowserProcess;

BOOL BrowserModInit() {
    g_canIncludeInClipboardHistoryFormat =
        RegisterClipboardFormat(L"CanIncludeInClipboardHistory");
    if (!g_canIncludeInClipboardHistoryFormat) {
        Wh_Log(L"RegisterClipboardFormat failed, error %u", GetLastError());
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(SetClipboardData,
                                        SetClipboardData_Hook,
                                        &SetClipboardData_Original)) {
        Wh_Log(L"Couldn't hook SetClipboardData");
        return FALSE;
    }
    Wh_Log(L"Clipboard history marker hook installed for browser process");
    return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
// The pinned view shortcut.
//
// TextInputHost.exe can't have a global shortcut: RegisterHotKey fails there
// with ERROR_ACCESS_DENIED, and a low-level keyboard hook installs but is
// never called. So the shortcut runs in the mod's own tool process (a
// windhawk.exe started for this mod, see the end of the file), where it is
// registered with RegisterHotKey on a thread of its own.
//
// Pressing it records the time in the shared pinned view request and presses
// Win+V for the user, which opens the panel as usual; the next TryShow in
// TextInputHost.exe then switches the page to the pinned view. A shortcut that
// another program or the shell has already registered can't be used, and the
// log says so.

constexpr int kHotkeyId = 1;
constexpr UINT kReloadHotkeyMsg = WM_APP + 1;

std::mutex g_hotkeyThreadMutex;
HANDLE g_hotkeyThread;
DWORD g_hotkeyThreadId;

bool IsKeyDown(int vk) {
    return GetAsyncKeyState(vk) < 0;
}

void AddKey(std::vector<INPUT>& inputs, WORD vk, bool up) {
    INPUT input = {INPUT_KEYBOARD};
    input.ki.wVk = vk;
    input.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    if (vk == VK_LWIN || vk == VK_RWIN || vk == VK_RCONTROL || vk == VK_RMENU) {
        input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
    }
    inputs.push_back(input);
}

// An unassigned virtual-key code, pressed before Alt is released so that the
// foreground app doesn't take the release as a lone Alt press and open its
// menu bar (the shortcut's own key was taken by RegisterHotKey).
constexpr WORD kMaskKey = 0xE8;

// Presses Win+V for the user: the shortcut's other modifiers are released
// first, and Win is held only if the user isn't holding it already.
void OpenPinnedView() {
    std::vector<INPUT> inputs;
    if (IsKeyDown(VK_MENU)) {
        AddKey(inputs, kMaskKey, false);
        AddKey(inputs, kMaskKey, true);
    }
    for (WORD vk : {VK_LSHIFT, VK_RSHIFT, VK_LCONTROL, VK_RCONTROL, VK_LMENU,
                    VK_RMENU}) {
        if (IsKeyDown(vk)) {
            AddKey(inputs, vk, true);
        }
    }
    bool winDown = IsKeyDown(VK_LWIN) || IsKeyDown(VK_RWIN);
    if (!winDown) {
        AddKey(inputs, VK_LWIN, false);
    }
    AddKey(inputs, 'V', false);
    AddKey(inputs, 'V', true);
    if (!winDown) {
        AddKey(inputs, VK_LWIN, true);
    }

    SetPinnedViewRequest();
    if (SendInput((UINT)inputs.size(), inputs.data(), sizeof(INPUT)) !=
        inputs.size()) {
        Wh_Log(L"SendInput error %u", GetLastError());
    }
}

// Registers the shortcut from the current settings, replacing the previous
// one. Runs on the shortcut thread, which receives its WM_HOTKEY.
void RegisterPinnedViewHotkey() {
    UnregisterHotKey(nullptr, kHotkeyId);
    UINT vk = g_hotkeyVk;
    if (!vk) {
        return;
    }
    if (RegisterHotKey(nullptr, kHotkeyId, g_hotkeyModifiers | MOD_NOREPEAT,
                       vk)) {
        Wh_Log(L"Pinned view shortcut registered");
    } else {
        DWORD error = GetLastError();
        Wh_Log(L"Couldn't register the pinned view shortcut, error %u%s", error,
               error == ERROR_HOTKEY_ALREADY_REGISTERED
                   ? L" (already used by another program or by Windows)"
                   : L"");
    }
}

DWORD WINAPI HotkeyThreadProc(PVOID readyEvent) {
    // Creates the thread's message queue before the thread is reported ready,
    // so that messages posted to it aren't lost.
    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    RegisterPinnedViewHotkey();
    SetEvent(static_cast<HANDLE>(readyEvent));

    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HOTKEY && msg.wParam == kHotkeyId) {
            Wh_Log(L"Pinned view shortcut pressed");
            OpenPinnedView();
        } else if (msg.message == kReloadHotkeyMsg) {
            RegisterPinnedViewHotkey();
        }
    }

    UnregisterHotKey(nullptr, kHotkeyId);
    return 0;
}

// Starts the shortcut thread, from WhTool_ModInit.
void StartHotkeyThread() {
    std::lock_guard lock(g_hotkeyThreadMutex);
    if (g_hotkeyThread || g_unloading) {
        return;
    }
    HANDLE readyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent) {
        return;
    }
    g_hotkeyThread = CreateThread(nullptr, 0, HotkeyThreadProc, readyEvent, 0,
                                  &g_hotkeyThreadId);
    if (g_hotkeyThread) {
        WaitForSingleObject(readyEvent, INFINITE);
    }
    CloseHandle(readyEvent);
}

void ReloadHotkey() {
    std::lock_guard lock(g_hotkeyThreadMutex);
    if (g_hotkeyThread) {
        PostThreadMessage(g_hotkeyThreadId, kReloadHotkeyMsg, 0, 0);
    }
}

void StopHotkeyThread() {
    std::lock_guard lock(g_hotkeyThreadMutex);
    if (!g_hotkeyThread) {
        return;
    }
    PostThreadMessage(g_hotkeyThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hotkeyThread, INFINITE);
    CloseHandle(g_hotkeyThread);
    g_hotkeyThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Running code on the panel's UI thread.

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        // WINAPI is needed for the 32-bit build.
        [](int nCode, WPARAM wParam, LPARAM lParam) WINAPI -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

// Every XAML UI thread owns a message-only XAMLMessageWindowClass window, which
// is a reliable way to reach the thread.
HWND FindXamlMessageWindow(DWORD threadId) {
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowEx(HWND_MESSAGE, hWnd, L"XAMLMessageWindowClass",
                                nullptr))) {
        if (GetWindowThreadProcessId(hWnd, nullptr) == threadId) {
            return hWnd;
        }
    }
    return nullptr;
}

// Runs proc on the panel's UI thread and waits for it, if the panel's WebView
// was found.
void RunOnPanelThread(RunFromWindowThreadProc_t proc, PVOID param) {
    DWORD threadId = g_panelThreadId;
    if (!threadId) {
        return;
    }
    HWND hWnd = FindXamlMessageWindow(threadId);
    if (!hWnd || !RunFromWindowThread(hWnd, proc, param)) {
        Wh_Log(L"Couldn't run on the panel's thread %u", threadId);
    }
}

////////////////////////////////////////////////////////////////////////////////

// The mod runs in TextInputHost.exe for panel changes, in Chrome/Edge for the
// optional clipboard-history setting, and in its own tool process for the
// pinned view shortcut.
bool g_isPanelProcess;

BOOL PanelModInit() {
    InitializePreviewStorage();
    Wh_Log(L">");

    g_keepOpen = Wh_GetIntSetting(L"keepOpen.afterPaste") != 0;
    LoadSettings();
    OpenPinnedViewRequest();

    HMODULE inputApp = GetModuleHandle(L"InputApp.dll");
    HMODULE textInput = GetModuleHandle(L"TextInput.dll");
    if (inputApp) {
        HookInputAppOnce(inputApp, false);
    }
    if (textInput) {
        HookTextInputOnce(textInput, false);
    }
    HookSuggestionUIOnce(false);
    if (!inputApp || !textInput || (g_keepOpen && !g_suggestionUIHooked)) {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW = (LoadLibraryExW_t)GetProcAddress(
            kernelBase, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }
    return TRUE;
}

void PanelModAfterInit() {
    Wh_Log(L">");

    // The modules may have loaded after the checks in PanelModInit, but before
    // the LoadLibraryExW hook took effect.
    if (!g_inputAppHooked) {
        if (HMODULE inputApp = GetModuleHandle(L"InputApp.dll")) {
            HookInputAppOnce(inputApp, true);
        }
    }
    if (!g_textInputHooked) {
        if (HMODULE textInput = GetModuleHandle(L"TextInput.dll")) {
            HookTextInputOnce(textInput, true);
        }
    }
    HookSuggestionUIOnce(true);
}

void PanelModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    RunOnPanelThread(ApplyScriptOnPanelThread, nullptr);
}

void PanelModUninit() {
    Wh_Log(L">");
    g_unloading = true;

    // Blocks until the panel's thread has revoked the WebView handlers, so no
    // mod code is left attached to the WebView.
    std::wstring restoreScript = BuildScript(kRestorePageConfig);
    RunOnPanelThread(ReleaseWebViewOnPanelThread, &restoreScript);
    ClosePinnedViewRequest();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
}

// The tool process: its hotkey thread's message loop keeps it alive.
BOOL WhTool_ModInit() {
    Wh_Log(L">");
    LoadSettings();
    OpenPinnedViewRequest();
    StartHotkeyThread();
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    ReloadHotkey();
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;
    StopHotkeyThread();
    ClosePinnedViewRequest();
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
    // TextInputHost.exe part.
    if (IsModuleNamed(nullptr, L"TextInputHost.exe")) {
        g_isPanelProcess = true;
        return PanelModInit();
    }

    if (IsSupportedBrowserProcess()) {
        // Only the browser process writes to the clipboard. With the option
        // off, keep the mod out of Chrome/Edge entirely; Windhawk reloads the
        // mod when the setting changes.
        if (!IsBrowserMainProcess() ||
            !IsBrowserClipboardHistoryOverrideEnabled()) {
            return FALSE;
        }

        g_isBrowserProcess = true;
        g_includePrivateBrowserClipboard = true;
        return BrowserModInit();
    }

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
    // TextInputHost.exe part.
    if (g_isPanelProcess) {
        PanelModAfterInit();
        return;
    }

    if (g_isBrowserProcess) {
        return;
    }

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

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = FALSE;

    // TextInputHost.exe part.
    if (g_isPanelProcess) {
        if ((Wh_GetIntSetting(L"keepOpen.afterPaste") != 0) != g_keepOpen) {
            // Reload, to add or remove the hooks the option needs.
            *bReload = TRUE;
            return TRUE;
        }
        PanelModSettingsChanged();
        return TRUE;
    }

    if (g_isBrowserProcess) {
        bool enabled = IsBrowserClipboardHistoryOverrideEnabled();
        g_includePrivateBrowserClipboard = enabled;
        if (!enabled) {
            // Remove the browser hook as soon as the user turns the option off.
            *bReload = TRUE;
        }
        return TRUE;
    }

    if (g_isToolModProcessLauncher) {
        return TRUE;
    }

    WhTool_ModSettingsChanged();
    return TRUE;
}

void Wh_ModUninit() {
    // TextInputHost.exe part.
    if (g_isPanelProcess) {
        PanelModUninit();
        return;
    }

    if (g_isBrowserProcess) {
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
