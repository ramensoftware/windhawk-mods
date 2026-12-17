// ==WindhawkMod==
// @id              winv-panel-tweaks
// @name            Win+V Panel Tweaks
// @description     Theme and resize the Win+V panel, scale clipboard items, search clipboard history, quick-paste with Alt+1-9, label pinned previews, show pinned items, and optionally include browser copies excluded from local history
// @version         1.5.0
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
mod makes the panel bigger or smaller, hides the tabs you turn off, scales
clipboard items, labels pinned previews, and adds keyboard-first clipboard
filtering, Alt+1-9 quick-paste, and a pinned-only view.

![A taller Win+V panel showing more clipboard entries, with only the Clipboard tab left](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-panel-tweaks-taller-clipboard-only.png)

## Clipboard themes

Choose **Clipboard theme** in Windhawk settings. **Windows default** leaves
the panel styling alone. The themes change the clipboard header and history
inside the Windows panel. The title bar and navigation tabs stay native.

- Command, OLED, Terminal, Liquid Glass and Compact use a vertical list.
  Compact reduces row spacing. The number of visible rows depends on panel
  height and scaling.
- Paper and Neo Brutalism use a two-column grid. Shelf scrolls horizontally.
  Use the arrow keys on a focused item. Opening a menu temporarily restores
  a single column so the actions fit.
- Studio adds a preview beside the list. Try 180% panel width. Split needs
  520 CSS pixels and Grid needs 310. Narrow panels use a list. Image details
  depend on the preview Windows provides. Labeled text stays masked until
  you reveal it.

Select the gear in a themed header for **Advanced theme settings**. Activate
a control to cycle through its choices. With a custom accent, select each of
the six hexadecimal digits to increment it. The sample uses example text.
Apply saves changes for this preset and Windows account in Windhawk mod
storage. Cancel discards edits. Use Reset to preset and then Apply to undo
customizations. Switching to Windows default keeps the saved choices.

Translucent uses tinted layers inside the panel. The desktop blur depends
on the Windows host. Windows effects and animation preferences are read
when the script loads. Search and quick-paste keep their own settings.

These examples show the clipboard area rendered in EdgeHTML with search
enabled and sample clips. The Windows title bar and tabs are outside the
test view.

![Command list](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-theme-command.png)
![Paper grid](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-theme-paper.png)
![Terminal list](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-theme-terminal.png)

## Panel size

The panel is normally 360 x 400 (in display-scaled pixels). Width and height
are scaled separately, e.g. width 150% and height 100% gives 540 x 400.
The panel never grows past the usable area of the screen it opens on. A new
size applies the next time the panel opens.

By default the items keep their normal size, so a taller panel shows more
clipboard entries and a wider one fits more emoji per row. Turn on "Scale
content with the panel" to have the items grow with the panel instead.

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

## Pinned items

A "Pinned" button next to "Clear all" shows only your pinned clipboard items,
so they're easy to reach even when they're far down the list. Click it again
to show everything. "Clear all" is hidden while only pinned items are shown,
since it never removes pinned items.

![The Win+V panel with a Pinned button next to Clear all](https://raw.githubusercontent.com/jayll1303/WindowsClipboardMods/main/images/winv-panel-tweaks-pinned-button.png)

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
back. Escape, Cancel or a click elsewhere discards the draft. While editing, the form
fills the card and the native actions come back when it closes. A labeled row
shows a small tag before the label, and long labels end with an ellipsis. The
label is kept for that specific Windows history item while it remains pinned.
Labels are saved as plain text in Windhawk's mod storage, which is shared by
the whole PC: labels are kept apart per Windows account, but other accounts on
the PC can usually read them. Up to 256 labels of 160 characters each are kept,
and they remain while the mod is disabled. Labels work only on the panel page
the mod knows; if Windows changes that page, the other tweaks keep working.
Unpinning or deleting an item clears its label while the mod runs; if you do
that while it is disabled, stale labels are cleaned up after it is enabled and
loads the complete history again. Save and Clear close the editor only after
the stored change is confirmed; a failed write keeps the editor open to retry.
The label only masks the row's visual
preview: selecting or pasting the row still uses the original clipboard item
and its full content. This is visual masking only, not encryption or protection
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
them.

The tab strip lives in a web page hosted in a WebView inside the panel. The
same hook finds that WebView each time the panel opens and runs a small script
in the page, which marks the chosen tabs as hidden in the page's own view
model, re-applying it whenever the page resets them. The same script adds the
Pinned button, custom preview labels, the clipboard search box, and Alt+1-9
quick-paste badges. Tweaks therefore show up the next time the panel opens
after the mod is enabled.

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
    Choose a look for Win+V. Use the gear in the themed clipboard header
    for advanced options. Studio needs a wider panel (try 180% width).
  $options:
  - native: Windows default
  - command: Command
  - paper: Paper
  - studio: Studio
  - shelf: Shelf
  - oled: OLED
  - terminal: Terminal
  - glass: Liquid Glass
  - neo: Neo Brutalism
  - compact: Compact
- panelWidth: 100
  $name: Panel width (%)
  $description: >-
    Percent of the default width (360). Between 50 and 300.
- panelHeight: 100
  $name: Panel height (%)
  $description: >-
    Percent of the default height (400). Between 50 and 300.
- scaleContent: false
  $name: Scale content with the panel
  $description: >-
    Off: items keep their normal size and a bigger panel shows more of them.
    On: items grow and shrink with the panel, as Windows does by default.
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
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <windhawk_utils.h>

#include <shellscalingapi.h>
#include <sddl.h>

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <climits>
#include <cwctype>
#include <mutex>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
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
std::atomic<int> g_panelHeightPercent = 100;
std::atomic<bool> g_includePrivateBrowserClipboard;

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

constexpr std::wstring_view kThemes[] = {
    L"command", L"paper", L"studio", L"shelf", L"oled", L"terminal",
    L"glass", L"neo", L"compact"
};

bool IsTheme(std::wstring_view name) {
    return std::find(std::begin(kThemes), std::end(kThemes), name) != std::end(kThemes);
}

void LoadSettings() {
    auto preset = WindhawkUtils::StringSetting::make(L"clipboardTheme");
    std::wstring theme = IsTheme(preset.get()) ? preset.get() : L"";
    int widthPercent = GetPanelPercentSetting(L"panelWidth");
    int heightPercent = GetPanelPercentSetting(L"panelHeight");
    int itemScalePercent = GetClipboardItemScaleSetting();
    bool resized = widthPercent != 100 || heightPercent != 100;
    bool keepScale = resized && !Wh_GetIntSetting(L"scaleContent");
    g_panelWidthPercent = widthPercent;
    g_panelHeightPercent = heightPercent;
    std::wstring hidden;
    for (auto const& tab : kTabSettings) {
        if (Wh_GetIntSetting(tab.settingName)) {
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
        (theme.empty() ? L"" : L",theme:'" + theme + L"'") +
        L",pinnedView:true," +
        L"pinnedButton:" +
        (Wh_GetIntSetting(L"pinnedView.button") ? L"true" : L"false") +
        L",clipboardSearch:" +
        (Wh_GetIntSetting(L"clipboardSearch") ? L"true" : L"false") +
        L",quickPaste:" +
        (Wh_GetIntSetting(L"quickPaste") ? L"true" : L"false") + L"}";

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
    Wh_Log(L"Panel %d%% x %d%%, page config: %s", widthPercent, heightPercent,
           config.c_str());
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
  if (S.previewEditor) S.previewEditor.close();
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
    }).join('\n');
  } else if (style) {
    style.parentNode.removeChild(style);
  }

  function hookSizeInfo(provider) {
    if (!provider || typeof provider.onContainerViewSizeInfoUpdated !== 'function') return;
    if (!config.keepScale) {
      if (S.provider) { delete S.provider.onContainerViewSizeInfoUpdated; S.provider = null; }
      return;
    }
    if (S.provider === provider) return;
    var original = Object.getPrototypeOf(provider).onContainerViewSizeInfoUpdated;
    if (typeof original !== 'function') return;
    provider.onContainerViewSizeInfoUpdated = function (info) {
      var c = window.__winvPanelTweaks && window.__winvPanelTweaks.config;
      if (c && c.keepScale && info) {
        info = Object.assign({}, info);
        if (typeof info.totalViewWidth === 'number') info.totalViewWidth = c.contentWidth;
        if (typeof info.totalViewHeight === 'number') info.totalViewHeight = (info.collapsedViewHeight || 0) + c.contentHeight;
      }
      return original.call(this, info);
    };
    S.provider = provider;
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
    return !S.themeDialog && !S.previewEditor && isElementVisible(S.clipboardHeader) &&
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
  function clearPinned() {
    if (S.previewEditor) S.previewEditor.close();
    each(kItemSelector, null, restorePreviewActionCount);
    each('.winv-pinned-action,.winv-pinned-empty,.winv-search-wrap', null, function (e) {
      if (e.parentNode) e.parentNode.removeChild(e);
    });
    each('.winv-pinned-mode', null, function (e) { e.classList.remove('winv-pinned-mode'); });
    each('.winv-has-preview-label', null, function (e) { e.classList.remove('winv-has-preview-label'); });
    each('.winv-preview-label,.winv-preview-editor,.winv-preview-menu-actions', null,
      function (e) { if (e.parentNode) e.parentNode.removeChild(e); });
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

  function installPinned(expandedView, delegation) {
    if ((config.quickPaste || config.theme) && delegation && ko.isObservable(delegation.isViewPresentedToUsers)) {
      S.subs.push(delegation.isViewPresentedToUsers.subscribe(function (visible) {
        if (!visible) { S.pasteChord = null; if (S.themeDialog) S.themeDialog(); }
      }));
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
    pinnedStyle.textContent = [
        'li[data-winv-hidden],li[data-winv-unpinned]{display:none!important}',
        '.winv-pinned-action{margin-left:auto;margin-right:calc(var(--expanded-view-scale-ratio, 1) * 0.25rem)}',
        'body[dir=rtl] .winv-pinned-action{margin-right:auto;margin-left:calc(var(--expanded-view-scale-ratio, 1) * 0.25rem)}',
        '.category-header .category-header-action-content.winv-pinned-on{background:var(--system-accent-color)!important;color:var(--text-on-accent-color)!important}',
        '@media (-ms-high-contrast:active){.category-header .category-header-action-content.winv-pinned-on{background:highlight!important;color:highlighttext!important}}',
        '.clipboard-history-items-list .clipboard-history-items-list-item.winv-has-preview-label .clipboard-history-items-list-item-text{display:none!important}',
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

    var list = null, pinWatch = null, itemWatch = null, timer = 0, focusTimer = 0;
    function schedule() { if (!timer) timer = setTimeout(function () { timer = 0; pass(); }, 0); }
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
              if (id && !emptied) setPreviewLabel(id, '');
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
  S.previewLabels = Object.create(null);
  Object.keys(config.labels || {}).forEach(function (id) {
    S.previewLabels[previewCacheKey(id)] = config.labels[id];
  });
  var storeSession = String(Date.now()) + ':' + String(Math.random());
  var storeRequests = Object.create(null), storeSerial = 0, failedDeletes = Object.create(null);
  var storeQueue = Promise.resolve(), storeDisposed = false;
  var storeEdits = Object.create(null), clearRequested = false;
  var acknowledgedLabels = Object.assign(Object.create(null), S.previewLabels);
  var pendingMutations = Object.create(null);
  function notifyPreviewStore(op, id, label) {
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
          token: config.labelToken, session: storeSession, request: serial, op: op, id: id || '', label: label || ''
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
  // Rows whose label is temporarily set aside to show the original text.
  S.previewRevealed = S.previewRevealed || Object.create(null);
  function isPreviewRevealed(id) { return !!S.previewRevealed[previewCacheKey(id)]; }
  function previewCacheKey(id) { return 'id:' + id; }
  function getPreviewLabel(id) {
    return S.previewLabels[previewCacheKey(id)] || null;
  }
  function setPreviewLabel(id, label, retry) {
    var cacheKey = previewCacheKey(id), desired = label || null;
    if (!labelsEnabled) return Promise.resolve(false);
    if (retry) delete failedDeletes[cacheKey];
    storeEdits[cacheKey] = true;
    delete S.previewRevealed[cacheKey];
    if (pendingMutations[cacheKey] && pendingMutations[cacheKey].label === desired) return pendingMutations[cacheKey].promise;
    if (!pendingMutations[cacheKey] && (acknowledgedLabels[cacheKey] || null) === desired) return Promise.resolve(true);
    if (!label && failedDeletes[cacheKey]) return Promise.resolve(false);
    if (label) S.previewLabels[cacheKey] = label; else delete S.previewLabels[cacheKey];
    var mutation = { label: desired };
    mutation.promise = notifyPreviewStore('set', id, label).then(function (reply) {
      if (reply.ok) {
        if (label) acknowledgedLabels[cacheKey] = label; else delete acknowledgedLabels[cacheKey];
      }
      if (pendingMutations[cacheKey] !== mutation) return !!reply.ok;
      delete pendingMutations[cacheKey];
      if (!reply.ok && window.__winvPanelTweaks === S && S.previewStoreResult === receiveStoreResult &&
          getPreviewLabel(id) === desired) {
        if (acknowledgedLabels[cacheKey]) S.previewLabels[cacheKey] = acknowledgedLabels[cacheKey]; else delete S.previewLabels[cacheKey];
        if (!label) failedDeletes[cacheKey] = true;
        schedule();
      }
      return !!reply.ok;
    });
    pendingMutations[cacheKey] = mutation;
    return mutation.promise;
  }
  function clearAllPreviewLabels() {
    clearRequested = true;
    S.previewLabels = Object.create(null);
    notifyPreviewStore('clear').then(function (reply) { if (reply.ok) acknowledgedLabels = Object.create(null); });
    each(kItemSelector, null, function (li) { clearPreviewDisplay(li); closePreviewEditor(li); });
  }
  notifyPreviewStore('hello').then(function (reply) {
    if (!reply.ok || S.previewStoreResult !== receiveStoreResult) return;
    acknowledgedLabels = Object.create(null);
    Object.keys(S.previewLabels).forEach(function (key) {
      if (!storeEdits[key]) delete S.previewLabels[key];
    });
    Object.keys(reply.labels || {}).forEach(function (id) {
      acknowledgedLabels[previewCacheKey(id)] = reply.labels[id];
      if (!clearRequested && !storeEdits[previewCacheKey(id)]) S.previewLabels[previewCacheKey(id)] = reply.labels[id];
    });
    schedule();
  });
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
    if (S.previewEditor && !ids[previewCacheKey(S.previewEditor.id)]) S.previewEditor.close();
  }
  function showPreviewDisplay(li, id) {
    var label = getPreviewLabel(id);
    if (label && !isPreviewRevealed(id)) updatePreviewDisplay(li, label);
    else clearPreviewDisplay(li);
  }

  function clearPreviewDisplay(li) {
    if (!li) return;
    li.classList.remove('winv-has-preview-label');
    each('.winv-preview-label', li,
      function (e) { if (e.parentNode) e.parentNode.removeChild(e); });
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
    li.classList.add('winv-has-preview-label');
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
    var foreground = color(style.getPropertyValue('--foreground-primary-rest-color')) ||
      color(getComputedStyle(host).color) || { r: 0, g: 0, b: 0, a: 1 };
    var white = { r: 255, g: 255, b: 255, a: 1 }, black = { r: 0, g: 0, b: 0, a: 1 };
    var background = { r: 0, g: 0, b: 0, a: 0 };
    for (var element = editor; element && background.a < .999; element = element.parentElement) {
      var layer = color(getComputedStyle(element).backgroundColor);
      if (layer) background = over(background, layer);
    }
    background = over(background, luminance(foreground) > .5 ? black : white);
    var field = color(style.getPropertyValue('--search-box-background'));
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
      if (!closed && !editor.contains(event.target) && S.previewEditor && S.previewEditor.element === editor) S.previewEditor.close();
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
    var editor = document.createElement('div');
    editor.className = 'winv-preview-editor';
    editor.setAttribute('role', 'group');
    editor.setAttribute('aria-label', 'Custom preview label');
    var input = document.createElement('input');
    input.className = 'winv-preview-menu-input';
    input.type = 'text';
    input.maxLength = 160;
    input.value = currentLabel || '';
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
    var saving = false;
    var error = document.createElement('div');
    error.className = 'winv-preview-save-error'; error.setAttribute('role', 'alert');
    function commit(label) {
      if (saving) return;
      saving = true; save.disabled = true; if (clear) clear.disabled = true;
      error.textContent = '';
      setPreviewLabel(id, label, true).then(function (ok) {
        saving = false; save.disabled = false; if (clear) clear.disabled = false;
        if (S.previewEditor !== session) return;
        if (!ok) { error.textContent = 'Could not save the label. Try again.'; return; }
        showPreviewDisplay(li, id);
        closePreviewEditor(li);
        refreshPreviewMenu(li, id, label || null);
      });
    }
    var save = button('Save', function () { commit(input.value.replace(/^\s+|\s+$/g, '')); }, 'winv-preview-save');
    var clear = currentLabel ? button('Clear', function () { commit(''); }, 'winv-preview-clear') : null;
    var cancel = button('Cancel', function () { closePreviewEditor(li); }, 'winv-preview-cancel');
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
    var session = { row: li, id: id, element: editor, group: group, checkPosition: releaseDelegation.checkPosition, reattach: function () {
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
        e.preventDefault(); consumeKeyRelease(e.key); closePreviewEditor(li);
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
    var menuKey = currentLabel + (label && isPreviewRevealed(id) ? '|revealed' : '');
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
      if (!isPinned(item) || isReadyNonTextHistoryItem(item)) setPreviewLabel(id, '');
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
        clearPreviewDisplay(li);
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
        input.setAttribute('placeholder', 'Search clipboard...');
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

    // Style native rows in place. Knockout uses their original order for paste,
    // pinning and deletion, including while a search hides some of them.
    function installTheme() {
      var name = config.theme;
      // Layout, palette, material, accent, density, corners, motion.
      var defaults = {
        command:  [1,3,1,1,2,2,2], paper: [2,2,1,1,3,3,2],
        studio:   [4,3,1,1,2,2,2], shelf: [3,2,2,1,3,3,3],
        oled:     [1,4,1,1,2,2,1], terminal: [1,3,1,1,1,1,1],
        glass:    [1,2,2,1,3,3,2], neo: [2,2,1,1,3,1,1],
        compact:  [1,1,1,1,1,2,1]
      }[name];
      if (!defaults) return null;
      var controls = [
        ['Layout','List','Grid','Shelf','Split'],
        ['Appearance','System','Light','Dark','OLED'],
        ['Material','Solid','Translucent'],
        ['Accent','Preset','Windows','Custom'],
        ['Density','Compact','Normal','Comfortable'],
        ['Corners','Square','Soft','Round'],
        ['Animation','None','Fade','Slide','Spring']
      ];
      var accents = { command:'#a5b4fc', paper:'#b44515', studio:'#7be8bb', shelf:'#7221bd',
        oled:'#ffffff', terminal:'#56ff82', glass:'#0065df', neo:'#ffe700', compact:'#0067c0' };
      var saved = config.themeOptions || '', header, listNode, layout, rows = [], selected, lastImage;
      var style = document.createElement('style'), gear = document.createElement('button');
      var pane = document.createElement('div'), dialog, disposed = false;
      style.id = 'winv-theme-style';
      document.head.appendChild(style);
      registerPreviewControl(gear);
      gear.type = 'button';
      gear.className = 'winv-theme-gear js-exclude-default-focus js-exclude-up-down-focus';
      gear.title = 'Advanced theme settings';
      gear.setAttribute('aria-label', gear.title);
      gear.textContent = '\u2699';
      function activate(e) {
        if (e.key === 'Enter' || e.key === ' ' || e.key === 'Spacebar') {
          e.preventDefault(); stopPreviewEvent(e); consumeKeyRelease(e.key); e.target.click();
        }
      }
      gear.onkeydown = activate;
      gear.onclick = function (e) { stopPreviewEvent(e); openOptions(); };
      pane.className = 'winv-theme-pane';
      pane.setAttribute('aria-hidden', 'true');

      function options(value) {
        var fields = value.split('.');
        return controls.map(function (choices, i) {
          var n = Number(fields[i]);
          return n > 0 && n < choices.length && n === Math.floor(n) ? n : 0;
        }).concat(/^[0-9a-f]{6}$/.test(fields[7]) ? fields[7] : '3278ff');
      }
      function effective(o, i) { return o[i] || defaults[i]; }
      function colors(o) {
        var mode = effective(o, 1), light = mode === 2 || (mode === 1 && config.lightTheme);
        var accent = [null, accents[name], 'var(--system-accent-color,#0078d4)', '#' + o[7]][effective(o, 3)];
        var bg = light ? '#f1f5fc' : '#1b1d23', card = light ? '#fff' : '#292c34';
        var ink = light ? '#161923' : '#f6f7fb';
        if (light && name === 'paper') bg = '#fff3e3';
        if (light && name === 'shelf') bg = '#e9ddff';
        if (mode === 4) { bg = card = '#000'; ink = '#fff'; }
        if (name === 'terminal' && mode === 3) { bg = card = '#00150f'; ink = '#62ff96'; }
        if (effective(o, 2) === 2 && config.effects && mode !== 4) {
          bg = light ? 'rgba(225,237,255,.91)' : 'rgba(20,24,35,.94)';
          card = light ? 'rgba(255,255,255,.78)' : 'rgba(52,56,70,.86)';
        }
        return { bg:bg, card:card, ink:ink, accent:accent, light:light,
          radius:[0,0,6,15][effective(o,5)] + 'px' };
      }
      function paint() {
        var o = options(saved), c = colors(o), density = effective(o,4);
        var motion = config.animations ? effective(o,6) : 1;
        var row = '.winv-theme-list .clipboard-history-items-list-item';
        var normal = row + ':not(.winv-preview-editing):not(.winv-preview-menu-open)';
        var text = '.clipboard-history-items-list-item-text';
        var scale = ' * var(--expanded-view-scale-ratio,1) * var(--debug-text-scale-factor,1))';
        var unit = function (n) { return 'calc(' + n + 'px' + scale; };
        var height = [0,36,58,82][density];
        var css = [
          '.winv-theme-header,.winv-theme-list,.winv-theme-pane,.winv-theme-sample{background:' + c.bg +
            ';color:' + c.ink + ';border-radius:' + c.radius + ';box-sizing:border-box}',
          '.winv-theme-header{display:flex;flex-wrap:wrap;align-items:center;padding:6px 8px;box-sizing:border-box;max-width:100%}',
          '.winv-theme-header .category-header-text{font-weight:600;font-size:15px}',
          '.winv-theme-header .category-header-action-content:not(.winv-pinned-on){background:' + c.card +
            '!important;color:' + c.ink + '!important;border:1px solid rgba(128,128,128,.45);border-radius:' + c.radius + ';padding:3px 7px}',
          '.winv-theme-header .winv-search-input::-ms-input-placeholder{color:' + c.ink + ';opacity:.72}',
          '.winv-theme-header .category-header-text,.winv-theme-header .winv-search-clear,.winv-theme-header .winv-search-input:not(.winv-search-input-hide-text){color:' + c.ink + '!important}',
          '.winv-theme-header .winv-search-wrap{background:' + c.card + ';border-bottom-color:' + c.accent + '}',
          '.winv-theme-gear{background:transparent;color:inherit;cursor:pointer;border:0;font:20px Segoe UI Symbol;padding:2px 6px}',
          '.winv-theme-list{padding:5px!important;max-width:100%}',
          normal + '{box-sizing:border-box;background:' + c.card + '!important;color:' + c.ink +
            '!important;border-radius:' + c.radius + '!important;margin:3px!important;min-width:0;height:' + unit(height) +
            '!important;min-height:0!important;width:auto!important;box-shadow:none}',
          normal + ':before{border-radius:inherit!important;border:1px solid rgba(128,128,128,.25)!important}',
          normal + ' ' + text + ',' + normal + ' .winv-preview-label{color:inherit!important;min-width:0;height:auto!important;max-height:100%;margin:' +
            unit(density === 1 ? 3 : 7) + '!important;align-self:center;overflow:hidden}',
          normal + ' .clipboard-history-items-list-item-content{min-width:0;color:inherit;background:transparent!important;border-radius:inherit;box-shadow:none}',
          normal + ' .clipboard-history-items-list-item-action,' + normal + ' .clipboard-history-items-list-item-action-icon,' +
            normal + '[data-winv-index]:after{color:inherit!important}',
          normal + '[data-winv-index]:after{top:50%!important;transform:translateY(-50%);background:transparent!important;border-color:currentColor!important}',
          normal + ' .clipboard-history-items-list-item-actions-primary-view button{background:transparent;color:inherit;border:0;cursor:pointer}',
          normal + ' .clipboard-history-items-list-item-actions-primary-view button:hover{background:rgba(128,128,128,.24)}',
          normal + ' .clipboard-history-items-list-item-actions-primary-view{color:inherit}',
          normal + ' .clipboard-history-items-list-item-imageframe{min-width:0;overflow:hidden}',
          normal + ' img{max-width:100%;max-height:100%;object-fit:contain}',
          normal + ':focus:before,' + normal + ':hover:before{border:3px solid ' + c.accent + '!important}',
          normal + ':focus{outline:1px solid ' + c.ink + ';outline-offset:-4px}',
          '.winv-theme-list[data-layout="2"]{display:grid!important;grid-template-columns:repeat(2,minmax(0,1fr));grid-gap:3px}',
          '.winv-theme-list[data-layout="3"]{display:flex!important;flex-flow:row nowrap!important;overflow-x:auto!important;overflow-y:hidden;padding-bottom:12px!important}',
          '.winv-theme-list[data-layout="3"]>li{flex:0 0 42%!important}',
          '.winv-theme-list[data-layout="4"]{width:52%!important}',
          '.winv-theme-list[data-layout="3"] .clipboard-history-items-list-item{height:' + unit(height + 42) + '!important}',
          '.winv-theme-pane{position:fixed;z-index:30;overflow:auto;white-space:pre-wrap;word-break:break-all;padding:12px;font-size:15px;line-height:1.45}',
          '.winv-theme-pane img{width:100%;height:100%;object-fit:contain}',
          '.winv-theme-dialog{position:fixed;top:0;bottom:0;left:0;right:0;z-index:10000;overflow:auto;background:#20232b;color:white;padding:12px;font:14px Segoe UI}',
          '.winv-theme-dialog button{font:inherit;color:inherit;background:#373c48;border:1px solid #707787;border-radius:5px;cursor:pointer;margin:2px;padding:5px}',
          '.winv-theme-dialog button:focus,.winv-theme-gear:focus{outline:2px solid currentColor}',
          '.winv-theme-sample{padding:7px;margin:5px 0;overflow:hidden}',
          '.winv-theme-sample span{display:inline-block;box-sizing:border-box;vertical-align:top;overflow:hidden;white-space:nowrap}'
        ];
        if (density !== 3) css.push(normal + ' .clipboard-history-items-list-item-actions-primary-view{flex-direction:row!important;align-items:center}');
        if (name === 'terminal') css.push(normal + ' ' + text + ',' + normal + ' .winv-preview-label{font-family:Consolas,monospace!important}',
          normal + ' .clipboard-history-items-list-item-content:before{content:attr(data-winv-kind);align-self:center;font:12px Consolas;padding:0 4px}');
        if (name === 'neo' || name === 'paper') {
          if (c.light) (name === 'neo' ? ['#99dbff','#ff9add','#ffef65','#c9b3ff'] :
            ['#fffdf8','#fff0c2','#e2eee5','#ffe1ce']).forEach(function (fill,i) {
              css.push(normal + ':nth-child(4n+' + (i+1) + '){background:' + fill + '!important}');
            });
          if (name === 'neo') css.push(normal + '{border:2px solid currentColor!important;box-shadow:3px 3px 0 currentColor;font-weight:700}');
        }
        if (name === 'glass') css.push(normal + '{box-shadow:inset 0 1px 3px rgba(255,255,255,.8),0 2px 6px rgba(20,44,90,.18)}');
        if (name === 'oled' || name === 'terminal') css.push(normal + ':focus,' + normal + ':hover{background:' + c.ink + '!important;color:' + c.card + '!important}');
        if (motion > 1) css.push('.winv-theme-list{animation:winv-enter 160ms ' +
          (motion === 4 ? 'cubic-bezier(.2,1.6,.4,1)' : 'ease-out') + '}',
          '@keyframes winv-enter{from{opacity:0;transform:' + (motion === 3 ? 'translateY(6px)' : motion === 4 ? 'scale(.94)' : 'none') + '}to{opacity:1;transform:none}}');
        css.push('@media (-ms-high-contrast:active){.winv-theme-list,.winv-theme-header,.winv-theme-pane,.winv-theme-dialog,' +
          normal + ',' + normal + ':hover{background:Window!important;color:WindowText!important}' +
          normal + ':focus{background:Highlight!important;color:HighlightText!important}}');
        style.textContent = css.join('\n');
      }

      function remove(node) { if (node.parentNode) node.parentNode.removeChild(node); }
      function openOptions() {
        if (dialog || S.previewEditor) return;
        S.focusSearch = false;
        S.pasteChord = null;
        stopSearchDelegation();
        var draft = options(saved), buttons = [], saving = false;
        dialog = document.createElement('div');
        dialog.className = 'winv-theme-dialog';
        dialog.setAttribute('role','dialog');
        dialog.setAttribute('aria-modal','true');
        dialog.setAttribute('aria-label', gear.title);
        dialog.textContent = gear.title;
        function child(tag) { return dialog.appendChild(document.createElement(tag)); }
        function button(title, action) {
          var b = child('button');
          registerPreviewControl(b);
          b.type = 'button'; b.textContent = title;
          b.onclick = function (e) { e.stopPropagation(); if (!saving) action(); };
          return b;
        }
        var sample = child('div');
        sample.className = 'winv-theme-sample';
        controls.forEach(function (choices,i) {
          var b = button('', function () { draft[i] = (effective(draft,i) % (choices.length-1)) + 1; refresh(); });
          b.style.width = '96%';
          buttons.push(b);
        });
        var digits = [];
        for (var i = 0; i < 6; i++) (function (pos) {
          var b = button('', function () {
            var n = (parseInt(draft[7].charAt(pos),16) + 1) % 16;
            draft[7] = draft[7].slice(0,pos) + n.toString(16) + draft[7].slice(pos+1);
            refresh();
          });
          b.title = 'Cycle hex digit ' + (pos+1);
          digits.push(b);
        })(i);
        function refresh() {
          var c = colors(draft), shape = effective(draft,0);
          buttons.forEach(function (b,i) { b.textContent = controls[i][0] + ': ' + controls[i][effective(draft,i)]; });
          digits.forEach(function (b,i) {
            b.style.display = effective(draft,3) === 3 ? '' : 'none';
            b.textContent = draft[7].charAt(i);
          });
          sample.textContent = '';
          sample.style.background = c.bg; sample.style.color = c.ink;
          sample.style.borderRadius = c.radius;
          ['Project notes','Work email','git status'].forEach(function (label,index) {
            var item = sample.appendChild(document.createElement('span'));
            item.textContent = label;
            item.style.cssText = 'width:' + [0,100,50,33,50][shape] + '%;background:' + c.card +
              ';border-radius:' + c.radius + ';padding:' + effective(draft,4)*3 + 'px;border:2px solid ' +
              (index ? 'transparent' : c.accent);
          });
          if (shape === 4) sample.lastChild.textContent = 'Preview';
        }
        function close() {
          remove(dialog); dialog = null; S.themeDialog = null;
          if (!disposed) schedule();
        }
        function dismiss() { close(); gear.focus(); }
        S.themeDialog = close;
        button('Reset to preset', function () { draft = options(''); refresh(); });
        button('Cancel', dismiss);
        var apply = button('Apply', function () {
          var value = draft.slice(0,7).map(function (n,i) { return n === defaults[i] ? 0 : n; });
          if (value[3] === 3) value.push(draft[7]);
          var encoded = value.join('.');
          saving = true;
          apply.textContent = 'Saving...';
          notifyPreviewStore('theme', name, encoded).then(function (reply) {
            if (disposed) return;
            saving = false;
            if (reply.ok) {
              saved = encoded; paint(); schedule();
              if (S.themeDialog === close) dismiss();
            } else apply.textContent = 'Retry save';
          });
        });
        dialog.onkeyup = stopPreviewEvent;
        dialog.onkeydown = function (e) {
          stopPreviewEvent(e);
          if (e.key === 'Escape' || e.key === 'Esc') {
            e.preventDefault(); consumeKeyRelease(e.key);
            if (!saving) dismiss();
          } else if (e.key === 'Tab') {
            e.preventDefault(); consumeKeyRelease(e.key);
            var visible = Array.prototype.filter.call(dialog.querySelectorAll('button'),isElementVisible);
            var i = visible.indexOf(document.activeElement);
            visible[(i + visible.length + (e.shiftKey ? -1 : 1)) % visible.length].focus();
          } else activate(e);
        };
        refresh(); document.body.appendChild(dialog); buttons[0].focus();
      }

      function preview() {
        if (dialog || layout !== 4 || !rows.length || !listNode || !isElementVisible(header)) {
          remove(pane); pane.textContent = ''; lastImage = null; return;
        }
        var bounds = listNode.getBoundingClientRect();
        var rtl = document.body.dir === 'rtl';
        pane.style.left = (rtl ? bounds.left - bounds.width * .9 : bounds.right + 4) + 'px';
        pane.style.top = Math.max(0,bounds.top) + 'px';
        pane.style.width = (bounds.width * .88) + 'px';
        pane.style.height = Math.max(0,Math.min(bounds.height,window.innerHeight - Math.max(0,bounds.top) - 8)) + 'px';
        var label = selected.querySelector('.winv-preview-label');
        var image = selected.querySelector('.clipboard-history-items-list-item-imageframe img');
        var source = !label && image && image.getAttribute('src');
        if (source && /^(data:image\/|blob:)/i.test(source)) {
          if (lastImage !== source) {
            pane.textContent = '';
            pane.appendChild(document.createElement('img')).src = source;
            lastImage = source;
          }
        } else {
          var original = selected.querySelector('.clipboard-history-items-list-item-text');
          var content = label ? label.textContent : image ? 'Image' : original ? original.textContent : '';
          if (lastImage || pane.textContent !== content) { pane.textContent = content; pane.scrollTop = 0; }
          lastImage = null;
        }
        if (!pane.parentNode) document.body.appendChild(pane);
      }
      function detach() {
        if (listNode) {
          listNode.classList.remove('winv-theme-list');
          listNode.removeAttribute('data-layout');
          each('[data-winv-kind]',listNode,function (el) { el.removeAttribute('data-winv-kind'); });
        }
        listNode = null;
      }
      function update(h,items) {
        if (header !== h) {
          if (header) header.classList.remove('winv-theme-header');
          remove(gear);
          if (S.themeDialog) S.themeDialog();
          header = h;
        }
        if (header) {
          header.classList.add('winv-theme-header');
          if (labelsEnabled && !gear.parentNode) header.insertBefore(gear,header.querySelector('.winv-search-wrap'));
        }
        rows = h ? items.filter(function (row) { return row.classList.contains('clipboard-history-items-list-item'); }) : [];
        if (rows.indexOf(selected) < 0) selected = rows[0];
        var next = rows.length ? rows[0].parentNode : null;
        if (next !== listNode) { detach(); listNode = next; }
        layout = effective(options(saved),0);
        if (listNode) {
          listNode.classList.add('winv-theme-list');
          var width = listNode.parentNode.clientWidth;
          if ((layout === 4 && width < 520) || (layout === 2 && width < 310) ||
              S.previewEditor || listNode.querySelector('.clipboard-history-items-list-item-actions-secondary-view')) layout = 1;
          listNode.setAttribute('data-layout',String(layout));
          if (name === 'terminal') rows.forEach(function (row) {
            var content = row.querySelector('.clipboard-history-items-list-item-content');
            if (content) content.setAttribute('data-winv-kind',row.querySelector('.winv-preview-label') ? 'PIN' :
              row.querySelector('img') ? 'IMG' : /^https?:\/\//i.test(getItemText(row)) ? 'URL' : 'TXT');
          });
        }
        preview();
      }
      function select(e) {
        if (layout !== 4) return;
        var row = e.target.closest && e.target.closest(kItemSelector);
        if (rows.indexOf(row) >= 0 && row !== selected) {
          selected = row; pane.scrollTop = 0; preview();
        }
      }
      function navigate(e,k) {
        k = k || {ArrowRight:39,ArrowLeft:37,ArrowDown:40,ArrowUp:38,Right:39,Left:37,Down:40,Up:38}[e.key];
        if (!k) return;
        if (layout !== 2 && layout !== 3 || e.ctrlKey || e.altKey || e.metaKey || e.shiftKey) return;
        var i = rows.indexOf(e.target);
        if (i < 0 || k < 37 || k > 40) return;
        var horizontal = k === 37 || k === 39;
        if (layout === 3 && !horizontal) return;
        var delta = horizontal ? (document.body.dir === 'rtl' ? -1 : 1) : 2;
        var next = i + (k < 39 ? -delta : delta);
        var target = rows[next];
        if (layout === 2 && horizontal && Math.floor(i / 2) !== Math.floor(next / 2)) target = null;
        e.preventDefault(); e.stopPropagation();
        if (target) target.focus();
        return true;
      }
      paint();
      document.addEventListener('focusin',select,true);
      document.addEventListener('mouseover',select,true);
      document.addEventListener('scroll',preview,true);
      window.addEventListener('resize',schedule);
      S.subs.push({dispose:function () {
        disposed = true;
        document.removeEventListener('focusin',select,true);
        document.removeEventListener('mouseover',select,true);
        document.removeEventListener('scroll',preview,true);
        window.removeEventListener('resize',schedule);
        update(null,[]); remove(style);
      }});
      return {update:update,navigate:navigate};
    }

    var theme = config.theme ? installTheme() : null;

    function pass() {
      var found = null, activeHeader = null, activeEvl = null, searchInput = null;
      each('.category-header-container', null, function (header) {
        // The lists are rendered with foreach ... as: 'expandedViewList', so
        // the list is a context variable (and the data itself).
        var context = ko.contextFor(header);
        var evl = context && (context.expandedViewList || context.$data);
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

      if (!activeHeader || !isElementVisible(activeHeader)) {
        S.pasteChord = null;
        stopSearchDelegation();
      }
      if (!S.themeDialog && !S.previewEditor && config.clipboardSearch && S.focusSearch && searchInput && isElementVisible(activeHeader)) {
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
    var observer = new MutationObserver(schedule);
    observer.observe(document.body, { childList: true, subtree: true, characterData: !!config.clipboardSearch,
      attributes: true, attributeFilter: ['tabindex'] });
    S.pinnedPass = schedule;
    S.runPassSync = pass;
    S.subs.push({ dispose: function () {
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
        if (views.some(function (view) {
          var message = view && ko.unwrap(view.messageViewModel);
          return view && view.config && ko.unwrap(view.config.datasource) === 7 &&
            message && ko.unwrap(message.resultStatus) === 2;
        })) clearAllPreviewLabels();
        else reconcilePreviewLabels(views);
        schedule();
      }));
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
    if (config.pinnedView || config.clipboardSearch || config.quickPaste) {
      installPinned(root.expandedViewModel, root.delegationModel);
    } else {
      clearPinned();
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
      });
    }
    apply();
    S.subs.push({ dispose: function () { itemSubs.forEach(function (s) { s.dispose(); }); itemSubs = []; } });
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
  if (!hidden.length && !config.keepScale && !config.pinnedView && !config.clipboardSearch && !config.quickPaste &&
      (!config.itemScale || config.itemScale === 100)) {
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

// Only bounded option indexes and an optional RGB value cross the bridge.
// Stored data is validated again on read, before inserting it in the script.
bool ValidThemeOptions(std::wstring_view value) {
    return value.size() <= 32 &&
           value.find_first_not_of(L"0123456789abcdef.") == std::wstring_view::npos;
}

std::wstring ThemeOptions(std::wstring_view theme) {
    wchar_t value[33]{};
    if (!g_previewStoragePrefix.empty() && IsTheme(theme) &&
        Wh_GetStringValue(PreviewStorageName(L"Theme." + std::wstring(theme)).c_str(),
                          value, ARRAYSIZE(value)) && ValidThemeOptions(value)) {
        return value;
    }
    return {};
}

std::wstring HandlePreviewStoreMessage(std::wstring_view message) {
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
        if (op == L"hello") {
            ok = !g_previewStoragePrefix.empty();
            reply.Insert(L"labels", PreviewLabelsObject());
        } else if (op == L"theme") {
            auto id = request.GetNamedString(L"id");
            auto value = request.GetNamedString(L"label");
            if (g_previewStoragePrefix.empty() || !IsTheme(id) || !ValidThemeOptions(value)) return {};
            auto name = PreviewStorageName(L"Theme." + std::wstring(id));
            ok = Wh_SetStringValue(name.c_str(), value.c_str());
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
            config.insert(config.size() - 1, L",themeOptions:'" + ThemeOptions(g_theme) + L"'");
            try {
                using namespace winrt::Windows::UI::ViewManagement;
                UISettings ui;
                if (ui.GetColorValue(UIColorType::Background).R > 127)
                    config.insert(config.size() - 1, L",lightTheme:true");
                if (ui.AdvancedEffectsEnabled()) config.insert(config.size() - 1, L",effects:true");
                if (ui.AnimationsEnabled()) config.insert(config.size() - 1, L",animations:true");
            } catch (...) {
                // Keep opaque surfaces and disable transitions on older hosts.
            }
        }
        config.insert(config.size() - 1, std::wstring(L",labelToken:'") + token +
                      L"',labels:" + PreviewJson(PreviewLabelsObject()));
    }
    return BuildScript(config);
}

// Runs each time the panel opens (TryShow): sets whether only pinned items are
// shown, clears any previous search query, and asks the search box to take
// focus when the Clipboard view is open. May run before the main script has
// installed (both share window.__winvPanelTweaks).
std::wstring PanelOpenScript(bool pinnedOnly) {
    return std::wstring(LR"JS((function (on) {
  var S = window.__winvPanelTweaks || (window.__winvPanelTweaks = { subs: [], changed: {} });
  if (S.themeDialog) S.themeDialog();
  S.pinnedOnly = on;
  S.focusPinned = on;
  S.query = '';
  if (S.queryObs) S.queryObs('');
  S.pasteChord = null;
  S.focusSearch = true;
  S.focusSearchUntil = Date.now() + 250;
  if (S.pinnedPass) S.pinnedPass();
})()JS") +
           (pinnedOnly ? L"true" : L"false") + L")";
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

void ApplyScript(wuxc::WebView const& webView) {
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

// pageAbi is the ExpressiveSuggestionUIPage the hook was called for.
void TrackPanelWebView(void* pageAbi) {
    if (g_unloading || g_webView.get()) {
        return;
    }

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
                auto reply = HandlePreviewStoreMessage(std::wstring(kPreviewNotifyPrefix) + std::wstring(payload));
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
    g_webView = winrt::make_weak(webView);
    g_panelThreadId = GetCurrentThreadId();
    Wh_Log(L"Found the panel's WebView on thread %u", GetCurrentThreadId());

    // The page may already be loaded.
    ApplyScript(webView);
}

void WINAPI ApplyScriptOnPanelThread(PVOID) {
    if (auto webView = g_webView.get()) ApplyScript(webView);
}

// Detaches from the WebView and runs the given script, which stops the label
// queue and undoes the page tweaks. A message the page sends after the bridge
// is revoked only navigates the hidden frame, and its request times out.
void WINAPI ReleaseWebViewOnPanelThread(PVOID param) {
    auto const& script = *static_cast<std::wstring const*>(param);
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
    }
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
thread_local bool t_inResetControlSize = false;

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
void WINAPI ResetControlSize_Hook(void* pThis, wf::Size size) {
    int widthPercent = g_panelWidthPercent;
    int heightPercent = g_panelHeightPercent;
    Wh_Log(L"ResetControlSize %.1f x %.1f, scale %d%% x %d%%", size.Width,
           size.Height, widthPercent, heightPercent);
    bool resized = widthPercent != 100 || heightPercent != 100;
    if (resized) {
        if (size.Width < 0) {
            size = {kDefaultPanelWidth, kDefaultPanelHeight};
        }
        size.Width *= widthPercent / 100.0f;
        size.Height *= heightPercent / 100.0f;
    }

    g_requestedWidth = resized ? size.Width : 0;
    g_requestedHeight = resized ? size.Height : 0;
    t_inResetControlSize = true;
    ResetControlSize_Original(pThis, size);
    t_inResetControlSize = false;

    try {
        TrackPanelWebView(pThis);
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

    try {
        if (auto webView = g_webView.get(); webView && !g_unloading) {
            RunScript(webView, PanelOpenScript(ConsumePinnedViewRequest()));
        }
    } catch (...) {
        Wh_Log(L"TryShow error %08X", winrt::to_hresult());
    }
}

// TextInputViewAvailableSize starts with two Windows::Foundation::Size, both
// holding the available size.
struct AvailableSize {
    wf::Size size[2];
};

using AvailableSizeLookup_t = HRESULT(WINAPI*)(void* pThis,
                                               int key,
                                               AvailableSize* result);
AvailableSizeLookup_t AvailableSizeLookup_Original;
HRESULT WINAPI AvailableSizeLookup_Hook(void* pThis,
                                        int key,
                                        AvailableSize* result) {
    HRESULT hr = AvailableSizeLookup_Original(pThis, key, result);
    if (t_inResetControlSize) {
        g_panelPositionType = key;
    }
    if (FAILED(hr) || key != g_panelPositionType || g_requestedWidth <= 0 ||
        (g_panelWidthPercent == 100 && g_panelHeightPercent == 100)) {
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
    };
    // clang-format on
    if (!WindhawkUtils::HookSymbols(module, textInputDllHooks,
                                    ARRAYSIZE(textInputDllHooks))) {
        Wh_Log(L"Couldn't hook TextInput.dll, the panel can't grow past its "
               L"default size");
        return false;
    }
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
    };
    // clang-format on
    if (!WindhawkUtils::HookSymbols(module, inputAppDllHooks,
                                    ARRAYSIZE(inputAppDllHooks))) {
        Wh_Log(L"Couldn't hook InputApp.dll, the panel can't be changed");
        return false;
    }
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
    if (!inputApp || !textInput) {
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
