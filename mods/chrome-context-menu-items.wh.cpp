// ==WindhawkMod==
// @id              chrome-context-menu-items
// @name            Chrome Context Menu Items
// @description     Hide, add, group, and reorder Chrome context menu items, restyle Chrome's menus, and tweak tabs and extension buttons
// @version         1.2.0
// @author          DanRotaru
// @github          https://github.com/DanRotaru
// @homepage        https://dan13.me/
// @include         chrome.exe
// @architecture    x86-64
// @compilerOptions -lshell32 -lole32
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModSettings==
/*
- menus:
  - applyToPageMenu: true
    $name: Apply to page context menu
    $description: Right-click menus on the web page, including link, image, and text-selection menus.
  - applyToAppMenu: true
    $name: Apply to the three-dot menu
    $description: The main Chrome menu and its submenus.
  - applyToTabMenu: true
    $name: Apply to tab context menus
    $description: Right-click menus on tabs, tab groups, and tab strip buttons.
  - applyToBookmarkMenu: true
    $name: Apply to bookmark menus
    $description: Bookmark context menus and bookmark folder drop-downs.
  - applyToOtherMenus: true
    $name: Apply to other menus
    $description: Any remaining Chrome menu, such as toolbar button, omnibox, and download menus.
  - fontSize: "default"
    $name: Font size
    $options:
    - default: Chrome default
    - "12": "12"
    - "13": "13"
    - "14": "14"
    - "15": "15"
    - "16": "16"
    - "17": "17"
    - "18": "18"
    - "19": "19"
    - "20": "20"
    - "21": "21"
    - "22": "22"
    - "23": "23"
    - "24": "24"
  - verticalSpacing: "default"
    $name: Item vertical spacing
    $description: Caps the vertical margin within each menu item.
    $options:
    - default: Chrome default
    - "0": "0"
    - "1": "1"
    - "2": "2"
    - "3": "3"
    - "4": "4"
    - "5": "5"
    - "6": "6"
  - cornerRadius: "8"
    $name: Menu item corner radius
    $description: Rounds the hover and selection background of individual menu items. Does not change the outer menu corners.
    $options:
    - default: Chrome default
    - "0": "0"
    - "1": "1"
    - "2": "2"
    - "3": "3"
    - "4": "4"
    - "5": "5"
    - "6": "6"
    - "7": "7"
    - "8": "8"
    - "9": "9"
    - "10": "10"
    - "11": "11"
    - "12": "12"
  - groupPadding: "4"
    $name: Menu group extra padding
    $description: Adds space on all four sides inside the menu frame. Close and reopen menus after changing settings.
    $options:
    - default: Chrome default
    - "0": "0"
    - "1": "1"
    - "2": "2"
    - "3": "3"
    - "4": "4"
    - "5": "5"
    - "6": "6"
    - "7": "7"
    - "8": "8"
    - "9": "9"
    - "10": "10"
    - "11": "11"
    - "12": "12"
    - "13": "13"
    - "14": "14"
    - "15": "15"
    - "16": "16"
  - groupTopSpacing: "6"
    $name: Menu group top spacing
    $description: Sets inner top spacing while preserving the menu border and shadow. Zero removes extra inner space. Chrome default keeps Chrome spacing plus group extra padding.
    $options:
    - default: Chrome default (follow group padding)
    - "0": "0"
    - "1": "1"
    - "2": "2"
    - "3": "3"
    - "4": "4"
    - "5": "5"
    - "6": "6"
    - "7": "7"
    - "8": "8"
    - "9": "9"
    - "10": "10"
    - "11": "11"
    - "12": "12"
    - "13": "13"
    - "14": "14"
    - "15": "15"
    - "16": "16"
  - groupBottomSpacing: "6"
    $name: Menu group bottom spacing
    $description: Sets inner bottom spacing while preserving the menu border and shadow. Zero removes extra inner space. Chrome default keeps Chrome spacing plus group extra padding.
    $options:
    - default: Chrome default (follow group padding)
    - "0": "0"
    - "1": "1"
    - "2": "2"
    - "3": "3"
    - "4": "4"
    - "5": "5"
    - "6": "6"
    - "7": "7"
    - "8": "8"
    - "9": "9"
    - "10": "10"
    - "11": "11"
    - "12": "12"
    - "13": "13"
    - "14": "14"
    - "15": "15"
    - "16": "16"
  - groupExtensions: true
    $name: Group extensions into one context menu item
    $description: Places extension commands inside an Extensions submenu. Close and reopen the page context menu after changing this setting.
  - extensionsGroupOrder: -2
    $name: Extensions group order
    $description: >-
      Position among visible top-level entries: 1 is first, 2 is second.
      Negative positions count from the bottom: -1 is last, -2 is second-last,
      and so on. 0 appends before negative positions are placed. Hidden entries
      and separators do not count. Used when extension grouping is enabled.
  - holdKeysShowOriginalMenu: true
    $name: Hold a shortcut to show Chrome's original page menu
    $description: >-
      When the shortcut below is held as the page context menu opens, the menu
      appears exactly as Chrome built it: no hidden entries, custom commands,
      Custom and Extensions groups, or appearance changes.
  - originalMenuShortcut: Ctrl+Shift
    $name: Original page menu shortcut
    $description: >-
      Keys joined with +, for example Ctrl+Shift, Ctrl+Alt, or Shift+Alt+O.
      Use any of Ctrl, Shift, Alt, and Win, plus at most one letter, digit, or
      F1-F24 key. Case and spaces are ignored. An invalid value uses
      Ctrl+Shift. Used when the toggle above is on.
  $name: Settings
- themes:
  - customItemBackgroundColor: false
    $name: Enable custom menu item background color
  - itemBackgroundColor: "#404040"
    $name: Menu item background color (HEX)
    $description: Enter six HEX digits with or without #. Colors standard item backgrounds (including hover/selection) in the enabled menu families and their submenus. Rows without a painted background show the group color. Text and icons retain Chrome's colors. Invalid values use Chrome's color. Close and reopen menus after changing settings.
  - transparency: false
    $name: Enable menu background transparency
    $description: Makes the menu group background translucent while keeping text and icons solid. Applies to the enabled menu families and their submenus. Close and reopen menus after changing settings.
  - backgroundOpacity: "99"
    $name: Menu background opacity (%)
    $description: Used when transparency is enabled. 99 is almost solid; 70 is the most transparent option. Text and icons stay solid. Does not add blur.
    $options:
    - "99": "99"
    - "98": "98"
    - "97": "97"
    - "96": "96"
    - "95": "95"
    - "94": "94"
    - "93": "93"
    - "92": "92"
    - "91": "91"
    - "90": "90"
    - "89": "89"
    - "88": "88"
    - "87": "87"
    - "86": "86"
    - "85": "85"
    - "84": "84"
    - "83": "83"
    - "82": "82"
    - "81": "81"
    - "80": "80"
    - "79": "79"
    - "78": "78"
    - "77": "77"
    - "76": "76"
    - "75": "75"
    - "74": "74"
    - "73": "73"
    - "72": "72"
    - "71": "71"
    - "70": "70"
  - customBackgroundColor: false
    $name: Enable custom menu background color
  - backgroundColor: "#202020"
    $name: Menu background color (HEX)
    $description: Enter six HEX digits, with or without a leading # (for example, #202020). Applies to the enabled menu families and their submenus. Works with background opacity. Invalid values use Chrome's color. Close and reopen menus after changing settings.
  - groupBorder: true
    $name: Show custom menu group border
    $description: Adds a solid 1-DIP rounded outline outside the menu fill, within the shadow margin. Off restores Chrome's native frame. Applies to the enabled menu families and their submenus. Close and reopen menus after changing settings.
  - groupBorderColor: "#3b3b3b"
    $name: Menu group border color (HEX)
    $description: Enter six HEX digits with or without # (for example, #606060). Invalid values use #606060. The border stays solid when background transparency is enabled.
  $name: Themes
- hideContextMenuItems:
  - hideNavigation: false
    $name: Hide Back, Forward and Reload
    $description: Hides the page navigation entries at the top of the page context menu. Keyboard shortcuts and toolbar buttons keep working.
  - hideAskGemini: true
    $name: Hide Ask Gemini
    $description: Hides Gemini's page and selected-text context-menu entry.
  - hidePrint: true
    $name: Hide Print
  - hideCast: true
    $name: Hide Cast
  - hideSaveAs: true
    $name: Hide Save as
    $description: Hides Save page as, leaving link, image, and media saving available.
  - hideReadingMode: true
    $name: Hide Open in reading mode
  - hideGoogleLens: true
    $name: Hide Search tab with Google Lens
    $description: Hides the page search entry, leaving image and video-frame search available.
  - hideSendToDevices: true
    $name: Hide Send to your devices
  - hideQrCode: true
    $name: Hide Create QR Code
  - hideTranslate: true
    $name: Hide Translate to language
    $description: Hides page translation regardless of the target language. Selected-text translation remains available.
  - hideTranslateSelection: true
    $name: Hide Translate selection to {LANGUAGE}
    $description: Hides selected-text translation regardless of the target language. Page translation has its own toggle.
  - hideViewSource: false
    $name: Hide View page source
  - hideSaveLinkAs: false
    $name: Hide Save link as
  - hideOpenLinkInSplitView: true
    $name: Hide Open link in split view
  - hideSearchImageWithGoogleLens: true
    $name: Hide Search image with Google Lens
  - hideSearchWebFor: false
    $name: Hide Search Google for "..."
    $description: Hides the selected-text web search entry for any search engine, in the current or a new tab.
  - hideCopyLinkToHighlight: false
    $name: Hide Copy link to highlight
    $description: Also hides Recopy link to highlight and Remove highlight.
  - hideOpenLinkInNewWindow: false
    $name: Hide Open link in new window / incognito window
  - hideOpenLinkInProfile: false
    $name: Hide Open link as / in other profile
    $description: Hides the single-profile entry and the profile submenu.
  - hidePictureInPicture: false
    $name: Hide Picture in picture
  - hideMediaLoopControls: false
    $name: Hide Loop and Show controls
    $description: Hides the media toggles shown on video and audio elements.
  - hideEmoji: false
    $name: Hide Emoji
    $description: Hides the emoji entry in text fields. Win+. keeps working.
  - hideSpellCheck: false
    $name: Hide Spell check and Writing direction
    $description: Hides the spell-check options and writing direction submenus in text fields. Spelling suggestions for a misspelled word stay visible.
  - hidePasswordsAutofill: false
    $name: Hide Password manager and Autofill entries
    $description: Hides password, passkey, autofill and autofill feedback entries in form fields.
  - hideInspect: false
    $name: Hide Inspect
    $description: Hides Inspect and Inspect background page. Ctrl+Shift+I and F12 keep working.
  - hideIcons: false
    $name: Hide menu item icons
    $description: Hides leading icons in the enabled menu families. Reopen menus after changing. Checkmarks and submenu arrows remain visible.
  - hideMainPageMenuIcons: true
    $name: Hide icons only in the main page context menu
    $description: >-
      Hides leading icons only on the first level of the web page right-click
      menu. Submenus, including Extensions, and other Chrome menus keep their
      icons. Independent of appearance scopes. Leave Hide menu item icons off
      to preserve submenu and other-menu icons. Close and reopen menus after changing.
  - hideShortcutLabels: true
    $name: Hide keyboard shortcut labels
    $description: Hides shortcut text in the enabled menu families without disabling keyboard shortcuts. Reopen menus after changing.
  - hiddenCustomItems:
    - - enabled: true
        $name: Enabled
      - label: ""
        $name: Label contains
        $description: >-
          Hides page context-menu items whose label contains this text,
          ignoring letter case. Includes Chrome commands, extension entries,
          submenus, and your custom items. Leave empty to ignore this rule.
          Add another entry for each text fragment you want to hide.
    $name: Hide items by label (partial match)
    $description: Applies to the page right-click menu and its submenus. Close and reopen the menu after changing these rules.
  $name: Hide Context menu items
- customItems:
  - - enabled: true
      $name: Enabled
      $description: Uncheck to keep the entry configured without showing it.
    - label: ""
      $name: Menu item text
      $description: Text shown in the context menu. An entry with no text and no command is ignored.
    - order: 0
      $name: Order
      $description: >-
        Position among all visible top-level menu entries: 1 is first, 2 is
        second. -1 is last, -2 is second-last, and so on. 0 appends before
        negative positions are placed. Separators and hidden entries do not
        count. Equal positions keep settings-list order. Out-of-range positions
        go to the nearest end of the menu.
    - command: ""
      $name: Program, document, or URL
      $description: >-
        Full path to an executable, a document, a folder, or a URL, for example
        C:\Windows\System32\notepad.exe. Environment variables such as
        %ProgramFiles% and %USERPROFILE% are expanded. The placeholders listed
        under Arguments work here inside a URL you type, where their values are
        URL-encoded, for example https://www.google.com/search?q={selection}.
        The only other use is a placeholder as the whole start, such as {url}:
        it accepts only http and https addresses, and the entry is hidden
        otherwise, so a page can never choose a program, file or protocol.
    - arguments: ""
      $name: Arguments
      $description: >-
        Command line passed to the program. Quote any argument that contains
        spaces, including placeholders: "{url}". Environment variables are
        expanded. Placeholders: {url} link address, {page} page address,
        {title} page title, {selection} selected text, {src} image, video or
        audio address, {frame} address of the clicked frame (the page address
        outside frames). An entry that uses {url}, {selection} or {src} appears
        only when there is a value, for example {url} only on links. Values are
        quoted for the usual Windows rules, which batch files (.bat, .cmd),
        cmd.exe, PowerShell, wsl and bash don't follow, so entries that pass
        placeholders to those are not run. A value starting with - is still
        read as an option even inside quotes; put -- before placeholders if the
        program supports it, for example -- "{url}".
    - urlFilter: ""
      $name: Show only on pages
      $description: >-
        Shows this entry only on pages whose address matches one of these
        patterns, separated by spaces or semicolons. * matches any text within
        the site name or within the path, https:// and www. are optional, and a
        pattern without a path, such as github.com, https://github.com or
        localhost:3000, matches the whole site. Example: github.com
        *.wikipedia.org/wiki* youtube.com/watch* . Leave empty to show the
        entry on every page.
    - workingDirectory: ""
      $name: Working directory
      $description: Optional directory the program starts in. Leave empty to use Chrome's.
    - runAsAdmin: false
      $name: Run as administrator
      $description: Uses the runas verb, which shows the Windows elevation prompt.
    - windowState: normal
      $name: Window state
      $options:
      - normal: Normal
      - minimized: Minimized
      - maximized: Maximized
      - hidden: Hidden
    - separatorBefore: false
      $name: Separator above this item
  $name: Custom context menu items
  $description: >-
    Adds your own entries to the web page context menu. Each entry
    runs a program, document, or URL through the Windows shell when clicked.
    Close and reopen menus after changing these settings.
- customItemsGroup:
  - enabled: false
    $name: Group custom context menu items
    $description: Place your custom commands inside one submenu. Off keeps them as separate page-menu entries. Close and reopen the menu after changing.
  - label: "Custom"
    $name: Group text
    $description: Label for the custom commands submenu. Empty text uses Custom.
  - order: -3
    $name: Group order
    $description: Position of the group in the page menu. 1 is first, -1 is last, -3 is third-last, and 0 appends. Individual command orders apply inside the group.
  $name: Custom items group
- tabs:
  - fontSize: "default"
    $name: Font size
    $options:
    - default: Chrome default
    - "12": "12"
    - "13": "13"
    - "14": "14"
    - "15": "15"
    - "16": "16"
    - "17": "17"
    - "18": "18"
    - "19": "19"
    - "20": "20"
    - "21": "21"
    - "22": "22"
    - "23": "23"
    - "24": "24"
  - hideCloseButtons: false
    $name: Hide close buttons
  - iconTitleSpacing: "8"
    $name: Icon to title spacing
    $options:
    - "2": "2"
    - "3": "3"
    - "4": "4"
    - "5": "5"
    - "6": "6"
    - "7": "7"
    - "8": "8"
  $name: Tabs
- extensions:
  - buttonWidth: "34"
    $name: Button width
    $options:
    - "28": "28"
    - "29": "29"
    - "30": "30"
    - "31": "31"
    - "32": "32"
    - "33": "33"
    - "34": "34"
  $name: Extensions
- useSymbolCache: true
  $name: Use the shared symbol cache
  $description: The first time a new Chrome build starts, download a small file with the addresses this mod needs from the mod author's symbol cache on GitHub, instead of Chrome's full debug symbols (several GB). GitHub sees your IP address and which Chrome build you use. Turn off to only use Chromium's symbol server. Restart Chrome to apply.
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Chrome Context Menu Items

Clean up and restyle **Google Chrome's menus**: hide the built-in context menu
entries you never use, add your own commands, group extension entries into one
submenu, and change how menus, tabs and extension buttons look.

![Chrome Context Menu Items demo](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/chrome-context-menu-items/screenshots/main.gif)

Designed for 64-bit Chrome on Windows.

## Features

- **Hide built-in items** - individually hide Back / Forward / Reload (one
  toggle), Ask Gemini, Print, Cast, Save page
  as, Open in reading mode, Search with Google Lens, Send to your devices, Create
  QR Code, Translate, Translate selection, View page source, Save link as, Open
  link in split view and Search image with Google Lens. Optional toggles (off by
  default) also cover Search Google for, Copy link to highlight, Open link in new
  / incognito window, Open link as another profile, Picture in picture, Loop /
  Show controls, Emoji, Spell check / Writing direction, Password manager /
  Autofill entries and Inspect.
- **Hide by label** - hide any page menu entry whose label contains a piece of
  text, ignoring case. Works for Chrome commands, extension entries, submenus and
  your own items (up to 64 rules).
- **Custom commands** - add up to 64 entries to the page right-click menu. Each
  one opens a program, document, folder or URL, with optional arguments, working
  directory and environment variables such as `%USERPROFILE%`, and can run as
  administrator or in a minimized, maximized or hidden window.
- **Context placeholders** - pass what you right-clicked to a custom command:
  `{url}` (link), `{page}`, `{title}`, `{selection}`, `{src}` (image, video or
  audio) and `{frame}` (the clicked frame, or the page outside frames). For
  example, `"{url}"` as the arguments of `firefox.exe` opens a link in Firefox,
  and `https://www.deepl.com/translator#auto/en/{selection}` translates the
  selected text. Placeholders inside a URL are URL-encoded. An entry that uses
  `{url}`, `{selection}` or `{src}` only appears when there is something to
  pass, and one whose address is too long to pass (such as an inline `data:`
  image) is hidden.
- **Per-site commands** - show a custom command only on matching pages, for
  example `github.com` or `youtube.com/watch*`.
- **Chrome's original menu on demand** - optionally hold **Ctrl+Shift** (or a
  shortcut of your choice) while opening the page menu to see it without the
  mod's hidden entries, custom commands, groups and appearance changes (on by
  default).
- **Custom items group** - optionally put your custom commands into one submenu
  with a label of your choice.
- **Extensions submenu** - move all extension commands into a single
  **Extensions** submenu, keeping their icons, submenus, checked states and
  actions.
- **Precise ordering** - place custom items, the Custom group and the Extensions
  submenu at an exact position: `1`, `2`, ... from the top, `-1`, `-2`, ... from the
  bottom, or `0` to append.
- **Menu appearance** - font size, item spacing, item corner radius, group
  padding, top / bottom spacing, custom background colors, background
  transparency and a custom group border.
- **Choose which menus to style** - page right-click, the three-dot menu, tab
  menus, bookmark menus and all other Chrome menus, each with their submenus.
- **Less clutter** - hide leading icons (everywhere, or only in the main page
  menu) and keyboard shortcut labels, without disabling the shortcuts.
- **Tabs and toolbar** - tab title font size, hidden tab close buttons, tab
  icon-to-title spacing and extension button width.

## Placeholders and safety

The page decides the placeholder values, so the mod limits where they can go:

- In **Program, document, or URL**, placeholders work inside a URL you typed
  (after `://`). A placeholder can also be the whole start of the program, such
  as `{url}` to open a link in its default app, but then only `http` and
  `https` addresses are accepted. On other links (`file:`, `mailto:`, app
  protocols) the entry is hidden, so a page can never pick the program, file or
  protocol that runs.
- In **Arguments**, values are quoted for the usual Windows command-line rules,
  so `"{selection}"` stays one argument. **Batch files** (`.bat`, `.cmd`),
  `cmd.exe`, PowerShell, `wsl` and `bash` don't follow those rules and can run
  page text as commands, so an entry that passes placeholders to one of them is
  not run (the mod log says why). The same applies to a shortcut or a launcher
  that starts one of them, which the mod can't detect: don't set those up.
- A value that starts with `-` is still read as an option by the program, even
  inside quotes. Put `--` before placeholders if the program supports it, for
  example `yt-dlp.exe` with `-- "{page}"`.

## Screenshots

Hiding built-in context menu items:

![Hide context menu items](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/chrome-context-menu-items/screenshots/hide-context-menu-items.gif)

Hiding any item by its label, including extension entries:

![Hide custom context menu items](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/chrome-context-menu-items/screenshots/hide-custom-context-menu-items.gif)

Grouping extension commands into one Extensions submenu:

![Group extensions](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/chrome-context-menu-items/screenshots/group-extensions-context-menu.gif)

## Default configuration

Out of the box the mod:

* Styles all menu families with an item corner radius of 8, group padding of 4,
  top / bottom spacing of 6 and a `#3b3b3b` group border. Background
  transparency is off.
* Hides Ask Gemini, Print, Cast, Save page as, Open in reading mode, Search with
  Google Lens, Send to your devices, Create QR Code, both Translate entries, Open
  link in split view and Search image with Google Lens. *Back / Forward /
  Reload*, *View page source* and *Save link as* stay visible.
* Hides icons in the main page right-click menu and keyboard shortcut labels.
* Groups extension commands into an **Extensions** submenu, second-last.
* Adds no custom commands and leaves tabs and extension buttons at Chrome's
  defaults.

Everything is configurable in the mod settings. Use **Chrome default** or
disable an option to restore its normal behavior.

## How it works

The mod hooks Chrome's own menu code in `chrome.dll`: the page context menu
(`RenderViewContextMenu`) to hide, add, group and reorder entries, and the
shared Views menu classes to change fonts, spacing, colors and borders. Tab and
toolbar tweaks hook Chrome's tab and toolbar views.

The mod finds Chrome's functions by their debug symbols. The first time a new
Chrome build starts, Windhawk looks for them in this order, and then saves the
addresses locally, so later starts of that build download nothing:

1. The mod author's
   [Chrome symbol cache](https://github.com/DanRotaru/windhawk-mods-symbols/tree/master/cache/chrome)
   on GitHub (`raw.githubusercontent.com`): a small text file with the addresses
   for that exact build of `chrome.dll`. GitHub sees your IP address and the ID
   of your Chrome build. To skip this step, turn off **Use the shared symbol
   cache** in the mod settings.
2. Chromium's official symbol server
   (`chromium-browser-symsrv.commondatastorage.googleapis.com`), if the cache
   doesn't have the build or is turned off. The full PDB download is several
   gigabytes. The server also sees your IP address and the ID of your Chrome
   build.

Functions with parameters are matched by their full decorated names, so if
Chrome changes a function's signature, that feature is unavailable instead of
being hooked with the wrong arguments.

If preparing a new build takes longer than 5 seconds, Chrome starts without the
mod's changes and a tray icon reports the progress. Restart Chrome once it says
setup is complete.

The context placeholders come from the details Chrome hands to the page menu
when it opens. The page title is read through Chrome's own `WebContents`
functions. The link, selection, media, page and frame addresses are fields of
Chrome's context menu data, located for Chrome 157. On every menu the mod checks
that each field looks like a valid address or text, and that the page address
read there matches the address Chrome reports for the tab. If a Chrome update
moves the fields, these checks hide the entries that need them in nearly all
cases. They can't prove every field is right: a change that only moves the
fields after the page address could still pass `{frame}` the wrong address.

### Notes

* Close and reopen menus after changing settings. Open menus are closed when the
  mod is disabled or updated.
* If the mod is disabled while the debug symbols for a new Chrome build are
  still downloading, Windhawk waits for the download to finish before unloading
  the mod, which can take several minutes.
* The tab, extension button and menu font / spacing / corner radius options
  overlap with Chrome Native UI Tweaks. If you use both mods, configure each of
  those options in one mod only and leave it at Chrome default in the other.
* This mod started from [Chrome Native UI Tweaks](https://windhawk.net/mods/chrome-native-ui-tweaks)
  by Dron007 - thanks!
*/
// ==/WindhawkModReadme==
// clang-format on

#include <windows.h>
#include <shellapi.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <climits>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

static constexpr PCWSTR kChromeSymbolServer =
    L"https://chromium-browser-symsrv.commondatastorage.googleapis.com";
// Windhawk appends pdb_<GUID><age>.txt.
static constexpr PCWSTR kChromeSymbolCacheUrl =
    L"https://raw.githubusercontent.com/DanRotaru/windhawk-mods-symbols/master/cache/chrome/";
static constexpr DWORD kChromeStartupWaitMs = 5000;
// How long the setup tray icon stays after reporting the result.
static constexpr DWORD kSetupNotificationLingerMs = 60000;
static constexpr wchar_t kChromeWidgetWindowClassPrefix[] = L"Chrome_WidgetWin_";

static constexpr int kChromeDefaultTabPreTitlePadding = 8;
static constexpr int kChromeDefaultExtensionButtonWidth = 34;

// Chrome 151-154 LayoutConstant ordinals for the tab constants used below.
static constexpr int kLayoutTabAfterTitlePadding = 33;
static constexpr int kLayoutTabAlertIndicatorCaptureIconWidth = 34;
static constexpr int kLayoutTabAlertIndicatorIconWidth = 35;
static constexpr int kLayoutTabCloseButtonSize = 36;
static constexpr int kLayoutTabHeight = 37;
static constexpr int kLayoutTabStripHeight = 38;
static constexpr int kLayoutTabStripPadding = 39;
static constexpr int kLayoutTabSeparatorHeight = 40;
static constexpr int kLayoutTabPreTitlePadding = 41;

// -----------------------------------------------------------------------------
// Opaque Chromium types
// -----------------------------------------------------------------------------

struct FontListOpaque;
struct ImageModelOpaque;

struct GfxSizeOpaque {
  int width;
  int height;
};

static_assert(sizeof(GfxSizeOpaque) == 8);

// Chromium object layouts aren't available to this mod at compile time, so use
// generously oversized storage and verify a trailing guard
// after each foreign constructor call. If a guard is overwritten, don't run
// the foreign destructor on an object whose representation may be corrupted.
static constexpr size_t kOpaqueObjectStorageSize = 4096;
static constexpr size_t kOpaqueObjectGuardSize = 256;
static constexpr unsigned char kOpaqueObjectGuardValue = 0xA5;

struct alignas(64) OpaqueObjectStorage {
  unsigned char data[kOpaqueObjectStorageSize];
  unsigned char guard[kOpaqueObjectGuardSize];
};

static void PrepareOpaqueObjectStorage(OpaqueObjectStorage& storage) {
  std::fill_n(storage.guard, kOpaqueObjectGuardSize, kOpaqueObjectGuardValue);
}

static bool IsOpaqueObjectGuardIntact(const OpaqueObjectStorage& storage) {
  return std::all_of(storage.guard, storage.guard + kOpaqueObjectGuardSize,
                     [](unsigned char value) { return value == kOpaqueObjectGuardValue; });
}

// -----------------------------------------------------------------------------
// Function types
// -----------------------------------------------------------------------------

using TypographyGetFontFn = const FontListOpaque* (*)(const void*, int, int);

using LabelSetFontListFn = void (*)(void*, const FontListOpaque*);

// Chrome 152 declares MenuItemView::GetFontList() as returning
// `const gfx::FontList` by value. On Win64 the member-function ABI uses:
// RCX = this, RDX = hidden result buffer.
using MenuItemGetFontListFn = FontListOpaque* (*)(const void*, FontListOpaque*);

using MenuItemGetVerticalMarginFn = int (*)(const void*);

using ContextMenuIsCommandIdVisibleFn = bool (*)(const void*, int);
using MenuItemSetIconFn = void (*)(void*, const ImageModelOpaque*);
using MenuShouldShowAcceleratorTextFn = bool (*)(const void*, const void*, void*);

// Menu-scope tracking. Chrome shows one menu chain per UI thread at a time, so
// the owner that is about to run a menu identifies every item and container
// painted until the next menu runs.
// views::MenuController::Run(Widget*, MenuButtonController*, MenuItemView*,
//   const gfx::Rect&, MenuAnchorPosition, MenuSourceType, MenuType, bool,
//   aura::Window*)
using MenuControllerRunFn = void (*)(void*, void*, void*, void*, const void*,
                                     int, int, int, bool, void*);
// views::View::ShowContextMenuForViewImpl(View*, const gfx::Point&,
//   ui::mojom::MenuSourceType)
using ShowContextMenuForViewFn = void (*)(void*, void*, const void*, int);
using ToolkitDelegateRunMenuAtFn = void (*)(void*, void*, const void*, int);
using AppMenuCtorFn = void (*)(void*, void*, void*, int, void*);
// AppMenu::RunMenu(MenuButtonController*, ui::mojom::MenuSourceType) and
// AppMenu::RunMenu(Widget*, const gfx::Rect&, ui::mojom::MenuSourceType).
using AppMenuRunMenuButtonFn = void (*)(void*, void*, int);
using AppMenuRunMenuWidgetFn = void (*)(void*, void*, const void*, int);
// static views::MenuController* views::MenuController::GetActiveInstance()
using MenuControllerGetActiveInstanceFn = void* (*)();
// views::MenuController::Cancel(ExitType)
using MenuControllerCancelFn = void (*)(void*, int);
// views::MenuController::ExitType::kAll: close every open menu level.
static constexpr int kMenuControllerExitAll = 1;
using BookmarkContextMenuCtorFn = void (*)(void*, void*, void*, void*, int,
                                           const void*, bool, bool);
using BookmarkContextMenuRunMenuAtFn = void (*)(void*, const void*, int);
using BookmarkMenuControllerCtorFn = void (*)(void*, void*, void*, const void*,
                                              size_t, bool);
using BookmarkMenuControllerRunMenuAtFn = void (*)(void*, void*);
using TabStripControllerShowContextMenuForTabFn = void (*)(void*, void*,
                                                           const void*, int);

// ui/native_theme/native_theme.h: NativeTheme::MenuItemExtraParams. Chrome
// 153's PaintMenuItemBackground reads only corner_radius at offset 4.
struct MenuItemExtraParamsOpaque {
  bool isSelected;
  int cornerRadius;
};
static_assert(sizeof(MenuItemExtraParamsOpaque) == 8);

// The adjusted copy passed back to Chrome. The zeroed tail means a field added
// after corner_radius in a later build reads as its default instead of stack
// garbage.
struct MenuItemExtraParamsCopy {
  MenuItemExtraParamsOpaque params;
  unsigned char tail[56] = {};
};

struct GfxInsetsOpaque {
  int top, left, bottom, right;
};
static_assert(sizeof(GfxInsetsOpaque) == 16);

using PaintMenuItemBackgroundFn = void (*)(const void*, void*, const void*, int,
                                         const void*, const MenuItemExtraParamsOpaque*);
// Win64 member return: RCX = this, RDX = hidden gfx::Insets result.
using MenuContainerGetInsetsFn = GfxInsetsOpaque* (*)(const void*, GfxInsetsOpaque*);
using MenuContainerHasBubbleBorderFn = bool (*)(const void*);

using MenuContainerPaintBackgroundFn = void (*)(void*, void*);
using CanvasSaveLayerAlphaFn = void (*)(void*, uint8_t);
using CanvasRestoreFn = void (*)(void*);
using CanvasDrawColorFn = void (*)(void*, uint32_t, int);
using ColorProviderGetColorFn = uint32_t (*)(const void*, int);
struct GfxRectOpaque { int x, y, width, height; };
struct GfxVector2dOpaque { int x, y; };
static_assert(sizeof(GfxRectOpaque) == 16);
using ViewGetLocalBoundsFn = GfxRectOpaque* (*)(const void*, GfxRectOpaque*);
using MenuContainerGetCornerRadiusFn = int (*)(const void*);
using MenuConfigInstanceFn = const void* (*)();
using MenuConfigCornerRadiusFn = int (*)(const void*, const void*);
using RoundRectPainterDeletingDtorFn = void* (*)(void*, unsigned int);
using RoundRectPainterCtorFn = void (*)(void*, uint32_t, int);
using RoundRectPainterPaintFn = void (*)(void*, void*, const GfxSizeOpaque*);
using CanvasTranslateFn = void (*)(void*, const GfxVector2dOpaque*);
// SkBlendMode::kClear: discard destination pixels in the current paint clip.
static constexpr int kSkBlendModeClear = 0;
// SkBlendMode::kSrcIn: replace RGB while preserving the painted alpha mask.
static constexpr int kSkBlendModeSrcIn = 5;

using FontListCopyCtorFn = void (*)(FontListOpaque*, const FontListOpaque*);

using FontListGetFontSizeFn = int (*)(const FontListOpaque*);

// gfx::FontList is returned through a hidden sret buffer on Win64:
// RCX = this
// RDX = result buffer
// R8  = size delta
using FontListDeriveWithSizeDeltaFn =
    FontListOpaque* (*)(const FontListOpaque*, FontListOpaque*, int);

using OpaqueObjectDtorFn = void (*)(void*);

using FontListDtorFn = void (*)(FontListOpaque*);

using TabTitleCtorFn = void (*)(void*);
using TabTitleDtorFn = void (*)(void*);

using TabCloseButtonCtorFn = void (*)(void*, void*, void*);

using TabCloseButtonDtorFn = void (*)(void*);

using ViewSetVisibleFn = void (*)(void*, bool);

using ViewInvalidateLayoutFn = void (*)(void*, bool);

using ViewPreferredSizeChangedFn = void (*)(void*);

using GetLayoutConstantFn = int (*)(int);

using ToolbarActionViewCtorFn = void (*)(void*, void*, void*);

// gfx::Size is returned through a hidden sret buffer for this Win64 C++
// instance method:
// RCX = this
// RDX = result buffer
// R8  = const views::SizeBounds&
using ToolbarActionViewCalculatePreferredSizeFn = GfxSizeOpaque* (*)(const void*, GfxSizeOpaque*, const void*);

using ToolbarActionViewDeletingDtorFn = void* (*)(void*, unsigned int);

using ToolbarActionViewUpdateStateFn = void (*)(void*);

// ExtensionsToolbarDesktop(Browser*, DisplayMode)
using ExtensionsToolbarDesktopCtorFn = void (*)(void*, void*, int);

using ExtensionsToolbarDesktopDeletingDtorFn = void* (*)(void*, unsigned int);

// -----------------------------------------------------------------------------
// Custom context menu items
// -----------------------------------------------------------------------------

// base::WideToUTF16 returns std::u16string by value. Win64 free-function ABI:
// RCX = hidden result buffer, RDX = const std::wstring_view& (16 bytes, so it
// is passed indirectly).
struct ChromeWideStringPieceOpaque {
  const wchar_t* data;
  size_t size;
};
static_assert(sizeof(ChromeWideStringPieceOpaque) == 16);

using WideToUTF16Fn = void* (*)(void*, const ChromeWideStringPieceOpaque*);

// RenderViewContextMenu::ExecuteCommand(int command_id, int event_flags)
using ContextMenuExecuteCommandFn = void (*)(void*, int, int);

// ToolkitDelegateViews::Init(ui::SimpleMenuModel* menu_model) receives the
// finished model and turns it into views. Taking the model from this argument
// avoids having to know where menu_model_ lives inside the menu object, and
// avoids RenderViewContextMenuBase's AddMenuItem/AddSeparator, whose `this` is
// the RenderViewContextMenuProxy subobject rather than the menu itself.
using ToolkitDelegateInitFn = void (*)(void*, void*);

// ui::SimpleMenuModel::AddItem(int command_id, const std::u16string& label)
using SimpleMenuModelAddItemFn = void (*)(void*, int, const void*);
// ui::SimpleMenuModel::AddSeparator(ui::MenuSeparatorType)
using SimpleMenuModelAddSeparatorFn = void (*)(void*, int);
using SimpleMenuModelInsertItemAtFn = void (*)(void*, size_t, int, const void*);
using SimpleMenuModelInsertSeparatorAtFn = void (*)(void*, size_t, int);
using SimpleMenuModelGetItemCountFn = size_t (*)(const void*);
using SimpleMenuModelGetTypeAtFn = int (*)(const void*, size_t);
using SimpleMenuModelIsVisibleAtFn = bool (*)(const void*, size_t);
using SimpleMenuModelGetLabelAtFn = void* (*)(const void*, void*, size_t);
using SimpleMenuModelGetSubmenuModelAtFn = void* (*)(const void*, size_t);
using AddMenuItemFromModelAtFn = void* (*)(void*, size_t, void*, size_t, int);
using MenuItemViewDtorFn = void (*)(void*);
using SimpleMenuModelCtorFn = void* (*)(void*, void*);
using SimpleMenuModelDtorFn = void (*)(void*);
using SimpleMenuModelInsertSubMenuAtFn = void (*)(void*, size_t, int, const void*, void*);
using PageContextMenuCtorFn = void* (*)(void*, void*, const void*, bool, bool);
// static content::WebContents* WebContents::FromRenderFrameHost(RenderFrameHost*)
using WebContentsFromRenderFrameHostFn = void* (*)(void*);
// const std::u16string& WebContentsImpl::GetTitle(). WebContents is the
// primary base of WebContentsImpl, so the pointer FromRenderFrameHost returns
// is the `this` GetTitle expects (verified in Chrome 157's disassembly).
using WebContentsGetTitleFn = const void* (*)(void*);
// const GURL& WebContentsImpl::GetLastCommittedURL() const, called the same way.
using WebContentsGetLastCommittedUrlFn = const void* (*)(void*);
using ExtensionMatcherCtorFn = void* (*)(void*, void*, void*, void*, void*);
using ExtensionMatcherDtorFn = void (*)(void*);
static constexpr int kMenuModelTypeSeparator = 3;

// ui::NORMAL_SEPARATOR
static constexpr int kNormalMenuSeparator = 0;

// -----------------------------------------------------------------------------
// Resolved functions
// -----------------------------------------------------------------------------

static TypographyGetFontFn g_TypographyGetFontOriginal;
static LabelSetFontListFn g_LabelSetFontList;

static MenuItemGetFontListFn g_MenuItemGetFontListOriginal;
static MenuItemGetVerticalMarginFn g_MenuItemGetVerticalMarginOriginal;
static ContextMenuIsCommandIdVisibleFn g_ContextMenuIsCommandIdVisibleOriginal;
static ContextMenuIsCommandIdVisibleFn g_ContextMenuIsCommandIdEnabledOriginal;
static ContextMenuIsCommandIdVisibleFn g_ContextMenuIsCommandIdCheckedOriginal;
static ContextMenuExecuteCommandFn g_ContextMenuExecuteCommandOriginal;
static SimpleMenuModelAddItemFn g_SimpleMenuModelAddItem;
static SimpleMenuModelAddSeparatorFn g_SimpleMenuModelAddSeparator;
static SimpleMenuModelInsertItemAtFn g_SimpleMenuModelInsertItemAt;
static SimpleMenuModelInsertSeparatorAtFn g_SimpleMenuModelInsertSeparatorAt;
static SimpleMenuModelGetItemCountFn g_SimpleMenuModelGetItemCount;
static SimpleMenuModelGetTypeAtFn g_SimpleMenuModelGetTypeAt;
static SimpleMenuModelIsVisibleAtFn g_SimpleMenuModelIsVisibleAt;
static SimpleMenuModelGetLabelAtFn g_SimpleMenuModelGetLabelAt;
static SimpleMenuModelGetSubmenuModelAtFn g_SimpleMenuModelGetSubmenuModelAtOriginal;
static AddMenuItemFromModelAtFn g_AddMenuItemFromModelAtOriginal;
static MenuItemViewDtorFn g_MenuItemViewDtorOriginal;
static SimpleMenuModelCtorFn g_SimpleMenuModelCtor;
static SimpleMenuModelDtorFn g_SimpleMenuModelDtor;
static SimpleMenuModelInsertSubMenuAtFn g_SimpleMenuModelInsertSubMenuAt;
static PageContextMenuCtorFn g_PageContextMenuCtorOriginal;
static WebContentsFromRenderFrameHostFn g_WebContentsFromRenderFrameHost;
static WebContentsGetTitleFn g_WebContentsGetTitle;
static WebContentsGetLastCommittedUrlFn g_WebContentsGetLastCommittedUrl;
static ExtensionMatcherCtorFn g_ExtensionMatcherCtorOriginal;
static ExtensionMatcherDtorFn g_ExtensionMatcherDtorOriginal;
static WideToUTF16Fn g_WideToUTF16;
static MenuItemSetIconFn g_MenuItemSetIconOriginal;
static MenuShouldShowAcceleratorTextFn g_MenuShouldShowAcceleratorTextOriginal;

// -----------------------------------------------------------------------------
// Menu scope
// -----------------------------------------------------------------------------

enum MenuScope : int {
  kMenuScopeOther = 0,
  kMenuScopePage,
  kMenuScopeApp,
  kMenuScopeTab,
  kMenuScopeBookmark,
  // A page menu opened with the original-menu shortcut held. Never styled.
  kMenuScopeOriginalPage,
  kMenuScopeCount,
};

static std::atomic_bool g_menuScopeEnabled[kMenuScopeCount];

// Cleared when views::MenuController::Run can't be hooked. Without that latch
// a stale claim would leak into unrelated menus, so scoping is switched off and
// the appearance settings apply to every menu, as they did before scoping.
static std::atomic_bool g_menuScopeDetectionReady = false;

// Set by the owner that is about to build and run a menu, then consumed by
// views::MenuController::Run. It stays set across the owner's build phase so
// that item hooks running before the menu is shown see the right scope.
// -1 means no owner claimed the next menu.
static thread_local int g_pendingMenuScope = -1;
static thread_local int g_activeMenuScope = kMenuScopeOther;

static void SetPendingMenuScope(int scope) { g_pendingMenuScope = scope; }

static int CurrentMenuScope() {
  const int scope = g_pendingMenuScope >= 0 ? g_pendingMenuScope : g_activeMenuScope;
  return scope >= 0 && scope < kMenuScopeCount ? scope : kMenuScopeOther;
}

// Whether the mod's appearance settings apply to the menu being built or drawn.
static bool MenuStylingEnabled() {
  if (!g_menuScopeDetectionReady.load(std::memory_order_relaxed)) return true;
  return g_menuScopeEnabled[CurrentMenuScope()].load(std::memory_order_relaxed);
}

static MenuControllerRunFn g_MenuControllerRunOriginal;
static MenuControllerGetActiveInstanceFn g_MenuControllerGetActiveInstance;
static MenuControllerCancelFn g_MenuControllerCancel;
static ToolkitDelegateInitFn g_ToolkitDelegateInitOriginal;
static ToolkitDelegateRunMenuAtFn g_ToolkitDelegateRunMenuAtOriginal;
static AppMenuCtorFn g_AppMenuCtorOriginal;
static AppMenuRunMenuButtonFn g_AppMenuRunMenuButtonOriginal;
static AppMenuRunMenuWidgetFn g_AppMenuRunMenuWidgetOriginal;
static TabStripControllerShowContextMenuForTabFn g_ShowContextMenuForTabOriginal;
static ShowContextMenuForViewFn g_TabStripContextMenuOriginal;
static ShowContextMenuForViewFn g_TabViewContextMenuOriginal;
static ShowContextMenuForViewFn g_TabGroupHeaderContextMenuOriginal;
static ShowContextMenuForViewFn g_TabGroupHeaderViewContextMenuOriginal;
static ShowContextMenuForViewFn g_TabStripComboButtonContextMenuOriginal;
static ShowContextMenuForViewFn g_BookmarkBarContextMenuOriginal;
static BookmarkContextMenuCtorFn g_BookmarkContextMenuCtorOriginal;
static BookmarkContextMenuRunMenuAtFn g_BookmarkContextMenuRunMenuAtOriginal;
static BookmarkMenuControllerCtorFn g_BookmarkMenuControllerCtorOriginal;
static BookmarkMenuControllerRunMenuAtFn g_BookmarkMenuControllerRunMenuAtOriginal;
static void (*g_EmptyImageModelCtor)(void*);
static void (*g_EmptyImageModelDtor)(void*);
static std::atomic_bool g_hideMenuIcons = false;
static std::atomic_bool g_hideMainPageMenuIcons = false;
static std::mutex g_pageMenuIconMutex;
static std::unordered_set<void*> g_pageMenuRootModels;
static std::unordered_set<void*> g_mainPageMenuItemViews;
static std::unordered_set<const void*> g_pageLabelModels;
// Total size of the three page-menu sets above, so the SimpleMenuModel and
// MenuItemView hooks, which run for every Chrome menu, can skip the lock while
// no page menu is tracked. Updated under g_pageMenuIconMutex.
static std::atomic<size_t> g_pageMenuTrackedCount = 0;
static std::mutex g_hiddenLabelPatternsMutex;
static std::shared_ptr<const std::vector<std::wstring>> g_hiddenLabelPatterns =
    std::make_shared<const std::vector<std::wstring>>();
static thread_local bool g_buildingMainPageMenuItem = false;
static std::atomic_bool g_hideMenuShortcutLabels = false;
static PaintMenuItemBackgroundFn g_PaintMenuItemBackgroundOriginal;
static MenuContainerGetInsetsFn g_MenuContainerGetInsetsOriginal;
static MenuContainerGetInsetsFn g_ViewGetInsets;
static MenuContainerHasBubbleBorderFn g_MenuContainerHasBubbleBorder;
static MenuContainerPaintBackgroundFn g_MenuContainerPaintBackgroundOriginal;
static MenuContainerPaintBackgroundFn g_ViewOnPaintBorderOriginal;
static thread_local const void* g_pendingMenuBorderView = nullptr;
static CanvasSaveLayerAlphaFn g_CanvasSaveLayerAlpha;
static CanvasRestoreFn g_CanvasRestore;
static CanvasDrawColorFn g_CanvasDrawColor;
static ColorProviderGetColorFn g_ColorProviderGetColorOriginal;
static ViewGetLocalBoundsFn g_ViewGetLocalBounds;
static MenuContainerGetCornerRadiusFn g_MenuContainerGetCornerRadius;
static MenuConfigInstanceFn g_MenuConfigInstance;
static MenuConfigCornerRadiusFn g_MenuConfigCornerRadius;
static RoundRectPainterCtorFn g_RoundRectPainterCtor;
static RoundRectPainterPaintFn g_RoundRectPainterPaint;
static OpaqueObjectDtorFn g_RoundRectPainterDtor;
static RoundRectPainterDeletingDtorFn g_RoundRectPainterDeletingDtor;
static CanvasRestoreFn g_CanvasSave;
static CanvasTranslateFn g_CanvasTranslate;
// Scoped to NativeTheme's single background-color lookup on this thread.
// Never mutate the shared ColorProvider or its cached theme colors.
static thread_local const void* g_menuItemPaintColorProvider = nullptr;
static thread_local bool g_normalizeMenuBackgroundAlpha = false;
static thread_local uint32_t g_menuItemPaintColor = 0;
// Inside NativeTheme::PaintMenuItemBackground: the fill color GetColor just
// returned (0 once used), so its rounded fill can be drawn anti-aliased.
static thread_local bool g_paintingMenuItemBackground = false;
static thread_local uint32_t g_menuItemPaintedColor = 0;
static FontListCopyCtorFn g_FontListCopyCtor;

static FontListGetFontSizeFn g_FontListGetFontSize;
static FontListDeriveWithSizeDeltaFn g_FontListDeriveWithSizeDelta;
static FontListDtorFn g_FontListDtor;

static TabTitleCtorFn g_TabTitleCtorOriginal;
static TabTitleDtorFn g_TabTitleDtorOriginal;
static TabCloseButtonCtorFn g_TabCloseButtonCtorOriginal;
static TabCloseButtonDtorFn g_TabCloseButtonDtorOriginal;

static ViewSetVisibleFn g_ViewSetVisibleOriginal;
static ViewInvalidateLayoutFn g_ViewInvalidateLayout;
static ViewPreferredSizeChangedFn g_ViewPreferredSizeChanged;
static GetLayoutConstantFn g_GetLayoutConstantOriginal;

static ToolbarActionViewCtorFn g_ToolbarActionViewCtorOriginal;

static ToolbarActionViewCalculatePreferredSizeFn g_ToolbarActionViewCalculatePreferredSizeOriginal;

static ToolbarActionViewDeletingDtorFn g_ToolbarActionViewDeletingDtorOriginal;

static ToolbarActionViewUpdateStateFn g_ToolbarActionViewUpdateState;

static ExtensionsToolbarDesktopCtorFn g_ExtensionsToolbarDesktopCtorOriginal;

static ExtensionsToolbarDesktopDeletingDtorFn g_ExtensionsToolbarDesktopDeletingDtorOriginal;

// -----------------------------------------------------------------------------
// State
// -----------------------------------------------------------------------------

static std::atomic_bool g_chromeSetupStarted = false;
static std::atomic_bool g_hooksActivated = false;
static std::atomic_bool g_chromePreparationSucceeded = false;
// Once the bounded startup wait is abandoned, the resolver may still finish
// to save prepared addresses, but hooks must stay inactive in this
// Chrome instance. Late activation would miss constructor-tracked UI objects.
static std::atomic_bool g_hookActivationAbandoned = false;

// Worker creation and teardown are synchronized so Wh_ModBeforeUninit can't
// miss a thread that is being created concurrently from the chrome.dll load
// hook. g_unloading and g_chromeSetupInProgress are guarded by g_workerMutex.
static std::mutex g_workerMutex;
static std::condition_variable g_workerCondition;
static bool g_unloading = false;
static bool g_chromeSetupInProgress = false;
static HANDLE g_chromePreparationThread;
static HANDLE g_chromePreparationDoneEvent;
static HANDLE g_setupNotificationThread;
static HANDLE g_setupNotificationStopEvent;

static std::atomic_int g_menuFontSize = -1;
static std::atomic_int g_tabFontSize = -1;

static std::atomic_int g_tabPreTitlePadding = kChromeDefaultTabPreTitlePadding;

static std::atomic_int g_extensionButtonWidth = kChromeDefaultExtensionButtonWidth;

// -1 = Chrome default.
static std::atomic_int g_menuVerticalSpacing = -1;

// chrome/app/chrome_command_ids.h. Scope these IDs to RenderViewContextMenu:
// IDs such as Print and Save page are also used by Chrome's application menu.
struct ContextMenuVisibilitySetting {
  PCWSTR setting;
  int commandId;
  // Inclusive end of a command ID range; 0 matches commandId only.
  int commandIdLast = 0;
  std::atomic_bool hidden{false};
};

static ContextMenuVisibilitySetting g_contextMenuVisibility[] = {
    {L"hideContextMenuItems.hideNavigation", 33000},  // IDC_BACK
    {L"hideContextMenuItems.hideNavigation", 33001},  // IDC_FORWARD
    {L"hideContextMenuItems.hideNavigation", 33002},  // IDC_RELOAD
    {L"hideContextMenuItems.hideAskGemini", 50234},   // IDC_CONTENT_CONTEXT_GLIC
    {L"hideContextMenuItems.hidePrint", 35003},       // IDC_PRINT
    {L"hideContextMenuItems.hideCast", 35011},        // IDC_ROUTE_MEDIA
    {L"hideContextMenuItems.hideSaveAs", 35004},      // IDC_SAVE_PAGE
    {L"hideContextMenuItems.hideReadingMode", 50169}, // IDC_CONTENT_CONTEXT_OPEN_IN_READING_MODE
    {L"hideContextMenuItems.hideGoogleLens", 50174},  // IDC_CONTENT_CONTEXT_LENS_REGION_SEARCH
    {L"hideContextMenuItems.hideSendToDevices", 35016}, // IDC_SEND_TAB_TO_SELF
    {L"hideContextMenuItems.hideQrCode", 51034},       // IDC_CONTENT_CONTEXT_GENERATE_QR_CODE
    {L"hideContextMenuItems.hideTranslate", 50161},    // IDC_CONTENT_CONTEXT_TRANSLATE
    {L"hideContextMenuItems.hideTranslateSelection", 50179}, // IDC_CONTENT_CONTEXT_PARTIAL_TRANSLATE
    {L"hideContextMenuItems.hideViewSource", 35002},   // IDC_VIEW_SOURCE
    {L"hideContextMenuItems.hideSaveLinkAs", 50103},   // IDC_CONTENT_CONTEXT_SAVELINKAS
    {L"hideContextMenuItems.hideOpenLinkInSplitView", 50111}, // IDC_CONTENT_CONTEXT_OPENLINKSPLITVIEW
    {L"hideContextMenuItems.hideSearchImageWithGoogleLens", 50127}, // IDC_CONTENT_CONTEXT_SEARCHLENSFORIMAGE
    {L"hideContextMenuItems.hideSearchWebFor", 50191},        // IDC_CONTENT_CONTEXT_SEARCHWEBFOR
    {L"hideContextMenuItems.hideSearchWebFor", 50192},        // IDC_CONTENT_CONTEXT_SEARCHWEBFORNEWTAB
    {L"hideContextMenuItems.hideCopyLinkToHighlight", 50158}, // IDC_CONTENT_CONTEXT_COPYLINKTOTEXT
    {L"hideContextMenuItems.hideCopyLinkToHighlight", 50159}, // IDC_CONTENT_CONTEXT_RESHARELINKTOTEXT
    {L"hideContextMenuItems.hideCopyLinkToHighlight", 50160}, // IDC_CONTENT_CONTEXT_REMOVELINKTOTEXT
    {L"hideContextMenuItems.hideOpenLinkInNewWindow", 50101}, // IDC_CONTENT_CONTEXT_OPENLINKNEWWINDOW
    {L"hideContextMenuItems.hideOpenLinkInNewWindow", 50102}, // IDC_CONTENT_CONTEXT_OPENLINKOFFTHERECORD
    {L"hideContextMenuItems.hideOpenLinkInProfile", 50108},   // IDC_CONTENT_CONTEXT_OPENLINKINPROFILE (submenu)
    // IDC_OPEN_LINK_IN_PROFILE_FIRST..LAST (kMaxOpenLinkInProfileItems = 100)
    {L"hideContextMenuItems.hideOpenLinkInProfile", 52300, 52399},
    {L"hideContextMenuItems.hidePictureInPicture", 50137},    // IDC_CONTENT_CONTEXT_PICTUREINPICTURE
    {L"hideContextMenuItems.hideMediaLoopControls", 50140},   // IDC_CONTENT_CONTEXT_LOOP
    {L"hideContextMenuItems.hideMediaLoopControls", 50141},   // IDC_CONTENT_CONTEXT_CONTROLS
    {L"hideContextMenuItems.hideEmoji", 50220},               // IDC_CONTENT_CONTEXT_EMOJI
    {L"hideContextMenuItems.hideSpellCheck", 57329},          // IDC_SPELLCHECK_MENU
    {L"hideContextMenuItems.hideSpellCheck", 57328},          // IDC_WRITING_DIRECTION_MENU
    {L"hideContextMenuItems.hidePasswordsAutofill", 52990},   // IDC_CONTENT_CONTEXT_AUTOFILL_FEEDBACK
    {L"hideContextMenuItems.hidePasswordsAutofill", 52998},   // ..._AUTOFILL_FALLBACK_PASSWORDS_SELECT_PASSWORD
    {L"hideContextMenuItems.hidePasswordsAutofill", 52999},   // ..._AUTOFILL_FALLBACK_PASSWORDS_IMPORT_PASSWORDS
    {L"hideContextMenuItems.hidePasswordsAutofill", 53000},   // ..._AUTOFILL_FALLBACK_PASSWORDS_SUGGEST_PASSWORD
    {L"hideContextMenuItems.hidePasswordsAutofill", 53002},   // ..._AUTOFILL_FALLBACK_PASSWORDS_USE_PASSKEY_FROM_ANOTHER_DEVICE
    {L"hideContextMenuItems.hidePasswordsAutofill", 53003},   // IDC_CONTENT_CONTEXT_AUTOFILL_FALLBACK_AT_MEMORY
    {L"hideContextMenuItems.hidePasswordsAutofill", 50176},   // IDC_CONTENT_CONTEXT_GENERATEPASSWORD (older builds)
    {L"hideContextMenuItems.hidePasswordsAutofill", 50178},   // IDC_CONTENT_CONTEXT_SHOWALLSAVEDPASSWORDS (older builds)
    {L"hideContextMenuItems.hidePasswordsAutofill", 57341},   // IDC_PASSWORDS_AND_AUTOFILL_MENU
    {L"hideContextMenuItems.hideInspect", 50162},             // IDC_CONTENT_CONTEXT_INSPECTELEMENT
    {L"hideContextMenuItems.hideInspect", 50171},             // IDC_CONTENT_CONTEXT_INSPECTBACKGROUNDPAGE
};
static std::atomic_int g_menuCornerRadius = -1;
// 100 bypasses the extra paint layer entirely (disabled/default).
static std::atomic_int g_menuBackgroundOpacity = 100;
// Zero means native color; custom colors always have an opaque alpha byte.
static std::atomic<uint32_t> g_menuBackgroundColor = 0;
static std::atomic<uint32_t> g_menuItemBackgroundColor = 0;
// A single atomic contains both the enabled state and opaque border color.
static std::atomic<uint32_t> g_menuGroupBorderColor = 0;
static std::atomic_int g_menuGroupPadding = -1;
static std::atomic_int g_menuGroupTopSpacing = -1;
static std::atomic_int g_menuGroupBottomSpacing = -1;

static std::atomic_bool g_tabCloseButtonsHidden = false;

static std::atomic_bool g_tabFontHooksReady = false;
static std::atomic_bool g_tabCloseHooksReady = false;

static std::atomic_bool g_extensionTrackingReady = false;
static std::atomic_bool g_extensionContainerTrackingReady = false;

static void ClearChromeRuntimeReadiness() {
  g_tabFontHooksReady.store(false, std::memory_order_release);
  g_tabCloseHooksReady.store(false, std::memory_order_release);
  g_extensionTrackingReady.store(false, std::memory_order_release);
  g_extensionContainerTrackingReady.store(false, std::memory_order_release);
}

//  0 = not checked
//  1 = compatible
// -1 = incompatible
static std::atomic_int g_tabLayoutCompatibility = 0;

static thread_local int g_tabTitleCtorDepth = 0;
static thread_local const FontListOpaque* g_pendingTabTitleOriginalFont = nullptr;

struct TabTitleInfo {
  DWORD threadId;
  std::unique_ptr<OpaqueObjectStorage> originalFontStorage;
};

static std::mutex g_tabObjectsMutex;
static std::unordered_map<void*, TabTitleInfo> g_tabTitles;
static std::unordered_map<void*, DWORD> g_tabCloseButtons;

static std::mutex g_extensionViewsMutex;
static std::unordered_map<void*, DWORD> g_extensionViews;
static std::unordered_map<void*, DWORD> g_extensionContainers;

// -----------------------------------------------------------------------------
// Custom context menu items: state, labels, and launching
// -----------------------------------------------------------------------------

// Command IDs are chosen well above every ID in chrome/app/chrome_command_ids.h
// and above the ranges Chrome reserves for plugin and extension custom items,
// so a click can be told apart from a genuine Chrome command.
static constexpr int kCustomMenuCommandIdFirst = 61000;
static constexpr int kMaxCustomMenuItems = 64;
static constexpr int kExtensionsGroupCommandId = kCustomMenuCommandIdFirst + kMaxCustomMenuItems;
static constexpr int kCustomItemsGroupCommandId = kExtensionsGroupCommandId + 1;

static std::atomic_bool g_groupExtensions = false;
static std::atomic_int g_extensionsGroupOrder = 0;
static thread_local bool g_constructingPageContextMenu = false;

struct ExtensionGroup {
  void* rootModel;
  std::unique_ptr<OpaqueObjectStorage> model;
  const void* label;
  bool inserted = false;
};
static std::mutex g_extensionGroupsMutex;
// Chrome's matcher owns the extension submenus; we own only their new parent.
static std::unordered_map<void*, ExtensionGroup> g_extensionGroups;

struct CustomMenuItem {
  int commandId;
  int order;
  std::wstring label;
  std::wstring command;
  std::wstring arguments;
  std::wstring workingDirectory;
  bool runAsAdmin;
  int showCmd;
  bool separatorBefore;
  // Lowercase "Show only on pages" patterns; empty shows the entry everywhere.
  std::vector<std::wstring> urlPatterns;
  // ContextPlaceholder flags used by the command or its arguments.
  unsigned placeholders = 0;
  // The command itself uses a placeholder, so whether it can run depends on
  // the page (see ExpandContextPlaceholders).
  bool commandUsesPlaceholders = false;
  void* submenu = nullptr;
  const void* nativeLabel = nullptr;
};

// "Hold a shortcut to show Chrome's original page menu". g_pageMenuBypass is
// decided when a page menu is constructed and holds until the next one; Chrome
// shows one page context menu at a time.
enum : uint32_t {
  kShortcutCtrl = 1u << 0,
  kShortcutShift = 1u << 1,
  kShortcutAlt = 1u << 2,
  kShortcutWin = 1u << 3,
};

// Low byte: optional non-modifier virtual key (0 = none). Bits 8+: modifiers.
static constexpr uint32_t PackShortcut(uint32_t modifiers, uint32_t vk) {
  return (modifiers << 8) | (vk & 0xFF);
}

static constexpr uint32_t kDefaultOriginalMenuShortcut =
    PackShortcut(kShortcutCtrl | kShortcutShift, 0);

static std::atomic_bool g_holdKeysShowOriginalMenu = true;
static std::atomic<uint32_t> g_originalMenuShortcut = kDefaultOriginalMenuShortcut;
static std::atomic_bool g_pageMenuBypass = false;

// Parses "Ctrl+Shift", "shift + alt + o", "Ctrl+F2". Returns 0 when invalid.
static uint32_t ParseShortcut(PCWSTR text) {
  uint32_t modifiers = 0;
  uint32_t vk = 0;
  std::wstring token;
  auto takeToken = [&]() -> bool {
    if (token.empty()) return false;
    uint32_t modifier = 0;
    if (token == L"CTRL" || token == L"CONTROL") modifier = kShortcutCtrl;
    else if (token == L"SHIFT") modifier = kShortcutShift;
    else if (token == L"ALT") modifier = kShortcutAlt;
    else if (token == L"WIN" || token == L"WINDOWS") modifier = kShortcutWin;
    if (modifier) {
      if (modifiers & modifier) return false;
      modifiers |= modifier;
    } else {
      uint32_t key = 0;
      if (token.size() == 1 && ((token[0] >= L'A' && token[0] <= L'Z') ||
                                (token[0] >= L'0' && token[0] <= L'9'))) {
        key = token[0];
      } else if (token.size() >= 2 && token.size() <= 3 && token[0] == L'F') {
        int number = 0;
        for (size_t i = 1; i < token.size(); ++i) {
          if (token[i] < L'0' || token[i] > L'9') return false;
          number = number * 10 + (token[i] - L'0');
        }
        if (token[1] == L'0' || number < 1 || number > 24) return false;
        key = VK_F1 + number - 1;
      }
      if (!key || vk) return false;
      vk = key;
    }
    token.clear();
    return true;
  };
  for (PCWSTR p = text ? text : L""; ; ++p) {
    if (*p == L'+' || *p == L'\0') {
      // Empty tokens ("", "Ctrl+", "Ctrl++Shift") and unknown keys are invalid.
      if (!takeToken()) return 0;
      if (*p == L'\0') break;
    } else if (!iswspace(*p)) {
      token.push_back(static_cast<wchar_t>(towupper(*p)));
    }
  }
  if (!modifiers && !vk) return 0;
  return PackShortcut(modifiers, vk);
}

static bool KeyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

static bool OriginalMenuShortcutHeld() {
  const uint32_t shortcut = g_originalMenuShortcut.load(std::memory_order_relaxed);
  const uint32_t modifiers = shortcut >> 8;
  const int vk = static_cast<int>(shortcut & 0xFF);
  // Modifiers must match exactly so Ctrl+Shift does not fire on Ctrl+Shift+Alt.
  if (KeyDown(VK_CONTROL) != ((modifiers & kShortcutCtrl) != 0)) return false;
  if (KeyDown(VK_SHIFT) != ((modifiers & kShortcutShift) != 0)) return false;
  if (KeyDown(VK_MENU) != ((modifiers & kShortcutAlt) != 0)) return false;
  if ((KeyDown(VK_LWIN) || KeyDown(VK_RWIN)) != ((modifiers & kShortcutWin) != 0)) {
    return false;
  }
  return !vk || KeyDown(vk);
}

static bool PageMenuBypassed() {
  return g_pageMenuBypass.load(std::memory_order_relaxed);
}

static int PageMenuScope() {
  return PageMenuBypassed() ? kMenuScopeOriginalPage : kMenuScopePage;
}

static std::mutex g_customItemsMutex;
static std::vector<CustomMenuItem> g_customItems;

struct CustomItemsGroupSettings {
  bool enabled = false;
  std::wstring label = L"Custom";
  int order = -3;
};
static CustomItemsGroupSettings g_customItemsGroupSettings;  // g_customItemsMutex
static std::mutex g_customGroupsMutex;
static bool g_customGroupTrackingEnabled = true;  // g_customGroupsMutex
// Remember Chrome's actual delegate without depending on private object layouts.
static std::unordered_map<void*, void*> g_menuModelDelegates;
// The root model owns the lifetime of our native submenu storage.
static std::unordered_map<void*, std::unique_ptr<OpaqueObjectStorage>> g_customGroups;


static std::atomic_bool g_customMenuItemsReady = false;

// Chrome-side std::u16string labels. Their internal heap buffer belongs to
// Chrome's allocator and the destructor is inlined into Chrome, so the objects
// are kept alive for the process lifetime instead of being destroyed here. The
// cache is keyed by text so repeated settings changes can't grow it without
// bound.
static std::mutex g_customLabelMutex;
static std::unordered_map<std::wstring, OpaqueObjectStorage*> g_customLabels;

// Chrome's unsized operator delete, used to free std::u16string buffers that
// Chrome allocated for strings it returned by value.
static void (*g_ChromeOperatorDelete)(void*);
static std::atomic_bool g_chromeU16StringLayoutValid = false;

static std::mutex g_customLaunchMutex;
static std::vector<HANDLE> g_customLaunchThreads;
static bool g_customLaunchDisabled = false;

// The submenu entries this mod adds for the Extensions and Custom groups.
static bool IsGroupCommandId(int commandId) {
  return commandId == kExtensionsGroupCommandId || commandId == kCustomItemsGroupCommandId;
}

static bool IsCustomMenuCommandId(int commandId) {
  return commandId >= kCustomMenuCommandIdFirst &&
         commandId < kCustomMenuCommandIdFirst + kMaxCustomMenuItems;
}

// libc++ stores a std::u16string either inline (short) or as
// {data, size, capacity}, with the "is long" flag in the top bit of the last
// byte and, for short strings, the length in that byte's low 7 bits. Confirm
// the object Chrome just built matches that before letting Chrome copy it: a
// bad size field would turn into an enormous allocation and abort the browser.
static constexpr size_t kChromeU16StringSize = 24;
static constexpr size_t kChromeU16StringShortCapacity = 10;

static bool IsValidChromeU16String(const unsigned char* object, size_t expectedLength) {
  constexpr size_t kShortCapacity = kChromeU16StringShortCapacity;

  const unsigned char lastByte = object[kChromeU16StringSize - 1];

  if (!(lastByte & 0x80)) {
    return lastByte == expectedLength && expectedLength <= kShortCapacity;
  }

  size_t data = 0;
  size_t size = 0;
  memcpy(&data, object, sizeof(data));
  memcpy(&size, object + sizeof(data), sizeof(size));

  return data && size == expectedLength && expectedLength > kShortCapacity;
}

// Copies a std::u16string that Chrome returned by value, then releases it:
// libc++'s inlined destructor only frees the heap buffer of a long string, so
// do the same with Chrome's operator delete. Only call this after
// ValidateChromeU16StringLayout succeeded.
static bool TakeChromeU16String(unsigned char* object, std::wstring& text) {
  static_assert(sizeof(wchar_t) == sizeof(char16_t));
  constexpr size_t kMaxLength = 65536;
  const unsigned char lastByte = object[kChromeU16StringSize - 1];
  if (!(lastByte & 0x80)) {
    if (lastByte > kChromeU16StringShortCapacity) return false;
    text.assign(reinterpret_cast<const wchar_t*>(object), lastByte);
    return true;
  }
  wchar_t* data = nullptr;
  size_t length = 0;
  memcpy(&data, object, sizeof(data));
  memcpy(&length, object + sizeof(data), sizeof(length));
  if (!data) return false;
  const bool valid = length > kChromeU16StringShortCapacity && length <= kMaxLength;
  if (valid) text.assign(data, length);
  g_ChromeOperatorDelete(data);
  return valid;
}

// Checks once that the std::u16string objects Chrome returns have the libc++
// layout this mod reads and frees, using a short and a long sample. Label
// hiding stays off if they don't; a mismatched sample is leaked, not freed.
static void ValidateChromeU16StringLayout() {
  bool valid = g_WideToUTF16 && g_ChromeOperatorDelete;
  static constexpr PCWSTR kSamples[] = {L"Menu", L"Chrome Context Menu Items"};
  for (PCWSTR sample : kSamples) {
    if (!valid) break;
    OpaqueObjectStorage storage;
    PrepareOpaqueObjectStorage(storage);
    const size_t length = wcslen(sample);
    const ChromeWideStringPieceOpaque piece{sample, length};
    g_WideToUTF16(storage.data, &piece);
    std::wstring text;
    valid = IsOpaqueObjectGuardIntact(storage) && IsValidChromeU16String(storage.data, length) &&
            TakeChromeU16String(storage.data, text) && text == sample;
  }
  g_chromeU16StringLayoutValid.store(valid, std::memory_order_release);
  Wh_Log(L"Chrome string layout: %ls", valid ? L"verified" : L"unexpected (label hiding off)");
}

// Returns a Chrome-owned std::u16string holding |text|, or nullptr.
static const void* GetCustomMenuItemLabel(const std::wstring& text) {
  if (!g_WideToUTF16) return nullptr;

  std::lock_guard<std::mutex> lock(g_customLabelMutex);

  auto existing = g_customLabels.find(text);
  if (existing != g_customLabels.end()) {
    return existing->second ? existing->second->data : nullptr;
  }

  auto storage = std::make_unique<OpaqueObjectStorage>();
  PrepareOpaqueObjectStorage(*storage);

  const ChromeWideStringPieceOpaque piece{text.c_str(), text.size()};
  g_WideToUTF16(storage->data, &piece);

  // The string representation isn't what this mod expects. Don't hand the
  // object to Chrome, and stop offering custom items for this session.
  if (!IsOpaqueObjectGuardIntact(*storage) ||
      !IsValidChromeU16String(storage->data, text.size())) {
    Wh_Log(L"Unexpected u16string representation; disabling custom menu items");
    g_customMenuItemsReady.store(false, std::memory_order_release);
    g_customLabels[text] = nullptr;
    return nullptr;
  }

  OpaqueObjectStorage* raw = storage.release();
  g_customLabels[text] = raw;
  return raw->data;
}

static std::wstring ExpandEnvironmentPlaceholders(const std::wstring& value) {
  if (value.find(L'%') == std::wstring::npos) return value;

  DWORD needed = ExpandEnvironmentStringsW(value.c_str(), nullptr, 0);
  if (!needed) return value;

  std::wstring expanded(needed, L'\0');
  DWORD written = ExpandEnvironmentStringsW(value.c_str(), expanded.data(), needed);
  if (!written || written > needed) return value;

  expanded.resize(written - 1);
  return expanded;
}

static std::wstring TrimCustomItemSetting(PCWSTR value) {
  std::wstring result = value ? value : L"";

  static constexpr wchar_t kWhitespace[] = L" \t\r\n";

  size_t begin = result.find_first_not_of(kWhitespace);
  if (begin == std::wstring::npos) return std::wstring();

  size_t end = result.find_last_not_of(kWhitespace);
  result = result.substr(begin, end - begin + 1);

  // A path pasted from Explorer often arrives wrapped in quotes, which
  // ShellExecuteExW would treat as part of the file name.
  if (result.size() >= 2 && result.front() == L'"' && result.back() == L'"') {
    result = result.substr(1, result.size() - 2);
  }

  return result;
}

// -----------------------------------------------------------------------------
// Page context: what was right-clicked, for placeholders and per-site entries
// -----------------------------------------------------------------------------

// What the open page menu was built for. Captured by the RenderViewContextMenu
// constructor hook, while Chrome's ContextMenuParams is alive, and used both to
// choose the custom entries and to expand a clicked entry's placeholders.
struct PageMenuContext {
  // The ContextMenuParams fields below passed the layout checks.
  bool available = false;
  std::wstring linkUrl;
  std::wstring pageUrl;
  std::wstring frameUrl;
  std::wstring srcUrl;
  std::wstring selection;
  std::wstring title;
};

static std::mutex g_pageMenuContextMutex;
static PageMenuContext g_pageMenuContext;
static std::atomic_bool g_pageMenuContextLayoutLogged = false;

enum ContextPlaceholder : unsigned {
  kPlaceholderUrl = 1u << 0,
  kPlaceholderPage = 1u << 1,
  kPlaceholderTitle = 1u << 2,
  kPlaceholderSelection = 1u << 3,
  kPlaceholderSrc = 1u << 4,
  kPlaceholderFrame = 1u << 5,
};

struct ContextPlaceholderInfo {
  PCWSTR name;
  unsigned flag;
  std::wstring PageMenuContext::*value;
  // An entry that uses this placeholder is hidden while it has no value.
  bool required;
};

static const ContextPlaceholderInfo kContextPlaceholders[] = {
    {L"{url}", kPlaceholderUrl, &PageMenuContext::linkUrl, true},
    {L"{page}", kPlaceholderPage, &PageMenuContext::pageUrl, true},
    {L"{title}", kPlaceholderTitle, &PageMenuContext::title, false},
    {L"{selection}", kPlaceholderSelection, &PageMenuContext::selection, true},
    {L"{src}", kPlaceholderSrc, &PageMenuContext::srcUrl, true},
    {L"{frame}", kPlaceholderFrame, &PageMenuContext::frameUrl, true},
};

// content::ContextMenuParams, which derives from
// blink::UntrustworthyContextMenuParams. Chrome has no out-of-line accessors
// for these fields. The offsets are from Chrome 157, where
// extensions::MenuManager::ExecuteCommand reads linkUrl, srcUrl, pageUrl,
// frameUrl and selectionText at exactly these offsets, and
// UntrustworthyContextMenuParams::Assign / the ContextMenuParams copy
// constructor copy GURLs and std::u16strings there.
// ReadPageMenuContext checks the shape of every field on each menu and
// discards all of them if one doesn't match. Shape checks can't tell a field
// from a neighbouring GURL, so it also compares the page URL with
// WebContents::GetLastCommittedURL(); that catches any shift of the fields up
// to and including page_url, leaving only frame_url unconfirmed.
static constexpr size_t kParamsUnfilteredLinkUrlOffset = 0xA0;
static constexpr size_t kParamsSrcUrlOffset = 0x118;
static constexpr size_t kParamsSelectionTextOffset = 0x1C0;
static constexpr size_t kParamsPageUrlOffset = 0x358;
static constexpr size_t kParamsFrameUrlOffset = 0x3D0;
// GURL starts with `std::string spec_` followed by `bool is_valid_`.
static constexpr size_t kGurlIsValidOffset = 24;
// url::kMaxURLChars.
static constexpr size_t kMaxChromeUrlLength = 2 * 1024 * 1024;
static constexpr size_t kMaxChromeTextLength = 16 * 1024 * 1024;
// Windows command lines are limited to 32767 characters.
static constexpr size_t kMaxPlaceholderValueLength = 8192;

static bool IsReadableMemory(const void* address, size_t size) {
  uintptr_t current = reinterpret_cast<uintptr_t>(address);
  const uintptr_t end = current + size;
  if (end < current) return false;
  constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                              PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                              PAGE_EXECUTE_WRITECOPY;
  while (current < end) {
    MEMORY_BASIC_INFORMATION info;
    if (!VirtualQuery(reinterpret_cast<const void*>(current), &info, sizeof(info)) ||
        info.State != MEM_COMMIT || (info.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
        !(info.Protect & kReadable)) {
      return false;
    }
    current = reinterpret_cast<uintptr_t>(info.BaseAddress) + info.RegionSize;
  }
  return true;
}

// Copies a libc++ std::basic_string that Chrome owns, without freeing it. The
// object is checked against the layout described at IsValidChromeU16String
// (including the null terminator libc++ keeps) before anything it points to is
// read.
template <typename Char>
static bool ReadChromeString(const unsigned char* object, size_t maxLength,
                             std::basic_string<Char>& text) {
  static_assert(sizeof(Char) == 1 || sizeof(Char) == 2);
  constexpr size_t kShortCapacity = kChromeU16StringSize / sizeof(Char) - 1;
  const unsigned char lastByte = object[kChromeU16StringSize - 1];
  if (!(lastByte & 0x80)) {
    const size_t length = lastByte;
    const Char* data = reinterpret_cast<const Char*>(object);
    if (length > kShortCapacity || data[length] != 0) return false;
    text.assign(data, length);
    return true;
  }
  const Char* data = nullptr;
  size_t length = 0;
  size_t capacity = 0;
  memcpy(&data, object, sizeof(data));
  memcpy(&length, object + sizeof(data), sizeof(length));
  memcpy(&capacity, object + 2 * sizeof(data), sizeof(capacity));
  capacity &= ~(size_t{1} << 63);
  if (!data || length > maxLength || length >= capacity ||
      !IsReadableMemory(data, (length + 1) * sizeof(Char)) || data[length] != 0) {
    return false;
  }
  text.assign(data, length);
  return true;
}

// Reads a GURL's canonical spec. Canonical specs are ASCII and start with a
// scheme; an empty GURL is invalid with an empty spec.
static bool ReadChromeGurl(const unsigned char* gurl, std::wstring& spec) {
  std::string narrow;
  if (!ReadChromeString<char>(gurl, kMaxChromeUrlLength, narrow)) return false;
  const unsigned char isValid = gurl[kGurlIsValidOffset];
  if (isValid > 1) return false;
  spec.clear();
  if (narrow.empty()) return true;
  for (char c : narrow) {
    if (c < 0x20 || c > 0x7E) return false;
  }
  size_t colon = narrow.find(':');
  if (colon == 0 || colon == std::string::npos ||
      !((narrow[0] >= 'a' && narrow[0] <= 'z') || (narrow[0] >= 'A' && narrow[0] <= 'Z'))) {
    return false;
  }
  for (size_t i = 1; i < colon; ++i) {
    const char c = narrow[i];
    if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
          c == '+' || c == '-' || c == '.')) {
      return false;
    }
  }
  // An invalid GURL keeps its input as the spec; don't hand that out.
  if (isValid) spec.assign(narrow.begin(), narrow.end());
  return true;
}

static PageMenuContext ReadPageMenuContext(void* frame, const void* params) {
  PageMenuContext context;
  if (!g_chromeU16StringLayoutValid.load(std::memory_order_acquire)) return context;

  void* webContents = frame && g_WebContentsFromRenderFrameHost
                          ? g_WebContentsFromRenderFrameHost(frame)
                          : nullptr;

  if (params) {
    const auto* base = static_cast<const unsigned char*>(params);
    // The page URL goes first: a page menu always has one, which makes it the
    // strongest check that the fields are where this build expects them.
    context.available =
        ReadChromeGurl(base + kParamsPageUrlOffset, context.pageUrl) &&
        !context.pageUrl.empty() &&
        ReadChromeGurl(base + kParamsFrameUrlOffset, context.frameUrl) &&
        ReadChromeGurl(base + kParamsUnfilteredLinkUrlOffset, context.linkUrl) &&
        ReadChromeGurl(base + kParamsSrcUrlOffset, context.srcUrl) &&
        ReadChromeString<wchar_t>(base + kParamsSelectionTextOffset, kMaxChromeTextLength,
                                  context.selection);
    if (!context.available) {
      context = PageMenuContext{};
      if (!g_pageMenuContextLayoutLogged.exchange(true)) {
        Wh_Log(L"Unexpected ContextMenuParams layout; page placeholders and "
               L"per-site entries are unavailable");
      }
    }

    // The checks above reject data that isn't a string or GURL, but not a
    // neighbouring GURL that a layout change moved into place. The page address
    // Chrome reports for the tab must match the one read from the params.
    if (context.available && webContents && g_WebContentsGetLastCommittedUrl) {
      std::wstring committedUrl;
      const void* gurl = g_WebContentsGetLastCommittedUrl(webContents);
      if (!gurl ||
          !ReadChromeGurl(static_cast<const unsigned char*>(gurl), committedUrl) ||
          committedUrl != context.pageUrl) {
        context = PageMenuContext{};
        if (!g_pageMenuContextLayoutLogged.exchange(true)) {
          Wh_Log(L"ContextMenuParams page address doesn't match the tab's; page "
                 L"placeholders and per-site entries are unavailable here");
        }
      }
    }

    // Chrome fills frame_url only for clicks inside a subframe. Elsewhere the
    // clicked frame is the page itself.
    if (context.available && context.frameUrl.empty()) context.frameUrl = context.pageUrl;
  }

  if (webContents && g_WebContentsGetTitle) {
    const void* title = g_WebContentsGetTitle(webContents);
    if (!title || !ReadChromeString<wchar_t>(static_cast<const unsigned char*>(title),
                                             kMaxChromeTextLength, context.title)) {
      context.title.clear();
    }
  }

  for (std::wstring* value : {&context.selection, &context.title}) {
    if (value->size() > kMaxPlaceholderValueLength) value->resize(kMaxPlaceholderValueLength);
  }
  return context;
}

static PageMenuContext CopyPageMenuContext() {
  std::lock_guard<std::mutex> lock(g_pageMenuContextMutex);
  return g_pageMenuContext;
}

static const ContextPlaceholderInfo* FindContextPlaceholderAt(const std::wstring& text,
                                                              size_t index) {
  for (const auto& placeholder : kContextPlaceholders) {
    const size_t length = wcslen(placeholder.name);
    if (text.size() - index >= length &&
        _wcsnicmp(text.c_str() + index, placeholder.name, length) == 0) {
      return &placeholder;
    }
  }
  return nullptr;
}

static unsigned FindUsedContextPlaceholders(const std::wstring& text) {
  unsigned used = 0;
  for (size_t index = text.find(L'{'); index != std::wstring::npos;
       index = text.find(L'{', index + 1)) {
    if (const auto* placeholder = FindContextPlaceholderAt(text, index)) {
      used |= placeholder->flag;
    }
  }
  return used;
}

enum class PlaceholderEscaping {
  // Program, document or URL: URL-encoded once the text so far contains "://".
  // Before that, only a web address at the very start is accepted.
  kCommand,
  // Escaped for the usual Windows command-line parsing (CommandLineToArgvW).
  kArguments,
};

static void AppendUrlEncoded(std::wstring& out, const std::wstring& value) {
  if (value.empty() || value.size() > INT_MAX) return;
  const int size = WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
                                       nullptr, 0, nullptr, nullptr);
  if (size <= 0) return;
  std::string utf8(size, '\0');
  WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), utf8.data(),
                      size, nullptr, nullptr);
  static constexpr wchar_t kHex[] = L"0123456789ABCDEF";
  for (unsigned char c : utf8) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
        c == '-' || c == '.' || c == '_' || c == '~') {
      out += static_cast<wchar_t>(c);
    } else {
      out += L'%';
      out += kHex[c >> 4];
      out += kHex[c & 0xF];
    }
  }
}

// Escapes quotes and the backslashes in front of them, including trailing
// ones, so a value placed between the user's quotes ("{selection}") stays a
// single argument.
static void AppendArgumentEscaped(std::wstring& out, const std::wstring& value) {
  size_t backslashes = 0;
  for (wchar_t c : value) {
    if (c == L'\\') {
      ++backslashes;
      continue;
    }
    if (c == L'"') {
      out.append(backslashes * 2 + 1, L'\\');
      out += L'"';
    } else {
      out.append(backslashes, L'\\');
      out += c < 0x20 || c == 0x7F ? L' ' : c;
    }
    backslashes = 0;
  }
  out.append(backslashes * 2, L'\\');
}

static std::wstring ExpandContextPlaceholders(const std::wstring& text,
                                              const PageMenuContext& context,
                                              PlaceholderEscaping escaping) {
  if (text.find(L'{') == std::wstring::npos) return text;
  std::wstring result;
  for (size_t index = 0; index < text.size();) {
    const ContextPlaceholderInfo* placeholder =
        text[index] == L'{' ? FindContextPlaceholderAt(text, index) : nullptr;
    if (!placeholder) {
      result += text[index++];
      continue;
    }
    const std::wstring& value = context.*(placeholder->value);
    if (escaping == PlaceholderEscaping::kArguments) {
      AppendArgumentEscaped(result, value);
    } else if (result.find(L"://") != std::wstring::npos) {
      AppendUrlEncoded(result, value);
    } else {
      // Outside a URL the page's value would decide what ShellExecuteExW opens:
      // a file: link, a program path or any registered protocol. Allow it only
      // as the start of the program, and only as a web address, so the result
      // is always that web address. Chrome's addresses never contain spaces or
      // quotes, and rejecting them keeps a selected text from adding arguments
      // to the browser's command line. An empty result hides the entry and
      // makes RunCustomMenuItem skip it.
      if (!result.empty() || (_wcsnicmp(value.c_str(), L"http://", 7) != 0 &&
                              _wcsnicmp(value.c_str(), L"https://", 8) != 0) ||
          std::any_of(value.begin(), value.end(),
                      [](wchar_t c) { return c <= L' ' || c == L'"' || c == 0x7F; })) {
        return std::wstring();
      }
      result += value;
    }
    index += wcslen(placeholder->name);
  }
  return result;
}

// Where the address part of a URL or pattern starts: after "scheme://" when
// there is one, else at the beginning. A "://" after the first slash belongs
// to the path.
static size_t UrlHostStart(const std::wstring& text) {
  const size_t separator = text.find(L"://");
  return separator != std::wstring::npos && text.find(L'/') == separator + 1 ? separator + 3
                                                                             : 0;
}

// Where the host part ends: at the first slash after the scheme, or the end.
static size_t UrlHostEnd(const std::wstring& text) {
  const size_t slash = text.find(L'/', UrlHostStart(text));
  return slash == std::wstring::npos ? text.size() : slash;
}

// Whether a pattern names a whole site: no path, and no colon other than the
// one of "scheme://" or a port ("localhost:3000"). "about:blank" and
// "mailto:*" stay as typed.
static bool UrlPatternIsSite(const std::wstring& pattern) {
  const size_t hostStart = UrlHostStart(pattern);
  if (pattern.find(L'/', hostStart) != std::wstring::npos) return false;
  const size_t colon = pattern.find(L':', hostStart);
  if (colon == std::wstring::npos) return true;
  const size_t portStart = colon + 1;
  return portStart < pattern.size() &&
         std::all_of(pattern.begin() + portStart, pattern.end(),
                     [](wchar_t c) { return (c >= L'0' && c <= L'9') || c == L'*'; });
}

// Lowercase patterns from "Show only on pages". A pattern without a path names
// a whole site, so "github.com" means "github.com/*", and so do
// "https://github.com" and "localhost:3000".
static std::vector<std::wstring> ParseUrlPatterns(const std::wstring& setting) {
  std::vector<std::wstring> patterns;
  size_t index = 0;
  while (index < setting.size()) {
    const size_t begin = setting.find_first_not_of(L" \t;", index);
    if (begin == std::wstring::npos) break;
    size_t end = setting.find_first_of(L" \t;", begin);
    if (end == std::wstring::npos) end = setting.size();
    std::wstring pattern = setting.substr(begin, end - begin);
    std::transform(pattern.begin(), pattern.end(), pattern.begin(), towlower);
    if (UrlPatternIsSite(pattern)) pattern += L"/*";
    patterns.push_back(std::move(pattern));
    index = end;
  }
  return patterns;
}

// `*` matches any run of characters; everything else, `?` included because
// URLs use it, is literal.
static bool WildcardMatch(const std::wstring& text, const std::wstring& pattern) {
  size_t t = 0, p = 0;
  size_t starPattern = std::wstring::npos, starText = 0;
  while (t < text.size()) {
    if (p < pattern.size() && pattern[p] == L'*') {
      starPattern = p++;
      starText = t;
    } else if (p < pattern.size() && pattern[p] == text[t]) {
      ++p;
      ++t;
    } else if (starPattern != std::wstring::npos) {
      p = starPattern + 1;
      t = ++starText;
    } else {
      return false;
    }
  }
  while (p < pattern.size() && pattern[p] == L'*') ++p;
  return p == pattern.size();
}

// Matches the host part and the path part separately, so a `*` in the host
// stays inside the host: "*.wikipedia.org/*" doesn't match
// "example.com/a.wikipedia.org/".
static bool UrlWildcardMatch(const std::wstring& url, const std::wstring& pattern) {
  const size_t urlHostEnd = UrlHostEnd(url);
  const size_t patternHostEnd = UrlHostEnd(pattern);
  return WildcardMatch(url.substr(0, urlHostEnd), pattern.substr(0, patternHostEnd)) &&
         WildcardMatch(url.substr(urlHostEnd), pattern.substr(patternHostEnd));
}

// The scheme and a leading "www." are optional in patterns, so each pattern is
// tried against the full address and against the address without them.
static bool PageUrlMatchesPatterns(const std::wstring& pageUrl,
                                   const std::vector<std::wstring>& patterns) {
  std::wstring full = pageUrl;
  std::transform(full.begin(), full.end(), full.begin(), towlower);
  std::wstring withoutScheme = full;
  if (size_t separator = full.find(L"://"); separator != std::wstring::npos) {
    withoutScheme = full.substr(separator + 3);
  } else if (size_t colon = full.find(L':'); colon != std::wstring::npos) {
    withoutScheme = full.substr(colon + 1);
  }
  std::wstring withoutWww = withoutScheme;
  if (withoutWww.starts_with(L"www.")) withoutWww.erase(0, 4);
  for (const auto& pattern : patterns) {
    if (UrlWildcardMatch(full, pattern) || UrlWildcardMatch(withoutScheme, pattern) ||
        UrlWildcardMatch(withoutWww, pattern)) {
      return true;
    }
  }
  return false;
}

// Whether a custom entry belongs in a menu opened for |context|.
static bool CustomItemMatchesContext(const CustomMenuItem& item, const PageMenuContext& context) {
  if (!item.urlPatterns.empty() &&
      (context.pageUrl.empty() || !PageUrlMatchesPatterns(context.pageUrl, item.urlPatterns))) {
    return false;
  }
  for (const auto& placeholder : kContextPlaceholders) {
    if (!(item.placeholders & placeholder.flag)) continue;
    const std::wstring& value = context.*(placeholder.value);
    if (placeholder.required && value.empty()) return false;
    // Text values are cut to this length when read. A longer address, such as
    // an inline image's data: URL, can't be passed in full: it would exceed
    // the command-line limit or arrive truncated.
    if (value.size() > kMaxPlaceholderValueLength) return false;
  }
  // A placeholder outside a URL in the program accepts only a web address, so
  // "{url}" as the program appears on web links only.
  if (item.commandUsesPlaceholders &&
      ExpandContextPlaceholders(ExpandEnvironmentPlaceholders(item.command), context,
                                PlaceholderEscaping::kCommand)
          .empty()) {
    return false;
  }
  return true;
}

// Programs that parse their command line differently from CommandLineToArgvW
// and treat parts of it as commands: cmd.exe runs batch files, ignores \" and
// expands %VARIABLES%, and the shells evaluate their arguments. Page text can't
// be passed to them safely, so entries that do are not run.
static bool IsCommandInterpreter(const std::wstring& program) {
  std::wstring path = program;
  path.erase(std::remove(path.begin(), path.end(), L'"'), path.end());
  if (path.find(L"://") != std::wstring::npos) return false;
  std::transform(path.begin(), path.end(), path.begin(), towlower);
  while (!path.empty() && (path.back() == L' ' || path.back() == L'\\' || path.back() == L'/')) {
    path.pop_back();
  }
  const size_t nameStart = path.find_last_of(L"\\/:");
  std::wstring name = nameStart == std::wstring::npos ? path : path.substr(nameStart + 1);

  static const PCWSTR kInterpreters[] = {L"cmd", L"powershell", L"pwsh", L"wsl", L"bash"};
  static const PCWSTR kScriptExtensions[] = {L".bat", L".cmd"};

  const size_t dot = name.rfind(L'.');
  if (dot != std::wstring::npos) {
    const std::wstring extension = name.substr(dot);
    for (PCWSTR scriptExtension : kScriptExtensions) {
      if (extension == scriptExtension) return true;
    }
    if (extension != L".exe") return false;
    name.resize(dot);
  } else {
    // ShellExecuteExW also finds "save" as save.bat or save.cmd.
    for (PCWSTR scriptExtension : kScriptExtensions) {
      WCHAR found[MAX_PATH];
      if (SearchPathW(nullptr, path.c_str(), scriptExtension, ARRAYSIZE(found), found,
                      nullptr)) {
        return true;
      }
    }
  }
  for (PCWSTR interpreter : kInterpreters) {
    if (name == interpreter) return true;
  }
  return false;
}

struct CustomMenuItemLaunch {
  std::wstring file;
  std::wstring arguments;
  std::wstring workingDirectory;
  bool runAsAdmin;
  int showCmd;
  // The command or arguments contain values from the page.
  bool usesPageValues;
};

static DWORD WINAPI CustomMenuItemLaunchThread(LPVOID parameter) {
  std::unique_ptr<CustomMenuItemLaunch> request(
      static_cast<CustomMenuItemLaunch*>(parameter));

  // Checked here rather than on Chrome's UI thread: finding an extension-less
  // program searches PATH, which may include slow network folders.
  if (request->usesPageValues && IsCommandInterpreter(request->file)) {
    Wh_Log(L"Not running '%ls': page placeholders can't be passed safely to a "
           L"batch file, cmd.exe, PowerShell, wsl or bash",
           request->file.c_str());
    return 0;
  }

  // ShellExecuteExW needs an initialized apartment, and running it off Chrome's
  // UI thread keeps a slow shell handler from freezing the browser.
  const HRESULT comResult =
      CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

  SHELLEXECUTEINFOW info = {};
  info.cbSize = sizeof(info);
  info.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI | SEE_MASK_NOCLOSEPROCESS;
  info.lpVerb = request->runAsAdmin ? L"runas" : nullptr;
  info.lpFile = request->file.c_str();
  info.lpParameters =
      request->arguments.empty() ? nullptr : request->arguments.c_str();
  info.lpDirectory = request->workingDirectory.empty()
                         ? nullptr
                         : request->workingDirectory.c_str();
  info.nShow = request->showCmd;

  if (ShellExecuteExW(&info)) {
    Wh_Log(L"Launched custom menu item: %ls", request->file.c_str());
  } else {
    Wh_Log(L"Failed to launch '%ls': error %lu", request->file.c_str(),
           GetLastError());
  }

  if (info.hProcess) CloseHandle(info.hProcess);

  if (SUCCEEDED(comResult)) CoUninitialize();

  return 0;
}

static void RunCustomMenuItem(int commandId) {
  auto request = std::make_unique<CustomMenuItemLaunch>();
  const PageMenuContext context = CopyPageMenuContext();

  {
    std::lock_guard<std::mutex> lock(g_customItemsMutex);

    auto item = std::find_if(g_customItems.begin(), g_customItems.end(),
                             [commandId](const CustomMenuItem& candidate) {
                               return candidate.commandId == commandId;
                             });

    if (item == g_customItems.end() || item->command.empty()) return;

    // Page values go in after environment expansion, so text from a page is
    // never treated as a %VARIABLE%.
    request->file = ExpandContextPlaceholders(ExpandEnvironmentPlaceholders(item->command),
                                              context, PlaceholderEscaping::kCommand);
    request->arguments = ExpandContextPlaceholders(
        ExpandEnvironmentPlaceholders(item->arguments), context,
        PlaceholderEscaping::kArguments);
    if (request->file.empty()) return;
    request->workingDirectory =
        ExpandEnvironmentPlaceholders(item->workingDirectory);
    request->runAsAdmin = item->runAsAdmin;
    request->showCmd = item->showCmd;
    request->usesPageValues = item->placeholders != 0;
  }

  std::lock_guard<std::mutex> lock(g_customLaunchMutex);

  // No new worker may start once the mod begins unloading; the thread runs code
  // that lives in this module.
  if (g_customLaunchDisabled) return;

  // Reap workers that already finished so the list can't grow without bound.
  g_customLaunchThreads.erase(
      std::remove_if(g_customLaunchThreads.begin(), g_customLaunchThreads.end(),
                     [](HANDLE thread) {
                       if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0) {
                         return false;
                       }
                       CloseHandle(thread);
                       return true;
                     }),
      g_customLaunchThreads.end());

  HANDLE thread = CreateThread(nullptr, 0, CustomMenuItemLaunchThread,
                               request.get(), 0, nullptr);

  if (!thread) {
    Wh_Log(L"Failed to create launch thread: error %lu", GetLastError());
    return;
  }

  request.release();
  g_customLaunchThreads.push_back(thread);
}

static void WaitForCustomMenuItemLaunches() {
  std::vector<HANDLE> threads;

  {
    std::lock_guard<std::mutex> lock(g_customLaunchMutex);
    g_customLaunchDisabled = true;
    threads.swap(g_customLaunchThreads);
  }

  for (HANDLE thread : threads) {
    // Waiting without a timeout is required: abandoning a worker that is still
    // inside this module's code would crash Chrome once the mod is unloaded.
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
  }
}

// -----------------------------------------------------------------------------
// Settings
// -----------------------------------------------------------------------------

// Windhawk settings metadata is static, while Chrome's actual default font
// sizes are only known after the native UI objects exist. If Windhawk gains a
// runtime settings-metadata/read-only-value API, the "Chrome default" labels
// could show the detected size instead of the static default label.
// Numeric options are absolute target sizes; -1 means restore Chrome's exact
// original FontList for that object.
static int ReadFontSizeSetting(PCWSTR name) {
  auto value = WindhawkUtils::StringSetting::make(name);

  if (!*value.get() || wcscmp(value.get(), L"default") == 0) return -1;

  int result = _wtoi(value.get());

  return result >= 12 && result <= 24 ? result : -1;
}

static int ReadMenuSpacingSetting() {
  auto value = WindhawkUtils::StringSetting::make(L"menus.verticalSpacing");

  if (!*value.get() || wcscmp(value.get(), L"default") == 0) return -1;

  int result = _wtoi(value.get());

  return result >= 0 && result <= 6 ? result : -1;
}

static int ReadMenuCornerRadiusSetting() {
  auto value = WindhawkUtils::StringSetting::make(L"menus.cornerRadius");

  if (!*value.get() || wcscmp(value.get(), L"default") == 0) return -1;

  wchar_t* end = nullptr;
  long result = wcstol(value.get(), &end, 10);
  return end != value.get() && !*end && result >= 0 && result <= 12
             ? static_cast<int>(result) : -1;
}

static int ReadMenuGroupPaddingSetting(PCWSTR name) {
  auto value = WindhawkUtils::StringSetting::make(name);
  if (!*value.get() || wcscmp(value.get(), L"default") == 0) return -1;
  wchar_t* end = nullptr;
  long result = wcstol(value.get(), &end, 10);
  return end != value.get() && !*end && result >= 0 && result <= 16
             ? static_cast<int>(result) : -1;
}

static int ReadMenuBackgroundOpacitySetting() {
  if (!Wh_GetIntSetting(L"themes.transparency")) return 100;
  auto value = WindhawkUtils::StringSetting::make(L"themes.backgroundOpacity");
  wchar_t* end = nullptr;
  long result = wcstol(value.get(), &end, 10);
  if (end != value.get() && !*end) {
    // Clamp older saved values below 70 instead of retaining excessive transparency.
    return static_cast<int>(std::clamp(result, 70L, 99L));
  }
  return 99;
}

static uint32_t ParseMenuBackgroundColor(PCWSTR value) {
  if (*value == L'#') ++value;
  if (wcslen(value) != 6) return 0;
  uint32_t color = 0;
  for (int i = 0; i < 6; ++i) {
    const wchar_t c = value[i];
    unsigned digit;
    if (c >= L'0' && c <= L'9') digit = c - L'0';
    else if (c >= L'a' && c <= L'f') digit = c - L'a' + 10;
    else if (c >= L'A' && c <= L'F') digit = c - L'A' + 10;
    else return 0;
    color = (color << 4) | digit;
  }
  return 0xFF000000u | color;
}

static uint32_t ReadMenuBackgroundColorSetting() {
  if (!Wh_GetIntSetting(L"themes.customBackgroundColor")) return 0;
  auto value = WindhawkUtils::StringSetting::make(L"themes.backgroundColor");
  const uint32_t color = ParseMenuBackgroundColor(value.get());
  if (!color) Wh_Log(L"Invalid menu background HEX color; using Chrome's color");
  return color;
}

static uint32_t ReadMenuItemBackgroundColorSetting() {
  if (!Wh_GetIntSetting(L"themes.customItemBackgroundColor")) return 0;
  auto value = WindhawkUtils::StringSetting::make(L"themes.itemBackgroundColor");
  const uint32_t color = ParseMenuBackgroundColor(value.get());
  if (!color) Wh_Log(L"Invalid menu item background HEX color; using Chrome's color");
  return color;
}

static uint32_t ReadMenuGroupBorderColorSetting() {
  if (!Wh_GetIntSetting(L"themes.groupBorder")) return 0;
  auto value = WindhawkUtils::StringSetting::make(L"themes.groupBorderColor");
  const uint32_t color = ParseMenuBackgroundColor(value.get());
  if (!color) Wh_Log(L"Invalid menu border HEX color; using #606060");
  return color ? color : 0xFF606060u;
}

static int ReadTabPreTitlePaddingSetting() {
  auto value = WindhawkUtils::StringSetting::make(L"tabs.iconTitleSpacing");
  int result = *value.get() ? _wtoi(value.get()) : kChromeDefaultTabPreTitlePadding;

  if (result < 2 || result > 8) result = kChromeDefaultTabPreTitlePadding;

  return result;
}

static int ReadExtensionButtonWidthSetting() {
  auto value = WindhawkUtils::StringSetting::make(L"extensions.buttonWidth");
  int result = *value.get() ? _wtoi(value.get()) : kChromeDefaultExtensionButtonWidth;

  if (result < 28 || result > 34) result = kChromeDefaultExtensionButtonWidth;

  return result;
}

static int ReadCustomItemWindowState(int index) {
  auto value =
      WindhawkUtils::StringSetting::make(L"customItems[%d].windowState", index);

  if (wcscmp(value.get(), L"minimized") == 0) return SW_SHOWMINNOACTIVE;
  if (wcscmp(value.get(), L"maximized") == 0) return SW_SHOWMAXIMIZED;
  if (wcscmp(value.get(), L"hidden") == 0) return SW_HIDE;

  return SW_SHOWNORMAL;
}

static std::vector<std::wstring> ReadHiddenCustomItemLabels() {
  std::vector<std::wstring> labels;
  for (int i = 0; i < kMaxCustomMenuItems; ++i) {
    if (!Wh_GetIntSetting(L"hideContextMenuItems.hiddenCustomItems[%d].enabled", i)) continue;
    auto value = WindhawkUtils::StringSetting::make(
        L"hideContextMenuItems.hiddenCustomItems[%d].label", i);
    std::wstring label = value.get();
    const size_t first = label.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) continue;
    const size_t last = label.find_last_not_of(L" \t\r\n");
    labels.push_back(label.substr(first, last - first + 1));
  }
  return labels;
}

static std::wstring StripMenuMnemonics(const std::wstring& label) {
  std::wstring result;
  for (size_t i = 0; i < label.size(); ++i) {
    if (label[i] == L'&') {
      if (i + 1 < label.size() && label[i + 1] == L'&') {
        result += L'&';
        ++i;
      }
    } else {
      result += label[i];
    }
  }
  return result;
}

static bool ShouldHideCustomItemLabel(const std::wstring& rawLabel,
                                       const std::vector<std::wstring>& patterns) {
  const auto label = StripMenuMnemonics(rawLabel);
  for (const auto& pattern : patterns) {
    if (pattern.empty() || pattern.size() > label.size() || pattern.size() > INT_MAX) continue;
    const int length = static_cast<int>(pattern.size());
    for (size_t offset = 0; offset <= label.size() - pattern.size(); ++offset) {
      if (CompareStringOrdinal(label.data() + offset, length, pattern.data(), length,
                               TRUE) == CSTR_EQUAL) {
        return true;
      }
    }
  }
  return false;
}

static void LoadCustomMenuItems() {
  std::vector<CustomMenuItem> items;
  const auto hiddenLabels = ReadHiddenCustomItemLabels();
  {
    std::lock_guard<std::mutex> lock(g_hiddenLabelPatternsMutex);
    g_hiddenLabelPatterns = std::make_shared<const std::vector<std::wstring>>(hiddenLabels);
  }

  for (int i = 0; i < kMaxCustomMenuItems; ++i) {
    auto rawLabel = WindhawkUtils::StringSetting::make(L"customItems[%d].label", i);
    auto rawCommand =
        WindhawkUtils::StringSetting::make(L"customItems[%d].command", i);

    std::wstring label = TrimCustomItemSetting(rawLabel.get());
    std::wstring command = TrimCustomItemSetting(rawCommand.get());

    // Windhawk returns the template defaults past the end of the array, so
    // entries with neither text nor command are simply skipped.
    if (label.empty() && command.empty()) continue;

    if (!Wh_GetIntSetting(L"customItems[%d].enabled", i)) continue;
    if (ShouldHideCustomItemLabel(label, hiddenLabels)) continue;

    if (label.empty() || command.empty()) {
      Wh_Log(L"Custom menu item %d needs both text and a command; skipping", i);
      continue;
    }

    CustomMenuItem item = {};
    item.commandId = kCustomMenuCommandIdFirst + i;
    item.order = Wh_GetIntSetting(L"customItems[%d].order", i);
    item.label = std::move(label);
    item.command = std::move(command);
    item.arguments = TrimCustomItemSetting(
        WindhawkUtils::StringSetting::make(L"customItems[%d].arguments", i).get());
    item.workingDirectory = TrimCustomItemSetting(
        WindhawkUtils::StringSetting::make(L"customItems[%d].workingDirectory", i)
            .get());
    item.runAsAdmin = Wh_GetIntSetting(L"customItems[%d].runAsAdmin", i) != 0;
    item.showCmd = ReadCustomItemWindowState(i);
    item.separatorBefore =
        Wh_GetIntSetting(L"customItems[%d].separatorBefore", i) != 0;
    item.urlPatterns = ParseUrlPatterns(
        WindhawkUtils::StringSetting::make(L"customItems[%d].urlFilter", i).get());
    const unsigned commandPlaceholders = FindUsedContextPlaceholders(item.command);
    item.commandUsesPlaceholders = commandPlaceholders != 0;
    item.placeholders = commandPlaceholders | FindUsedContextPlaceholders(item.arguments);

    Wh_Log(L"Custom menu item %d: '%ls' -> '%ls' (%zu page patterns)", i,
           item.label.c_str(), item.command.c_str(), item.urlPatterns.size());

    items.push_back(std::move(item));
  }

  CustomItemsGroupSettings grouping;
  grouping.enabled = Wh_GetIntSetting(L"customItemsGroup.enabled") != 0;
  grouping.label = TrimCustomItemSetting(
      WindhawkUtils::StringSetting::make(L"customItemsGroup.label").get());
  if (grouping.label.empty()) grouping.label = L"Custom";
  grouping.order = Wh_GetIntSetting(L"customItemsGroup.order");
  std::lock_guard<std::mutex> lock(g_customItemsMutex);
  g_customItems = std::move(items);
  g_customItemsGroupSettings = std::move(grouping);
}

static std::atomic<bool> g_useSymbolCache{true};

static void LoadSettings() {
  g_useSymbolCache.store(Wh_GetIntSetting(L"useSymbolCache") != 0);
  g_groupExtensions.store(Wh_GetIntSetting(L"menus.groupExtensions") != 0);
  g_extensionsGroupOrder.store(Wh_GetIntSetting(L"menus.extensionsGroupOrder"));
  g_holdKeysShowOriginalMenu.store(Wh_GetIntSetting(L"menus.holdKeysShowOriginalMenu") != 0);
  {
    auto value = WindhawkUtils::StringSetting::make(L"menus.originalMenuShortcut");
    uint32_t shortcut = ParseShortcut(value.get());
    if (!shortcut) {
      Wh_Log(L"Invalid original menu shortcut '%s'; using Ctrl+Shift", value.get());
      shortcut = kDefaultOriginalMenuShortcut;
    }
    g_originalMenuShortcut.store(shortcut, std::memory_order_relaxed);
  }
  const struct {
    MenuScope scope;
    PCWSTR setting;
    PCWSTR label;
  } menuScopeSettings[] = {
      {kMenuScopePage, L"menus.applyToPageMenu", L"page"},
      {kMenuScopeApp, L"menus.applyToAppMenu", L"three-dot"},
      {kMenuScopeTab, L"menus.applyToTabMenu", L"tabs"},
      {kMenuScopeBookmark, L"menus.applyToBookmarkMenu", L"bookmarks"},
      {kMenuScopeOther, L"menus.applyToOtherMenus", L"other"},
  };
  for (const auto& item : menuScopeSettings) {
    const bool enabled = Wh_GetIntSetting(item.setting) != 0;
    g_menuScopeEnabled[item.scope].store(enabled, std::memory_order_relaxed);
    Wh_Log(L"Menu appearance for %ls menus: %ls", item.label,
           enabled ? L"enabled" : L"disabled");
  }
  LoadCustomMenuItems();

  g_hideMenuIcons.store(Wh_GetIntSetting(L"hideContextMenuItems.hideIcons") != 0, std::memory_order_relaxed);
  g_hideMainPageMenuIcons.store(Wh_GetIntSetting(L"hideContextMenuItems.hideMainPageMenuIcons") != 0,
                               std::memory_order_relaxed);
  g_hideMenuShortcutLabels.store(Wh_GetIntSetting(L"hideContextMenuItems.hideShortcutLabels") != 0,
                                 std::memory_order_relaxed);
  for (auto& item : g_contextMenuVisibility) {
    item.hidden.store(Wh_GetIntSetting(item.setting) != 0, std::memory_order_relaxed);
  }

  int menuFontSize = ReadFontSizeSetting(L"menus.fontSize");

  int menuVerticalSpacing = ReadMenuSpacingSetting();

  int menuCornerRadius = ReadMenuCornerRadiusSetting();

  int tabFontSize = ReadFontSizeSetting(L"tabs.fontSize");

  bool tabCloseButtonsHidden = Wh_GetIntSetting(L"tabs.hideCloseButtons") != 0;

  int tabPreTitlePadding = ReadTabPreTitlePaddingSetting();

  int extensionButtonWidth = ReadExtensionButtonWidthSetting();

  g_menuFontSize.store(menuFontSize, std::memory_order_relaxed);

  g_menuVerticalSpacing.store(menuVerticalSpacing, std::memory_order_relaxed);

  g_menuCornerRadius.store(menuCornerRadius, std::memory_order_relaxed);
  g_menuBackgroundOpacity.store(ReadMenuBackgroundOpacitySetting(), std::memory_order_relaxed);
  g_menuBackgroundColor.store(ReadMenuBackgroundColorSetting(), std::memory_order_relaxed);
  g_menuItemBackgroundColor.store(ReadMenuItemBackgroundColorSetting(), std::memory_order_relaxed);
  g_menuGroupBorderColor.store(ReadMenuGroupBorderColorSetting(), std::memory_order_relaxed);
  g_menuGroupPadding.store(ReadMenuGroupPaddingSetting(L"menus.groupPadding"), std::memory_order_relaxed);
  g_menuGroupTopSpacing.store(ReadMenuGroupPaddingSetting(L"menus.groupTopSpacing"), std::memory_order_relaxed);
  g_menuGroupBottomSpacing.store(ReadMenuGroupPaddingSetting(L"menus.groupBottomSpacing"), std::memory_order_relaxed);

  g_tabFontSize.store(tabFontSize, std::memory_order_relaxed);

  g_tabCloseButtonsHidden.store(tabCloseButtonsHidden, std::memory_order_relaxed);

  g_tabPreTitlePadding.store(tabPreTitlePadding, std::memory_order_relaxed);

  g_extensionButtonWidth.store(extensionButtonWidth, std::memory_order_relaxed);

  if (menuFontSize < 0) {
    Wh_Log(L"Menu font size: Chrome default");
  } else {
    Wh_Log(L"Menu font size: %d", menuFontSize);
  }

  if (menuVerticalSpacing < 0) {
    Wh_Log(L"Menu vertical spacing: Chrome default");
  } else {
    Wh_Log(L"Menu vertical spacing: %d", menuVerticalSpacing);
  }

  if (menuCornerRadius < 0) {
    Wh_Log(L"Menu item corner radius: Chrome default");
  } else {
    Wh_Log(L"Menu item corner radius: %d", menuCornerRadius);
  }

  if (tabFontSize < 0) {
    Wh_Log(L"Tab title font size: Chrome default");
  } else {
    Wh_Log(L"Tab title font size: %d", tabFontSize);
  }

  Wh_Log(L"Tab close buttons: %ls", tabCloseButtonsHidden ? L"Hidden" : L"Chrome default");

  Wh_Log(L"Tab icon/title spacing: %d", tabPreTitlePadding);

  Wh_Log(L"Extension button width: %d", extensionButtonWidth);
}

// -----------------------------------------------------------------------------
// Fonts
// -----------------------------------------------------------------------------

static const FontListOpaque* GetOwnedFontList(
    const std::unique_ptr<OpaqueObjectStorage>& storage) {
  return storage ? reinterpret_cast<const FontListOpaque*>(storage->data) : nullptr;
}

static std::unique_ptr<OpaqueObjectStorage> CopyFontListToOwnedStorage(
    const FontListOpaque* font, const wchar_t* description) {
  if (!font || !g_FontListCopyCtor || !g_FontListDtor) return nullptr;

  auto storage = std::make_unique<OpaqueObjectStorage>();
  PrepareOpaqueObjectStorage(*storage);

  auto* copy = reinterpret_cast<FontListOpaque*>(storage->data);
  g_FontListCopyCtor(copy, font);

  if (!IsOpaqueObjectGuardIntact(*storage)) {
    Wh_Log(L"%ls storage guard was overwritten; skipping destructor", description);
    return nullptr;
  }

  return storage;
}

static void DestroyOwnedFontListStorage(
    std::unique_ptr<OpaqueObjectStorage> storage, const wchar_t* description) {
  if (!storage || !g_FontListDtor) return;

  if (!IsOpaqueObjectGuardIntact(*storage)) {
    Wh_Log(L"%ls storage guard was overwritten; skipping destructor", description);
    return;
  }

  g_FontListDtor(reinterpret_cast<FontListOpaque*>(storage->data));
}

static std::unique_ptr<OpaqueObjectStorage> DeriveFontListToOwnedStorage(
    const FontListOpaque* originalFont,
    int targetSize,
    const wchar_t* description) {
  if (!originalFont || !g_FontListGetFontSize || !g_FontListDeriveWithSizeDelta ||
      !g_FontListDtor) {
    return nullptr;
  }

  int originalSize = g_FontListGetFontSize(originalFont);

  if (targetSize == originalSize) return nullptr;

  auto storage = std::make_unique<OpaqueObjectStorage>();
  PrepareOpaqueObjectStorage(*storage);

  auto* derivedFont = reinterpret_cast<FontListOpaque*>(storage->data);
  g_FontListDeriveWithSizeDelta(originalFont, derivedFont, targetSize - originalSize);

  if (!IsOpaqueObjectGuardIntact(*storage)) {
    Wh_Log(L"%ls derived FontList storage guard was overwritten; skipping destructor",
           description);
    return nullptr;
  }

  return storage;
}

static bool SetLabelFontForTargetSize(void* label,
                                      const FontListOpaque* originalFont,
                                      int targetSize,
                                      const wchar_t* description) {
  if (!label || !originalFont || !g_LabelSetFontList) return false;

  // "Chrome default" restores the exact FontList that Chrome originally chose
  // for this object. Numeric settings are absolute target sizes.
  if (targetSize < 0) {
    g_LabelSetFontList(label, originalFont);
    return true;
  }

  if (!g_FontListGetFontSize || !g_FontListDeriveWithSizeDelta || !g_FontListDtor) {
    return false;
  }

  int originalSize = g_FontListGetFontSize(originalFont);

  if (targetSize == originalSize) {
    g_LabelSetFontList(label, originalFont);
    return true;
  }

  auto derivedFontStorage =
      DeriveFontListToOwnedStorage(originalFont, targetSize, description);

  if (!derivedFontStorage) return false;

  g_LabelSetFontList(label, GetOwnedFontList(derivedFontStorage));
  DestroyOwnedFontListStorage(std::move(derivedFontStorage), description);
  return true;
}

static const FontListOpaque* TypographyGetFontHook(const void* self, int context, int style) {
  const FontListOpaque* originalFont = g_TypographyGetFontOriginal(self, context, style);

  if (g_tabTitleCtorDepth > 0 && !g_pendingTabTitleOriginalFont) {
    g_pendingTabTitleOriginalFont = originalFont;
  }

  return originalFont;
}

// -----------------------------------------------------------------------------
// Menu scope hooks
// -----------------------------------------------------------------------------

// Each owner claims the next menu before it builds and runs it. The claim is
// sticky rather than scoped to the call: Chrome builds some menus (notably the
// app menu) in a separate call from the one that shows them, and nothing else
// opens a menu on this thread in between.
static void MenuControllerRunHook(void* self, void* parent, void* button,
                                  void* rootItem, const void* bounds, int anchor,
                                  int sourceType, int menuType, bool forDrop,
                                  void* nativeView) {
  g_activeMenuScope = g_pendingMenuScope >= 0 ? g_pendingMenuScope : kMenuScopeOther;
  g_pendingMenuScope = -1;
  g_MenuControllerRunOriginal(self, parent, button, rootItem, bounds, anchor,
                              sourceType, menuType, forDrop, nativeView);
}

static void ToolkitDelegateRunMenuAtHook(void* self, void* widget,
                                         const void* point, int sourceType) {
  SetPendingMenuScope(PageMenuScope());
  g_ToolkitDelegateRunMenuAtOriginal(self, widget, point, sourceType);
}

static void AppMenuCtorHook(void* self, void* browser, void* model, int runFlags,
                            void* callback) {
  // AppMenu::Init() populates the menu right after construction and is inlined
  // in release builds, so claim the scope from the constructor instead.
  SetPendingMenuScope(kMenuScopeApp);
  g_AppMenuCtorOriginal(self, browser, model, runFlags, callback);
}

static void AppMenuRunMenuButtonHook(void* self, void* button, int sourceType) {
  SetPendingMenuScope(kMenuScopeApp);
  g_AppMenuRunMenuButtonOriginal(self, button, sourceType);
}

static void AppMenuRunMenuWidgetHook(void* self, void* widget, const void* bounds,
                                     int sourceType) {
  SetPendingMenuScope(kMenuScopeApp);
  g_AppMenuRunMenuWidgetOriginal(self, widget, bounds, sourceType);
}

static void ShowContextMenuForTabHook(void* self, void* tab, const void* point,
                                      int sourceType) {
  SetPendingMenuScope(kMenuScopeTab);
  g_ShowContextMenuForTabOriginal(self, tab, point, sourceType);
}

static void TabStripContextMenuHook(void* self, void* view, const void* point,
                                    int sourceType) {
  SetPendingMenuScope(kMenuScopeTab);
  g_TabStripContextMenuOriginal(self, view, point, sourceType);
}

static void TabViewContextMenuHook(void* self, void* view, const void* point,
                                   int sourceType) {
  SetPendingMenuScope(kMenuScopeTab);
  g_TabViewContextMenuOriginal(self, view, point, sourceType);
}

static void TabGroupHeaderContextMenuHook(void* self, void* view, const void* point,
                                          int sourceType) {
  SetPendingMenuScope(kMenuScopeTab);
  g_TabGroupHeaderContextMenuOriginal(self, view, point, sourceType);
}

static void TabGroupHeaderViewContextMenuHook(void* self, void* view,
                                              const void* point, int sourceType) {
  SetPendingMenuScope(kMenuScopeTab);
  g_TabGroupHeaderViewContextMenuOriginal(self, view, point, sourceType);
}

static void TabStripComboButtonContextMenuHook(void* self, void* view,
                                               const void* point, int sourceType) {
  SetPendingMenuScope(kMenuScopeTab);
  g_TabStripComboButtonContextMenuOriginal(self, view, point, sourceType);
}

static void BookmarkBarContextMenuHook(void* self, void* view, const void* point,
                                       int sourceType) {
  SetPendingMenuScope(kMenuScopeBookmark);
  g_BookmarkBarContextMenuOriginal(self, view, point, sourceType);
}

static void BookmarkContextMenuCtorHook(void* self, void* widget, void* browser,
                                        void* profile, int launchLocation,
                                        const void* selection, bool closeOnRemove,
                                        bool isSubmenu) {
  SetPendingMenuScope(kMenuScopeBookmark);
  g_BookmarkContextMenuCtorOriginal(self, widget, browser, profile, launchLocation,
                                    selection, closeOnRemove, isSubmenu);
}

static void BookmarkContextMenuRunMenuAtHook(void* self, const void* point,
                                             int sourceType) {
  SetPendingMenuScope(kMenuScopeBookmark);
  g_BookmarkContextMenuRunMenuAtOriginal(self, point, sourceType);
}

static void BookmarkMenuControllerCtorHook(void* self, void* browser, void* widget,
                                           const void* folder, size_t startIndex,
                                           bool forDrop) {
  SetPendingMenuScope(kMenuScopeBookmark);
  g_BookmarkMenuControllerCtorOriginal(self, browser, widget, folder, startIndex,
                                       forDrop);
}

static void BookmarkMenuControllerRunMenuAtHook(void* self, void* bookmarkBar) {
  SetPendingMenuScope(kMenuScopeBookmark);
  g_BookmarkMenuControllerRunMenuAtOriginal(self, bookmarkBar);
}

// -----------------------------------------------------------------------------
// Context Menus
// -----------------------------------------------------------------------------

static FontListOpaque* MenuItemGetFontListHook(const void* self, FontListOpaque* result) {
  int targetSize = MenuStylingEnabled()
                       ? g_menuFontSize.load(std::memory_order_relaxed) : -1;

  FontListOpaque* originalResult = g_MenuItemGetFontListOriginal(self, result);

  if (targetSize < 0 || !originalResult ||
      !g_FontListCopyCtor || !g_FontListGetFontSize ||
      !g_FontListDeriveWithSizeDelta || !g_FontListDtor) {
    return originalResult;
  }

  int originalSize = g_FontListGetFontSize(originalResult);

  if (targetSize == originalSize) return originalResult;

  auto derivedFontStorage =
      DeriveFontListToOwnedStorage(originalResult, targetSize, L"Menu");

  if (!derivedFontStorage) return originalResult;

  const FontListOpaque* derivedFont = GetOwnedFontList(derivedFontStorage);

  // The original sret object is already constructed in |result|. Replace it
  // with a copy of the derived font only after destroying that original object.
  g_FontListDtor(originalResult);
  g_FontListCopyCtor(result, derivedFont);
  DestroyOwnedFontListStorage(std::move(derivedFontStorage), L"Menu");

  return result;
}

static bool ContextMenuIsCommandIdVisibleHook(const void* self, int commandId) {
  if (IsGroupCommandId(commandId)) return true;
  if (IsCustomMenuCommandId(commandId)) return true;
  if (PageMenuBypassed()) return g_ContextMenuIsCommandIdVisibleOriginal(self, commandId);

  for (const auto& item : g_contextMenuVisibility) {
    const int last = item.commandIdLast ? item.commandIdLast : item.commandId;
    if (commandId >= item.commandId && commandId <= last &&
        item.hidden.load(std::memory_order_relaxed)) {
      return false;
    }
  }

  return g_ContextMenuIsCommandIdVisibleOriginal(self, commandId);
}

static bool PageLabelFilteringReady() {
  return g_SimpleMenuModelGetLabelAt && g_SimpleMenuModelIsVisibleAt &&
         g_SimpleMenuModelGetSubmenuModelAtOriginal && g_SimpleMenuModelDtor &&
         g_ToolkitDelegateInitOriginal && g_ChromeOperatorDelete &&
         g_chromeU16StringLayoutValid.load(std::memory_order_acquire);
}

// Call with g_pageMenuIconMutex held.
static void UpdatePageMenuTrackedCount() {
  g_pageMenuTrackedCount.store(g_pageMenuRootModels.size() + g_mainPageMenuItemViews.size() +
                                   g_pageLabelModels.size(),
                               std::memory_order_relaxed);
}

static bool IsPageLabelModel(const void* model) {
  if (!g_pageMenuTrackedCount.load(std::memory_order_relaxed)) return false;
  std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
  return g_pageLabelModels.contains(model);
}

// Chrome's label for one entry, read through SimpleMenuModel::GetLabelAt.
// ValidateChromeU16StringLayout confirmed the string layout at setup.
static bool GetPageMenuLabel(const void* model, size_t index, std::wstring& label) {
  alignas(8) unsigned char object[kChromeU16StringSize] = {};
  g_SimpleMenuModelGetLabelAt(model, object, index);
  return TakeChromeU16String(object, label);
}

// Visibility as the page menu shows it: Chrome's own state plus the "Hide
// items by label" rules. Custom item placement counts entries with this too,
// so an entry hidden by label doesn't take a numbered position.
static bool IsPageMenuEntryVisible(const void* model, size_t index) {
  if (!g_SimpleMenuModelIsVisibleAt(model, index)) return false;
  if (!IsPageLabelModel(model) || PageMenuBypassed()) return true;

  std::shared_ptr<const std::vector<std::wstring>> patterns;
  {
    std::lock_guard<std::mutex> lock(g_hiddenLabelPatternsMutex);
    patterns = g_hiddenLabelPatterns;
  }
  if (patterns->empty()) return true;

  std::wstring label;
  return !GetPageMenuLabel(model, index, label) || !ShouldHideCustomItemLabel(label, *patterns);
}

static bool SimpleMenuModelIsVisibleAtHook(const void* self, size_t index) {
  return IsPageMenuEntryVisible(self, index);
}

static void* SimpleMenuModelGetSubmenuModelAtHook(const void* self, size_t index) {
  void* submenu = g_SimpleMenuModelGetSubmenuModelAtOriginal(self, index);
  if (submenu && g_pageMenuTrackedCount.load(std::memory_order_relaxed)) {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    if (g_pageLabelModels.contains(self)) {
      g_pageLabelModels.insert(submenu);
      UpdatePageMenuTrackedCount();
    }
  }
  return submenu;
}

static bool CustomMenuPositioningReady() {
  return g_SimpleMenuModelInsertItemAt && g_SimpleMenuModelGetItemCount &&
         g_SimpleMenuModelGetTypeAt && g_SimpleMenuModelIsVisibleAt;
}

static bool ExtensionGroupingReady() {
  return g_customMenuItemsReady.load(std::memory_order_acquire) &&
         CustomMenuPositioningReady() && g_SimpleMenuModelCtor &&
         g_SimpleMenuModelDtor && g_SimpleMenuModelInsertSubMenuAt &&
         g_PageContextMenuCtorOriginal && g_ExtensionMatcherCtorOriginal &&
         g_ExtensionMatcherDtorOriginal;
}

static void* PageContextMenuCtorHook(void* self, void* frame, const void* params,
                                     bool paste, bool pasteMatchStyle) {
  // Decide before the original runs: it builds the extension submenus.
  g_pageMenuBypass.store(g_holdKeysShowOriginalMenu.load(std::memory_order_relaxed) &&
                             OriginalMenuShortcutHeld(),
                         std::memory_order_relaxed);
  {
    PageMenuContext context = ReadPageMenuContext(frame, params);
    std::lock_guard<std::mutex> lock(g_pageMenuContextMutex);
    g_pageMenuContext = std::move(context);
  }
  const bool previous = g_constructingPageContextMenu;
  g_constructingPageContextMenu = true;
  void* result = g_PageContextMenuCtorOriginal(self, frame, params, paste, pasteMatchStyle);
  g_constructingPageContextMenu = previous;
  return result;
}

// Redirect only a page menu's extension builder. Chrome still constructs and
// owns every extension command, icon, nested submenu, and command delegate.
// No Chrome object fields or C++ containers are read or rewritten here.
static void* ExtensionMatcherCtorHook(void* self, void* browserContext,
                                      void* delegate, void* rootModel, void* filter) {
  if (g_constructingPageContextMenu && g_groupExtensions.load() && !PageMenuBypassed() &&
      ExtensionGroupingReady()) {
    const void* label = GetCustomMenuItemLabel(L"Extensions");
    if (label) {
      auto storage = std::make_unique<OpaqueObjectStorage>();
      PrepareOpaqueObjectStorage(*storage);
      g_SimpleMenuModelCtor(storage->data, delegate);
      if (IsOpaqueObjectGuardIntact(*storage)) {
        void* model = storage->data;
        bool registered = false;
        {
          std::lock_guard<std::mutex> lock(g_extensionGroupsMutex);
          // Unload can disable grouping while the native constructor runs.
          if (g_groupExtensions.load()) {
            g_extensionGroups.emplace(self, ExtensionGroup{rootModel, std::move(storage), label});
            registered = true;
          }
        }
        if (registered) {
          return g_ExtensionMatcherCtorOriginal(self, browserContext, delegate, model, filter);
        }
        g_SimpleMenuModelDtor(model);
        return g_ExtensionMatcherCtorOriginal(self, browserContext, delegate, rootModel, filter);
      }
      Wh_Log(L"Unexpected SimpleMenuModel size; disabling extension grouping");
      g_SimpleMenuModelDtor(storage->data);
      g_groupExtensions.store(false);
    }
  }
  return g_ExtensionMatcherCtorOriginal(self, browserContext, delegate, rootModel, filter);
}

static void ExtensionMatcherDtorHook(void* self) {
  std::unique_ptr<OpaqueObjectStorage> storage;
  {
    std::lock_guard<std::mutex> lock(g_extensionGroupsMutex);
    auto it = g_extensionGroups.find(self);
    if (it != g_extensionGroups.end()) {
      storage = std::move(it->second.model);
      g_extensionGroups.erase(it);
    }
  }
  // Release references to nested submenus before the matcher destroys them.
  if (storage) {
    {
      std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
      g_pageLabelModels.erase(storage->data);
      UpdatePageMenuTrackedCount();
    }
    g_SimpleMenuModelDtor(storage->data);
  }
  g_ExtensionMatcherDtorOriginal(self);
}

static void AppendExtensionGroupPlacement(void* rootModel,
                                         std::vector<CustomMenuItem>& items) {
  void* model = nullptr;
  const void* label = nullptr;
  {
    std::lock_guard<std::mutex> lock(g_extensionGroupsMutex);
    for (auto& [matcher, group] : g_extensionGroups) {
      if (group.rootModel == rootModel && !group.inserted) {
        model = group.model->data;
        label = group.label;
        group.inserted = true;
        break;
      }
    }
  }
  if (!model) return;
  // Do not hold the map lock while asking Chrome about visibility: those calls
  // can reenter its extension command delegate.
  const size_t count = g_SimpleMenuModelGetItemCount(model);
  bool visible = false;
  for (size_t i = 0; i < count; ++i) {
    if (g_SimpleMenuModelGetTypeAt(model, i) != kMenuModelTypeSeparator &&
        IsPageMenuEntryVisible(model, i)) {
      visible = true;
      break;
    }
  }
  if (!visible) return;
  CustomMenuItem item{};
  item.commandId = kExtensionsGroupCommandId;
  item.order = g_extensionsGroupOrder.load();
  item.label = L"Extensions";
  item.submenu = model;
  item.nativeLabel = label;
  items.push_back(std::move(item));
}

static void SortMenuPlacements(std::vector<CustomMenuItem>& items) {
  // Place top-relative items, append entries, then work upward from the bottom.
  // Stable ties preserve settings order; Extensions follows custom-item ties.
  std::stable_sort(items.begin(), items.end(),
                   [](const CustomMenuItem& left, const CustomMenuItem& right) {
                     const auto category = [](int order) {
                       return order > 0 ? 0 : order == 0 ? 1 : 2;
                     };
                     const int leftCategory = category(left.order);
                     const int rightCategory = category(right.order);
                     if (leftCategory != rightCategory) return leftCategory < rightCategory;
                     return left.order < 0 ? left.order > right.order : left.order < right.order;
                   });
}

// Count visible top-level entries, including previously inserted custom items.
// Hidden commands and separators don't consume a numbered position.
static size_t FindCustomMenuInsertionIndex(void* model, int order) {
  const size_t count = g_SimpleMenuModelGetItemCount(model);
  if (order < 0) {
    // -1 is the last position AFTER insertion; -2 leaves one visible entry
    // below the new item. Widen before negation so INT_MIN is safe too.
    size_t entriesAfter = static_cast<size_t>(-static_cast<int64_t>(order) - 1);
    if (entriesAfter == 0) return count;
    for (size_t index = count; index > 0; --index) {
      if (g_SimpleMenuModelGetTypeAt(model, index - 1) != kMenuModelTypeSeparator &&
          IsPageMenuEntryVisible(model, index - 1) && --entriesAfter == 0) {
        return index - 1;
      }
    }
    return 0;  // A position beyond the beginning clamps to the top.
  }
  size_t position = 1;
  for (size_t index = 0; index < count; ++index) {
    if (g_SimpleMenuModelGetTypeAt(model, index) == kMenuModelTypeSeparator ||
        !IsPageMenuEntryVisible(model, index)) {
      continue;
    }
    if (position++ == static_cast<size_t>(order)) return index;
  }
  return count;
}

static bool MainPageMenuIconTrackingReady() {
  return g_AddMenuItemFromModelAtOriginal && g_MenuItemViewDtorOriginal &&
         g_SimpleMenuModelDtor && g_ToolkitDelegateInitOriginal;
}

static void* SimpleMenuModelCtorHook(void* self, void* delegate) {
  void* result = g_SimpleMenuModelCtor(self, delegate);
  std::lock_guard<std::mutex> lock(g_customGroupsMutex);
  if (g_customGroupTrackingEnabled && delegate) g_menuModelDelegates[self] = delegate;
  return result;
}

static void ForgetPageMenuModel(void* model) {
  if (!g_pageMenuTrackedCount.load(std::memory_order_relaxed)) return;
  std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
  g_pageMenuRootModels.erase(model);
  g_pageLabelModels.erase(model);
  UpdatePageMenuTrackedCount();
}

static void SimpleMenuModelDtorHook(void* self) {
  std::unique_ptr<OpaqueObjectStorage> customGroup;
  {
    std::lock_guard<std::mutex> lock(g_customGroupsMutex);
    g_menuModelDelegates.erase(self);
    auto it = g_customGroups.find(self);
    if (it != g_customGroups.end()) {
      customGroup = std::move(it->second);
      g_customGroups.erase(it);
    }
  }
  ForgetPageMenuModel(self);
  g_SimpleMenuModelDtor(self);
  if (customGroup) {
    ForgetPageMenuModel(customGroup->data);
    g_SimpleMenuModelDtor(customGroup->data);
  }
}

static void MenuItemViewDtorHook(void* self) {
  if (g_pageMenuTrackedCount.load(std::memory_order_relaxed)) {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    g_mainPageMenuItemViews.erase(self);
    UpdatePageMenuTrackedCount();
  }
  g_MenuItemViewDtorOriginal(self);
}

static void* AddMenuItemFromModelAtHook(void* model, size_t modelIndex,
                                       void* menu, size_t menuIndex, int commandId) {
  bool topLevel = false;
  if (g_pageMenuTrackedCount.load(std::memory_order_relaxed)) {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    topLevel = g_pageMenuRootModels.contains(model);
  }
  // SetIcon runs inside the builder, before it returns the new view. A nested
  // builder for a submenu resets this flag and restores its caller's state.
  const bool previous = g_buildingMainPageMenuItem;
  g_buildingMainPageMenuItem = topLevel;
  void* item = g_AddMenuItemFromModelAtOriginal(model, modelIndex, menu, menuIndex, commandId);
  g_buildingMainPageMenuItem = previous;
  if (topLevel && item) {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    g_mainPageMenuItemViews.insert(item);
    UpdatePageMenuTrackedCount();
  }
  return item;
}

static bool ShouldHideMainPageMenuIcon(void* item) {
  if (!g_hideMainPageMenuIcons.load(std::memory_order_relaxed)) return false;
  if (PageMenuBypassed()) return false;
  if (g_buildingMainPageMenuItem) return true;
  if (!g_pageMenuTrackedCount.load(std::memory_order_relaxed)) return false;
  std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
  return g_mainPageMenuItemViews.contains(item);
}

static void PopulateCustomMenuItems(void* menuModel, std::vector<CustomMenuItem>& items) {
  SortMenuPlacements(items);

  size_t nextInsertionIndex = 0;
  int previousOrder = 0;
  for (const CustomMenuItem& item : items) {
    const void* label = item.nativeLabel ? item.nativeLabel : GetCustomMenuItemLabel(item.label);

    if (!label) continue;

    if ((item.order != 0 || item.submenu) && CustomMenuPositioningReady()) {
      size_t index = g_SimpleMenuModelGetItemCount(menuModel);
      if (item.order != 0) {
        index = FindCustomMenuInsertionIndex(menuModel, item.order);
        // Bottom-relative positions must be free to move above the previous
        // item. Only ties share a forward cursor, including clamped ties.
        if (item.order > 0 || item.order == previousOrder) {
          index = std::max(nextInsertionIndex, index);
        }
      }
      if (item.submenu) {
        g_SimpleMenuModelInsertSubMenuAt(menuModel, index, item.commandId, label, item.submenu);
      } else {
        g_SimpleMenuModelInsertItemAt(menuModel, index, item.commandId, label);
      }
      if (item.separatorBefore && g_SimpleMenuModelInsertSeparatorAt &&
          index > 0 &&
          g_SimpleMenuModelGetTypeAt(menuModel, index - 1) != kMenuModelTypeSeparator) {
        const size_t countBefore = g_SimpleMenuModelGetItemCount(menuModel);
        g_SimpleMenuModelInsertSeparatorAt(menuModel, index, kNormalMenuSeparator);
        index += g_SimpleMenuModelGetItemCount(menuModel) - countBefore;
      }
      nextInsertionIndex = index + 1;
      previousOrder = item.order;
      continue;
    }

    if (item.separatorBefore && g_SimpleMenuModelAddSeparator) {
      g_SimpleMenuModelAddSeparator(menuModel, kNormalMenuSeparator);
    }

    g_SimpleMenuModelAddItem(menuModel, item.commandId, label);
  }
}

static void GroupCustomMenuItems(void* rootModel, std::vector<CustomMenuItem>& items,
                                 const CustomItemsGroupSettings& settings) {
  if (!settings.enabled || items.empty()) return;
  if (!g_SimpleMenuModelCtor || !g_SimpleMenuModelDtor ||
      !g_SimpleMenuModelInsertSubMenuAt || !CustomMenuPositioningReady()) {
    Wh_Log(L"Custom grouping unavailable; keeping separate entries");
    return;
  }
  {
    std::lock_guard<std::mutex> lock(g_hiddenLabelPatternsMutex);
    if (ShouldHideCustomItemLabel(settings.label, *g_hiddenLabelPatterns)) {
      items.clear();
      return;
    }
  }
  void* delegate = nullptr;
  {
    std::lock_guard<std::mutex> lock(g_customGroupsMutex);
    if (!g_customGroupTrackingEnabled || g_customGroups.contains(rootModel)) {
      items.clear();
      return;
    }
    auto it = g_menuModelDelegates.find(rootModel);
    if (it != g_menuModelDelegates.end()) delegate = it->second;
  }
  if (!delegate) {
    Wh_Log(L"Custom grouping unavailable for this menu; keeping separate entries");
    return;
  }
  const void* label = GetCustomMenuItemLabel(settings.label);
  if (!label) return;
  auto storage = std::make_unique<OpaqueObjectStorage>();
  PrepareOpaqueObjectStorage(*storage);
  // Call the original constructor: this child reuses the root's Chrome delegate
  // and does not need a separate delegate-tracking entry.
  g_SimpleMenuModelCtor(storage->data, delegate);
  if (!IsOpaqueObjectGuardIntact(*storage)) {
    Wh_Log(L"Unexpected menu model size; keeping separate custom entries");
    g_SimpleMenuModelDtor(storage->data);
    return;
  }
  PopulateCustomMenuItems(storage->data, items);
  if (g_SimpleMenuModelGetItemCount(storage->data) == 0) {
    g_SimpleMenuModelDtor(storage->data);
    items.clear();
    return;
  }
  void* submenu = storage->data;
  bool retained = false;
  {
    std::lock_guard<std::mutex> lock(g_customGroupsMutex);
    if (g_customGroupTrackingEnabled && !g_customGroups.contains(rootModel)) {
      g_customGroups.emplace(rootModel, std::move(storage));
      retained = true;
    }
  }
  if (!retained) {
    g_SimpleMenuModelDtor(submenu);
    items.clear();
    return;
  }
  {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    if (g_pageLabelModels.contains(rootModel)) {
      g_pageLabelModels.insert(submenu);
      UpdatePageMenuTrackedCount();
    }
  }
  CustomMenuItem group{};
  group.commandId = kCustomItemsGroupCommandId;
  group.order = settings.order;
  group.label = settings.label;
  group.nativeLabel = label;
  group.submenu = submenu;
  items.clear();
  items.push_back(std::move(group));
}

// The complete model can be edited before Chrome turns it into menu views.
static void ToolkitDelegateInitHook(void* self, void* menuModel) {
  SetPendingMenuScope(PageMenuScope());
  if (menuModel && PageLabelFilteringReady()) {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    g_pageLabelModels.insert(menuModel);
    UpdatePageMenuTrackedCount();
  }
  if (menuModel && MainPageMenuIconTrackingReady()) {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    g_pageMenuRootModels.insert(menuModel);
    UpdatePageMenuTrackedCount();
  }
  if (menuModel && !PageMenuBypassed()) {
    std::vector<CustomMenuItem> items;
    CustomItemsGroupSettings grouping;
    {
      std::lock_guard<std::mutex> lock(g_customItemsMutex);
      if (g_customMenuItemsReady.load(std::memory_order_acquire)) items = g_customItems;
      grouping = g_customItemsGroupSettings;
    }
    if (!items.empty()) {
      const PageMenuContext context = CopyPageMenuContext();
      std::erase_if(items, [&context](const CustomMenuItem& item) {
        return !CustomItemMatchesContext(item, context);
      });
    }
    GroupCustomMenuItems(menuModel, items, grouping);
    AppendExtensionGroupPlacement(menuModel, items);
    PopulateCustomMenuItems(menuModel, items);

  }

  g_ToolkitDelegateInitOriginal(self, menuModel);
}

static void ContextMenuExecuteCommandHook(void* self, int commandId, int eventFlags) {
  if (IsGroupCommandId(commandId)) return;
  // Custom IDs never reach Chrome's own dispatch, which would treat them as
  // unknown commands.
  if (IsCustomMenuCommandId(commandId)) {
    RunCustomMenuItem(commandId);
    return;
  }

  g_ContextMenuExecuteCommandOriginal(self, commandId, eventFlags);
}

static bool ContextMenuIsCommandIdEnabledHook(const void* self, int commandId) {
  if (IsGroupCommandId(commandId)) return true;
  if (IsCustomMenuCommandId(commandId)) return true;

  return g_ContextMenuIsCommandIdEnabledOriginal(self, commandId);
}

static bool ContextMenuIsCommandIdCheckedHook(const void* self, int commandId) {
  if (IsGroupCommandId(commandId)) return false;
  if (IsCustomMenuCommandId(commandId)) return false;

  return g_ContextMenuIsCommandIdCheckedOriginal(self, commandId);
}

static void MenuItemSetIconHook(void* self, const ImageModelOpaque* icon) {
  const bool hideIcons = ShouldHideMainPageMenuIcon(self) ||
      (g_hideMenuIcons.load(std::memory_order_relaxed) && MenuStylingEnabled());
  if (!hideIcons ||
      !g_EmptyImageModelCtor || !g_EmptyImageModelDtor) {
    g_MenuItemSetIconOriginal(self, icon);
    return;
  }

  // Let Chrome clear the icon and update layout using a real empty ImageModel.
  // Avoid assuming its private representation or suppressing layout updates.
  OpaqueObjectStorage empty{};
  PrepareOpaqueObjectStorage(empty);
  g_EmptyImageModelCtor(empty.data);
  if (!IsOpaqueObjectGuardIntact(empty)) {
    Wh_Log(L"Empty ImageModel storage guard overwritten; disabling icon hiding");
    g_hideMenuIcons.store(false, std::memory_order_relaxed);
    g_hideMainPageMenuIcons.store(false, std::memory_order_relaxed);
    g_MenuItemSetIconOriginal(self, icon);
    return;
  }
  g_MenuItemSetIconOriginal(self, reinterpret_cast<const ImageModelOpaque*>(empty.data));
  g_EmptyImageModelDtor(empty.data);
}

static bool MenuShouldShowAcceleratorTextHook(const void* self, const void* item,
                                             void* text) {
  // This controls presentation only. Leave the accelerator lookup and dispatch
  // intact, and let GetMinorText retain any non-shortcut descriptive text.
  if (g_hideMenuShortcutLabels.load(std::memory_order_relaxed) &&
      MenuStylingEnabled()) {
    return false;
  }
  return g_MenuShouldShowAcceleratorTextOriginal(self, item, text);
}

static int MenuItemGetVerticalMarginHook(const void* self) {
  int originalMargin = g_MenuItemGetVerticalMarginOriginal(self);

  int configuredMargin = MenuStylingEnabled()
                             ? g_menuVerticalSpacing.load(std::memory_order_relaxed)
                             : -1;

  if (configuredMargin < 0) return originalMargin;

  return std::min(originalMargin, configuredMargin);
}

static uint32_t ColorProviderGetColorHook(const void* self, int colorId) {
  if (g_menuItemPaintColor && self == g_menuItemPaintColorProvider) {
    const uint32_t color = g_menuItemPaintColor;
    // NativeTheme::PaintMenuItemBackground makes one GetColor call. Consume
    // the override so later incidental queries cannot inherit this color.
    g_menuItemPaintColor = 0;
    g_menuItemPaintedColor = color;
    return color;
  }
  const uint32_t color = g_ColorProviderGetColorOriginal(self, colorId);
  if (g_paintingMenuItemBackground && self == g_menuItemPaintColorProvider) {
    g_menuItemPaintedColor = color;
  }
  // The outer layer supplies the requested alpha exactly once. Preserve fully
  // transparent colors (no fill), but remove existing translucency from the
  // native background's colors so it cannot multiply the selected opacity.
  if (g_normalizeMenuBackgroundAlpha && (color >> 24) != 0) {
    return color | 0xFF000000u;
  }
  return color;
}

static void PaintMenuItemBackgroundHook(
    const void* self, void* canvas, const void* colorProvider, int state,
    const void* rect, const MenuItemExtraParamsOpaque* params) {
  if (!MenuStylingEnabled()) {
    g_PaintMenuItemBackgroundOriginal(self, canvas, colorProvider, state, rect, params);
    return;
  }
  int radius = g_menuCornerRadius.load(std::memory_order_relaxed);
  // Leave the parameters untouched if they don't look like the expected
  // {bool, int} layout.
  unsigned char selected;
  memcpy(&selected, params, sizeof(selected));
  const bool expectedLayout = selected <= 1 && params->cornerRadius >= 0 &&
                              params->cornerRadius <= 64;
  MenuItemExtraParamsCopy adjusted{*params};
  if (radius >= 0 && expectedLayout) adjusted.params.cornerRadius = radius;
  const auto previousProvider = g_menuItemPaintColorProvider;
  const uint32_t previousColor = g_menuItemPaintColor;
  const bool previousPainting = g_paintingMenuItemBackground;
  const uint32_t previousPaintedColor = g_menuItemPaintedColor;
  g_menuItemPaintColorProvider = colorProvider;
  g_menuItemPaintColor = g_ColorProviderGetColorOriginal
      ? g_menuItemBackgroundColor.load(std::memory_order_relaxed) : 0;
  g_paintingMenuItemBackground = true;
  g_menuItemPaintedColor = 0;
  // This canvas is cc::PaintCanvas, not gfx::Canvas. Keep Chrome's original
  // painting path and override only its scoped background-color lookup.
  g_PaintMenuItemBackgroundOriginal(self, canvas, colorProvider, state, rect,
                                    expectedLayout ? &adjusted.params : params);
  g_menuItemPaintedColor = previousPaintedColor;
  g_paintingMenuItemBackground = previousPainting;
  g_menuItemPaintColor = previousColor;
  g_menuItemPaintColorProvider = previousProvider;
}

// cc/paint/paint_flags.h: CorePaintFlags starts with SkColor4f color_, float
// width_, float miter_limit_, then a uint32_t bitfield whose lowest bit is
// anti_alias_. NativeTheme::PaintMenuItemBackground draws its rounded fill
// with default flags, so the corners come out jagged. Turn on anti-aliasing
// for that one draw, but only when the flags hold exactly the color GetColor
// just returned plus default width, miter limit, and style bits; otherwise
// the layout is not the expected one and the draw is left alone.
static constexpr size_t kPaintFlagsBitfieldOffset = 24;

static bool IsExpectedMenuItemPaintFlags(const void* flags) {
  const uint32_t color = g_menuItemPaintedColor;
  if (!flags || !color) return false;
  float values[6];
  memcpy(values, flags, sizeof(values));
  const float expected[4] = {((color >> 16) & 0xFF) / 255.0f,
                             ((color >> 8) & 0xFF) / 255.0f,
                             (color & 0xFF) / 255.0f,
                             ((color >> 24) & 0xFF) / 255.0f};
  for (int i = 0; i < 4; ++i) {
    const float difference = values[i] - expected[i];
    if (difference > 0.002f || difference < -0.002f) return false;
  }
  if (values[4] != 0.0f || values[5] != 4.0f) return false;
  uint32_t bits;
  memcpy(&bits, static_cast<const unsigned char*>(flags) + kPaintFlagsBitfieldOffset,
         sizeof(bits));
  // anti_alias, dither, cap, join, and style are all zero by default.
  return (bits & 0xFF) == 0;
}

// Runs |draw| with anti-aliasing temporarily enabled on Chrome's local flags.
template <typename Draw>
static void DrawMenuItemBackgroundAntiAliased(const void* flags, Draw draw) {
  if (!g_paintingMenuItemBackground || !IsExpectedMenuItemPaintFlags(flags)) {
    draw();
    return;
  }
  // One draw per paint call: later draws keep Chrome's flags untouched.
  g_menuItemPaintedColor = 0;
  auto* bits = reinterpret_cast<uint32_t*>(
      const_cast<unsigned char*>(static_cast<const unsigned char*>(flags)) +
      kPaintFlagsBitfieldOffset);
  const uint32_t original = *bits;
  *bits = original | 1u;
  draw();
  *bits = original;
}

using PaintCanvasDrawRoundRectFn = void (*)(void*, const void*, float, float, const void*);
using PaintCanvasDrawRRectFn = void (*)(void*, const void*, const void*);
static PaintCanvasDrawRoundRectFn g_RecordCanvasDrawRoundRectOriginal;
static PaintCanvasDrawRoundRectFn g_SkiaCanvasDrawRoundRectOriginal;
static PaintCanvasDrawRRectFn g_RecordCanvasDrawRRectOriginal;
static PaintCanvasDrawRRectFn g_SkiaCanvasDrawRRectOriginal;

static void RecordCanvasDrawRoundRectHook(void* self, const void* rect, float rx,
                                          float ry, const void* flags) {
  DrawMenuItemBackgroundAntiAliased(flags, [&] {
    g_RecordCanvasDrawRoundRectOriginal(self, rect, rx, ry, flags);
  });
}

static void SkiaCanvasDrawRoundRectHook(void* self, const void* rect, float rx,
                                        float ry, const void* flags) {
  DrawMenuItemBackgroundAntiAliased(flags, [&] {
    g_SkiaCanvasDrawRoundRectOriginal(self, rect, rx, ry, flags);
  });
}

static void RecordCanvasDrawRRectHook(void* self, const void* rrect, const void* flags) {
  DrawMenuItemBackgroundAntiAliased(flags, [&] {
    g_RecordCanvasDrawRRectOriginal(self, rrect, flags);
  });
}

static void SkiaCanvasDrawRRectHook(void* self, const void* rrect, const void* flags) {
  DrawMenuItemBackgroundAntiAliased(flags, [&] {
    g_SkiaCanvasDrawRRectOriginal(self, rrect, flags);
  });
}

static bool MenuGroupBorderReady() {
  return g_MenuContainerPaintBackgroundOriginal && g_ViewOnPaintBorderOriginal && g_ViewGetLocalBounds &&
         (g_MenuContainerGetCornerRadius || (g_MenuConfigInstance && g_MenuConfigCornerRadius)) &&
         g_MenuContainerHasBubbleBorder &&
         g_ViewGetInsets && g_RoundRectPainterCtor && g_RoundRectPainterPaint &&
         (g_RoundRectPainterDtor || g_RoundRectPainterDeletingDtor) &&
         g_CanvasSave && g_CanvasRestore && g_CanvasTranslate;
}

static void PaintMenuGroupBorder(const void* self, void* canvas) {
  const uint32_t color = g_menuGroupBorderColor.load(std::memory_order_relaxed);
  if (!color || !MenuGroupBorderReady()) return;
  GfxRectOpaque bounds{};
  g_ViewGetLocalBounds(self, &bounds);
  GfxInsetsOpaque frame{};
  // BubbleBackground fills local bounds inset by the physical border insets.
  // Do not use the mod's menu insets: those include user-configured padding.
  if (g_MenuContainerHasBubbleBorder(self)) g_ViewGetInsets(self, &frame);
  // Expand into the shadow margin by one DIP. The painter strokes inward
  // from these bounds, so the outline is outside the filled client area.
  // Plain menus without a shadow margin must stay within their window bounds.
  const bool outside = frame.left >= 1 && frame.top >= 1 &&
                       frame.right >= 1 && frame.bottom >= 1;
  if (outside) {
    --frame.left;
    --frame.top;
    --frame.right;
    --frame.bottom;
  }
  const GfxSizeOpaque size{bounds.width - frame.left - frame.right,
                           bounds.height - frame.top - frame.bottom};
  if (size.width <= 1 || size.height <= 1) return;
  const GfxVector2dOpaque offset{bounds.x + frame.left, bounds.y + frame.top};
  // Optimized Chrome builds inline the container getter. The public config
  // method remains available and supplies the standard rounded menu radius.
  const int nativeRadius = g_MenuContainerGetCornerRadius
      ? g_MenuContainerGetCornerRadius(self)
      : g_MenuConfigCornerRadius(g_MenuConfigInstance(), nullptr);
  const int radius = std::clamp(nativeRadius + (outside ? 1 : 0), 0,
                               std::min(size.width, size.height) / 2);
  OpaqueObjectStorage painter{};
  PrepareOpaqueObjectStorage(painter);
  g_RoundRectPainterCtor(painter.data, color, radius);
  if (!IsOpaqueObjectGuardIntact(painter)) {
    Wh_Log(L"RoundRectPainter storage guard overwritten; disabling menu border");
    g_menuGroupBorderColor.store(0, std::memory_order_relaxed);
    return;
  }
  g_CanvasSave(canvas);
  g_CanvasTranslate(canvas, &offset);
  g_RoundRectPainterPaint(painter.data, canvas, &size);
  g_CanvasRestore(canvas);
  if (g_RoundRectPainterDtor) {
    g_RoundRectPainterDtor(painter.data);
  } else {
    // MSVC scalar deleting destructor, flags=0: destroy without freeing our
    // stack-owned storage. Chrome may omit the standalone destructor function.
    g_RoundRectPainterDeletingDtor(painter.data, 0);
  }
}

static void ViewOnPaintBorderHook(void* self, void* canvas) {
  const bool menu = g_pendingMenuBorderView == self;
  if (menu) g_pendingMenuBorderView = nullptr;
  g_ViewOnPaintBorderOriginal(self, canvas);
  // View::OnPaint calls background then border. Draw after the native border
  // and shadow, avoiding both shadow overpainting and child-row overlap.
  if (menu) PaintMenuGroupBorder(self, canvas);
}

static void MenuContainerPaintBackgroundHook(void* self, void* canvas) {
  if (!MenuStylingEnabled()) {
    // Leave g_pendingMenuBorderView unset so no custom border is drawn either.
    g_MenuContainerPaintBackgroundOriginal(self, canvas);
    return;
  }
  const int opacity = g_menuBackgroundOpacity.load(std::memory_order_relaxed);
  const uint32_t color = g_menuBackgroundColor.load(std::memory_order_relaxed);
  const bool recolor = color != 0 && g_CanvasDrawColor;
  if ((opacity == 100 && !recolor) || !g_CanvasSaveLayerAlpha || !g_CanvasRestore ||
      (opacity < 100 && !g_CanvasDrawColor)) {
    g_MenuContainerPaintBackgroundOriginal(self, canvas);
    g_pendingMenuBorderView = self;
    return;
  }

  // Replace the previous background instead of source-over blending another
  // translucent fill onto it. Otherwise a repaint can increase alpha (e.g.
  // 70% over 70% becomes 91%). Clear the current menu paint clip on the parent
  // canvas BEFORE the temporary layer; clearing inside it cannot remove the
  // destination pixels. Chrome paints this view's border and children later.
  if (opacity < 100) g_CanvasDrawColor(canvas, 0, kSkBlendModeClear);

  // Only the container background is drawn into this temporary layer.
  // Restore before Chrome paints children, preserving solid labels/icons and
  // hover highlights. Rounded MenuHost windows already support per-pixel alpha.
  g_CanvasSaveLayerAlpha(canvas, static_cast<uint8_t>((opacity * 255 + 50) / 100));
  const bool previousNormalizeAlpha = g_normalizeMenuBackgroundAlpha;
  g_normalizeMenuBackgroundAlpha = opacity < 100;
  g_MenuContainerPaintBackgroundOriginal(self, canvas);
  g_normalizeMenuBackgroundAlpha = previousNormalizeAlpha;
  // Recolor only this isolated background layer. SrcIn retains Chrome's
  // rounded, antialiased silhouette and doesn't fill transparent corners.
  if (recolor) g_CanvasDrawColor(canvas, color, kSkBlendModeSrcIn);
  g_CanvasRestore(canvas);
  g_pendingMenuBorderView = self;
}

static GfxInsetsOpaque* MenuContainerGetInsetsHook(const void* self, GfxInsetsOpaque* result) {
  auto* insets = g_MenuContainerGetInsetsOriginal(self, result);
  if (!MenuStylingEnabled()) return insets;
  int padding = g_menuGroupPadding.load(std::memory_order_relaxed);
  int top = g_menuGroupTopSpacing.load(std::memory_order_relaxed);
  int bottom = g_menuGroupBottomSpacing.load(std::memory_order_relaxed);
  // Bubble menus include asymmetric shadow/arrow insets in View::GetInsets().
  // Only additional_insets_ is inner spacing. Preserve the physical border
  // allocation instead of moving rows into the shadow by zeroing total insets.
  // For non-bubble menus, the native insets are the inner spacing itself.
  GfxInsetsOpaque frame = {};
  bool canSetVertical = g_ViewGetInsets && g_MenuContainerHasBubbleBorder;
  if (canSetVertical && g_MenuContainerHasBubbleBorder(self)) {
    g_ViewGetInsets(self, &frame);
  }
  if (top < 0) {
    insets->top += std::max(0, padding);
  } else if (canSetVertical) {
    insets->top = frame.top + top;
  }
  if (bottom < 0) {
    insets->bottom += std::max(0, padding);
  } else if (canSetVertical) {
    insets->bottom = frame.bottom + bottom;
  }
  if (padding > 0) {
    insets->left += padding;
    insets->right += padding;
  }
  return insets;
}

// -----------------------------------------------------------------------------
// Tabs
// -----------------------------------------------------------------------------

static void TabTitleCtorHook(void* self) {
  const FontListOpaque* previousPendingFont = g_pendingTabTitleOriginalFont;
  g_pendingTabTitleOriginalFont = nullptr;
  g_tabTitleCtorDepth++;

  g_TabTitleCtorOriginal(self);

  g_tabTitleCtorDepth--;

  const FontListOpaque* originalFont = g_pendingTabTitleOriginalFont;
  g_pendingTabTitleOriginalFont = previousPendingFont;

  if (!g_tabFontHooksReady.load(std::memory_order_relaxed)) {
    return;
  }

  auto originalFontStorage =
      CopyFontListToOwnedStorage(originalFont, L"Tab title original FontList");

  if (!originalFontStorage) {
    Wh_Log(L"Tab title original font capture failed; leaving this title unchanged");
    return;
  }

  const FontListOpaque* ownedOriginalFont = GetOwnedFontList(originalFontStorage);
  int targetSize = g_tabFontSize.load(std::memory_order_relaxed);

  if (targetSize >= 0 &&
      !SetLabelFontForTargetSize(self, ownedOriginalFont, targetSize, L"Tab title")) {
    Wh_Log(L"Tab title exact font sizing unavailable; leaving Chrome's original font");
  }

  {
    std::lock_guard<std::mutex> lock(g_tabObjectsMutex);
    g_tabTitles.insert_or_assign(
        self, TabTitleInfo{GetCurrentThreadId(), std::move(originalFontStorage)});
  }
}

static void TabTitleDtorHook(void* self) {
  std::unique_ptr<OpaqueObjectStorage> originalFontStorage;

  {
    std::lock_guard<std::mutex> lock(g_tabObjectsMutex);
    auto it = g_tabTitles.find(self);

    if (it != g_tabTitles.end()) {
      originalFontStorage = std::move(it->second.originalFontStorage);
      g_tabTitles.erase(it);
    }
  }

  DestroyOwnedFontListStorage(std::move(originalFontStorage),
                              L"Tab title original FontList");

  g_TabTitleDtorOriginal(self);
}

static void TabCloseButtonCtorHook(void* self, void* pressedCallback, void* mouseEventCallback) {
  g_TabCloseButtonCtorOriginal(self, pressedCallback, mouseEventCallback);

  if (!g_tabCloseHooksReady.load(std::memory_order_relaxed)) {
    return;
  }

  std::lock_guard<std::mutex> lock(g_tabObjectsMutex);

  g_tabCloseButtons[self] = GetCurrentThreadId();
}

static void TabCloseButtonDtorHook(void* self) {
  {
    std::lock_guard<std::mutex> lock(g_tabObjectsMutex);
    g_tabCloseButtons.erase(self);
  }

  g_TabCloseButtonDtorOriginal(self);
}

static bool ValidateTabLayoutConstants() {
  int state = g_tabLayoutCompatibility.load(std::memory_order_acquire);

  if (state != 0) return state > 0;

  if (!g_GetLayoutConstantOriginal) return false;

  int afterTitle = g_GetLayoutConstantOriginal(kLayoutTabAfterTitlePadding);

  int captureIcon = g_GetLayoutConstantOriginal(kLayoutTabAlertIndicatorCaptureIconWidth);

  int alertIcon = g_GetLayoutConstantOriginal(kLayoutTabAlertIndicatorIconWidth);

  int closeButton = g_GetLayoutConstantOriginal(kLayoutTabCloseButtonSize);

  int tabHeight = g_GetLayoutConstantOriginal(kLayoutTabHeight);

  int tabStripHeight = g_GetLayoutConstantOriginal(kLayoutTabStripHeight);

  int tabStripPadding = g_GetLayoutConstantOriginal(kLayoutTabStripPadding);

  int separatorHeight = g_GetLayoutConstantOriginal(kLayoutTabSeparatorHeight);

  int preTitle = g_GetLayoutConstantOriginal(kLayoutTabPreTitlePadding);

  bool valid = (afterTitle == 4 || afterTitle == 8) && captureIcon == 16 && (alertIcon == 12 || alertIcon == 16) &&
               (closeButton == 14 || closeButton == 16 || closeButton == 24) && tabHeight == 35 &&
               tabStripHeight == 41 && tabStripPadding == 6 && (separatorHeight == 20 || separatorHeight == 24) &&
               preTitle == 8;

  int newState = valid ? 1 : -1;

  int expected = 0;

  if (g_tabLayoutCompatibility.compare_exchange_strong(expected, newState, std::memory_order_release,
                                                       std::memory_order_relaxed)) {
    if (valid) {
      Wh_Log(
          L"Tab layout constants validated: "
          L"afterTitle=%d capture=%d alert=%d close=%d "
          L"height=%d stripHeight=%d stripPadding=%d separator=%d preTitle=%d",
          afterTitle, captureIcon, alertIcon, closeButton, tabHeight, tabStripHeight, tabStripPadding, separatorHeight,
          preTitle);
    } else {
      Wh_Log(
          L"WARNING: Tab layout constants don't match expected Chromium "
          L"layout; tab layout tweaks disabled. "
          L"Values: afterTitle=%d capture=%d alert=%d close=%d "
          L"height=%d stripHeight=%d stripPadding=%d separator=%d preTitle=%d",
          afterTitle, captureIcon, alertIcon, closeButton, tabHeight, tabStripHeight, tabStripPadding, separatorHeight,
          preTitle);
    }
  }

  return g_tabLayoutCompatibility.load(std::memory_order_acquire) > 0;
}

static int GetLayoutConstantHook(int constant) {
  int originalValue = g_GetLayoutConstantOriginal(constant);

  if (constant == kLayoutTabPreTitlePadding) {
    int configuredPadding = g_tabPreTitlePadding.load(std::memory_order_relaxed);

    if (configuredPadding != kChromeDefaultTabPreTitlePadding && ValidateTabLayoutConstants()) {
      return configuredPadding;
    }

    return originalValue;
  }

  if (!g_tabCloseHooksReady.load(std::memory_order_relaxed) ||
      !g_tabCloseButtonsHidden.load(std::memory_order_relaxed)) {
    return originalValue;
  }

  if (constant != kLayoutTabAfterTitlePadding && constant != kLayoutTabCloseButtonSize) {
    return originalValue;
  }

  if (!ValidateTabLayoutConstants()) return originalValue;

  return 0;
}

static void ViewSetVisibleHook(void* self, bool visible) {
  if (visible && g_tabCloseHooksReady.load(std::memory_order_relaxed) &&
      g_tabCloseButtonsHidden.load(std::memory_order_relaxed) && ValidateTabLayoutConstants()) {
    bool isTabCloseButton = false;

    {
      std::lock_guard<std::mutex> lock(g_tabObjectsMutex);

      isTabCloseButton = g_tabCloseButtons.find(self) != g_tabCloseButtons.end();
    }

    if (isTabCloseButton) visible = false;
  }

  g_ViewSetVisibleOriginal(self, visible);
}

// -----------------------------------------------------------------------------
// Extension toolbar
// -----------------------------------------------------------------------------

static void ToolbarActionViewCtorHook(void* self, void* viewModel, void* delegate) {
  g_ToolbarActionViewCtorOriginal(self, viewModel, delegate);

  if (!g_extensionTrackingReady.load(std::memory_order_relaxed)) return;

  std::lock_guard<std::mutex> lock(g_extensionViewsMutex);

  g_extensionViews[self] = GetCurrentThreadId();
}

static GfxSizeOpaque* ToolbarActionViewCalculatePreferredSizeHook(const void* self, GfxSizeOpaque* result,
                                                                  const void* availableSize) {
  GfxSizeOpaque* returned = g_ToolbarActionViewCalculatePreferredSizeOriginal(self, result, availableSize);

  if (!result) return returned;

  bool normalDesktopButton =
      result->width == kChromeDefaultExtensionButtonWidth && result->height == kChromeDefaultExtensionButtonWidth;

  if (normalDesktopButton) {
    int configuredWidth = g_extensionButtonWidth.load(std::memory_order_relaxed);

    if (configuredWidth < kChromeDefaultExtensionButtonWidth) {
      result->width = configuredWidth;
    }
  }

  return returned;
}

static void* ToolbarActionViewDeletingDtorHook(void* self, unsigned int flags) {
  {
    std::lock_guard<std::mutex> lock(g_extensionViewsMutex);

    g_extensionViews.erase(self);
  }

  return g_ToolbarActionViewDeletingDtorOriginal(self, flags);
}

// Track ExtensionsToolbarDesktop itself so that a settings update can
// propagate the new preferred width to ToolbarView.

static void ExtensionsToolbarDesktopCtorHook(void* self, void* browser, int displayMode) {
  g_ExtensionsToolbarDesktopCtorOriginal(self, browser, displayMode);

  if (!g_extensionContainerTrackingReady.load(std::memory_order_relaxed)) {
    return;
  }

  std::lock_guard<std::mutex> lock(g_extensionViewsMutex);

  g_extensionContainers[self] = GetCurrentThreadId();
}

static void* ExtensionsToolbarDesktopDeletingDtorHook(void* self, unsigned int flags) {
  {
    std::lock_guard<std::mutex> lock(g_extensionViewsMutex);

    g_extensionContainers.erase(self);
  }

  return g_ExtensionsToolbarDesktopDeletingDtorOriginal(self, flags);
}

// -----------------------------------------------------------------------------
// Run code on Chrome UI thread
// -----------------------------------------------------------------------------

using RunFromWindowThreadProc = void(WINAPI*)(void* parameter);

static UINT GetRunFromWindowThreadMessage() {
  static const UINT message = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

  return message;
}

static bool RunFromWindowThread(HWND hwnd, RunFromWindowThreadProc proc, void* parameter) {
  DWORD threadId = GetWindowThreadProcessId(hwnd, nullptr);

  if (!threadId) return false;

  if (threadId == GetCurrentThreadId()) {
    proc(parameter);
    return true;
  }

  struct Param {
    RunFromWindowThreadProc proc;
    void* parameter;
  };

  HHOOK hook = SetWindowsHookExW(
      WH_CALLWNDPROC,
      [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
        if (code == HC_ACTION) {
          const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);

          if (cwp->message == GetRunFromWindowThreadMessage()) {
            Param* param = reinterpret_cast<Param*>(cwp->lParam);

            param->proc(param->parameter);
          }
        }

        return CallNextHookEx(nullptr, code, wParam, lParam);
      },
      nullptr, threadId);

  if (!hook) return false;

  Param param{proc, parameter};

  SendMessageW(hwnd, GetRunFromWindowThreadMessage(), 0, reinterpret_cast<LPARAM>(&param));

  UnhookWindowsHookEx(hook);

  return true;
}

// -----------------------------------------------------------------------------
// Find Chrome window for UI thread
// -----------------------------------------------------------------------------

static HWND FindWindowForThread(DWORD threadId) {
  struct Context {
    HWND first = nullptr;
    HWND chrome = nullptr;
  } context;

  EnumThreadWindows(
      threadId,
      [](HWND hwnd, LPARAM lParam) -> BOOL {
        Context* context = reinterpret_cast<Context*>(lParam);

        if (!context->first) context->first = hwnd;

        wchar_t className[128] = {};

        if (GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
          if (wcsncmp(className, kChromeWidgetWindowClassPrefix,
                      ARRAYSIZE(kChromeWidgetWindowClassPrefix) - 1) == 0) {
            context->chrome = hwnd;
            return FALSE;
          }
        }

        return TRUE;
      },
      reinterpret_cast<LPARAM>(&context));

  return context.chrome ? context.chrome : context.first;
}

// -----------------------------------------------------------------------------
// Close open menus on unload
// -----------------------------------------------------------------------------

static void WINAPI CancelActiveMenuOnCurrentThread(void*) {
  void* controller = g_MenuControllerGetActiveInstance();
  if (!controller) return;
  g_MenuControllerCancel(controller, kMenuControllerExitAll);
  Wh_Log(L"Closed an open Chrome menu on UI thread %lu", GetCurrentThreadId());
}

// Once the hooks are removed, clicking one of this mod's entries in a menu that
// is still open would send Chrome a command ID it doesn't know. Close any open
// menu first, on the UI thread that runs it.
static void CloseActiveChromeMenus() {
  if (!g_MenuControllerGetActiveInstance || !g_MenuControllerCancel) return;

  std::vector<std::pair<DWORD, HWND>> threads;
  EnumWindows(
      [](HWND hwnd, LPARAM lParam) -> BOOL {
        auto* threads = reinterpret_cast<std::vector<std::pair<DWORD, HWND>>*>(lParam);
        DWORD processId = 0;
        const DWORD threadId = GetWindowThreadProcessId(hwnd, &processId);
        if (processId != GetCurrentProcessId()) return TRUE;

        wchar_t className[128] = {};
        if (!GetClassNameW(hwnd, className, ARRAYSIZE(className)) ||
            wcsncmp(className, kChromeWidgetWindowClassPrefix,
                    ARRAYSIZE(kChromeWidgetWindowClassPrefix) - 1) != 0) {
          return TRUE;
        }

        const bool known = std::any_of(threads->begin(), threads->end(),
                                       [threadId](const auto& entry) { return entry.first == threadId; });
        if (!known) threads->push_back({threadId, hwnd});
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&threads));

  for (const auto& [threadId, hwnd] : threads) {
    RunFromWindowThread(hwnd, CancelActiveMenuOnCurrentThread, nullptr);
  }
}

// -----------------------------------------------------------------------------
// Live tab update
// -----------------------------------------------------------------------------

struct TabApplyParams {
  bool teardown;
};

static void WINAPI ApplyTabTweaksOnCurrentThread(void* parameter) {
  const auto* params = static_cast<const TabApplyParams*>(parameter);
  bool teardown = params && params->teardown;
  DWORD threadId = GetCurrentThreadId();

  if (!teardown) {
    std::vector<std::pair<void*, const FontListOpaque*>> titles;
    std::vector<void*> closeButtons;

    {
      std::lock_guard<std::mutex> lock(g_tabObjectsMutex);

      for (const auto& [title, info] : g_tabTitles) {
        if (info.threadId == threadId) {
          titles.push_back({title, GetOwnedFontList(info.originalFontStorage)});
        }
      }

      for (const auto& [closeButton, closeButtonThreadId] : g_tabCloseButtons) {
        if (closeButtonThreadId == threadId) {
          closeButtons.push_back(closeButton);
        }
      }
    }

    int targetSize = g_tabFontSize.load(std::memory_order_relaxed);

    for (const auto& [title, originalFont] : titles) {
      if (g_tabFontHooksReady.load(std::memory_order_relaxed)) {
        SetLabelFontForTargetSize(title, originalFont, targetSize, L"Tab title");
      }

      if (g_ViewInvalidateLayout) {
        g_ViewInvalidateLayout(title, false);
      }
    }

    // A close-button-only function set still needs a live relayout path even if
    // TabTitle tracking isn't available. InvalidateLayout propagates to parents.
    if (g_ViewInvalidateLayout) {
      for (void* closeButton : closeButtons) {
        g_ViewInvalidateLayout(closeButton, false);
      }
    }

    return;
  }

  struct TeardownEntry {
    void* title;
    std::unique_ptr<OpaqueObjectStorage> originalFontStorage;
  };

  std::vector<TeardownEntry> titles;
  std::vector<void*> closeButtons;

  {
    std::lock_guard<std::mutex> lock(g_tabObjectsMutex);

    for (auto it = g_tabTitles.begin(); it != g_tabTitles.end();) {
      if (it->second.threadId == threadId) {
        titles.push_back({it->first, std::move(it->second.originalFontStorage)});
        it = g_tabTitles.erase(it);
      } else {
        ++it;
      }
    }

    for (auto it = g_tabCloseButtons.begin(); it != g_tabCloseButtons.end();) {
      if (it->second == threadId) {
        closeButtons.push_back(it->first);
        it = g_tabCloseButtons.erase(it);
      } else {
        ++it;
      }
    }
  }

  for (auto& entry : titles) {
    const FontListOpaque* originalFont = GetOwnedFontList(entry.originalFontStorage);

    // Teardown already knows these objects were tracked while the required
    // functions were available. Don't depend on runtime ready flags that a
    // resolver/abandon path can clear independently.
    if (originalFont && g_LabelSetFontList) {
      g_LabelSetFontList(entry.title, originalFont);
    }

    if (g_ViewInvalidateLayout) {
      g_ViewInvalidateLayout(entry.title, false);
    }

    DestroyOwnedFontListStorage(std::move(entry.originalFontStorage),
                                L"Tab title original FontList");
  }

  if (g_ViewInvalidateLayout) {
    for (void* closeButton : closeButtons) {
      g_ViewInvalidateLayout(closeButton, false);
    }
  }

  Wh_Log(L"Restored/released %llu tab title fonts and invalidated %llu close buttons on UI thread %lu",
         static_cast<unsigned long long>(titles.size()),
         static_cast<unsigned long long>(closeButtons.size()), threadId);
}

static void ApplyTweaksToExistingTabs(bool teardown = false) {
  std::vector<DWORD> threadIds;

  {
    std::lock_guard<std::mutex> lock(g_tabObjectsMutex);

    for (const auto& [title, info] : g_tabTitles) {
      threadIds.push_back(info.threadId);
    }

    for (const auto& [closeButton, threadId] : g_tabCloseButtons) {
      threadIds.push_back(threadId);
    }
  }

  std::sort(threadIds.begin(), threadIds.end());

  threadIds.erase(std::unique(threadIds.begin(), threadIds.end()), threadIds.end());

  TabApplyParams params{teardown};

  for (DWORD threadId : threadIds) {
    HWND hwnd = FindWindowForThread(threadId);

    if (!hwnd) {
      Wh_Log(L"Tab %ls: no window found for UI thread %lu",
             teardown ? L"teardown" : L"live update", threadId);
      continue;
    }

    if (!RunFromWindowThread(hwnd, ApplyTabTweaksOnCurrentThread, &params)) {
      Wh_Log(L"Tab %ls: failed to dispatch to UI thread %lu",
             teardown ? L"teardown" : L"live update", threadId);
    }
  }
}

// -----------------------------------------------------------------------------
// Live extension update
// -----------------------------------------------------------------------------

static void WINAPI ApplyExtensionWidthOnCurrentThread(void*) {
  DWORD threadId = GetCurrentThreadId();

  std::vector<void*> views;
  std::vector<void*> containers;

  {
    std::lock_guard<std::mutex> lock(g_extensionViewsMutex);

    for (const auto& [view, viewThreadId] : g_extensionViews) {
      if (viewThreadId == threadId) {
        views.push_back(view);
      }
    }

    for (const auto& [container, containerThreadId] : g_extensionContainers) {
      if (containerThreadId == threadId) {
        containers.push_back(container);
      }
    }
  }

  // Rebuild icon/badge image if this function is available,
  // then tell each action view that its preferred size changed.
  for (void* view : views) {
    if (g_ToolbarActionViewUpdateState) {
      g_ToolbarActionViewUpdateState(view);
    }

    if (g_ViewPreferredSizeChanged) {
      g_ViewPreferredSizeChanged(view);
    }
  }

  // Propagate the container's new preferred width to ToolbarView.
  for (void* container : containers) {
    if (g_ViewPreferredSizeChanged) {
      g_ViewPreferredSizeChanged(container);
    }
  }

  Wh_Log(L"Updated %llu extension buttons and %llu containers on UI thread %lu",
         static_cast<unsigned long long>(views.size()), static_cast<unsigned long long>(containers.size()), threadId);
}

static void ApplyWidthToExistingExtensionButtons() {
  if (!g_extensionTrackingReady.load(std::memory_order_relaxed) &&
      !g_extensionContainerTrackingReady.load(std::memory_order_relaxed)) {
    return;
  }

  std::vector<DWORD> threadIds;

  {
    std::lock_guard<std::mutex> lock(g_extensionViewsMutex);

    for (const auto& [view, threadId] : g_extensionViews) {
      threadIds.push_back(threadId);
    }

    for (const auto& [container, threadId] : g_extensionContainers) {
      threadIds.push_back(threadId);
    }
  }

  std::sort(threadIds.begin(), threadIds.end());

  threadIds.erase(std::unique(threadIds.begin(), threadIds.end()), threadIds.end());

  for (DWORD threadId : threadIds) {
    HWND hwnd = FindWindowForThread(threadId);

    if (hwnd) {
      RunFromWindowThread(hwnd, ApplyExtensionWidthOnCurrentThread, nullptr);
    }
  }
}

// -----------------------------------------------------------------------------
// Chrome hooks
// -----------------------------------------------------------------------------

static bool InstallChromeHooks(HMODULE chromeDll) {
  wchar_t path[32768] = {};

  if (GetModuleFileNameW(chromeDll, path, ARRAYSIZE(path))) {
    Wh_Log(L"Preparing Chrome hooks for: %ls", path);
  }

  // Every hook is optional: a function missing from a future Chrome build
  // disables only the feature that needs it.
  //
  // Functions with parameters are matched by their decorated name only, so a
  // signature change leaves the feature unavailable instead of hooking it with
  // the wrong prototype. A few parameterless methods and destructors have no
  // public symbol in chrome.dll.pdb, only a private function record named
  // without a signature; those are matched by that name.
  WindhawkUtils::SYMBOL_HOOK chromeDllHooks[] = {

      // -----------------------------------------------------------------------
      // Tab title font
      // -----------------------------------------------------------------------

      {{LR"(?GetFont@TypographyProvider@views@@QEBAAEBVFontList@gfx@@HH@Z)"},
       &g_TypographyGetFontOriginal,
       TypographyGetFontHook,
       true},

      {{LR"(?SetFontList@Label@views@@UEAAXAEBVFontList@gfx@@@Z)"}, &g_LabelSetFontList, nullptr, true},

      // -----------------------------------------------------------------------
      // Context Menus
      // -----------------------------------------------------------------------

      // Menu scope. Without these, every menu counts as "other".

      {{LR"(?Run@MenuController@views@@QEAAXPEAVWidget@2@PEAVMenuButtonController@2@PEAVMenuItemView@2@AEBVRect@gfx@@W4MenuAnchorPosition@2@W4MenuSourceType@mojom@ui@@W4MenuType@12@_NPEAVWindow@aura@@@Z)"},
       &g_MenuControllerRunOriginal, MenuControllerRunHook, true},

      // Used on unload to close a menu that still shows this mod's entries.
      {{LR"(?GetActiveInstance@MenuController@views@@SAPEAV12@XZ)"},
       &g_MenuControllerGetActiveInstance, nullptr, true},

      {{LR"(?Cancel@MenuController@views@@QEAAXW4ExitType@12@@Z)"},
       &g_MenuControllerCancel, nullptr, true},

      {{LR"(?RunMenuAt@ToolkitDelegateViews@@QEAAXPEAVWidget@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_ToolkitDelegateRunMenuAtOriginal, ToolkitDelegateRunMenuAtHook, true},

      {{LR"(??0AppMenu@@QEAA@PEAVBrowser@@PEAVMenuModel@ui@@HV?$RepeatingCallback@$$A6AXXZ@base@@@Z)"},
       &g_AppMenuCtorOriginal, AppMenuCtorHook, true},

      {{LR"(?RunMenu@AppMenu@@QEAAXPEAVMenuButtonController@views@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_AppMenuRunMenuButtonOriginal, AppMenuRunMenuButtonHook, true},

      {{LR"(?RunMenu@AppMenu@@QEAAXPEAVWidget@views@@AEBVRect@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_AppMenuRunMenuWidgetOriginal, AppMenuRunMenuWidgetHook, true},

      {{LR"(?ShowContextMenuForTab@BrowserTabStripController@@UEAAXPEAVTab@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_ShowContextMenuForTabOriginal, ShowContextMenuForTabHook, true},

      {{LR"(?ShowContextMenuForViewImpl@TabContextMenuController@TabStrip@@UEAAXPEAVView@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_TabStripContextMenuOriginal, TabStripContextMenuHook, true},

      {{LR"(?ShowContextMenuForViewImpl@TabView@@EEAAXPEAVView@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_TabViewContextMenuOriginal, TabViewContextMenuHook, true},

      {{LR"(?ShowContextMenuForViewImpl@TabGroupHeader@@UEAAXPEAVView@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_TabGroupHeaderContextMenuOriginal, TabGroupHeaderContextMenuHook, true},

      {{LR"(?ShowContextMenuForViewImpl@TabGroupHeaderView@@UEAAXPEAVView@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_TabGroupHeaderViewContextMenuOriginal, TabGroupHeaderViewContextMenuHook, true},

      {{LR"(?ShowContextMenuForViewImpl@TabStripComboButton@@UEAAXPEAVView@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_TabStripComboButtonContextMenuOriginal, TabStripComboButtonContextMenuHook, true},

      {{LR"(?ShowContextMenuForViewImpl@BookmarkBarView@@UEAAXPEAVView@views@@AEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_BookmarkBarContextMenuOriginal, BookmarkBarContextMenuHook, true},

      // Chrome 153 takes BrowserWindowInterface*, earlier builds Browser*; both
      // are a single pointer, so the prototype is the same.
      {{LR"(??0BookmarkContextMenu@@QEAA@PEAVWidget@views@@PEAVBrowserWindowInterface@@PEAVProfile@@W4BookmarkLaunchLocation@@AEBV?$vector@V?$raw_ptr@$$CBVBookmarkNode@bookmarks@@$00@base@@V?$allocator@V?$raw_ptr@$$CBVBookmarkNode@bookmarks@@$00@base@@@__Cr@std@@@__Cr@std@@_N5@Z)",
        LR"(??0BookmarkContextMenu@@QEAA@PEAVWidget@views@@PEAVBrowser@@PEAVProfile@@W4BookmarkLaunchLocation@@AEBV?$vector@V?$raw_ptr@$$CBVBookmarkNode@bookmarks@@$00@base@@V?$allocator@V?$raw_ptr@$$CBVBookmarkNode@bookmarks@@$00@base@@@__Cr@std@@@__Cr@std@@_N5@Z)"},
       &g_BookmarkContextMenuCtorOriginal, BookmarkContextMenuCtorHook, true},

      {{LR"(?RunMenuAt@BookmarkContextMenu@@QEAAXAEBVPoint@gfx@@W4MenuSourceType@mojom@ui@@@Z)"},
       &g_BookmarkContextMenuRunMenuAtOriginal, BookmarkContextMenuRunMenuAtHook, true},

      {{LR"(??0BookmarkMenuController@@QEAA@PEAVBrowserWindowInterface@@PEAVWidget@views@@AEBUBookmarkParentFolder@@_K_N@Z)",
        LR"(??0BookmarkMenuController@@QEAA@PEAVBrowser@@PEAVWidget@views@@AEBUBookmarkParentFolder@@_K_N@Z)"},
       &g_BookmarkMenuControllerCtorOriginal, BookmarkMenuControllerCtorHook, true},

      {{LR"(?RunMenuAt@BookmarkMenuController@@QEAAXPEAVBookmarkBarView@@@Z)"},
       &g_BookmarkMenuControllerRunMenuAtOriginal, BookmarkMenuControllerRunMenuAtHook, true},

      // Page context menu: hiding, custom items and grouping.

      {{LR"(?IsCommandIdVisible@RenderViewContextMenu@@UEBA_NH@Z)"},
       &g_ContextMenuIsCommandIdVisibleOriginal,
       ContextMenuIsCommandIdVisibleHook,
       true},

      {{LR"(?IsCommandIdEnabled@RenderViewContextMenu@@UEBA_NH@Z)"},
       &g_ContextMenuIsCommandIdEnabledOriginal,
       ContextMenuIsCommandIdEnabledHook,
       true},

      {{LR"(?IsCommandIdChecked@RenderViewContextMenu@@UEBA_NH@Z)"},
       &g_ContextMenuIsCommandIdCheckedOriginal,
       ContextMenuIsCommandIdCheckedHook,
       true},

      // The access specifier has changed between releases; the mangled
      // signature is otherwise identical.
      {{LR"(?Init@ToolkitDelegateViews@@MEAAXPEAVSimpleMenuModel@ui@@@Z)",
        LR"(?Init@ToolkitDelegateViews@@UEAAXPEAVSimpleMenuModel@ui@@@Z)"},
       &g_ToolkitDelegateInitOriginal,
       ToolkitDelegateInitHook,
       true},

      {{LR"(?ExecuteCommand@RenderViewContextMenu@@UEAAXHH@Z)"},
       &g_ContextMenuExecuteCommandOriginal,
       ContextMenuExecuteCommandHook,
       true},

      {{LR"(?AddItem@SimpleMenuModel@ui@@QEAAXHAEBV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@@Z)"},
       &g_SimpleMenuModelAddItem, nullptr, true},

      {{LR"(?AddSeparator@SimpleMenuModel@ui@@QEAAXW4MenuSeparatorType@2@@Z)"},
       &g_SimpleMenuModelAddSeparator, nullptr, true},

      {{LR"(?InsertItemAt@SimpleMenuModel@ui@@QEAAX_KHAEBV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@@Z)"},
       &g_SimpleMenuModelInsertItemAt, nullptr, true},

      {{LR"(?InsertSeparatorAt@SimpleMenuModel@ui@@QEAAX_KW4MenuSeparatorType@2@@Z)"},
       &g_SimpleMenuModelInsertSeparatorAt, nullptr, true},

      {{LR"(?GetItemCount@SimpleMenuModel@ui@@UEBA_KXZ)"},
       &g_SimpleMenuModelGetItemCount, nullptr, true},

      {{LR"(?GetTypeAt@SimpleMenuModel@ui@@UEBA?AW4ItemType@MenuModel@2@_K@Z)"},
       &g_SimpleMenuModelGetTypeAt, nullptr, true},

      {{LR"(?IsVisibleAt@SimpleMenuModel@ui@@UEBA_N_K@Z)"},
       &g_SimpleMenuModelIsVisibleAt, SimpleMenuModelIsVisibleAtHook, true},

      {{LR"(?GetLabelAt@SimpleMenuModel@ui@@UEBA?AV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@_K@Z)"},
       &g_SimpleMenuModelGetLabelAt, nullptr, true},

      {{LR"(?GetSubmenuModelAt@SimpleMenuModel@ui@@UEBAPEAVMenuModel@2@_K@Z)"},
       &g_SimpleMenuModelGetSubmenuModelAtOriginal, SimpleMenuModelGetSubmenuModelAtHook, true},

      // Frees the heap buffer of a std::u16string that Chrome returned by
      // value, the same way Chrome's inlined string destructor does.
      {{LR"(??3@YAXPEAX@Z)"}, &g_ChromeOperatorDelete, nullptr, true},

      // Native extension grouping. Unsupported Chrome builds retain their
      // normal extension menus instead of losing commands.
      {{LR"(??0RenderViewContextMenu@@QEAA@AEAVRenderFrameHost@content@@AEBUContextMenuParams@2@_N2@Z)"},
       &g_PageContextMenuCtorOriginal, PageContextMenuCtorHook, true},

      // The {title} placeholder: the page title of the right-clicked frame.
      {{LR"(?FromRenderFrameHost@WebContents@content@@SAPEAV12@PEAVRenderFrameHost@2@@Z)"},
       &g_WebContentsFromRenderFrameHost, nullptr, true},

      {{LR"(?GetTitle@WebContentsImpl@content@@UEAAAEBV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@XZ)"},
       &g_WebContentsGetTitle, nullptr, true},

      // Confirms on every page menu that the ContextMenuParams offsets still
      // hold, by comparing the page address read there with this one.
      {{LR"(?GetLastCommittedURL@WebContentsImpl@content@@UEBAAEBVGURL@@XZ)"},
       &g_WebContentsGetLastCommittedUrl, nullptr, true},

      {{LR"(??0ContextMenuMatcher@extensions@@QEAA@PEAVBrowserContext@content@@PEAVDelegate@SimpleMenuModel@ui@@PEAV56@V?$RepeatingCallback@$$A6A_NPEBVMenuItem@extensions@@@Z@base@@@Z)"},
       &g_ExtensionMatcherCtorOriginal, ExtensionMatcherCtorHook, true},

      {{LR"(??1ContextMenuMatcher@extensions@@QEAA@XZ)"},
       &g_ExtensionMatcherDtorOriginal, ExtensionMatcherDtorHook, true},

      {{LR"(??0SimpleMenuModel@ui@@QEAA@PEAVDelegate@01@@Z)"},
       &g_SimpleMenuModelCtor, SimpleMenuModelCtorHook, true},

      {{LR"(??1SimpleMenuModel@ui@@UEAA@XZ)"},
       &g_SimpleMenuModelDtor, SimpleMenuModelDtorHook, true},

      {{LR"(?AddMenuItemFromModelAt@MenuModelAdapter@views@@SAPEAVMenuItemView@2@PEAVMenuModel@ui@@_KPEAV32@1H@Z)"},
       &g_AddMenuItemFromModelAtOriginal, AddMenuItemFromModelAtHook, true},

      {{LR"(??1MenuItemView@views@@UEAA@XZ)"},
       &g_MenuItemViewDtorOriginal, MenuItemViewDtorHook, true},

      {{LR"(?InsertSubMenuAt@SimpleMenuModel@ui@@QEAAX_KHAEBV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@PEAVMenuModel@2@@Z)"},
       &g_SimpleMenuModelInsertSubMenuAt, nullptr, true},

      // std::u16string base::WideToUTF16(std::wstring_view). The trailing
      // scope of the parameter is a back-reference whose index depends on how
      // the return type was mangled, so list the plausible encodings.
      {{LR"(?WideToUTF16@base@@YA?AV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@V?$basic_string_view@_WU?$char_traits@_W@__Cr@std@@@34@@Z)",
        LR"(?WideToUTF16@base@@YA?AV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@V?$basic_string_view@_WU?$char_traits@_W@__Cr@std@@@45@@Z)",
        LR"(?WideToUTF16@base@@YA?AV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@V?$basic_string_view@_WU?$char_traits@_W@__Cr@std@@@__Cr@std@@@Z)"},
       &g_WideToUTF16, nullptr, true},

      // Menu appearance.

      {{LR"(?SetIcon@MenuItemView@views@@QEAAXAEBVImageModel@ui@@@Z)"},
       &g_MenuItemSetIconOriginal, MenuItemSetIconHook, true},

      {{LR"(??0ImageModel@ui@@QEAA@XZ)"}, &g_EmptyImageModelCtor, nullptr, true},
      {{LR"(??1ImageModel@ui@@QEAA@XZ)"}, &g_EmptyImageModelDtor, nullptr, true},

      {{LR"(?ShouldShowAcceleratorText@MenuConfig@views@@QEBA_NPEBVMenuItemView@2@PEAV?$basic_string@_SU?$char_traits@_S@__Cr@std@@V?$allocator@_S@23@@__Cr@std@@@Z)"},
       &g_MenuShouldShowAcceleratorTextOriginal, MenuShouldShowAcceleratorTextHook, true},

      // Parameterless const getters without a public symbol.
      {{L"views::MenuItemView::GetFontList"},
       &g_MenuItemGetFontListOriginal,
       MenuItemGetFontListHook,
       true},

      {{L"views::MenuItemView::GetVerticalMargin"},
       &g_MenuItemGetVerticalMarginOriginal,
       MenuItemGetVerticalMarginHook,
       true},

      {{LR"(?PaintMenuItemBackground@NativeTheme@ui@@MEBAXPEAVPaintCanvas@cc@@PEBVColorProvider@2@W4State@12@AEBVRect@gfx@@AEBUMenuItemExtraParams@12@@Z)"},
       &g_PaintMenuItemBackgroundOriginal,
       PaintMenuItemBackgroundHook,
       true},

      {{LR"(?GetColor@ColorProvider@ui@@QEBAIH@Z)"},
       &g_ColorProviderGetColorOriginal,
       ColorProviderGetColorHook,
       true},

      // Anti-aliased rounded menu item backgrounds; see
      // DrawMenuItemBackgroundAntiAliased. Menus normally paint through a
      // recording canvas; the Skia canvas covers direct raster paints.
      {{LR"(?drawRoundRect@RecordPaintCanvas@cc@@UEAAXAEBUSkRect@@MMAEBVPaintFlags@2@@Z)"},
       &g_RecordCanvasDrawRoundRectOriginal, RecordCanvasDrawRoundRectHook, true},

      {{LR"(?drawRoundRect@SkiaPaintCanvas@cc@@UEAAXAEBUSkRect@@MMAEBVPaintFlags@2@@Z)"},
       &g_SkiaCanvasDrawRoundRectOriginal, SkiaCanvasDrawRoundRectHook, true},

      {{LR"(?drawRRect@RecordPaintCanvas@cc@@UEAAXAEBVSkRRect@@AEBVPaintFlags@2@@Z)"},
       &g_RecordCanvasDrawRRectOriginal, RecordCanvasDrawRRectHook, true},

      {{LR"(?drawRRect@SkiaPaintCanvas@cc@@UEAAXAEBVSkRRect@@AEBVPaintFlags@2@@Z)"},
       &g_SkiaCanvasDrawRRectOriginal, SkiaCanvasDrawRRectHook, true},

      // Public virtual in Chrome 153, protected in earlier builds.
      {{LR"(?OnPaintBackground@MenuScrollViewContainer@views@@UEAAXPEAVCanvas@gfx@@@Z)",
        LR"(?OnPaintBackground@MenuScrollViewContainer@views@@MEAAXPEAVCanvas@gfx@@@Z)"},
       &g_MenuContainerPaintBackgroundOriginal,
       MenuContainerPaintBackgroundHook,
       true},

      // Use the exact overload: the other SaveLayerAlpha takes a Rect too.
      {{LR"(?SaveLayerAlpha@Canvas@gfx@@QEAAXE@Z)"},
       &g_CanvasSaveLayerAlpha,
       nullptr,
       true},

      {{LR"(?Restore@Canvas@gfx@@QEAAXXZ)"},
       &g_CanvasRestore,
       nullptr,
       true},

      // Exact two-argument overload; SkColor is a uint32_t.
      {{LR"(?DrawColor@Canvas@gfx@@QEAAXIW4SkBlendMode@@@Z)"},
       &g_CanvasDrawColor,
       nullptr,
       true},

      // Resolve the base implementation directly (not virtual dispatch back
      // into MenuContainerGetInsetsHook) to retain the native bubble frame.
      {{LR"(?GetInsets@View@views@@UEBA?AVInsets@gfx@@XZ)"},
       &g_ViewGetInsets,
       nullptr,
       true},

      {{LR"(?HasBubbleBorder@MenuScrollViewContainer@views@@QEBA_NXZ)"},
       &g_MenuContainerHasBubbleBorder,
       nullptr,
       true},

      {{LR"(?GetLocalBounds@View@views@@QEBA?AVRect@gfx@@XZ)"},
       &g_ViewGetLocalBounds, nullptr, true},
      {{LR"(?OnPaintBorder@View@views@@MEAAXPEAVCanvas@gfx@@@Z)"},
       &g_ViewOnPaintBorderOriginal, ViewOnPaintBorderHook, true},
      // Inlined in optimized builds; the MenuConfig radius is used instead.
      {{LR"(?GetCornerRadius@MenuScrollViewContainer@views@@AEBAHXZ)"},
       &g_MenuContainerGetCornerRadius, nullptr, true},
      {{LR"(?instance@MenuConfig@views@@SAAEBU12@XZ)"},
       &g_MenuConfigInstance, nullptr, true},
      {{LR"(?CornerRadiusForMenu@MenuConfig@views@@QEBAHPEBVMenuController@2@@Z)"},
       &g_MenuConfigCornerRadius, nullptr, true},
      {{LR"(??0RoundRectPainter@views@@QEAA@IH@Z)"},
       &g_RoundRectPainterCtor, nullptr, true},
      {{LR"(?Paint@RoundRectPainter@views@@UEAAXPEAVCanvas@gfx@@AEBVSize@4@@Z)"},
       &g_RoundRectPainterPaint, nullptr, true},
      {{LR"(??1RoundRectPainter@views@@UEAA@XZ)"},
       &g_RoundRectPainterDtor, nullptr, true},
      {{LR"(??_GRoundRectPainter@views@@UEAAPEAXI@Z)"},
       &g_RoundRectPainterDeletingDtor, nullptr, true},
      {{LR"(?Save@Canvas@gfx@@QEAAXXZ)"},
       &g_CanvasSave, nullptr, true},
      {{LR"(?Translate@Canvas@gfx@@QEAAXAEBVVector2d@2@@Z)"},
       &g_CanvasTranslate, nullptr, true},

      {{LR"(?GetInsets@MenuScrollViewContainer@views@@UEBA?AVInsets@gfx@@XZ)"},
       &g_MenuContainerGetInsetsOriginal,
       MenuContainerGetInsetsHook,
       true},

      {{LR"(??0FontList@gfx@@QEAA@AEBV01@@Z)"}, &g_FontListCopyCtor, nullptr, true},

      {{LR"(?GetFontSize@FontList@gfx@@QEBAHXZ)"},
       &g_FontListGetFontSize,
       nullptr,
       true},

      {{LR"(?DeriveWithSizeDelta@FontList@gfx@@QEBA?AV12@H@Z)"},
       &g_FontListDeriveWithSizeDelta,
       nullptr,
       true},

      {{LR"(??1FontList@gfx@@QEAA@XZ)"},
       &g_FontListDtor,
       nullptr,
       true},

      // -----------------------------------------------------------------------
      // Tabs / Views
      // -----------------------------------------------------------------------

      {{LR"(??0TabTitle@@QEAA@XZ)"}, &g_TabTitleCtorOriginal, TabTitleCtorHook, true},

      // Destructors without a public symbol.
      {{L"TabTitle::~TabTitle"}, &g_TabTitleDtorOriginal, TabTitleDtorHook, true},

      {{LR"(??0TabCloseButton@@QEAA@VPressedCallback@Button@views@@V?$RepeatingCallback@$$A6AXPEAVView@views@@AEBVMouseEvent@ui@@@Z@base@@@Z)"},
       &g_TabCloseButtonCtorOriginal,
       TabCloseButtonCtorHook,
       true},

      {{L"TabCloseButton::~TabCloseButton"},
       &g_TabCloseButtonDtorOriginal,
       TabCloseButtonDtorHook,
       true},

      // Virtual in Chrome 153, non-virtual in earlier builds.
      {{LR"(?SetVisible@View@views@@UEAAX_N@Z)", LR"(?SetVisible@View@views@@QEAAX_N@Z)"},
       &g_ViewSetVisibleOriginal,
       ViewSetVisibleHook,
       true},

      {{LR"(?InvalidateLayout@View@views@@QEAAX_N@Z)"},
       &g_ViewInvalidateLayout,
       nullptr,
       true},

      // Protected in Chrome 153, public in earlier builds.
      {{LR"(?PreferredSizeChanged@View@views@@MEAAXXZ)", LR"(?PreferredSizeChanged@View@views@@UEAAXXZ)"},
       &g_ViewPreferredSizeChanged,
       nullptr,
       true},

      {{LR"(?GetLayoutConstant@@YAHW4LayoutConstant@@@Z)"},
       &g_GetLayoutConstantOriginal,
       GetLayoutConstantHook,
       true},

      // -----------------------------------------------------------------------
      // Extension toolbar
      // -----------------------------------------------------------------------

      {{LR"(??0ToolbarActionView@@QEAA@PEAVToolbarActionViewModel@@PEAVDelegate@0@@Z)"},
       &g_ToolbarActionViewCtorOriginal,
       ToolbarActionViewCtorHook,
       true},

      {{LR"(?CalculatePreferredSize@ToolbarActionView@@EEBA?AVSize@gfx@@AEBVSizeBounds@views@@@Z)"},
       &g_ToolbarActionViewCalculatePreferredSizeOriginal,
       ToolbarActionViewCalculatePreferredSizeHook,
       true},

      {{LR"(??_GToolbarActionView@@UEAAPEAXI@Z)"},
       &g_ToolbarActionViewDeletingDtorOriginal,
       ToolbarActionViewDeletingDtorHook,
       true},

      {{LR"(?UpdateState@ToolbarActionView@@QEAAXXZ)"},
       &g_ToolbarActionViewUpdateState,
       nullptr,
       true},

      {{LR"(??0ExtensionsToolbarDesktop@@QEAA@PEAVBrowserWindowInterface@@W4DisplayMode@0@@Z)",
        LR"(??0ExtensionsToolbarDesktop@@QEAA@PEAVBrowser@@W4DisplayMode@0@@Z)"},
       &g_ExtensionsToolbarDesktopCtorOriginal,
       ExtensionsToolbarDesktopCtorHook,
       true},

      {{LR"(??_GExtensionsToolbarDesktop@@UEAAPEAXI@Z)"},
       &g_ExtensionsToolbarDesktopDeletingDtorOriginal,
       ExtensionsToolbarDesktopDeletingDtorHook,
       true},
  };

  WH_HOOK_SYMBOLS_OPTIONS options = {};
  options.optionsSize = sizeof(options);
  // Windhawk checks its local cache first, then this online cache, then the
  // symbol server. An empty URL skips the online cache, while null would select
  // Windhawk's default one.
  options.onlineCacheUrl = g_useSymbolCache.load() ? kChromeSymbolCacheUrl : L"";
  options.symbolServer = kChromeSymbolServer;
  // chrome.dll.pdb is several GB. Skipping undecoration keeps the one-time
  // pass per Chrome build fast.
  options.noUndecoratedSymbols = TRUE;

  if (!WindhawkUtils::HookSymbols(chromeDll, chromeDllHooks, ARRAYSIZE(chromeDllHooks), &options)) {
    Wh_Log(L"ERROR: Failed to resolve Chrome functions");

    return false;
  }

  ValidateChromeU16StringLayout();

  Wh_Log(L"Menu icon hiding: %ls",
         g_MenuItemSetIconOriginal && g_EmptyImageModelCtor && g_EmptyImageModelDtor
             ? L"ready" : L"unavailable");
  Wh_Log(L"Menu shortcut label hiding: %ls",
         g_MenuShouldShowAcceleratorTextOriginal ? L"ready" : L"unavailable");
  Wh_Log(L"Page context-menu visibility toggles: %ls",
         g_ContextMenuIsCommandIdVisibleOriginal ? L"ready" : L"unavailable");
  g_menuScopeDetectionReady.store(g_MenuControllerRunOriginal != nullptr,
                                  std::memory_order_relaxed);
  Wh_Log(L"Menu scope detection: %ls",
         g_MenuControllerRunOriginal
             ? L"ready"
             : L"unavailable (appearance applies to every menu)");
  Wh_Log(L"Close open menus on unload: %ls",
         g_MenuControllerGetActiveInstance && g_MenuControllerCancel ? L"ready" : L"unavailable");
  Wh_Log(L"Menu scope owners: page=%ls app=%ls tab=%ls bookmarks=%ls",
         g_ToolkitDelegateRunMenuAtOriginal ? L"ready" : L"missing",
         g_AppMenuCtorOriginal ? L"ready" : L"missing",
         g_ShowContextMenuForTabOriginal ? L"ready" : L"missing",
         g_BookmarkContextMenuCtorOriginal ? L"ready" : L"missing");

  const bool customItemsReady =
      g_ToolkitDelegateInitOriginal && g_ContextMenuExecuteCommandOriginal &&
      g_ContextMenuIsCommandIdVisibleOriginal &&
      g_ContextMenuIsCommandIdEnabledOriginal && g_SimpleMenuModelAddItem &&
      g_WideToUTF16;

  g_customMenuItemsReady.store(customItemsReady, std::memory_order_release);

  Wh_Log(L"Custom context menu items: %ls",
         customItemsReady ? L"ready" : L"unavailable");
  Wh_Log(L"Extension grouping: %ls",
         ExtensionGroupingReady() ? L"ready" : L"unavailable (native menus retained)");
  Wh_Log(L"Page menu hiding by label: %ls",
         PageLabelFilteringReady() ? L"ready" : L"unavailable (custom items only)");
  Wh_Log(L"Main page context-menu icon hiding: %ls",
         MainPageMenuIconTrackingReady() && g_MenuItemSetIconOriginal &&
                 g_EmptyImageModelCtor && g_EmptyImageModelDtor
             ? L"ready" : L"unavailable");
  Wh_Log(L"Custom item positioning: %ls; positioned separators: %ls",
         CustomMenuPositioningReady() ? L"ready" : L"unavailable (items append at bottom)",
         g_SimpleMenuModelInsertSeparatorAt ? L"ready" : L"unavailable");
  Wh_Log(L"Custom item functions: toolkitInit=%d execute=%d enabled=%d checked=%d "
         L"addItem=%d separator=%d wideToUtf16=%d",
         !!g_ToolkitDelegateInitOriginal, !!g_ContextMenuExecuteCommandOriginal,
         !!g_ContextMenuIsCommandIdEnabledOriginal,
         !!g_ContextMenuIsCommandIdCheckedOriginal, !!g_SimpleMenuModelAddItem,
         !!g_SimpleMenuModelAddSeparator, !!g_WideToUTF16);

  bool tabFontReady =
      g_TypographyGetFontOriginal && g_TabTitleCtorOriginal && g_TabTitleDtorOriginal &&
      g_LabelSetFontList &&
      g_FontListCopyCtor && g_FontListGetFontSize && g_FontListDeriveWithSizeDelta &&
      g_FontListDtor;

  bool tabCloseReady = g_TabCloseButtonCtorOriginal && g_TabCloseButtonDtorOriginal && g_ViewSetVisibleOriginal &&
                       g_ViewInvalidateLayout && g_GetLayoutConstantOriginal;

  bool extensionWidthReady = g_ToolbarActionViewCalculatePreferredSizeOriginal;

  Wh_Log(L"Menu tweaks: fontList=%ls exactFontSizing=%ls verticalMargin=%ls cornerRadius=%ls",
         g_MenuItemGetFontListOriginal ? L"ready" : L"MISSING",
         g_FontListCopyCtor && g_FontListGetFontSize && g_FontListDeriveWithSizeDelta &&
                 g_FontListDtor
             ? L"ready"
             : L"unavailable",
         g_MenuItemGetVerticalMarginOriginal ? L"ready" : L"MISSING",
         g_PaintMenuItemBackgroundOriginal ? L"ready" : L"MISSING");
  Wh_Log(L"Menu group padding hook: %ls",
         g_MenuContainerGetInsetsOriginal ? L"ready" : L"MISSING");
  Wh_Log(L"Menu top/bottom spacing: frameInsets=%ls bubbleCheck=%ls",
         g_ViewGetInsets ? L"ready" : L"MISSING",
         g_MenuContainerHasBubbleBorder ? L"ready" : L"MISSING");
  Wh_Log(L"Menu background transparency: %ls",
         g_MenuContainerPaintBackgroundOriginal && g_CanvasSaveLayerAlpha && g_CanvasRestore &&
                 g_CanvasDrawColor
             ? L"ready" : L"unavailable");
  Wh_Log(L"Custom menu group border: %ls",
         MenuGroupBorderReady() ? L"ready" : L"unavailable");
  Wh_Log(L"Border functions: borderPaint=%d bounds=%d radius=%d config=%d configRadius=%d bubble=%d "
         L"insets=%d ctor=%d paint=%d dtor=%d deletingDtor=%d save=%d restore=%d translate=%d",
         !!g_ViewOnPaintBorderOriginal, !!g_ViewGetLocalBounds, !!g_MenuContainerGetCornerRadius, !!g_MenuConfigInstance,
         !!g_MenuConfigCornerRadius, !!g_MenuContainerHasBubbleBorder, !!g_ViewGetInsets,
         !!g_RoundRectPainterCtor, !!g_RoundRectPainterPaint, !!g_RoundRectPainterDtor,
         !!g_RoundRectPainterDeletingDtor, !!g_CanvasSave, !!g_CanvasRestore, !!g_CanvasTranslate);
  Wh_Log(L"Menu item background color: %ls",
         g_PaintMenuItemBackgroundOriginal && g_ColorProviderGetColorOriginal
             ? L"ready" : L"unavailable");
  Wh_Log(L"Menu background color: %ls",
         g_MenuContainerPaintBackgroundOriginal && g_CanvasSaveLayerAlpha &&
                 g_CanvasRestore && g_CanvasDrawColor
             ? L"ready" : L"unavailable");

  Wh_Log(
      L"Extension live functions: actionCtor=%ls actionDeletingDtor=%ls "
      L"preferredSizeChanged=%ls",
      g_ToolbarActionViewCtorOriginal ? L"ready" : L"MISSING",
      g_ToolbarActionViewDeletingDtorOriginal ? L"ready" : L"MISSING",
      g_ViewPreferredSizeChanged ? L"ready" : L"MISSING");

  Wh_Log(L"Extension container functions: ctor=%ls deletingDtor=%ls",
         g_ExtensionsToolbarDesktopCtorOriginal ? L"ready" : L"MISSING",
         g_ExtensionsToolbarDesktopDeletingDtorOriginal ? L"ready" : L"MISSING");

  bool extensionTrackingReady = extensionWidthReady && g_ToolbarActionViewCtorOriginal &&
                                g_ToolbarActionViewDeletingDtorOriginal && g_ViewPreferredSizeChanged;

  bool extensionContainerTrackingReady = g_ExtensionsToolbarDesktopCtorOriginal &&
                                         g_ExtensionsToolbarDesktopDeletingDtorOriginal && g_ViewPreferredSizeChanged;

  g_tabFontHooksReady.store(tabFontReady, std::memory_order_release);

  g_tabCloseHooksReady.store(tabCloseReady, std::memory_order_release);

  g_extensionTrackingReady.store(extensionTrackingReady, std::memory_order_release);

  g_extensionContainerTrackingReady.store(extensionContainerTrackingReady, std::memory_order_release);

  Wh_Log(L"Chrome UI addresses resolved successfully");

  Wh_Log(L"Tab title tweak: %ls", tabFontReady ? L"ready" : L"unavailable");

  Wh_Log(L"Tab close/layout tweak: %ls", tabCloseReady ? L"ready" : L"unavailable");

  Wh_Log(L"Extension width tweak: %ls", extensionWidthReady ? L"ready" : L"unavailable");

  Wh_Log(L"Extension width live update: %ls", extensionTrackingReady ? L"ready" : L"unavailable");

  Wh_Log(L"Extension container live propagation: %ls", extensionContainerTrackingReady ? L"ready" : L"unavailable");

  Wh_Log(L"Extension icon live regeneration: %ls", g_ToolbarActionViewUpdateState ? L"ready" : L"unavailable");

  return true;
}

// -----------------------------------------------------------------------------
// Slow setup notifications
// -----------------------------------------------------------------------------

static void UpdateSetupTooltip(NOTIFYICONDATAW& notifyIcon, const wchar_t* text) {
  notifyIcon.uFlags = NIF_TIP | NIF_SHOWTIP;
  wcsncpy_s(notifyIcon.szTip, text, _TRUNCATE);

  if (!Shell_NotifyIconW(NIM_MODIFY, &notifyIcon)) {
    Wh_Log(L"Failed to update setup tooltip: %lu", GetLastError());
  }
}

static void ShowSetupNotification(NOTIFYICONDATAW& notifyIcon,
                                   const wchar_t* title,
                                   const wchar_t* text,
                                   DWORD infoFlags) {
  notifyIcon.uFlags = NIF_INFO;
  notifyIcon.dwInfoFlags = infoFlags | NIIF_NOSOUND;
  wcsncpy_s(notifyIcon.szInfoTitle, title, _TRUNCATE);
  wcsncpy_s(notifyIcon.szInfo, text, _TRUNCATE);

  if (!Shell_NotifyIconW(NIM_MODIFY, &notifyIcon)) {
    Wh_Log(L"Failed to show setup notification: %lu", GetLastError());
  }
}

static DWORD WaitForHandlesWithMessageLoop(const HANDLE* handles, DWORD handleCount,
                                           DWORD timeoutMs = INFINITE) {
  const ULONGLONG startedAt = GetTickCount64();
  for (;;) {
    DWORD remaining = INFINITE;
    if (timeoutMs != INFINITE) {
      const ULONGLONG elapsed = GetTickCount64() - startedAt;
      if (elapsed >= timeoutMs) return WAIT_TIMEOUT;
      remaining = static_cast<DWORD>(timeoutMs - elapsed);
    }

    DWORD waitResult = MsgWaitForMultipleObjectsEx(
        handleCount, handles, remaining, QS_ALLINPUT, MWMO_INPUTAVAILABLE);

    if (waitResult >= WAIT_OBJECT_0 && waitResult < WAIT_OBJECT_0 + handleCount) {
      return waitResult;
    }

    if (waitResult == WAIT_OBJECT_0 + handleCount) {
      MSG message;

      while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) {
          return WAIT_ABANDONED;
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
      }

      continue;
    }

    return waitResult;
  }
}

static DWORD WINAPI SetupNotificationThreadProc(void*) {
  HWND window =
      CreateWindowExW(0, L"STATIC", L"", WS_OVERLAPPED, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr);

  if (!window) {
    Wh_Log(L"Failed to create setup notification window: %lu", GetLastError());
    return 0;
  }

  NOTIFYICONDATAW notifyIcon = {};
  notifyIcon.cbSize = sizeof(notifyIcon);
  notifyIcon.hWnd = window;
  notifyIcon.uID = 1;
  notifyIcon.uFlags = NIF_ICON | NIF_TIP | NIF_SHOWTIP;
  notifyIcon.hIcon = LoadIconW(nullptr, IDI_INFORMATION);
  wcsncpy_s(
      notifyIcon.szTip,
      L"Chrome Context Menu Items: preparing Chrome in the background",
      _TRUNCATE);

  if (!Shell_NotifyIconW(NIM_ADD, &notifyIcon)) {
    Wh_Log(L"Failed to create setup notification icon: %lu", GetLastError());
    DestroyWindow(window);
    return 0;
  }

  notifyIcon.uVersion = NOTIFYICON_VERSION_4;
  Shell_NotifyIconW(NIM_SETVERSION, &notifyIcon);

  // If setup happened to finish immediately after the 5-second
  // timeout, skip the transient "preparing" notification and show only the
  // completion result.
  if (WaitForSingleObject(g_chromePreparationDoneEvent, 0) != WAIT_OBJECT_0) {
    ShowSetupNotification(
        notifyIcon, L"Chrome Context Menu Items",
        L"Chrome is being prepared in the background, you can keep using it.",
        NIIF_INFO);
  }

  HANDLE waitHandles[] = {g_chromePreparationDoneEvent, g_setupNotificationStopEvent};
  DWORD waitResult = WaitForHandlesWithMessageLoop(waitHandles, ARRAYSIZE(waitHandles));

  if (waitResult == WAIT_OBJECT_0) {
    bool success = g_chromePreparationSucceeded.load(std::memory_order_acquire);

    if (success) {
      UpdateSetupTooltip(
          notifyIcon,
          L"Chrome Context Menu Items: ready - restart Chrome to activate the mod");
      ShowSetupNotification(
          notifyIcon, L"Chrome Context Menu Items",
          L"Chrome setup is complete. Restart Chrome to activate the mod.",
          NIIF_INFO);
    } else {
      UpdateSetupTooltip(
          notifyIcon,
          L"Chrome Context Menu Items: setup failed - see the Windhawk mod log");
      ShowSetupNotification(
          notifyIcon, L"Chrome Context Menu Items",
          L"Chrome setup failed. The mod wasn't activated; see the Windhawk mod log.",
          NIIF_ERROR);
    }

    // Leave the result visible for a while, then remove the icon. Keep pumping
    // this top-level window meanwhile, so system broadcasts can't block on an
    // unresponsive notification thread.
    HANDLE stopHandles[] = {g_setupNotificationStopEvent};
    waitResult = WaitForHandlesWithMessageLoop(stopHandles, ARRAYSIZE(stopHandles),
                                               kSetupNotificationLingerMs);

    if (waitResult != WAIT_OBJECT_0 && waitResult != WAIT_ABANDONED &&
        waitResult != WAIT_TIMEOUT) {
      Wh_Log(L"Setup notification stop wait failed: %lu", GetLastError());
    }
  } else if (waitResult != WAIT_OBJECT_0 + 1 && waitResult != WAIT_ABANDONED) {
    Wh_Log(L"Setup notification wait failed: %lu", GetLastError());
  }

  Shell_NotifyIconW(NIM_DELETE, &notifyIcon);
  DestroyWindow(window);
  return 0;
}

static void StartSetupNotifications() {
  std::lock_guard<std::mutex> lock(g_workerMutex);

  if (g_unloading || g_setupNotificationThread) return;

  g_setupNotificationStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);

  if (!g_setupNotificationStopEvent) {
    Wh_Log(L"Failed to create setup notification stop event: %lu", GetLastError());
    return;
  }

  g_setupNotificationThread =
      CreateThread(nullptr, 0, SetupNotificationThreadProc, nullptr, 0, nullptr);

  if (!g_setupNotificationThread) {
    Wh_Log(L"Failed to create setup notification thread: %lu", GetLastError());
    CloseHandle(g_setupNotificationStopEvent);
    g_setupNotificationStopEvent = nullptr;
  }
}

// -----------------------------------------------------------------------------
// Bounded startup setup
// -----------------------------------------------------------------------------

static DWORD WINAPI ChromePreparationThreadProc(void* param) {
  HMODULE chromeDll = static_cast<HMODULE>(param);
  ULONGLONG startedAt = GetTickCount64();

  bool success = InstallChromeHooks(chromeDll);

  // If the 5-second startup window has already been abandoned, this resolver
  // run is cache preparation only. Don't leave feature-level "ready" flags set
  // when no hooks will be applied in this Chrome instance.
  if (g_hookActivationAbandoned.load(std::memory_order_acquire)) {
    ClearChromeRuntimeReadiness();
  }

  g_chromePreparationSucceeded.store(success, std::memory_order_release);

  ULONGLONG elapsed = GetTickCount64() - startedAt;

  Wh_Log(L"Chrome setup finished in %llu ms: %ls", elapsed,
         success ? L"success" : L"FAILED");

  SetEvent(g_chromePreparationDoneEvent);

  return 0;
}

static bool ActivatePreparedChromeHooks() {
  if (g_hookActivationAbandoned.load(std::memory_order_acquire)) {
    ClearChromeRuntimeReadiness();
    Wh_Log(L"Chrome hook activation was abandoned while setup was running");
    return false;
  }
  if (!Wh_ApplyHookOperations()) {
    Wh_Log(L"Wh_ApplyHookOperations failed");
    ClearChromeRuntimeReadiness();
    return false;
  }
  g_hooksActivated.store(true, std::memory_order_release);
  return true;
}

static void PrepareChromeHooksSynchronously(HMODULE chromeDll) {
  if (g_hookActivationAbandoned.load(std::memory_order_acquire)) return;
  if (InstallChromeHooks(chromeDll)) ActivatePreparedChromeHooks();
}

static void StartChromeHookSetup(HMODULE chromeDll) {
  {
    std::lock_guard<std::mutex> lock(g_workerMutex);

    if (g_unloading) {
      Wh_Log(L"Skipping Chrome hook setup because the mod is unloading");
      return;
    }

    if (g_chromeSetupStarted.exchange(true)) {
      return;
    }

    g_chromeSetupInProgress = true;
  }

  struct SetupCompletionGuard {
    ~SetupCompletionGuard() {
      {
        std::lock_guard<std::mutex> lock(g_workerMutex);
        g_chromeSetupInProgress = false;
      }

      g_workerCondition.notify_all();
    }
  } setupCompletionGuard;

  {
    std::lock_guard<std::mutex> lock(g_workerMutex);

    if (g_unloading) {
      Wh_Log(L"Chrome setup abandoned before worker creation");
      return;
    }

    g_chromePreparationDoneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  }

  if (!g_chromePreparationDoneEvent) {
    Wh_Log(L"Failed to create Chrome setup event");

    PrepareChromeHooksSynchronously(chromeDll);
    return;
  }

  {
    std::lock_guard<std::mutex> lock(g_workerMutex);

    if (!g_unloading) {
      g_chromePreparationThread =
          CreateThread(nullptr, 0, ChromePreparationThreadProc, chromeDll, 0, nullptr);
    }
  }

  if (!g_chromePreparationThread) {
    if (g_hookActivationAbandoned.load(std::memory_order_acquire)) {
      return;
    }

    Wh_Log(L"Failed to create Chrome setup thread");

    {
      std::lock_guard<std::mutex> lock(g_workerMutex);
      CloseHandle(g_chromePreparationDoneEvent);
      g_chromePreparationDoneEvent = nullptr;
    }

    PrepareChromeHooksSynchronously(chromeDll);
    return;
  }

  ULONGLONG waitStartedAt = GetTickCount64();
  DWORD waitResult = WaitForSingleObject(g_chromePreparationDoneEvent, kChromeStartupWaitMs);
  ULONGLONG waited = GetTickCount64() - waitStartedAt;

  if (waitResult == WAIT_OBJECT_0) {
    bool success = g_chromePreparationSucceeded.load(std::memory_order_acquire);

    // Keep the resolver thread/event handles owned by Wh_ModBeforeUninit. This
    // avoids a close/read race if the mod is disabled around the startup wait.
    Wh_Log(L"Chrome setup completed within startup wait (%llu ms)", waited);

    if (!success) return;

    if (ActivatePreparedChromeHooks()) Wh_Log(L"Chrome hooks activated during startup");
    return;
  }

  if (waitResult == WAIT_TIMEOUT) {
    // Don't late-apply hooks when resolution finishes. Constructor-based
    // tracking would miss UI objects that Chrome already created, producing a
    // partially active mod. The worker is intentionally allowed to finish only
    // so the next Chrome launch can use the saved addresses.
    g_hookActivationAbandoned.store(true, std::memory_order_release);
    ClearChromeRuntimeReadiness();

    Wh_Log(
        L"Chrome startup wait timed out after %llu ms; continuing Chrome "
        L"without UI tweaks. After setup finishes, restart Chrome to activate the mod",
        waited);
    StartSetupNotifications();
    return;
  }

  g_hookActivationAbandoned.store(true, std::memory_order_release);
  ClearChromeRuntimeReadiness();

  Wh_Log(L"Chrome setup wait failed: %lu; continuing Chrome without UI tweaks", GetLastError());
  StartSetupNotifications();
  return;
}

// -----------------------------------------------------------------------------
// Delayed chrome.dll loading
// -----------------------------------------------------------------------------

using LoadLibraryExWFn = decltype(&LoadLibraryExW);

static LoadLibraryExWFn g_LoadLibraryExWOriginal;

static HMODULE WINAPI LoadLibraryExWHook(LPCWSTR fileName, HANDLE file, DWORD flags) {
  HMODULE module = g_LoadLibraryExWOriginal(fileName, file, flags);

  if (!module || g_chromeSetupStarted.load()) {
    return module;
  }

  HMODULE chromeDll = GetModuleHandleW(L"chrome.dll");

  if (chromeDll && chromeDll == module) {
    Wh_Log(L"chrome.dll loaded");
    StartChromeHookSetup(chromeDll);
  }

  return module;
}

// -----------------------------------------------------------------------------
// Windhawk lifecycle
// -----------------------------------------------------------------------------

BOOL Wh_ModInit() {
  int argc = 0;
  LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

  if (!argv) {
    Wh_Log(L"CommandLineToArgvW failed");
    return FALSE;
  }

  bool isSubprocess = false;
  bool isRemoteDebuggingPipe = false;

  for (int i = 1; i < argc; i++) {
    if (wcsncmp(argv[i], L"--type=", 7) == 0) {
      isSubprocess = true;
      break;
    }

    if (wcscmp(argv[i], L"--remote-debugging-pipe") == 0) {
      isRemoteDebuggingPipe = true;
    }
  }

  LocalFree(argv);

  if (isSubprocess) return FALSE;

  if (isRemoteDebuggingPipe) {
    Wh_Log(L"Skipping CDP-controlled Chrome process");
    return FALSE;
  }

  LoadSettings();

  Wh_Log(L"Main Chrome process, PID=%lu", GetCurrentProcessId());

  HMODULE chromeDll = GetModuleHandleW(L"chrome.dll");

  if (chromeDll) {
    Wh_Log(L"chrome.dll already loaded; deferring Chrome setup until Wh_ModAfterInit");
    return TRUE;
  }

  Wh_Log(L"chrome.dll not loaded yet; waiting for LoadLibraryExW");

  HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");

  if (!kernelBase) {
    Wh_Log(L"Failed to get kernelbase.dll");

    return FALSE;
  }

  auto loadLibraryExW =
      reinterpret_cast<LoadLibraryExWFn>(GetProcAddress(kernelBase, "LoadLibraryExW"));

  if (!loadLibraryExW) {
    Wh_Log(L"Failed to get kernelbase!LoadLibraryExW");

    return FALSE;
  }

  if (!WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExWHook, &g_LoadLibraryExWOriginal)) {
    Wh_Log(L"Failed to hook kernelbase!LoadLibraryExW");

    return FALSE;
  }

  return TRUE;
}

void Wh_ModAfterInit() {
  if (g_chromeSetupStarted.load()) return;

  HMODULE chromeDll = GetModuleHandleW(L"chrome.dll");

  if (!chromeDll) return;

  StartChromeHookSetup(chromeDll);
}

void Wh_ModSettingsChanged() {

  LoadSettings();

  if (!g_hooksActivated.load(std::memory_order_acquire)) return;

  ApplyTweaksToExistingTabs();
  ApplyWidthToExistingExtensionButtons();
}

void Wh_ModBeforeUninit() {
  // While the hooks are still active, so the menu closes with Chrome's state
  // and this mod's entries consistent.
  if (g_hooksActivated.load(std::memory_order_acquire)) CloseActiveChromeMenus();

  {
    std::lock_guard<std::mutex> lock(g_customGroupsMutex);
    g_customGroupTrackingEnabled = false;
    g_menuModelDelegates.clear();
    // An open menu can still hold a child pointer. Keep its native model alive
    // until Chrome exits rather than leaving a dangling pointer after unload.
    for (auto& [root, storage] : g_customGroups) storage.release();
    g_customGroups.clear();
  }
  g_hideMainPageMenuIcons.store(false, std::memory_order_relaxed);
  {
    std::lock_guard<std::mutex> lock(g_pageMenuIconMutex);
    g_pageMenuRootModels.clear();
    g_mainPageMenuItemViews.clear();
    g_pageLabelModels.clear();
    UpdatePageMenuTrackedCount();
  }
  g_groupExtensions.store(false);
  {
    std::lock_guard<std::mutex> lock(g_extensionGroupsMutex);
    // Normally the matcher destructor reclaims these models. If a menu is
    // still open during unload, keep its native model alive: its vtable and
    // delegate point only to Chrome, never to this mod. Freeing it now would
    // leave Chrome's visible submenu and matcher with dangling pointers.
    for (auto& [matcher, group] : g_extensionGroups) group.model.release();
    g_extensionGroups.clear();
  }
  // Stop adding custom entries first, then wait for any launch worker so no
  // thread is left running code from this module.
  g_customMenuItemsReady.store(false, std::memory_order_release);

  {
    std::lock_guard<std::mutex> lock(g_customItemsMutex);
    g_customItems.clear();
  }

  WaitForCustomMenuItemLaunches();

  g_hideMenuIcons.store(false, std::memory_order_relaxed);
  g_hideMenuShortcutLabels.store(false, std::memory_order_relaxed);
  for (auto& item : g_contextMenuVisibility) {
    item.hidden.store(false, std::memory_order_relaxed);
  }

  HANDLE setupNotificationThread = nullptr;
  HANDLE setupNotificationStopEvent = nullptr;
  HANDLE preparationThread = nullptr;
  HANDLE preparationDoneEvent = nullptr;

  {
    std::unique_lock<std::mutex> lock(g_workerMutex);

    // Close the worker-start gate before inspecting any handles. If
    // StartChromeHookSetup is already running on Chrome's loader thread, wait
    // until it has finished creating/using its startup handles. No new worker
    // can be created after g_unloading becomes true.
    g_unloading = true;
    g_hookActivationAbandoned.store(true, std::memory_order_release);

    if (g_setupNotificationStopEvent) {
      SetEvent(g_setupNotificationStopEvent);
    }

    g_workerCondition.wait(lock, [] { return !g_chromeSetupInProgress; });

    // StartChromeHookSetup may have created the notification thread just before
    // teardown acquired the gate, so signal the stop event again after the
    // setup call has fully returned.
    if (g_setupNotificationStopEvent) {
      SetEvent(g_setupNotificationStopEvent);
    }

    setupNotificationThread = g_setupNotificationThread;
    setupNotificationStopEvent = g_setupNotificationStopEvent;
    preparationThread = g_chromePreparationThread;
    preparationDoneEvent = g_chromePreparationDoneEvent;
  }

  g_menuFontSize.store(-1, std::memory_order_relaxed);
  g_menuVerticalSpacing.store(-1, std::memory_order_relaxed);
  g_menuCornerRadius.store(-1, std::memory_order_relaxed);
  g_menuBackgroundOpacity.store(100, std::memory_order_relaxed);
  g_menuBackgroundColor.store(0, std::memory_order_relaxed);
  g_menuItemBackgroundColor.store(0, std::memory_order_relaxed);
  g_menuGroupBorderColor.store(0, std::memory_order_relaxed);
  g_menuGroupPadding.store(-1, std::memory_order_relaxed);
  g_menuGroupTopSpacing.store(-1, std::memory_order_relaxed);
  g_menuGroupBottomSpacing.store(-1, std::memory_order_relaxed);
  g_tabFontSize.store(-1, std::memory_order_relaxed);
  g_tabCloseButtonsHidden.store(false, std::memory_order_relaxed);
  g_tabPreTitlePadding.store(kChromeDefaultTabPreTitlePadding, std::memory_order_relaxed);
  g_extensionButtonWidth.store(kChromeDefaultExtensionButtonWidth, std::memory_order_relaxed);

  if (setupNotificationThread) {
    WaitForSingleObject(setupNotificationThread, INFINITE);
  }

  // Preparation cannot be cancelled safely. Wait for the resolver before the
  // mod DLL is unloaded so its worker can't continue executing unloaded code.
  if (preparationThread) {
    WaitForSingleObject(preparationThread, INFINITE);
  }

  if (setupNotificationThread) CloseHandle(setupNotificationThread);
  if (setupNotificationStopEvent) CloseHandle(setupNotificationStopEvent);
  if (preparationThread) CloseHandle(preparationThread);
  if (preparationDoneEvent) CloseHandle(preparationDoneEvent);

  {
    std::lock_guard<std::mutex> lock(g_workerMutex);
    g_setupNotificationThread = nullptr;
    g_setupNotificationStopEvent = nullptr;
    g_chromePreparationThread = nullptr;
    g_chromePreparationDoneEvent = nullptr;
  }

  if (!g_hooksActivated.load(std::memory_order_acquire)) return;

  ApplyTweaksToExistingTabs(true);
  ApplyWidthToExistingExtensionButtons();
}

void Wh_ModUninit() {
  Wh_Log(L"Chrome Context Menu Items unloaded");
}
