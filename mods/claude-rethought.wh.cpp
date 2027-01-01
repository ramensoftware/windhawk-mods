// ==WindhawkMod==
// @id              claude-rethought
// @name            Claude, Rethought
// @description     A warmer redesign of the Claude app, with optional glass throughout
// @version         1.0
// @author          stephenrblake
// @github          https://github.com/stephenrblake
// @include         *\WindowsApps\Claude_*\app\claude.exe
// @architecture    amd64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Claude, Rethought

| Before | After |
|:---:|:---:|
| [![The original Claude app in dark mode, with plain dark gray panels](https://raw.githubusercontent.com/stephenrblake/claude-rethought/main/screenshots/claude-original-dark.png)](https://raw.githubusercontent.com/stephenrblake/claude-rethought/main/screenshots/claude-original-dark.png) | [![The Claude app in dark mode, showing Claude Code with a colorful wallpaper visible through the sidebar, the conversation and the message box, and a colored badge on each project](https://raw.githubusercontent.com/stephenrblake/claude-rethought/c9e2ae6aa0a35559b58d3f754944d92654101b6a/screenshots/claude-rethought-glass-dark-2.webp)](https://raw.githubusercontent.com/stephenrblake/claude-rethought/c9e2ae6aa0a35559b58d3f754944d92654101b6a/screenshots/claude-rethought-glass-dark-2.webp) |

A redesign of the Claude app for Windows that looks more like Claude, with optional glass throughout. Unofficial, and not made by Anthropic.

The mod has two halves, and you can use either one without the other:

- **The redesign** brings Anthropic's typefaces, warm colors and a bit of character to the whole app.
- **Transparency** lets your desktop show through the sidebar, chat, menus and dialogs.

With **Transparency** off:

| Light | Dark |
|:---:|:---:|
| [![The Claude app in light mode, in solid cream and tan](https://raw.githubusercontent.com/stephenrblake/claude-rethought/738a29c0268e84046a306a534351da1c10036514/screenshots/claude-rethought-solid-light.png)](https://raw.githubusercontent.com/stephenrblake/claude-rethought/738a29c0268e84046a306a534351da1c10036514/screenshots/claude-rethought-solid-light.png) | [![The Claude app in dark mode, in solid warm brown-gray](https://raw.githubusercontent.com/stephenrblake/claude-rethought/738a29c0268e84046a306a534351da1c10036514/screenshots/claude-rethought-solid-dark.png)](https://raw.githubusercontent.com/stephenrblake/claude-rethought/738a29c0268e84046a306a534351da1c10036514/screenshots/claude-rethought-solid-dark.png) |

## Getting started

1. In Windows Settings, turn on **Transparency effects**.
2. Install the mod in [Windhawk](https://windhawk.net/) and open Claude.
3. If nothing changes, quit Claude fully, from the tray too, and reopen it.

Saving settings updates open windows.

- **Just the redesign:** turn off **Transparency**. Everything becomes solid, and the rest of the look stays.
- **More or less glass:** change **Sidebar opacity** and **Chat opacity**. At 100, they're solid.

## The redesign

### Title and Clawd

A large "Claude" or "Claude Code" heads the sidebar, beside the Claude starburst or Clawd, the Claude Code character. Switch between Chat and Code, and Clawd helps change the title. He might type it on his laptop, push it away or fetch a bulldozer.

For something quieter, set **Switching between Chat and Code** to the quick slide: "Code" just slides out from under "Claude", and back.

You can also pick him up and drop him somewhere. He'll find his own way home.

Choose the title's color, logo, cursor and animation speed. The animations stay off if Windows animation effects are off.

### Type and color

- **Anthropic Sans everywhere** replaces the Windows system font.
- **Serif sidebar**, **Serif menus and dialogs** and **Serif headings in replies** use Anthropic Serif, each with its own switch. Only the headings start on.
- The open chat's title is set in Anthropic Serif.
- **Color tone** replaces plain white and gray with Anthropic's ivory and near-black, or something warmer: oat and brown-gray, or cream and cocoa. Each has a light and a dark version.
  When nothing is see-through, because Transparency or Windows' Transparency effects are off, it tunes the colors as a set, like Claude's earlier design: the sidebar a step darker than the chat, warm ink for the sidebar, replies and title, and warm borders and menus.

The mod uses the fonts that come with the Claude app. For serif replies, choose the serif chat font in Claude's own settings.

### Layout

- **Empty title bar** clears the top of the window, leaving the sidebar's buttons, a compact Chat and Code switch, and the window controls.
- **Raised chat panel** sets the chat in its own panel with a rounded corner.
- **Refined sidebar** and **Refined menus** adjust type, spacing and colors.
- **Plan usage in the title bar** shows the usage from the sidebar's plan wheel and when it resets, read from what Claude already shows. A dot beside it turns from green to yellow to red as you use more. Click it for Claude's usage card. It needs the empty title bar.
- **Project sidebar** gives each project in Code a color and a bigger heading, and marks its chats, on the left in bold when one needs you or has finished, and on the right while Claude or only its agents are working. The open chat's highlight is softer, in Chat too.
- **Compact mode** tightens rows and gaps in the sidebar, menus and the floating session panel.
- **Thinking shimmer** (off at first) brings back the light that sweeps across status text while Claude works.
- **No outlines** replaces thin borders with soft shadows and faint fills.
- **Scrollbars** can auto-hide, be larger, or both, and then have no arrows. Both is the default.

All of these except **Thinking shimmer** start on. You can also change the sidebar's text size and the message box's corners.

Chats opened in their own window get the same look.

## Transparency

**Transparency** is the main switch. While it's off, the settings below have no effect, except that **Blur behind dialogs** still chooses between a plain veil over the window and, at 0, Claude's own dark backdrop.

With **Transparency effects** off in Windows, dialogs and menus are solid. So is everything else, unless **Color tone** is Claude's own. With **Animation effects** off, Clawd stays still.

| Setting | Starts at | What it does |
|---|---|---|
| Glass | Claude's own | Keeps the app's Mica, or uses Acrylic, Mica or Mica Alt |
| Sidebar opacity | 50% | 0 is clear and 100 is solid |
| Chat opacity | 70% | Goes down to 40% |
| Page opacity | 80% | Library, Plugins and similar pages. In a split view they use Chat opacity |
| Code opacity | 100% | Files and code in the Code tab's side panels. Added over the chat's color, so never clearer than the chat |
| Menu opacity | 55% | Blurs what's behind. Needs **Refined menus** |
| Dialog opacity, with blur | 85% | Only while the blur behind dialogs is on |
| Message box opacity | 65% | Goes down to 30% |
| Blur behind dialogs | 8 px | Blurs the window instead of darkening it. 0 keeps Claude's own dark backdrop |

Works well with [DWMBlurGlass](https://github.com/Maplespe/DWMBlurGlass). Leave **Glass** on Claude's own to use it.

## Compatibility

Needs Windows 11 22H2 or later and the x64 Microsoft Store version of Claude.

The mod changes how the app looks while it runs. It doesn't change the app's files. Permission requests keep their wording and buttons. With **Transparency** on, their card is a little see-through over a heavy blur, so what's behind never shows as words. A Claude update can break some of the styling until the mod catches up.

## How it works

The mod runs inside Claude's main process. Once Claude has started, it:

- sets the window's glass and lets it show through,
- adds a style sheet to each page, and
- runs small scripts for the title, Clawd, the project sidebar and the usage indicator, kept apart from Claude's own scripts, except for one small lookup for the project sidebar that only reads.

Your settings reach these over a local pipe that only Claude, running as you, can open. Nothing is downloaded and nothing is sent anywhere: the usage indicator only reads what Claude already shows on screen. To tell agents from replies, the project sidebar also reads whether each working chat is replying, is idle and has background work, from the data Claude has already loaded in its page. Turning the mod off or removing it undoes everything in the open windows.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Transparency: true
  $name: Transparency
  $description: Turn this off for solid colors everywhere, with the rest of the look unchanged. The opacity settings then do nothing.
- Glass: system
  $name: Glass
  $options:
  - system: Keep Claude's own (Mica, or DWMBlurGlass if you use it)
  - acrylic: Acrylic (blurs the windows behind)
  - mica: Mica (tinted by the wallpaper)
  - tabbed: Mica Alt (stronger wallpaper tint)
- ColorTone: classic
  $name: Color tone
  $description: The colors of the app in light and dark mode. With transparency on, they tint the glass.
  $options:
  - classic: Classic (Anthropic's ivory and near-black)
  - medium: Medium (oat and brown-gray)
  - warm: Warm (cream and cocoa)
  - claude: Claude's own (white and gray)
- FloatingPanel: true
  $name: Raised chat panel
  $description: Sets the chat in its own panel, with a rounded corner beside the sidebar.
- Borderless: true
  $name: No outlines
  $description: Takes the thin outlines off the message box, cards, code blocks, menus and dialogs. Soft shadows and faint fills set them apart instead. Text fields, selected items and permission prompts keep theirs.
- ComposerRadius: 18
  $name: Message box corners (px)
  #! $min: 8
  #! $max: 28
  #! $format: slider
- SidebarOpacity: 50
  $name: Sidebar opacity (%)
  $description: 0 is clear glass and 100 is solid.
  #! $min: 0
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
- ChatOpacity: 70
  $name: Chat opacity (%)
  $description: 100 is solid. The lowest is 40, to keep text readable.
  #! $min: 40
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
- PageOpacity: 80
  $name: Page opacity (%)
  $description: Full pages such as Library, Plugins and Scheduled. Their cards keep their own color, so the page itself can show more glass than a solid page. In a split view, they use Chat opacity.
  #! $min: 30
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
- CodeOpacity: 100
  $name: Code opacity (%)
  $description: Files and code in the Code tab's side panels. Starts solid, so code is easy to read. It adds to the chat's color, so it's never clearer than Chat opacity.
  #! $min: 30
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
- MenuOpacity: 55
  $name: Menu opacity (%)
  $description: For the refined menus. What is behind them is blurred.
  #! $min: 30
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
  #!   FineMenus: [true]
- DialogOpacity: 85
  $name: Dialog opacity, with blur (%)
  $description: Used only while the blur behind dialogs is above 0.
  #! $min: 30
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
  #! $hideIf:
  #!   DialogBlur: [0]
- ComposerOpacity: 65
  $name: Message box opacity (%)
  $description: 100 is solid. It stays solid while Transparency is off.
  #! $min: 30
  #! $max: 100
  #! $format: slider
  #! $showIf:
  #!   Transparency: [true]
- Logo: clawd
  $name: Logo beside the title
  $options:
  - clawd: Starburst, with Clawd in Code (the starburst morphs into him)
  - burst: Starburst
  - none: None
- TitleColor: ink
  $name: Sidebar title color
  $options:
  - ink: Ink (near-black, as on claude.com)
  - clay: Clay (Claude's orange)
- TitleSwitch: clawd
  $name: Switching between Chat and Code
  $options:
  - clawd: Animated, with "Code" typed out, and Clawd's acts when he's the logo
  - slide: A quick slide, "Code" coming out from under "Claude"
- TitleCursor: block
  $name: Cursor when "Code" is typed
  $description: Only for the animated switch.
  $options:
  - block: Block, like a terminal
  - bar: Thin line
  - none: No cursor
  #! $showIf:
  #!   TitleSwitch: [clawd]
- TitleSpeed: 100
  $name: Title animation speed (%)
  $description: For both switch styles. At 100, Clawd takes two to four seconds and the slide a fifth of a second. Higher is faster.
  #! $min: 50
  #! $max: 200
  #! $format: slider
- FineSidebar: true
  $name: Refined sidebar
  $description: Sets the sidebar's type, spacing and colors the way Anthropic's own site does.
- SidebarText: 14
  $name: Sidebar text size (px)
  $description: Needs the refined sidebar. Claude's own size is 14.
  #! $min: 12
  #! $max: 18
  #! $showIf:
  #!   FineSidebar: [true]
- ProjectSidebar: true
  $name: Project sidebar
  $description: In Code, gives each project a color and a bigger heading, lines its chats up under it, and marks its chats, on the left in bold when one needs you or has finished, and on the right while Claude or only its agents are working. The open chat's highlight is softer, in Chat too.
- CompactMode: true
  $name: Compact mode
  $description: Shorter rows and less space between groups in the sidebar, in popup and right-click menus, and in the floating session panel (Environment, Connectors, Outputs), so more fits.
- FineMenus: true
  $name: Refined menus
  $description: Gives popup and right-click menus the sidebar's type, spacing and colors.
- DialogBlur: 8
  $name: Blur behind dialogs (px)
  $description: Blurs the window behind an open dialog in place of darkening it. Without transparency, a plain veil dims it in dark mode and lightens it in light mode instead. 0 keeps Claude's dark backdrop.
  #! $min: 0
  #! $max: 24
  #! $format: slider
- BrandFont: true
  $name: Anthropic Sans everywhere
  $description: Replaces the system font (Segoe UI) throughout the app. Claude's accessibility fonts are left alone.
- SidebarSerif: false
  $name: Serif sidebar
  $description: Sets the sidebar's text in Anthropic Serif, to match the title.
- PopupSerif: false
  $name: Serif menus and dialogs
  $description: Sets popup menus and dialogs in Anthropic Serif too.
- SerifHeadings: true
  $name: Serif headings in replies
  $description: Large headings only. Small ones stay in the sans font.
- Shimmer: false
  $name: Thinking shimmer
  $description: The light that sweeps across "Thinking" and other status text while Claude works. Off keeps the text still.
- Scrollbars: both
  $name: Scrollbars
  $description: Every choice but Claude's own also removes the arrows.
  $options:
  - both: Auto-hide and larger
  - autohide: Auto-hide (shows while you scroll or point at it)
  - larger: Larger (4 pixels thicker)
  - claude: Claude's own
- EmptyTitleBar: true
  $name: Empty title bar
  $description: Keeps the top of the window clear, except for the sidebar's buttons and the window's own. The chat's title and any side panel tabs move down a row. Turn this off to run the chat panel up to the top, without the rounded corner. Needs the raised chat panel.
  #! $showIf:
  #!   FloatingPanel: [true]
- PlanUsage: true
  $name: Plan usage in the title bar
  $description: Shows the plan usage from the sidebar's wheel and when it resets, read only from what Claude already shows. Click it for Claude's usage card. Needs the empty title bar.
  #! $showIf:
  #!   EmptyTitleBar: [true]
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <sddl.h>
#include <algorithm>
#include <atomic>
#include <initializer_list>
#include <random>
#include <string>
#include <string_view>

// V8 entry points exported by the app. Local handles are one pointer wide, and
// MaybeLocal results use the caller's buffer (MS x64 ABI).
using Handle = void*;
using RunScript = Handle* (*)(void*, Handle*, Handle);
using RunScriptWithOptions = Handle* (*)(void*, Handle*, Handle, Handle);
using GetIsolate = void* (*)();
using NewString = Handle* (*)(Handle*, void*, const char*, int, int);
using CompileScript = Handle* (*)(Handle*, Handle, Handle, void*);
using ValuePredicate = bool (*)(Handle);
using CallFunction = Handle* (*)(void*, Handle*, void*, Handle, Handle, int, Handle*);
// Claude's main process mostly calls this older overload. Electron's other
// builds route more calls through the isolate one, so hook both.
using CallFunctionOld = Handle* (*)(void*, Handle*, Handle, Handle, int, Handle*);

ValuePredicate g_isTrue, g_terminating;
CallFunction g_call;
RunScript g_run;
RunScriptWithOptions g_runWithOptions;
GetIsolate g_getIsolate;
NewString g_newString;
CompileScript g_compileScript;
void* g_callTarget;

CallFunctionOld g_callOld;
void* g_callOldTarget;
std::atomic<ULONGLONG> g_nextAttempt = 0;

thread_local bool g_runningHook = false;
std::atomic<bool> g_stopping = false, g_connected = false;
SRWLOCK g_installLock = SRWLOCK_INIT;
HANDLE g_pipe = INVALID_HANDLE_VALUE;
HANDLE g_stop, g_changed, g_worker;
std::string g_bootstrap;

// The mod's own script, run once in the app's main process (Electron). It sets the
// window's material and keeps its background clear, adds the mod's CSS to Claude's
// pages, and runs the mod's page scripts in an isolated world: the logo, the slide,
// the switch drawing, the usage chip and the glass tints. One small read runs in the
// page's own world: see "facts", which looks up three values for each working chat. It also listens for a few
// window messages to tell when the title bar is pressed. Everything is in this file:
// nothing is downloaded, and nothing is sent anywhere. Settings come in over a local
// pipe from Windhawk, and closing that pipe undoes everything.
constexpr char kLive[] = R"LIVE(function (electron, socket) {
  const { app, webContents, BrowserWindow, nativeTheme, webFrameMain } = electron;
  const pages = new Map(), windows = new Map();
  let closed = false, settings, input = '';

  // A chat in a window of its own is a blank page that Claude's main page draws into.
  // Its address says nothing, so look for Claude's layout in it. Other blank pages stay
  // as they are.
  const pops = new WeakSet();
  const isBlank = c => ['', 'about:blank', 'data:text/html,%3C!doctype%20html%3E'].includes(c.getURL());
  const popped = `new Promise(done => {
    const find = () => { if (document.querySelector('html[data-dframe] .dframe-root[data-popout]')) end(true); };
    const end = found => { eye.disconnect(); clearTimeout(limit); done(found); };
    const eye = new MutationObserver(find), limit = setTimeout(end, 30000, false);
    eye.observe(document, { subtree: true, childList: true, attributeFilter: ['data-dframe', 'data-popout'] });
    find();
  })`;
  function seek(c) {
    const state = pages.get(c);
    if (!state || state.seeking || !isBlank(c)) return;
    const mine = state.seeking = {};
    c.executeJavaScriptInIsolatedWorld(1907, [{ code: popped }]).catch(() => false).then(found => {
      if (state.seeking !== mine) return;
      state.seeking = undefined;
      if (!found || closed || c.isDestroyed()) return;
      pops.add(c);
      apply(c);
    });
  }
  const isPage = c => {
    if (pops.has(c)) return true;
    try {
      const u = new URL(c.getURL());
      return (u.protocol === 'app:' && u.host === 'localhost') || u.origin === 'https://claude.ai';
    } catch { return false; }
  };
  // The color tones, each as [light, dark]. Classic is built on Anthropic's published
  // colors: #faf9f5, #e8e6dc, #141413 and #d97757. "ink" is for menus and boxes, "soft" and
  // "quiet" for smaller text, "wait", "done" and "rest" for the project sidebar's marks.
  const tones = [null, {
    side: ['#f0eee6', '#141413'], chat: ['#faf9f5', '#1c1c1a'], paper: ['#fefdfb', '#292926'],
    sheet: ['#f4f1e9', '#292926'], ask: ['#f1ede3', '#292926'], field: ['#fffefb', '#44443f'],
    bubble: ['#e8e6dc', '#31312d'], glassy: ['#b59c6640', '#ecdcb824'],
    text: ['#141413', '#e8e6dc'], ink: ['#30302e', '#e8e6dc'], title: ['#30302e', '#dcd9ce'], soft: ['#5e5d59', '#b0aea5'],
    name: ['#3d3d3a', '#c6c4ba'], quiet: ['#66645c', '#949289'], lit: ['#3d3d3a', '#f0eee6'], litQuiet: ['#66645c', '#cbc9c0'],
    link: ['#b95532', '#d97757'], wait: ['#a86400', '#f5c04a'], done: ['#358a50', '#5fb87a'], rest: ['#77746c', '#a8a69e'],
  }, {
    side: ['#efe9dd', '#1b1715'], chat: ['#f9f5ef', '#26201d'], paper: ['#fefcf8', '#322b27'],
    sheet: ['#f4eee5', '#322b27'], ask: ['#f1e9de', '#322b27'], field: ['#fffdf9', '#4d433d'],
    bubble: ['#efe9dd', '#3a322d'], glassy: ['#b08a5c40', '#eccfb224'],
    text: ['#302b27', '#eae3dd'], ink: ['#302b27', '#eae3dd'], title: ['#3a332e', '#dfd7d0'], soft: ['#655c54', '#b5aaa2'],
    name: ['#3e3732', '#cac0b9'], quiet: ['#696058', '#9f938b'], lit: ['#3e3732', '#f1eae4'], litQuiet: ['#696058', '#cfc5be'],
    link: ['#b65331', '#e28360'], wait: ['#a86400', '#f5c04a'], done: ['#358a50', '#5fb87a'], rest: ['#7a6f66', '#aca097'],
  }, {
    side: ['#ebdfcf', '#1d1412'], chat: ['#f7efe3', '#291d1a'], paper: ['#fdf9f1', '#372824'],
    sheet: ['#f2e8da', '#372824'], ask: ['#efe4d4', '#372824'], field: ['#fffbf4', '#523e38'],
    bubble: ['#ebdfcf', '#402e29'], glassy: ['#ad7f4f40', '#efc4ae24'],
    text: ['#352a22', '#f0e2da'], ink: ['#352a22', '#f0e2da'], title: ['#40332c', '#e4d4cb'], soft: ['#64534a', '#bda69b'],
    name: ['#433730', '#d2bdb3'], quiet: ['#675748', '#a88f85'], lit: ['#433730', '#f4e8e1'], litQuiet: ['#675748', '#d5c3ba'],
    link: ['#a94b2a', '#e58763'], wait: ['#a35f00', '#f5c04a'], done: ['#2f8349', '#5fb87a'], rest: ['#7d6b5c', '#b39c91'],
  }];
  const toned = s => tones[s.warm] ? `html[data-dframe] { ${Object.entries(tones[s.warm]).map(([name, [light, dark]]) => `--wt-${name}: light-dark(${light}, ${dark});`).join(' ')} }` : '';
  // Colors that several rules share: the paper of menus and boxes, the warmer paper
  // of dialogs and of question cards, the text, and the hairline around floating parts.
  // Each has a color of its own for when the tone is Claude's own.
  const paperTone = 'var(--wt-paper, light-dark(#fdfcf9, #2a2927))', sheetTone = 'var(--wt-sheet, light-dark(#f4f1e9, #2a2927))',
    askTone = 'var(--wt-ask, light-dark(#f1ede3, #2a2927))', inkTone = 'var(--wt-ink, light-dark(#30302e, #e8e6dc))',
    softTone = 'var(--wt-soft, light-dark(#5e5d59, #b0aea5))',
    edgeLine = 'var(--wh-edge, light-dark(#1414131a, #faf9f51f))';
  const holds = (view, c) => view.webContents === c || (view.children || []).some(v => holds(v, c));
  const ownerOf = c => BrowserWindow.getAllWindows().find(w => !w.isDestroyed() &&
    (w.webContents === c || holds(w.contentView, c)));

  // The window's own page keeps its startup outline of the sidebar behind the app,
  // where only a solid sidebar would hide it.
  const ground = `html, body, body::before, #root {
  background: transparent !important;
}
#boot-placeholder-sidebar { display: none !important; }`;
  // The Code tab paints its tiles, its scrolling transcript and that transcript's
  // gutter with one variable, over the chat color. Clear it, except on a tile
  // that is being dragged across others.
  const pane = 'html[data-dframe] .dframe-root:not([data-engine-glass])';
  // Not the container of Claude's question card, which only asks you to choose an answer.
  const asked = ':not([data-approval-prompt]:has([data-cds="AskUserQuestion"][data-ask-user-input-banner]):not(:has([data-approval-prompt], .epitaxy-approval-card)))';
  // How much color to add over the chat's own to reach the opacity of a full page.
  const wash = s => Math.max(0, Math.round(100 - (100 - s.page) / (100 - s.chat) * 100));
  const code = s => `
${pane} [data-tiles-viewport] {
  --tile-shell-ground: transparent !important;
  --tile-page-ground: transparent !important;
}
${pane} .tiles-shell.is-moving { --tile-shell-ground: var(--df-bg-page) !important; }
/* Claude hides the line between two panels by giving it the page's solid color. Over glass
   that is a black line, which stops where the panels do, below the top bar. */
${pane} .tiles-shell:not(.is-moving, .tiles-overlay-shell) { border-color: transparent !important; }
/* A panel below the top bar: the line beside it curves into a round corner and runs along
   its top, instead of stopping dead under the bar. */
${pane}:not([data-panes-to-top]) [data-tile-divider][data-orientation="vertical"]::before { top: 12px !important; height: auto !important; border-color: light-dark(#1f1e1d1f, #faf9f51f) !important; }
${pane}:not([data-panes-to-top]) .tiles-shell[data-after-line-x]:not([data-after-line-y], .is-moving, .tiles-overlay-shell) { position: relative; }
${pane}:not([data-panes-to-top]) .tiles-shell[data-after-line-x]:not([data-after-line-y], .is-moving, .tiles-overlay-shell)::after {
  content: ""; position: absolute; inset: 0 0 auto -1px; height: 12px; pointer-events: none;
  border: solid light-dark(#1f1e1d1f, #faf9f51f); border-width: 1px 0 0 1px; border-top-left-radius: 12px;
}
/* Side panels: the tile, the panel, its tab strip and the code editor. Line
   numbers stay solid where code can scroll sideways under them. */
${pane} .tiles-shell:not(.is-moving, .tiles-overlay-shell),
${pane} .tiles-shell:not(.is-moving, .tiles-overlay-shell) :is([data-pane-root], [data-pane-strip-ground], .cm-editor),
${pane} .tiles-shell:not(.is-moving, .tiles-overlay-shell) .cm-editor:has(.cm-lineWrapping) .cm-gutters {
  background: transparent !important;
}
/* Files and code in those panels: solid at first, so code is easy to read. */
${pane} .tiles-shell:not(.is-moving, .tiles-overlay-shell) :is([data-file-viewer], .cm-editor:not([data-file-viewer] *)) {
  background: ${s.codeOpacity < 100 ? `color-mix(in srgb, var(--df-bg-page, var(--cds-surface-1)) ${s.codeOpacity}%, transparent)` : 'var(--df-bg-page, var(--cds-surface-1))'} !important;
}
/* Tabs in Code's panels, such as an open file's: Claude draws each tab's rounded shape
   as a layer under it. That layer takes the message box's see-through warm color; the
   tab keeps its shape, outline and hover. */
${pane} [data-view-tab-bar] [data-vtb-underlay] {
  /* Claude forces this layer's color from its own style layer, which outranks any
     forced color here. It names the color by --cds-surface-1, so that is what changes. */
  --cds-surface-1: ${s.box < 100 ? `color-mix(in srgb, var(--cds-surface-popover) ${s.box}%, transparent)` : 'var(--cds-surface-popover)'};
}
/* An open Chat conversation. Text scrolls under its message box, and a blur
   leaves that text sharp in a transparent window, so keep that strip solid at first. */
${pane} [data-claude-chat-column][data-autoscroll-container] { background: transparent !important; }
${pane} [data-chat-input-container][data-chat-input-conversation] {
  animation: wh-shown 1ms;
  --wh-dock: var(--df-bg-page, var(--cds-surface-1));
  background: linear-gradient(transparent, var(--wh-dock) 23px) !important;
}
/* Once the page script has measured the box, the messages fade out as they reach
   it instead, and the strip goes. Scrolling moves the fade, so no script runs. */
${pane} [data-chat-input-container][data-wh-dock] { --wh-ground: var(--cds-page-bg); background: none !important; }
${pane} [data-chat-input-container][data-wh-dock] > * { --cds-page-bg: transparent; --cds-ground: transparent; }
${pane} [data-chat-input-container][data-wh-dock] [data-approval-prompt] { --cds-page-bg: var(--wh-ground); --cds-ground: var(--wh-ground); }
/* Pages such as Plugins. Their color covers the whole panel, scrollbar and all.
   Claude's frame for a page that holds no conversation is cleared at once: what
   scrolls, the page placed in it, and the bar and the empty strip at its top. The page
   script then finds any other part painted in the page's color, once the page has settled. */
${pane} :is(.dframe-pane-scroller:has(> [data-route-outlet]:not([data-holds-transcript])), [data-route-outlet]:not([data-holds-transcript]) > [class*="bg-surface-"], [data-route-outlet]:not([data-holds-transcript]) :is(.dframe-header, .dframe-row-over-unpinned-header)):not([data-approval-prompt], [data-approval-prompt] *) { background: transparent !important; }
${pane} [data-wh-fill~="self"], ${pane} [data-wh-fill~="before"]::before, ${pane} [data-wh-fill~="after"]::after { background: transparent !important; }
${pane} [data-wh-line] { opacity: 0 !important; }
/* The line under a row of tabs, such as Library's, a little softer. */
${calm} :is([role="tablist"], [data-orientation][data-variant="underline"]) {
  --cds-border-line: light-dark(#1f1e1d14, #faf9f50f);
  --cds-border-line-muted: light-dark(#1f1e1d0d, #faf9f50a);
}
/* Recents' date headings (Today, Yesterday) are table header cells that stick. They
   are named by Claude, so they don't wait on the scan. */
${pane} :is([data-wh-band], th[data-recents-day]) { position: relative !important; top: auto !important; background: transparent !important; }
/* Pages that aren't a conversation, such as Plugins or Library, take Page opacity. A new
   chat is laid out like one of them, but it's a chat and keeps Chat opacity. So does a
   split view, where a page and a chat share the panel. */
${pane} > main.dframe-content > .dframe-content-inner.dframe-content-inner:is(:has([data-wh-fill]), :has(.dframe-pane-scroller > [data-route-outlet]:not([data-holds-transcript]))):not(:has(.dframe-pane ~ .dframe-pane, [data-new-page-scroll-column])) {
  background: color-mix(in srgb, var(--cds-page-bg) ${s.page}%, transparent) content-box !important;
}
/* Bars at their top, such as the one with Explore, let what scrolls show through
   and rely on a blur that a see-through window doesn't get. Fade it out there. */
${pane} .dframe-content-inner :is([data-cds-part="toolbar-ground"], .cds-page-body, [data-scrolls-under-page-header]) { animation: wh-shown 1ms; }
${pane} [data-wh-veils] { background: transparent !important; }
${pane} [data-wh-veils] :is([data-cds-part="page-header-ground"], [data-cds-part="toolbar-ground"]) { opacity: 0 !important; }
@property --wh-veil { syntax: "<length>"; inherits: false; initial-value: 0px; }
@keyframes wh-veil { from { --wh-veil: 0px; } to { --wh-veil: 100000px; } }
${pane} [data-wh-veil] {
  mask: linear-gradient(transparent calc(var(--wh-veil) - var(--wh-drop, 0px)), #000 calc(var(--wh-veil) - var(--wh-drop, 0px) + min(14px, var(--wh-veil)))) repeat-x !important;
  mask-clip: no-clip !important;
  animation: wh-veil linear both !important;
  animation-timeline: scroll(nearest block) !important;
  animation-range: 0px 100000px !important;
}
/* One line under the tabs, all the way across, scrolled or not. */
${pane} .dframe-content-inner [data-cds="Page"] [data-cds-part="header-column"]:has([data-cds-part="tabs-row"] [data-orientation][data-variant="underline"]) ~ [data-cds-part="line"] {
  visibility: visible !important;
  opacity: 1 !important;
  height: 0 !important;
  background: transparent !important;
}
@property --wh-cut { syntax: "<length>"; inherits: false; initial-value: 1000000px; }
@keyframes wh-cut { from { --wh-cut: var(--wh-from); } to { --wh-cut: var(--wh-to); } }
${pane} [data-wh-fades] {
  mask: linear-gradient(#000 calc(100% - 24px), transparent) top / 100% max(0px, var(--wh-cut)) no-repeat !important;
  animation: wh-cut linear both !important;
  animation-timeline: scroll(nearest block) !important;
}
${pane} .epitaxy-titlebar [data-cds-part="toolbar-ground"] {
  background-color: transparent !important; /* Its blur stays. */
}
/* Solid strips hid the text that scrolls under the message box. Fade the text
   out there instead, as Claude's own glass does. Permission cards stay solid. */
${pane} :is(.engine-veil-host, [data-side-session-pane]) :is([data-docked-column-backing], [data-docked-column-edge], [data-transcript-fade-strip]) {
  background: transparent !important;
}
${pane} [data-code-composer-column] { --epitaxy-transcript-surface: transparent; }
/* While something is docked above the message box, such as Thinking or a queued
   message, Claude paints the box's ground and a fade above the docked rows in the solid
   page color. Clear: the conversation already fades out before it reaches them. */
${pane} [data-cds-dock-masked] :is([data-cds="ChatComposer"], .in-data-cds-dock-masked\\:bg-ground):not([data-approval-prompt] *) { background-color: transparent !important; }
${pane} [data-cds-dock-masked] .in-data-cds-dock-masked\\:cds-dock-fade:not([data-approval-prompt] *)::before { background-image: none !important; }
/* A panel beside the chat, such as an open file or Code's session details, is solid under
   the see-through header. The main panel's round corner makes it a sheet on the glass.
   Claude's line along its edge follows the corner. */
${pane} :is([data-testid="chat-side-pane"][data-side="end"], [data-testid="chat-side-pane"][data-side="end"] [data-drawer-tabs-row], [data-epitaxy-rail-column][data-side="end"]) { border-start-start-radius: 14px !important; }
${pane} [data-pane-seat="split"]::after { border-start-start-radius: 14px !important; }
${s.see && s.chat < 100 ? `/* Code's session details, docked beside the chat: only the glass is behind them. */
${pane} [data-epitaxy-rail-column][data-session-rail-flat="docked"] { background-color: color-mix(in srgb, var(--cds-surface-1) ${wash(s)}%, transparent) !important; }
` : ''}${s.see && s.menus ? `/* A small floating side chat: frosted once a script blurs the chat under it, solid
   until then and while a divider is dragged, when that blur rests. */
${pane} :is([data-pane-mini-card], [data-session-rail-flat="raised"]) { animation: wh-shown 1ms; }
/* A short message, such as "Link copied" or an error, once what is under it blurs. */
html[data-dframe] .cds-toast > .bg-surface-popover[data-wh-glass]:not(:has(${approval})) { background-color: color-mix(in srgb, ${paperTone} ${Math.max(s.menuOpacity, 75)}%, transparent) !important; }
/* The session details, when they float over the chat, get the same frost. */
${pane}:not([data-resizing], :has([data-resizing])) [data-session-rail-flat="raised"][data-wh-frost]:not(:has(${approval})) { background-color: color-mix(in srgb, ${paperTone} ${Math.max(s.menuOpacity, 75)}%, transparent) !important; }
${pane} [data-pane-mini-card][data-wh-frost] {
  --cds-scroll-fade-strip-color: transparent;
  --epitaxy-transcript-surface: transparent;
}
${pane}:not([data-resizing], :has([data-resizing])) [data-pane-mini-card][data-wh-frost] > .rounded-card.bg-surface-2 { background-color: color-mix(in srgb, var(--cds-surface-2) ${Math.max(s.menuOpacity, 75)}%, transparent) !important; }
${pane} [data-pane-mini-card][data-wh-frost] [data-pane-miniature].bg-surface-2 { background-color: transparent !important; }
` : ''}/* Code's side panels, such as a side chat or the Files list: Claude paints what scrolls
   in them solid, as its own scroll layer, in a color each surface inside sets again.
   Set on the layer itself, it's clear, and shows the same glass as the main chat beside
   it. Open files keep Code opacity. */
${pane} [data-pane-root] :is(.own-scroll-layer, .own-scroll-layer-in-host) { --cds-scroll-fade-strip-color: transparent; }
${pane} [data-side-session-pane] { --epitaxy-transcript-surface: transparent; }
/* The side chat keeps room under its message box for a row of controls it doesn't have.
   Its panel reaches the window's edge (below), so its box keeps 16px under it: the same
   place as before, 8px above where the panel used to end. */
${pane} [data-side-session-pane] .code-column-padding[data-approval-hotkey-scope]:not(:has([data-approval-prompt], [data-approval-card-root], .epitaxy-approval-card)) { padding-bottom: 16px !important; }
/* A side panel ends a little above the window's edge, and Claude fills that gap with a
   solid shadow in the page color, pushed down under the panel. With the page showing
   through, that shadow is a solid strip, so it goes. */
${pane} .tiles-shell [data-pane-root][data-pane-on-ground] { box-shadow: none !important; }
/* That gap is the tile's own 8px bottom padding. With the page showing through, the
   panel and the gap never quite match under the side chat, so while it shows the side
   chat the panel reaches over the gap to the window's edge. Other panels, such as a
   terminal, are laid out differently and stay as Claude places them. */
${pane} .tiles-shell [data-pane-root][data-pane-on-ground]:has([data-side-session-pane]) {
  height: auto !important; max-height: none !important; align-self: stretch !important;
  margin-bottom: -8px !important;
}
${pane} [data-approval-prompt] { --epitaxy-transcript-surface: var(--cds-surface-1); }
${pane} .engine-veil-host > [data-epitaxy-transcript-region] [data-autoscroll-container] {
  --wh-foot: calc(100% - var(--epitaxy-docked-column-height, 0px));
  mask-image: linear-gradient(#000, #000),
    linear-gradient(#000 calc(var(--wh-foot) - 32px), transparent calc(var(--wh-foot) - 8px)) !important;
  mask-size: 20px 100%, 100% 100% !important;
  mask-position: right top, 0 0 !important;
  mask-repeat: no-repeat !important;
}
/* In some layouts, such as the second chat of a split view, Claude lets what scrolls go
   behind the title, under a tinted and blurred bar. See-through, neither hides it, so it
   ends below the title instead. */
${pane} [data-epitaxy-behind-title-bar="scroller"] { clip-path: inset(var(--epitaxy-behind-title-bar, 0px) 0 0) !important; }
/* A permission request waits just above the message box, in the place where the
   conversation fades out, so while one shows the fade goes, as with Claude's own glass.
   The conversation still ends at the top of the message box, so nothing shows through
   the box. Claude also paints a solid strip behind the request once it sticks there;
   that goes too, as Claude's glass does. */
${pane} .engine-veil-host > [data-epitaxy-transcript-region] [data-autoscroll-container]:has([data-transcript-cards] ${approval}) {
  mask-image: linear-gradient(#000, #000),
    linear-gradient(#000 var(--wh-foot), transparent var(--wh-foot)) !important;
}
${pane} [data-transcript-cards]::before { background-color: transparent !important; }
/* Only whole cards: a row of buttons, such as under Claude's next-step box, can carry
   the same mark as a card's root and stays as it is. */
/* Claude also puts its question card in such a container, a square one taller than the
   rounded card. Painted, it shows as a square behind the card, so it's left alone,
   unless it holds a real request too. */
/* The request itself is only a little see-through, over a heavy blur, so what's behind
   it shows as soft color and never as words, and its own text reads as before. */
${s.see ? `html[data-dframe] :is([data-approval-prompt], .epitaxy-approval-card):not(:is([data-approval-prompt], .epitaxy-approval-card) *)${asked} {
  background-color: color-mix(in srgb, var(--cds-surface-popover, var(--cds-surface-1)) 65%, transparent) !important;
  backdrop-filter: blur(24px) saturate(1.2) !important;
}
/* Boxes inside it, such as the one naming an app, a little more solid. They sit on the
   card, so 30% of their own over its 65% comes to about 75%. Buttons and fields keep
   their own colors. */
html[data-dframe] :is([data-approval-prompt], .epitaxy-approval-card):not(:is([data-approval-prompt], .epitaxy-approval-card) *)${asked} { --wh-prompt: 1; }
@container style(--wh-prompt: 1) {
html[data-dframe]:not(.wh-a.wh-b.wh-c.wh-d.wh-e) :is(.epitaxy-approval-notices, .bg-surface-0, .bg-surface-1, .bg-surface-2, .bg-surface-3, .bg-surface-popover, .bg-page, .bg-ground, .bg-bg-000, .bg-bg-100, [data-cds="Card"]):not(button, button *, [role="button"], input, textarea, select) {
  background-color: color-mix(in srgb, var(--cds-surface-popover, var(--cds-surface-1)) 30%, transparent) !important;
}
}` : ''}
/* While the sidebar's edge is dragged, the fade and the blur under glass pause, so
   the conversation isn't redrawn through them on every frame. */
${pane}:is([data-resizing], :has([data-resizing])) .engine-veil-host > [data-epitaxy-transcript-region] [data-autoscroll-container] { mask-image: none !important; }
html[data-dframe] .dframe-root:is([data-resizing], :has([data-resizing])) [data-wh-under] { filter: none !important; }`;
  // Claude's starburst and the Claude Code character, Clawd, as outlines with
  // the same number of points in a square, so that one can reshape into the other.
  const outline = points => `polygon(${points.replace(/[\d.]+/g, '$&%')})`;
  const burst = outline('57.4 7.3,59.7 8.3,61.4 10.8,61.2 12.4,60.2 19.2,57.9 29.8,56.6 37.1,57.4 37.1,' +
    '58.3 36.1,61.9 31.3,68 23.8,70.6 20.7,73.8 17.4,75.8 15.9,79.6 15.9,81.8 19.3,' +
    '82.3 20,81.1 24.3,77.2 29.2,73.9 33.4,69.3 39.6,66.5 44.6,66.7 45,67.3 45,69 44.6,' +
    '77.9 42.7,83.5 41.7,84.1 41.6,90.2 40.6,93.3 42,93.6 43.4,92.4 46.4,85.2 48.2,' +
    '76.8 49.9,73.9 50.6,64.2 52.8,64 52.9,64.2 53.2,69 53.6,69.8 53.7,72.3 53.9,' +
    '78.2 53.9,89.3 54.8,92.2 56.5,93.9 58.9,93.6 60.6,89.2 62.9,83.2 61.5,69.1 58.2,' +
    '64.3 57,63.6 57,63.6 57.4,67.7 61.4,68.2 61.9,75 68,79.6 72.2,84.3 76.5,84.8 78.6,' +
    '83.6 80.4,82.4 80.2,74.3 74,71.1 71.4,65.7 66.8,64.1 65.4,63.6 65.4,63.6 66,' +
    '65.2 68.4,70.4 76.1,73.8 81.3,74.3 85.3,73.7 86.5,71.4 87.4,69 86.9,63.9 79.8,' +
    '59.5 73.2,58.6 71.9,54.5 64.7,54 65,53.6 70,51.5 91.6,50.4 92.9,47.7 94,45.5 92.2,' +
    '44.3 89.6,44.5 88.4,45.5 84.1,46.9 77.1,48.1 71.5,49.1 64.5,49.7 62.2,49.7 62.1,' +
    '49.1 62.1,43.8 69.4,38.2 77,35.9 80.2,29.6 86.9,28.1 87.5,25.4 86.2,25.7 83.7,' +
    '27.1 81.7,33.7 73.3,35.9 70.4,41.2 63.5,43.1 61.2,44.7 59.4,44.6 59,44.4 59,' +
    '21.1 74.1,18.8 74.4,17 74.6,15.2 72.9,15.4 70.2,16.3 69.4,22.2 65.3,23.3 64.5,' +
    '23.2 64.5,40.6 54.8,40.8 54,40.6 53.5,39.7 53.5,36.8 53.3,30.1 53.2,26.9 53.1,' +
    '18.3 52.6,14.7 52.5,10 52.2,7.8 51.8,6 49.1,6.2 47.8,7.9 46.7,10.5 46.8,16 47.3,' +
    '24.4 47.8,30.5 48.2,39.4 49.2,40.8 49.2,41 48.6,40.6 48.2,40.2 47.9,31.5 42.1,' +
    '25.1 37.8,22.2 35.9,17.3 32.3,14.6 30.6,13.3 28.8,13.2 28.4,12.8 25.1,15.2 22.5,' +
    '18.4 22.7,19.2 22.9,22.5 25.4,29.5 30.8,36.9 36.4,38.6 37.7,39.9 38.7,40.4 38.4,' +
    '40.5 38.1,39.9 37.2,35.4 28.7,35 28,29.8 18.8,27.4 15.1,26.8 12.8,26.4 10.1,29.1 6.4,' +
    '30.6 6,34.3 6.5,35.7 7.8,36 8.3,38 13,41.6 21.2,47.4 32.3,49.1 35.7,50 38.6,' +
    '50.3 39.5,50.9 39.5,50.9 39.1,51.3 32.8,52.2 25.1,53.1 15.2,53.3 12.4,54.8 9.1');
  const clawd = outline('50 11.4,51.4 11.4,53.2 11.4,54.2 11.4,58.1 11.4,64.5 11.4,68.7 11.4,69.2 11.4,' +
    '69.9 11.4,73.4 11.4,79 11.4,81.4 11.4,84 11.4,85.5 11.4,87.7 11.4,90.1 11.4,' +
    '90.1 11.9,90.1 14.5,90.1 18.1,90.1 21.2,90.1 25.7,90.1 29.1,90.1 29.3,90.1 29.7,' +
    '90.1 30.7,95.3 30.7,98.7 30.7,99 30.7,99 34.3,99 36.3,99 37.1,99 39,99 43.3,99 48.3,' +
    '99 50,93.2 50,93.1 50,92.9 50,90.1 50,90.1 50.5,90.1 51.9,90.1 55.4,90.1 61.8,' +
    '90.1 63.8,90.1 65.5,90.1 66.5,90.1 69.5,90.1 73,90.1 81.4,90.1 84.3,90.1 84.7,' +
    '90.1 84.9,90.1 88.2,90.1 88.6,84.8 88.6,81.2 88.6,81.2 84.9,81.2 83.6,81.2 82.4,' +
    '81.2 81.7,81.2 75.8,81.2 73.4,81.2 69.3,79.9 69.3,79.7 69.3,79.3 69.3,77.7 69.3,' +
    '72.3 69.3,72.3 73,72.3 75.3,72.3 76.1,72.3 77.5,72.3 78.9,72.3 83.9,72.3 88.6,' +
    '71.4 88.6,66.6 88.6,66.2 88.6,63.4 88.6,63.4 76,63.4 75,63.4 73.3,63.4 71.7,63.4 70,' +
    '63.4 69.3,60.8 69.3,56.6 69.3,53.3 69.3,49.2 69.3,47.9 69.3,47.8 69.3,47.4 69.3,' +
    '42.2 69.3,36.6 69.3,36.6 71.6,36.6 76.9,36.6 77.9,36.6 79.6,36.6 81,36.6 82.4,' +
    '36.6 88.6,34.5 88.6,29.4 88.6,27.7 88.6,27.7 87.2,27.7 86.9,27.7 86.8,27.7 70.7,' +
    '27.7 69.3,26.7 69.3,25.3 69.3,23.7 69.3,23 69.3,18.8 69.3,18.8 70.1,18.8 70.1,' +
    '18.8 81.7,18.8 82.2,18.8 82.5,18.8 83,18.8 84.7,18.8 88.6,17 88.6,12 88.6,9.9 88.6,' +
    '9.9 85.8,9.9 84.6,9.9 82.7,9.9 81.9,9.9 80.7,9.9 79.2,9.9 76,9.9 71.1,9.9 67.6,' +
    '9.9 62.4,9.9 61.5,9.9 61.2,9.9 60.8,9.9 60.6,9.9 54.5,9.9 50,7.9 50,4.4 50,2.5 50,' +
    '1.2 50,1 50,1 48.1,1 46,1 44.1,1 43.6,1 41.2,1 36.1,1 30.7,2.2 30.7,3.2 30.7,' +
    '3.5 30.7,3.7 30.7,4.4 30.7,9.9 30.7,9.9 30.2,9.9 24.1,9.9 21.5,9.9 20.1,9.9 18.6,' +
    '9.9 15.9,9.9 15,9.9 12.8,9.9 11.7,9.9 11.4,12.9 11.4,18.1 11.4,25.4 11.4,27.5 11.4,' +
    '29.4 11.4,29.9 11.4,30.2 11.4,30.5 11.4,34.2 11.4,38.7 11.4,44.4 11.4,46.1 11.4,' +
    '48.2 11.4');
  // Type, spacing and color from Anthropic's site: its ink shades, slightly open
  // small text, and a paper chip with a hairline edge. Section names stay sans.
  const side = 'html[data-dframe] .dframe-root:not([data-phone-sheet]) .dframe-sidebar';
  const fine = size => `
${side}, ${side} .dframe-sidebar-body {
  --df-row-font: ${size}px;
  --df-icon-size: 17px;
  --df-group-pt: 20px;
  --cds-text-primary: ${inkTone};
  --cds-text-secondary: ${softTone};
  --cds-fill-ghost-hover: light-dark(#1414130d, #faf9f512);
  letter-spacing: 0.01em;
}
${side} li.sb-row { font-size: var(--df-row-font); }
${side} [data-sidebar-group-label] {
  --df-group-font: ${size - 1.5}px !important;
  font-weight: 450;
}
`;
  // Code's sidebar by project: a colored tile with the project's initial and a bigger name,
  // its chats lined up under the name, and each chat's state under the tile. The marks
  // (data-wh-hue, data-wh-letter, data-wh-state, data-wh-working, data-wh-new) come from the script "projects" below.
  const hues = ['light-dark(#3f7cb0, #7fb0dc)', 'light-dark(#63793f, #a3b87c)', 'light-dark(#a8476a, #e08aa8)', 'light-dark(#75619f, #b3a1dc)',
    'light-dark(#2f8079, #74bdb4)', 'light-dark(#96701c, #d9b35c)', 'light-dark(#5b6b85, #a2b1ca)', 'light-dark(#87564b, #cf9d90)'];
  const grouped = size => `
${side} [data-wh-letter] { --wh-in: 28px; }
${hues.map((hue, i) => `${side} [data-wh-hue="${i}"] { --wh-hue: ${hue}; }`).join('\n')}
/* The heading. */
${side} [data-wh-letter] [data-sidebar-group-label] {
  --df-group-font: ${size}px !important;
  color: var(--cds-text-primary);
}
${side} [data-wh-letter] [data-sidebar-group-label] h3 { position: relative; }
${side} [data-wh-letter] [data-sidebar-group-label] [data-group-toggle]:is(*, #wh) { padding-inline-start: 24px; }
${side} [data-wh-letter] [data-group-name] {
  color: var(--cds-text-primary); font-weight: 600; font-variation-settings: "wght" 600;
}
${side} [data-wh-letter] [data-sidebar-group-label] h3::before {
  content: var(--wh-letter); position: absolute; pointer-events: none; box-sizing: border-box;
  inset-inline-start: -3px; top: calc(50% - 9px); width: 18px; height: 18px; border-radius: 5px;
  font: 650 11px/18px var(--cds-font-sans, system-ui); text-align: center; text-shadow: none;
  color: light-dark(#fff, #1a1918); background: var(--wh-hue);
}
/* Its chats. */
${side} [data-wh-letter] li.sb-row [data-row-label="iconless"] { padding-inline-start: var(--wh-in); }
/* On the left, under the tile, what is there for you: yellow when it needs you, red when it
   failed, and green when it finished while you were elsewhere. On the right, a
   snake that circles while it works. A row can have both. Three
   gray dots in the snake's place: only work in the background goes on, such as agents. */
${side} li.sb-row[data-wh-state]:not([data-wh-working]) [data-row-decoration]:is(*, #wh) {
  position: absolute; inset-inline: calc(var(--wh-step, 0px) + 7px) auto; top: 50%; translate: 0 -50%;
  width: 18px; height: 18px; margin: 0; padding: 0; display: flex; align-items: center; justify-content: center;
  opacity: 1; visibility: visible; pointer-events: none;
}
${side} [data-wh-letter] .df-accordion-guide { --wh-step: 20px; }
${side} li.sb-row[data-wh-state][data-wh-working]:is(:not([data-selected]), [data-wh-state="waiting"])::before {
  content: ""; position: absolute; pointer-events: none; inset-inline-start: calc(var(--wh-step, 0px) + 15px); top: calc(50% - 4px);
  width: 8px; height: 8px; border-radius: 50%; background: var(--wh-mark);
}
${side} li.sb-row:is([data-wh-state], [data-wh-working]) [data-cds="Pulse"]:is(*, #wh) {
  width: 8px; height: 8px; border-radius: 50%; box-sizing: border-box; animation: none !important;
  background: var(--wh-mark) !important; box-shadow: none !important;
}
${side} li.sb-row:is([data-wh-state], [data-wh-working]) [data-cds="Pulse"]::before, ${side} li.sb-row:is([data-wh-state], [data-wh-working]) [data-cds="Pulse"]::after { content: none !important; }
${side} li.sb-row[data-wh-state="waiting"] { --wh-mark: var(--wt-wait, light-dark(#a86400, #f5c04a)); }
${side} li.sb-row[data-wh-state="unread"] { --wh-mark: var(--wt-done, light-dark(#3f9a5c, #5fb87a)); }
${side} li.sb-row[data-wh-state="failed"] { --wh-mark: light-dark(#c8372d, #ef6a5f); }
/* Anything there for you is bold, like unread mail. */
${side} li.sb-row[data-wh-new]:not([data-selected]) [data-row-label]:is(*, #wh) { font-weight: 650; font-variation-settings: "wght" 650; }
/* A beacon: rings of light leave the dot, spread and fade. Two take turns, so the next
   can start as the last one goes. */
${side} li.sb-row[data-wh-state="waiting"]:not([data-wh-working]) [data-cds="Pulse"]:is(*, #wh) { position: relative; }
${side} li.sb-row[data-wh-state="waiting"]:not([data-wh-working]) [data-cds="Pulse"]:is(*, #wh)::before, ${side} li.sb-row[data-wh-state="waiting"]:not([data-wh-working]) [data-cds="Pulse"]:is(*, #wh)::after {
  content: "" !important; position: absolute; inset: 0; border-radius: 50%; background: var(--wh-mark); opacity: 0;
  animation: wh-beacon 3.2s cubic-bezier(.2, .6, .35, 1) infinite !important;
}
${side} li.sb-row[data-wh-state="waiting"]:not([data-wh-working]) [data-cds="Pulse"]:is(*, #wh)::before { animation-delay: -1.6s !important; }
/* Waiting for you while agents still work: the beacon beside the snake. */
${side} li.sb-row[data-wh-state="waiting"][data-wh-working]::after {
  content: ""; position: absolute; pointer-events: none; inset-inline-start: calc(var(--wh-step, 0px) + 15px); top: calc(50% - 4px);
  width: 8px; height: 8px; border-radius: 50%; background: var(--wh-mark); opacity: 0;
  animation: wh-ring 2s cubic-bezier(.2, .6, .35, 1) infinite;
}
@keyframes wh-ring { 0% { transform: scale(1); opacity: .6; } 97%, 100% { transform: scale(2.5); opacity: 0; } }
@keyframes wh-beacon { 0% { transform: scale(1); opacity: .6; } 61%, 100% { transform: scale(2.5); opacity: 0; } }
/* Working: a snake that chases its tail. Two arcs circle on one ring, and one runs ahead
   while the other falls behind, so the snake stretches and shrinks. The ring itself must
   stay still: turning arcs inside a turning ring cost Chromium a redraw every frame. */
${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh) {
  position: relative; width: 13px; height: 13px; border: 0;
  background: none !important; animation: none !important;
  mask: radial-gradient(farthest-side, transparent calc(100% - 2.4px), #000 calc(100% - 1.9px));
}
${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh)::before, ${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh)::after {
  content: "" !important; position: absolute; inset: 0; border-radius: 50%;
  background: conic-gradient(transparent 1%, var(--cds-text-primary) 3%, var(--cds-text-primary) 31%, transparent 33%);
  animation: wh-ahead 1.8s linear infinite !important;
}
${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh)::after { animation-name: wh-behind !important; }
/* The menu button's hover shape: a small circle, clear of the row's edges. */
${side} li.sb-row > [data-row-controls] > button:only-of-type:is(*, #wh) > .cds-btn-back { inset: 0; margin: auto; width: 20px; height: 20px; border-radius: 50%; }
${side} li.sb-row > [data-row-controls] > button:only-of-type:is(*, #wh) .cds-btn-paint { border-radius: 50%; }
/* The mark and the menu button share the end of the row: pointing at the snake or just
   beside it, reaching the row with the keyboard or opening its menu fades the snake into the button.
   Claude also clips a resting button away, which would cut its fade short. */
${side} li.sb-row[data-wh-working] > [data-row-controls]:is(*, #wh) { clip-path: none !important; pointer-events: auto !important; transition: opacity .15s ease; }
${side} li.sb-row[data-wh-working] > [data-row-controls]:is(*, #wh) button:only-of-type { position: relative; }
${side} li.sb-row[data-wh-working] > [data-row-controls]:is(*, #wh) button:only-of-type::before { content: ""; position: absolute; inset: -4px -6px -4px -10px; }
${side} li.sb-row[data-wh-working]:not([data-menu-open], :has(:focus-visible)) > [data-row-controls]:is(*, #wh):not(:hover) { opacity: 0; }
${side} li.sb-row[data-wh-working] [data-row-decoration]:is(*, #wh) { opacity: 1; visibility: visible; pointer-events: none; transition: opacity .15s ease; }
${side} li.sb-row[data-wh-working]:is([data-menu-open], :has(:focus-visible, > [data-row-controls]:hover)) [data-row-decoration]:is(*, #wh) { opacity: 0; }
${side} li.sb-row[data-wh-state]:not([data-wh-working])[data-selected]:not([data-selected="open"]) [data-row-decoration]:is(*, #wh) { visibility: hidden; }
@keyframes wh-ahead {
  0% { transform: rotate(0deg); } 8.33% { transform: rotate(33.3deg); } 16.67% { transform: rotate(72.5deg); }
  25% { transform: rotate(115deg); } 33.33% { transform: rotate(157.5deg); } 41.67% { transform: rotate(196.7deg); }
  50% { transform: rotate(230deg); } 58.33% { transform: rotate(256.7deg); } 66.67% { transform: rotate(277.5deg); }
  75% { transform: rotate(295deg); } 83.33% { transform: rotate(312.5deg); } 91.67% { transform: rotate(333.3deg); }
  100% { transform: rotate(360deg); }
}
@keyframes wh-behind {
  0% { transform: rotate(0deg); } 8.33% { transform: rotate(26.7deg); } 16.67% { transform: rotate(47.5deg); }
  25% { transform: rotate(65deg); } 33.33% { transform: rotate(82.5deg); } 41.67% { transform: rotate(103.3deg); }
  50% { transform: rotate(130deg); } 58.33% { transform: rotate(163.3deg); } 66.67% { transform: rotate(202.5deg); }
  75% { transform: rotate(245deg); } 83.33% { transform: rotate(287.5deg); } 91.67% { transform: rotate(326.7deg); }
  100% { transform: rotate(360deg); }
}
/* Three dots in a triangle that turns slowly, and swells a little three times a turn: calm,
   so that it doesn't catch the eye. The row's mark draws two, and the box around it the third.
   Each dot has the whole motion, because nothing may move inside something that moves. */
${side} li.sb-row[data-wh-working="agents"] [data-cds="Pulse"]:is(*, #wh) { position: static; -webkit-mask: none; mask: none; }
${side} li.sb-row[data-wh-working="agents"] [data-cds="Pulse"]:is(*, #wh)::before, ${side} li.sb-row[data-wh-working="agents"] [data-cds="Pulse"]:is(*, #wh)::after, ${side} li.sb-row[data-wh-working="agents"] [data-row-decoration]:is(*, #wh)::after {
  content: "" !important; position: absolute; inset: auto; left: calc(50% - 2.1px); top: calc(50% - 2.1px); width: 4.2px; height: 4.2px;
  border-radius: 50%; background: var(--wt-rest, light-dark(#77746c, #a8a69e)) !important; -webkit-mask: none; mask: none;
  transform: rotate(0deg) translateY(-4.2px); animation: wh-agents 8s linear infinite !important;
}
${side} li.sb-row[data-wh-working="agents"] [data-cds="Pulse"]:is(*, #wh)::after { transform: rotate(-120deg) translateY(-4.2px); animation-delay: -2.667s !important; }
${side} li.sb-row[data-wh-working="agents"] [data-row-decoration]:is(*, #wh)::after { transform: rotate(-240deg) translateY(-4.2px); animation-delay: -5.333s !important; }
@keyframes wh-agents { ${Array.from({ length: 37 }, (_, i) => { const swell = 1 + .09 * Math.sin(i * Math.PI / 6); return (i / .36).toFixed(2) + '% { transform: rotate(' + -10 * i + 'deg) translateY(' + (-4.2 * swell).toFixed(2) + 'px) scale(' + swell.toFixed(3) + '); }'; }).join(' ')} }
@media (prefers-reduced-motion: reduce) {
  ${side} li.sb-row[data-wh-state="waiting"][data-wh-working]::after,
  ${side} li.sb-row[data-wh-working="agents"] [data-cds="Pulse"]:is(*, #wh)::before,
  ${side} li.sb-row[data-wh-working="agents"] [data-cds="Pulse"]:is(*, #wh)::after,
  ${side} li.sb-row[data-wh-working="agents"] [data-row-decoration]:is(*, #wh)::after,
  ${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh),
  ${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh)::before,
  ${side} li.sb-row[data-wh-working] [data-cds="Pulse"]:is(*, #wh)::after,
  ${side} li.sb-row[data-wh-state="waiting"]:not([data-wh-working]) [data-cds="Pulse"]:is(*, #wh)::before,
  ${side} li.sb-row[data-wh-state="waiting"]:not([data-wh-working]) [data-cds="Pulse"]:is(*, #wh)::after { animation: none !important; }
}
`;
  // The open chat or session, the same in Chat and Code: solid clay with white text, or,
  // with the project sidebar, a wash a little stronger than the one under the pointer.
  const picked = `${side} :is([data-row][data-selected]:not([data-selected="open"]), .sb-row:is([aria-current], [data-chosen="true"]))`;
  const chosen = outlined => `
/* Rows get the same room on the right as on the left, so a highlighted row
   doesn't run into the edge of the chat panel. Any row, whatever Claude builds it
   from: in Chat, New chat is a link and the rows under it are buttons and boxes. */
${side} .sb-row[data-row]:not(.sb-head),
${side} [data-sidebar-group-label] {
  width: calc(100% - 8px) !important;
  margin-inline-end: 8px !important;
}
/* The same room in Edit sidebar, for its Done button, rows and divider. */
${side} :is([data-testid="sidebar-edit-header"], [data-testid="sidebar-edit-rows"]) { margin-inline-end: 8px !important; }
${side} [data-testid="sidebar-edit-rows"] .sb-head { width: 100% !important; margin-inline-end: 0 !important; }
/* Its Done button is a light wash over the glass, not a solid block, and ends where the
   dots for moving the rows end. */
${side} [data-testid="sidebar-edit-header"] > button { color: var(--cds-text-primary) !important; margin-inline-end: 10px !important; }
${side} [data-testid="sidebar-edit-header"] > button .cds-btn-paint { background-color: light-dark(#1f1e1d14, #faf9f526) !important; }
${side} [data-testid="sidebar-edit-header"] > button:hover .cds-btn-paint { background-color: light-dark(#1f1e1d24, #faf9f53d) !important; }
${outlined ? `${picked} {
  --df-selected: transparent;
  --df-selected--mix: transparent;
  --row-fill: transparent;
  color: var(--cds-text-primary);
}
${picked}, ${picked}:hover { background-color: light-dark(#1f1e1d1a, #faf9f524) !important; }
${picked}:not(:focus-visible, :has(:focus-visible)) {
  box-shadow: none !important;
}` : `${picked} {
  --cds-text-primary: #fff;
  --cds-text-secondary: #ffffffbf;
  --df-selected: #d97757;
  --df-selected--mix: var(--df-selected);
  --row-fill: var(--df-selected);
  background-color: var(--df-selected) !important;
  color: var(--cds-text-primary);
}
${picked}:not(:focus-visible, :has(:focus-visible)) {
  box-shadow: none !important;
}`}`;
  // Popup menus, which the app draws outside the window's layout. In a transparent
  // window, backdrop-filter leaves the text behind a menu sharp. So blur the layer
  // under it instead, in the menu's shape. Until that is in place, a menu is solid.
  const under = `(mode => {
  const ns = 'http://www.w3.org/2000/svg';
  const make = (tag, values, parent) => {
    const node = document.createElementNS(ns, tag);
    for (const [k, v] of Object.entries(values)) node.setAttribute(k, v);
    parent.append(node);
    return node;
  };
  globalThis.whMenus?.stop();
  if (!mode || !document.body) return;
  // Menus that stay open until a click, and short messages, blur what is under them.
  const defs = make('svg', { width: 0, height: 0, 'aria-hidden': 'true', style: 'position:absolute' }, document.body);
  const layers = new Map();
  // The sidebar's hover cards come and go as the pointer passes over rows. One shows, as
  // glass, only once the pointer has rested on its row for a moment, so sweeping across
  // rows opens nothing. Cards elsewhere, such as a link's in a chat, show at once.
  // The time counts from when the pointer reached the row, so Claude's own delay is part
  // of it. Short tooltips wait too, each on its own: Claude shows the next one at once.
  const cards = new Map(), dwell = 700, brief = 400;
  let wait = 0, pointed = null, pointedAt = 0;
  const holds = '.dframe-sidebar [data-row], .dframe-sidebar [data-jump-hint-row], .dframe-sidebar li, [data-base-ui-tooltip-trigger]';
  function enter(event) {
    const at = event.target.closest?.(holds) || null;
    if (at !== pointed) { pointed = at; pointedAt = performance.now(); }
  }
  document.addEventListener('pointerover', enter, { capture: true, passive: true });
  const reached = (at, now) => pointed && at && (pointed === at || pointed.contains(at) || at.contains(pointed)) ? pointedAt : now;
  function tips(now) {
    const shown = document.querySelectorAll('[data-cds="Tooltip"][data-open]');
    if (!shown.length) return;
    const at = document.querySelector('[data-base-ui-tooltip-trigger][data-popup-open]');
    // Opened from the keyboard, or by something else: at once.
    const left = pointed && at && (pointed === at || pointed.contains(at) || at.contains(pointed)) ? pointedAt + brief - now : 0;
    for (const tip of shown) tip.toggleAttribute('data-wh-wait', left > 0);
    if (left > 0) { clearTimeout(tipped); tipped = setTimeout(moved, left + 10); }
  }
  let tipped = 0;
  // While the sidebar's edge is dragged, Claude marks the layout. Measuring waits
  // until it is let go, then happens once, rather than on every frame of the drag.
  const waiting = new Set();
  const dragging = () => !!document.querySelector('.dframe-root[data-resizing], .dframe-root [data-resizing]');
  const unlessDragging = work => () => { if (dragging()) waiting.add(work); else work(); };
  const drags = new MutationObserver(() => {
    if (!waiting.size || dragging()) return;
    const all = [...waiting];
    waiting.clear();
    for (const work of all) work();
  });
  drags.observe(document.documentElement, { subtree: true, attributes: true, attributeFilter: ['data-resizing'] });
  let marked = new Set(), frame = 0, still = 0, last = '', count = 0;

  // Anything that keeps moving in a blurred layer, such as the working sign, has the whole
  // layer blurred again on every step, and the graphics card can then drop a frame. So it
  // rests until the menu closes. A floating side chat can stay open for long: not there.
  function rest(layer) {
    if (layer.matches('[data-epitaxy-transcript-region]')) return [];
    const moving = layer.getAnimations({ subtree: true }).filter(a => a instanceof CSSAnimation &&
      a.playState === 'running' && a.effect?.target && a.effect.getTiming().iterations === Infinity);
    // Marked, and paused by the style sheet. Pausing them from here would stop a dialog
    // that opens later from pausing them too.
    const nodes = new Set(moving.map(a => a.effect.target));
    for (const node of nodes) node.setAttribute('data-wh-rests', '');
    return nodes;
  }
  function release(layer) {
    for (const node of layers.get(layer).resting) node.removeAttribute('data-wh-rests');
    layer.style.removeProperty('--wh-under');
    layer.removeAttribute('data-wh-under');
    layers.get(layer).filter.remove();
    layers.delete(layer);
  }
  // A menu under another one ends where that one starts, so that both are the same glass.
  function blur(layer, panels, cut) {
    const sigma = 12;
    let state = layers.get(layer);
    if (!state) {
      const id = 'wh-under-' + ++count;
      const filter = make('filter', { id, x: '0%', y: '0%', width: '100%', height: '100%',
        primitiveUnits: 'userSpaceOnUse', 'color-interpolation-filters': 'sRGB' }, defs);
      if (cut) filter.setAttribute('filterUnits', 'userSpaceOnUse');
      const zone = make('feImage', { preserveAspectRatio: 'none', result: 'zone' }, filter);
      const soft = !cut && make('feGaussianBlur', { in: 'SourceGraphic', stdDeviation: sigma, result: 'soft' }, filter);
      if (soft) make('feComposite', { in: 'soft', in2: 'zone', operator: 'in', result: 'inside' }, filter);
      make('feComposite', { in: 'SourceGraphic', in2: 'zone', operator: 'out', result: 'outside' }, filter);
      if (soft) make('feComposite', { in: 'inside', in2: 'outside', operator: 'arithmetic', k2: 1, k3: 1 }, filter);
      layers.set(layer, state = { filter, zone, soft, shape: '', resting: cut ? [] : rest(layer) });
      layer.style.setProperty('--wh-under', 'url("#' + id + '")');
      layer.setAttribute('data-wh-under', '');
    }
    const at = layer.getBoundingClientRect(), zoom = layer.currentCSSZoom || 1;
    const boxes = panels.map(panel => {
      const b = panel.getBoundingClientRect(), style = getComputedStyle(panel);
      // The sidebar slides in by a few pixels. Its blur waits where it ends up.
      const slid = panel.matches('.dframe-sidebar-body') && style.transform !== 'none' ? new DOMMatrixReadOnly(style.transform).m41 : 0;
      return [(b.left - at.left) / zoom - slid, (b.top - at.top) / zoom, b.width / zoom, b.height / zoom,
        Math.min(parseFloat(style.borderTopLeftRadius) || 0, b.width / zoom / 2, b.height / zoom / 2)];
    });
    const shape = boxes + (cut ? '/' + at.width + ',' + at.height : '');
    if (state.shape === shape) return;
    state.shape = shape;
    // Room for its shadow.
    if (cut) ['x', 'y', 'width', 'height'].forEach((k, i) =>
      state.filter.setAttribute(k, [-60, -60, at.width / zoom + 120, at.height / zoom + 120][i]));
    const x = Math.floor(Math.min(...boxes.map(b => b[0]))), y = Math.floor(Math.min(...boxes.map(b => b[1])));
    const w = Math.ceil(Math.max(...boxes.map(b => b[0] + b[2]))) - x;
    const h = Math.ceil(Math.max(...boxes.map(b => b[1] + b[3]))) - y;
    const image = '<svg xmlns="' + ns + '" width="' + w + '" height="' + h + '">' + boxes.map(b =>
      '<rect x="' + (b[0] - x) + '" y="' + (b[1] - y) + '" width="' + b[2] + '" height="' + b[3] + '" rx="' + b[4] + '"/>').join('') + '</svg>';
    state.zone.setAttribute('href', 'data:image/svg+xml,' + encodeURIComponent(image));
    const pad = sigma * 3;
    for (const [node, box] of [[state.zone, [x, y, w, h]], [state.soft || state.zone, cut ? [x, y, w, h] : [x - pad, y - pad, w + 2 * pad, h + 2 * pad]]])
      ['x', 'y', 'width', 'height'].forEach((k, i) => node.setAttribute(k, box[i]));
  }
  // The hidden sidebar, shown on hover, lies over the chat and its title. The chat blurs
  // under it, as it does under a menu, until it has faded out again. The title is cut
  // away there: blurred, it would leave a pale smudge behind the sidebar's logo.
  function peek(root, over, cuts) {
    const body = root.querySelector('aside.dframe-sidebar > .dframe-sidebar-body');
    const shown = body && root.hasAttribute('data-collapsed') && (root.hasAttribute('data-hovering') || +getComputedStyle(body).opacity > 0.05);
    root.toggleAttribute('data-wh-peek', !!shown);
    if (!shown) return;
    for (const layer of root.querySelectorAll(':scope > main.dframe-content')) over.set(layer, [...over.get(layer) || [], body]);
    for (const title of root.querySelectorAll('.dframe-chrome-title-slot')) cuts.set(title, [body]);
  }
  const peeks = new MutationObserver(list => {
    // Another row's card can open in the same place, so nothing else would tell.
    if (list.some(m => m.attributeName === 'data-popup-open' && m.target.closest('.dframe-sidebar'))) moved();
    if (!list.some(m => m.attributeName !== 'data-popup-open' && m.target.matches('.dframe-root'))) return;
    moved();
    // Its fade can outlast the frames that are followed.
    clearTimeout(faded);
    faded = setTimeout(moved, 300);
  });
  let faded = 0;
  if (mode > 1) peeks.observe(document.body, { subtree: true, attributes: true, attributeFilter: ['data-hovering', 'data-collapsed', 'data-popup-open'] });
  const floats = new Set(), slides = new MutationObserver(() => moved());
  function beneath(over) {
    for (const card of floats) {
      if (!card.isConnected) { floats.delete(card); sized.unobserve(card); continue; }
      const region = card.closest('.engine-veil-host')?.querySelector(':scope > [data-epitaxy-transcript-region]');
      const b = card.getBoundingClientRect(), shown = !!(region && b.width && b.height);
      card.toggleAttribute('data-wh-frost', shown);
      if (shown) over.set(region, [...over.get(region) || [], card]);
    }
  }
  function update() {
    const open = new Set(), over = new Map();
    const frames = document.querySelectorAll('html[data-dframe] .dframe-root, .cds-dialog-card[data-open], .cds-dialog[data-open]');
    const now = performance.now(), direct = !!document.querySelector('[data-popup-open]:not(.dframe-sidebar *)');
    const row = direct ? null : document.querySelector('.dframe-sidebar [data-popup-open]');
    tips(now);
    for (const card of [...cards.keys()]) if (!card.isConnected) cards.delete(card);
    for (const inner of mode > 1 ? document.querySelectorAll('.cds-menu-scroller, [data-cds="Popover"], [data-cds="PreviewCard"], [data-surface="popover"].shadow-panel, [data-cds="Combobox"].bg-surface-popover.shadow-panel, .cds-toast[data-front] > .bg-surface-popover') : document.querySelectorAll('[data-cds="PreviewCard"]')) {
      const card = inner.closest('[data-cds="PreviewCard"]');
      if (card) {
        const held = card.hasAttribute('data-wh-wait');
        if (!(held ? card.parentElement : card)?.checkVisibility({ visibilityProperty: true, opacityProperty: true })) { cards.delete(card); continue; }
        if (direct) card.removeAttribute('data-wh-wait');
        else {
          // The row it belongs to. A card can move a little as it loads, so its place
          // counts only when the row isn't known.
          const b = card.getBoundingClientRect(), at = row || Math.round(b.left) + ',' + Math.round(b.top), seen = cards.get(card);
          if (!seen || seen.at !== at) {
            card.setAttribute('data-wh-wait', '');
            const from = reached(row, now);
            cards.set(card, { at, since: from });
            clearTimeout(wait);
            wait = setTimeout(moved, Math.max(0, from + dwell - now) + 20);
            if (now - from < dwell) continue;
          } else if (now - seen.since < dwell) continue;
          card.removeAttribute('data-wh-wait');
        }
      }
      if (mode < 2) continue;
      const menu = inner.closest('.bg-surface-popover.shadow-panel, [data-cds="Popover"], [data-cds="PreviewCard"], [data-surface="popover"].shadow-panel');
      if (!menu || open.has(menu) || !menu.checkVisibility({ visibilityProperty: true })) continue;
      if (menu.closest('.dframe-root') || menu.matches('.cds-dialog-card')) continue;
      const b = menu.getBoundingClientRect();
      if (!b.width || !b.height) continue;
      let covered = false;
      for (const layer of frames) {
        const a = layer.getBoundingClientRect();
        if (layer.contains(menu)) { covered = false; break; }
        if (b.left >= a.right || b.right <= a.left || b.top >= a.bottom || b.bottom <= a.top) continue;
        over.set(layer, [...over.get(layer) || [], menu]);
        covered = true;
      }
      if (covered) open.add(menu);
    }
    // A menu opened from another one comes after it in the page.
    const stack = [...open], cuts = new Map();
    for (const low of stack) {
      const a = low.getBoundingClientRect();
      const above = stack.filter(menu => {
        if (menu === low || !(low.compareDocumentPosition(menu) === Node.DOCUMENT_POSITION_FOLLOWING)) return false;
        const b = menu.getBoundingClientRect();
        return b.left < a.right && b.right > a.left && b.top < a.bottom && b.bottom > a.top;
      });
      if (above.length) cuts.set(low, above);
    }
    beneath(over);
    if (mode > 1) for (const root of document.querySelectorAll('html[data-dframe] .dframe-root:is([data-collapsed][data-hovering], [data-wh-peek]):not([data-engine-glass])')) peek(root, over, cuts);
    for (const layer of [...layers.keys()]) if (!over.has(layer) && !cuts.has(layer)) release(layer);
    for (const [layer, panels] of over) blur(layer, panels);
    for (const [layer, panels] of cuts) blur(layer, panels, true);
    for (const menu of marked) if (!open.has(menu)) { menu.removeAttribute('data-wh-glass'); sized.unobserve(menu); }
    for (const menu of open) { menu.setAttribute('data-wh-glass', ''); sized.observe(menu); }
    marked = open;
    return [...layers.values()].map(l => l.shape).join('|');
  }
  // Follow a menu while it opens or moves, and rest once it holds still.
  function follow() {
    const now = update();
    still = now === last ? still + 1 : 0;
    last = now;
    frame = still < 20 ? requestAnimationFrame(follow) : 0;
  }
  function moved() {
    cancelAnimationFrame(frame);
    still = 0;
    follow();
  }
  // A change inside an open menu, such as its highlight moving from item to item, leaves
  // the menu where it is: only its size matters, which is watched on its own.
  const changes = new MutationObserver(list => { if (list.some(m => !m.target.parentElement?.closest('[data-wh-glass]'))) moved(); });
  const sized = new ResizeObserver(() => moved());
  // Chat's message box sits inside what scrolls. Measure where each part before it
  // has to end, at the start and at the end of the scroll range.
  const docks = new Map();
  function leave(dock) {
    docks.get(dock).stop();
    docks.delete(dock);
  }
  function settle(dock) {
    const list = dock.closest('[data-autoscroll-container]');
    if (!list) return;
    for (const old of docks.keys()) if (!old.isConnected) leave(old);
    if (docks.has(dock)) return;
    let parts = [];
    const clear = node => {
      node.removeAttribute('data-wh-fades');
      node.style.removeProperty('--wh-from');
      node.style.removeProperty('--wh-to');
    };
    const measure = () => {
      const zoom = list.currentCSSZoom || 1, top = list.getBoundingClientRect().top;
      const range = list.scrollHeight - list.clientHeight, height = dock.offsetHeight;
      const places = parts.map(n => (n.getBoundingClientRect().top - top) / zoom + list.scrollTop);
      parts.forEach((node, i) => {
        // The box's own top padding, 24px, is where the fade goes.
        const from = list.clientHeight - height + 24 - places[i];
        node.style.setProperty('--wh-from', from + 'px');
        node.style.setProperty('--wh-to', from + range + 'px');
        node.setAttribute('data-wh-fades', '');
      });
      dock.setAttribute('data-wh-dock', '');
    };
    const size = new ResizeObserver(unlessDragging(measure));
    const gather = () => {
      const next = [...dock.parentElement?.children || []].filter(n => n !== dock && !/^(SCRIPT|STYLE)$/.test(n.tagName));
      for (const node of parts) if (!next.includes(node)) { size.unobserve(node); clear(node); }
      for (const node of next) if (!parts.includes(node)) size.observe(node);
      parts = next;
      measure();
    };
    const kids = new MutationObserver(gather);
    docks.set(dock, { stop() {
      size.disconnect();
      kids.disconnect();
      parts.forEach(clear);
      dock.removeAttribute('data-wh-dock');
    } });
    size.observe(list);
    size.observe(dock);
    kids.observe(dock.parentElement, { childList: true });
    gather();
  }
  // Pages such as Plugins paint their parts in the solid color of the page: what
  // scrolls, the bar above it, each section. Mark every part that does, so that
  // the panel behind can be the color, from edge to edge.
  const fills = new Map(), lines = new Set(), bands = new Set(), colors = new Map();
  const ink = Object.assign(document.createElement('canvas'), { width: 1, height: 1 }).getContext('2d', { willReadFrequently: true });
  // Conversations, changes, files and terminals have their own rules.
  const work = '[data-cds="UserMessage"], [data-cds="ChatComposer"], [data-chat-input-container], [data-testid="chat-column-body"], ' +
    '[data-epitaxy-transcript-region], [data-code-composer-column], .epitaxy-prompt-input, .epitaxy-diff, [data-file-viewer], .cm-editor, .xterm';
  const seeable = node => node.offsetWidth > 0 && node.checkVisibility({ visibilityProperty: true, opacityProperty: true });
  function rgba(color) {
    if (!colors.has(color)) {
      ink.clearRect(0, 0, 1, 1);
      ink.fillStyle = '#0000';
      ink.fillStyle = color;
      ink.fillRect(0, 0, 1, 1);
      colors.set(color, [...ink.getImageData(0, 0, 1, 1).data]);
    }
    return colors.get(color);
  }
  let gone = false, themed = '', grounds = [];
  function bare() {
    if (gone) return;
    const main = document.querySelector('html[data-dframe] .dframe-root > main.dframe-content'), keep = new Set(), kept = new Set();
    if (main) {
      // The page's own colors change only with the theme, so they are read once for each.
      const root = document.documentElement, theme = root.className + '|' + root.getAttribute('data-mode') + '|' +
        root.getAttribute('data-theme') + '|' + matchMedia('(prefers-color-scheme: dark)').matches;
      if (themed !== theme) {
        const swatch = document.createElement('i');
        swatch.style.display = 'none';
        main.append(swatch);
        // Pages such as Library paint the whiter popover color instead, and Plugins white.
        grounds = ['--cds-page-bg', '--cds-ground', '--df-bg-page', '--cds-surface-0', '--cds-surface-1', '--cds-surface-2', '--cds-surface-popover'].map(name => {
          swatch.style.backgroundColor = 'var(' + name + ', transparent)';
          return rgba(getComputedStyle(swatch).backgroundColor);
        }).filter(ground => ground[3] > 200);
        swatch.remove();
        themed = theme;
      }
      const solid = style => {
        const color = rgba(style.backgroundColor);
        return color[3] > 100 && grounds.some(ground => [0, 1, 2].every(i => Math.abs(ground[i] - color[i]) < 5));
      };
      const check = (node, full) => {
        const own = getComputedStyle(node), parts = new Set((fills.get(node) || '').split(' ').filter(Boolean));
        if (solid(own) && (full || own.borderRadius === '0px')) parts.add('self');
        if (full) for (const part of ['before', 'after']) {
          const style = getComputedStyle(node, '::' + part);
          if (style.content !== 'none' && solid(style)) parts.add(part);
        }
        if (parts.size) { keep.add(node); fills.set(node, [...parts].join(' ')); }
        return own;
      };
      // In a split view each page or chat has a pane of its own, side by side or stacked.
      const panes = [...main.querySelectorAll('.dframe-pane')], split = panes.length > 1;
      for (const page of split ? panes : [main]) {
        const first = page.querySelector(work);
        // With one side of a split view expanded, the other is hidden, but a chat there is still a chat.
        if (!page.offsetWidth || first && (split && !page.checkVisibility({ visibilityProperty: true }) || seeable(first) || [...page.querySelectorAll(work)].some(seeable))) continue;
        // How wide the page is: its own pane where there is one, such as Plugins beside
        // the sidebar, not the area under the sidebar too.
        const primary = page === main ? main.querySelector('.dframe-pane-primary') : null;
        const inner = main.querySelector(':scope > .dframe-content-inner') || main;
        const tops = [], width = primary?.offsetWidth ? primary.clientWidth : page === main ? inner.clientWidth : page.clientWidth;
        const left = primary?.offsetWidth || page !== main ? 0 : parseFloat(getComputedStyle(inner).paddingLeft) || 0;
        const wide = width - left - 40;
        let most = 800;
        const walk = node => {
          for (const part of node.children) {
            if (!(part instanceof HTMLElement) || part.matches('[data-approval-prompt], [data-approval-card-root], [role="dialog"], [role="alert"], [role="status"], .dframe-content-banner, .dframe-row-over-unpinned-header, [data-cds="Banner"], textarea, pre') || --most < 0) continue;
            // In a wide window a page's middle column can be narrower than half of it.
            if (part.offsetWidth < Math.min(wide * 0.5, 640)) { if (getComputedStyle(part).display === 'contents') walk(part); continue; }
            // A group heading in a list, such as Today or Yesterday, that sticks while its
            // rows scroll under it. Cleared, it would let rows show through its text, and a
            // see-through color wouldn't hide them either. So it stays where it is in the list.
            // Once marked it no longer looks like one, so the mark itself counts too.
            const look = getComputedStyle(part);
            if (part.offsetHeight && part.offsetHeight <= 48 && (bands.has(part) || look.position === 'sticky' && solid(look)) &&
                !part.querySelector('button, input, a, [role="tab"], [role="tablist"], [role="button"]')) {
              kept.add(part); bands.add(part);
              walk(part);
              continue;
            }
            const full = part.offsetWidth >= wide, own = check(part, full);
            if (full && own.position === 'sticky' && parseFloat(own.top) >= 0 && part.offsetHeight) tops.push(part);
            walk(part);
          }
        };
        walk(page);
        // What scrolls under a bar that stays at the top fades out below it.
        for (const bar of tops) {
          let next = bar.nextElementSibling;
          while (next && (!next.offsetHeight || getComputedStyle(next).position === 'sticky')) next = next.nextElementSibling;
          if (!next) continue;
          veil(next);
          // The fade is the edge, so the line that comes with scrolling isn't needed.
          if (bar.querySelector('[data-orientation][data-variant="underline"]')) continue;
          for (const line of bar.querySelectorAll('*')) if (line.offsetHeight === 1 && line.offsetWidth >= wide && !line.childElementCount || lines.has(line)) kept.add(line);
        }
      }
    }
    for (const node of [...fills.keys()]) if (!keep.has(node)) { node.removeAttribute('data-wh-fill'); fills.delete(node); }
    for (const [node, parts] of fills) if (node.getAttribute('data-wh-fill') !== parts) node.setAttribute('data-wh-fill', parts);
    for (const line of lines) if (!kept.has(line)) { line.removeAttribute('data-wh-line'); lines.delete(line); }
    for (const band of bands) if (!kept.has(band)) { band.removeAttribute('data-wh-band'); bands.delete(band); }
    for (const line of kept) {
      if (bands.has(line)) { if (!line.hasAttribute('data-wh-band')) line.setAttribute('data-wh-band', ''); continue; }
      line.setAttribute('data-wh-line', ''); lines.add(line);
    }
  }
  // A page arrives in pieces, and a bar can get its color once the page scrolls.
  // It waits for the page to be quiet for a moment, or at most a second and a half,
  // then runs when the browser is idle. A reply that streams in, or a scroll, only
  // pushes it back.
  let baring = 0, settled = 0, since = 0;
  function rebare() {
    const now = performance.now();
    if (!since) since = now;
    clearTimeout(settled);
    settled = setTimeout(run, now - since > 1500 ? 0 : 300);
  }
  function run() {
    if (dragging()) return waiting.add(rebare);
    since = 0;
    tried = false;
    early = 0;
    cancelIdleCallback(baring);
    baring = requestIdleCallback(bare, { timeout: 500 });
  }
  // Coming from a page to a chat, the page's extra color mustn't stay behind until then.
  let hurry = 0, tried = false, early = 0;
  // A page that is opening is cleared before it is first drawn, or its solid parts would
  // show for a moment. It arrives in pieces, so a few times, until it has settled.
  const opening = () => early < 5 && !!document.querySelector('.dframe-root > main.dframe-content [data-route-outlet]:not([data-holds-transcript])');
  function arrived() {
    hurry = 0;
    if (gone || dragging()) return;
    if (opening()) { early++; bare(); } else chatted();
  }
  function chatted() {
    if (tried || ![...fills.keys()].some(node => [...node.querySelectorAll(work)].some(seeable))) return;
    tried = true;
    bare();
  }
  const parts = new MutationObserver(records => {
    if (!hurry && (fills.size && !tried || opening())) hurry = requestAnimationFrame(arrived);
    const last = records[records.length - 1].target;
    if (!last.closest?.('[data-wh-sky], [data-wh-stage]')) rebare();
  });
  parts.observe(document.body, { childList: true, subtree: true });
  document.addEventListener('scroll', rebare, { capture: true, passive: true });
  // Where the bars that stay at the top end, and how far from there each part
  // under them starts. A style moves the edge of the fade from that.
  const under = '[data-cds-part="toolbar-ground"], .cds-page-body, [data-scrolls-under-page-header]';
  const veils = new Map();
  // Everything is read before anything is marked. The marks only change how things are
  // painted, never where they sit, so the order changes no result, only the work.
  function look(key) {
    const { scroller, bars, parts } = veils.get(key);
    if (!key.isConnected) return () => drop(key);
    let end = -Infinity;
    const stays = bars.map(bar => {
      const { position, top } = getComputedStyle(bar), tall = bar.offsetHeight, on = position === 'sticky' && tall > 0;
      if (on) end = Math.max(end, (parseFloat(top) || 0) + tall);
      return on;
    });
    const start = scroller.getBoundingClientRect().top + scroller.clientTop - scroller.scrollTop;
    const tops = end > 0 ? parts.map(part => part.getBoundingClientRect().top) : [];
    return () => {
      bars.forEach((bar, i) => bar.toggleAttribute('data-wh-veils', stays[i]));
      parts.forEach((part, i) => {
        part.toggleAttribute('data-wh-veil', end > 0);
        if (end > 0) part.style.setProperty('--wh-drop', Math.round(tops[i] - start - end) + 'px');
      });
    };
  }
  function measure(key) { look(key)(); }
  function drop(key) {
    const { bars, parts } = veils.get(key);
    for (const part of parts) { part.removeAttribute('data-wh-veil'); part.style.removeProperty('--wh-drop'); spans.unobserve(part); }
    for (const bar of bars) { bar.removeAttribute('data-wh-veils'); spans.unobserve(bar); }
    veils.delete(key);
  }
  const again = () => { for (const mark of [...veils.keys()].map(look)) mark(); };
  const spans = new ResizeObserver(unlessDragging(again)), turns = new MutationObserver(again);
  function veil(node) {
    const page = !node.matches('[data-cds-part="toolbar-ground"]');
    let first = page ? node : null, scroller = node.parentElement;
    for (; scroller && !/auto|scroll/.test(getComputedStyle(scroller).overflowY); scroller = scroller.parentElement) {
      if (!first && getComputedStyle(scroller).position === 'sticky') first = scroller;
    }
    if (!first || !scroller) return;
    const bars = page ? [] : [first], parts = page ? [first] : [];
    if (page) for (let bar = first.previousElementSibling; bar; bar = bar.previousElementSibling) if (!bar.matches(under)) bars.push(bar);
    for (let part = first.nextElementSibling; part && parts.length < 24; part = part.nextElementSibling) {
      if (part.offsetHeight > 0 && getComputedStyle(part).position !== 'sticky') parts.push(part);
    }
    if (!bars.length || !parts.length) return;
    const old = veils.get(first);
    if (old && old.bars.length === bars.length && old.parts.length === parts.length && old.parts.every((part, n) => part === parts[n])) return;
    if (old) drop(first);
    veils.set(first, { scroller, bars, parts });
    measure(first);
    for (const part of parts) spans.observe(part);
    for (const bar of bars) { spans.observe(bar); turns.observe(bar, { attributeFilter: ['style', 'class'] }); }
  }
  function shown(event) {
    const button = event.target;
    if (event.animationName === 'wh-shown' && button.matches('[data-chat-input-conversation]')) return settle(button);
    if (event.animationName === 'wh-shown' && button.matches('[data-pane-mini-card], [data-session-rail-flat="raised"]')) return float(button);
    if (event.animationName === 'wh-shown' && button.matches(under)) return veil(button);
  }
  // Code's floating side chat and session details: the chat blurs under them, as under a menu.
  function float(card) {
    if (mode < 2 || floats.has(card)) return;
    floats.add(card);
    sized.observe(card);
    const body = card.closest('.engine-veil-host');
    if (body) sized.observe(body);
    for (let n = card; n && n !== body; n = n.parentElement) slides.observe(n, { attributes: true, attributeFilter: ['style', 'data-open', 'data-shown', 'data-mini-corner'] });
    moved();
  }
  document.addEventListener('animationstart', shown, true);
  const watched = new WeakSet();
  const hosts = new MutationObserver(watch);
  function watch() {
    const tops = [...document.body.children, ...document.getElementById('portal-root')?.children || []];
    for (const node of tops) {
      if (watched.has(node) || node === defs || /^(root|portal-root)$/.test(node.id) || /^(SCRIPT|STYLE)$/.test(node.tagName)) continue;
      watched.add(node);
      changes.observe(node, { subtree: true, childList: true, attributes: true, attributeFilter: ['style', 'hidden', 'data-open', 'data-side'] });
    }
    moved();
  }
  hosts.observe(document.body, { childList: true });
  const portals = document.getElementById('portal-root');
  if (portals) hosts.observe(portals, { childList: true });
  addEventListener('resize', moved);
  globalThis.whMenus = { stop() {
    document.removeEventListener('animationstart', shown, true);
    cancelAnimationFrame(frame);
    clearTimeout(wait);
    clearTimeout(tipped);
    document.removeEventListener('pointerover', enter, true);
    changes.disconnect();
    peeks.disconnect();
    clearTimeout(faded);
    slides.disconnect();
    for (const card of floats) card.removeAttribute('data-wh-frost');
    floats.clear();
    for (const root of document.querySelectorAll('[data-wh-peek]')) root.removeAttribute('data-wh-peek');
    sized.disconnect();
    hosts.disconnect();
    removeEventListener('resize', moved);
    for (const layer of [...layers.keys()]) release(layer);
    for (const menu of marked) menu.removeAttribute('data-wh-glass');
    for (const card of document.querySelectorAll('[data-wh-wait]')) card.removeAttribute('data-wh-wait');
    defs.remove();
    drags.disconnect();
    waiting.clear();
    for (const dock of [...docks.keys()]) leave(dock);
    parts.disconnect();
    document.removeEventListener('scroll', rebare, true);
    gone = true;
    cancelAnimationFrame(hurry);
    clearTimeout(settled);
    cancelIdleCallback(baring);
    for (const node of fills.keys()) node.removeAttribute('data-wh-fill');
    for (const line of lines) line.removeAttribute('data-wh-line');
    for (const band of bands) band.removeAttribute('data-wh-band');
    for (const key of [...veils.keys()]) drop(key);
    spans.disconnect();
    turns.disconnect();
    delete globalThis.whMenus;
  } };
  watch();
  // Pages that were open before this ran.
  for (const node of document.querySelectorAll('.dframe-content-inner :is(' + under + ')')) veil(node);
  for (const card of document.querySelectorAll('[data-pane-mini-card], [data-session-rail-flat="raised"]')) float(card);
  rebare();
})`;
  // Switching from Code to Chat plays a short scene over the title.
  const scene = `(speed => {
  globalThis.whScene?.stop();
  if (!speed || !document.body) return;
  // With Windows' Animation effects off, Clawd stays still: no acts, and he can't be
  // dragged. Turning animations back on brings them back.
  const motion = matchMedia('(prefers-reduced-motion: reduce)');
  (function begin() {
  if (motion.matches) {
    const wake = () => { if (motion.matches) return; motion.removeEventListener('change', wake); delete globalThis.whScene; begin(); };
    motion.addEventListener('change', wake);
    globalThis.whScene = { told() {}, stop() { motion.removeEventListener('change', wake); delete globalThis.whScene; } };
    return;
  }
  let end = null;
  // Each gets a turn before one comes back.
  const turns = { away: [], come: [] };
  const acts = { away: ['push', 'dozer', 'eat', 'bounce', 'erase'], come: ['write', 'plain', 'write', 'eggs'] };
  function turn(kind) {
    if (!turns[kind].length) turns[kind] = kind === 'come' ? [...acts.come].reverse() : shuffle(acts.away);
    return turns[kind].pop();
  }
  // His poses at the laptop. Each block is a color, then x, y, width and height.
  const typist = [
    'c69gcc2b44cmf33cmi21c6l23cal23cgl23ckl23did22d8e31',
    'c68gccma44c2d44cme31cmf21c6k24cak24cgk24ckk24d8a22dia22gn522gp622gr733gn941',
    'cm744c68gcc2d44c6k24cak24cgk24ckk24d8a22dia22gs116gn651',
    'c68gcc2c44cmd27coe11coh23c6k24cak24cgk24ckk24d8b22dib22gwb24gvc14gyc12gud14gof62gwf11',
    'c68gcc2d44cmh44c6k24cak24cgk24ckk24d8b22dib22gyi12gxj12gwk12gvl12gum12gpn51',
    'c68gcc2b44cmc44c6k24cak24cgk24ckk24d8b22dib22gyk21gwl21gum21gpn61',
    'ca44gck446c961eco614c772hce76dcka3acbk24chk24clk24s772ds7k14dab22dkb22gyh12gxi12gwj12gvk12gul12gpm51',
    'c89gbcoa17cpb26crc15coi45c8k23cck23cik23cmk23c7m12cbm12chm12clm12c8n11ccn11cin11cmn11s894bsoa17spe13sqf12srg11s8k23s7m12s8n11dec23dmc23gyi12gxj12gwk12gvl12gum12gpn51',
    'c8agbcog35crh14c8l22ccl22cil22cml22c7m12cbm12chm12clm12c8n11ccn11cin11cmn11s8a4bsrh14sok31s8l22s7m12s8n11ded22dmd22gyh12gxi12gwj12gvk12gul12gpm51',
    'c8agbcof34cok43c8l22ccl22cil22cml22c7m12cbm12chm12clm12c8n11ccn11cin11cmn11s8a4bsok43s8l22s7m12s8n11ded22dmd22gyi12gxj12gwk12gvl12gum12gpn51',
    'c8agbcof45cok32c8l22ccl22cil22cml22c7m12cbm12chm12clm12c8n11ccn11cin11cmn11s8a4bsof42srh13s8l22s7m12s8n11ded22dmd22gyi12gxj12gwk12gvl12gum12gpn51',
    'c79gbcna1dcob26cqc15coh16cpi25c8k23cck23cik23clk21crk13cml13c7m12cbm12chm12clm12c8n11ccn11cin11s794bsna17soe13spf12sqg11s8k23s7m12s8n11ddc23dlc23gxe12gwf12gvg12guh12gti12grj21',
    'c68gcc4d24cmd25coe14cpf13cqg22cmi11c6k24cak24cgk24ckk24s6825s8c21s9d15s6h31s6i26dab22dkb22god21gpe21gqf31gsg23gni51',
    'c69gcc2b44cmg33cmj21c6l23cal23cgl23ckl23d8d22did22',
  ];
  function play(sidebar, kind) {
    end?.();
    quit();
    const body = sidebar.querySelector(':scope > .dframe-sidebar-body'), root = sidebar.closest('.dframe-root');
    if (!body || !root || root.hasAttribute('data-collapsed') || matchMedia('(prefers-reduced-motion: reduce)').matches) return;
    if (getComputedStyle(body, '::after').content === 'none') return;
    const box = body.getBoundingClientRect(), own = getComputedStyle(body);
    const left = parseFloat(own.paddingLeft), top = parseFloat(own.paddingTop);
    if (box.width < 120) return;
    const act = turn(kind);
    if (act === 'plain') return;
    const make = (tag, parent, text) => {
      const node = document.createElement(tag);
      if (text) node.textContent = text;
      parent.append(node);
      return node;
    };
    const stage = document.createElement('div');
    stage.setAttribute('data-wh-stage', '');
    stage.setAttribute('aria-hidden', 'true');
    const words = make('p', stage);
    make('span', words, 'Claude ');
    const letters = [...'Code'].map(letter => make('span', words, letter));
    const line = make('span', words), burst = make('b', make('i', stage)), sky = make('canvas', stage), pen = sky.getContext('2d');
    line.style.cssText = 'width:0;height:0';
    document.documentElement.append(stage);
    const em = parseFloat(getComputedStyle(stage).fontSize), unit = em * 0.0446, wide = box.width - left;
    // Room above the title to jump in.
    const head = Math.round(Math.min(em * 1.2, box.top + top)), high = head + em * 1.5, ratio = devicePixelRatio;
    Object.assign(stage.style, { left: box.left + left + 'px', top: box.top + top - head + 'px', width: wide + 'px', height: high + 'px' });
    stage.style.setProperty('--wh-head', head + 'px');
    sky.width = wide * ratio;
    sky.height = high * ratio;
    Object.assign(sky.style, { width: wide + 'px', height: high + 'px' });
    document.documentElement.setAttribute('data-wh-acting', '');
    const base = line.getBoundingClientRect().bottom - stage.getBoundingClientRect().top, feet = head + 2 + em * 0.986, seatX = 7 + em / 2, off = wide + em * 1.4;
    const spots = letters.map(n => ({ x: n.offsetLeft, w: n.offsetWidth, mid: n.offsetLeft + n.offsetWidth / 2 }));
    letters.forEach(n => { n.style.transformOrigin = '50% ' + (base - n.offsetTop) + 'px'; });
    const part = (t, from, to) => clamp((t - from) / (to - from), 0, 1), slow = n => n * n, hop = n => 4 * n * (1 - n);
    const set = (n, x, y, spin, tall, shown) => {
      letters[n].style.transform = 'translate(' + x + 'px,' + y + 'px) rotate(' + spin + 'deg) scaleY(' + tall + ')';
      letters[n].style.opacity = shown;
    };
    const draw = (x, y, spin, paint, fat = 1, tall = 1) => {
      pen.save();
      pen.translate(x, y);
      pen.rotate(spin * Math.PI / 180);
      pen.scale(unit * fat, unit * tall);
      blocks(pen, paint);
      pen.restore();
    };
    const step = t => Math.floor(t / 100) % 2, sway = t => [0, 4, 0, -4][Math.floor(t / 100) % 4];
    const walk = (t, x, mood = 'walk', spin = sway(t)) => draw(x, feet - step(t) * em * 0.05, spin, put => figure(put, mood, step(t)));
    // Letters in front of what pushes them pile up.
    const shove = (edge, loose) => letters.forEach((_, n) => {
      const { x, w } = spots[n], to = Math.max(x, edge), moved = to - x;
      set(n, moved, 0, loose && moved ? Math.min(1, moved / em) * [-9, 12, -14, 8][n] : 0, 1, 1);
      edge = to + w * (loose ? 0.72 : 1);
    });
    // Gets his laptop out, types on it and puts it away, as on the new chat page.
    const exact = n => Math.round(n * ratio) / ratio, deskX = Math.min(seatX, 13 * unit + 1);
    const laptop = (t, from, start, shut, x) => {
      const n = t < from ? 0 : t < start ? Math.min(7, Math.floor((t - from) / (start - from) * 8)) : t < shut ? 8 + Math.floor((t - start) / 83.5) % 3 : 11 + Math.min(2, Math.floor((t - shut) / 110));
      // Once he has turned, he pulls it closer, clear of the title.
      draw(exact(x - (n > 5 && n < 12 ? 4 * unit : 0)), exact(feet), 0, put => {
        for (const [, color, a, b, w, h] of typist[n].matchAll(/(.)(.)(.)(.)(.)/g)) put({ c: clay, s: '#be684d', d: dark, g: steel }[color], parseInt(a, 36) - 14, parseInt(b, 36) - 24, parseInt(w, 36), parseInt(h, 36));
      });
    };
    // The title's own cursor, standing on the line.
    const shown = getComputedStyle(body, '::after'), [thick, tall] = shown.backgroundSize.split(' ').map(parseFloat), stands = exact(tall);
    const caret = (t, x) => {
      if (shown.backgroundImage === 'none' || Math.floor(t / 130) % 4 === 3) return;
      pen.fillStyle = clay;
      pen.fillRect(exact(x + em * 0.1), exact(base) - stands, thick, stands);
    };
    const crumbs = [], hatched = [];
    // Draws the act at a time in ms. Once he is gone, the logo comes back.
    const shows = {
      push: [1860, t => {
        const meet = spots[0].x - 11 * unit, gone = off - seatX;
        const x = t < 780 ? mix(seatX, meet, part(t, 0, 780)) : meet + slow(part(t, 910, 1860)) * gone;
        walk(t, x, 'walk', t < 780 ? sway(t) : 0);
        shove(x + 11 * unit, false);
      }],
      dozer: [2150, t => {
        const x = t < 500 ? mix(-em * 1.6, seatX, smooth(part(t, 0, 500))) : mix(seatX, off + em, slow(part(t, 900, 2150)) * 0.6 + part(t, 900, 2150) * 0.4);
        const up = part(t, 450, 800), shake = t > 850 ? step(t * 1.6) * 0.6 : 0;
        if (t > 850 && Math.random() < 0.2) crumbs.push({ x: x - 5 * unit, y: feet - 24 * unit, dx: -0.02, dy: -0.04, color: steel, t });
        const rider = () => draw(up < 1 ? seatX : x - 3 * unit, feet - (up ? mix(0, 11, up) + hop(up) * 8 : 0) * unit - shake, 0, put => figure(put, up < 1 ? 'wide' : 'happy', 0, up > 0 && up < 1));
        if (up >= 1) rider();
        draw(x, feet - shake, 0, put => {
          put(iron, 7, -20, 2, 8);
          put(gold, -13, -11, 24, 7);
          put('#d99b2b', -13, -6, 24, 2);
          put(iron, -15, -5, 28, 6);
          for (let n = 0; n < 4; n++) put(steel, -13 + n * 7 + step(t * 2), -4, 3, 3);
          put(iron, 11, -6, 5, 2);
          put(steel, 16, -14, 2, 15);
          put(steel, 18, -1, 2, 2);
        });
        if (up < 1) rider();
        shove(x + 18 * unit, true);
      }],
      eat: [2500, t => {
        const first = 620, each = 250, at = n => spots[n].mid - em * 0.1, now = (t - first) / each;
        const n = clamp(Math.floor(now), 0, 3), last = first + each * 4;
        const x = t < first ? mix(seatX, at(0), smooth(part(t, 0, first))) : t < last ? mix(at(n), at(Math.min(3, n + 1)), smooth(part(now - n, 0.55, 1))) : mix(at(3), off, slow(part(t, last + 420, 2500)));
        const bite = now >= 0 && now < 4 ? now - n : 1, full = part(t, first, last), burp = part(t, last + 100, last + 320);
        letters.forEach((_, k) => {
          const taken = k < n || t >= last ? 1 : k === n && now >= 0 ? part(bite, 0.15, 0.45) : 0;
          set(k, (at(k) - spots[k].mid) * taken, -em * 0.15 * taken, taken * 40, 1 - taken, taken < 1 ? 1 : 0);
        });
        if (bite > 0.3 && bite < 0.5 && Math.random() < 0.3) for (const way of [-1, 1]) crumbs.push({ x: x + way * em * 0.5, y: feet - em * 0.3, dx: way * (0.03 + Math.random() * 0.05), dy: -0.07, color: getComputedStyle(words).color, t });
        const moves = t < first || t > last + 420, jaw = t < first - 120 ? 0 : t < last ? Math.abs(Math.cos(bite * Math.PI)) * 4 : hop(burp) * 4;
        draw(x, feet - (moves ? step(t) * em * 0.05 : 0), moves ? sway(t) * 0.6 : 0, put => {
          figure(put, t > last ? 'happy' : moves ? 'walk' : 'open', step(t));
          if (jaw > 0.6) { put(dark, -3, -9.5, 6, jaw); put(rust, -1.5, -10.5 + jaw, 3, 1); }
        }, 1 + full * 0.16, 1 - hop(burp) * 0.08);
      }],
      bounce: [2350, t => {
        // Like a certain desk lamp: from letter to letter, until each one is flat.
        const start = 260, leap = 440, each = 330, lands = [0, 1, 2, 3].map(n => start + leap + each * n);
        const tall = [0.68, 0.5, 0.72, 0.5].map(n => n * em), last = lands[3] + each;
        const flat = n => t < lands[n] ? 1 : mix(1, 0.1, part(t, lands[n], lands[n] + 110));
        letters.forEach((_, n) => set(n, 0, 0, 0, flat(n), 1 - part(t, lands[n] + each * 0.8, lands[n] + each * 1.5)));
        let x = seatX, y = feet, squash = 1;
        if (t < start) squash = 1 - 0.28 * Math.sin(part(t, 60, start) * Math.PI * 0.75);
        else if (t < lands[0]) {
          const n = part(t, start, lands[0]);
          x = mix(seatX, spots[0].mid, n);
          y = mix(feet, base - tall[0], n) - hop(n) * em * 0.8;
        } else if (t < last) {
          const n = Math.min(3, Math.floor((t - lands[0]) / each)), k = (t - lands[n]) / each;
          if (k < 0.36 || n === 3 && k < 0.45) { x = spots[n].mid; y = base - tall[n] * flat(n); squash = 1 - 0.3 * Math.sin(part(k, 0, 0.36) * Math.PI); }
          else if (n < 3) { const m = part(k, 0.36, 1); x = mix(spots[n].mid, spots[n + 1].mid, m); y = mix(base - tall[n] * 0.1, base - tall[n + 1], m) - hop(m) * em * 0.55; }
          else { x = spots[3].mid; y = base; }
        } else {
          const gone = (t - last) / 300, m = gone % 1;
          x = mix(spots[3].mid, off, part(t, last, 2350));
          y = feet - hop(m) * em * 0.55;
          squash = m < 0.12 || m > 0.9 ? 0.85 : 1;
        }
        draw(x, y, 0, put => figure(put, squash < 0.9 ? 'shut' : 'open', 0), 2 - squash, squash);
      }],
      erase: [2900, t => {
        const start = 1080, each = 167, n = clamp(Math.floor((t - start) / each) + 1, 0, 4), last = start + each * 4, shut = last + 80;
        letters.forEach((_, k) => set(k, 0, 0, 0, 1, k < 4 - n ? 1 : 0));
        if (t > 700 && t < shut + 200) caret(t, n === 4 ? spots[0].x : spots[3 - n].x + spots[3 - n].w);
        if (t < shut + 340) laptop(t, 250, start, shut, mix(seatX, deskX, smooth(part(t, 0, 250))));
        else walk(t, mix(deskX, -em * 1.2, slow(part(t, shut + 340, 2900))));
      }],
      // To the Code tab: he gets out his laptop, and types it.
      write: [2900, t => {
        const start = 1440, each = 167, n = clamp(Math.floor((t - start) / each) + 1, 0, 4), last = start + each * 4, shut = last + 160;
        letters.forEach((_, k) => set(k, 0, 0, 0, 1, k < n ? 1 : 0));
        if (t > 1000 && t < shut + 200) caret(t, n ? spots[n - 1].x + spots[n - 1].w : spots[0].x);
        if (t < 600) walk(t, mix(-em * 1.2, deskX, smooth(part(t, 180, 600))));
        else if (t < shut + 340) laptop(t, 610, start, shut, deskX);
        else draw(mix(deskX, seatX, smooth(part(t, shut + 340, shut + 540))), feet, 0, put => figure(put, t < 2780 ? 'happy' : 'open', 0));
      }],
      // To the Code tab: he lays the letters as eggs, from the right, and they hatch in order.
      eggs: [3600, t => {
        const lay = k => 600 + k * 400, hatch = n => 2350 + n * 230, done = lay(3) + 220;
        const shell = '#efe3cd', shade = '#d8c4a0', rim = '#a8916b';
        const egg = (put, cracked) => {
          for (const [x, y, w, h] of [[-2, -13, 4, 1], [-3, -12, 6, 1], [-4, -11, 8, 2], [-5, -9, 10, 6], [-4, -3, 8, 2], [-3, -1, 6, 1], [-2, 0, 4, 1]]) put(rim, x, y, w, h);
          for (const [x, y, w, h] of [[-2, -12, 4, 1], [-3, -11, 6, 2], [-4, -9, 8, 6], [-3, -3, 6, 2], [-2, -1, 4, 1]]) put(shell, x, y, w, h);
          put(shade, 2, -9, 2, 6); put(shade, 1, -3, 2, 2); put('#fffaf0', -3, -9, 1, 2);
          if (cracked) [[-4, -7], [-2, -6], [0, -7], [2, -6]].forEach(([x, y]) => put(rim, x, y, 2, 1));
        };
        // The eggs first, so he stands in front of them.
        letters.forEach((_, n) => {
          const at = lay(3 - n), h = hatch(n);
          if (t < h + 220) {
            set(n, 0, 0, 0, 1, 0);
            if (t < at + 100) return;
            const pop = 0.4 + 0.6 * smooth(part(t, at + 100, at + 200)), wob = part(t, h - 160, h + 220);
            draw(spots[n].mid, base, wob > 0 && wob < 1 ? Math.sin(wob * Math.PI * 6) * 10 : 0, put => egg(put, t > h + 60), pop * 1.35, pop * 1.35);
            return;
          }
          if (!hatched[n]) {
            hatched[n] = true;
            for (let p = 0; p < 7; p++) crumbs.push({ x: spots[n].mid + (p - 3) * unit * 1.5, y: base - 9.5 * unit, dx: (p - 3) * 0.025 + (Math.random() - 0.5) * 0.02, dy: -0.05 - Math.random() * 0.05, color: p % 2 ? shell : shade, t });
          }
          // The letter springs up out of it, a little too far, then settles.
          const k = part(t, h + 220, h + 440);
          set(n, 0, -hop(k) * em * 0.12, 0, k < 0.6 ? mix(0.2, 1.15, k / 0.6) : mix(1.15, 1, (k - 0.6) / 0.4), 1);
        });
        if (t < lay(0)) walk(t, mix(off, spots[3].mid, smooth(part(t, 0, lay(0)))));
        else if (t < done) {
          const k = Math.min(3, Math.floor((t - lay(0)) / 400)), into = t - lay(k);
          if (into < 220) {
            const sit = Math.sin(part(into, 0, 220) * Math.PI);
            draw(spots[3 - k].mid, feet, 0, put => figure(put, 'shut', 0), 1 + sit * 0.14, 1 - sit * 0.2);
          } else walk(t, mix(spots[3 - k].mid, spots[2 - k].mid, smooth(part(into, 220, 400))));
        } else if (t < done + 400) walk(t, mix(spots[0].mid, seatX, smooth(part(t, done, done + 400))));
        else draw(seatX, feet, 0, put => figure(put, t < 3480 ? 'happy' : 'open', 0));
      }],
    };
    const [gone, show] = shows[act], total = kind === 'away' ? gone + 1100 : gone;
    let time = 0, last = performance.now(), frame = 0;
    const paint = now => {
      frame = requestAnimationFrame(paint);
      const passed = Math.min(50, now - last) * speed / 100;
      last = now;
      time += passed;
      if (time >= total) return done();
      pen.setTransform(ratio, 0, 0, ratio, 0, 0);
      pen.clearRect(0, 0, wide, high);
      if (time < gone) show(time);
      else for (const letter of letters) letter.style.opacity = 0;
      for (const crumb of crumbs) {
        const age = time - crumb.t;
        if (age > 420) continue;
        pen.globalAlpha = 1 - age / 420;
        pen.fillStyle = crumb.color;
        pen.fillRect(crumb.x + crumb.dx * age, crumb.y + crumb.dy * age + age * age * 0.00025, unit * 2, unit * 2);
      }
      pen.globalAlpha = 1;
      // The logo blooms a moment after he has left, and folds up before he comes.
      const n = kind === 'away' ? part(time, gone + 250, total) : 1 - part(time, 0, 260), open = kind === 'away' ? 1 - (1 - n) ** 3 : smooth(n);
      burst.style.transform = 'scale(' + open + ') rotate(' + (open - 1) * 70 + 'deg)';
    };
    const done = end = () => {
      if (end === done) end = null;
      cancelAnimationFrame(frame);
      stage.remove();
      if (!end) document.documentElement.removeAttribute('data-wh-acting');
      seat();
    };
    paint(last);
  }
  // Clawd can be picked up from the Code tab's title. Let go, and he finds his
  // own way back up. Drawn in blocks, as he is elsewhere in the app.
  const clay = '#d97757', dark = '#141413', rust = '#c6613f', sand = '#ebdbbc', steel = '#8b8b8b', iron = '#5f5e5a', gold = '#f2b84b', fire = '#e8743b', paper = '#faf9f5';
  const ways = ['jetpack', 'rocket', 'balloons', 'propeller', 'saucer', 'leaps', 'plane'];
  // How steep the way home has to be, from 0 for level to 1 for straight up.
  const climbs = { rocket: [0.6, 1], balloons: [0.6, 1], leaps: [0.4, 1], plane: [-1, 0.6] };
  let toy = null, bag = [], stop = false;
  // Blocks of one color are filled as one shape, so that no seams show in between.
  function blocks(pen, paint) {
    let shape = null, last = '';
    const fill = () => { if (shape) { pen.fillStyle = last; pen.fill(shape); } };
    paint((color, x, y, w, h) => {
      if (color !== last) { fill(); shape = new Path2D(); last = color; }
      shape.rect(x, y, w, h);
    });
    fill();
  }
  const shuffle = list => list.map(item => [Math.random(), item]).sort((a, b) => a[0] - b[0]).map(pair => pair[1]);
  const mix = (a, b, n) => a + (b - a) * n, clamp = (n, a, b) => Math.min(b, Math.max(a, n));
  const smooth = n => n * n * (3 - 2 * n);
  function home() {
    const body = document.querySelector('.dframe-root:not([data-collapsed]) aside.dframe-sidebar[data-code-list] > .dframe-sidebar-body');
    if (!body || getComputedStyle(body, '::before').content === 'none') return null;
    const b = body.getBoundingClientRect(), own = getComputedStyle(body), em = parseFloat(getComputedStyle(body, '::before').fontSize);
    const left = b.left + parseFloat(own.paddingLeft) + 7, top = b.top + parseFloat(own.paddingTop) + 2 + em * 0.1;
    return { body, em, left, top, x: left + em / 2, y: top + em * 0.886 };
  }
  const grip = document.createElement('div');
  grip.setAttribute('data-wh-grip', '');
  grip.setAttribute('aria-hidden', 'true');
  grip.style.display = 'none';
  document.documentElement.append(grip);
  let held = null;
  const sizes = new ResizeObserver(() => seat());
  function seat() {
    putLine();
    if (toy) return;
    const base = end ? null : home();
    grip.style.display = base ? '' : 'none';
    if (base) Object.assign(grip.style, { left: base.left - 2 + 'px', top: base.top - 2 + 'px', width: base.em + 4 + 'px', height: base.em + 4 + 'px' });
  }
  const seated = event => { if (event.animationName === 'wh-seat') seat(); };
  addEventListener('animationstart', seated, true);
  function figure(put, mood, step, arms) {
    // The same measures as the logo, so he can settle into it unnoticed.
    const lift = arms ? [-14, -18][step] : -12.98;
    put(clay, -9, -17.31, 18, 12.98);
    put(clay, -10.99, lift, 3, 4.33);
    put(clay, 7.99, lift, 3, 4.33);
    const legs = mood === 'walk' || arms ? step ? [3.4, 5, 3.4, 5] : [5, 3.4, 5, 3.4] : [4.33, 4.33, 4.33, 4.33];
    [-9, -5, 3, 7].forEach((x, n) => put(clay, x, -5, 2, legs[n] + 0.67));
    for (const x of [-7, 5]) {
      if (mood === 'shut') put(dark, x, -11.5, 2, 1);
      else if (mood === 'happy') { put(dark, x - 1, -11.8, 1, 1); put(dark, x, -12.8, 2, 1); put(dark, x + 2, -11.8, 1, 1); }
      else put(dark, x, mood === 'wide' ? -14 : -12.98, 2, mood === 'wide' ? 3.2 : 2.17);
    }
  }
  function flame(put, x, y, long, beat) {
    put(gold, x, y, 2, long);
    put(fire, x + beat, y, 1, long + 1);
    put(fire, x - 1 + beat * 2, y + long - 1, 1, 2);
  }
  function rocket(put, burn, beat, seat) {
    [[2, -42], [4, -40], [6, -38], [8, -35]].forEach(([w, y], n) => put(rust, -w, y, w * 2, n === 3 ? 4 : 3));
    put(paper, -9, -31, 18, 31);
    put(sand, 5, -31, 4, 31);
    put(rust, -13, -8, 4, 11);
    put(rust, 9, -8, 4, 11);
    put(iron, -6, 0, 12, 2);
    put(iron, -7, -27, 14, 12);
    put(seat ? clay : '#b9d3dd', -6, -26, 12, 10);
    if (seat) { put(dark, -4, -23, 2, 3); put(dark, 2, -23, 2, 3); }
    if (burn) for (const x of [-5, -1, 3]) flame(put, x, 2, 5 + beat * 3 + (x === -1 ? 4 : 0), beat);
  }
  function balloon(put, x, y, color) {
    [[4, 0], [6, 1], [7, 3], [7, 8], [6, 11], [4, 13]].forEach(([w, at], n) => put(color, x - w, y + at, w * 2, n === 2 ? 5 : n === 3 ? 3 : 2));
    put(color, x - 1, y + 15, 2, 2);
    put('#ffffff88', x - 4, y + 3, 2, 3);
    const ties = 8;
    for (let n = 0; n <= ties; n++) put(steel, Math.round(mix(x, 0, n / ties)), Math.round(mix(y + 17, -17, n / ties)), 1, 2);
  }
  function saucer(put, beat, beam) {
    if (beam) for (let n = 0; n < 10; n++) put(n % 2 === beat ? '#f2b84b38' : '#f2b84b22', -7 - n, -38 + n * 4, 14 + n * 2, 4);
    put('#b9d3ddcc', -7, -56, 14, 8);
    put('#b9d3ddcc', -5, -58, 10, 2);
    put(steel, -16, -48, 32, 4);
    put(iron, -20, -45, 40, 4);
    put(steel, -13, -41, 26, 2);
    for (let n = 0; n < 5; n++) put(n % 2 === beat ? gold : fire, -17 + n * 8, -44, 2, 2);
  }
  function plane(put, beat, rider) {
    put(clay, -22, -19, 5, 9);
    put(paper, -20, -13, 34, 9);
    put(sand, -20, -6, 34, 2);
    put(rust, 14, -13, 4, 8);
    put(rust, -24, -12, 8, 2);
    if (rider) { put('#b9d3dd', 6, -17, 2, 4); rider(); put(paper, -10, -13, 18, 3); }
    put(rust, -9, -8, 16, 3);
    put(iron, -6, -4, 2, 3);
    put(iron, 6, -4, 2, 3);
    put(iron, -7, -2, 4, 2);
    put(iron, 5, -2, 4, 2);
    put(iron, 18, -10, 2, 2);
    put(steel, 20, beat ? -17 : -11, 1, beat ? 16 : 4);
  }
  // Each way up: how long it takes to get ready, its speed, and what to draw.
  const gear = {
    jetpack: { ready: 0.35, pace: 330, least: 0.9, most: 2.2 },
    rocket: { ready: 0.9, pace: 420, least: 0.9, most: 1.9 },
    balloons: { ready: 0.5, pace: 170, least: 1.8, most: 4 },
    propeller: { ready: 0.5, pace: 260, least: 1.5, most: 2.8 },
    saucer: { ready: 1.1, pace: 260, least: 1.2, most: 2.6 },
    plane: { ready: 0.5, pace: 300, least: 1.3, most: 2.8 },
    leaps: { ready: 0.2, pace: 380, least: 0.9, most: 2 },
    hop: { ready: 0, pace: 300, least: 0.35, most: 0.5 },
  };
  // The Clawd that sits on the new chat page, if he is there and at home.
  function resident() {
    // By name, or else by the size his animations are drawn at.
    const root = document.querySelector('[data-page-clawd="resident"], [data-testid="start-card-clawd"]') || document.querySelector('main svg[viewBox="0 0 2750 1850"]')?.parentElement?.parentElement;
    const box = root && [...root.querySelectorAll('*')].find(n => {
      const b = n.getBoundingClientRect();
      return b.width > 40 && b.width < 160 && Math.abs(b.width - b.height) < 2 && getComputedStyle(n).visibility !== 'hidden';
    });
    if (!box) return null;
    // He is drawn on a grid of 55, with his feet 9 above its edge.
    const b = box.getBoundingClientRect(), unit = b.height / 55;
    return { root, unit, x: b.left + b.width / 2, y: b.bottom - unit * 9 };
  }
  // What two Clawds do when they meet. Each gives their places after some
  // seconds, the visitor's first: he starts on the right, the other one at 0.
  const pose = { x: 0, y: 0, spin: 0, mood: 'happy', step: 0, arms: false, tall: 1 };
  const meets = {
    shake: [2, t => {
      const in2 = smooth(clamp(t / 0.35, 0, 1)), bob = t > 0.45 && t < 1.7 ? Math.sin(t * 22) : 0;
      return [{ x: mix(26, 13.5, in2), y: -Math.max(0, bob) }, { x: -13.5 * in2, y: -Math.max(0, -bob) }, t > 0.35 && t < 1.8 && (put => { put(clay, -4, -11 + bob * 2, 8, 3); put('#c6613f', -0.5, -11 + bob * 2, 1, 3); })];
    }],
    dance: [3, t => {
      const beat = Math.floor(t * 5) % 2, ring = t < 1 ? 0 : t < 2.2 ? smooth((t - 1) / 1.2) * Math.PI * 2 : 0, wide = mix(26, 14, smooth(clamp(t / 0.3, 0, 1)));
      const up = -Math.abs(Math.sin(t * Math.PI * 5)) * 4, lean = (beat ? 9 : -9);
      const note = put => [[-24, 0], [3, 0.5], [22, 0.25]].forEach(([x, late]) => { const n = (t * 0.8 + late) % 1; put(gold, x, -24 - n * 16, 3, 2); put(gold, x + 2, -30 - n * 16, 1, 7); });
      return [{ x: Math.cos(ring) * wide, y: up, spin: lean, step: beat, arms: true }, { x: -Math.cos(ring) * (wide - 26 + 12 + (26 - wide) * 1) * clamp(t / 0.3, 0, 1), y: up, spin: -lean, step: 1 - beat, arms: true }, note];
    }],
    leapfrog: [2.5, t => {
      const one = clamp(t / 0.7, 0, 1), two = clamp((t - 0.85) / 0.7, 0, 1), three = clamp((t - 1.7) / 0.7, 0, 1), arc = n => -4 * n * (1 - n) * 30;
      const duck = (n, on) => on && n > 0.2 && n < 0.8 ? 0.7 : 1;
      return [
        { x: 26 - 50 * one + 24 * two + 26 * three, y: arc(one) + arc(three), spin: 0, arms: one > 0 && one < 1 || three > 0 && three < 1, tall: duck(two, true) },
        { x: -26 * two + 0 * three, y: arc(two), spin: 0, arms: two > 0 && two < 1, tall: Math.min(duck(one, true), duck(three, true)) }];
    }],
    stack: [2.6, t => {
      const up = clamp(t / 0.5, 0, 1), down = clamp((t - 2.1) / 0.45, 0, 1), on = up === 1 && !down, sway = on ? Math.sin(t * 7) * 7 : 0;
      const give = up === 1 && t < 0.7 ? 0.8 : 1;
      return [{ x: mix(26, 0, up) + 26 * down + sway * 0.5, y: mix(0, -17.3 * give, up) * (1 - down) - 4 * 12 * (up * (1 - up) + down * (1 - down)), spin: sway, arms: on || up < 1, step: Math.floor(t * 8) % 2 },
        { x: 0, y: 0, spin: 0, tall: give, mood: on ? 'wide' : 'happy' }];
    }],
    piggyback: [3, t => {
      const up = clamp(t / 0.45, 0, 1), down = clamp((t - 2.5) / 0.45, 0, 1), ride = clamp((t - 0.55) / 1.85, 0, 1), runs = ride > 0 && ride < 1;
      const x = Math.sin(ride * Math.PI * 2) * 34, step = Math.floor(t * 12) % 2, lean = runs ? Math.cos(ride * Math.PI * 2) * 7 : 0;
      return [{ x: mix(26, x, up) + 26 * down, y: mix(0, -11, up) * (1 - down) - 4 * 10 * (up * (1 - up) + down * (1 - down)) - (runs ? step : 0), spin: lean, arms: runs, step, behind: true },
        { x, y: runs ? -step : 0, spin: lean, mood: runs ? 'walk' : 'happy', step }];
    }],
    swords: [3.3, t => {
      const ready = smooth(clamp(t / 0.35, 0, 1)), duel = t > 0.5 && t < 2.2, beat = Math.floor((t - 0.5) / 0.28), n = ((t - 0.5) / 0.28) % 1;
      const lunge = duel ? Math.sin(n * Math.PI) * 7 : 0, mine = duel && beat % 2 === 0, hit = duel && n > 0.35 && n < 0.65;
      // The visitor loses, politely, and is helped up.
      const fall = clamp((t - 2.2) / 0.25, 0, 1) - clamp((t - 2.85) / 0.3, 0, 1), armed = t > 0.3 && t < 2.8;
      const a = 22 - (mine ? lunge : -lunge * 0.4) + (1 - ready) * 4, b = -22 * ready + (duel && !mine ? lunge : mine ? -lunge * 0.4 : 0);
      const sword = (put, x, way, high) => { put(gold, x + way * 11 - 1, -12 + high, 2, 5); for (let k = 0; k < 8; k++) put(k === 7 ? paper : steel, x + way * (13 + k * 2) - 1, -11 + high - Math.round(k * 0.4), 2, 1.6); };
      return [{ x: a + fall * 4, y: 0, spin: fall * 80, mood: fall > 0.5 ? 'shut' : t < 2.2 ? 'open' : 'happy', step: beat % 2 }, { x: b, y: 0, mood: t < 2.2 ? 'open' : 'happy', step: beat % 2 },
        armed && (put => {
          if (t < 2.2) sword(put, a, -1, mine ? -2 : 1);
          sword(put, b, 1, t > 2.2 ? -5 : mine ? 1 : -2);
          if (hit) for (const [x, y] of [[-2, -15], [3, -17], [-5, -11], [5, -10], [0, -20]]) put(n > 0.5 ? gold : paper, (a + b) / 2 + x, y, 2, 2);
        })];
    }],
    swap: [1.5, t => {
      const bow = Math.sin(clamp(t / 0.6, 0, 1) * Math.PI), go = smooth(clamp((t - 0.65) / 0.8, 0, 1)), step = Math.floor(t * 10) % 2;
      return [{ x: 26 - 26 * go, y: -Math.sin(go * Math.PI) * 14, spin: -bow * 16, mood: bow > 0.6 ? 'shut' : go ? 'walk' : 'happy', step }, { x: 26 * go, y: 0, spin: bow * 16, mood: bow > 0.6 ? 'shut' : go ? 'walk' : 'happy', step }];
    }],
  };
  let dates = [];
  function meet(mate) {
    if (!dates.length) dates = shuffle(Object.keys(meets));
    const act = dates.pop();
    toy.way = 'meet';
    toy.time = 0;
    toy.mate = { ...mate, act, side: toy.at.x < mate.x ? -1 : 1, from: { ...toy.at }, trade: act === 'swap' || act !== 'swords' && Math.random() < 0.4 };
    mate.root.setAttribute('data-wh-mate', '');
  }
  function separate() {
    toy?.mate?.root.removeAttribute('data-wh-mate');
    if (toy) toy.mate = null;
  }
  // Draws both, and returns where the one who leaves is once they are done.
  function together(draw, grown) {
    const { act, side, from, trade, x, y, unit } = toy.mate, [long, show] = meets[act], come = 0.4, time = toy.time;
    const near = smooth(clamp(time / come, 0, 1)), t = clamp(time - come, 0, long), bye = clamp((time - come - long) / 0.4, 0, 1);
    const [mine, his, extra] = show(t), a = { ...pose, ...mine }, b = { ...pose, ...his };
    // Whoever stays ends up at the desk, and the other one beside it.
    const settle = (who, to) => {
      who.y = mix(who.y, 0, bye) - Math.sin(bye * Math.PI) * (Math.abs(who.x - to) > 2 ? 8 : 0);
      who.x = mix(who.x, to, bye);
      who.spin *= 1 - bye;
    };
    if (bye) { settle(a, trade ? 0 : 26); settle(b, trade ? 26 : 0); }
    const spot = who => ({ x: x + side * who.x * unit, y: y + who.y * unit });
    const one = who => {
      let at = spot(who);
      if (who === a && near < 1) at = { x: mix(from.x, at.x, near), y: mix(from.y, at.y, near) - Math.sin(near * Math.PI) * 18 };
      draw(at.x, at.y, side * who.spin, who === a ? mix(1, grown, near) : grown, put => figure(put, who.mood, who.step, who.arms), who.tall);
      return at;
    };
    const order = a.behind ? [a, b] : [b, a], at = new Map(order.map(who => [who, one(who)]));
    if (extra && !bye && near === 1) draw(x, y, 0, grown, put => extra(side < 0 ? (color, p, q, w, h) => put(color, -p - w, q, w, h) : put));
    toy.at = at.get(bye && trade ? b : a);
    return bye === 1;
  }
  function begin(at, hold) {
    const sky = document.createElement('canvas');
    sky.setAttribute('data-wh-sky', '');
    sky.setAttribute('aria-hidden', 'true');
    const ratio = devicePixelRatio;
    sky.width = innerWidth * ratio;
    sky.height = innerHeight * ratio;
    document.documentElement.append(sky);
    document.documentElement.setAttribute('data-wh-away', '');
    toy = { sky, pen: sky.getContext('2d'), ratio, at, hold, way: null, puffs: [], lean: 0, spin: 0, speed: 0, last: performance.now(), time: 0 };
    toy.frame = requestAnimationFrame(tick);
  }
  function finish() {
    if (!toy) return;
    separate();
    cancelAnimationFrame(toy.frame);
    toy.sky.remove();
    toy = null;
    for (const name of ['data-wh-away', 'data-wh-held']) document.documentElement.removeAttribute(name);
    seat();
  }
  function release() {
    const base = home();
    toy.hold = null;
    document.documentElement.removeAttribute('data-wh-held');
    if (!base || matchMedia('(prefers-reduced-motion: reduce)').matches) return finish();
    // Set down beside the other Clawd, he stays a while first.
    const mate = resident();
    if (mate && Math.abs(mate.x - toy.at.x) < mate.unit * 60 && Math.abs(mate.y - toy.at.y) < mate.unit * 45) return meet(mate);
    depart(base, 1);
  }
  function depart(base, grown) {
    toy.grown = grown;
    const far = Math.hypot(base.x - toy.at.x, base.y - toy.at.y);
    const steep = (toy.at.y - base.y) / Math.max(1, far);
    // Every way that suits the trip gets a turn before one comes back.
    const suits = way => way !== toy.before && (!climbs[way] || steep >= climbs[way][0] && steep <= climbs[way][1]);
    let next = bag.findLastIndex(suits);
    if (next < 0) { bag = shuffle(ways); next = bag.findLastIndex(suits); }
    toy.way = toy.before = far < base.em * 2 ? 'hop' : bag.splice(next, 1)[0];
    const { pace, least, most } = gear[toy.way];
    Object.assign(toy, { from: { ...toy.at }, far, steep, time: 0, trip: clamp(far / pace, least, most), turns: 0, landed: 0 });
  }
  function place(base, n) {
    const { from, way, far, steep } = toy;
    if (way === 'leaps' || way === 'hop') {
      const hops = way === 'hop' ? 1 : 3, part = Math.min(hops - 1, Math.floor(n * hops)), m = n * hops - part;
      const high = Math.max(base.em, far * 0.22) * (way === 'hop' ? 0.8 : 1);
      // Upward bounds that swing from side to side and end at the title.
      const stop = k => ({ x: mix(from.x, base.x, k / hops) + (k > 0 && k < hops ? (k % 2 ? 1 : -1) * Math.min(60, far * 0.2) : 0), y: mix(from.y, base.y, k / hops) });
      const a = stop(part), b = stop(part + 1);
      return { x: mix(a.x, b.x, m), y: mix(a.y, b.y, m) - 4 * high * m * (1 - m), spin: way === 'hop' ? 0 : smooth(m) * 360 * (b.x < a.x ? -1 : 1), squash: m < 0.12 || m > 0.9 };
    }
    // Up first, then in from below.
    const m = way === 'rocket' ? n * n * (1.6 - 0.6 * n) : smooth(n), 
      // Near the top of the window there is little room to climb.
      rise = clamp(Math.max(50, Math.abs(from.y - base.y) * 0.6), 0, Math.max(0, from.y - base.em * 2));
    const pull = way === 'plane' ? [from, { x: mix(from.x, base.x, 0.35), y: from.y - rise * 0.4 }, { x: mix(from.x, base.x, 0.6), y: base.y }, base] : [from, { x: from.x, y: from.y - rise }, { x: base.x, y: base.y + (way === 'rocket' ? rise * 0.5 : way === 'jetpack' ? -30 : 30) }, base];
    const along = k => (1 - m) ** 3 * pull[0][k] + 3 * (1 - m) ** 2 * m * pull[1][k] + 3 * (1 - m) * m * m * pull[2][k] + m ** 3 * pull[3][k];
    const spot = { x: along('x'), y: along('y'), spin: 0 };
    const ease = Math.sin(Math.PI * n);
    if (way === 'balloons') { spot.x += Math.sin(toy.time * 2.6) * 14 * ease; spot.spin = Math.sin(toy.time * 2.6 + 1) * 6 * ease; }
    if (way === 'saucer') spot.x += Math.sin(toy.time * 5) * 8 * ease;
    if (way === 'propeller' && steep > 0.4 && n > 0.35 && n < 0.75) {
      // A loop on the way.
      const turn = smooth((n - 0.35) / 0.4) * Math.PI * 2, wide = Math.min(46, far * 0.2);
      spot.x += Math.sin(turn) * wide;
      spot.y -= (1 - Math.cos(turn)) * wide;
      spot.spin = turn * 180 / Math.PI;
    }
    return spot;
  }
  function tick(now) {
    const base = home();
    if (!toy || !base) return finish();
    toy.frame = requestAnimationFrame(tick);
    const passed = Math.min(0.05, (now - toy.last) / 1000) * (toy.hold ? 1 : speed / 100);
    toy.last = now;
    toy.time += passed;
    const { pen, ratio, way, time } = toy, unit = base.em * 0.0446, beat = Math.floor(time * 12) % 2, before = { ...toy.at };
    let spot = { ...toy.at, spin: 0 }, flying = false, done = 0;
    if (toy.hold) { toy.at = spot = { x: toy.hold.x, y: toy.hold.y, spin: 0 }; }
    else if (way !== 'meet' && time >= gear[way].ready) {
      done = clamp((time - gear[way].ready) / toy.trip, 0, 1);
      spot = place(base, done);
      toy.at = { x: spot.x, y: spot.y };
      flying = done < 1;
      if (!flying) { toy.landed += passed; toy.at = { x: base.x, y: base.y }; spot = { ...toy.at, spin: 0 }; }
    }
    const fast = passed ? (toy.at.x - before.x) / passed : 0, climb = passed ? (toy.at.y - before.y) / passed : 0;
    toy.lean += (clamp(fast * 0.04, -24, 24) - toy.lean) * Math.min(1, passed * 10);
    const puff = (x, y, size) => toy.puffs.push({ x: toy.at.x + x * unit, y: toy.at.y + y * unit, dx: (Math.random() - 0.5) * 60, dy: 20 + Math.random() * 40, size, age: 0 });
    if (!toy.hold && !toy.landed) {
      if (way === 'jetpack' && beat !== toy.beat) { puff(-12, 4, 2); puff(12, 4, 2); }
      if (way === 'rocket' && beat !== toy.beat) for (const x of [-8, 0, 8]) puff(x + Math.random() * 4, 10, flying ? 3 : 5);
      if (way === 'plane' && beat !== toy.beat) puff(toy.from.x > base.x ? 24 : -24, -8, 2);
      if (way === 'leaps' && spot.squash && beat !== toy.beat) { puff(-8, 0, 2); puff(8, 0, 2); }
    }
    toy.beat = beat;
    Object.assign(grip.style, { left: toy.at.x - base.em / 2 - 2 + 'px', top: toy.at.y - base.em + 'px' });
    pen.setTransform(ratio, 0, 0, ratio, 0, 0);
    pen.clearRect(0, 0, innerWidth, innerHeight);
    for (const p of toy.puffs) {
      p.age += passed;
      p.x += p.dx * passed;
      p.y += p.dy * passed;
      pen.globalAlpha = Math.max(0, 1 - p.age / 0.6) * 0.7;
      pen.fillStyle = steel;
      const wide = p.size * unit * (1 + p.age);
      pen.fillRect(p.x - wide / 2, p.y - wide / 2, wide, wide);
    }
    pen.globalAlpha = 1;
    toy.puffs = toy.puffs.filter(p => p.age < 0.6);
    const grown = toy.hold || toy.landed ? 1 : mix(toy.grown || 1, 1, done);
    const draw = (x, y, turn, scale, paint, flat = 1) => {
      const size = scale * grown;
      pen.save();
      pen.translate(x, y);
      // Turn him around his middle rather than his feet.
      pen.translate(0, -8 * unit * size);
      pen.rotate(turn * Math.PI / 180);
      pen.translate(0, 8 * unit * size);
      pen.scale(unit * size / flat, unit * size * flat);
      blocks(pen, paint);
      pen.restore();
    };
    if (way === 'meet') {
      // On a page that changed, he just goes home.
      if (!toy.mate.root.isConnected || together(draw, toy.mate.unit / unit)) {
        const size = toy.mate.unit / unit;
        separate();
        depart(base, size);
      }
      Object.assign(grip.style, { left: toy.at.x - base.em / 2 - 2 + 'px', top: toy.at.y - base.em + 'px' });
      return;
    }
    const { x, y } = toy.at, away = toy.landed * toy.landed * 900, ready = way ? clamp(time / (gear[way].ready || 1), 0, 1) : 0;
    const waiting = !toy.hold && !flying && !toy.landed;
    if (toy.hold) {
      const quick = Math.abs(fast) > 60;
      draw(x, y, toy.lean, 1, put => figure(put, quick ? 'wide' : 'open', beat, true));
    } else if (way === 'rocket') {
      const shake = waiting ? (beat ? 1 : -1) * ready * 1.5 : 0, turn = flying ? clamp(fast * 0.05, -35, 35) : 0;
      draw(x + shake, y - away, turn, mix(0.3, 1, Math.min(1, ready * 3)), put => rocket(put, ready > 0.4, beat, !toy.landed));
    } else if (way === 'plane') {
      // It comes in from behind him, picks him up, and flies on once he is down.
      const face = toy.from.x > base.x ? -1 : 1, come = waiting ? 1 - smooth(ready) : 0;
      const pitch = flying ? clamp(Math.atan2(climb, Math.abs(fast) + 1) * 180 / Math.PI, -35, 25) * Math.min(1, done * 8, (1 - done) * 8) : 0;
      draw(x + face * (away * 1.6 - come * 180), y + 4 * unit - come * 30 - away * 0.5, face * (toy.landed ? -12 : pitch), 1, put => {
        const turned = face < 0 ? (color, a, b, w, h) => put(color, -a - w, b, w, h) : put;
        plane(turned, beat, flying && (() => figure((color, a, b, w, h) => put(color, a, b - 9, w, h), 'happy', 0)));
      });
    } else if (way === 'saucer') {
      const come = waiting ? 1 - smooth(Math.min(1, ready * 1.5)) : 0;
      draw(x + come * 260 + away * 1.4, y - come * 240 - away, waiting ? come * -20 : clamp(fast * 0.04, -12, 12), 1, put => saucer(put, beat, ready > 0.65 && !toy.landed));
    }
    if (!toy.hold && !(way === 'rocket' && !toy.landed) && !(way === 'plane' && flying)) {
      // Everything that sways dies down on the way in, then he bounces once.
      const calm = flying ? Math.min(1, (1 - done) * 6) : 1;
      const lands = toy.landed ? toy.landed < 0.3 ? 1 - 0.2 * Math.sin(toy.landed / 0.3 * Math.PI) : 1 : spot.squash && done < 0.97 ? 0.86 : 1;
      const floats = way === 'saucer' && ready > 0.65 && !toy.landed ? (Math.sin(time * 6) * 2 - 4) * calm : 0;
      draw(x, y + floats * unit, spot.spin + (way === 'jetpack' && flying ? toy.lean * calm : 0), 1, put => {
        if (way === 'jetpack' && !toy.landed) for (const side of [-14, 10]) {
          put(rust, side, -18, 4, 1);
          put(steel, side, -17, 4, 11);
          put(iron, side < 0 ? side : side + 3, -17, 1, 11);
          flame(put, side + 1, -6, Math.round(flying ? 7 : 2 + ready * 4) + beat, beat);
        }
        if (way === 'balloons') {
          const up = toy.landed ? -away / unit : 0, size = waiting ? ready : 1;
          if (size > 0.2) [[-13, -46, rust], [12, -50, gold], [0, -58, '#7d9c8a']].forEach(([a, b, color], n) => { if (size > n * 0.3) balloon(put, a + Math.round(Math.sin(time * 2 + n)), b + up, color); });
        }
        figure(put, toy.landed ? toy.landed < 0.16 ? 'shut' : toy.landed < 0.8 ? 'happy' : 'shut' : waiting ? 'wide' : way === 'balloons' ? 'happy' : 'open', toy.landed ? 0 : beat, flying && way !== 'jetpack' && done < 0.94);
        if (way === 'propeller') {
          const up = toy.landed ? -away / unit : 0, wide = waiting && ready < 0.5 ? 10 : [12, 5][beat];
          put(rust, -6, -20 + up, 12, 3);
          put(gold, -3, -22 + up, 6, 2);
          put(iron, -1, -26 + up, 2, 4);
          put(steel, -wide, -28 + up, wide * 2, 2);
        }
      }, lands);
    }
    // He blinks as the logo takes over.
    if (toy.landed > 0.92) finish();
  }
  // The spot under the pointer, if Clawd is there: in the title, or on his way.
  function caught(event) {
    if (toy) {
      const base = home();
      return base && Math.abs(event.clientX - toy.at.x) < base.em * 0.7 && event.clientY < toy.at.y + 6 && event.clientY > toy.at.y - base.em * 1.1 ? base : null;
    }
    return !end && event.target === grip ? home() : null;
  }
  const quiet = event => { event.preventDefault(); event.stopImmediatePropagation(); };
  let press = null;
  function down(event) {
    stop = false;
    if (event.button || !event.isPrimary) return;
    const base = caught(event);
    if (!base) return;
    const at = toy ? toy.at : { x: base.x, y: base.y };
    press = { id: event.pointerId, x: event.clientX, y: event.clientY, dx: at.x - event.clientX, dy: at.y - event.clientY, moved: !!toy };
    stop = true;
    if (toy) hold(event);
    quiet(event);
  }
  function hold(event) {
    const at = { x: clamp(event.clientX + press.dx, 10, innerWidth - 10), y: clamp(event.clientY + press.dy, 24, innerHeight - 4) };
    if (toy) { separate(); toy.grown = 1; toy.hold = at; toy.way = null; toy.landed = 0; } else begin({ ...at }, at);
    document.documentElement.setAttribute('data-wh-held', '');
  }
  function move(event) {
    if (!press || event.pointerId !== press.id) return;
    quiet(event);
    if (!press.moved && Math.hypot(event.clientX - press.x, event.clientY - press.y) < 4) return;
    press.moved = true;
    if (event.buttons) hold(event); else up(event);
  }
  function up(event) {
    if (!press || event.pointerId !== press.id) return;
    quiet(event);
    const base = home();
    // A plain click makes him hop.
    if (!toy && base) begin({ x: base.x, y: base.y }, null);
    press = null;
    if (toy) release();
  }
  const still = event => { if (stop) { quiet(event); if (event.type === 'click') stop = false; } };
  const hears = [['pointerdown', down], ['pointermove', move], ['pointerup', up], ['pointercancel', up], ['mousedown', still], ['mouseup', still], ['click', still]];
  for (const [name, hear] of hears) addEventListener(name, hear, true);
  const leave = () => { press = null; finish(); };
  addEventListener('blur', leave);

  // Click after the title, and "Code" can be typed there, or deleted, to change
  // tabs. The cursor blinks for as long as keys go there.
  const line = document.createElement('input');
  line.setAttribute('data-wh-line-in', '');
  line.setAttribute('aria-label', 'Title');
  Object.assign(line, { tabIndex: -1, autocomplete: 'off', spellcheck: false });
  document.documentElement.append(line);
  const blank = { text: '', gap: false, began: false, hit: false, busy: false, want: null };
  let ink = { ...blank }, stand = null, sheet = null, sound = null;
  let pencil = null;
  function read() {
    const side = document.querySelector('.dframe-root:not([data-collapsed]) aside.dframe-sidebar'), body = side?.querySelector(':scope > .dframe-sidebar-body');
    const look = body && getComputedStyle(body, '::after');
    if (!look || look.content === 'none') return null;
    const b = body.getBoundingClientRect(), own = getComputedStyle(body), em = parseFloat(look.fontSize);
    const pen = pencil ||= document.createElement('canvas').getContext('2d');
    pen.font = look.font;
    pen.letterSpacing = look.letterSpacing;
    const left = b.left + parseFloat(own.paddingLeft), top = b.top + parseFloat(own.paddingTop), start = left + parseFloat(look.paddingLeft);
    const code = side.hasAttribute('data-code-list'), name = start + pen.measureText('Claude').width, last = code ? start + pen.measureText('Claude Code').width : name;
    const [thick, tall] = look.backgroundImage === 'none' ? [0, 0] : look.backgroundSize.split(' ').map(parseFloat);
    return { side, body, code, em, left, top, name, last, right: b.right, high: parseFloat(look.lineHeight) + 6, thick, tall };
  }
  function putLine() {
    stand = end ? null : read();
    if (stand && stand.body !== held) { sizes.disconnect(); sizes.observe(held = stand.body); }
    line.style.display = stand ? '' : 'none';
    if (stand) Object.assign(line.style, { left: stand.name - stand.em * 0.5 + 'px', top: stand.top - 6 + 'px', width: Math.max(0, Math.min(stand.right - 4, stand.last + stand.em * 2) - stand.name + stand.em * 0.5) + 'px', height: stand.high + 12 + 'px' });
  }
  // What there is to see: nothing, or the title with what was typed.
  function write(bad) {
    sheet?.remove();
    sheet = null;
    const shows = stand && (ink.began || ink.hit || ink.busy);
    document.documentElement.toggleAttribute('data-wh-typing', !!shows);
    if (!shows) return;
    const text = ink.began ? ink.text : stand.code ? 'Code' : '';
    sheet = document.createElement('div');
    sheet.setAttribute('data-wh-stage', '');
    sheet.setAttribute('aria-hidden', 'true');
    Object.assign(sheet.style, { left: stand.left + 'px', top: stand.top + 'px', width: stand.right - stand.left + 'px', height: stand.high + 'px' });
    sheet.style.setProperty('--wh-head', '0px');
    const words = document.createElement('p'), more = document.createElement('span');
    more.textContent = text || ink.gap ? ' ' + text : '';
    words.append(bad === 'name' ? 'Claud' : 'Claude', more);
    if (bad) (text ? more : words).setAttribute('data-wh-bad', '');
    if (stand.thick && ink.want === null) {
      const block = document.createElement('b');
      Object.assign(block.style, { width: stand.thick + 'px', height: stand.tall + 'px' });
      words.append(block);
    }
    sheet.append(words);
    document.documentElement.append(sheet);
  }
  function quit() {
    firm = 0;
    clearTimeout(ink.timer);
    clearTimeout(ink.doubt);
    ink = { ...blank };
    write();
    if (document.activeElement === line) line.blur();
  }
  // Red for a moment, then as it was. It still listens after that.
  function refuse(text, keep) {
    clearTimeout(ink.doubt);
    ink.doubt = 0;
    const was = { ...ink };
    Object.assign(ink, { text: text ?? ink.text, began: true, busy: true, want: null });
    write(text === undefined && !ink.text && !keep ? 'name' : true);
    ink.timer = setTimeout(() => { ink = keep ? was : { ...blank, hit: document.activeElement === line }; write(); }, 450);
  }
  function ring() {
    try {
      sound ??= new AudioContext();
      sound.resume();
      const tone = sound.createOscillator(), loud = sound.createGain(), now = sound.currentTime;
      tone.frequency.value = 800;
      loud.gain.setValueAtTime(0.15, now);
      loud.gain.exponentialRampToValueAtTime(0.0001, now + 0.2);
      tone.connect(loud).connect(sound.destination);
      tone.start(now);
      tone.stop(now + 0.2);
    } catch {}
  }
  // Presses the app's own switch.
  function turnTo(code) {
    const boxes = document.querySelectorAll('[data-chrome-switcher], .df-app-switch, [data-compact-mode-switcher], .dframe-sidebar [data-cds="SegmentedControl"]');
    const picks = [...new Set([...boxes].flatMap(box => [...box.querySelectorAll('[role="radio"], [role="tab"], button, a')]))].filter(pick => pick.offsetWidth);
    const called = pick => [pick.getAttribute('aria-label'), pick.textContent, pick.title, pick.getAttribute('value'), pick.dataset.value].join(' ');
    const pick = picks.find(pick => (code ? /code/i : /chat/i).test(called(pick))) || picks.at(code ? -1 : 0);
    Object.assign(ink, { want: code, busy: true });
    write();
    ink.timer = setTimeout(() => refuse(ink.text), 3000);
    pick?.click();
  }
  function typed(event) {
    if (document.activeElement !== line || event.isComposing) return;
    const key = event.key, erase = key === 'Backspace';
    if (event.metaKey || event.altKey || event.ctrlKey && !erase || event.shiftKey && key === 'Tab') return;
    if (key.length > 1 && !erase && !['Tab', 'Enter', 'Escape', 'Delete'].includes(key)) return;
    quiet(event);
    if (ink.busy || !stand) return;
    if (key === 'Escape') return quit();
    if (!ink.began) Object.assign(ink, { began: true, text: stand.code ? 'Code' : '', gap: stand.code });
    const soFar = ink.text.toLowerCase();
    if (erase) {
      if (!ink.text && !ink.gap) return refuse();
      if (ink.text) ink.text = event.ctrlKey ? '' : ink.text.slice(0, -1); else ink.gap = false;
    } else if (key === 'Tab') {
      if (ink.text === 'Code' || !'code'.startsWith(soFar)) return refuse(ink.text, ink.text === 'Code');
      if (soFar.length < 3) ring();
      ink.text = soFar.length < 3 ? 'Co' : 'Code';
    } else if (key === ' ' && !ink.text && !ink.gap) {
      ink.gap = true;
    } else if (key.length > 1) {
      return refuse(ink.text);
    } else if (ink.text.length < 12) {
      ink.text += key;
    }
    if (ink.text) ink.gap = true;
    // A mistake can still be taken back for a moment before it turns red.
    const wrong = !'code'.startsWith(ink.text.toLowerCase()) || ink.text.length === 4 && ink.text !== 'Code';
    if (!wrong) { clearTimeout(ink.doubt); ink.doubt = 0; }
    else if (!ink.doubt) ink.doubt = setTimeout(() => refuse(ink.text), 700);
    if (erase && !ink.text && ink.gap && stand.code) return turnTo(false);
    if (ink.text === 'Code' && !stand.code) return turnTo(true);
    write();
  }
  addEventListener('keydown', typed, true);
  // Keys are read above. Nothing else, such as a paste, ends up in there.
  line.addEventListener('beforeinput', event => event.preventDefault());
  // The app may ask for the keyboard right after the click. The click wins.
  line.addEventListener('blur', () => {
    if (ink.want !== null) return;
    if (showing() && Date.now() - firm < 500) setTimeout(() => { if (showing()) line.focus({ preventScroll: true }); }, 0);
    else quit();
  });
  // Clicked away, so the keyboard doesn't stay either.
  line.addEventListener('mousedown', event => { if (!showing()) event.preventDefault(); });
  const within = (x, y) => {
    const b = line.getBoundingClientRect();
    return b.width > 0 && x >= b.left && x <= b.right && y >= b.top && y <= b.bottom;
  };
  const showing = () => ink.began || ink.hit;
  let last = 0, firm = 0;
  // A click anywhere else. Some never take the focus away.
  function elsewhere() {
    last = 0;
    if (ink.want === null && (showing() || document.activeElement === line)) quit();
  }
  const aside = event => { if (event.target !== line) elsewhere(); };
  addEventListener('pointerdown', aside, true);
  function pressed() {
    putLine();
    if (ink.busy || Date.now() - last < 250) return;
    last = Date.now();
    if (showing()) return quit();
    if (!stand) return;
    ink.hit = true;
    firm = Date.now();
    line.focus({ preventScroll: true });
    write();
  }
  line.addEventListener('pointerdown', event => { if (!event.button) pressed(); });
  // Where the title is part of the strip that moves the window, clicks there
  // don't reach the page. The main process passes them on.
  function told(x, y, click) {
    if (!within(x, y)) return elsewhere();
    if (click === 1) return;
    pressed();
    return showing();
  }

  const changed = new MutationObserver(records => {
    leave();
    const record = records.findLast(r => r.target.matches('aside.dframe-sidebar'));
    if (!record) return;
    const before = records.find(r => r.target === record.target).oldValue !== null, now = record.target.hasAttribute('data-code-list');
    if (before !== now && ink.want === now) { clearTimeout(ink.timer); ink.timer = setTimeout(quit, 90000 / speed); }
    else if (before !== now && !document.documentElement.hasAttribute('data-wh-slides')) play(record.target, now ? 'come' : 'away');
    seat();
  });
  // The sidebar can also go away, or change size, in the middle of it.
  const moved = new MutationObserver(() => { leave(); end?.(); quit(); seat(); });
  const roots = () => { for (const root of document.querySelectorAll('.dframe-root')) moved.observe(root, { attributeFilter: ['data-collapsed'] }); };
  roots();
  changed.observe(document.body, { subtree: true, attributeFilter: ['data-code-list'], attributeOldValue: true });
  const cut = () => { leave(); end?.(); quit(); seat(); };
  addEventListener('resize', cut);
  seat();
  // The scene only follows the switch. Playing it from the press, ahead of the app,
  // stalled Clawd while the app opened the other view.
  globalThis.whScene = { told, stop() {
    leave();
    for (const [name, hear] of hears) removeEventListener(name, hear, true);
    removeEventListener('blur', leave);
    removeEventListener('animationstart', seated, true);
    end?.();
    quit();
    removeEventListener('keydown', typed, true);
    removeEventListener('pointerdown', aside, true);
    sound?.close();
    line.remove();
    sizes.disconnect();
    grip.remove(); changed.disconnect(); moved.disconnect(); removeEventListener('resize', cut); delete globalThis.whScene; } };
  // Animation effects turned off while he's out: he leaves at once.
  const calm = () => { if (!motion.matches) return; motion.removeEventListener('change', calm); globalThis.whScene?.stop(); begin(); };
  motion.addEventListener('change', calm);
  const halt = globalThis.whScene.stop;
  globalThis.whScene.stop = () => { motion.removeEventListener('change', calm); halt(); };
  })();
})`;
  // Scrollbars. Marks what scrolls, except where the app hides the scrollbar, and
  // notes when one is in use. 1 hides idle thumbs, 2 makes them larger, 3 is both.
  const bars = `(mode => {
  globalThis.whBars?.stop();
  if (!mode || !document.body) return;
  const hides = mode & 1, more = mode & 2 ? 4 : 0, marked = new Map();
  const likely = '[data-autoscroll-container], .dframe-nav-scroll, .cds-menu-scroller, textarea, pre, [class*="-scroll"], ' +
    '[class*="overflow-auto"], [class*="overflow-scroll"], [class*="overflow-x-"], [class*="overflow-y-"], [style*="overflow"]';
  const probe = document.createElement('div');
  probe.style.cssText = 'position:absolute;visibility:hidden;width:50px;height:50px;overflow:scroll;scrollbar-width:thin';
  document.body.append(probe);
  const thin = probe.offsetWidth - probe.clientWidth || 8;
  probe.remove();
  let hovered = null, frame = 0;
  const fresh = new Set();

  function forget(node) {
    clearTimeout(marked.get(node)?.timer);
    for (const pill of Object.values(marked.get(node)?.pills || {})) pill.remove();
    marked.delete(node);
    if (hovered === node) hovered = null;
    for (const name of ['data-wh-bar', 'data-wh-bar-used', 'data-wh-bar-near']) node.removeAttribute(name);
    for (const name of ['--wh-bar', '--wh-bar-tall', '--wh-bar-wide']) node.style.removeProperty(name);
  }
  // Keep thumbs easy to grab in long lists, and let them fit in small boxes.
  const room = node => [node.clientHeight, node.clientWidth].map(n => Math.round(Math.max(20, Math.min(64, n / 3))) + 'px');
  function size(node, [tall, wide]) {
    node.style.setProperty('--wh-bar-tall', tall);
    node.style.setProperty('--wh-bar-wide', wide);
  }
  let passed = new WeakMap();
  function find(nodes, early) {
    const found = [];
    for (const node of nodes) {
      if (!(node instanceof HTMLElement) || marked.has(node)) continue;
      const style = getComputedStyle(node);
      if (style.scrollbarWidth === 'none' || !/auto|scroll/.test(style.overflowX + style.overflowY)) continue;
      found.push([node, (style.scrollbarWidth === 'thin' ? thin : 8) + more, early ? null : room(node)]);
    }
    for (const [node, width, least] of found) {
      if (least) size(node, least);
      marked.set(node, { width, until: 0, timer: 0, pills: {}, unsized: !least });
      node.style.setProperty('--wh-bar', width + 'px');
      node.setAttribute('data-wh-bar', hides ? 'hides' : '');
    }
  }
  // The pill that shows how far down you are. It floats over the page, so it
  // needs no room of its own.
  const thick = more ? 8 : 5;
  let drag = null, drawing = 0, swallow = false;
  function shape(node, axis) {
    const tall = axis === 'y';
    const full = tall ? node.scrollHeight : node.scrollWidth, seen = tall ? node.clientHeight : node.clientWidth;
    if (full - seen < 2 || seen < 24) return null;
    const root = node === document.scrollingElement, b = root ? { left: 0, top: 0, right: innerWidth, bottom: innerHeight } : node.getBoundingClientRect();
    const start = (tall ? b.top : b.left) + 4, track = (tall ? b.bottom - b.top : b.right - b.left) - 8;
    const least = Math.max(20, Math.min(64, seen / 3)), length = Math.min(track, Math.max(least, track * seen / full));
    const now = tall ? node.scrollTop : node.scrollLeft, part = now / (full - seen);
    // Lists that start at the bottom, and right-to-left ones, count down from 0.
    const offset = (track - length) * Math.min(1, Math.max(0, part < 0 || now === 0 && getComputedStyle(node)[tall ? 'flexDirection' : 'direction'] === (tall ? 'column-reverse' : 'rtl') ? 1 + part : part));
    const side = getComputedStyle(node).direction === 'rtl' ? b.left + 3 : b.right - thick - 3;
    return { room: track - length, range: full - seen, length,
      x: tall ? side : start + offset, y: tall ? start + offset : b.bottom - thick - 3 };
  }
  function draw() {
    drawing = 0;
    for (const [node, state] of marked) {
      const on = node.isConnected && (state.timer || hovered === node || drag?.node === node);
      for (const axis of ['y', 'x']) {
        const style = on && getComputedStyle(node)[axis === 'y' ? 'overflowY' : 'overflowX'];
        const at = on && /auto|scroll/.test(style) ? shape(node, axis) : null;
        let pill = state.pills[axis];
        if (!at) { pill?.removeAttribute('data-on'); continue; }
        if (!pill) {
          pill = state.pills[axis] = document.createElement('div');
          pill.setAttribute('data-wh-pill', axis);
          document.documentElement.append(pill);
          pill.offsetWidth;
        }
        const look = (axis === 'y' ? thick : at.length) + '|' + (axis === 'y' ? at.length : thick) + '|' + at.x + '|' + at.y;
        if (pill.dataset.look !== look) {
          pill.dataset.look = look;
          pill.style.width = (axis === 'y' ? thick : at.length) + 'px';
          pill.style.height = (axis === 'y' ? at.length : thick) + 'px';
          pill.style.transform = 'translate(' + at.x + 'px,' + at.y + 'px)';
        }
        pill.toggleAttribute('data-held', drag?.node === node && drag.axis === axis);
        pill.setAttribute('data-on', '');
      }
      // Only a drag moves the pill without an event to say so.
      if (on && drag?.node === node && !drawing) drawing = requestAnimationFrame(draw);
    }
  }
  const redraw = () => { if (hides && !drawing) drawing = requestAnimationFrame(draw); };
  // The pill takes no clicks itself, so menus and windows don't see one outside them.
  const eat = event => { event.preventDefault(); event.stopImmediatePropagation(); };
  function grabbed(event) {
    swallow = false;
    const node = hovered, pills = marked.get(node)?.pills;
    if (event.button || !pills) return;
    for (const axis of ['y', 'x']) {
      const b = pills[axis]?.hasAttribute('data-on') && pills[axis].getBoundingClientRect();
      if (!b || event.clientX < b.left - 4 || event.clientX > b.right + 4 || event.clientY < b.top - 4 || event.clientY > b.bottom + 4) continue;
      const at = shape(node, axis);
      if (!at) continue;
      drag = { node, axis, from: axis === 'y' ? event.clientY : event.clientX, start: axis === 'y' ? node.scrollTop : node.scrollLeft, scale: at.range / (at.room || 1) };
      swallow = true;
      try { pills[axis].setPointerCapture(event.pointerId); } catch {}
      eat(event);
      return redraw();
    }
  }
  function dragged(event) {
    if (!drag) return;
    const to = drag.start + ((drag.axis === 'y' ? event.clientY : event.clientX) - drag.from) * drag.scale;
    drag.node.scrollTo({ [drag.axis === 'y' ? 'top' : 'left']: to, behavior: 'instant' });
    eat(event);
  }
  function dropped(event) {
    if (!drag) return;
    drag = null;
    eat(event);
  }
  const mouse = event => { if (swallow) { eat(event); if (event.type === 'click') swallow = false; } };
  function scrolled(event) {
    const node = event.target === document ? document.scrollingElement : event.target;
    if (!(node instanceof HTMLElement)) return;
    // One that was turned down isn't styled again on every scroll, unless it changed since.
    const was = marked.has(node) ? null : node.className + '|' + (node.getAttribute('style') || '');
    if (was !== null && passed.get(node) === was) return;
    find([node]);
    if (!marked.has(node)) passed.set(node, was);
    const state = marked.get(node);
    if (!state) return;
    if (performance.now() > state.until) size(node, room(node));
    state.until = performance.now() + 850;
    redraw();
    if (!hides || state.timer) return;
    node.setAttribute('data-wh-bar-used', '');
    state.timer = setTimeout(function rest() {
      const left = state.until - performance.now();
      if (left > 0) return state.timer = setTimeout(rest, left);
      state.timer = 0;
      node.removeAttribute('data-wh-bar-used');
      redraw();
    }, 850);
  }
  function near(node) {
    if (hovered === node) return;
    hovered?.removeAttribute('data-wh-bar-near');
    hovered = node;
    node?.setAttribute('data-wh-bar-near', '');
    redraw();
  }
  // Pointer moves come faster than frames. Only the last one in each frame is looked at.
  let aim = null, aiming = 0;
  function pointed(event) {
    aim = event;
    if (!aiming) aiming = requestAnimationFrame(() => { aiming = 0; point(aim); });
  }
  function point(event) {
    if (event.buttons || drag) return;
    let node = event.target instanceof Element ? event.target.closest('[data-wh-bar]') : null;
    for (; node; node = node.parentElement?.closest('[data-wh-bar]')) {
      const state = marked.get(node);
      if (!state) continue;
      const b = node.getBoundingClientRect(), reach = state.width + 8;
      state.rtl ??= getComputedStyle(node).direction === 'rtl';
      const side = state.rtl ? event.clientX - b.left : b.right - event.clientX;
      if (side <= reach && node.scrollHeight > node.clientHeight ||
        b.bottom - event.clientY <= reach && node.scrollWidth > node.clientWidth) break;
    }
    near(node || null);
  }
  const left = () => near(null);
  function scan() {
    frame = 0;
    const nodes = new Set();
    for (const root of fresh) {
      if (!root.isConnected) continue;
      if (root.matches(likely)) nodes.add(root);
      for (const node of root.querySelectorAll(likely)) nodes.add(node);
    }
    fresh.clear();
    passed = new WeakMap();
    find(nodes);
    const late = [...marked].filter(([node, state]) => state.unsized && node.isConnected).map(([node, state]) => [node, state, room(node)]);
    for (const [node, state, least] of late) { state.unsized = false; size(node, least); }
    for (const node of marked.keys()) if (!node.isConnected) forget(node);
  }
  // Hiding a scrollbar gives its room back, so what a page or menu shows would move if that
  // came after it was first drawn. Messages can wait: there are many, and few of them scroll.
  function arrive(root) {
    const nodes = [...root.querySelectorAll(likely)];
    if (root.matches(likely)) nodes.push(root);
    const now = nodes.filter(node => !node.parentElement?.closest('[data-autoscroll-container], [role="article"], [data-cds="UserMessage"]'));
    if (now.length) find(now, true);
  }
  const added = new MutationObserver(records => {
    for (const { addedNodes } of records) for (const node of addedNodes) if (node instanceof HTMLElement && !fresh.has(node)) { fresh.add(node); if (node.isConnected) arrive(node); }
    // Messages, and the size of each thumb, wait for idle time, not the next frame.
    if (fresh.size && !frame) frame = requestIdleCallback(scan, { timeout: 250 });
  });
  added.observe(document.body, { childList: true, subtree: true });
  const holds = [['pointerdown', grabbed], ['pointermove', dragged], ['pointerup', dropped], ['pointercancel', dropped],
    ['mousedown', mouse], ['mouseup', mouse], ['click', mouse]];
  document.addEventListener('scroll', scrolled, { capture: true, passive: true });
  if (hides) {
    document.addEventListener('pointermove', pointed, { capture: true, passive: true });
    for (const [name, hear] of holds) addEventListener(name, hear, true);
    document.documentElement.addEventListener('pointerleave', left);
  }
  globalThis.whBars = { stop() {
    added.disconnect();
    cancelIdleCallback(frame);
    document.removeEventListener('scroll', scrolled, true);
    document.removeEventListener('pointermove', pointed, true);
    cancelAnimationFrame(aiming);
    document.documentElement.removeEventListener('pointerleave', left);
    for (const [name, hear] of holds) removeEventListener(name, hear, true);
    cancelAnimationFrame(drawing);
    for (const node of [...marked.keys()]) forget(node);
    delete globalThis.whBars;
  } };
  fresh.add(document.body);
  scan();
})`;
  const barred = `@property --wh-bar-shown { syntax: "<number>"; inherits: true; initial-value: 0; }
@media not (forced-colors: active) {
[data-wh-bar] { scrollbar-width: auto !important; scrollbar-color: auto !important; --wh-bar-shown: 1; }
/* Hidden ones take no room. A pill floats over the page in their place. */
[data-wh-bar="hides"] { scrollbar-width: none !important; scrollbar-gutter: auto !important; }
[data-wh-bar="hides"]::-webkit-scrollbar { display: none !important; }
[data-wh-pill] {
  position: fixed;
  left: 0;
  top: 0;
  z-index: 2147483000;
  border-radius: 999px;
  background: light-dark(#1f1e1d59, #dedcd159);
  pointer-events: none;
  opacity: 0;
  transition: opacity 0.18s ease-in-out, background-color 0.12s;
}
[data-wh-pill][data-on] { opacity: 1; }
[data-wh-pill][data-held] { background: light-dark(#1f1e1d8c, #dedcd18c); }
/* Only the thumb needs the fade. Keep it from reaching the content. */
[data-wh-bar] > :where(:not([data-wh-bar])) { --wh-bar-shown: 0; }
[data-wh-bar]::-webkit-scrollbar { width: var(--wh-bar) !important; height: var(--wh-bar) !important; background: transparent !important; }
[data-wh-bar]::-webkit-scrollbar-track, [data-wh-bar]::-webkit-scrollbar-track-piece, [data-wh-bar]::-webkit-scrollbar-corner { background: transparent !important; }
[data-wh-bar]::-webkit-scrollbar-button { display: none !important; width: 0 !important; height: 0 !important; }
[data-wh-bar]::-webkit-scrollbar-thumb {
  --wh-thumb: var(--cds-alpha-4, light-dark(#1f1e1d59, #dedcd159));
  background: color-mix(in srgb, var(--wh-thumb) calc(var(--wh-bar-shown) * 100%), transparent) padding-box !important;
  border: 2px solid transparent !important;
  border-radius: 999px !important;
}
[data-wh-bar]::-webkit-scrollbar-thumb:vertical { min-height: var(--wh-bar-tall); }
[data-wh-bar]::-webkit-scrollbar-thumb:horizontal { min-width: var(--wh-bar-wide); }
[data-wh-bar]::-webkit-scrollbar-thumb:is(:hover, :active) { --wh-thumb: var(--cds-alpha-5, light-dark(#1f1e1d80, #dedcd180)); }
@media (prefers-reduced-motion: reduce) { [data-wh-bar], [data-wh-pill] { transition: none; } }
}`;
  const calm = 'html[data-dframe]:not([data-cds-contrast="more"])';
  // Permission and approval prompts, in each form Claude draws them. Rules that could
  // reach one leave it alone.
  const approval = ':is([data-approval-prompt], [data-approval-card-root], .epitaxy-approval-card)';
  // Menus, and the popups that open beside them, such as usage and context.
  const popup = ':is(.bg-surface-popover.shadow-panel:has(.cds-menu-scroller), :is([data-cds="Popover"], [data-cds="PreviewCard"], [data-surface="popover"], [data-cds="Combobox"].bg-surface-popover).shadow-panel:not(.dframe-root *))';
  const menu = `${calm} ${popup}:not(.cds-dialog-card, :has(${approval}), ${approval} *)`;
  // A menu's parts read a value it sets. With the conditions above in front of each part,
  // any change in a menu, such as its highlight moving, would restyle most of the page.
  // The weight stands in for those conditions, so the rules still win over the app's.
  const inMenu = '@container style(--wh-menu: 1)', heavy = ':not(.wh-a.wh-b.wh-c.wh-d.wh-e)';
  // On dark glass, a wide soft shadow has too few shades to fade through, and shows as rings.
  const menus = (opacity, size, see) => {
    const lift = `0 0 0 1px ${edgeLine}, ${see ? '0 1px 3px light-dark(#1414130f, #0004), 0 12px 32px light-dark(#14141324, transparent)' : '0 2px 6px light-dark(#1414130a, #0003), 0 12px 32px light-dark(#14141324, #0006)'} !important`;
    return `@media not (forced-colors: active) {
${menu} {
  --wh-menu: 1;
  --cds-surface-popover: ${paperTone};
  --cds-text-primary: ${inkTone};
  --cds-text-secondary: ${softTone};
  --cds-fill-ghost-selected: light-dark(#1414130f, #faf9f517);
  --cds-border-line-muted: light-dark(#1f1e1d14, #faf9f50d);
  background-color: var(--cds-surface-popover);
  border-radius: 14px;
  box-shadow: ${lift};
}
/* Some have an arrow, with a shadow and an outline that glass would show. */
${menu}[data-cds="Popover"] { background-image: none !important; }
${calm} .cds-popup-arrow-shadow { filter: none !important; }
${menu}[data-cds="Popover"] > .contents { display: none !important; }
/* A menu is solid until the blur under it is in place, then glass. A hover card
   from the sidebar stays hidden until the pointer has rested on its row. */
[data-cds="Tooltip"][data-wh-wait] { opacity: 0 !important; }
[data-cds="PreviewCard"][data-wh-wait] { opacity: 0 !important; pointer-events: none !important; transition: none !important; }
${see ? `${menu}[data-wh-glass] { background-color: color-mix(in srgb, var(--cds-surface-popover) ${opacity}%, transparent); }` : ''}
/* The session panel, when it floats over the conversation, looks like a menu. */
${calm} [data-session-rail-flat="raised"] {
  --cds-surface-popover: ${paperTone};
  background-color: var(--cds-surface-popover);
  border-color: transparent;
  border-radius: 14px;
  box-shadow: ${lift};
}
/* It sits over the conversation, so it is solid, except where a rule above frosts it. */
${inMenu} {
${calm} .cds-menu-row${heavy} {
  --cds-icon: calc(17px * var(--cds-rem-scale, 1));
  --cds-font-size-body: calc(${size}px * var(--cds-rem-scale, 1));
  --cds-leading-body: calc(20px * var(--cds-rem-scale, 1));
  --_row-pad: calc(5px * var(--cds-rem-scale, 1));
  border-radius: 8px;
  letter-spacing: 0.01em;
}
${calm} .cds-menu-row${heavy}:not(.cds-menu-row-danger, [data-highlighted]) [data-cds="Icon"]:not([style*="color"]) { color: var(--cds-text-secondary); }
${calm} [data-cds-part="menu-group-label"]${heavy} { letter-spacing: 0.01em; }
}
}`;
  };
  // The message box. It fills in while you type, in place of an outline.
  const composer = s => {
    const box = `${calm} [data-cds-part="composer-card"]:not([data-approval-prompt] *)`;
    const edge = s.bare ? 'light-dark(transparent, #faf9f50d)' : 'light-dark(#1f1e1d1a, #faf9f51a)';
    const solid = 'var(--cds-surface-popover)', clear = s.box < 100;
    const fill = clear ? `color-mix(in srgb, ${solid} ${s.box}%, transparent)` : `color-mix(in srgb, ${solid} 55%, var(--cds-surface-1))`;
    return `@media not (forced-colors: active) {
${box} {
  box-shadow: 0 0 0 1px ${edge}, 0 1px 2px light-dark(#1f1e1d0f, #0003), 0 8px 28px light-dark(#1f1e1d17, ${s.see ? 'transparent' : '#0004'}) !important;
  background-color: ${fill} !important;
  transition: background-color 0.15s ease-out !important;
  ${clear ? '--cds-scroll-fade-strip-color: transparent;' : ''}
}
${box}:has([data-cds="ChatComposerEditor"]:focus-within, [data-static-composer-kept]:focus) {
  box-shadow: 0 0 0 1.5px #d97757, 0 0 0 5px #d9775726, 0 8px 28px light-dark(#1f1e1d17, ${s.see ? 'transparent' : '#0004'}) !important;
  /* While you type, only a touch more solid than at rest, in the page's warmer tone
     rather than white. The clay ring shows focus. */
  background-color: ${clear ? `color-mix(in srgb, color-mix(in srgb, ${solid} 50%, var(--cds-surface-1)) ${Math.min(100, s.box + 5)}%, transparent)` : `color-mix(in srgb, ${solid} 70%, var(--cds-surface-1))`} !important;
}
/* The labels beside it, such as the folder's, and the title's are easier to read at rest. */
${calm} :is([data-cds="ChatComposer"], [data-code-composer-column], .epitaxy-titlebar, .dframe-chrome-title-slot):not([data-approval-prompt] *, :has([data-approval-prompt])) {
  --cds-text-secondary: ${inkTone} !important;
  --cds-text-muted: light-dark(#3d3d3a, #d1cfc5) !important;
}
}`;
  };
  // Your own messages. Messages from other people keep their own color.
  const bubbles = s => `
${calm} [data-cds="UserMessage"] { --cds-message-bubble-radius: 14px; }
${s.warm ? `${calm} [data-cds="UserMessage"]:not([class*="bubble-hue"], [class*="bubble-hue"] *, [data-engine-style~="user-ink"] *) {
  --cds-bg-user-message: var(--wt-${s.see ? 'glassy' : 'bubble'}) !important;
}` : ''}
${s.see ? `/* Editing a message: the message box's color, but less of it. It lies on the chat's own
   color, so as much as the message box has would look solid. Its focus outline stays. */
${calm} .cds-message-bubble:has(textarea) { background-color: color-mix(in srgb, var(--cds-surface-popover) ${Math.round(s.box * 0.6)}%, transparent) !important; }` : ''}`;
  // No outlines. Claude draws those of real text fields another way, so they
  // stay, as do the ones that mark a selected item or a question to answer.
  const asks = `${approval}, ${approval} *, [data-ask-user-question] *, :has(${approval})`;
  const bare = see => `@media not (forced-colors: active) {
${calm} :is(.bg-surface-popover.shadow-panel, .cds-dialog-card):not(${asks}) { --wh-edge: light-dark(transparent, #faf9f512); }
${calm} .shadow-card-ring:not(${asks}, input, textarea, [contenteditable], .absolute, [data-cds="UserMessage"] *, [class*="--cds-ring-color"],
  [aria-pressed="true"], [aria-checked="true"], [aria-selected="true"], [data-selected="true"], [data-state="checked"], [aria-current]:not([aria-current="false"])) {
  --cds-ring-color: transparent;
  background-image: linear-gradient(light-dark(#1f1e1d08, #faf9f508) 0 0);
}
/* The line above your name. */
${calm} .dframe-sidebar .df-bottom-tray { --df-tray-hairline: transparent !important; border-top-color: transparent !important; }
${calm} .dframe-sidebar .df-bottom-tray::before { border-color: transparent !important; }
${calm} .dframe-sidebar :is(.df-footer-row, :has(> .df-footer-row)) { border-top-color: transparent !important; }
/* Checklists: a soft light card. */
${calm} :is([data-cds="Card"], .shadow-card-ring):has(.epitaxy-step-words):not(${asks}, :has(> * [data-cds="Card"] .epitaxy-step-words)) {
  --cds-ring-color: transparent !important;
  border-color: transparent !important;
  box-shadow: none !important;
  background: light-dark(#fffefbb3, #faf9f512) !important;
}
${calm} [data-cds="Card"]:has(.epitaxy-step-words):not(${asks}) > [data-cds-part="paint"] { background: transparent !important; box-shadow: none !important; border-color: transparent !important; }
/* Text fields fill in while you type in them. One with a mistake keeps its red outline. */
${calm} :is(.shadow-field-ring:has(> :is(input, textarea):focus), :is(input, textarea).cds-input:focus):not(${asks}, [aria-invalid="true"], :has([aria-invalid="true"]), .shadow-field-invalid) {
  --cds-focus-shadow: 0 0 #0000;
  outline-color: transparent !important;
  box-shadow: none !important;
}
/* Only those with a box of their own. The search line in a menu has none. With
   transparency on, the fill lets the glass through. */
${calm} :is(.shadow-field-ring:has(> :is(input, textarea):focus), :is(input, textarea).cds-input.bg-fill-field:focus):not(${asks}, [class*="bg-transparent"], [aria-invalid="true"], :has([aria-invalid="true"]), .shadow-field-invalid) {
  background-color: ${see ? 'light-dark(#0000001a, #ffffff24)' : 'var(--wt-field, light-dark(#fffefb, #45433f))'} !important;
}
${calm} .shadow-field-ring:not(${asks}, :has([aria-invalid="true"]), .shadow-field-invalid) > :is(input, textarea):focus { outline-color: transparent !important; }
${calm} [data-tray]:not(${asks}) { --bar-edge-color: transparent !important; --cds-composer-ring: transparent !important; }
${calm} .group\\/copy.border:not(${asks}) { border-color: transparent; }
${calm} .epitaxy-root .epitaxy-fence:not(${asks})::after { box-shadow: none; }
${calm} .epitaxy-root .epitaxy-diff:not(.epitaxy-fence, .border, :focus-visible, ${asks}) { --epitaxy-card-outline: 0 0 #0000; }
${calm} .epitaxy-root :is(.epitaxy-fence, .epitaxy-diff):not(${asks}) { background-image: linear-gradient(light-dark(#1f1e1d08, #faf9f508) 0 0); }
}`;
  // Glass inside the layout: the switcher's thumb, pane dividers and the scroll-to-bottom button.
  const glass = `
@keyframes wh-shown { from { --wh-shown: 0; } to { --wh-shown: 1; } }
@media not (forced-colors: active) {
${calm} [data-wh-under] { filter: var(--wh-under); }
/* What the script found moving in a blurred layer rests, so the blur isn't drawn again on
   every step. */
[data-wh-rests]:is(*, #wh, #wh #wh),
[data-wh-rests]:is(*, #wh, #wh #wh)::before,
[data-wh-rests]:is(*, #wh, #wh #wh)::after { animation-play-state: paused !important; }
/* Solid: Chat's button sits inside what scrolls, so it can't blur that. */
${calm} [data-jump-to-latest] {
  background-color: ${paperTone};
  backdrop-filter: none;
}
/* Side-by-side panes: the line between them has the solid page color under it. */
${calm} .dframe-root :is(.dframe-pane-col, [data-tiles-viewport]) {
  --cds-border-line-muted: light-dark(#1f1e1d12, #faf9f50d);
  --cds-border-line: light-dark(#1f1e1d12, #faf9f50d);
}
${calm} .dframe-root:not([data-engine-glass]) .dframe-pane-col::before { background: transparent; }
/* The switcher's track stays as it is. Only the bubble that slides lets the
   glass through. Its color is a variable, whichever way the app draws it. */
${calm} :is([data-chrome-switcher], .df-app-switch, [data-compact-mode-switcher], .dframe-sidebar [data-cds="SegmentedControl"]),
${calm} :is([data-chrome-switcher], .df-app-switch, [data-compact-mode-switcher], .dframe-sidebar [data-cds="SegmentedControl"]) * {
  --cds-segmented-control-thumb: light-dark(#fdfcf980, #faf9f529);
}
}`;
  // The hidden sidebar, while it is shown on hover: glass, once what is under it blurs.
  const peeking = opacity => `@media not (forced-colors: active) {
${calm} .dframe-root[data-wh-peek][data-collapsed] aside.dframe-sidebar > .dframe-sidebar-body.dframe-sidebar-body { background: color-mix(in srgb, var(--wh-tint) ${opacity}%, transparent) !important; }
${calm} .dframe-root[data-wh-peek] .dframe-chrome-peek-band { visibility: hidden; }
}`;
  // Dialogs open beside the layout, not in it, so blur the layout itself. The
  // app keeps some closed dialogs ready, with a backdrop that is see-through.
  // Some, such as Settings, are finished only after the click, and show a moment later:
  // until then the layout stays as it is, so that both change together.
  const behind = '.cds-dialog-backdrop:not([data-closed], [data-ending-style], .opacity-0, [data-cds-waited][data-starting-style])';
  // The search window, and others that draw a box of their own.
  const search = `${calm} :is([data-command-palette] > .bg-surface-popover, .bg-surface-popover.shadow-2xl):not(.dframe-root *, :has([data-approval-prompt]), [data-approval-prompt] *)`;
  const dialogs = (blur, opacity, flat) => {
    const sheet = `background-color: color-mix(in srgb, ${sheetTone} ${opacity}%, transparent) !important;
  --cds-border-line: light-dark(#1f1e1d14, #faf9f512);
  --cds-border-line-muted: light-dark(#1f1e1d0d, #faf9f50b);`;
    return `@media not (forced-colors: active) {
${search} {
  background-color: color-mix(in srgb, ${paperTone} ${opacity}%, transparent);
  border-color: ${edgeLine};
  box-shadow: 0 4px 12px light-dark(#1414130f, #0003), 0 24px 64px light-dark(#1414132e, #0008) !important;
}
${search} .bg-surface-popover:not(input, textarea, .sticky, .absolute, .rounded-full) { background-color: transparent; }
/* Parts that stay put while the rest scrolls, such as the Upload tab, frost what passes under them. */
:is(${search}, ${calm} .cds-dialog-card:not([data-cds-mobile-sheet], :has([data-approval-prompt]))) .sticky.bg-surface-popover:not(button, input, textarea, .rounded-full) {
  background-color: transparent;
  backdrop-filter: blur(12px);
}
${flat ? `/* Without transparency, a plain veil over the page: darker in dark mode, lighter in
   light mode. A blur would look like the glass this setup turned off. */
${calm} .cds-dialog-backdrop, ${calm} .cds-dialog[data-nested-dialog-open]::after { background-color: light-dark(#faf9f5a6, #0000008c) !important; }
${calm} .cds-dialog-backdrop { backdrop-filter: none !important; }
${calm} :is(.cds-dialog, .cds-dialog-card)[data-nested-dialog-open]:not(:has(${approval})) { filter: none !important; }
${calm} > [data-wh-usage] { transition: opacity 0.2s; }
${calm}:has(${behind}) > [data-wh-usage] { opacity: 0.4; pointer-events: none; }
` : `/* The blur waits a moment for the dialog to be built, so the fade doesn't stall. It
   comes in a few steps: each one blurs the whole window anew, and doing that on every
   frame of a fast screen can leave the graphics card behind, which shows as a flash. */
/* The layout keeps a layer of its own. Given one only when a blur starts, the whole page is
   put together anew, and for one frame there can be nothing to show but the window's glass. */
${calm} .dframe-root { will-change: filter; }
/* So does a large dialog, such as Settings, which blurs under the lists that open in it. */
${calm} .cds-dialog[data-open]:not(.cds-dialog-card, :has(${approval})) { will-change: filter; }
${calm} .dframe-root:not(:has(.cds-dialog-card)) { transition: filter 0.2s steps(8); }
${calm}:has(${behind}) .dframe-root:not(:has(.cds-dialog-card)) { transition-delay: 50ms; }
${calm}:has(.cds-dialog-backdrop[data-open][data-cds-waited]) .dframe-root:not(:has(.cds-dialog-card)) { transition-delay: 0s; }
${calm}:has(${behind}) .dframe-root:not(:has(.cds-dialog-card)) { filter: blur(${blur}px) !important; }
/* Anything moving under the blur, such as the working sign, would have the whole window
   blurred again on every step, and the graphics card can drop a frame. It rests meanwhile. */
/* A rule for every element that also has :has() in it makes any small change anywhere, such as
   a menu's highlight moving, restyle the whole page. So the condition sets a value instead. */
${calm}:has(${behind}) .dframe-root:not(:has(.cds-dialog-card)) { --wh-still: 1; }
@container style(--wh-still: 1) { .dframe-root :is(*, *::before, *::after) { animation-play-state: paused !important; } }
/* Plan usage sits in the title bar, outside the layout, so it blurs on its own. */
${calm} > [data-wh-usage] { transition: filter 0.2s steps(8); }
${calm}:has(${behind}) > [data-wh-usage] { filter: blur(${blur / 2}px); pointer-events: none; }
${calm} .cds-dialog-backdrop, ${calm} .cds-dialog::after { background-color: transparent !important; }
${calm} .cds-dialog-backdrop { backdrop-filter: none !important; }
/* A dialog with another one open over it, such as Settings under Add payment method.
   Claude itself blurs only its small dialogs there, not the large ones. */
${calm} :is(.cds-dialog, .cds-dialog-card)[data-nested-dialog-open]:not(:has(${approval}, [data-nested])) { filter: blur(${blur}px) !important; }
`}/* Dialogs such as Settings: warm paper in light mode and charcoal in dark, see-through,
   with softer lines between sections. */
${calm} .cds-dialog-card:not([data-cds-mobile-sheet], :has(${approval})) {
  ${sheet}
}
/* Claude's newer dialogs, such as Settings: the dialog itself is the paper, and its
   content panel, which paints plain white over most of it, is cleared. */
${calm} .cds-dialog[data-cds="Dialog"]:not([data-cds-mobile-sheet], :has(${approval})) {
  ${sheet}
}
${calm} .cds-dialog[data-cds="Dialog"]:not([data-cds-mobile-sheet], :has(${approval})) [data-perf-region]:is(.bg-surface-0, .bg-surface-1, .bg-surface-2, .bg-surface-popover) {
  background-color: transparent !important;
}
/* Panels inside that paint the solid popover color over the whole card. */
${calm} .cds-dialog-card:not([data-cds-mobile-sheet], :has(${approval})) .bg-surface-popover:not(
  button, input, textarea, select, [role="switch"] *, [role="radio"], .sticky, .sticky *, .rounded-full, .shadow-panel, [data-approval-prompt] *) {
  background-color: transparent !important;
}
/* Solid sections inside the older dialogs, such as the list and details of MCP
   servers: a faint tint, so groups stay distinct. Newer dialogs, such as Settings, are
   handled by the page script, by how their sections look rather than their names. */
${calm} .cds-dialog-card:not([data-cds-mobile-sheet], :has(${approval})) { --wh-sheet: 1; }
@container style(--wh-sheet: 1) {
${calm} :is(.bg-surface-0, .bg-surface-1, .bg-surface-2, .bg-surface-3, .bg-surface-panel, .bg-page, .bg-ground, [data-cds="Card"], [data-cds="Panel"]):not(
  button, input, textarea, select, [role="switch"] *, [role="radio"], .sticky, .sticky *, .rounded-full, [data-cds-part="page-header-ground"], [data-perf-region]) {
  background-color: light-dark(#fffefb${opacity < 100 ? '59' : ''}, #faf9f5${opacity < 100 ? '0a' : '0d'}) !important;
}
}
${calm} .cds-dialog-card:not([data-cds-mobile-sheet], :has(${approval})) {
  box-shadow: 0 0 0 1px ${edgeLine}, 0 4px 12px light-dark(#1414130f, #0003), 0 24px 64px light-dark(#1414132e, #0008) !important;
}
}
@media (prefers-reduced-motion: reduce) { ${calm} .dframe-root { transition: none !important; } }`;
  };
  // Layout and type.
  const name = 'html[data-dframe] .dframe-root .dframe-sidebar > .dframe-sidebar-body';
  const coding = ':is(html[data-dframe]:not([data-wh-ahead="chat"]) .dframe-root .dframe-sidebar[data-code-list], ' +
    'html[data-dframe][data-wh-ahead="code"] .dframe-root .dframe-sidebar) > .dframe-sidebar-body';
  // The layout while it shows a page and not a conversation.
  const page = ':is(:has([data-wh-fill]), :has(.dframe-pane-scroller > [data-route-outlet]:not([data-holds-transcript])))' +
    ':not(:has(.dframe-pane ~ .dframe-pane, [data-new-page-scroll-column]))';
  const floating = 'html[data-dframe]:not([data-sidebar-at-end], [dir="rtl"]) ' +
    '.dframe-root:not([data-engine-glass], [data-experiment], [data-phone-layout])';
  // The window has a title bar strip of its own, and the page has put something in it.
  const strip = floating + '[data-wco]';
  const paged = ':is(:has(.dframe-chrome-bar > .dframe-chrome-page-part:not(.invisible) > :not([inert], .hidden)), ' +
    '[data-panes-to-top], :has([data-panel-to-top]))';
  const style = s => {
    // The title's timeline, in seconds: start, length and easing of each part.
    // Leaving the Code tab plays the same timeline backwards.
    const morphs = s.logo && s.mascot, cursor = s.cursor !== 'none';
    const form = morphs && cursor ? 0.47 : 0;
    const parts = {
      '--wh-typed': [0.04, 0.28, [0, 0, 1, 1]],
      ...cursor && { '--wh-sweep': morphs ? [0.36, 0.24, [0.6, 0, 0.3, 1]] : [0.36, 0.1, [0, 0, 1, 1]] },
      ...morphs && { 'clip-path': [form, 0.28, [0.3, 0, 0.2, 1]], 'background-size': [form + 0.2, 0.08, [0, 0, 1, 1]] },
    };
    const end = Math.max(...Object.values(parts).map(([at, length]) => at + length));
    const time = t => `${+(t * 100 / s.speed).toFixed(3)}s`;
    const play = (names, back) => names.filter(n => parts[n]).map(n => {
      const [at, length, [a, b, c, d]] = parts[n];
      const ease = back ? [1 - c, 1 - d, 1 - a, 1 - b] : [a, b, c, d];
      const start = back ? end - at - length : at;
      return `${n} ${time(length)} cubic-bezier(${ease.map(v => +v.toFixed(3))}) ${time(start)}`;
    }).join(', ') || 'none';
    const text = ['--wh-typed', '--wh-sweep'], logo = ['clip-path', 'background-size'];
    // The message box's paper at its own opacity, as one color for surfaces that take it.
    const boxPaper = `color-mix(in srgb, ${paperTone} ${s.box}%, transparent)`;
    // Replies, in Chat and in Code; the open chat's title, and the parts of it that are text.
    const replyIn = 'html[data-dframe] :is([data-epitaxy-transcript-region], [data-claude-chat-column])';
    const titleAll = ':is([data-testid="session-title-split"], [data-title-lead], [data-title-rename], [data-chat-header] .shell-title-start h2)';
    const titleText = ':is([data-testid="session-title-split"], [data-title-lead], [data-chat-header] .shell-title-start h2)';
    return `
${s.sans ? `/* Claude's "system" font choice swaps its own typeface for Segoe UI. */
html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]),
html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]) .cds-root {
  --cds-font-sans: var(--font-anthropic-sans), var(--cds-font-system) !important;
  --cds-font-sans-display: var(--font-anthropic-sans-display, var(--font-anthropic-sans)), var(--cds-font-system) !important;
}
html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]) :is(body, .dframe-root, .dframe-header, .epitaxy-titlebar) {
  font-family: var(--cds-font-sans);
}
/* Claude's own "Response font" setting still picks the font of replies. */` : ''}
${s.side ? `html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]) .dframe-sidebar {
  --cds-font-sans: "anthropic-serif", var(--cds-font-voice) !important;
  --cds-font-sans-display: var(--cds-font-sans) !important;
  font-family: var(--cds-font-sans);
}` : ''}
${s.popup ? `html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]) :is(${popup}, .cds-dialog-card):not(:has([data-approval-prompt]), [data-approval-prompt] *) {
  --cds-font-sans: "anthropic-serif", var(--cds-font-voice) !important;
  --cds-font-sans-display: var(--cds-font-sans) !important;
  font-family: var(--cds-font-sans);
}` : ''}
${s.serif ? `[data-claude-chat-column] :is(h1, h2):not([data-approval-prompt] *) {
  font-family: "anthropic-serif", var(--cds-font-voice) !important;
  font-weight: 500 !important;
  letter-spacing: -0.01em;
}
[data-claude-chat-column] h1:not([data-approval-prompt] *) { font-size: 26px !important; line-height: 1.25 !important; }
[data-claude-chat-column] h2:not([data-approval-prompt] *) { font-size: 21px !important; line-height: 1.3 !important; }` : ''}
${s.warm ? `/* Claude sets its colors again inside each panel, so the tone goes there too. */
html[data-dframe] .dframe-root, html[data-dframe] .dframe-root .cds-root:not(${approval}, ${approval} *) {
  --cds-surface-0: var(--wt-side) !important;
  --cds-surface-1: var(--wt-chat) !important;
  --cds-surface-2: color-mix(in srgb, var(--wt-chat), var(--wt-paper)) !important;
  --cds-surface-popover: var(--wt-paper) !important;
}
html[data-dframe] .dframe-root :is(.dframe-sidebar, main.dframe-content) {
  --df-web-sidebar-bg: var(--cds-surface-0) !important;
}
html[data-dframe]:not([data-cds-contrast="more"]) .cds-dialog-card { --cds-surface-popover: ${paperTone}; }
/* Dark mode text: soft warm ivory in place of near-white, which glares. */
html[data-dframe][data-mode="dark"]:not([data-cds-contrast="more"]) :is([data-epitaxy-transcript-region], [data-claude-chat-column]) {
  --cds-text-primary: var(--wt-text);
  --cds-text-secondary: var(--wt-soft);
}${s.see && s.sidebar < 100 && !s.solidMenus ? '' : `
/* A solid sidebar's text is a step quieter than the chat's, in warm ink, like
   Claude's earlier design. Over glass it stays brighter, so it reads over the desktop. */
${calm} .dframe-root .dframe-sidebar, ${calm} .dframe-root .dframe-sidebar .dframe-sidebar-body {
  --cds-text-primary: var(--wt-name) !important;
  --cds-text-secondary: var(--wt-quiet) !important;
}`}${s.see && !s.solidMenus ? '' : `
/* Without real transparency (Transparency off, or Windows' Transparency effects off),
   the colors are tuned as a set: the sidebar and title strip a step darker than the
   chat, warm ink for text, and warm hairlines and popovers. */
${calm} .dframe-root {
  --wh-tint: var(--wt-side) !important;
  --cds-surface-0: var(--wt-side) !important;
  --cds-surface-1: var(--wt-chat) !important;
  --df-bg-page: var(--wt-chat) !important;
  /* The ground under the message box and the row below it. */
  --cds-page-bg: var(--wt-chat) !important;
  --cds-ground: var(--wt-chat) !important;
  --epitaxy-transcript-surface: var(--wt-chat) !important;
  --cds-scroll-fade-strip-color: var(--wt-chat) !important;
  --cds-surface-popover: var(--wt-paper) !important;
  --cds-border-line: light-dark(#1f1e1d1a, #f0e6d417) !important;
  --cds-border-line-muted: light-dark(#1f1e1d0f, #f0e6d40d) !important;
  --cds-text-muted: var(--wt-quiet) !important;
}
${calm} body { background: var(--wt-side) !important; }
${calm} .dframe-root .dframe-sidebar { --wh-side: var(--wt-side) !important; }
${calm} .dframe-root > main.dframe-content { --wh-strip: var(--wt-side) !important; }
${calm} .dframe-root:not([data-engine-glass]) > main.dframe-content > .dframe-content-inner { background: var(--wt-chat) content-box !important; }
/* The Code tab's replies get the same warm text as the Chat tab's. Code, links, diffs,
   approval cards and anything Claude colors on purpose keep their own colors. */
${calm} :is([data-epitaxy-transcript-region], [data-holds-transcript]) {
  --cds-text-primary: var(--wt-text) !important;
  --cds-text-secondary: var(--wt-soft) !important;
  color: var(--wt-text);
}
${calm} :is([data-epitaxy-transcript-region], [data-holds-transcript]) :is(p, li, h1, h2, h3, h4, h5, td, th, strong, b, em, blockquote):not(pre *, code *, a, a *, .epitaxy-diff *, .epitaxy-fence *, ${approval} *, [style*="color"], [class*="danger"], [class*="warning"], [class*="error"], [class*="success"], [class*="accent"], [class*="link"]) {
  color: var(--wt-text) !important;
}
/* The chat's title, a touch softer than the replies. */
${calm} :is(.epitaxy-titlebar, .dframe-chrome-title-slot) {
  --cds-text-primary: var(--wt-title) !important;
  color: var(--wt-title) !important;
}`}
/* Links in replies, in the logo's clay, deep enough to read on each tone. */
${replyIn} a:not([data-cds], ${approval} *) { --cds-text-accent: var(--wt-link); }` : ''}
/* Tables in replies keep Claude's own lines, with no frame of ours, and get a tinted
   header and faint stripes. The outer cells get a little room, so text isn't flush
   against a tint. Inline code is tinted clay. */
${replyIn} table:not([data-approval-prompt] *) {
  /* Rounded corners on the tinted header and stripes. No outline is drawn. */
  border-collapse: separate !important;
  border-spacing: 0;
  border-radius: 10px;
  overflow: hidden;
}
${replyIn} table:not([data-approval-prompt] *) :is(th, td):first-child { padding-inline-start: 0.6em; }
${replyIn} table:not([data-approval-prompt] *) :is(th, td):last-child { padding-inline-end: 0.6em; }
${replyIn} table:not([data-approval-prompt] *) th {
  /* A faint warm shade, so over glass it reads as a header without a bright band. */
  background: light-dark(#7a5a3a12, #faf9f50f) !important;
}
${replyIn} table:not([data-approval-prompt] *) tbody tr:nth-child(odd) td {
  background: light-dark(#14141305, #faf9f505);
}
${replyIn} :not(pre) > code:not([data-approval-prompt] *) {
  background: light-dark(#d9775726, #d9775733) !important;
  color: light-dark(#8f3d20, #f4c3ae) !important;
}
${s.see ? `/* While a question waits, Claude shows its card in place of the message box. The solid
   strip behind that area then comes back, so it is cleared here too. */
html[data-dframe] main.dframe-content:has([data-cds="AskUserQuestion"], [data-ask-user-question]) { --wh-asks: 1; --cds-scroll-fade-strip-color: transparent !important; }
@container style(--wh-asks: 1) { html[data-dframe] main.dframe-content *:not([data-cds="AskUserQuestion"], [data-cds="AskUserQuestion"] *, [data-ask-user-question], [data-ask-user-question] *, [data-approval-prompt], [data-approval-prompt] *) {
  --cds-scroll-fade-strip-color: transparent !important;
} }` : ''}
${s.see && s.box < 100 ? `/* The question card that takes the message box's place is as see-through as the
   message box. No blur is drawn: what's behind is the window's own glass. */
/* Claude puts that card inside the same container as permission prompts. Only the
   card's own surface, named by Claude's question marker, gets the paper; the
   container, its controls, outline and behavior are left as they are, and so is
   every permission prompt. */
html[data-dframe] [data-approval-prompt] [data-cds="AskUserQuestion"][data-ask-user-input-banner]:not(:has([data-approval-prompt], [data-approval-card-root])) {
  background-color: color-mix(in srgb, ${askTone} ${s.box}%, transparent) !important;
}
html[data-dframe] :is([data-cds="AskUserQuestion"], [data-ask-user-question]):not(:has([data-approval-prompt]), [data-approval-prompt] *, [data-cds="AskUserQuestion"] *, [data-ask-user-question] *) {
  background-color: color-mix(in srgb, ${askTone} ${s.box}%, transparent) !important;
  --cds-surface-popover: transparent;
  --cds-surface-1: transparent;
  --cds-page-bg: transparent;
  --cds-ground: transparent;
}
html[data-dframe] :is([data-cds="AskUserQuestion"], [data-ask-user-question]):not(:has([data-approval-prompt]), [data-approval-prompt] *) :is(.bg-surface-0, .bg-surface-1, .bg-surface-2, .bg-surface-popover, .bg-white):not(button, input, textarea, .rounded-full) {
  background-color: transparent !important;
}` : ''}
/* Large dialogs such as Settings mark a scrolled page with a strip in Claude's own white
   or black, right under the page's name. Let the page fade out there instead, as it does
   at the bottom. */
${calm} .cds-dialog [data-under-header] > .bg-ground.border-b.absolute.top-0 { background: transparent !important; border-color: transparent !important; }
${calm} .cds-dialog [data-under-header] .scroll-fade-y[data-pane-scroller] { --cds-scroll-fade-top-on: 1 !important; }
/* Layers the page script found painting a dialog or question card solid. */
html[data-dframe] [data-wh-sheet="dialog"]:not([data-approval-prompt], [data-approval-prompt] *) {
  background-color: color-mix(in srgb, ${sheetTone} ${s.dialog ? s.dialogOpacity : 100}%, transparent) !important;
}
html[data-dframe] [data-wh-sheet="ask"]:not([data-approval-prompt], [data-approval-prompt] *) {
  background-color: color-mix(in srgb, ${askTone} ${s.box}%, transparent) !important;
}
${s.dialog && s.dialogOpacity < 100 ? `/* The header of a large dialog, such as Settings or Upgrade, above its line: a little
   whiter in light mode and blacker in dark, still glass. Settings always gets it: one of
   its pages has a permission setting that is marked like a prompt, and only the header
   changes here. */
${calm} .cds-dialog [data-testid="settings-top-row"]:not(:has(${approval})),
${calm} .cds-dialog:not(:has(${approval})) .cds-band[data-cds-variant="dialog"]:has(+ .border-t) {
  background-color: light-dark(#ffffff80, #0000003d) !important;
  border-start-start-radius: inherit;
  border-start-end-radius: inherit;
}
${calm} .cds-dialog > :has(> [data-testid="settings-top-row"]) { border-radius: inherit; }
/* Claude leaves 4px under a small dialog's title, and none inside its bar when a
   description follows. With a tint that ends there, both need room. */
${calm} .cds-dialog:not(:has(${approval})) .cds-band[data-cds-variant="pinned"] {
  --cds-band-described: 0 !important;
  align-items: center !important;
  margin-bottom: 12px !important;
}
/* A small dialog's title has the same tint before anything scrolls. */
${calm} .cds-dialog:not(:has(${approval})) .cds-band[data-wh-pin] {
  --wh-rest: 45%;
  border-start-start-radius: calc(var(--cds-radius, 8px) + 0.5rem * var(--cds-rem-scale, 1) - 1px);
  border-start-end-radius: calc(var(--cds-radius, 8px) + 0.5rem * var(--cds-rem-scale, 1) - 1px);
}` : ''}
/* Bars that stay put in a dialog, such as its title or a search box: clear at the top,
   then tinted over their blur once something scrolls under them. */
@property --wh-pinned { syntax: "<percentage>"; inherits: false; initial-value: 0%; }
@keyframes wh-pinned { from { --wh-pinned: 0%; } to { --wh-pinned: 60%; } }
/* The blur is there only once something is under the bar: it costs a pass of its own. */
@keyframes wh-pin-blur { 0%, 1% { backdrop-filter: none; } 2%, 100% { backdrop-filter: blur(14px); } }
html[data-dframe] [data-wh-pin]:not([data-approval-prompt], [data-approval-prompt] *) {
  ${(s.dialog ? s.dialogOpacity : 100) < 100 ? `background-color: color-mix(in srgb, var(--wt-sheet, light-dark(#fffefb, #1b1a18)) max(var(--wh-rest, 0%), var(--wh-pinned)), transparent) !important;
  animation: wh-pinned linear both, wh-pin-blur linear both !important;
  animation-timeline: scroll(nearest block) !important;
  animation-range: 0px 32px !important;` : `background-color: ${sheetTone} !important;`}
}
html[data-dframe] [data-wh-tint]:not([data-approval-prompt], [data-approval-prompt] *) {
  /* Over glass, a faint light wash. Over solid paper that would look pale and cool, so
     a faint warm shade sets the section apart instead. */
  background-color: ${(s.dialog ? s.dialogOpacity : 100) < 100 ? 'light-dark(#fffefb59, #faf9f50a)' : 'light-dark(#7a5a3a0a, #faf9f50a)'} !important;
}
html[data-dframe] [data-wh-clear]:not([data-approval-prompt], [data-approval-prompt] *) {
  background-color: transparent !important;
  background-image: none !important;
}
${s.see ? `/* The browser's own audio player: its solid gray bar becomes a light wash, as Claude's
   buttons have. Its menu can't be styled from a page. */
html[data-dframe] audio::-webkit-media-controls-enclosure { background-color: light-dark(#0000000f, #ffffff1a) !important; }` : ''}
/* Claude's notices at the top of a page, in Chat and in Code, such as one asking to
   approve it on this computer: the message box's warm color, just as see-through as the box at rest.
   Its text, icon and buttons keep their look. */
html[data-dframe] [data-cds="Banner"]:is(.dframe-content-banner *, [data-epitaxy-behind-title-bar] *):not([data-approval-prompt], [data-approval-prompt] *, [data-epitaxy-transcript-region] *) {
  background-color: ${s.box < 100 ? `color-mix(in srgb, var(--cds-surface-popover) ${s.box}%, transparent)` : 'var(--cds-surface-popover)'} !important;
}
${s.shimmer ? '' : `/* No light sweeping across status text: the text stays still, as with reduced motion. */
html[data-dframe] [data-cds-shimmer-clone] { display: none !important; }
html[data-dframe] [data-words="hidden-where-shimmer-moves"] { opacity: 1 !important; pointer-events: auto !important; }
html[data-dframe] .cds-shimmer-text { animation: none !important; }`}
/* Bold in replies reads as bold again. */
${replyIn} :is(strong, b):not([data-approval-prompt] *) {
  font-weight: 600;
  font-variation-settings: "wght" 600;
}
/* The open chat's title, in Anthropic Serif: Code's, and Chat's heading at the start
   of its header. Its icons are a font too, so they keep their own font and weight.
   Accessibility fonts chosen in Claude stay as they are. */
html[data-dframe] ${titleAll},
html[data-dframe] ${titleText} :not([data-cds="Icon"], [data-cds="Icon"] *, [data-cds="Badge"], [data-cds="Badge"] *, .sr-only) {
  font-size: calc(var(--cds-font-size-body) + 3px) !important;
  font-weight: 600 !important;
  font-variation-settings: "wght" 600 !important;
}
html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]) ${titleAll},
html[data-dframe]:not([data-dyslexic-font], [data-atkinson-font]) ${titleText} :not([data-cds="Icon"], [data-cds="Icon"] *, [data-cds="Badge"], [data-cds="Badge"] *, .sr-only) {
  font-family: "anthropic-serif", var(--cds-font-voice) !important;
  letter-spacing: 0 !important;
}
html[data-dframe] ${titleText} [data-cds="Icon"] {
  font-weight: 433;
  font-variation-settings: normal;
}
html[data-dframe] .dframe-root { --cds-radius-composer: ${s.radius}px !important; }
${composer(s)}
${bubbles(s)}
${s.bare ? bare(s.see) : ''}
${s.fine ? fine(s.text) : ''}
${s.groups ? grouped(s.fine ? s.text : 14) : ''}
${chosen(s.groups)}
${s.see && !s.solidMenus ? `/* The white buttons on a next-step box and in the usage card are a light wash over the
   glass instead, a little stronger than the plain buttons beside them. */
html[data-dframe] :is([data-testid="next-step-chip"], [data-cds="Popover"]:has([role="meter"]) .cds-btn)[data-cds-variant="primary"]:not([data-approval-prompt] *):is(*, #wh) {
  color: ${inkTone} !important;
}
html[data-dframe] :is([data-testid="next-step-chip"], [data-cds="Popover"]:has([role="meter"]) .cds-btn)[data-cds-variant="primary"]:not([data-approval-prompt] *) .cds-btn-paint:is(*, #wh) {
  background-color: light-dark(#1f1e1d2e, #faf9f53d) !important;
}
html[data-dframe] :is([data-testid="next-step-chip"], [data-cds="Popover"]:has([role="meter"]) .cds-btn)[data-cds-variant="primary"]:not([data-approval-prompt] *):hover .cds-btn-paint:is(*, #wh) {
  background-color: light-dark(#1f1e1d42, #faf9f557) !important;
}
` : ''}${s.see && s.sidebar < 100 && !s.solidMenus ? `/* Dark mode over a light desktop: a soft shadow under the sidebar's light text
   keeps it readable without darkening the glass. */
html[data-dframe][data-mode="dark"]:not([data-cds-contrast="more"]) .dframe-root:not([data-phone-sheet]) .dframe-sidebar {
  text-shadow: 0 0 2px rgb(0 0 0 / 0.7), 0 0 10px rgb(0 0 0 / 0.5);
}
html[data-dframe][data-mode="dark"]:not([data-cds-contrast="more"]) .dframe-root:not([data-phone-sheet]) .dframe-sidebar .dframe-sidebar-body {
  --cds-text-primary: var(--wt-lit, #f0eee6);
  --cds-text-secondary: var(--wt-litQuiet, #cbc9c0);
}
${s.groups ? '' : `html[data-dframe] .dframe-sidebar :is([data-row][data-selected], .sb-row:is([aria-current], [data-chosen="true"])) { text-shadow: none; }`}` : ''}
${s.bars ? barred : ''}
${s.menus ? menus(s.menuOpacity, s.popup ? 14.5 : 13.5, s.see) : ''}
${s.menus && s.see ? peeking(s.menuOpacity) : ''}
/* The search field in Settings and other dialogs: see-through like the message box.
   Whichever of Claude's surface colors paints it becomes see-through, at the message
   box's opacity. */
${s.see && s.box < 100 ? `html[data-dframe] :is(.cds-dialog-card, [role="dialog"]) :is(:has(> :is(input[type="search"], input[role="searchbox"], input[placeholder*="search" i], input[aria-label*="search" i])), input[type="search"], input[role="searchbox"], input[placeholder*="search" i], input[aria-label*="search" i]):not([data-approval-prompt] *) {
  --cds-surface-0: ${boxPaper}; --cds-surface-1: ${boxPaper}; --cds-surface-2: ${boxPaper}; --cds-surface-3: ${boxPaper};
  --cds-surface-popover: ${boxPaper}; --cds-surface-panel: ${boxPaper};
}` : ''}
/* Plan usage in the empty title bar, left of the window's buttons. Point at it for the
   reset time, or click it for Claude's own usage card, shown just under it. The rest
   of the bar still drags the window. */
html[data-wh-usage-open] .cds-popup-room:has([data-cds="Popover"] [role="meter"]) {
  transform: translate(calc(var(--wh-usage-r, 100vw) - 100%), var(--wh-usage-y, 36px)) !important;
}
[data-wh-usage] {
  position: fixed; z-index: 30;
  -webkit-app-region: no-drag; app-region: no-drag; cursor: pointer;
  top: calc((env(titlebar-area-height, 36px) - 22px) / 2);
  right: calc(100vw - env(titlebar-area-x, 0px) - env(titlebar-area-width, 100vw) + 12px);
  /* A row, so the dot sits in the middle of the chip's height whatever the font. */
  display: flex; align-items: center; white-space: nowrap; box-sizing: border-box;
  height: 22px; padding: 0 9px; border-radius: 11px;
  font: 550 12px/22px var(--cds-font-sans, system-ui); font-variant-numeric: tabular-nums;
  color: ${inkTone};
  background: ${s.see ? `color-mix(in srgb, var(--cds-surface-popover, ${paperTone}) ${s.box}%, transparent)` : `var(--cds-surface-popover, ${paperTone})`};
  box-shadow: inset 0 0 0 1px light-dark(#1414131f, #faf9f524);
}
/* A dot before the words, in the color of how much is used: green up to 30%, turning
   yellow by 75%, and red when it's all used. */
[data-wh-usage]::before {
  content: ""; flex: none;
  width: 8px; height: 8px; margin-right: 6px; border-radius: 50%;
  background: var(--wh-level, #3f9a5c);
  box-shadow: inset 0 0 0 0.5px light-dark(#14141333, #00000040);
}
/* The chip's tooltip, made like Claude's own, such as the Chat and Code switch's. */
[data-wh-usage-tip] {
  position: fixed; z-index: 130; pointer-events: none; box-sizing: border-box;
  max-width: min(320px, calc(100vw - 16px)); padding: 4px 8px;
  border-radius: calc(0.375rem * var(--cds-rem-scale, 1));
  font: 400 var(--cds-font-size-footnote, 13px)/16px var(--cds-font-sans, system-ui); font-variant-numeric: tabular-nums; white-space: nowrap;
  color: var(--cds-tooltip-fg, var(--cds-text-primary, ${inkTone}));
  background: var(--cds-tooltip-bg, var(--cds-surface-popover, ${paperTone}));
  box-shadow: 0 0 0 1px light-dark(#1414131a, #faf9f51a), 0 2px 6px light-dark(#1414131f, #00000059);
  transform-origin: top; opacity: 0; scale: 0.98;
  transition: opacity var(--cds-dur-snap, 100ms) var(--cds-ease-fade, ease-out), scale var(--cds-dur-snap, 100ms) var(--cds-ease-snap, ease-out);
}
[data-wh-usage-tip][data-shown] { opacity: 1; scale: 1; }
@media (prefers-reduced-motion: reduce) { [data-wh-usage-tip] { transition: none; } }
/* Sidebar rows: Chat's are as tall as Code's, and shorter with Compact mode. Both grow
   with the sidebar text size, which only applies with the refined sidebar; otherwise they
   follow Claude's own 14px. Claude sizes Code's rows from --df-row-h and Chat's on its
   own, so both are set. Rows that wrap to two lines only get a minimum. */
${side}, ${side} .dframe-sidebar-body { --df-row-h: ${(text => s.compact ? Math.max(26, text * 2 - 4) : Math.max(30, text * 2))(s.fine ? s.text : 14)}px !important; }
${side} .sb-row[data-row]:not(.sb-head, [data-wraps], [data-described]) { height: var(--df-row-h) !important; min-height: 0 !important; }
${side} .sb-row[data-row]:is([data-wraps], [data-described]) { min-height: var(--df-row-h) !important; }
${side} li.sb-row:not(.sb-row-own) > a:is(*, #wh) { line-height: calc(var(--df-row-h) - 2px) !important; padding-block: 1px !important; }
${s.compact ? `/* Compact mode: a little less room above each group heading. */
html[data-dframe] .dframe-root:not([data-phone-sheet]) .dframe-sidebar[data-code-list] [data-sidebar-group-label] { margin-top: 14px !important; }
html[data-dframe] .dframe-root:not([data-phone-sheet]) .dframe-sidebar:not([data-code-list]) [data-sidebar-group-label] { margin-top: 0 !important; }
` : ''}
${s.compact ? `/* Compact menus: shorter rows and smaller gaps, the same everywhere a menu appears. */
${calm} :is(${popup}, [data-session-rail-flat="raised"]):not(.cds-dialog-card, :has(${approval}), ${approval} *) {
  --cds-h-control: calc(1.5rem * var(--cds-rem-scale, 1));
  --cds-gap-xs: calc(0.3125rem * var(--cds-rem-scale, 1));
  --cds-gap-sm: calc(0.5rem * var(--cds-rem-scale, 1));
  --cds-gap-md: calc(0.625rem * var(--cds-rem-scale, 1));
}
${inMenu} {
${calm} .cds-menu-row${heavy} { --_row-pad: calc(2.5px * var(--cds-rem-scale, 1)) !important; }
${calm} .cds-menu-scroller${heavy} { padding: calc(4px * var(--cds-rem-scale, 1)); }
${calm} [data-cds-part="menu-group-label"]${heavy} { padding-block: 3px 1px; }
${calm} :is([role="separator"], .cds-menu-separator)${heavy} { margin-block: 3px; }
}` : ''}
${s.dialog ? dialogs(s.dialog, s.dialogOpacity, !s.see || s.solidMenus) : ''}
${s.see ? glass : 'html[data-dframe] body { background: var(--wt-side, light-dark(#f0eee6, #1a1918)) !important; }'}
${s.title ? `/* The app's name, above the sidebar's own controls. The first layer is the
   logo. The second is the text, which shows as many letters of "Code" as have
   been typed, so a transition can type them or take them back at any point. */
@property --wh-typed { syntax: "<integer>"; inherits: false; initial-value: 0; }
@property --wh-sweep { syntax: "<number>"; inherits: false; initial-value: 0; }
@property --wh-busy { syntax: "<number>"; inherits: false; initial-value: 0; }
@counter-style wh-code { system: fixed 0; symbols: "" " C" " Co" " Cod" " Code"; }
${name}::before {
  content: "";
  flex: none;
  box-sizing: border-box;
  width: 1em;
  height: 1em;
  margin: calc(2px + 0.1em) 7px calc(4px + 0.1em);
  font-size: ${s.title}px;
  pointer-events: none;
  ${s.logo ? `background: linear-gradient(#141413, #141413) 0.188em 0.307em / 0 0 no-repeat,
    linear-gradient(#141413, #141413) 0.723em 0.307em / 0 0 no-repeat, #d97757;
  clip-path: ${burst};
  transition: ${play(logo, true)};` : ''}
}
${name}::after {
  /* As tall as the letters, and on the same line, in whole pixels of the screen. */
  --wh-dot: 1px;
  --wh-tall: round(0.766em, var(--wh-dot));
  --wh-up: round(1em, var(--wh-dot));
  --wh-foot: round(2px + var(--wh-up) + round(down, (1.2em - var(--wh-up) - round(0.25em, var(--wh-dot))) / 2, var(--wh-dot)), var(--wh-dot));
  /* The cursor shows while the title changes, and fades as it enters the logo. */
  --wh-cursor: min(var(--wh-busy), (1 - var(--wh-sweep)) * 12);
  --wh-ink: color-mix(in srgb, #d97757 calc(var(--wh-cursor) * 100%), transparent);
  content: "Claude" counter(wh-typed, wh-code) / "";
  counter-reset: wh-typed var(--wh-typed);
  position: absolute;
  padding: 2px 0.62em 4px calc(${s.logo ? 1.2 : 0}em + 8px);
  font: 500 ${s.title}px/1.2 "anthropic-serif", var(--cds-font-voice);
  letter-spacing: -0.02em;
  white-space: pre;
  color: ${s.clay ? 'light-dark(#c6613f, #d97757)' : 'light-dark(#141413, #faf9f5)'};
  ${s.cursor === 'none' ? '' : `background: linear-gradient(var(--wh-ink), var(--wh-ink))
    ${morphs ? `calc((100% - ${s.cursor === 'bar' ? 0.46 : 0}em) * (1 - var(--wh-sweep)) + (7px + ${s.cursor === 'bar' ? 0.46 : 0.24}em) * var(--wh-sweep))`
      : `calc(100% - ${s.cursor === 'bar' ? 0.46 : 0}em)`}
    calc(var(--wh-foot) - var(--wh-tall)) / ${s.cursor === 'bar' ? 0.07 : 0.52}em var(--wh-tall) no-repeat;`}
  pointer-events: none;
  transition: ${play(text, true)}, --wh-busy 0s ${time(end)};
}
${coding}::before {
  ${morphs ? `clip-path: ${clawd};
  background-size: 0.089em 0.097em, 0.089em 0.097em, auto;
  transition: ${play(logo)};` : ''}
}
${coding}::after {
  --wh-typed: 4;
  --wh-sweep: 1;
  --wh-busy: 1;
  transition: ${play(text)};
}
${[1.25, 1.5, 1.75, 2, 2.5, 3].map(n => `@media (min-resolution: ${n - 0.01}dppx) { ${name}::after { --wh-dot: ${1 / n}px; } }`).join('\n')}
/* It only moves when the tab changes, not when the sidebar comes back. While the
   hidden sidebar is shown on hover, Claude stacks its own layers inside it, and a
   later one can cover the title and logo, so they sit above them. */
html[data-dframe] .dframe-root[data-collapsed] .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::before,
html[data-dframe] .dframe-root[data-collapsed] .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::after { transition: none !important; z-index: 3; }
html[data-dframe] .dframe-root[data-collapsed] .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::before { position: relative; }
/* Claude also lays a solid band over the top of the shown sidebar, to hide the
   title bar beneath it, and the band covers the title and logo. The sidebar comes
   up above both instead, and hides the title bar by itself. */
html[data-dframe] .dframe-root[data-collapsed][data-peeked] aside.dframe-sidebar,
html[data-dframe] .dframe-root[data-collapsed][data-peeked] aside.dframe-sidebar > .dframe-sidebar-body { z-index: 60 !important; }
${morphs ? `/* Leaving the Code tab: Clawd walks past "Claude" and pushes "Code" away. */
html[data-wh-away] .dframe-root .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::before { opacity: 0; transition: none !important; }
/* Part of the strip that moves the window covers the title. A handle over Clawd
   takes his spot back out of it. */
${name}::before { animation: wh-seat 1ms; }
@keyframes wh-seat { from { order: 0; } }
[data-wh-grip] { position: fixed; z-index: 21; app-region: no-drag; cursor: grab; touch-action: none; }
html[data-wh-held], html[data-wh-held] * { cursor: grabbing !important; user-select: none !important; }
/* A spot after the title that can be typed in. Nothing shows until it is. */
[data-wh-line-in] { all: unset; position: fixed; z-index: 21; opacity: 0; cursor: default; caret-color: transparent; }
html[data-wh-typing] .dframe-root .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::after { opacity: 0; }
[data-wh-stage] > p > b { display: inline-block; margin-left: 0.1em; background: #d97757; animation: wh-blink 1.06s steps(1) infinite; }
@keyframes wh-blink { 50% { opacity: 0; } }
[data-wh-bad] { color: light-dark(#c4281c, #ff6b5e) !important; }
[data-wh-mate], [data-wh-mate] * { visibility: hidden !important; }
[data-wh-sky] { position: fixed; inset: 0; width: 100vw; height: 100vh; z-index: 2147483001; pointer-events: none; }
html[data-wh-acting] .dframe-root .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::before,
html[data-wh-acting] .dframe-root .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::after { opacity: 0; transition: none !important; }
[data-wh-stage] {
  position: fixed;
  z-index: 40;
  overflow: clip;
  pointer-events: none;
  font: 500 ${s.title}px/1.2 "anthropic-serif", var(--cds-font-voice);
  letter-spacing: -0.02em;
  white-space: pre;
  color: ${s.clay ? 'light-dark(#c6613f, #d97757)' : 'light-dark(#141413, #faf9f5)'};
}
[data-wh-stage] > * { position: absolute; left: 0; top: 0; }
[data-wh-stage] > p { margin: 0; padding: calc(2px + var(--wh-head)) 0 4px calc(1.2em + 8px); }
[data-wh-stage] > p > span { display: inline-block; white-space: pre; }
[data-wh-stage] > i { left: 7px; top: calc(2px + 0.1em + var(--wh-head)); width: 1em; height: 1em; }
[data-wh-stage] > i > b { display: block; width: 100%; height: 100%; background: #d97757; clip-path: ${burst}; }` : ''}
@media (prefers-reduced-motion: reduce) {
  ${name}::before, ${name}::after { transition: none !important; }
}
${s.slide ? `/* The quick slide: "Code" isn't typed. A copy slides while the title waits hidden. */
${name}::after, ${coding}::after { transition: none !important; }
html[data-dframe][data-wh-sliding] .dframe-root .dframe-sidebar > .dframe-sidebar-body:is(*, #wh)::after { opacity: 0 !important; }
[data-wh-slide] { position: fixed; z-index: 40; pointer-events: none; white-space: pre; margin: 0; }
[data-wh-slide] > span { display: inline-block; white-space: pre; }
${morphs ? `/* Clawd takes shape while "Code" slides, eyes open from the start. Going back, he
   closes them first. */
${name}::before { transition: background-size ${time(0.04)} linear, clip-path ${time(0.22)} cubic-bezier(0.4, 0, 0.2, 1); }
${coding}::before { transition: clip-path ${time(0.22)} cubic-bezier(0.4, 0, 0.2, 1), background-size 0s; }` : ''}` : ''}` : ''}
${s.panel ? `
/* The panel is drawn behind the content, which is clipped to the same shape. */
${floating} > main.dframe-content {
  --wh-left: var(--wh-wide, calc(var(--df-sidebar-width, 0px) + var(--df-sidebar-left, 0px)));
  --wh-top: var(--df-chrome-bar-height, 0px);
  --wh-round: 14px;
  --wh-inner: var(--wh-round);
  background: ${s.see ? `linear-gradient(var(--wh-strip), var(--wh-strip)) right top / calc(100% - var(--wh-left)) var(--wh-top) no-repeat,
    /* The notch that the panel's round corner leaves. */
    radial-gradient(circle at 100% 100%, transparent 13.5px, var(--wh-strip) 14px) var(--wh-left) var(--wh-top) / var(--wh-round) var(--wh-round) no-repeat` : 'var(--wh-strip)'} !important;
}
${floating}[data-collapsed] > main.dframe-content { --wh-left: 0px; --wh-round: 0px; }
/* While you drag the sidebar's edge, a script sets its width here. Only these few
   elements take it, so that the rest of the page has nothing to work out again. */
@property --wh-wide { syntax: "*"; inherits: false; }
@property --wh-left { syntax: "*"; inherits: false; }
${floating} > main.dframe-content::before,
${floating} > main.dframe-content > .dframe-content-inner { --wh-left: inherit; }
/* The button that hides the sidebar. The app's icon falls between pixels, so some of
   its lines come out gray and thick. Borders always land on whole ones. */
html[data-dframe] [data-chrome-sidebar-toggle]:has(button :is([data-cds="Icon"], svg)) { position: relative; }
html[data-dframe] [data-chrome-sidebar-toggle] button :is([data-cds="Icon"], svg) { opacity: 0 !important; }
html[data-dframe] [data-chrome-sidebar-toggle]:has(button :is([data-cds="Icon"], svg))::before,
html[data-dframe] [data-chrome-sidebar-toggle]:has(button :is([data-cds="Icon"], svg))::after {
  content: "";
  position: absolute;
  z-index: 1;
  box-sizing: border-box;
  left: calc(50% - 8px);
  top: calc(50% - 7px);
  width: 16px;
  height: 14px;
  border: 1px solid light-dark(#1f1e1d, #faf9f5);
  border-radius: 3px;
  pointer-events: none;
}
html[data-dframe] [data-chrome-sidebar-toggle]:has(button :is([data-cds="Icon"], svg))::after { left: calc(50% - 3px); width: 0; border-width: 0 0 0 1px; border-radius: 0; }
html[data-dframe] [data-chrome-sidebar-toggle]:has(button:is(:disabled, [aria-disabled="true"]))::before,
html[data-dframe] [data-chrome-sidebar-toggle]:has(button:is(:disabled, [aria-disabled="true"]))::after { opacity: 0.4; }
/* The menu button, likewise. Three dots in a circle. */
html[data-dframe] :is([data-app-menu-trigger], [data-testid="topbar-windows-menu"]) { position: relative; }
html[data-dframe] :is([data-app-menu-trigger], [data-testid="topbar-windows-menu"]) [data-cds="Icon"] { position: static; color: transparent !important; }
html[data-dframe] :is([data-app-menu-trigger], [data-testid="topbar-windows-menu"]) [data-cds="Icon"] > * { opacity: 0 !important; }
html[data-dframe] :is([data-app-menu-trigger], [data-testid="topbar-windows-menu"]) [data-cds="Icon"]::before,
html[data-dframe] :is([data-app-menu-trigger], [data-testid="topbar-windows-menu"]) [data-cds="Icon"]::after {
  --wh-ink: light-dark(#1f1e1d, #faf9f5);
  content: "";
  position: absolute;
  box-sizing: border-box;
  left: calc(50% - 8px);
  top: calc(50% - 8px);
  width: 16px;
  height: 16px;
  border: 1px solid var(--wh-ink);
  border-radius: 50%;
  pointer-events: none;
}
html[data-dframe] :is([data-app-menu-trigger], [data-testid="topbar-windows-menu"]) [data-cds="Icon"]::after {
  left: calc(50% - 5px);
  top: calc(50% - 1px);
  width: 10px;
  height: 2px;
  border-width: 0 2px;
  border-radius: 0;
  background: linear-gradient(var(--wh-ink), var(--wh-ink)) center / 2px 100% no-repeat;
}
${s.empty ? `/* The app's title bar holds the sidebar's buttons, then the page's own title and
   buttons. Give the page's part a second row, below the empty one. With a side
   panel open, the app moves its tabs up into that same row. */
${strip} { --wh-row: 44px; }
/* The empty row only has to fit the buttons. The page's own row keeps its height. */
${strip}:not([data-popout] *) { --df-chrome-bar-height: ${low}px; }
/* The app gives the bar a height of its own, which would center the buttons lower
   on pages that put nothing in it. */
${strip}:not([data-popout] *) .dframe-chrome-bar { height: var(--df-chrome-bar-height) !important; }
/* A little air above the buttons, and above the title. */
${strip}:not([data-popout] *) .dframe-chrome-lead { translate: 0 2px; }
${strip}:not([data-popout] *, [data-collapsed]) .dframe-sidebar > .dframe-sidebar-body { padding-top: 8px; }
${strip} > main.dframe-content > .dframe-content-inner,
${strip} .dframe-chrome-bar > :not(.dframe-chrome-lead) { --df-chrome-bar-height: var(--wh-row); }
${strip}${paged} .dframe-chrome-bar {
  display: grid;
  grid-template: var(--df-chrome-bar-height) var(--wh-row) / minmax(0, 1fr);
  row-gap: 0;
  grid-auto-columns: max-content;
  align-items: center;
  height: calc(var(--df-chrome-bar-height) + var(--wh-row)) !important;
  padding-right: 0 !important;
}
${strip} { --wh-lead: calc(var(--df-sidebar-width, 0px) + var(--df-sidebar-left, 0px)); }
${strip}[data-collapsed] { --wh-lead: 0px; }
/* The switcher goes at the far end, beside the window buttons. It is no longer
   part of the sidebar there, so it stays when the sidebar is hidden. */
/* Chat/Code is a small switch after the back and forward arrows. The page script draws
   it; its knob carries a chat bubble or code brackets. It flips in a blink, since
   the title has a scene of its own to play. The app's own
   switcher lies over it unseen, both halves stacked, and the half that would switch
   takes the click. Until the drawing is in place, the app's own one shows. */
@keyframes wh-switch { from { --wh-switch: 0; } to { --wh-switch: 1; } }
${strip} [data-chrome-switcher]:not(:has(> [data-wh-switch])) { animation: wh-switch 1ms; }
${strip} [data-chrome-switcher] {
  position: relative !important; inset: auto !important; margin: 0 0 0 6px !important;
  opacity: 1 !important; visibility: visible !important; pointer-events: auto !important;
  app-region: no-drag;
}
${strip} [data-chrome-switcher]:has(> [data-wh-switch]) { width: 40px !important; min-width: 0 !important; height: 24px !important; border-radius: 12px; }
${strip} [data-chrome-switcher]:not(:has([role="radio"])) { display: none !important; }
/* Each part by itself: a wrapper without a box of its own cannot hide what it holds. */
${strip} [data-wh-switch] ~ *, ${strip} [data-wh-switch] ~ * *,
${strip} [data-wh-switch] ~ *::before, ${strip} [data-wh-switch] ~ *::after,
${strip} [data-wh-switch] ~ * *::before, ${strip} [data-wh-switch] ~ * *::after { opacity: 0 !important; transition: none !important; }
${strip} [data-wh-switch] ~ :has([role="radio"]), ${strip} [data-wh-switch] ~ * :has([role="radio"]) { position: static !important; overflow: visible !important; pointer-events: auto !important; }
${strip} [data-wh-switch] ~ [role="radio"], ${strip} [data-wh-switch] ~ * [role="radio"] {
  position: absolute !important; inset: 0 !important; width: auto !important; height: auto !important;
  min-width: 0 !important; margin: 0 !important; aspect-ratio: auto !important; cursor: default; app-region: no-drag;
}
${strip} [data-wh-switch] ~ [role="radio"][aria-checked="true"], ${strip} [data-wh-switch] ~ * [role="radio"][aria-checked="true"] { pointer-events: none !important; }
${strip} [data-wh-switch] ~ [role="radio"][aria-checked="false"], ${strip} [data-wh-switch] ~ * [role="radio"][aria-checked="false"] { z-index: 2 !important; pointer-events: auto !important; }
${strip} [data-chrome-switcher]:has(> [data-wh-switch]):has(:focus-visible) { outline: 2px solid light-dark(#c6613f, #d97757); outline-offset: 2px; }
[data-wh-switch] { display: none; }
${strip} [data-wh-switch] { display: block; position: absolute; inset: 0; width: 40px; height: 24px; pointer-events: none; }
/* Only the knob moves, which goes on while the page is busy. Its symbol swaps in one
   step: a change of shape would stop halfway. */
[data-wh-switch] i, [data-wh-switch] b { position: absolute; transition: transform 0.1s ease-out; will-change: transform; }
/* The knob is see-through, so the track has a hole that goes along under it. */
[data-wh-switch] > i:first-child { left: 2px; top: 7px; width: 36px; height: 10px; border-radius: 5px; overflow: hidden; }
[data-wh-switch] b { left: -41px; top: 0; width: 100px; height: 10px; background: radial-gradient(circle at 50% 50%, transparent 11px, light-dark(#1f1e1d4d, #faf9f533) 11.5px); }
[data-wh-switch] > i:last-child { left: 0; top: 1px; width: 22px; height: 22px; border-radius: 50%; background: light-dark(#faf9f59e, #faf9f547); box-shadow: inset 0 0 0 0.5px light-dark(#1f1e1d47, #00000059); }
[data-chrome-switcher]:hover > [data-wh-switch] > i:last-child { background: light-dark(#faf9f5d1, #faf9f561); }
[data-wh-switch] svg { position: absolute; left: 3.8px; top: 3.8px; width: 14.4px; height: 14.4px; overflow: visible; }
[data-wh-switch] path {
  d: path("M12 4C7.6 4 4 7.6 4 12C4 13.4 4.3 14.7 4.9 15.9M12 4C16.4 4 20 7.6 20 12C20 16.4 16.4 20 12 20M4.9 15.9C4.6 17.3 4.3 18.6 4 20C5.4 19.7 6.7 19.4 8.1 19.1C9.3 19.7 10.6 20 12 20");
  fill: none; stroke: light-dark(#1f1e1d, #faf9f5); stroke-width: 1.95px; stroke-linecap: round; stroke-linejoin: round;
}
@media (prefers-reduced-motion: reduce) { [data-wh-switch] * { transition: none !important; } }
[data-wh-switch="code"] :is(b, i:last-child) { transform: translateX(18px); }
[data-wh-switch="code"] path {
  d: path("M7.6 6.8C5.87 8.53 4.13 10.27 2.4 12C4.13 13.73 5.87 15.47 7.6 17.2M16.4 6.8C18.13 8.53 19.87 10.27 21.6 12C19.87 13.73 18.13 15.47 16.4 17.2M13.9 5C13.47 6.57 13.03 8.13 12.6 9.7C12.2 11.23 11.8 12.77 11.4 14.3C10.97 15.87 10.53 17.43 10.1 19");
}
${strip}${paged} .dframe-chrome-bar { --wh-rows: 2; }
@container style(--wh-rows: 2) { ${strip} .dframe-chrome-bar > * { grid-row: 2; } }
/* Claude ends the bar with a 12px spacer. At 4px, plus the gap before it, the last button
   sits 8px from the edge, in line with the buttons in a panel's header below. */
${strip}${paged} .dframe-chrome-bar > [data-chrome-end-slot] ~ .w-3 { width: 4px !important; }
${strip}${paged} .dframe-chrome-bar > .dframe-chrome-lead { grid-area: 1 / 1 / 2 / -1; justify-self: start; }
${strip}${paged} .dframe-chrome-bar > .dframe-chrome-title-slot {
  grid-column: 1;
  height: 100%;
  margin-inline-start: max(0px, var(--wh-wide, var(--wh-lead)) - var(--df-chrome-bar-pad-start, 12px));
}
@container style(--wh-rows: 2) { ${strip} .dframe-chrome-bar > .dframe-chrome-page-part > * { grid-row: 2; } }
${strip}${paged}:not([data-panes-to-top]) > main.dframe-content { --wh-inner: 0px; padding-top: calc(var(--df-chrome-bar-height) + var(--wh-row)) !important; }
/* Here the content starts at the panel's corner. With solid colors it would cover the curve. */
${strip}[data-panes-to-top] > main.dframe-content { --wh-inner: ${s.see ? '0px' : 'var(--wh-round)'}; padding-top: var(--df-chrome-bar-height) !important; }
/* Claude's room for the window buttons at the end of a panel's header goes while the
   header is a row below them, as a page script finds. Elsewhere it stays, so buttons
   such as Hide side panel never sit under the window's. Claude's own buttons that float
   at the end of the top bar, such as the panel toggle, keep their room either way. */
${strip} main [data-wh-clear-end] { --strip-end-reserve: var(--wh-end-keep, 0px) !important; }
` : `${floating} > main.dframe-content { --wh-top: 0px; --wh-round: 0px; }
`}${floating} > main.dframe-content::before {
  content: "";
  display: block;
  position: absolute;
  inset: var(--wh-top) 0 0 var(--wh-left);
  height: auto;
  border-radius: var(--wh-round) 0 0 0;
  background: color-mix(in srgb, var(--df-bg-page, var(--cds-surface-1)) ${s.chat}%, transparent);
  pointer-events: none;
}
${s.bare ? '' : `/* Unless No outlines is on, a thin line follows the panel's edge. */
${floating} > main.dframe-content::before { border: solid light-dark(#1f1e1d1f, #faf9f51f); border-width: 1px 0 0 1px; }
${floating}[data-collapsed] > main.dframe-content::before { border-left-width: 0; }
`}/* The sidebar and the title bar are one surface, which the sidebar lets through. */
@media not (forced-colors: active) {
${floating}:not([data-collapsed]):has(> main.dframe-content) .dframe-sidebar.dframe-sidebar { background: none !important; }
}
${s.see ? `/* That surface is the panel's own shadow: with no blur, it fills all that is around
   the panel and follows its round corner. */
@media not (forced-colors: active) {
${floating} > main.dframe-content { background: none !important; }
${floating} > main.dframe-content::before { box-shadow: 0 0 0 9999px var(--wh-strip); }
}
` : ''}${s.see ? `/* A page, such as Library, has its own opacity in place of the chat's. The panel paints it. */
${floating} > main.dframe-content${page}::before {
  background: color-mix(in srgb, var(--cds-page-bg, var(--cds-surface-1)) ${s.page}%, transparent);
}
${floating} > main.dframe-content.dframe-content.dframe-content${page} > .dframe-content-inner.dframe-content-inner.dframe-content-inner { background: transparent !important; }
` : ''}${floating} > main.dframe-content.dframe-content.dframe-content > .dframe-content-inner.dframe-content-inner {
  background: transparent !important;
  clip-path: inset(0 0 0 var(--wh-left) round var(--wh-inner) 0 0 0);
}
${floating} > main.dframe-content > .dframe-content-inner::before { display: none; }
/* No line where the sidebar ends, also when a theme brings its own glass. */
html[data-dframe] .dframe-root:not([data-collapsed], [data-experiment], [data-phone-layout]) .dframe-sidebar { border-color: transparent !important; border-image: none !important; }
` : ''}`;
  };
  const css = s => `
${toned(s)}
html[data-dframe], html[data-dframe] body, html[data-dframe] .dframe-root:not([data-engine-glass]) {
  background: transparent !important;
}
/* In the Code tab, one sheet covers the whole window, behind everything else.
   Claude clears the same one for its own see-through sidebar. */
html[data-dframe] [data-sim-native-ground]:not(.code-window [data-sim-native-ground]) {
  background-color: transparent !important;
}
/* The sidebar's color, set once for it and for the strip beside it, since
   Claude can give each of them its own idea of the same color. */
html[data-dframe] .dframe-root { --wh-tint: ${s.warm ? 'var(--wt-side)' : 'var(--cds-surface-sidebar, color-mix(in srgb, var(--cds-surface-0) 50%, var(--cds-surface-1)))'}; }
${s.warm ? '' : 'html[data-dframe][data-mode="dark"] .dframe-root { --wh-tint: var(--cds-surface-sidebar, color-mix(in srgb, var(--df-bg-page) 80%, black)); }'}
html[data-dframe] .dframe-root:not([data-collapsed], [data-engine-glass]) .dframe-sidebar {
  /* A gradient, like the strip's. Those get a fine grain that a plain color lacks. */
  --wh-side: color-mix(in srgb, var(--wh-tint) ${s.sidebar}%, transparent);
  background: linear-gradient(var(--wh-side), var(--wh-side)) !important;
}
/* The sidebar's body repeats its color, which would tint the glass twice. */
html[data-dframe] .dframe-root:not([data-collapsed], [data-engine-glass]) .dframe-sidebar > .dframe-sidebar-body,
html[data-dframe] .dframe-root:not([data-engine-glass]) .dframe-sidebar .dframe-nav-scroll {
  background: transparent !important;
}
/* "Edit sidebar" has a solid bar at the top, which rows scroll under. On glass, clear
   it and let it scroll with the rows. On a solid sidebar it stays put, in its color. */
html[data-dframe] .dframe-root:not([data-collapsed], [data-engine-glass]) .dframe-sidebar .df-sidebar-ground:has(> [data-testid="sidebar-edit-header"]) {
  ${s.sidebar < 100 ? 'background: transparent !important;\n  position: relative !important;\n  top: 0 !important;' : 'background: var(--wh-side) !important;'}
}
${s.sidebar < 100 ? `html[data-dframe] .dframe-root:not([data-collapsed], [data-engine-glass]) .dframe-sidebar .df-sidebar-ground:has(> [data-testid="sidebar-edit-header"])::after { display: none !important; }` : ''}
/* The main panel fills the whole window, behind the sidebar too. Clear it, tint
   its title bar strip, and paint the chat color only beside the sidebar, which
   the inner element's padding makes room for. */
html[data-dframe] .dframe-root:not([data-engine-glass]) > main.dframe-content {
  --wh-strip: color-mix(in srgb, var(--wh-tint) ${s.sidebar}%, transparent);
  background: linear-gradient(var(--wh-strip), var(--wh-strip)) right top /
    calc(100% - var(--df-sidebar-width, 0px)) var(--df-chrome-bar-height, 0px) no-repeat !important;
}
html[data-dframe] .dframe-root[data-collapsed]:not([data-engine-glass]) > main.dframe-content {
  background-size: 100% var(--df-chrome-bar-height, 0px) !important;
}
html[data-dframe] .dframe-root:not([data-engine-glass]) > main.dframe-content > .dframe-content-inner {
  background: color-mix(in srgb, var(--df-bg-page, var(--cds-surface-1)) ${s.chat}%, transparent) content-box !important;
}
/* A chat in its own window has one solid layer of its own over all that. Its title bar,
   44px high, gets the main window's title bar color, and the rest the chat's, with the corner
   beside the sidebar rounded like the main window's. */
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) [data-popout-ground] {
  --wh-ground-top: color-mix(in srgb, var(--wh-tint) ${s.sidebar}%, transparent);
  --wh-ground-rest: color-mix(in srgb, var(--df-bg-page, var(--cds-surface-1)) ${s.chat}%, transparent);
  background: none !important; position: relative; isolation: isolate; overflow: visible clip !important;
}
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) [data-popout-ground]::before {
  content: ""; position: absolute; inset: 44px 0 0; z-index: -1; pointer-events: none; border-radius: 14px 0 0 0;
  background: var(--wh-ground-rest); box-shadow: 0 0 0 9999px var(--wh-ground-top);
}
/* Claude keeps Windows from dragging the window by the whole corner with these buttons, and
   drags it with a script there, which starts with a jump. Only the buttons need that. */
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls ~ .dframe-content::after {
  top: calc(anchor(top) + 8px) !important; bottom: calc(anchor(bottom) + 9px) !important; left: calc(anchor(left) + ${s.mark ? 48 : 10}px) !important;
}
/* The button that hides the sidebar has the same crisp icon as the main window's. */
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls > button[aria-keyshortcuts="Control+b" i] > .cds-btn-content { position: relative; }
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls > button[aria-keyshortcuts="Control+b" i] > .cds-btn-content > [data-cds="Icon"] { opacity: 0 !important; }
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls > button[aria-keyshortcuts="Control+b" i] > .cds-btn-content::before,
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls > button[aria-keyshortcuts="Control+b" i] > .cds-btn-content::after {
  content: ""; position: absolute; box-sizing: border-box; left: calc(50% - 8px); top: calc(50% - 7px); width: 16px; height: 14px;
  border: 1px solid light-dark(#1f1e1d, #faf9f5); border-radius: 3px; pointer-events: none;
}
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls > button[aria-keyshortcuts="Control+b" i] > .cds-btn-content::after { left: calc(50% - 3px); width: 0; border-width: 0 0 0 1px; border-radius: 0; }
${s.mark ? `/* The logo, small and still, before the buttons at the top left. The title moves over for
   it when it stands beside those buttons, which is while the sidebar is hidden. */
html[data-dframe] .dframe-root[data-popout-window] > .code-window-controls::before {
  content: "" / ""; flex: none; width: 22px; height: 22px; margin-inline: 4px 12px; pointer-events: none;
  background: ${s.mascot ? 'linear-gradient(#141413, #141413) 4.3px 6.4px / 2px 2.2px no-repeat, linear-gradient(#141413, #141413) 15.7px 6.4px / 2px 2.2px no-repeat, ' : ''}#d97757;
  clip-path: ${s.mascot ? clawd : burst};
}
html[data-dframe] .dframe-root[data-popout-window]:has(> .code-window-controls[data-before-title]) .epitaxy-titlebar[data-top-left] > .cds-toolbar { margin-inline-start: 38px !important; }
` : ''}html[data-dframe] .dframe-root[data-popout-window]:has(> .code-window-controls[data-before-title]) [data-popout-ground]::before { border-radius: 0; }
/* The title bar and the sidebar are one surface, as in the main window: the shadow around the
   chat runs on under the sidebar, which lets it through. A hidden sidebar keeps its color. */
@media not (forced-colors: active) {
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) > main.dframe-content { overflow: visible clip !important; }
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]):has(> .code-window-controls:not([data-before-title])) > .code-window-sidebar .dframe-sidebar.dframe-sidebar { background: none !important; }
}
/* Claude's straight lines under the title bar and beside the sidebar would cut across the
   curve. Unless No outlines is on, one line along the chat's edge takes their place. */
${s.bare ? '' : `html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) [data-popout-ground]::before { border: solid light-dark(#1f1e1d1f, #faf9f51f); border-width: 1px 0 0 1px; }
html[data-dframe] .dframe-root[data-popout-window]:has(> .code-window-controls[data-before-title]) [data-popout-ground]::before { border-left-width: 0; }`}
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) .epitaxy-titlebar > .cds-toolbar-line::after,
/* In a window with a color, the title of a new session and a side panel's tabs have lines of their own. */
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) .code-window-title-tint ~ .dframe-content [data-row="0"] :is(.epitaxy-titlebar, [data-pane-corner-row])::after,
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) .code-window-title-tint ~ .dframe-content [data-row="0"] [data-pane-strip]::before,
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) .code-window-title-tint ~ .dframe-content .code-window-title-bar::after,
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) .code-window-sidebar .dframe-sidebar { border-color: transparent !important; }
/* You can give such a window a color. Claude tints only its title bar with it. On glass
   it tints the whole window: the color goes under the chat's own, which makes room for
   it, so the window lets through as much as before. */
${s.see && s.chat < 100 ? `html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]) > .code-window-title-tint {
  inset: 0 !important; height: auto !important; padding: 0 !important; border: 0 !important; z-index: -1 !important;
  opacity: ${(1 - (1 - s.chat / 100) / (1 - s.chat * 0.007)).toFixed(3)} !important;
}
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]):has(> .code-window-title-tint) .dframe-sidebar.dframe-sidebar {
  --wh-side: color-mix(in srgb, var(--wh-tint) ${Math.round(s.sidebar * 0.7)}%, transparent);
}
html[data-dframe] .dframe-root[data-popout-window]:not([data-engine-glass]):has(> .code-window-title-tint) [data-popout-ground] {
  --wh-ground-top: color-mix(in srgb, var(--wh-tint) ${Math.round(s.sidebar * 0.7)}%, transparent);
  --wh-ground-rest: color-mix(in srgb, var(--df-bg-page, var(--cds-surface-1)) ${Math.round(s.chat * 0.7)}%, transparent);
}` : ''}
${s.see ? code(s) : ''}
${style(s)}
@keyframes wh-greeted { from { --wh-greeted: 0; } to { --wh-greeted: 1; } }
/* A tooltip with a shortcut beside its words, such as the Chat switch's, wraps at 240px. */
html[data-dframe] [data-cds="Tooltip"] [role="tooltip"] { max-width: min(320px, var(--available-width, 100vw)) !important; }
/* The sidebar's list: no line under the title once it scrolls. Rows fade out at an edge
   that has more beyond it. The scroll position itself drives that, with no script. */
@property --wh-more-up { syntax: "<length>"; inherits: false; initial-value: 0px; }
@property --wh-more-down { syntax: "<length>"; inherits: false; initial-value: 0px; }
@keyframes wh-more-up { to { --wh-more-up: 28px; } }
@keyframes wh-more-down { from { --wh-more-down: 28px; } }
html[data-dframe] .dframe-sidebar .dframe-sidebar-body div.df-nav-scroll-box.df-nav-scroll-box[data-scrolled]::after,
html[data-dframe] .dframe-sidebar .dframe-sidebar-body div.df-nav-scroll-box[data-scrolled][data-header-pinned] > div.df-nav-pinned-header::after { border-color: transparent !important; }
@media not (forced-colors: active) {
html[data-dframe] .dframe-sidebar .dframe-nav-scroll {
  mask-image: linear-gradient(transparent, #000 var(--wh-more-up), #000 calc(100% - var(--wh-more-down)), transparent);
  animation: wh-more-up linear both, wh-more-down linear both;
  animation-timeline: scroll(self), scroll(self);
  animation-range: 0px 28px, calc(100% - 28px) 100%;
}
}
/* An empty mark that tells the page script when a greeting appears. */
[data-new-page-greeting-text]::before { content: ""; position: absolute; width: 0; height: 0; animation: wh-greeted 1ms; }
[data-new-page-greeting-text][data-wh-coffee]::after {
  content: "";
  display: inline-block;
  width: 0.9em;
  height: 0.9em;
  margin-inline-start: 0.26em;
  vertical-align: -0.1em;
  background: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'%3E%3Cpath d='M9 1.8c-.9 1.1.9 2.2 0 3.6M13 1.8c-.9 1.1.9 2.2 0 3.6' fill='none' stroke='%23b9ada0' stroke-width='1.2' stroke-linecap='round'/%3E%3Cellipse cx='11' cy='20.2' rx='9.5' ry='2.1' fill='%23e6ddd1' stroke='%23a3927f' stroke-width='.9'/%3E%3Cpath d='M16.6 10.4h1.3a2.7 2.7 0 0 1 0 5.4h-1.6' fill='none' stroke='%23a3927f' stroke-width='1.5'/%3E%3Cpath d='M4.6 8.6h12.8v5.4a5.4 5.4 0 0 1-5.4 5.4h-2a5.4 5.4 0 0 1-5.4-5.4z' fill='%23fbf8f3' stroke='%23a3927f' stroke-width='.9'/%3E%3Cellipse cx='11' cy='8.7' rx='6.4' ry='1.7' fill='%236b4226' stroke='%23a3927f' stroke-width='.9'/%3E%3Cellipse cx='9.6' cy='8.4' rx='2' ry='.45' fill='%23a26a43'/%3E%3C/svg%3E") center / contain no-repeat;
}
[data-new-page-greeting-text] {
  font-family: "anthropic-serif", var(--cds-font-voice) !important;
  font-weight: 400 !important;
  font-variation-settings: "wght" 400 !important;
  font-size: 1.15em !important;
  line-height: 1 !important;
  letter-spacing: -0.012em !important;
  font-optical-sizing: auto;
  font-kerning: normal;
  font-feature-settings: "kern" 1, "liga" 1;
  text-rendering: geometricPrecision;
}`;

  async function swap(c, text) {
    const state = pages.get(c);
    if (!state || state.text === text) return;
    const turn = ++state.turn, old = state.key;
    state.key = undefined;
    state.text = text;
    try {
      const key = await c.insertCSS(text);
      if (closed || turn !== state.turn) c.removeInsertedCSS(key).catch(() => {});
      else state.key = key;
      if (old) await c.removeInsertedCSS(old).catch(() => {});
    } catch {
      if (turn === state.turn) state.text = undefined;
    }
  }

  // Draws the Chat/Code switch inside the app's own switcher. The style asks for it
  // by an animation that plays wherever the drawing is missing.
  const flip = `(on => {
  globalThis.whFlip?.stop();
  if (!on) return;
  const make = (tag, marks, ...parts) => {
    const node = document.createElementNS('http://www.w3.org/2000/svg', tag);
    for (const [name, value] of Object.entries(marks)) node.setAttribute(name, value);
    node.append(...parts);
    return node;
  };
  const asked = event => { if (event.animationName === 'wh-switch') draw(event.target); };
  // Turns at the press. The app is slow to mark its own switch, being busy with the
  // other view, so what was asked for stands until the app agrees or lets it be.
  // Once it has turned, the app's switch can flick back and forth while the other view
  // loads: what it shows then is read again only once it has settled.
  let asking, waiting, calm = 0, again = 0;
  const follow = home => {
    const halves = [...home.querySelectorAll('[role="radio"]')], at = halves.findIndex(half => half.getAttribute('aria-checked') === 'true');
    if (at < 0) return;
    const now = at ? 'code' : 'chat';
    if (asking && asking !== now) return;
    const drawing = home.querySelector(':scope > [data-wh-switch]'), was = drawing?.getAttribute('data-wh-switch');
    const wait = calm - performance.now();
    if (!asking && was && was !== now && wait > 0) {
      clearTimeout(again);
      again = setTimeout(() => { if (home.isConnected) follow(home); }, wait + 30);
      return;
    }
    if (asking || (was && was !== now)) calm = performance.now() + 700;
    settle();
    drawing?.setAttribute('data-wh-switch', now);
  };
  const settle = () => { asking = undefined; clearTimeout(waiting); };
  const unsettle = () => { settle(); clearTimeout(again); calm = 0; };
  // Turns the drawing toward the view asked for, ahead of the app. Returns what undoes it.
  const turn = (home, drawing, to) => {
    asking = to;
    drawing.setAttribute('data-wh-switch', asking);
    // Clawd waits for the app to open the other view before he starts: begun at the
    // press, he would stall while the app is busy opening it. The quick slide starts here.
    globalThis.whSlide?.ahead(asking === 'code');
    const back = () => { settle(); globalThis.whSlide?.ahead(null); if (home.isConnected) follow(home); };
    waiting = setTimeout(back, 5000);
    return back;
  };
  const pressed = event => {
    const home = event.button === 0 && event.target.closest?.('[data-chrome-switcher]'), drawing = home && home.querySelector(':scope > [data-wh-switch]');
    if (!drawing || asking || event.target.closest('[data-disabled], [aria-disabled="true"]')) return;
    const back = turn(home, drawing, drawing.getAttribute('data-wh-switch') === 'code' ? 'chat' : 'code');
    addEventListener('pointerup', up => { if (!home.contains(up.target)) back(); }, { capture: true, once: true, signal: gone.signal });
  };
  // Stopping also drops a release still awaited from a press.
  const gone = new AbortController();
  document.addEventListener('pointerdown', pressed, true);
  // Ctrl+Alt+Right opens Code and Ctrl+Alt+Left Chat. The app only moves its switch once
  // the view has loaded; the drawing, the slide and the logo go at the key press instead.
  const keyed = event => {
    if (!event.ctrlKey || !event.altKey || event.shiftKey || event.metaKey || event.repeat || asking) return;
    const to = event.key === 'ArrowRight' ? 'code' : event.key === 'ArrowLeft' ? 'chat' : null;
    const home = to && document.querySelector('[data-chrome-switcher]'), drawing = home && home.querySelector(':scope > [data-wh-switch]');
    if (!drawing || drawing.getAttribute('data-wh-switch') === to || home.querySelector('[data-disabled], [aria-disabled="true"]')) return;
    turn(home, drawing, to);
  };
  document.addEventListener('keydown', keyed, true);
  const turns = new MutationObserver(records => { for (const home of new Set(records.map(r => r.target.closest('[data-chrome-switcher]')))) if (home) follow(home); });
  function draw(home) {
    if (home.querySelector(':scope > [data-wh-switch]')) return;
    const box = (tag, ...parts) => { const node = document.createElement(tag); node.append(...parts); return node; };
    const drawing = box('span', box('i', box('b')), box('i', make('svg', { viewBox: '0 0 24 24' }, make('path', {}))));
    drawing.setAttribute('data-wh-switch', '');
    drawing.setAttribute('aria-hidden', 'true');
    home.prepend(drawing);
    follow(home);
    turns.observe(home, { subtree: true, childList: true, attributeFilter: ['aria-checked'] });
  }
  document.addEventListener('animationstart', asked, true);
  for (const home of document.querySelectorAll('[data-chrome-switcher]')) draw(home);
  globalThis.whFlip = { stop() {
    document.removeEventListener('animationstart', asked, true);
    turns.disconnect();
    unsettle();
    document.removeEventListener('pointerdown', pressed, true);
    document.removeEventListener('keydown', keyed, true);
    gone.abort();
    for (const node of document.querySelectorAll('[data-wh-switch]')) node.remove();
    delete globalThis.whFlip;
  } };
})`;

  // While the sidebar's edge is dragged, Claude sets the width on the sidebar itself
  // and keeps it to itself until the end. Pass it on to the panel, in the same frame.
  const edge = `(on => {
  globalThis.whEdge?.stop();
  if (!on) return;
  let side, followers = [];
  const clear = () => { for (const node of followers) node.style.removeProperty('--wh-wide'); };
  const follow = () => {
    const wide = side.isConnected && side.style.width;
    if (!wide || !wide.endsWith('px')) return clear();
    for (const node of followers) node.style.setProperty('--wh-wide', 'calc(' + wide + ' + var(--df-sidebar-left, 0px))');
  };
  const moves = new MutationObserver(follow);
  const pressed = () => {
    moves.disconnect();
    clear();
    const root = document.querySelector('.dframe-root:not([data-collapsed])');
    side = root?.querySelector('.dframe-sidebar');
    if (!side) return;
    followers = [...root.querySelectorAll(':scope > main.dframe-content, .dframe-chrome-title-slot')];
    moves.observe(side, { attributeFilter: ['style'] });
  };
  document.addEventListener('pointerdown', pressed, true);
  globalThis.whEdge = { stop() {
    document.removeEventListener('pointerdown', pressed, true);
    moves.disconnect();
    clear();
    delete globalThis.whEdge;
  } };
})`;

  // A greeting about coffee gets a cup. Only the greeting is watched, from when it appears.
  const cup = `(on => {
  globalThis.whCup?.stop();
  if (!on) return;
  const looks = new MutationObserver(check);
  function check() {
    for (const node of document.querySelectorAll('[data-new-page-greeting-text]'))
      node.toggleAttribute('data-wh-coffee', /coffee/i.test(node.textContent));
  }
  function shown(event) {
    if (event.animationName !== 'wh-greeted') return;
    looks.observe(event.target, { childList: true, characterData: true, subtree: true });
    check();
  }
  document.addEventListener('animationstart', shown, true);
  for (const node of document.querySelectorAll('[data-new-page-greeting-text]'))
    looks.observe(node, { childList: true, characterData: true, subtree: true });
  check();
  globalThis.whCup = { stop() {
    document.removeEventListener('animationstart', shown, true);
    looks.disconnect();
    for (const node of document.querySelectorAll('[data-wh-coffee]')) node.removeAttribute('data-wh-coffee');
    delete globalThis.whCup;
  } };
})`;

  // Instead of Clawd's acts and the typing: "Code" slides out from under "Claude", or
  // back under it. A copy of the title shows while it moves, set in the title's own type.
  const slide = `(speed => {
  globalThis.whSlide?.stop();
  const root = document.documentElement;
  if (!speed || !document.body) return;
  root.setAttribute('data-wh-slides', '');
  // done ends the slide in progress. want is the view a press on the switch asked for,
  // while the app hasn't opened it yet: a finished slide stays up until it has.
  let done = null, want = null, lapse = 0, parked = false;
  const codeList = side => side.hasAttribute('data-code-list');
  function go(sidebar, coming) {
    done?.();
    const body = sidebar.querySelector(':scope > .dframe-sidebar-body'), frame = sidebar.closest('.dframe-root');
    if (!body || !frame || frame.hasAttribute('data-collapsed') || matchMedia('(prefers-reduced-motion: reduce)').matches) return false;
    const title = getComputedStyle(body, '::after');
    if (title.content === 'none') return false;
    const box = body.getBoundingClientRect(), own = getComputedStyle(body);
    const stage = document.createElement('div');
    stage.setAttribute('data-wh-slide', '');
    stage.setAttribute('aria-hidden', 'true');
    const name = document.createElement('span'), code = document.createElement('span');
    name.textContent = 'Claude';
    code.textContent = ' Code';
    stage.append(name, code);
    Object.assign(stage.style, { left: box.left + parseFloat(own.paddingLeft) + 'px', top: box.top + parseFloat(own.paddingTop) + 'px',
      fontFamily: title.fontFamily, fontSize: title.fontSize, fontWeight: title.fontWeight, fontStyle: title.fontStyle, lineHeight: title.lineHeight,
      fontFeatureSettings: title.fontFeatureSettings, fontVariationSettings: title.fontVariationSettings, letterSpacing: title.letterSpacing, color: title.color, padding: title.padding, visibility: 'hidden' });
    root.append(stage);
    // Only the part past the end of "Claude" shows, as if it were underneath.
    const far = code.offsetWidth;
    const hidden = { transform: 'translateX(' + -far + 'px)', clipPath: 'inset(-30% 0 -30% ' + far + 'px)' };
    const shown = { transform: 'translateX(0)', clipPath: 'inset(-30% 0 -30% 0)' };
    const [from, to] = coming ? [hidden, shown] : [shown, hidden];
    // Placed where it starts before it's drawn: an animation only takes over from its
    // first frame, and "Code" would flash in full until then.
    Object.assign(code.style, from);
    stage.style.visibility = '';
    root.setAttribute('data-wh-sliding', '');
    const motion = code.animate([from, to], { duration: 220 * 100 / speed, easing: coming ? 'cubic-bezier(0.2, 0, 0, 1)' : 'cubic-bezier(0.4, 0, 1, 1)', fill: 'forwards' });
    const finish = done = () => {
      if (done === finish) done = null;
      parked = false;
      motion.cancel();
      stage.remove();
      if (!done) root.removeAttribute('data-wh-sliding');
    };
    motion.onfinish = () => {
      Object.assign(code.style, to);
      if (want === null) finish();
      else parked = true;
    };
    return true;
  }
  const main = () => document.querySelector('.dframe-root:not([data-collapsed]) aside.dframe-sidebar');
  // The view the title and logo show. While it switches, the app can mark the sidebar
  // on and off more than once: the title follows the first change, and the rest settle
  // before it would move again.
  let shown = null, hold = 0, recheck = 0;
  const show = code => { shown = code; root.setAttribute('data-wh-ahead', code ? 'code' : 'chat'); };
  const sync = () => { const side = main(); if (side) show(codeList(side)); };
  sync();
  // Pressed: it slides at once, with the switch, and waits at the end for the app.
  function ahead(code) {
    clearTimeout(lapse);
    const side = main();
    if (code === null) {
      if (want === null) return;
      want = null;
      hold = 0;
      done?.();
      sync();
      return;
    }
    if (!side || shown === code) return;
    want = code;
    if (!go(side, code)) { want = null; return; }
    show(code);
    hold = performance.now() + 700;
    lapse = setTimeout(ahead, 6000, null);
  }
  function seen() {
    clearTimeout(recheck);
    const side = main();
    if (!side) return;
    const now = codeList(side);
    if (want !== null) {
      // Waiting for the app to open what was pressed for; anything else is it on its way.
      if (want !== now) return;
      want = null;
      clearTimeout(lapse);
      if (parked) done?.();
      return;
    }
    if (now === shown) return;
    const wait = hold - performance.now();
    if (wait > 0) { recheck = setTimeout(seen, wait + 30); return; }
    show(now);
    hold = performance.now() + 700;
    go(side, now);
  }
  const changed = new MutationObserver(seen);
  changed.observe(document.body, { subtree: true, attributeFilter: ['data-code-list'] });
  const cut = () => { want = null; hold = 0; clearTimeout(lapse); clearTimeout(recheck); done?.(); sync(); };
  addEventListener('resize', cut);
  globalThis.whSlide = { ahead, stop() {
    changed.disconnect();
    removeEventListener('resize', cut);
    cut();
    root.removeAttribute('data-wh-ahead');
    root.removeAttribute('data-wh-slides');
    delete globalThis.whSlide;
  } };
})`;

  // Claude keeps room at the end of a panel's header for the window's own buttons. With
  // the empty title bar the header usually sits a row lower, clear of them, and that room
  // would only be a gap. It's taken away only while the header is below the buttons.
  const ends = `(on => {
  globalThis.whEnds?.stop();
  if (!on || !document.body) return;
  const probe = document.createElement('div');
  probe.setAttribute('aria-hidden', 'true');
  probe.style.cssText = 'position:fixed;left:-99px;top:0;width:1px;visibility:hidden;pointer-events:none;height:env(titlebar-area-height, 0px)';
  document.documentElement.append(probe);
  const seen = new Set();
  let frame = 0;
  let slot = null, nudge = 0;
  const unnudge = () => { if (slot) slot.style.removeProperty('translate'); nudge = 0; };
  function check() {
    const line = probe.offsetHeight;
    // Buttons Claude floats at the end of the top bar, over a panel's header row. Claude
    // leaves room after them for the window buttons, which here sit on the row above,
    // so they move to 8px from the panel's end and the header keeps room for them.
    const end = document.querySelector('[data-chrome-end-slot]');
    if (end !== slot) { unnudge(); if (slot) sized.unobserve(slot); slot = end; if (slot) sized.observe(slot); }
    const raw = slot && slot.offsetWidth ? slot.getBoundingClientRect() : null;
    if (raw) raw.x -= nudge;
    let want = 0;
    const rows = [...document.querySelectorAll('main [style*="--strip-end-reserve"]')].map(n => {
      if (!seen.has(n)) { seen.add(n); sized.observe(n); }
      return [n, n.getBoundingClientRect()];
    });
    for (const [n, r] of rows) {
      const clear = line > 0 && r.top >= line - 1;
      const under = clear && raw && raw.top < r.top + 48 && raw.bottom > r.top && raw.left < r.right && raw.right > r.left;
      const shift = under ? Math.max(0, Math.round(r.right - 8 - raw.right)) : 0;
      if (under) want = Math.max(want, shift);
      n.toggleAttribute('data-wh-clear-end', clear);
      if (under) n.style.setProperty('--wh-end-keep', Math.ceil(r.right - (raw.left + shift) + 4) + 'px'); else n.style.removeProperty('--wh-end-keep');
    }
    if (slot && want !== nudge) { nudge = want; if (want) slot.style.translate = want + 'px 0'; else slot.style.removeProperty('translate'); }
    for (const n of seen) if (!n.isConnected) { seen.delete(n); sized.unobserve(n); }
  }
  // A panel can be built a moment after the top bar changes, so look again after that.
  let late = [];
  const soon = () => {
    cancelAnimationFrame(frame);
    frame = requestAnimationFrame(check);
    late.forEach(clearTimeout);
    late = [setTimeout(check, 250), setTimeout(check, 1000)];
  };
  const sized = new ResizeObserver(soon);
  const panes = new MutationObserver(soon);
  for (const root of document.querySelectorAll('.dframe-root')) panes.observe(root, { attributes: true });
  for (const bar of document.querySelectorAll('.dframe-chrome-bar')) panes.observe(bar, { childList: true, subtree: true });
  addEventListener('resize', soon);
  check();
  globalThis.whEnds = { stop() {
    cancelAnimationFrame(frame);
    late.forEach(clearTimeout);
    sized.disconnect();
    panes.disconnect();
    removeEventListener('resize', soon);
    for (const n of seen) { n.removeAttribute('data-wh-clear-end'); n.style.removeProperty('--wh-end-keep'); }
    unnudge();
    probe.remove();
    delete globalThis.whEnds;
  } };
})`;

  // Plan usage in the empty title bar: the share the sidebar's plan wheel shows, the limit
  // it names and when it resets. Read only from what Claude already shows on the page
  // (its plan wheel, a tooltip or its usage card while open), and only from words that
  // name a usage limit, so the conversation's context meter can't be mistaken for it. When the wheel's words
  // carry no figure, as just after a reset, the share is read from how full the wheel's
  // ring is drawn. No requests, no account data. With nothing read, nothing shows.
  const usage = `(on => {
  globalThis.whUsage?.stop();
  if (!on || !document.body) return;
  let percent = null, resets = null, day = null, dayAt = 0, period = null, scope = null, gone = 0, timer = 0, lazy = 0;
  // The last figure shown survives the script starting over, and pages without the wheel.
  const last = globalThis.whUsageLast ||= { p: null, period: null, resets: null, day: null, dayAt: 0, from: '' };
  if (last.from === 'words') ({ p: percent, period, scope = null, resets, day, dayAt } = last);
  const chip = document.createElement('div');
  chip.setAttribute('data-wh-usage', '');
  chip.setAttribute('role', 'button');
  chip.tabIndex = 0;
  chip.style.display = 'none';
  const root = document.documentElement;
  // Its tooltip looks and waits like Claude's own, in place of the system's plain one.
  const tip = document.createElement('div');
  tip.setAttribute('data-wh-usage-tip', '');
  tip.setAttribute('aria-hidden', 'true');
  root.append(chip, tip);
  let tipping = 0;
  function hint(now) {
    clearTimeout(tipping);
    tipping = setTimeout(() => {
      if (!tip.textContent || chip.style.display === 'none' || root.hasAttribute('data-wh-usage-open')) return;
      const r = chip.getBoundingClientRect(), wide = tip.offsetWidth;
      tip.style.top = Math.round(r.bottom + 5) + 'px';
      tip.style.left = Math.round(Math.max(8, Math.min(innerWidth - wide - 8, (r.left + r.right - wide) / 2))) + 'px';
      tip.setAttribute('data-shown', '');
    }, now ? 0 : 400);
  }
  const unhint = () => { clearTimeout(tipping); tip.removeAttribute('data-shown'); };
  chip.addEventListener('pointerenter', () => hint(false));
  chip.addEventListener('focus', () => { if (chip.matches(':focus-visible')) hint(true); });
  for (const over of ['pointerleave', 'pointerdown', 'blur', 'keydown']) chip.addEventListener(over, unhint);
  // Claude's own usage card belongs to the plan wheel in the sidebar. The chip opens and
  // closes it with the wheel's own toggle, and places it under the chip while it's open.
  // Claude can put its own buttons in the title bar, such as the side panel's. The chip
  // moves left of any it would cover, so all of each stays clickable.
  const controls = '.dframe-root :is(button, a[href], [role="button"], [role="tab"], input)';
  function avoid() {
    if (chip.style.display === 'none') return;
    chip.style.right = '';
    const b = chip.getBoundingClientRect(), wide = b.width;
    // Whether any of a control shows beside the chip. One scrolled out of sight, such as a
    // button far up the chat, still has a place on the page but is cut off by its scroller.
    const shows = ([n, r]) => {
      let top = r.top, bottom = r.bottom;
      for (let up = n.parentElement; up && up !== document.body; up = up.parentElement) {
        if (getComputedStyle(up).overflowY === 'visible') continue;
        const o = up.getBoundingClientRect();
        top = Math.max(top, o.top); bottom = Math.min(bottom, o.bottom);
        if (bottom <= b.top || top >= b.bottom || bottom <= top) return false;
      }
      return true;
    };
    // Positions first, which is cheap; how visible a control is only for those in the way.
    const near = [...document.querySelectorAll(controls)].map(n => [n, n.getBoundingClientRect()])
      .filter(([, r]) => r.width && r.bottom > b.top && r.top < b.bottom && r.left < b.right)
      .filter(([n]) => n.checkVisibility?.({ visibilityProperty: true }) !== false).filter(shows).map(([, r]) => r);
    let edge = b.right;
    for (let tries = near.length; tries > 0; tries--) {
      const hit = near.find(r => r.left < edge && r.right > edge - wide);
      if (!hit) break;
      edge = hit.left - 8;
    }
    if (edge !== b.right) chip.style.right = Math.round(innerWidth - edge) + 'px';
  }
  // The chip first steps aside from any of Claude's controls, then the card follows it.
  function place() { avoid(); card(); }
  // A panel can still be moving when it's announced, so look again once it has settled.
  let placing = 0, settled = 0;
  const replace = () => {
    cancelAnimationFrame(placing); placing = requestAnimationFrame(place);
    clearTimeout(settled); settled = setTimeout(place, 600);
  };
  const panes = new MutationObserver(replace);
  for (const frame of document.querySelectorAll('.dframe-root')) panes.observe(frame, { attributes: true });
  addEventListener('resize', replace);
  chip.addEventListener('pointerenter', place);
  const wheel = () => document.querySelector('.dframe-sidebar button:has([data-ring-arc])');
  // How full the wheel's ring is drawn: Claude draws the used share as the visible part
  // of the circle's dash, hiding the rest with its offset.
  function ring() {
    const arc = document.querySelector('.dframe-sidebar button [data-ring-arc]');
    if (!arc) return null;
    const c = getComputedStyle(arc), total = parseFloat(c.strokeDasharray), off = parseFloat(c.strokeDashoffset);
    if (!(total > 0) || !Number.isFinite(off)) return null;
    return Math.round(100 * Math.min(1, Math.max(0, 1 - off / total)));
  }
  let held = null, wasOpen = false, giveUp = 0;
  const watch = new MutationObserver(() => { if (!held?.matches('[data-popup-open]')) let_go(); });
  function let_go() { clearTimeout(giveUp); watch.disconnect(); held = null; root.removeAttribute('data-wh-usage-open'); }
  // Where the card goes: under the chip, as it is now.
  function card() {
    const r = chip.getBoundingClientRect();
    root.style.setProperty('--wh-usage-r', Math.round(r.right) + 'px');
    root.style.setProperty('--wh-usage-y', Math.round(r.bottom + 6) + 'px');
  }
  function toggle() {
    const b = wheel();
    if (!b) return;
    if (wasOpen || b.matches('[data-popup-open]')) { if (b.matches('[data-popup-open]')) b.click(); return; }
    place();
    root.setAttribute('data-wh-usage-open', '');
    held = b;
    watch.observe(b, { attributes: true, attributeFilter: ['data-popup-open'] });
    b.click();
    // The card may take a moment to open; only if it never does is the chip's hold dropped.
    clearTimeout(giveUp);
    giveUp = setTimeout(() => { if (held === b && !b.matches('[data-popup-open]')) let_go(); }, 600);
  }
  // A press outside the card may already close it, so a click then must not reopen it.
  const press = () => { wasOpen = !!wheel()?.matches('[data-popup-open]'); };
  const pick = () => { toggle(); wasOpen = false; };
  const key = e => { if (e.key === 'Enter' || e.key === ' ') { e.preventDefault(); press(); pick(); } };
  chip.addEventListener('pointerdown', press);
  chip.addEventListener('click', pick);
  chip.addEventListener('keydown', key);
  // A link in the card, such as See all, opens Settings but leaves the card open. Once
  // Claude has followed the link, the wheel's own toggle closes the card.
  const follow = e => {
    const link = e.target instanceof Element && e.target.closest('a[href], [role="link"]');
    const card = link && link.closest('[data-cds="Popover"]');
    if (!card || !card.querySelector('[role="meter"]')) return;
    const b = wheel();
    if (b?.matches('[data-popup-open]')) b.click();
  };
  addEventListener('click', follow);
  // What the wheel says, such as "32% of 5-hour limit, Resets at 10:40 PM" or "11% of
  // weekly limit, Resets Mon 9:00 AM": the share, which limit it is, and when it resets.
  // The chip mirrors the wheel, which shows one limit at a time, and names that limit
  // only when the wheel's words do.
  // Claude also words it as "Usage: Weekly · all models: 12%, Resets Fri 7:00 PM": the
  // limit, what it covers, then the share.
  const titled = /usage:\\s*([^:\\u00b7\\u2022,%]+?)\\s*(?:[\\u00b7\\u2022]\\s*([^:,%]+?)\\s*)?:\\s*(\\d{1,3})\\s?%/i;
  const figure = /(\\d{1,3})\\s?%\\s*(?:of\\s+)?(?:your\\s+|the\\s+)?([a-z0-9][\\w-]*(?:\\s[\\w-]+)??)\\s+(?:usage\\s+)?limit/i;
  const days = ['sun', 'mon', 'tue', 'wed', 'thu', 'fri', 'sat'], months = ['jan', 'feb', 'mar', 'apr', 'may', 'jun', 'jul', 'aug', 'sep', 'oct', 'nov', 'dec'];
  const longest = name => /5[-\\s]?h/i.test(name || '') ? 5.25 * 3600000 : 7.25 * 86400000;
  function when(text, name) {
    const now = Date.now(), at = new Date(now), max = longest(name);
    // "Resets in 2 days 4 hours", "in 3 hr 15 min".
    const rel = /resets?\\s+in\\s+((?:\\d+\\s*(?:d|days?|h|hrs?|hours?|m|mins?|minutes?)\\b[\\s,]*(?:and\\s+)?)+)/i.exec(text);
    if (rel) {
      let ms = 0;
      for (const [, n, u] of rel[1].matchAll(/(\\d+)\\s*([dhm])/gi)) ms += +n * (/d/i.test(u) ? 86400000 : /h/i.test(u) ? 3600000 : 60000);
      return ms && ms <= max ? { at: now + ms } : {};
    }
    // "Resets at 10:40 PM", "Resets tomorrow 9 AM", "Resets Tue 9:00", "Resets Jan 2", "Resets Tuesday".
    const m = /resets?\\s+(?:on\\s+)?(?:(today|tomorrow)\\b[\\s,]*|(sun|mon|tue|wed|thu|fri|sat)[a-z]*\\.?[\\s,]*)?(?:(jan|feb|mar|apr|may|jun|jul|aug|sep|oct|nov|dec)[a-z]*\\.?\\s+(\\d{1,2})(?:st|nd|rd|th)?[\\s,]*)?(?:at\\s+)?(?:(\\d{1,2}):(\\d{2})\\s*(?:([ap])\\.?m\\.?)?|(\\d{1,2})\\s*([ap])\\.?m\\.?)?/i.exec(text);
    if (!m || !(m[1] || m[2] || m[3] || m[5] || m[8])) return {};
    const timed = !!(m[5] || m[8]), back = timed ? 60000 : 86400000;
    if (m[3]) at.setMonth(months.indexOf(m[3].toLowerCase()), +m[4]);
    else if (m[1]) { if (/tom/i.test(m[1])) at.setDate(at.getDate() + 1); }
    else if (m[2]) at.setDate(at.getDate() + (days.indexOf(m[2].toLowerCase()) - at.getDay() + 7) % 7);
    if (timed) {
      const h = +(m[5] || m[8]), ap = m[7] || m[9];
      at.setHours(ap ? h % 12 + (/p/i.test(ap) ? 12 : 0) : h, +(m[6] || 0), 0, 0);
    } else at.setHours(0, 0, 0, 0);
    if (at.getTime() < now - back) {
      if (m[3]) at.setFullYear(at.getFullYear() + 1);
      else if (m[2]) at.setDate(at.getDate() + 7);
      else if (!m[1]) at.setDate(at.getDate() + 1);
    }
    // Further off than the limit itself lasts: a label from before a reset, which Claude
    // hasn't renewed yet. A plain clock time then means the last time it was that hour.
    if (at.getTime() - now > max + (timed ? 0 : 86400000)) {
      const past = at.getTime() - 86400000;
      return timed && !m[1] && !m[2] && !m[3] && now - past < max ? { past } : {};
    }
    return timed ? { at: at.getTime() } : { day: at.toLocaleDateString([], at.getTime() - now < 6 * 86400000 ? { weekday: 'long' } : { month: 'short', day: 'numeric' }), dayAt: at.getTime() };
  }
  function read(text) {
    if (!text) return false;
    const f = figure.exec(text), t = !f && titled.exec(text);
    if (!f && !t) return false;
    const name = (f ? f[2] : t[1]).trim(), covers = t && t[2] ? t[2].trim() : null;
    // Another limit than before: its reset is not the old one's.
    if (name.toLowerCase() !== (period || '').toLowerCase() || covers !== scope) { resets = null; day = null; dayAt = 0; }
    percent = Math.min(100, +(f ? f[1] : t[3]));
    period = name;
    scope = covers;
    const found = when(text, period);
    gone = found.past || 0;
    if (gone) { resets = null; day = null; dayAt = 0; }
    take(found);
    return true;
  }
  function take(r) {
    if (r.at) { resets = r.at; day = null; dayAt = 0; return true; }
    if (r.day) { resets = null; day = r.day; dayAt = r.dayAt; return true; }
    return false;
  }
  // Claude's open usage card: the row whose meter shows the same share as the wheel.
  function rows() {
    const out = [];
    for (const m of document.querySelectorAll('[data-cds="Popover"] [role="meter"]')) {
      if (+m.getAttribute('aria-valuenow') !== percent) continue;
      let row = m.parentElement;
      while (row && !/resets?\\b/i.test(row.textContent) && !row.matches('[data-cds="Popover"]')) row = row.parentElement;
      if (row && row.querySelectorAll('[role="meter"]').length === 1) out.push(row.textContent);
    }
    return out;
  }
  function scan() {
    // The wheel's own words first, then a tooltip showing them.
    const b = wheel(), own = [b?.getAttribute('aria-label'), b?.getAttribute('title')];
    const tips = [...document.querySelectorAll('[role="tooltip"]')].map(n => n.textContent);
    if (![...own, ...tips].some(read) && b) {
      percent = null; resets = null; day = null; dayAt = 0; gone = 0;
      period = (/\\b(5[-\\s]?hour|weekly|daily|monthly)\\b/i.exec(b.getAttribute('aria-label') || '') || [])[1] || null;
    }
    // The wheel's label may leave out the reset that its tooltip and card show. Take it
    // only from words about the same limit: naming it, or giving the same share, or the
    // card's row for that share.
    if (percent !== null && !resets && !day && !gone) {
      const same = t => t && /resets?/i.test(t) && ((period && t.toLowerCase().includes(period.toLowerCase())) || new RegExp('(^|\\\\D)' + percent + '\\\\s?%').test(t));
      [...own, ...tips].filter(same).some(t => take(when(t, period))) || rows().some(t => take(when(t, period)));
    }
    show();
  }
  const span = ms => {
    const m = Math.max(0, Math.round(ms / 60000)), d = Math.floor(m / 1440), h = Math.floor(m % 1440 / 60);
    return d ? d + 'd ' + h + 'h' : h ? h + 'h ' + (m % 60) + 'm' : m + 'm';
  };
  const named = p => p ? p.charAt(0).toUpperCase() + p.slice(1) : 'Usage';
  // Within a day: how long until it resets. Further off: the day, as Claude's card says.
  const due = at => at - Date.now() < 86400000 ? 'Resets in ' + span(at - Date.now()) : 'Resets ' + new Date(at).toLocaleDateString([], at - Date.now() < 6 * 86400000 ? { weekday: 'long' } : { month: 'short', day: 'numeric' });
  function show() {
    const now = Date.now();
    if (resets && now > resets) { gone = resets; percent = null; resets = null; }
    if (dayAt && now > dayAt + 86400000) { percent = null; day = null; dayAt = 0; }
    const drawn = ring();
    if (percent !== null) Object.assign(last, { p: percent, period, scope, resets, day, dayAt, from: 'words', drawn });
    else if (drawn !== null) Object.assign(last, { p: drawn, period, scope: null, resets: null, day: null, dayAt: 0, from: 'ring', drawn });
    else if ((last.resets && now > last.resets) || (last.dayAt && now > last.dayAt + 86400000)) Object.assign(last, { p: null, period: null, resets: null, day: null, dayAt: 0, from: '' });
    if (last.p === null) { chip.style.display = 'none'; unhint(); return; }
    const until = last.resets && last.resets > now ? last.resets : null;
    const covers = last.scope && !/^all\\b/i.test(last.scope) ? ' \u00b7 ' + last.scope : '';
    const limit = named(last.period) + (last.scope ? ' \u00b7 ' + last.scope : '') + ' limit';
    const used = Math.min(100, Math.max(0, Number(last.p) || 0));
    chip.style.setProperty('--wh-level', used <= 30 ? '#3f9a5c' : used <= 75 ? 'color-mix(in oklch, #d4a72c ' + ((used - 30) / 0.45).toFixed(1) + '%, #3f9a5c)' : 'color-mix(in oklch, #d1453b ' + ((used - 75) / 0.25).toFixed(1) + '%, #d4a72c)');
    chip.textContent = 'Usage ' + last.p + '%' + (last.period ? ' (' + last.period.toLowerCase() + covers + ')' : '') + (until ? ' \\u00b7 ' + due(until) : last.day ? ' \\u00b7 Resets ' + last.day : '');
    tip.textContent = until ? limit + ' \\u00b7 Resets ' + new Date(until).toLocaleString([], until - now > 86400000 ? { weekday: 'short', hour: 'numeric', minute: '2-digit' } : { hour: 'numeric', minute: '2-digit' }) : last.period ? limit + (last.day ? ' \\u00b7 Resets ' + last.day : '') : '';
    // The limit has reset, but Claude still shows the share from before it. That number is
    // no longer true, so the chip says when it reset until Claude shows a new one.
    if (gone) {
      chip.style.setProperty('--wh-level', '#3f9a5c');
      chip.textContent = 'Usage reset at ' + new Date(gone).toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' });
      tip.textContent = "Claude hasn't shown new usage yet";
    }
    chip.setAttribute('aria-label', chip.textContent + (tip.textContent ? '. ' + tip.textContent : ''));
    chip.style.display = '';
    place();
  }
  // Tooltips and menus open in their own layers at the end of the page: a look follows
  // shortly after one comes, and every 30 seconds otherwise.
  const soon = () => { clearTimeout(lazy); lazy = setTimeout(scan, 300); };
  const layers = new MutationObserver(soon);
  layers.observe(document.body, { childList: true });
  timer = setInterval(scan, 30000);
  scan();
  globalThis.whUsage = { stop() {
    clearInterval(timer); clearTimeout(lazy); clearTimeout(settled);
    layers.disconnect();
    panes.disconnect();
    cancelAnimationFrame(placing);
    removeEventListener('resize', replace);
    removeEventListener('click', follow);
    let_go();
    clearTimeout(tipping);
    chip.remove();
    tip.remove();
    root.style.removeProperty('--wh-usage-r');
    root.style.removeProperty('--wh-usage-y');
    delete globalThis.whUsage;
  } };
})`;

  // Marks for Code's sidebar by project: a color and an initial for each project, and each
  // chat's state, read from the dot Claude already draws for it. A project's color comes
  // from its name, and moves on to the next free one when another project has it.
  // Marks are set in the same step as the change, before anything is drawn.
  const projects = `(on => {
  globalThis.whProjects?.stop();
  if (!on || !document.body) return;
  const colors = 8, given = globalThis.whProjectHues ||= new Map(), seen = globalThis.whProjectSeen ||= new Set(), news = globalThis.whProjectNews ||= new Map();
  let work = new Map(), asked = null, last = -Infinity, wait = 0;
  const set = (node, name, value) => { if (node.getAttribute(name) !== value) value === null ? node.removeAttribute(name) : node.setAttribute(name, value); };
  const hueOf = key => {
    if (given.has(key)) return given.get(key);
    let hash = 0;
    for (const ch of key) hash = (hash * 31 + ch.codePointAt(0)) >>> 0;
    const taken = new Set(given.values());
    let hue = hash % colors;
    for (let i = 0; i < colors && taken.has(hue); i++) hue = (hue + 1) % colors;
    given.set(key, hue);
    return hue;
  };
  function mark() {
    for (const group of document.querySelectorAll('.dframe-sidebar [data-group-section^="project-"]')) {
      const key = group.getAttribute('data-group-section');
      const name = group.querySelector('[data-group-name]')?.textContent.trim();
      if (!name) continue;
      set(group, 'data-wh-hue', String(hueOf(key)));
      const letter = (/[\\p{L}\\p{N}]/u.exec(name)?.[0] || '\u2022').toUpperCase();
      if (group.getAttribute('data-wh-letter') !== letter) { group.setAttribute('data-wh-letter', letter); group.style.setProperty('--wh-letter', '"' + letter + '"'); }
    }
    for (const row of document.querySelectorAll('.dframe-sidebar li.sb-row')) {
      const dot = row.querySelector('[data-row-decoration] [data-cds="Pulse"]'), paint = dot?.getAttribute('style') || '';
      const failed = /danger|error|negative/.test(paint);
      const drawn = failed ? 'failed' : paint.includes('--cds-fill-warning') ? 'waiting' : paint.includes('--cds-fill-accent') ? 'unread' : /background(-color)?:\\s*var\\(--cds-text-secondary/.test(paint) ? 'working' : null;
      // Claude draws one mark a row, so a chat that starts working again loses the news you
      // haven't seen. That is kept here until the chat is opened. A failed chat keeps its red
      // dot after that too, but isn't bold any more.
      const key = row.closest('[data-row-key]')?.getAttribute('data-row-key'), open = row.hasAttribute('data-selected');
      // Without a key there is nothing to keep it under.
      if (!key || open || !drawn || drawn === 'waiting') news.delete(key);
      else if (drawn !== 'working' && !(drawn === 'failed' && seen.has(key))) news.set(key, drawn);
      if (!key || drawn !== 'failed') seen.delete(key);
      else if (open) seen.add(key);
      // Without word on what a chat is doing, it is simply working, as Claude shows it.
      const [behind, idle] = drawn === 'working' || drawn === 'waiting' ? work.get(key) || [] : (work.delete(key), []);
      // While a chat waits for you, whatever still goes on is in the background.
      const agents = behind === 1 && (drawn === 'waiting' || (drawn === 'working' && idle === 1));
      const state = drawn === 'working' ? news.get(key) || null : drawn;
      set(row, 'data-wh-working', agents ? 'agents' : drawn === 'working' ? '' : null);
      set(row, 'data-wh-state', state);
      set(row, 'data-wh-new', state === 'waiting' || state === 'unread' || (state === 'failed' && !seen.has(key)) ? '' : null);
    }
    ask();
  }
  // The mod's main part waits here to be told when to look at what working chats are doing:
  // every two seconds while one is, and never otherwise.
  function ask() {
    clearTimeout(wait);
    if (!asked || document.hidden || !host?.querySelector('li.sb-row:is([data-wh-working], [data-wh-state="waiting"])')) return;
    const left = last + 2000 - performance.now();
    if (left > 0) return void (wait = setTimeout(ask, left));
    const go = asked;
    asked = null; last = performance.now();
    go(true);
  }
  // Only the sidebar is watched, and only for rows and dots coming, going or changing color,
  // and for projects being renamed.
  let host = null;
  const rows = new MutationObserver(records => {
    if (records.some(r => r.type === 'characterData' ? r.target.parentElement?.closest('[data-group-name]') : r.type === 'childList' || r.target.matches('[data-cds="Pulse"], li.sb-row, [data-row-decoration] *'))) mark();
  });
  function find() {
    const found = document.querySelector('.dframe-sidebar');
    if (found === host) return void (asked && !document.hidden && ask());
    host = found;
    rows.disconnect();
    if (host) { rows.observe(host, { subtree: true, childList: true, characterData: true, attributes: true, attributeFilter: ['style', 'aria-label', 'data-selected'] }); mark(); }
  }
  const timer = setInterval(find, 1000);
  find();
  const due = () => new Promise(done => { asked?.(false); asked = done; ask(); });
  // With agents still running, Claude goes on drawing a chat as working after its reply ends,
  // and never as unread. So a reply that ends in a chat that isn't open is noticed here.
  const told = list => {
    const now = new Map(list.map(([key, ...rest]) => [key, rest]));
    for (const row of document.querySelectorAll('.dframe-sidebar li.sb-row[data-wh-working]:not([data-selected])')) {
      const key = row.closest('[data-row-key]')?.getAttribute('data-row-key'), is = now.get(key);
      if (work.get(key)?.[1] === 0 && is?.[0] === 1 && is[1] === 1 && !news.has(key)) news.set(key, 'unread');
    }
    work = now;
    mark();
  };
  globalThis.whProjects = { due, told, stop() {
    clearInterval(timer); clearTimeout(wait);
    asked?.(false); asked = null;
    rows.disconnect();
    for (const node of document.querySelectorAll('[data-wh-letter], [data-wh-state], [data-wh-working]')) {
      for (const name of ['data-wh-hue', 'data-wh-letter', 'data-wh-state', 'data-wh-working', 'data-wh-new']) node.removeAttribute(name);
      node.style.removeProperty('--wh-letter');
    }
    delete globalThis.whProjects;
  } };
})`;

  // Dialogs such as Settings, and the question card that takes the message box's place.
  // Claude paints them with layers whose names change, so instead of guessing names,
  // this finds the layers that actually paint each one solid: those that cover nearly
  // all of it. The outermost gets warm paper, see-through or solid as set, the rest are
  // cleared, and smaller sections inside keep their own look. It runs for solid dialogs
  // too, or sections only it finds would stay Claude's cool white. Permission and approval prompts are
  // never touched. It looks again only when the page adds or removes a dialog, and every
  // couple of seconds when idle for a question card.
  const veil = `(levels => {
  globalThis.whVeil?.stop();
  if (!levels) return;
  const [dialogLevel, cardLevel] = levels;
  const keep = '[data-approval-prompt], [data-approval-card-root]';
  const asks = '[data-cds="AskUserQuestion"], [data-ask-user-question]';
  const dialogs = '.cds-dialog-card:not([data-cds-mobile-sheet]), [role="dialog"], [role="alertdialog"]';
  const controls = 'button, input, textarea, select, [role="switch"], [role="radio"], [role="checkbox"], [role="tab"], [role="menuitem"]';
  let timer = 0, idle = 0, soon = 0;
  const marked = new Map();
  let first = new WeakMap();
  function alpha(color) {
    let m = /rgba?\\(([^)]*)\\)/.exec(color);
    if (m) { const parts = m[1].split(/[\\s,\\/]+/).filter(Boolean); return parts.length > 3 ? parseFloat(parts[3]) : 1; }
    m = /\\/\\s*([\\d.]+%?)\\s*\\)\\s*$/.exec(color);
    if (m) return m[1].endsWith('%') ? parseFloat(m[1]) / 100 : parseFloat(m[1]);
    return color === 'transparent' ? 0 : 1;
  }
  // A layer's own color, as Claude paints it: once marked, what it had before.
  const colorOf = node => first.get(node) ?? getComputedStyle(node).backgroundColor;
  const painted = node => node instanceof HTMLElement && alpha(colorOf(node)) > 0.5;
  const area = b => b.width * b.height;
  function channels(color) {
    let m = /rgba?\\(([^)]*)\\)/.exec(color);
    if (m) { const p = m[1].split(/[\\s,\\/]+/).filter(Boolean).map(parseFloat); return [p[0], p[1], p[2], p.length > 3 ? p[3] : 1]; }
    m = /color\\(srgb\\s+([\\d.]+)\\s+([\\d.]+)\\s+([\\d.]+)(?:\\s*\\/\\s*([\\d.]+))?\\)/.exec(color);
    if (m) return [m[1] * 255, m[2] * 255, m[3] * 255, m[4] === undefined ? 1 : +m[4]];
    return null;
  }
  const luma = color => { const c = channels(color); return c ? (0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2]) / 255 : 0; };
  // A surface color: solid, nearly without hue, and near white in light mode or near
  // charcoal in dark mode. Clay buttons, warnings and badges are not.
  function neutral(color, dark) {
    const c = channels(color);
    if (!c || c[3] < 0.5) return false;
    const high = Math.max(c[0], c[1], c[2]), low = Math.min(c[0], c[1], c[2]);
    if (high - low > 24) return false;
    const light = (0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2]) / 255;
    return dark ? light < 0.26 : light > 0.9;
  }
  function dress(root, kind, want) {
    if (root.closest(keep)) return;
    const box = root.getBoundingClientRect();
    // A dialog that is mostly an approval prompt, or mostly a card dressed on its own,
    // stays as it is. One that only holds a small one, such as a setting inside
    // Settings, is dressed; the prompt itself and all inside it are still left alone.
    const most = selector => [...root.querySelectorAll(selector)].some(n => area(n.getBoundingClientRect()) >= area(box) * 0.5);
    if (most(keep)) return;
    if (kind === 'dialog' && !root.matches('.cds-dialog-card') && most('.cds-dialog-card')) return;
    if (box.width < 120 || box.height < 60) return;
    if (kind === 'dialog' && !root.matches('.cds-dialog-card') && area(box) < innerWidth * innerHeight * 0.15) return;
    const layers = [];
    for (let up = root.parentElement, i = 0; up && i < 3 && up !== document.body; up = up.parentElement, i++) {
      const b = up.getBoundingClientRect();
      if (Math.abs(b.left - box.left) > 6 || Math.abs(b.right - box.right) > 6 || Math.abs(b.top - box.top) > 6 || Math.abs(b.bottom - box.bottom) > 6) break;
      if (painted(up)) layers.push(up);
    }
    if (painted(root)) layers.push(root);
    // Inside, one rule for every part, whatever Claude calls it, so a new section or
    // row is covered too: a part painted in a solid neutral color, the near-white or
    // charcoal of a surface, either covers most of the dialog and is cleared, or is a
    // sizable section and gets a faint tint, so groups stay distinct. Colored parts,
    // controls, small parts such as badges, and parts that stay pinned while content
    // scrolls under them keep their own look.
    const dark = luma(getComputedStyle(root).color) > 0.5;
    const tints = [], pins = [];
    const stack = [...root.children].reverse();
    for (let seen = 0; stack.length && seen < 1500; seen++) {
      const node = stack.pop();
      if (!(node instanceof HTMLElement) || node.matches(keep) || node.matches(controls)) continue;
      stack.push(...[...node.children].reverse());
      const color = colorOf(node);
      if (!neutral(color, dark)) continue;
      const look = getComputedStyle(node);
      const b = node.getBoundingClientRect();
      // A bar that stays put while content scrolls under it, such as a form's title
      // row: truly blurred glass, so what passes under it can't be read through it.
      // One fixed to the window isn't tied to what scrolls, so it keeps Claude's solid color.
      if (look.position === 'sticky' || look.position === 'fixed') {
        if (look.position === 'sticky' && b.width >= box.width * 0.6 && b.height >= 24 && b.height <= 160) pins.push(node);
        continue;
      }
      if (area(b) >= area(box) * 0.5) layers.push(node);
      else if (b.width >= box.width * 0.4 && b.height >= 32) tints.push(node);
      else if (b.width >= box.width * 0.9 && b.height >= 24 && Math.abs(b.top - box.top) <= 8) layers.push(node);
      // A column down one side, such as Settings' list of sections, is part of the
      // dialog's surface too, however narrow.
      else if (b.height >= box.height * 0.6 && b.width >= 120 && (Math.abs(b.left - box.left) <= 8 || Math.abs(b.right - box.right) <= 8)) layers.push(node);
    }
    // A square strip that only holds a rounded box, such as the one around a message box,
    // would show as a second box behind it.
    for (const node of [...tints]) {
      const look = getComputedStyle(node);
      if (look.borderRadius !== '0px' || parseFloat(look.borderTopWidth) || parseFloat(look.borderBottomWidth)) continue;
      const size = area(node.getBoundingClientRect());
      if (!tints.some(n => n !== node && node.contains(n) && parseFloat(getComputedStyle(n).borderTopLeftRadius) > 0 && area(n.getBoundingClientRect()) > size * 0.6)) continue;
      tints.splice(tints.indexOf(node), 1);
      layers.push(node);
    }
    if (!layers.length && !tints.length && !pins.length) return;
    const top = layers.includes(root) ? root : layers[0];
    for (const node of layers) if (!want.has(node)) want.set(node, [node === top ? 'data-wh-sheet' : 'data-wh-clear', kind]);
    for (const node of tints) if (!want.has(node)) want.set(node, ['data-wh-tint', kind]);
    for (const node of pins) if (!want.has(node)) want.set(node, ['data-wh-pin', kind]);
  }
  const looks = new MutationObserver(at_once);
  // Once stopped, a look already on its way does nothing.
  let frame = 0, stopped = false;
  function scan() {
    if (stopped) return;
    scanned = performance.now();
    const want = new Map(), roots = [];
    for (const root of document.querySelectorAll(dialogs)) if (root.checkVisibility()) roots.push([root, 'dialog']);
    if (cardLevel < 100) for (const root of document.querySelectorAll(asks)) if (root.checkVisibility()) roots.push([root, 'ask']);
    for (const [root, kind] of roots) dress(root, kind, want);
    // Marks change only where they need to, so nothing flickers.
    const names = ['data-wh-sheet', 'data-wh-clear', 'data-wh-tint', 'data-wh-pin'];
    for (const [node] of marked) if (!want.has(node)) { for (const n of names) node.removeAttribute(n); marked.delete(node); }
    for (const [node, [name, kind]] of want) {
      if (!first.has(node)) first.set(node, getComputedStyle(node).backgroundColor);
      if (node.getAttribute(name) !== kind) { for (const n of names) if (n !== name) node.removeAttribute(n); node.setAttribute(name, kind); }
      marked.set(node, name);
    }
    looks.disconnect();
    for (const [root] of roots) looks.observe(root, { childList: true, subtree: true });
  }
  function later() { if (stopped) return; clearTimeout(soon); soon = setTimeout(() => { frame = requestAnimationFrame(scan); }, 120); }
  // Each part's own color is read once. Another theme has other colors, so they are read
  // anew, and again once they have finished fading over.
  let themed = 0;
  function forget() {
    for (const [node] of marked) for (const n of ['data-wh-sheet', 'data-wh-clear', 'data-wh-tint', 'data-wh-pin']) node.removeAttribute(n);
    marked.clear();
    first = new WeakMap();
    scan();
  }
  function recolor() { if (stopped) return; forget(); clearTimeout(themed); themed = setTimeout(() => { if (!stopped) forget(); }, 400); }
  const themes = new MutationObserver(recolor), shade = matchMedia('(prefers-color-scheme: dark)');
  themes.observe(document.documentElement, { attributes: true, attributeFilter: ['class', 'data-mode', 'data-theme'] });
  shade.addEventListener('change', recolor);
  // A dialog shows its solid panels until they are cleared, so what changes in one is looked
  // at before it is drawn. Many changes in a row wait for the last one, as before.
  let scanned = -1000;
  function at_once() { if (performance.now() - scanned > 100) scan(); later(); }
  // Claude keeps some dialogs ready and hidden, such as Settings, and only then shows them.
  const shows = new MutationObserver(records => {
    if (records.some(r => r.type === 'attributes' ? r.target.matches(dialogs) : r.addedNodes.length && r.target.isConnected &&
        [...r.addedNodes].some(n => n instanceof Element && (n.matches(dialogs) || n.querySelector(dialogs))))) at_once();
  });
  const inside = host => shows.observe(host, { subtree: true, childList: true, attributes: true, attributeFilter: ['data-open', 'data-closed', 'hidden', 'style'] });
  const portals = new MutationObserver(records => {
    for (const r of records) for (const n of r.addedNodes) if (n instanceof HTMLElement && n.matches('[data-base-ui-portal], [data-radix-portal], [data-portal]')) inside(n);
    later();
  });
  portals.observe(document.body, { childList: true });
  for (const host of document.querySelectorAll('body > [data-base-ui-portal], body > [data-radix-portal], body > [data-portal], #portal-root')) { portals.observe(host, { childList: true }); inside(host); }
  function tick() {
    idle = requestIdleCallback(() => {
      if (document.querySelector(asks)) scan();
      timer = setTimeout(tick, 2000);
    }, { timeout: 1000 });
  }
  const ended = event => { if (event.target instanceof Element && event.target.matches?.(dialogs)) later(); };
  document.addEventListener('transitionend', ended, true);
  later();
  tick();
  globalThis.whVeil = { stop() {
    stopped = true;
    clearTimeout(timer); clearTimeout(soon); cancelIdleCallback(idle); cancelAnimationFrame(frame);
    portals.disconnect(); looks.disconnect(); shows.disconnect(); themes.disconnect();
    clearTimeout(themed); shade.removeEventListener('change', recolor);
    document.removeEventListener('transitionend', ended, true);
    for (const node of document.querySelectorAll('[data-wh-sheet], [data-wh-clear], [data-wh-tint], [data-wh-pin]')) for (const n of ['data-wh-sheet', 'data-wh-clear', 'data-wh-tint', 'data-wh-pin']) node.removeAttribute(n);
    delete globalThis.whVeil;
  } };
})`;

  // The script runs in a world of its own, out of reach of the page's code.
  function script(c, glass, bar, title, empty, panel, cups, glassy = '0', meter = 0, slides = 0, groups = 0) {
    const state = pages.get(c);
    const mode = [glass, bar, title, empty, panel, cups, glassy, meter, slides, groups].join('/');
    if (!state || state.mode === mode) return;
    state.mode = mode;
    // Each stands alone: if a change in Claude trips one up, the others still run.
    // Only the scripts whose own setting changed start over, so the others' marks stay
    // put. A new page has none yet, and gets them all.
    const parts = [
      [under, glass], [bars, bar], [scene, title], [flip, empty], [ends, empty], [edge, panel],
      [cup, cups], [veil, glassy], [usage, meter], [slide, slides], [projects, groups],
    ];
    const was = state.args || [], now = parts.map(([, arg]) => String(arg));
    state.args = now;
    const code = parts.filter((_, i) => was[i] !== now[i]).map(([body, arg]) => `try { ${body}(${arg}); } catch {}`).join('\n');
    if (code) c.executeJavaScriptInIsolatedWorld(1907, [{ code }]).catch(() => {});
    if (groups && was[10] !== now[10]) follow(c, state);
  }

  // Claude draws a chat that is replying and one with only agents left the same. The data
  // behind each row tells them apart, but only the page's own world can see it. This reads
  // three plain values a row there and changes nothing. If Claude's data ever looks different,
  // it finds nothing, and those chats show as working, as Claude has them.
  const facts = `(() => {
  const found = [];
  try {
    const own = (o, k) => o && typeof o === 'object' ? Object.getOwnPropertyDescriptor(o, k)?.value : undefined;
    for (const row of document.querySelectorAll('.dframe-sidebar li.sb-row')) {
      if (!row.querySelector('[data-row-decoration] [data-cds="Pulse"]')) continue;
      const key = row.closest('[data-row-key]')?.getAttribute('data-row-key');
      const name = key && Object.keys(row).find(k => k.startsWith('__reactFiber$'));
      let at = name && own(row, name), session = null, replying = null;
      for (let i = 0; at && i < 40 && !(session && replying !== null); i++, at = own(at, 'return')) {
        const props = own(at, 'memoizedProps');
        if (!props || typeof props !== 'object') continue;
        const data = own(props, 'sessionData'), id = own(data, 'id');
        if (!session && typeof id === 'string' && id && key.endsWith(id)) session = data;
        // Claude's own summary of the row says whether it is replying. The session's status
        // alone can still read idle early in a turn.
        for (const prop of Object.keys(props)) {
          const sum = own(props, prop), says = own(sum, 'isResponding'), of = own(own(sum, 'ref'), 'id');
          if (typeof says === 'boolean' && typeof of === 'string' && of && key.endsWith(of)) replying = says;
        }
      }
      const work = own(session, 'hasBackgroundWork'), status = own(session, 'sessionStatus');
      if (typeof work !== 'boolean' || typeof status !== 'string' || replying === null) continue;
      found.push([key, work ? 1 : 0, status === 'idle' && !replying ? 1 : 0]);
    }
  } catch {}
  return found;
})()`;
  async function follow(c, state) {
    const turn = state.follows = (state.follows || 0) + 1;
    const gone = () => closed || c.isDestroyed() || pages.get(c) !== state || state.follows !== turn;
    const tell = code => c.executeJavaScriptInIsolatedWorld(1907, [{ code }]);
    try {
      // Waits in the page until a chat is working, so an idle window does nothing.
      while (await tell('globalThis.whProjects?.due()') === true && !gone()) {
        const got = await c.executeJavaScript(facts).catch(() => null);
        if (gone()) return;
        const list = (Array.isArray(got) ? got.slice(0, 300) : []).filter(x => Array.isArray(x) && x.length === 3 && /^[\w:.-]{1,120}$/.test(x[0]) && [x[1], x[2]].every(n => n === 0 || n === 1));
        await tell(`globalThis.whProjects?.told(${JSON.stringify(list)})`);
      }
    } catch {}
  }

  // A click on the strip that moves the window, for the hidden spot in the title.
  // The window still moves as it always does.
  function listen(w) {
    let shifted = 0;
    const find = (view, c, x, y) => {
      if (view.webContents === c) return { x, y };
      for (const part of view.children || []) {
        const b = part.getBounds(), at = find(part, c, x + b.x, y + b.y);
        if (at) return at;
      }
    };
    const tell = async click => {
      if (closed || w.isDestroyed()) return;
      const p = electron.screen.getCursorScreenPoint(), b = w.getContentBounds();
      for (const c of pages.keys()) {
        if (c.isDestroyed() || !isPage(c) || ownerOf(c) !== w) continue;
        const at = w.webContents === c ? { x: 0, y: 0 } : find(w.contentView, c, 0, 0), zoom = c.getZoomFactor();
        const code = 'globalThis.whScene?.told(' + (p.x - b.x - at.x) / zoom + ',' + (p.y - b.y - at.y) / zoom + ',' + click + ')';
        const hit = await c.executeJavaScriptInIsolatedWorld(1907, [{ code }]).catch(() => false);
        if (hit === true && !c.isDestroyed()) c.focus();
      }
    };
    // The app already listens for the press itself, and only one can. Windows also
    // tells of a press when it asks for a pointer shape or starts moving the
    // window. It may keep the release to itself, so the next sign of it will do.
    let down = false, moving = false;
    // Pointer moves only matter while a press is held, so they're heard only then. A hook
    // is never removed from inside its own call; that waits a moment.
    const moves = on => {
      if (on && !moving && w.hookWindowMessage && !w.isDestroyed() && !w.isWindowMessageHooked(0x200)) { w.hookWindowMessage(0x200, ended); moving = true; }
      else if (!on && moving) { moving = false; setTimeout(() => { if (!moving && !w.isDestroyed()) w.unhookWindowMessage(0x200); }, 0); }
    };
    const press = () => { if (!down) tell(1); down = true; moves(true); };
    const ended = () => {
      if (!down) return;
      down = false;
      moves(false);
      setTimeout(() => { if (Date.now() - shifted > 300) tell(true); }, 0);
    };
    const hears = {
      0x20: (_, what) => { if (what.readUInt16LE(2) === 0xa1) what.readUInt16LE(0) === 2 ? press() : tell(1); },
      0x112: what => { if (what.readUInt16LE(0) === 0xf012) press(); },
      0xa2: wide => { if (wide.readUInt8(0) === 2) { press(); ended(); } },
      0x215: ended, 0x202: ended, 0xa0: ended,
    };
    const shift = () => { shifted = Date.now(); };
    w.on('move', shift);
    const mine = Object.keys(hears).map(Number).filter(id => w.hookWindowMessage && !w.isWindowMessageHooked(id));
    for (const id of mine) w.hookWindowMessage(id, hears[id]);
    return () => {
      w.off('move', shift);
      for (const id of mine) w.unhookWindowMessage(id);
      if (moving) { moving = false; if (!w.isDestroyed()) w.unhookWindowMessage(0x200); }
    };
  }

  // Windows draws the window's own buttons, as tall as Claude's title bar. Keep them in
  // line with the shorter one, also when Claude sets them again for a theme or zoom.
  const low = 36, tall = 44;
  const topped = `new Promise(done => {
    const find = () => {
      const root = document.querySelector('.dframe-root[data-wco]');
      if (root) end(!root.closest('[data-popout]'));
    };
    const end = found => { eye.disconnect(); clearTimeout(limit); done(found); };
    const eye = new MutationObserver(find), limit = setTimeout(end, 30000, false);
    eye.observe(document, { subtree: true, childList: true, attributeFilter: ['data-wco'] });
    find();
  })`;
  function level(w, c) {
    const state = windows.get(w);
    if (!state || !w.setTitleBarOverlay || !settings.empty === !state.level) return;
    if (!settings.empty) return unlevel(w, state);
    if (state.asked) return;
    state.asked = true;
    c.executeJavaScriptInIsolatedWorld(1907, [{ code: topped }]).then(found => {
      state.asked = false;
      if (!found || closed || w.isDestroyed() || state.level || !settings.empty) return;
      const native = w.setTitleBarOverlay;
      const fit = look => native.call(w, look?.height ? { ...look, height: Math.round(look.height * low / tall) } : look);
      state.overlay = { native, height: Math.round(tall * c.getZoomFactor()) };
      state.level = look => { if (look?.height) state.overlay.height = look.height; return fit(look); };
      try { fit({ height: state.overlay.height }); } catch { state.level = undefined; return; }
      Object.defineProperty(w, 'setTitleBarOverlay', { configurable: true, writable: true, value: state.level });
    }).catch(() => { state.asked = false; });
  }
  function unlevel(w, state) {
    if (!state.level) return;
    if (w.setTitleBarOverlay === state.level) delete w.setTitleBarOverlay;
    state.overlay.native.call(w, { height: state.overlay.height });
    state.level = undefined;
  }

  function glaze(w) {
    if (closed || !settings || w.isDestroyed()) return;
    let state = windows.get(w);
    if (!state) {
      // Claude repaints its window color on its own. Remember what it asks for
      // and keep the window clear.
      // Electron's own method, from the window's class: a copy of the mod that is still
      // shutting down may have left its stand-in on the window itself.
      const classes = Object.getPrototypeOf(w)?.setBackgroundColor;
      state = { native: typeof classes === 'function' ? classes : w.setBackgroundColor, color: w.getBackgroundColor(), material: 'system' };
      windows.set(w, state);
      const held = state;
      state.hold = color => { held.color = color; };
      Object.defineProperty(w, 'setBackgroundColor',
        { configurable: true, writable: true, value: state.hold });
      state.gone = () => windows.delete(w);
      w.once('closed', state.gone);
      state.deaf = listen(w);
    }
    try {
      if (settings.material !== state.material) {
        // Left alone while Claude's own is chosen. Going back to it from another
        // material means Mica again, which is what Claude's window starts out with.
        w.setBackgroundMaterial(settings.material === 'system' ? 'mica' : settings.material);
        state.material = settings.material;
      }
      state.native.call(w, '#00000000');
    } catch {}
  }

  // Claude draws some cards, such as its questions, in frames of their own, out of
  // reach of the page's styles. Each frame gets a small style of its own.
  const framed = s => s && s.see && s.box < 100
    ? `form.elicit { background-color: color-mix(in srgb, var(--surface-2) ${s.box}%, transparent) !important; }` : '';
  function dress(f, text) {
    try {
      if (!f || f.detached || f === f.top) return;
      f.executeJavaScript(`(t => { let e = document.getElementById('wh-framed'); if (!t) return void e?.remove(); if (!e) { e = document.createElement('style'); e.id = 'wh-framed'; (document.head || document.documentElement).append(e); } if (e.textContent !== t) e.textContent = t; })(${JSON.stringify(text)})`).catch(() => {});
    } catch {}
  }
  function frames(c, text) {
    try { for (const f of c.mainFrame.framesInSubtree) dress(f, text); } catch {}
  }

  // With Windows' Transparency effects off, dialogs and menus are solid, and
  // the page behind a dialog is dimmed instead of blurred. Older Electron versions don't say, and
  // count as on.
  const thin = () => nativeTheme.prefersReducedTransparency === true;
  let thinNow = false;
  const seen = s => !thinNow || !s.see ? s : { ...s, menuOpacity: 100, dialogOpacity: 100, solidMenus: true };
  function rethin() {
    if (closed || !settings || thin() === thinNow) return;
    thinNow = thin();
    for (const c of [...pages.keys()]) apply(c);
  }

  function apply(c) {
    if (closed || !settings || c.isDestroyed()) return;
    let now = seen(settings);
    if (!isPage(c)) {
      const w = [...windows.keys()].find(w => !w.isDestroyed() && w.webContents === c);
      if (w) swap(c, ground);
      else seek(c);
      return;
    }
    // These belong to the main window's sidebar and title bar.
    if (pops.has(c)) now = { ...now, panel: false, empty: false, title: 0, logo: false, mark: now.logo, usage: false, slide: false, groups: false };
    swap(c, css(now));
    frames(c, framed(now));
    script(c,
      now.see ? now.menus && !now.solidMenus ? 2 : 1 : 0,
      now.bars,
      now.title && now.logo && now.mascot ? now.speed : 0,
      now.empty ? 1 : 0,
      now.panel ? 1 : 0,
      1,
      now.see ? `[${now.dialog ? now.dialogOpacity : 100},${now.box}]` : '[100,100]',
      now.empty && now.usage ? 1 : 0,
      now.title && now.slide ? now.speed : 0,
      now.groups ? 1 : 0);
    own(c);
  }

  // Claude can load its page before attaching it to a window. Look for the window for a
  // short while, and stop as soon as there is one. The page's own styles are in already,
  // so only what belongs to the window waits for it.
  function own(c) {
    if (closed || !settings || c.isDestroyed()) return;
    const state = pages.get(c), w = ownerOf(c);
    if (!state) return;
    clearTimeout(state.timer);
    if (!w) {
      if (state.tries++ < 240) state.timer = setTimeout(() => own(c), 250);
      return;
    }
    state.tries = 0;
    glaze(w);
    if (!pops.has(c)) level(w, c);
    if (w.webContents !== c) {
      track(w.webContents);
      swap(w.webContents, ground);
    }
  }

  function track(c) {
    if (closed || pages.has(c) || c.isDestroyed()) return;
    const state = { turn: 0, tries: 0, mode: '0/0/0' };
    // A new document starts with none of our styles.
    state.reset = () => { pops.delete(c); state.seeking = undefined; state.turn++; state.key = state.text = undefined; state.tries = 0; state.mode = '0/0/0'; state.args = undefined; };
    state.ready = () => apply(c);
    state.frame = (_, main, pid, rid) => {
      if (main || closed || !settings || !isPage(c)) return;
      try { dress(webFrameMain.fromId(pid, rid), framed(settings)); } catch {}
    };
    c.on('did-frame-finish-load', state.frame);
    pages.set(c, state);
    c.on('did-navigate', state.reset);
    c.on('dom-ready', state.ready);
    c.on('did-finish-load', state.ready);
    state.gone = () => { clearTimeout(state.timer); pages.delete(c); };
    c.once('destroyed', state.gone);
    apply(c);
  }

  let ready = false;
  const created = (_, c) => { if (ready) track(c); };
  // Claude can keep a blank window ready long before a chat opens in it, longer than the
  // search for its layout lasts. So look again when a blank window comes to the front.
  const front = (_, w) => {
    if (closed || !settings || !w || w.isDestroyed()) return;
    const c = w.webContents;
    if (!c || c.isDestroyed() || pops.has(c)) return;
    pages.has(c) ? seek(c) : track(c);
  };
  // The app repaints its window color when the mode changes. Go after it.
  const recolor = () => setTimeout(() => { for (const w of windows.keys()) glaze(w); }, 50);

  function stop() {
    if (closed) return;
    app.off('web-contents-created', created);
    nativeTheme.off('updated', recolor);
    nativeTheme.off('updated', rethin);
    app.off('browser-window-focus', rethin);
    app.off('browser-window-focus', front);
    for (const [c, state] of pages) {
      clearTimeout(state.timer);
      if (c.isDestroyed()) continue;
      c.off('did-navigate', state.reset);
      c.off('dom-ready', state.ready);
      c.off('did-finish-load', state.ready);
      c.off('did-frame-finish-load', state.frame);
      c.off('destroyed', state.gone);
      if (isPage(c)) frames(c, '');
      if (state.key) c.removeInsertedCSS(state.key).catch(() => {});
      // Everything off, the coffee cup too.
      script(c, 0, 0, 0, 0, 0, 0);
    }
    closed = true;
    for (const [w, state] of windows) {
      if (w.isDestroyed()) continue;
      try {
        w.off('closed', state.gone);
        state.deaf?.();
        unlevel(w, state);
        if (w.setBackgroundColor === state.hold) delete w.setBackgroundColor;
        if (state.material !== 'system') w.setBackgroundMaterial('mica');
        state.native.call(w, state.color);
      } catch {}
    }
    pages.clear();
    windows.clear();
    socket.destroy();
  }

  socket.setEncoding('utf8');
  socket.on('error', stop);
  socket.on('close', stop);
  socket.on('data', text => {
    const lines = (input + text).split('\n');
    input = lines.pop();
    // A settings line is about 500 characters. Anything far longer isn't settings.
    if (input.length > 4096) return stop();
    const line = lines.at(-1);
    if (line === undefined) return;
    const [mark, ...pairs] = line.split('/');
    const given = new Map(pairs.map(pair => pair.split('=')));
    const numbers = ['sidebar', 'chat', 'page', 'codeOpacity', 'menuOpacity', 'dialogOpacity', 'box', 'dialog', 'radius', 'speed', 'text'];
    const switches = ['see', 'panel', 'fine', 'sans', 'serif', 'menus', 'side', 'popup', 'empty', 'bare', 'compact', 'shimmer', 'usage', 'groups'];
    const words = ['material', 'tone', 'logo', 'titleColor', 'switching', 'cursor', 'scrollbars'];
    const good = numbers.every(name => /^\d{1,3}$/.test(given.get(name))) &&
      switches.every(name => /^[01]$/.test(given.get(name))) &&
      words.every(name => /^[a-z]+$/.test(given.get(name) ?? ''));
    if (mark !== 'claude-rethought' || !good) return stop();
    settings = {
      ...Object.fromEntries(numbers.map(name => [name, +given.get(name)])),
      ...Object.fromEntries(switches.map(name => [name, given.get(name) === '1'])),
      material: given.get('material'),
      cursor: given.get('cursor'),
      // Which of the color tones, with 0 for Claude's own.
      warm: ['claude', 'classic', 'medium', 'warm'].indexOf(given.get('tone')),
      logo: given.get('logo') !== 'none',
      mascot: given.get('logo') === 'clawd',
      clay: given.get('titleColor') === 'clay',
      slide: given.get('switching') === 'slide',
      // 1 hides them, 2 makes them larger, and 3 is both.
      bars: { claude: 0, autohide: 1, larger: 2, both: 3 }[given.get('scrollbars')],
      // The title's size in px.
      title: 28,
    };
    if (!settings.see) settings.sidebar = settings.chat = settings.menuOpacity = settings.dialogOpacity = settings.box = settings.codeOpacity = settings.page = 100;
    // The empty title bar is drawn as part of the raised panel, and plan usage shows in it,
    // so both are off without the panel, even if their own settings are on.
    settings.empty &&= settings.panel;
    thinNow = thin();
    for (const c of [...pages.keys()]) apply(c);
  });
  socket.unref();
  app.on('web-contents-created', created);
  app.whenReady().then(() => {
    if (closed) return;
    nativeTheme.on('updated', recolor);
    // Windows doesn't always say when Transparency effects changes. Coming back to
    // the window looks again.
    nativeTheme.on('updated', rethin);
    app.on('browser-window-focus', rethin);
    app.on('browser-window-focus', front);
    const open = webContents.getAllWebContents();
    // With Claude open already, this can be an update. Let the version before
    // it clear up first, or it would take this one's marks away too.
    const start = () => {
      if (closed) return;
      ready = true;
      for (const c of webContents.getAllWebContents()) track(c);
    };
    if (open.length) setTimeout(start, 500); else start();
  }).catch(stop);
})LIVE";

// A choice's value. Anything unknown counts as the fallback.
std::string Choice(const char* name, PCWSTR key, std::string_view fallback,
                   std::initializer_list<std::string_view> values) {
    const auto setting = WindhawkUtils::StringSetting::make(key);
    const std::wstring_view chosen = setting.get();
    for (const std::string_view value : values) {
        if (std::equal(value.begin(), value.end(), chosen.begin(), chosen.end()))
            return "/" + std::string(name) + "=" + std::string(value);
    }
    return "/" + std::string(name) + "=" + std::string(fallback);
}

std::string Number(const char* name, PCWSTR key, int low, int high) {
    const int value = std::clamp(Wh_GetIntSetting(key), low, high);
    return "/" + std::string(name) + "=" + std::to_string(value);
}

std::string Switch(const char* name, PCWSTR key) {
    return Number(name, key, 0, 1);
}

// One line of name=value pairs, read by the script's "data" handler.
std::string ReadSettings() {
    return "claude-rethought" +
           Choice("material", L"Glass", "system", {"acrylic", "mica", "tabbed"}) +
           Choice("tone", L"ColorTone", "classic", {"medium", "warm", "claude"}) +
           Choice("logo", L"Logo", "clawd", {"burst", "none"}) +
           Choice("titleColor", L"TitleColor", "ink", {"clay"}) +
           Choice("switching", L"TitleSwitch", "clawd", {"slide"}) +
           Choice("cursor", L"TitleCursor", "block", {"bar", "none"}) +
           Choice("scrollbars", L"Scrollbars", "both", {"autohide", "larger", "claude"}) +
           Number("sidebar", L"SidebarOpacity", 0, 100) +
           Number("chat", L"ChatOpacity", 40, 100) +
           Number("page", L"PageOpacity", 30, 100) +
           Number("codeOpacity", L"CodeOpacity", 30, 100) +
           Number("menuOpacity", L"MenuOpacity", 30, 100) +
           Number("dialogOpacity", L"DialogOpacity", 30, 100) +
           Number("box", L"ComposerOpacity", 30, 100) +
           Number("dialog", L"DialogBlur", 0, 24) +
           Number("radius", L"ComposerRadius", 8, 28) +
           Number("speed", L"TitleSpeed", 50, 200) +
           Number("text", L"SidebarText", 12, 18) +
           Switch("see", L"Transparency") + Switch("panel", L"FloatingPanel") +
           Switch("fine", L"FineSidebar") + Switch("sans", L"BrandFont") +
           Switch("serif", L"SerifHeadings") + Switch("menus", L"FineMenus") +
           Switch("side", L"SidebarSerif") + Switch("popup", L"PopupSerif") +
           Switch("empty", L"EmptyTitleBar") + Switch("bare", L"Borderless") +
           Switch("compact", L"CompactMode") + Switch("shimmer", L"Shimmer") +
           Switch("usage", L"PlanUsage") + Switch("groups", L"ProjectSidebar") + "\n";
}

bool RunInContext(void* isolate, Handle context, std::string_view text) {
    if (!isolate || !context || g_terminating(isolate))
        return false;
    Handle source = nullptr, script = nullptr, result = nullptr;
    g_newString(&source, isolate, text.data(), 0, static_cast<int>(text.size()));
    if (!source)
        return false;
    g_compileScript(&script, context, source, nullptr);
    if (!script)
        return false;
    if (g_run)
        g_run(script, &result, context);
    else
        g_runWithOptions(script, &result, context, nullptr);
    return result && g_isTrue(result);
}

bool FinishIo(OVERLAPPED& op) {
    if (GetLastError() != ERROR_IO_PENDING)
        return false;
    HANDLE events[] = {g_stop, op.hEvent};
    if (WaitForMultipleObjects(2, events, FALSE, INFINITE) != WAIT_OBJECT_0 + 1)
        CancelIoEx(g_pipe, &op);
    DWORD bytes;
    return GetOverlappedResult(g_pipe, &op, &bytes, TRUE) != FALSE;
}

// Delivers settings over a private pipe that only this process may join.
// Closing the pipe tells the script to undo everything.
DWORD WINAPI SendSettings(void*) {
    HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!done)
        return 1;
    OVERLAPPED op{};
    op.hEvent = done;
    ULONG client = 0;
    if ((ConnectNamedPipe(g_pipe, &op) || GetLastError() == ERROR_PIPE_CONNECTED ||
         FinishIo(op)) &&
        GetNamedPipeClientProcessId(g_pipe, &client) &&
        client == GetCurrentProcessId()) {
        // The script no longer needs the hook, which sits on a busy function.
        AcquireSRWLockExclusive(&g_installLock);
        if (!g_stopping) {
            if (g_callTarget)
                Wh_RemoveFunctionHook(g_callTarget);
            if (g_callOldTarget)
                Wh_RemoveFunctionHook(g_callOldTarget);
            Wh_ApplyHookOperations();
        }
        ReleaseSRWLockExclusive(&g_installLock);

        HANDLE events[] = {g_stop, g_changed};
        std::string previous;
        while (WaitForMultipleObjects(2, events, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
            auto line = ReadSettings();
            if (line == previous)
                continue;
            op = {};
            op.hEvent = done;
            ResetEvent(done);
            DWORD bytes;
            if (!WriteFile(g_pipe, line.data(), static_cast<DWORD>(line.size()), &bytes, &op) &&
                !FinishIo(op))
                break;
            previous = std::move(line);
        }
    }
    CloseHandle(done);
    return 0;
}

void CloseChannel() {
    if (g_worker) {
        SetEvent(g_stop);
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
    }
    if (g_pipe != INVALID_HANDLE_VALUE)
        CloseHandle(g_pipe);
    if (g_changed)
        CloseHandle(g_changed);
    if (g_stop)
        CloseHandle(g_stop);
}

bool OpenChannel() {
    std::random_device random;
    const auto name = "claude-rethought-" + std::to_string(GetCurrentProcessId()) + "-" +
                      std::to_string(random()) + "-" + std::to_string(random());
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_changed = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    // Only the account that runs Claude may open the pipe, on top of its random name and
    // the check that the one who joins is Claude itself.
    PSECURITY_DESCRIPTOR owner = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:P(A;;GA;;;OW)", SDDL_REVISION_1,
                                                              &owner, nullptr))
        return false;
    SECURITY_ATTRIBUTES access{sizeof(access), owner, FALSE};
    g_pipe = CreateNamedPipeA((R"(\\.\pipe\)" + name).c_str(),
                              PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED |
                                  FILE_FLAG_FIRST_PIPE_INSTANCE,
                              PIPE_TYPE_BYTE | PIPE_REJECT_REMOTE_CLIENTS, 1, 4096, 4096, 0,
                              &access);
    LocalFree(owner);
    if (!g_stop || !g_changed || g_pipe == INVALID_HANDLE_VALUE)
        return false;
    g_bootstrap = std::string(R"BOOT((()=>{try{
      const load = process.getBuiltinModule.bind(process);
      const electron = load('module').createRequire(process.execPath)('electron');
      if (!electron?.app || !electron?.webContents || !electron?.BrowserWindow) return false;
      const socket = load('net').createConnection('\\\\.\\pipe\\)BOOT") +
                  name + "');\n(" + kLive + ")(electron,socket);return true;}catch{return false}})()";
    return true;
}

// Runs after a call into JavaScript returns, so the app's own work comes first.
void TryBootstrap(Handle* result, void* isolate, Handle context) {
    if (g_connected || g_stopping || g_runningHook || !result || !*result || !isolate ||
        g_getIsolate() != isolate)
        return;
    // These functions are busy. Try at most every 100 ms until Electron is up.
    const ULONGLONG now = GetTickCount64();
    ULONGLONG next = g_nextAttempt;
    if (now < next || !g_nextAttempt.compare_exchange_strong(next, now + 100))
        return;
    g_runningHook = true;
    if (RunInContext(isolate, context, R"CHECK((()=>{try{
        return typeof process === 'object' && process.type === 'browser' &&
          typeof process.getBuiltinModule === 'function';
    }catch{return false}})())CHECK") &&
        RunInContext(isolate, context, g_bootstrap)) {
        g_connected = true;
    }
    g_runningHook = false;
}

Handle* CallHook(void* function, Handle* result, void* isolate, Handle context,
                 Handle receiver, int argc, Handle* argv) {
    auto returned = g_call(function, result, isolate, context, receiver, argc, argv);
    TryBootstrap(result, isolate, context);
    return returned;
}

Handle* CallOldHook(void* function, Handle* result, Handle context, Handle receiver,
                    int argc, Handle* argv) {
    auto returned = g_callOld(function, result, context, receiver, argc, argv);
    if (!g_connected)
        TryBootstrap(result, g_getIsolate(), context);
    return returned;
}

bool InstallHook() {
    HMODULE exe = GetModuleHandleW(nullptr);
    auto find = [exe](auto& target, PCSTR name) {
        target = reinterpret_cast<std::remove_reference_t<decltype(target)>>(
            GetProcAddress(exe, name));
        return target != nullptr;
    };
    CallFunction call;
    CallFunctionOld callOld;
    if (!find(g_getIsolate, "?GetCurrent@Isolate@v8@@SAPEAV12@XZ") ||
        !find(g_newString, "?NewFromUtf8@String@v8@@SA?AV?$MaybeLocal@VString@v8@@@2@"
                           "PEAVIsolate@2@PEBDW4NewStringType@2@H@Z") ||
        !find(g_compileScript,
              "?Compile@Script@v8@@SA?AV?$MaybeLocal@VScript@v8@@@2@V?$Local@VContext@v8@@@2@"
              "V?$Local@VString@v8@@@2@PEAVScriptOrigin@2@@Z") ||
        !find(g_isTrue, "?IsTrue@Value@v8@@QEBA_NXZ") ||
        !find(g_terminating, "?IsExecutionTerminating@Isolate@v8@@QEAA_NXZ")) {
        return false;
    }
    find(g_run, "?Run@Script@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@V?$Local@"
                "VContext@v8@@@2@@Z");
    find(g_runWithOptions, "?Run@Script@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@V?$Local@"
                           "VContext@v8@@@2@V?$Local@VData@v8@@@2@@Z");
    if (!g_run && !g_runWithOptions)
        return false;
    if (find(callOld, "?Call@Function@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@"
                      "V?$Local@VContext@v8@@@2@V?$Local@VValue@v8@@@2@HQEAV52@@Z") &&
        WindhawkUtils::SetFunctionHook(callOld, CallOldHook, &g_callOld))
        g_callOldTarget = reinterpret_cast<void*>(callOld);
    if (find(call, "?Call@Function@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@PEAVIsolate@2@"
                   "V?$Local@VContext@v8@@@2@V?$Local@VValue@v8@@@2@HQEAV62@@Z") &&
        WindhawkUtils::SetFunctionHook(call, CallHook, &g_call))
        g_callTarget = reinterpret_cast<void*>(call);
    return g_callTarget || g_callOldTarget;
}

// The Store app's main process alone. Claude Code's own claude.exe lives
// elsewhere, and the app's helper processes carry --type=.
bool IsMainProcess() {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path))
        return false;
    CharLowerBuffW(path, length);
    std::wstring_view exe(path, length);
    return exe.find(L"\\windowsapps\\claude_") != exe.npos &&
           exe.ends_with(L"__pzs8sxrjxfjjc\\app\\claude.exe") &&
           !wcsstr(GetCommandLineW(), L" --type=");
}

BOOL Wh_ModInit() {
    if (!IsMainProcess())
        return FALSE;
    if (OpenChannel() && InstallHook())
        return TRUE;
    CloseChannel();
    return FALSE;
}

void Wh_ModAfterInit() {
    g_worker = CreateThread(nullptr, 0, SendSettings, nullptr, 0, nullptr);
}

void Wh_ModSettingsChanged() {
    SetEvent(g_changed);
}

void Wh_ModBeforeUninit() {
    g_stopping = true;
    SetEvent(g_stop);
    AcquireSRWLockExclusive(&g_installLock);
    ReleaseSRWLockExclusive(&g_installLock);
    if (g_worker)
        WaitForSingleObject(g_worker, INFINITE);
}

void Wh_ModUninit() {
    CloseChannel();
}
