// ==WindhawkMod==
// @id              outlook-refined
// @name            Outlook Refined
// @description     Restyles new Outlook: 18 skins, favorites groups, per-account compose buttons, folder colors, a resizable pane, a month-grid agenda, Other under Focused, a tidier calendar and reading pane, snooze choices, in-place From switching, print layout
// @version         0.13.1
// @author          Analytic Endeavors
// @homepage        https://analyticendeavors.com/
// @github          https://github.com/ae-reid-havens
// @include         olk.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -lole32 -loleaut32 -lurlmon -lbcrypt
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Outlook Refined

Restyles the new Outlook for Windows (olk.exe) from inside its own page. The mod
adds one script to each Outlook window when the window is created, and the
script stops at once unless the page is one of Outlook's own. It opens no ports
and brings nothing of its own down from the network: every asset it draws with
is in this file. It reads your account addresses from Outlook's own storage, to
label the folder tree. It calls Outlook's mail service when the agenda, month
grid or Other card is on, and after each From switch, as described below.

[![Visit analyticendeavors.com](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/visit-analyticendeavors-v1.png)](https://analyticendeavors.com/?utm_source=outlook-refined&utm_medium=windhawk-readme&utm_campaign=readme-cta)

**Made by Analytic Endeavors.** We're Microsoft MVPs who help teams get more from Power BI and
Microsoft Fabric: report design, semantic models, training and custom apps. This mod is one of
our free community tools. If your team needs a hand with its data and reporting work, we'd like
to hear from you.

![Outlook cycling through its skins](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/skins-hero-v1.webp)

![Folder pane](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/folder-pane.png)

Restart Outlook after enabling the mod. A changed setting reaches each open
Outlook window the next time you switch to it.

**What it asks Outlook for.** The agenda, month grid and Other inbox card read
your calendar and inbox through Outlook's own mail service, from inside its
page, signed with the session Outlook already holds: the mod keeps the request
headers Outlook sets, in memory, and reuses them. Those features refresh every
few minutes while they are on, and each is off until you turn it on. Switch
From in place is on by default and uses the same service after a From switch:
it looks up the new draft, checks that the old draft (and, for a reply,
Outlook's copy of the original in the new account) sits in that account's
Drafts folder, and moves those up to two items to Deleted Items, where they can
be recovered. Turn off Switch From in place to stop it. Nothing is stored,
logged or sent anywhere else, and no credential is written down.

**Where your edits are kept.** Groups, renames, folds, account order, folder
colors and the pane and card sizes are saved in Windhawk's own storage for this mod, so they
leave when the mod does. State an earlier version wrote into Outlook's own local
storage is moved across the first time this one runs. Other Outlook windows
that are already open pick up a change as soon as you move into them.

**Folder pane:** Favorites in groups that fold (right-click a group header for
its menu, drag a favorite to move it, Shift+right-click it to rename or move
it), per-account compose buttons, short account labels (shared mailboxes
included), a color for any folder (Shift+right-click it, then Color..., with
Outlook's own palette in light and dark), a resizable pane, account trees under
one foldable heading, accounts reordered by dragging.

**Agenda:** today and the next days from every account's calendar at the bottom
of the folder pane, with a join button for online meetings, under a month grid
shaded by booked hours. **Other inbox:** the newest Other conversations below
the Focused list. All three start off: turn them on in this mod's Settings tab.

![Agenda and the Other inbox card](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/other-inbox.png)

**Calendar:** one row per account, compact time zones, start and end times on
event tiles, overlapping events cascaded or merged.

**Reading pane:** To and Cc on one line, a compact blocked-content bar, a
readable body width. **Ribbon:** the group-name row under the buttons goes.

**Snooze:** Outlook's snooze menus (Snooze in a message's right-click menu, and
the ribbon's Snooze button) offer Later today, Tomorrow AM (9 AM), Tomorrow PM
(1 PM), This weekend (Saturday 9 AM), Next Monday and Next Tuesday (9 AM), and
Choose a date. Later today shows while Outlook offers it, times follow Outlook's
12 or 24-hour clock, and a choice a week out shows its date. Each choice is
handed to Outlook's own snooze code inside the page,
so the message is snoozed exactly as Outlook's own presets do it; the mod sends
nothing itself. A message open in a window of its own may keep Outlook's presets.

**Skins:** a Skins tab on the ribbon, beside Home, View and Help, recolors
the whole window in one of 18 skins, the same ones as the Skins for Office mod:
Everyday (Analytic Endeavors, Blue Hills, Classic Gray and more), Vintage (Blue,
Silver and Black, after Office 2007) and Fun (Phosphor Terminal, Neon Grid and
more). Grays take the skin's colors and Outlook's blues its accent. Every skin
comes in a light and a dark version, and Outlook's own Light or Dark setting
picks which one shows. Default goes back to Outlook's own. The Skin setting picks one
too, for when an Outlook update moves the ribbon; a pick on the tab is kept until
that setting changes.

![The Skins tab](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/skins-tab-v1.webp)

**Sync with Office.** With the [Skins for Office](https://windhawk.net/mods/office-skins) mod
1.2.0 or later installed, the Skins tab has a Sync with Office button. It is one switch shared by both mods (in
Word, Excel and PowerPoint it is Office and Outlook): while it is on, a skin picked in Outlook goes
to Word, Excel and PowerPoint, and one picked there reaches Outlook the next time you switch to
its window. Turning it on while the two show different skins asks which one both should use. An
Office app set to Just this app keeps its own skin. The switch and the shared skin live in Skins
for Office's choices file, which Outlook reads and writes but never creates; Outlook also notes
there which skin it shows, and tells open Office windows to read the file again after a change.
Turning this mod off while Outlook is open takes that note out again, so Office stops offering
Office and Outlook. Turned off while Outlook is closed, the note stays until this mod runs again;
removed while Outlook is closed, it stays for good. Meanwhile Office keeps offering Office and
Outlook, and a pick in Office still changes Word, Excel and PowerPoint as usual. The file is
found next to this mod's own storage folder, where Windhawk keeps Skins for Office's. While Skins
for Office is paused, a pick in Outlook becomes the shared skin but Office keeps its own colors
until the pause ends.

**From, another account:** picking an address from another account in a
draft's From menu moves the draft to that account in the same window instead
of opening a blank message: recipients, subject and text stay, the new
account's signature goes in, and a reply keeps its thread. It is Outlook's own
built-in switch, which ships turned off; the mod turns it on for that one
choice. The old draft goes to Deleted Items once the new one is saved, and so
does the copy of the original that Outlook puts in the new account's Drafts
for a reply; each is moved only after checking it sits in Drafts. Where an
organization does not allow items to move between accounts, Outlook opens a
new message as before, with the recipients, subject and written text carried
in.

**Print:** printing a message prints the message, not the whole window: the
panes, ribbon and buttons go, panes that scroll are released so nothing is cut
off, quoted replies can be lightened or dropped, pictures and tables are kept
whole, and anything too wide for the page is scaled down to fit.

**Display languages.** Outlook's parts, folders, messages and events are read
from Outlook's own data, so the mod works in any display language and with a
24-hour clock. A few things still read English words: the compact
blocked-content bar knows only Outlook's English notice; print knows only reply
headers written in English ("From:", "Sent:"), which follow the sender's
language, and only the English "+2 others" recipient chip; "Hide 'Add account'"
on its own finds that row by its English name; and the agenda hides only the
English "Microsoft Teams meeting" location. The mod's own menus and labels are
in English.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- favoritesGroups: true
  $name: Favorites groups
  $description: Show favorites in groups that fold. Starts with an Outgoing group (Drafts, Sent, Outbox) and a Junk group
- hiddenFolders: [""]
  $name: Hidden favorites
  $description: Favorite folder names to hide, as Outlook shows them (for example "Archive")
- composeButtons:
  - - account: ""
      $name: Account address
    - label: ""
      $name: Button label
    - color: "#0f6cbd"
      $name: Button color
  $name: Compose buttons
  $description: One button per account at the top of Favorites; a new email starts from that account
- accountLabels:
  - - account: ""
      $name: Account address
    - label: ""
      $name: Short label
  $name: Account labels
  $description: Short names for accounts and shared mailboxes in the folder pane, pattern groups and the calendar list
- primaryAccount: ""
  $name: Primary account address
  $description: Leave empty to detect it. Outlook names the primary account's folders without an address suffix
- accountsHeading: Accounts
  $name: Accounts heading
  $description: Heading that folds every account tree. Empty for none
- hideAccountTrees: false
  $name: Hide account trees
- hideAddAccount: false
  $name: Hide "Add account"
- resizablePane: true
  $name: Resizable folder pane
  $description: Drag the pane's right edge; double-click it to reset
- paneWidth: 0
  $name: Folder pane width (px)
  $description: 0 keeps Outlook's own width. A width set by dragging the pane's edge wins; double-click the edge to return to this one
- agenda: false
  $name: Agenda under the folder pane
  $description: Today and the next days from every account's calendar, with a join button for online meetings. Reads your calendar through Outlook's own mail service, signed with the session Outlook already holds, and refreshes every five minutes while it is on. Nothing is stored or sent anywhere else
- agendaDays: 3
  $name: Agenda days
  $description: Days the agenda lists, today included (1 to 14)
- monthHeatMap: false
  $name: Month grid above the agenda
  $description: Each day shaded by its booked hours; the arrows browse other months. Needs the agenda above to be on, and reads the same calendar data through Outlook's session
- otherCard: false
  $name: Other inbox under Focused
  $description: While an inbox shows its Focused tab, its newest Other conversations sit below the list. A button by the tabs switches back to Outlook's own tabs. Reads the Other list through Outlook's session and refreshes every two minutes while it is on
- calendarRowPerAccount: true
  $name: Calendar, one row per account
- calendarPaneWidth: 180
  $name: Calendar pane width (px)
  $description: 0 keeps Outlook's own width
- compactTimeZones: true
  $name: Calendar, compact time zones
- tileTimes: true
  $name: Calendar, times on event tiles
- overlapLayout: merge
  $name: Calendar, overlapping events
  $options:
  - none: Outlook's layout
  - cascade: Cascade
  - merge: Cascade, and merge larger overlaps into one tile
- mergeAt: 3
  $name: Merge at this many overlapping events
- oneLineRecipients: true
  $name: Reading pane, To and Cc on one line
- blockedContentChip: true
  $name: Reading pane, compact blocked-content bar
- readingWidth: 90ch
  $name: Reading pane, body width
  $description: A CSS width such as 90ch or 800px. Empty for Outlook's own
- hideRibbonGroupLabels: true
  $name: Ribbon, hide group names
- snoozeChoices: true
  $name: Snooze choices
  $description: Outlook's snooze menus offer Later today, Tomorrow AM (9 AM), Tomorrow PM (1 PM), This weekend (Saturday 9 AM), Next Monday and Next Tuesday (9 AM), and Choose a date
- fromSwitch: true
  $name: Switch From in place
  $description: Picking another account in a draft's From menu moves the draft to that account in the same window instead of opening a blank message. Where an organization does not allow items to move between accounts, the new message Outlook opens gets the recipients, subject and text written so far. On by default; after a switch it moves the old draft, and a reply's copy of the original in the new account's Drafts, to Deleted Items through Outlook's mail service. Turn it off to stop those calls
- skin: default
  $name: Skin
  $description: Recolors the whole window. The Skins tab on the ribbon picks one too; a pick there is kept until this setting changes
  $options:
  - default: Default (Outlook's own colors)
  - ae: Analytic Endeavors
  - blue: Blue Hills
  - classic: Classic Gray
  - orchid: Midnight Orchid
  - frost: Arctic Frost
  - paper: Graph Paper
  - ink: High Contrast Ink
  - vintageblue: Vintage Blue
  - vintagesilver: Vintage Silver
  - vintageblack: Vintage Black
  - phosphor: Phosphor Terminal
  - neon: Neon Grid
  - starship: Starship Console
  - hazard: Hazard Suit
  - orc: Orc Hall
  - terran: Terran Console
  - eggplant: Eggplant
  - noir: Noir
- printCompactHeader: true
  $name: Print, compact header
  $description: Drops the avatar and action buttons and tightens the sender block, so more of the message fits the first page
- printFit: overflow
  $name: Print, fit to the page width
  $options:
  - none: Never
  - overflow: Only when the message is too wide
  - always: Always
- printKeepChartsWhole: true
  $name: Print, keep pictures and tables whole
  $description: Never split a picture, table or code block across two pages
- printQuotedReplies: lighten
  $name: Print, quoted replies
  $options:
  - show: Print them as they are
  - lighten: Print them smaller and gray
  - hide: Leave them out
*/
// ==/WindhawkModSettings==

#include <unknwn.h>
#include <bcrypt.h>
#include <sddl.h>
#include <urlmon.h>

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <map>
#include <string>
#include <string_view>
#include <vector>

// Interface ids and vtable slots from WebView2.h (Microsoft.Web.WebView2 SDK
// 1.0.3179.45, BSD licence). COM vtables are a stable ABI, so slots never move.
constexpr GUID kIID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIID_EnvCompleted = {0x4e8a3389, 0xc9d8, 0x4bd2, {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}};
constexpr GUID kIID_ControllerCompleted = {0x6c4819f3, 0xc9b7, 0x4260, {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}};
constexpr GUID kIID_CompositionCompleted = {0x02fab84b, 0x1428, 0x4fb7, {0xad, 0x45, 0x1b, 0x2e, 0x64, 0x73, 0x61, 0x84}};
constexpr GUID kIID_ScriptAdded = {0xb99369f3, 0x9b11, 0x47b5, {0xbc, 0x6f, 0x8e, 0x78, 0x95, 0xfc, 0xea, 0x17}};
constexpr GUID kIID_Env3 = {0x80a22ae3, 0xbe7c, 0x4ce2, {0xaf, 0xe1, 0x5a, 0x50, 0x05, 0x6c, 0xde, 0xeb}};
constexpr GUID kIID_Env10 = {0xee0eb9df, 0x6f12, 0x46ce, {0xb5, 0x3f, 0x3f, 0x47, 0xb9, 0xc9, 0x28, 0xe0}};
constexpr GUID kIID_Controller = {0x4d00c0d1, 0x9434, 0x4eb6, {0x80, 0x78, 0x86, 0x97, 0xa5, 0x60, 0x33, 0x4f}};
constexpr GUID kIID_WebMessageReceived = {0x57213f19, 0x00e6, 0x49fa, {0x8e, 0x07, 0x89, 0x8e, 0xa0, 0x1e, 0xcb, 0xd2}};

enum {
    kEnv_CreateController = 3,
    kEnv3_CreateCompositionController = 9,
    kEnv10_CreateControllerWithOptions = 21,
    kEnv10_CreateCompositionControllerWithOptions = 22,
    kController_GetParentWindow = 21,
    kController_Close = 24,
    kController_GetCoreWebView2 = 25,
    kWebView_AddScriptOnDocumentCreated = 27,
    kWebView_RemoveScriptOnDocumentCreated = 28,
    kWebView_ExecuteScript = 29,
    kWebView_PostWebMessageAsString = 33,
    kWebView_AddWebMessageReceived = 34,
    kWebView_RemoveWebMessageReceived = 35,
    kArgs_GetSource = 3,
    kArgs_TryGetWebMessageAsString = 5,
    kHandler_Invoke = 3,
};

// The page script (src/page.js), stitched in by build.mjs.
const wchar_t kPageScript[] = LR"olkt(// Runs inside Outlook's page. The Windhawk mod wraps it as `{ const OLKT_CONFIG = {...}; <this file> }`,
// where OLKT_CONFIG holds the mod's settings (see the settings block in src/mod.cpp).
// Everything is CSS on Outlook's own elements (found by data-folder-name and aria
// attributes, never by generated class names) plus elements of our own (group
// headers, compose buttons, menus, the resize handle). Outlook's own nodes are
// never moved, so its React tree stays intact.
// A function rather than a one-off, so that settings changed in Windhawk can start the
// page again on the new ones (see the state answer handler in `store`).
const runPage = (OLKT_CONFIG, carried, owedAnswers) => {
  // Outlook has hidden subframes with folder trees of their own; only the main window is ours.
  if (window.top !== window) return 'skipped subframe';
  // Outlook opens WebViews for pages of its own and for add-in dialogs, which load
  // third-party sites. Only Outlook's own hosts are ours: anywhere else the script
  // returns before it wraps anything or adds a stylesheet.
  const OUTLOOK_HOSTS = /(^|\.)outlook(-sdf)?\.(office|office365|live)\.com$|(^|\.)outlook(-sdf)?\.cloud\.microsoft$/i;
  if (!OUTLOOK_HOSTS.test(location.hostname)) return 'not an Outlook page';
  // ==== Outlook's own session ====
  // Outlook signs each call to its mail service with a per-account Authorization header.
  // fetch and XMLHttpRequest are wrapped once per page to keep the newest such headers
  // per mailbox, so the agenda, month grid and Other card can ask that same service with
  // the session Outlook is already signed in to. The headers stay inside this closure: the
  // store only says which mailboxes it holds and sends requests on their behalf. Nothing
  // is stored or logged, and disabling the mod puts fetch and XHR back as they were.
  const SESSION_V = 5;
  const session = (window.__olktSession && window.__olktSession.v === SESSION_V) ? window.__olktSession : (window.__olktSession = (() => {
    const byAnchor = new Map(); // x-anchormailbox -> { base, headers, at }
    const byCategory = new Map(); // x-anchormailbox (or '*') -> Map(category name -> color index)
    const asked = new Set(); // mailboxes whose palette has been asked for, so it is asked once
    const KEEP = ['authorization', 'x-owa-sessionid', 'x-client-version', 'x-tenantid', 'prefer', 'x-owa-hosted-ux', 'x-req-source'];
    const listeners = new Set();
    const entries = src => {
      try {
        if (!src) return [];
        if (typeof src.entries === 'function' && !Array.isArray(src)) return [...src.entries()];
        return Array.isArray(src) ? src : Object.entries(src);
      } catch { return []; }
    };
    // Outlook addresses its own service with a relative URL as often as an absolute one, so
    // the address is resolved against the page before it is matched. The service's own base
    // is kept per mailbox, so each one is asked on the host Outlook itself used.
    let stopped = false;  // set by stop(); see note() below
    const note = (url, headers) => {
      // Outlook code that kept its own reference to the old fetch goes on calling the
      // wrapper after stop() puts the original back, so the wrapper has to go quiet too.
      if (stopped) return;
      let u;
      try { u = new URL(url, location.href); } catch { return; }
      if (u.protocol !== 'https:' || !u.pathname.includes('/owa/') || !/\/service\.svc$/.test(u.pathname) || !u.searchParams.get('action')) return;
      const h = {};
      for (const [k, v] of headers) h[String(k).toLowerCase()] = String(v);
      const anchor = h['x-anchormailbox'];
      if (!anchor || !/^Bearer /.test(h.authorization || '')) return;
      const kept = {};
      for (const k of KEEP) if (h[k]) kept[k] = h[k];
      const fresh = !byAnchor.has(anchor);
      byAnchor.set(anchor, { base: u.origin + u.pathname, headers: kept, at: Date.now() });
      if (fresh) for (const fn of listeners) { try { fn(anchor); } catch {} }
    };
    // Each category in the startup payload is written as {"Name":"...","Color":n,"Id":"..."},
    // where the color is an index into Outlook's fixed palette. Pulled out with a search
    // rather than by parsing the whole payload, which is large and none of our business.
    const CATEGORY = /\{"Name":"((?:[^"\\]|\\.)*)","Color":(-?\d+),"Id":"/g;
    const readPalette = (anchor, text) => {
      if (stopped) return;
      const map = new Map();
      for (const m of text.matchAll(CATEGORY)) {
        let name = m[1];
        try { name = JSON.parse('"' + m[1] + '"'); } catch {}
        const color = Number(m[2]);
        if (name && color >= 0) map.set(name, color);
      }
      // Only for the mailbox it came from: two accounts can give the same category name
      // different colors, and a palette with no mailbox on it belongs to none of them.
      if (map.size && anchor) byCategory.set(anchor, map);
    };
    const isStartup = url => { try { return /\/owa\/startupdata\.ashx/i.test(new URL(url, location.href).pathname); } catch { return false; } };
    const nativeFetch = window.fetch;
    const wrappedFetch = function (input, init) {
      let url, anchor;
      try {
        url = typeof input === 'string' ? input : input instanceof URL ? input.href : input && input.url;
        const headers = entries((init && init.headers) || (input && input.headers));
        note(url, headers);
        for (const [k, v] of headers) if (String(k).toLowerCase() === 'x-anchormailbox') anchor = String(v);
      } catch {}
      const out = nativeFetch.apply(this, arguments);
      if (url && isStartup(url)) {
        // A copy is read, so Outlook still gets its own body untouched.
        try { out.then(res => res.clone().text().then(t => readPalette(anchor, t), () => {}), () => {}); } catch {}
      }
      return out;
    };
    window.fetch = wrappedFetch;
    const X = XMLHttpRequest.prototype, open = X.open, setHeader = X.setRequestHeader, send = X.send;
    const wrappedOpen = function (method, url) { this.__olktUrl = String(url); this.__olktHeaders = []; return open.apply(this, arguments); };
    const wrappedSetHeader = function (k, v) { if (this.__olktHeaders) this.__olktHeaders.push([k, v]); return setHeader.apply(this, arguments); };
    const wrappedSend = function () { try { note(this.__olktUrl, this.__olktHeaders || []); } catch {} return send.apply(this, arguments); };
    X.open = wrappedOpen;
    X.setRequestHeader = wrappedSetHeader;
    X.send = wrappedSend;
    return {
      v: SESSION_V,
      has: anchor => byAnchor.has(anchor),
      // Called when the mod is disabled: puts fetch and XHR back the way they were and
      // drops every header the store holds. Only restores what is still ours, so a
      // wrapper another extension added after ours stays in place.
      stop() {
        stopped = true;
        if (window.fetch === wrappedFetch) window.fetch = nativeFetch;
        if (X.open === wrappedOpen) X.open = open;
        if (X.setRequestHeader === wrappedSetHeader) X.setRequestHeader = setHeader;
        if (X.send === wrappedSend) X.send = send;
        byAnchor.clear();
        byCategory.clear();
        asked.clear();
        listeners.clear();
        if (window.__olktSession === this) delete window.__olktSession;
        return 'session released';
      },
      // The category palette for a mailbox, if Outlook has loaded one this session.
      palette: anchor => byCategory.get(anchor) || null,
      anchors: () => [...byAnchor.keys()],
      on: fn => listeners.add(fn),
      off: fn => listeners.delete(fn),
      // Ask for the startup payload once, for its category palette, when Outlook loaded it
      // somewhere this page could not watch. Resolves to how many categories it found.
      async palettes(anchor) {
        const e = byAnchor.get(anchor);
        if (!e || byCategory.has(anchor) || asked.has(anchor)) return 0;
        asked.add(anchor);
        // A request that fails is not an answer: let a later refresh try again, while the
        // flag still stops two running at once.
        const release = () => setTimeout(() => asked.delete(anchor), 60000);
        const headers = { ...e.headers, 'x-anchormailbox': anchor, 'content-type': 'application/json; charset=utf-8', 'x-owa-actionsource': 'OutlookRefined' };
        const url = new URL(e.base).origin + '/owa/startupdata.ashx?app=Mail&n=1';
        let res;
        try { res = await nativeFetch.call(window, url, { method: 'POST', headers, body: '{}' }); }
        catch (err) { release(); throw err; }
        if (!res.ok) { release(); throw new Error('startup payload: ' + res.status); }
        readPalette(anchor, await res.text());
        const got = byCategory.get(anchor);
        return got ? got.size : 0;
      },
      // One service call on a mailbox's behalf, with the headers kept for it, to the same
      // service host Outlook used. body is the JSON text to post; resolves to the Response.
      call(anchor, action, body, n) {
        const e = byAnchor.get(anchor);
        if (!e) return Promise.reject(new Error('waiting for Outlook'));
        const headers = { ...e.headers, action, 'x-anchormailbox': anchor, 'content-type': 'application/json; charset=utf-8', 'x-owa-actionsource': 'OutlookRefined' };
        return nativeFetch.call(window, e.base + '?action=' + action + '&app=Mail&n=' + n, { method: 'POST', headers, body });
      },
    };
  })());
  // Each install replaces the previous one: an older copy, left by a window that was
  // already open, sees a newer generation and shuts itself down.
  if (window.__olkt) window.__olkt.remove();
  const gen = window.__olktGen = (window.__olktGen || 0) + 1;
  const current = () => window.__olktGen === gen;
  const OURS = '.olkt-head, .olkt-accounts, .olkt-compose, .olkt-menu, .olkt-rename, .olkt-resize, .olkt-agenda, .olkt-other, .olkt-other-toggle, .olkt-merge, .olkt-snooze, .olkt-skinbar, .olkt-skintab, .olkt-syncback, #olkt-skin, #olkt-style';
  document.querySelectorAll(OURS).forEach(n => n.remove());

  const FOLD_KEY = 'olkt-folds';
  const WIDTH_KEY = 'olkt-pane-width';
  const FAVORITES_KEY = 'olkt-favorites';
  const ACCOUNT_ORDER_KEY = 'olkt-account-order';
  // Static choices come from the mod's settings. Edits made inside Outlook (groups,
  // renames, folds, account order, folder colors, pane and card sizes) belong to the mod rather than to
  // Outlook, so they live in Windhawk's own storage: this script asks for them over the
  // WebView's message channel and sends each change back the same way. Nothing of ours
  // is left in Outlook's profile when the mod goes.
  const S = OLKT_CONFIG;
  // The settings as the mod sends them in each state answer, without the per-load key.
  const configText = ({ key, ...rest }) => JSON.stringify(rest);
  const CONFIG_TEXT = configText(S);
  const COLORS_KEY = 'olkt-folder-colors';
  const STORE_KEYS = [COLORS_KEY, FOLD_KEY, WIDTH_KEY, FAVORITES_KEY, ACCOUNT_ORDER_KEY, 'olkt-agenda-height', 'olkt-other-height', 'olkt-other-split', 'olkt-other-folds', 'olkt-skin'];
  // Skins for Office, as the mod reads its choices file in each state answer: whether it is
  // installed, whether Sync with Office is on, and Office's shared skin ('none' for no skin).
  let office = { found: false, sync: false, skin: 'none' };
  const store = (() => {
    const mem = new Map();
    // A copy started by a settings change takes over the state the copy before it had
    // just read, so it draws with it at once and accepts writes from the start.
    if (carried) for (const [k, v] of carried) mem.set(k, v);
    const channel = (() => { try { return window.chrome.webview; } catch { return null; } })();
    // Every message carries the key the mod put in this script. A page in another
    // WebView, an add-in dialog for instance, shares the message channel but never sees
    // the script, so it cannot ask for the state or change it.
    const post = text => { try { channel.postMessage(text); } catch {} };
    let loaded = !!carried;
    let onMessage = null;
    let failedConfig = '';
    // Answers still owed to the copy this one replaced come first (the mod answers in
    // order) and are older than the state it handed over, so they are passed over.
    let owed = owedAnswers || 0;
    // The state is asked for rather than baked into this script: a window that reloads
    // then starts from what is saved now, not from what was saved when it opened. It is
    // asked for again whenever the window is shown or focused, and whenever the pointer
    // or a drag comes into it, which is how two open windows stay in step: a window is
    // brought up to date before it can be clicked, typed in or dropped on, so it does not
    // save over a newer edit from another one. The mod answers only the window that asks.
    // The pane draws with the defaults meanwhile and redraws when it lands; writes stay
    // shut until then, so nothing saved is ever overwritten unread, and the state is
    // taken up here rather than behind a timeout, however late it arrives.
    // Questions and answers are counted. The mod answers in the order it is asked, so
    // answer n is the state as it stood when question n arrived, and a key this page
    // wrote after sending question n is newer than answers 1 to n: it is kept over them.
    let sent = 0, received = 0, askedAt = 0, again = false, retry = 0;
    let stopped = false;  // see arm()
    // Outlook opens some windows (Settings, a popped-out compose) as about:blank; see pullOpener.
    const blankStart = /^about:blank/.test(location.href);
    const writtenAfter = new Map();  // key -> how many questions had gone out before it was written
    const ask = () => {
      if (pullOpener()) return;
      // One question at a time; a trigger meanwhile asks once more after the answer. An
      // answer that never came must not stop the asking for good, so after two seconds a
      // second question goes out. The count is left alone: a late answer then still lines
      // up with its question, and a lost one only makes later answers look older than
      // they are, which keeps this page's writes a little longer, never shorter.
      if (sent > received && Date.now() - askedAt < 2000) { again = true; return; }
      sent++; askedAt = Date.now();
      post('olkt-get\n' + S.key);
    };
    const onVisible = () => { if (!document.hidden) ask(); };
    // Only an entry from outside the window counts, not moves between its own elements.
    // Drag events carry no relatedTarget at all, so entries are also held to one question
    // per 300ms.
    const onEnter = ev => { if (!ev.relatedTarget && Date.now() - askedAt > 300) ask(); };
    const noteWrite = key => { if (sent > received) writtenAfter.set(key, sent); };
    if (channel && S.key) {
      onMessage = ev => {
        const text = typeof ev.data === 'string' ? ev.data : '';
        if (!text.startsWith('olkt-state\n')) return;
        if (owed > 0) { owed--; return; }
        const n = received = Math.min(received + 1, sent);
        const next = new Map();
        let parsed = true, config = null, officeChanged = false;
        try {
          const saved = JSON.parse(text.slice('olkt-state\n'.length));
          for (const key of STORE_KEYS) if (typeof saved[key] === 'string') next.set(key, saved[key]);
          if (saved.config && typeof saved.config === 'object') config = saved.config;
          const o = saved.office;
          if (o && typeof o === 'object') {
            const read = { found: o.found === true, sync: o.sync === true, skin: typeof o.skin === 'string' ? o.skin : 'none' };
            officeChanged = JSON.stringify(read) !== JSON.stringify(office);
            office = read;
          }
        } catch { parsed = false; }
        // A value this page wrote after this question went out is newer than the answer.
        if (parsed) for (const [k, after] of writtenAfter) if (after >= n) { if (mem.has(k)) next.set(k, mem.get(k)); else next.delete(k); }
        // Settings changed in Windhawk since this copy started: a new copy takes over on
        // them with this state (its generation check tears this one down) and asks again
        // itself. Settings that a new copy failed to start on are not tried twice. An open
        // rename box or menu is left alone: a later answer carries the same settings.
        // The sync dialog names Outlook's skin; settings that change that skin close it
        // with nothing applied, and the new settings take over below. Settings that leave
        // the skin alone wait until the dialog is closed, as a rename box or menu does.
        if (config && syncDialog && syncNamed && skinUnder(config.skin) !== syncNamed.mine) closeSyncDialog();
        if (config && !document.querySelector('.olkt-rename, .olkt-menu, .olkt-syncback')) {
          const changed = configText(config);
          if (changed !== CONFIG_TEXT && changed !== failedConfig) {
            try { runPage({ ...config, key: S.key }, next, sent - n); return; } catch (err) {
              failedConfig = changed;
              console.warn(`outlook-refined: the changed settings did not apply (${err.message}); restart Outlook to load them`);
            }
            // A new copy that failed after taking over has already torn this one down.
            if (!current()) return;
          }
        }
        for (const [k, after] of writtenAfter) if (after <= n) writtenAfter.delete(k);
        if (again) { again = false; ask(); }
        // An answer that will not parse: a page still waiting for its first one asks again.
        if (!parsed) { if (!loaded) { clearTimeout(retry); retry = setTimeout(ask, 1000); } return; }
        if (officeChanged) { try { fillSkinBar(); } catch {} }
        // An answer usually holds nothing new: no redraw then.
        const same = loaded && next.size === mem.size && [...next].every(([k, v]) => mem.get(k) === v);
        if (same) { try { checkSyncDialog(); } catch {} return; }
        mem.clear();
        for (const [k, v] of next) mem.set(k, v);
        loaded = true;
        try { applyState(); } catch {}
        try { checkSyncDialog(); } catch {}
      };
      channel.addEventListener('message', onMessage);
      arm();
      ask();
    }
    // Outlook opens some windows (Settings, compose) ahead of time as about:blank and fills
    // them later with document.open(), which drops every listener on the window and the
    // document. The theme timer survives it and calls arm() again: adding a listener twice is
    // a no-op, and a replaced document asks for the state at once.
    // A window Outlook opened as about:blank (Settings, a popped-out compose) is not answered by
    // the mod, which answers only documents from Outlook's own hosts (its address shows the main
    // window's after document.open, but the browser still records about:blank). It shares the
    // origin of the main window that opened it, so it reads the state from that window's copy.
    const openerCopy = () => { try { const o = window.opener; return o && o !== window && o.__olkt && o.__olkt.state ? o.__olkt : null; } catch { return null; } };
    function pullOpener() {
      if (!blankStart) return false;
      let snap = null;
      try { const o = openerCopy(); snap = o && o.state(); } catch {}
      if (!snap || !Array.isArray(snap.values)) return false;
      const next = new Map();
      for (const [k, v] of snap.values) if (STORE_KEYS.includes(k) && typeof v === 'string') next.set(k, v);
      // Settings changed in Windhawk reach the opener's copy first: a new copy here takes over on
      // them, as an answer from the mod would start one.
      if (snap.config && typeof snap.config === 'object') {
        const changed = configText(snap.config);
        if (changed !== CONFIG_TEXT && changed !== failedConfig) {
          try { runPage({ ...snap.config, key: S.key }, next, 0); return true; } catch (err) {
            failedConfig = changed;
            console.warn(`outlook-refined: the changed settings did not apply (${err.message}); restart Outlook to load them`);
          }
          if (!current()) return true;
        }
      }
      const same = loaded && next.size === mem.size && [...next].every(([k, v]) => mem.get(k) === v);
      if (!same) {
        mem.clear();
        for (const [k, v] of next) mem.set(k, v);
        loaded = true;
        // Applied after the caller returns, so a pull from inside arm() never runs it midway.
        // (A pull during startup finds openerCopy not yet defined and returns false; the theme
        // tick asks again within two seconds.)
        setTimeout(() => { try { applyState(); } catch {} }, 0);
      }
      return true;
    }
    function arm() {
      if (stopped || !channel || !S.key) return;
      window.addEventListener('focus', ask);
      document.addEventListener('visibilitychange', onVisible);
      // On the document, which exists from the start; this script runs before the page
      // has an html element. Both events bubble up to it as the pointer or a drag comes in.
      document.addEventListener('mouseover', onEnter, true);
      document.addEventListener('dragenter', onEnter, true);
      // A document this copy has not seen yet (the first one, or one document.open() made) asks.
      const root = document.documentElement;
      if (root && !root.olktArmed) { root.olktArmed = true; ask(); }
    }
    return {
      arm,
      snapshot: () => (loaded ? [...mem] : null),
      getItem: key => (mem.has(key) ? mem.get(key) : null),
      setItem: (key, value) => {
        if (!loaded) return;
        mem.set(key, String(value));
        // The mod does not take writes from a window that started blank: its opener saves them.
        if (blankStart) { const o = openerCopy(); if (o && o.set) o.set(key, String(value)); return; }
        noteWrite(key);
        post('olkt-set\n' + S.key + '\n' + key + '\n' + String(value));
      },
      // The Sync with Office switch ('on-outlook', 'on-office' or 'off'). The mod keeps it in
      // Skins for Office's file, not in the store, and the state asked for next carries it.
      // False when the message cannot be sent, so the caller changes nothing.
      officeSync: value => {
        if (!loaded || blankStart) return false;
        post('olkt-set\n' + S.key + '\nolkt-office-sync\n' + value);
        ask();
        return true;
      },
      removeItem: key => {
        if (!loaded) return;
        mem.delete(key);
        if (blankStart) { const o = openerCopy(); if (o && o.set) o.set(key, null); return; }
        noteWrite(key);
        post('olkt-set\n' + S.key + '\n' + key + '\n');
      },
      stop() {
        // A copy that has been replaced saves nothing more over the one that replaced it.
        loaded = false;
        stopped = true;
        clearTimeout(retry);
        window.removeEventListener('focus', ask);
        document.removeEventListener('visibilitychange', onVisible);
        document.removeEventListener('mouseover', onEnter, true);
        document.removeEventListener('dragenter', onEnter, true);
        if (channel && onMessage) { channel.removeEventListener('message', onMessage); onMessage = null; }
      },
    };
  })();
  const stored = (key, fallback) => { try { const v = JSON.parse(store.getItem(key)); return Array.isArray(v) ? v : fallback; } catch { return fallback; } };
  // Pattern groups fill themselves with each account's folder of that name. A shipped
  // pattern, while it is left as shipped, also takes the folder of the type it names
  // (Outlook's own type for it), which is how it finds that folder in another display language.
  const SHIPPED_TYPES = new Map();
  const shipped = (id, label, match, type, more) => { SHIPPED_TYPES.set(match, type); return { id, label, match, autoLabel: true, ...more, items: [] }; };
  const DEFAULT_FAVORITES = [
    { id: 'outgoing', label: 'Outgoing', items: [
      shipped('out-drafts', 'Drafts', '^drafts( \\(.*\\))?$', 'drafts'),
      shipped('out-sent', 'Sent', '^sent items( \\(.*\\))?$', 'sentitems'),
      shipped('out-outbox', 'Outbox', '^outbox( \\(.*\\))?$', 'outbox', { folded: true }),
    ] },
    shipped('junk', 'Junk', '^(junk email|spam)( \\(.*\\))?$', 'junkemail'),
  ];
  const lower = s => String(s || '').trim().toLowerCase();
  // Accounts in the saved drag order first, then the ones that only have a label.
  // A value is the account's short label, or '' to keep Outlook's own name.
  const labels = Object.fromEntries((S.accountLabels || []).filter(a => a.account).map(a => [lower(a.account), a.label || '']));
  function orderedAccounts(order) {
    const accounts = {};
    for (const a of order) accounts[lower(a)] = labels[lower(a)] || '';
    for (const [a, label] of Object.entries(labels)) if (!(a in accounts)) accounts[a] = label;
    return accounts;
  }
  const cfg = {
    favorites: S.favoritesGroups ? stored(FAVORITES_KEY, DEFAULT_FAVORITES) : [],
    hide: (S.hiddenFolders || []).map(lower).filter(Boolean),
    accounts: orderedAccounts(stored(ACCOUNT_ORDER_KEY, [])),
    accountsHeading: S.accountsHeading || '',
    hideAccountTrees: !!S.hideAccountTrees,
    hideAddAccount: !!S.hideAddAccount,
    compose: (S.composeButtons || []).filter(c => c.account && c.label).map(c => ({ account: lower(c.account), label: c.label, color: c.color || '#0f6cbd' })),
    paneWidth: Number(S.paneWidth) || 0, // 0 = Outlook's own width
    calendar: { paneWidth: Number(S.calendarPaneWidth) || 0, labels, mergeAt: S.overlapLayout === 'cascade' ? Infinity : Number(S.mergeAt) || 3 },
    calendarOverlap: S.overlapLayout !== 'none',
    readingWidth: S.readingWidth || '',
    hideRibbonGroupLabels: !!S.hideRibbonGroupLabels,
    snooze: S.snoozeChoices !== false,
    fromSwitch: S.fromSwitch !== false,
    skin: typeof S.skin === 'string' ? S.skin : '',
    agenda: S.agenda !== false,
    agendaDays: Math.max(1, Math.min(14, Number(S.agendaDays) || 3)),
    monthHeatMap: S.monthHeatMap !== false,
    otherCard: !!S.otherCard,
    print: {
      compactHeader: S.printCompactHeader !== false,
      fit: ['none', 'overflow', 'always'].includes(S.printFit) ? S.printFit : 'overflow',
      keepWhole: S.printKeepChartsWhole !== false,
      quoted: ['show', 'lighten', 'hide'].includes(S.printQuotedReplies) ? S.printQuotedReplies : 'lighten',
    },
  };
  // Folders with no "(address)" suffix belong to the primary account. Outlook lists
  // the primary account's tree first, so its root names it; the setting overrides.
  // Read each time, never cached: the tree can show placeholders while Outlook starts.
  function primary() {
    if (S.primaryAccount) return lower(S.primaryAccount);
    const root = document.querySelector(ACCT_ROOT);
    return lower(root && root.getAttribute('data-folder-name'));
  }
  // With several accounts Outlook usually suffixes every account's folders, the
  // primary's too; the plain name is the fallback for the primary only.
  // In another display language the inbox has another name, so it is the inbox-type row
  // carrying the account's address (or, for the primary, the one with none).
  const inboxOf = account => {
    const suffixed = `inbox (${account})`;
    if (document.querySelector(row(suffixed))) return suffixed;
    const inboxes = [...document.querySelectorAll('[role="treeitem"][data-folder-name]')]
      .filter(r => (folderData(r) || {}).type === 'inbox').map(r => r.getAttribute('data-folder-name'));
    const own = inboxes.find(n => lower(n).endsWith(`(${account})`));
    if (own) return own;
    if (account !== primary()) return suffixed;
    return inboxes.find(n => !/\([^()]+@[^()]+\)$/.test(n)) || 'inbox';
  };
  let folds = {};
  try { folds = JSON.parse(store.getItem(FOLD_KEY) || '{}'); } catch {}
  let paneWidth = 0;
  try { paneWidth = Number(store.getItem(WIDTH_KEY)) || 0; } catch {}
  if (!S.resizablePane) paneWidth = 0;
  paneWidth = paneWidth || cfg.paneWidth;

  const q = s => '"' + CSS.escape(s) + '"';
  // Outlook's parts are found by hooks that hold in every display language (data-app-section,
  // data-test-id, ids, or our own marker), each with its English label kept as a fallback
  // inside :is(), which leaves the specificity of every rule as it was.
  // The folder pane: the region that holds Outlook's NavigationPane block (marked in ensure()).
  const PANE = ':is([role="region"][aria-label="Navigation pane"], [data-olkt-pane])';
  // Outlook's New button: by its English label, else by its ribbon id.
  const newButton = () => document.querySelector('[data-app-section="Ribbon"] button[aria-label="New"]')
    || document.querySelector('[data-app-section="Ribbon"] button[data-unique-id="Ribbon-588"]');
  const ACCT_ROOT = '[role="treeitem"][aria-level="1"][id^="primaryMailboxRoot"]';
  const ACCT_LIST = `div:has(> div > ${ACCT_ROOT})`;
  const FAVS = '[data-olkt-favs]';
  const row = f => `[role="treeitem"][data-folder-name=${q(f)}]`;
  // Favorites rules are scoped to the Favorites list: the same folder also
  // appears in its account's tree, which must keep its real name.
  const favRow = f => `${FAVS} > div > ${row(f)}`;
  const favWrap = f => `${FAVS} > div:has(> ${row(f)})`;
  const sleep = ms => new Promise(r => setTimeout(r, ms));

  // ==== favorites tree: groups ({id, label, items}) holding folders ({folder, label}) ====
  const isGroup = n => Array.isArray(n.items);
  function walk(items, fn, depth = 0, parent = null, hidden = false) {
    items.forEach((n, index) => {
      fn(n, { depth, parent, index, hidden });
      if (isGroup(n)) walk(n.items, fn, depth + 1, n, hidden || !!folds[n.id]);
    });
  }
  function locate(target) {
    let found = null;
    walk(cfg.favorites, (n, ctx) => { if (n === target) found = ctx; });
    return found && { ...found, siblings: found.parent ? found.parent.items : cfg.favorites };
  }
  function findFolder(folder) {
    let found = null;
    walk(cfg.favorites, n => { if (!isGroup(n) && n.folder === folder) found = n; });
    return found;
  }
  function findGroup(id) {
    let found = null;
    walk(cfg.favorites, n => { if (isGroup(n) && n.id === id) found = n; });
    return found;
  }
  const groups = () => { const out = []; walk(cfg.favorites, (n, ctx) => { if (isGroup(n)) out.push({ n, depth: ctx.depth }); }); return out; };
  for (const { n } of groups()) if (!(n.id in folds)) folds[n.id] = !!n.folded;
  // The account trees fold under one "All folders" header, collapsed until opened.
  const ACCOUNTS = '__accounts';
  if (!(ACCOUNTS in folds)) folds[ACCOUNTS] = true;

  // Groups with a "match" pattern fill themselves with every favorite whose name
  // matches (for example each account's Drafts), labeled by account. Computed on
  // every render, never saved, so Outlook renaming "Sent Items" to
  // "Sent Items (account)" when a second one is added needs no config change.
  // A favorite's name carries its address only while another account has a favorite
  // of the same name, so a lone one is read from the mailbox its row was drawn for.
  // Only the row and the component just above it: further up sits the Favorites
  // root, whose mailbox is some other account's. A node kept from an earlier render
  // can still point at the older fiber, so only the one drawn with this name counts.
  function rowAccount(el) {
    return drawnProp(el, 'mailboxInfo', 2, b => lower(b.mailboxSmtpAddress));
  }
  // The fiber React last committed for a DOM node. The node keeps a pointer to the fiber it
  // was created with, which after an update can be the stale half of the pair; the committed
  // half is the one whose props are the node's current props.
  function liveFiber(el) {
    const keys = Object.keys(el);
    const fk = keys.find(k => k.startsWith('__reactFiber$')), pk = keys.find(k => k.startsWith('__reactProps$'));
    const f = fk && el[fk];
    if (!f) return null;
    return pk && f.alternate && f.memoizedProps !== el[pk] && f.alternate.memoizedProps === el[pk] ? f.alternate : f;
  }
  function drawnFiber(el) {
    const name = el.getAttribute('data-folder-name');
    const drawn = f => f && f.memoizedProps && f.memoizedProps['data-folder-name'] === name;
    let f = liveFiber(el);
    if (!drawn(f)) f = f && f.alternate;
    return drawn(f) ? f : null;
  }
  // A prop from the row's React fiber or the `depth - 1` components above it, read through
  // `pick`, which returns '' for a value it cannot use. Only the fiber drawn with the row's
  // current name counts.
  function drawnProp(el, prop, depth, pick) {
    try {
      for (let f = drawnFiber(el), i = 0; f && i < depth; f = f.return, i++) {
        const v = f.memoizedProps && f.memoizedProps[prop];
        const got = v ? pick(v) : '';
        if (got) return got;
      }
    } catch {}
    return '';
  }
  // A folder row as Outlook's data has it, in any display language: its well-known type
  // ('inbox', 'drafts', 'sentitems', 'outbox', 'junkemail' and so on, '' for the user's own
  // folders), its item and unread counts, and its name as the row's tooltip gives it. Null
  // when the row was not drawn from that data (then the English title is read instead).
  function folderData(el) {
    try {
      for (let f = drawnFiber(el), i = 0; f && i < 3; f = f.return, i++) {
        const p = f.memoizedProps;
        if (p && typeof p.distinguishedFolderId === 'string')
          return { type: p.distinguishedFolderId, total: p.totalCount, unread: p.unreadCount, name: typeof p.tooltipNameContent === 'string' ? p.tooltipNameContent : '' };
      }
    } catch {}
    return null;
  }
  function accountOf(name, el) {
    const m = /\(([^()]+@[^()]+)\)$/.exec(name);
    return (m ? m[1] : rowAccount(el) || primary()).toLowerCase();
  }
  function favoriteRows() {
    const list = favoritesList();
    return list ? [...list.querySelectorAll(':scope > div > [role="treeitem"]')] : [];
  }
  function favoriteNames() {
    return favoriteRows().map(t => t.getAttribute('data-folder-name')).filter(Boolean);
  }
  // Group patterns, compiled once per pattern string. A pattern that does not compile
  // matches nothing (one console warning) instead of stopping every tweak.
  const NEVER = /(?!)/;
  const patterns = new Map();
  function pattern(src) {
    let re = patterns.get(src);
    if (!re) {
      try { re = new RegExp(src, 'i'); } catch (err) {
        console.warn(`outlook-refined: group match ${JSON.stringify(src)} is not a valid pattern (${err.message}); it matches nothing`);
        re = NEVER;
      }
      patterns.set(src, re);
    }
    return re;
  }
  // Whether a group's pattern takes a favorite: by its name, or by its type (see SHIPPED_TYPES).
  function takes(group, name, el) {
    if (!group.match || !name) return false;
    if (pattern(group.match).test(name)) return true;
    const type = SHIPPED_TYPES.get(group.match);
    if (!type) return false;
    el = el || document.querySelector(favRow(name));
    return !!el && (folderData(el) || {}).type === type;
  }
  function matchedIn(group) {
    if (!group.match) return [];
    const hidden = new Set(cfg.hide);
    const accountKeys = Object.keys(cfg.accounts || {}); // current, so a drag reorders these too
    return favoriteRows()
      .map(el => ({ el, name: el.getAttribute('data-folder-name') }))
      .filter(({ el, name }) => name && takes(group, name, el) && !hidden.has(name) && !findFolder(name))
      .map(({ el, name }) => {
        const acct = accountOf(name, el);
        return { name, rank: accountKeys.indexOf(acct), label: group.autoLabel ? (cfg.accounts[acct] || acct || name) : undefined };
      })
      .sort((a, b) => (a.rank < 0 ? 99 : a.rank) - (b.rank < 0 ? 99 : b.rank));
  }
  const matchesAnyGroup = name => groups().some(({ n: g }) => takes(g, name));

  function save() {
    // Saved by the mod, per PC; other open Outlook windows read it when they next start.
    try {
      if (S.favoritesGroups) store.setItem(FAVORITES_KEY, JSON.stringify(cfg.favorites));
      store.setItem(ACCOUNT_ORDER_KEY, JSON.stringify(Object.keys(cfg.accounts)));
    } catch {}
    render();
  }

  // ==== CSS ====
  let fs;

  // How far the favorites list sits inside the pane. The agenda is positioned against the
  // pane, so without this it lines up with nothing: the list is inside Outlook's own
  // scrolling container, which is inset on both sides and gives up another 8px or so to its
  // scrollbar. Measured live rather than assumed, because both depend on the pane width and
  // on how the viewer's scrollbars are drawn. The fallbacks are what a default pane measures.
  function agendaInsets() {
    // 8 on both sides: what a default pane measures once the gutter above is released. The
    // old 24 on the right described the layout before that, and left the agenda's contents
    // 16px short of the rows above on any pass that fell back.
    const fallback = { left: 8, right: 8 };
    const pane = document.querySelector(PANE);
    const list = document.querySelector(FAVS);
    if (!pane || !list) return fallback;
    const p = pane.getBoundingClientRect();
    const l = list.getBoundingClientRect();
    if (!p.width || !l.width) return fallback;
    const left = Math.round(l.left - p.left);
    const right = Math.round(p.right - l.right);
    // A collapsing pane, or a list Outlook is still building, measures as nonsense.
    if (left < 0 || right < 0 || left > 60 || right > 60) return fallback;
    return { left, right };
  }

  let lastInset = null;
  function buildCss() {
    const inset = agendaInsets();
    lastInset = inset;
    // Read Outlook's label size once the tree exists, before rename rules zero it.
    // A row a rename rule already zeroed reads 0px, so take the first one that is not.
    const label = [...document.querySelectorAll('[role="treeitem"] > span')].find(s => parseFloat(getComputedStyle(s).fontSize) > 0);
    if (!fs && label) fs = getComputedStyle(label).fontSize;
    const size = fs || '14px';
    const out = [];
    out.push(`${PANE}{position:relative}`);
    // No width set and never resized: the pane keeps Outlook's own width.
    if (paneWidth) out.push(`${PANE}{width:var(--olkt-pane-w)!important;min-width:var(--olkt-pane-w)!important;max-width:var(--olkt-pane-w)!important}`);
    out.push(`${PANE} [role="treeitem"]{max-width:100%;box-sizing:border-box}`);
    out.push(`.olkt-resize{position:absolute;top:0;right:-3px;width:6px;height:100%;cursor:col-resize;z-index:20}`);
    out.push(`.olkt-resize:hover,.olkt-resize.dragging{background:var(--colorBrandStroke1,#4aa3f0);opacity:.6}`);

    if (cfg.hideAccountTrees) {
      out.push(`${PANE} div:has(> [role="treeitem"][aria-level="1"]:not([data-folder-name="favorites"], [id="favoritesRoot"])){display:none!important}`);
      out.push(`${PANE} div:has(> ${row('add account')}){display:none!important}`);
    }
    for (const [acct, name] of Object.entries(cfg.accounts || {})) {
      if (!name) continue;
      for (const r of [`${PANE} [role="treeitem"][aria-level="1"][data-folder-name=${q(acct)}] > span:first-of-type`,
                       `${PANE} [role="treeitem"][data-olkt-acct=${q(acct)}] > span:first-of-type`,
                       // A shared mailbox's root draws its name one wrapper deeper.
                       `${PANE} [role="treeitem"][aria-level="1"]:not([id^="primaryMailboxRoot"])[data-olkt-acct=${q(acct)}] > div > div > span:first-child`]) {
        out.push(`${r}{font-size:0!important}`, `${r}::after{content:${JSON.stringify(name)};font-size:${size}}`);
      }
    }
    if (cfg.accountsHeading && folds[ACCOUNTS]) {
      out.push(`${PANE} div:has(> [role="treeitem"][aria-level="1"]:not([data-folder-name="favorites"], [id="favoritesRoot"])){display:none!important}`);
      out.push(`${PANE} div:has(> ${row('add account')}){display:none!important}`);
    }
    if (cfg.hideAddAccount) out.push(`${PANE} div:has(> ${row('add account')}){display:none!important}`);
    // Account order follows the "accounts" list; dragging an account rewrites it.
    out.push(`${ACCT_LIST}{display:flex!important;flex-direction:column}`);
    out.push(`${ACCT_LIST} > div{order:50}`);
    out.push(`${ACCT_LIST} > .olkt-accounts{order:0}`);
    Object.keys(cfg.accounts || {}).forEach((acct, i) => {
      out.push(`${ACCT_LIST} > div:has(> [role="treeitem"][aria-level="1"][data-folder-name=${q(acct)}]){order:${i + 1}}`);
    });
    out.push(`.olkt-acct-drop{position:fixed;z-index:100000;height:2px;background:var(--colorBrandStroke1,#4aa3f0);pointer-events:none}`);
    out.push(`${ACCT_LIST}.olkt-dragging [role="treeitem"][aria-level="1"]{cursor:grabbing}`);
    out.push(`[data-olkt-favs].olkt-dragging [role="treeitem"]{cursor:grabbing}`);
    out.push(`.olkt-head.olkt-accounts{margin-top:10px;padding-left:12px;border-top:1px solid var(--colorNeutralStroke2,#3a3a3a);border-radius:0;height:32px}`);
    // Folder-pane headers follow Outlook's folder text size, a step below the rows.
    out.push(`[data-olkt-favs] > .olkt-head, .olkt-head.olkt-accounts{font-size:calc(${size} * .85)}`);
    out.push(`[data-olkt-favs] > .olkt-head{height:calc(${size} * 1.85)}`);

    // Favorites: our compose bar first, then anything not yet placed (in Outlook's
    // order, at top level, so a new install keeps every existing favorite in view),
    // then the tree in order.
    out.push(`${FAVS} > div{order:0}`);
    out.push(`${FAVS} > .olkt-compose{order:-1}`);
    for (const f of cfg.hide) out.push(`${favWrap(f)}{display:none!important}`);
    let n = 0;
    const folder = (name, label, depth, hidden) => {
      out.push(`${favWrap(name)}{order:${++n}}`);
      out.push(`${favRow(name)}{padding-left:${12 + depth * 12}px!important}`);
      if (label) {
        out.push(`${favRow(name)} > span:first-of-type{font-size:0!important}`);
        out.push(`${favRow(name)} > span:first-of-type::after{content:${JSON.stringify(label)};font-size:${size}}`);
      }
      if (hidden) out.push(`${favWrap(name)}{display:none!important}`);
    };
    const emit = (items, depth, hidden) => {
      for (const node of items) {
        if (!isGroup(node)) { folder(node.folder, node.label, depth, hidden); continue; }
        const h = `${FAVS} > .olkt-head[data-group=${q(node.id)}]`;
        out.push(`${h}{order:${++n};padding-left:${12 + depth * 12}px}`);
        if (hidden) out.push(`${h}{display:none!important}`);
        const inner = hidden || !!folds[node.id];
        emit(node.items, depth + 1, inner);
        for (const m of matchedIn(node)) folder(m.name, m.label, depth + 1, inner);
      }
    };
    emit(cfg.favorites, 0, false);

    out.push(`.olkt-head{all:unset;box-sizing:border-box;display:flex;align-items:center;gap:8px;height:26px;width:100%;cursor:pointer;font-size:12px;font-weight:600;letter-spacing:.04em;color:var(--colorNeutralForeground3,#a3a3a3);border-radius:4px}`);
    out.push(`.olkt-head:hover{background:var(--colorNeutralBackground1Hover,#333);color:var(--colorNeutralForeground1,#e6e6e6)}`);
    out.push(`.olkt-head:focus-visible{outline:2px solid var(--colorBrandStroke1,#4aa3f0)}`);
    out.push(`.olkt-head .olkt-chev{flex:none;width:6px;height:6px;border-right:1.5px solid currentColor;border-bottom:1.5px solid currentColor;transform:rotate(45deg) translate(-2px,-1px)}`);
    out.push(`.olkt-head[aria-expanded="false"] .olkt-chev{transform:rotate(-45deg)}`);
    out.push(`.olkt-head .olkt-lbl{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}`);
    out.push(`.olkt-head .olkt-sum{margin-left:auto;margin-right:8px}`);
    out.push(`.olkt-head .olkt-sum:not(:empty){min-width:18px;height:18px;padding:0 6px;box-sizing:border-box;border-radius:9px;display:inline-flex;align-items:center;justify-content:center;font-size:11px;font-weight:700;letter-spacing:0;color:var(--colorNeutralForegroundOnBrand,#fff);background:var(--colorBrandBackground,#0f6cbd)}`);
    out.push(`.olkt-head .olkt-stale{flex:none;margin-left:6px;padding:0 4px;border:1px solid currentColor;border-radius:4px;font-size:9.5px;line-height:13px;font-weight:600;letter-spacing:0;text-transform:none;color:var(--colorStatusWarningForeground1,#f7a35c)}`);
    out.push(`.olkt-compose{display:flex;gap:6px;padding:2px 8px 8px 4px}`);
    out.push(`.olkt-compose button{all:unset;cursor:pointer;flex:1;display:flex;align-items:center;justify-content:center;gap:5px;font-size:12px;font-weight:600;padding:5px 0;border-radius:4px;color:#fff}`);
    out.push(`.olkt-compose button i{font-size:16px;line-height:1;color:#fff;display:inline-flex}`);
    out.push(`.olkt-compose button:hover{filter:brightness(1.15)}`);
    out.push(`.olkt-compose button:focus-visible{outline:2px solid var(--colorBrandStroke1,#4aa3f0);outline-offset:1px}`);
    out.push(`.olkt-menu{position:fixed;z-index:100000;min-width:190px;padding:4px;background:var(--colorNeutralBackground1,#292929);border:1px solid var(--colorNeutralStroke1,#474747);border-radius:6px;box-shadow:0 8px 24px rgba(0,0,0,.45);font-size:13px;color:var(--colorNeutralForeground1,#e6e6e6)}`);
    out.push(`.olkt-menu button{all:unset;box-sizing:border-box;display:block;width:100%;padding:6px 12px;border-radius:4px;cursor:pointer;white-space:nowrap}`);
    out.push(`.olkt-menu button:hover,.olkt-menu button:focus-visible{background:var(--colorNeutralBackground1Hover,#383838)}`);
    out.push(`.olkt-menu button:disabled{opacity:.4;cursor:default}`);
    out.push(`.olkt-menu .olkt-sep{height:1px;margin:4px 6px;background:var(--colorNeutralStroke2,#3a3a3a)}`);
    out.push(`.olkt-menu .olkt-sub{padding:6px 12px 2px;font-size:11px;letter-spacing:.06em;color:var(--colorNeutralForeground3,#a3a3a3)}`);
    out.push(`.olkt-tree{box-sizing:border-box!important;max-height:100%!important;overflow-y:auto!important;overflow-x:hidden!important;scrollbar-width:auto!important;scrollbar-color:auto!important}`);
    // The element holding the tree reserves a scrollbar gutter it never draws in: measured on
    // a live pane it keeps 18px while its own overflow is hidden, so the folder names were
    // squeezed into 163px of a 197px pane. Releasing the reservation hands those pixels back
    // and leaves only the tree's real scrollbar. Keyed on Outlook's own role rather than on
    // the olkt-tree class, which layoutAgenda only adds once the agenda has drawn, so the
    // width would otherwise come back for nobody but the few who turn the agenda on.
    out.push(`${PANE} div:has(> [role="tree"]){scrollbar-gutter:auto!important}`);
    // A scrollbar like Outlook's own: thin, no arrows, a rounded thumb in the theme's stroke
    // color, shown while the pointer is over the tree. (scrollbar-width or scrollbar-color
    // would switch these ::-webkit-scrollbar rules off, so neither is set.)
    out.push(`.olkt-tree::-webkit-scrollbar{width:8px}`);
    out.push(`.olkt-tree::-webkit-scrollbar-button{display:none;height:0}`);
    // The track stops at the agenda's top edge, so the thumb never slides under it.
    out.push(`.olkt-tree::-webkit-scrollbar-track{background:transparent;margin-bottom:var(--olkt-cover,0px)}`);
    out.push(`.olkt-tree::-webkit-scrollbar-thumb{background-color:transparent;border:2px solid transparent;border-radius:4px;background-clip:padding-box}`);
    out.push(`.olkt-tree:hover::-webkit-scrollbar-thumb{background-color:var(--colorNeutralStroke1,#666)}`);
    out.push(`.olkt-tree::-webkit-scrollbar-thumb:hover{background-color:var(--colorNeutralStroke1Hover,#888)}`);
    out.push(`.olkt-tree > .customScrollBar{flex:none!important;height:auto!important;max-height:none!important;min-height:0!important;overflow:visible!important}`);
    // The contents line up with the favorites list above, not with the pane: the list sits
    // inside Outlook's own scrolling container, which is inset from the pane and gives up
    // more to its scrollbar. Measured against a live pane, that left the agenda 8px wider on
    // the left and 24px wider on the right than the rows above it, so no edge lined up.
    // The insets go in the padding rather than in left/right, so the box still spans the pane
    // and its opaque background still covers everything scrolling underneath, including rows
    // wider than the favorites list. The divider is a flex item and follows the content box;
    // the grip is absolutely positioned and stays full width.
    out.push(`.olkt-agenda{position:absolute;left:0;right:2px;bottom:0;z-index:15;box-sizing:border-box;display:flex;flex-direction:column;padding:0 ${Math.max(0, inset.right - 2)}px 6px ${inset.left}px;font-size:12px;color:var(--colorNeutralForeground1,#e6e6e6)}`);
    // Outlook hides the pane by sliding its own tree out; ours would stay behind.
    out.push(`:is(html[data-olkt-nav-hidden], body:has(button[aria-label="Show navigation pane"])) ${PANE} :is(.olkt-agenda,.olkt-resize){display:none}`);
    out.push(`.olkt-agenda::before{content:"";flex:none;height:1px;margin:0;background:var(--colorNeutralStroke2,#3a3a3a)}`);
    out.push(`.olkt-agenda-grip{position:absolute;left:0;right:0;top:-3px;height:7px;cursor:row-resize;z-index:2}`);
    out.push(`.olkt-agenda-grip:hover{background:var(--colorBrandStroke1,#4aa3f0);opacity:.5}`);
    out.push(`.olkt-feed{flex:1;min-height:0;overflow-y:auto;scrollbar-width:thin;scrollbar-color:transparent transparent}`);
    out.push(`.olkt-feed:hover{scrollbar-color:var(--colorNeutralStroke1,#555) transparent}`);
    out.push(`.olkt-agenda .olkt-head.olkt-allday{height:22px;margin-left:12px;width:calc(100% - 12px);font-size:11px;letter-spacing:0;font-weight:400}`);
    out.push(`.olkt-agenda .olkt-head{margin-top:2px}`);
    out.push(`.olkt-month{flex:none;padding:4px 0 6px 12px}`);
    out.push(`.olkt-month-bar{display:flex;align-items:center;justify-content:space-between;padding:0 0 4px}`);
    out.push(`.olkt-month-title{all:unset;cursor:pointer;flex:1;text-align:center;font-size:12px;font-weight:700;color:var(--colorNeutralForeground1,#e6e6e6)}`);
    out.push(`.olkt-month-nav{all:unset;cursor:pointer;width:22px;height:20px;border-radius:4px;text-align:center;font-size:16px;line-height:18px;color:var(--colorNeutralForeground3,#a3a3a3)}`);
    out.push(`.olkt-month-nav:hover,.olkt-month-title:hover{color:var(--colorNeutralForeground1,#fff);background:var(--colorNeutralBackground1Hover,#333)}`);
    out.push(`.olkt-cell{all:unset;cursor:pointer;text-align:center}`);
    out.push(`.olkt-cell:hover{outline:1px solid var(--colorNeutralStroke1,#666)}`);
    out.push(`.olkt-cell.picked{outline:1.5px solid var(--colorBrandStroke1,#4aa3f0)}`);
    out.push(`.olkt-back{all:unset;cursor:pointer;margin:6px 0 0 12px;font-size:11px;color:var(--colorBrandForeground1,#4aa3f0)}`);
    out.push(`.olkt-month-nav:focus-visible,.olkt-month-title:focus-visible,.olkt-cell:focus-visible,.olkt-back:focus-visible{outline:2px solid var(--colorBrandStroke1,#4aa3f0)}`);
    out.push(`.olkt-month-grid{display:grid;grid-template-columns:repeat(7,1fr);gap:2px;text-align:center;font-size:11px;font-variant-numeric:tabular-nums}`);
    out.push(`.olkt-dow{color:var(--colorNeutralForeground3,#a3a3a3);font-size:10px}`);
    out.push(`.olkt-cell{border-radius:4px;line-height:20px;color:var(--colorNeutralForeground1,#e6e6e6)}`);
    out.push(`.olkt-cell.h1{background:rgba(51,173,173,.18)}`);
    out.push(`.olkt-cell.h2{background:rgba(51,173,173,.34)}`);
    out.push(`.olkt-cell.h3{background:rgba(51,173,173,.52)}`);
    out.push(`.olkt-cell.h4{background:rgba(51,173,173,.72)}`);
    out.push(`.olkt-cell.out{color:var(--colorNeutralForeground4,#6b6b6b)}`);
    out.push(`.olkt-cell.today{font-weight:800;color:var(--colorNeutralForeground1,#fff);box-shadow:inset 0 0 0 1.5px var(--colorNeutralForeground1,#fff)}`);
    out.push(`.olkt-agenda .olkt-day{position:sticky;top:0;z-index:1;display:flex;align-items:center;gap:8px;margin:10px 0 2px 12px;padding:3px 0;background:var(--olkt-pane-bg,#1f1f1f);font-size:10.5px;font-weight:700;letter-spacing:.08em;text-transform:uppercase;color:var(--colorBrandForeground1,#4aa3f0)}`);
    out.push(`.olkt-agenda .olkt-day::after{content:"";flex:1;height:1px;background:var(--colorNeutralStroke1,#474747)}`);
    out.push(`.olkt-ev{display:grid;grid-template-columns:3px 1fr auto;gap:1px 8px;align-items:center;margin:4px 0 0 12px;line-height:1.3}`);
    out.push(`.olkt-ev::before{content:"";grid-row:1 / span 2;align-self:stretch;border-radius:2px;background:var(--olkt-ev-color,#4aa3f0)}`);
    out.push(`.olkt-ev b{font-weight:600;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;grid-column:2}`);
    out.push(`.olkt-repwrap{display:inline-flex;vertical-align:-2px;margin-right:4px;color:var(--colorNeutralForeground3,#a3a3a3)}`);
    out.push(`.olkt-rep{width:12px;height:12px;fill:none;stroke:currentColor;stroke-width:1.4;stroke-linecap:round;stroke-linejoin:round}`);
    out.push(`.olkt-ev small{grid-column:2;color:var(--colorNeutralForeground3,#a3a3a3);font-size:11px;font-variant-numeric:tabular-nums;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}`);
    out.push(`.olkt-ev.free b{font-weight:400;color:var(--colorNeutralForeground2,#c8c8c8)}`);
    out.push(`.olkt-join{all:unset;cursor:pointer;grid-column:3;grid-row:1 / span 2;width:22px;height:22px;margin-right:6px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;background:#5b5fc7}`);
    out.push(`.olkt-join svg{width:13px;height:13px;fill:#fff}`);
    out.push(`.olkt-join[data-kind="Zoom"]{background:#0b5cff}`);
    out.push(`.olkt-join[data-kind="Meet"]{background:#1e8e3e}`);
    out.push(`.olkt-join[data-kind="Webex"]{background:#07a0a8}`);
    out.push(`.olkt-join:hover{filter:brightness(1.15)}`);
    out.push(`.olkt-join:focus-visible{outline:2px solid var(--colorBrandStroke1,#4aa3f0)}`);
    out.push(`.olkt-join.soon{box-shadow:0 0 0 2px var(--olkt-pane-bg,#1f1f1f),0 0 0 4px #6bd18a}`);
    out.push(`.olkt-agenda .olkt-none{margin:4px 0 0 12px;color:var(--colorNeutralForeground3,#a3a3a3)}`);
    out.push(`.olkt-rename{position:fixed;z-index:100001;box-sizing:border-box;font:inherit;font-size:13px;padding:2px 6px;color:var(--colorNeutralForeground1,#e6e6e6);background:var(--colorNeutralBackground3,#1f1f1f);border:1px solid var(--colorBrandStroke1,#4aa3f0);border-radius:4px;outline:none}`);
    calendarCss(out);
    readingCss(out);
    printCss(out);
    otherCss(out);
    // Ribbon: drop the group-name row (New, Delete, Respond...) under the buttons.
    // Every ribbon container has a fixed height (92px inside, 100px outside); take the
    // label row's 16px off each so the space is really freed.
    if (cfg.hideRibbonGroupLabels !== false) {
      // Scoped to #RibbonRoot: the class prefixes are generic enough to exist elsewhere.
      out.push(`#RibbonRoot [role="group"] [class*="groupLabelContainer-"]{display:none!important}`);
      out.push(`#RibbonRoot :is(#BottomBar,#BottomBar > div,[role="toolbar"][class*="outerContainer-"],[role="toolbar"][class*="outerContainer-"] [role="tabpanel"],[class*="tabContentContainer-"],[class*="tabContentContainer-"] > div,[class*="resizeGroup-"],[class*="resizeGroup-"] > div){height:84px!important;min-height:0!important}`);
      out.push(`#RibbonRoot :is([class*="resizeGroup-"] > div > div,[class*="bottomBarContainer-"],[class*="groupContainer-"],[class*="groupContainer-"] > div,[role="group"]:has([class*="groupLabelContainer-"]),[role="group"] > [class*="container-"]){height:76px!important;min-height:0!important}`);
    }
    // Snooze presets that make way for the snooze choices.
    if (cfg.snooze) out.push('[data-olkt-snz-hide]{display:none!important}');
    out.push(skinBarCss());
    // Outlook's notices (Moved to, Deleted, with Undo) sit in the message list column but run past
    // its edge when the list is narrow, and the reading pane, drawn later, covered their end.
    out.push(`.fui-Toaster{z-index:1000}`);
    return out.join('\n');
  }

  // ==== favorites list, compose bar, headers ====
  // Only through Outlook's own Favorites item: guessing from a folder name can
  // land in an account tree, which has folders with the same names.
  function favoritesList() {
    // By its English name or its id: the name is translated in other display languages.
    const fav = document.querySelector('[role="treeitem"][aria-level="1"]:is([data-folder-name="favorites"], #favoritesRoot)');
    const list = fav && fav.nextElementSibling && fav.nextElementSibling.firstElementChild;
    return list && list.querySelector(':scope > div > [role="treeitem"]') ? list : null;
  }

  // Windows counts a second click inside 500ms as a double; 400 covers it without blocking
  // someone deliberately pressing the same control twice.
  const DOUBLE_MS = 400;
  function onPress(el, fn) {
    let lastAt = -Infinity;
    // Act on press, not click: Outlook's focus manager re-renders the tree
    // between press and release, so a click event often never arrives.
    el.addEventListener('pointerdown', ev => {
      if (ev.button !== 0) return;
      ev.preventDefault();
      ev.stopPropagation();
      // Still swallowed, but not acted on twice. Running again would re-click Outlook's tile
      // and toggle the card the first press opened back shut, which is what made a
      // double-click look like it did nothing. A double-click now behaves as a single one.
      // Timing, not ev.detail: on a pointerdown detail is 0 by spec, whatever the click
      // count, so a detail test here never fires. (It does fire for CDP's synthetic events,
      // which is how a test of this passed while real double-clicks stayed broken.)
      const now = ev.timeStamp || performance.now();
      if (now - lastAt < DOUBLE_MS) return;
      lastAt = now;
      fn();
    });
    el.addEventListener('click', ev => ev.stopPropagation());
    // The second press of a double-click reaches whatever sits under the control. On the
    // calendar that is Outlook's day grid, which reads a double-click as "new event here"
    // and opens a blank form. The first press has already acted, so swallow the pair.
    el.addEventListener('dblclick', ev => { ev.preventDefault(); ev.stopPropagation(); });
    el.addEventListener('keydown', ev => {
      if (ev.key === 'Enter' || ev.key === ' ') { ev.preventDefault(); ev.stopPropagation(); fn(); }
    });
  }

  // Select the account's inbox, wait for Outlook to switch, then press New:
  // new mail uses the account of the folder being viewed, so From starts right.
  async function composeFrom(folder) {
    const target = document.querySelector(row(folder));
    if (!target) return;
    if (target.getAttribute('aria-selected') !== 'true') {
      target.click();
      for (let i = 0; i < 40 && target.getAttribute('aria-selected') !== 'true'; i++) await sleep(50);
      await sleep(250);
    }
    const newBtn = newButton();
    if (newBtn) newBtn.click();
  }

  // Writes that skip unchanged values: each real write wakes the MutationObserver again.
  function setText(n, text) { if (n.textContent !== text) n.textContent = text; }
  function setAttr(n, name, value) { if (n.getAttribute(name) !== value) n.setAttribute(name, value); }

  function ensureCompose(list) {
    if (!cfg.compose || !cfg.compose.length) return;
    const existing = list.querySelector(':scope > .olkt-compose');
    if (existing) {
      if (!existing.querySelector('button:not(:has(> i))')) return; // every button has its icon
      // At startup the ribbon may not have its icon yet; add it once it exists.
      const nb = newButton(), late = nb && nb.querySelector('i[data-icon-name]');
      if (late) existing.querySelectorAll('button').forEach(b => { if (!b.querySelector('i')) b.prepend(late.cloneNode(true)); });
      return;
    }
    const bar = document.createElement('div');
    bar.className = 'olkt-compose';
    // Same compose icon as Outlook's own New button.
    const nb = newButton(), icon = nb && nb.querySelector('i[data-icon-name]');
    for (const c of cfg.compose) {
      const b = document.createElement('button');
      b.type = 'button';
      if (icon) b.appendChild(icon.cloneNode(true));
      const t = document.createElement('span');
      t.textContent = c.label;
      b.appendChild(t);
      b.title = `New email from ${c.account}`;
      b.style.background = c.color;
      // Resolved on press: the primary account is read from the folder tree.
      onPress(b, () => composeFrom(inboxOf(c.account)));
      bar.appendChild(b);
    }
    list.appendChild(bar);
  }

  // The count Outlook shows on each row, summed across a group, its subgroups and its
  // pattern-matched folders, from the row's data, else its English title ("... - 42 items
  // (3 unread)"). Drafts and Outbox show their item count (Outlook's "[2]") rather than unread.
  const ITEM_COUNT_FOLDER = /^(drafts|outbox)\b/i;
  const ITEM_COUNT_TYPES = ['drafts', 'outbox'];
  function unreadIn(group) {
    const names = [];
    const collect = g => {
      for (const n of g.items) { if (isGroup(n)) collect(n); else names.push(n.folder); }
      for (const m of matchedIn(g)) names.push(m.name);
    };
    collect(group);
    let total = 0;
    for (const name of names) {
      const el = document.querySelector(favRow(name));
      const d = el && folderData(el);
      if (d && typeof d.total === 'number' && typeof d.unread === 'number') { total += ITEM_COUNT_TYPES.includes(d.type) ? d.total : d.unread; continue; }
      const title = (el && el.getAttribute('title')) || '';
      let m = ITEM_COUNT_FOLDER.test(name) ? /([\d,]+) items?\b/.exec(title) : /\(([\d,]+) unread\)/.exec(title);
      // Fallback for item counts: the "[2]" Outlook draws on the row itself.
      if (!m && el && ITEM_COUNT_FOLDER.test(name)) {
        const badge = [...el.querySelectorAll('span, div')].find(x => x.children.length === 0 && /^\[[\d,]+\]$/.test(x.textContent.trim()));
        m = badge && /\[([\d,]+)\]/.exec(badge.textContent);
      }
      if (m) total += Number(m[1].replace(/,/g, ''));
    }
    return total;
  }

  function toggleFold(id) {
    folds[id] = !folds[id];
    try { store.setItem(FOLD_KEY, JSON.stringify(folds)); } catch {}
    render();
  }

  function ensureHeaders(list) {
    const live = new Set();
    for (const { n: g } of groups()) {
      live.add(g.id);
      let h = list.querySelector(`:scope > .olkt-head[data-group=${q(g.id)}]`);
      if (!h) {
        h = document.createElement('button');
        h.type = 'button';
        h.className = 'olkt-head';
        h.dataset.group = g.id;
        // Outlook enforces Trusted Types, so no innerHTML.
        for (const cls of ['olkt-chev', 'olkt-lbl', 'olkt-sum']) {
          const s = document.createElement('span');
          s.className = cls;
          h.appendChild(s);
        }
        const id = g.id;
        onPress(h, () => toggleFold(id));
        h.addEventListener('contextmenu', ev => {
          ev.preventDefault();
          ev.stopPropagation();
          const grp = findGroup(id);
          if (grp) groupMenu(grp, h, ev.clientX, ev.clientY);
        });
        list.appendChild(h);
      }
      setText(h.querySelector('.olkt-lbl'), g.label);
      setAttr(h, 'title', 'Right-click for group options');
      setAttr(h, 'aria-expanded', String(!folds[g.id]));
      const sum = folds[g.id] ? unreadIn(g) : 0;
      setText(h.querySelector('.olkt-sum'), sum ? String(sum) : '');
    }
    list.querySelectorAll(':scope > .olkt-head').forEach(h => { if (!live.has(h.dataset.group)) h.remove(); });
  }

  // Where the last drag was released over Favorites. Outlook appends a newly
  // dropped favorite at the end of its own list, so we remember the spot instead.
  let lastDrop = null;
  function onListRelease(ev) {
    const el = document.elementFromPoint(ev.clientX, ev.clientY);
    const head = el && el.closest('.olkt-head');
    const item = el && el.closest('[role="treeitem"]');
    // Kept as a group id or folder name, resolved when the new favorite turns up: a save
    // in between replaces the tree, and a node held from here would no longer be in it.
    const key = head ? { group: head.dataset.group } : item ? { folder: item.getAttribute('data-folder-name') } : null;
    const found = key && (key.group ? findGroup(key.group) : findFolder(key.folder));
    // The names before the release: only a favorite that appears after it was dropped.
    lastDrop = found ? { ...key, at: Date.now(), before: new Set(favoriteNames()) } : null;
  }

  // A shared mailbox's root is not a primaryMailboxRoot and can name itself with its address in
  // any letter case, so tag any account-tree node whose name, label text or element id (a shared
  // root's id is its address) is a labelled account; the label rule above then matches
  // data-olkt-acct. The mailbox in the React tree is not used: the component above the
  // Favorites root (and above an archive root) carries the primary mailbox.
  function tagSharedRoots() {
    const keys = Object.keys(cfg.accounts || {}).filter(a => cfg.accounts[a]);
    if (!keys.length && !document.querySelector('[data-olkt-acct]')) return;
    for (const el of document.querySelectorAll(`${PANE} [role="treeitem"]`)) {
      let acct = '';
      if (keys.length && !el.closest(FAVS) && el.id !== 'favoritesRoot' && el.getAttribute('data-folder-name') !== 'favorites') {
        const span = el.querySelector(':scope > span');
        const root = el.getAttribute('aria-level') === '1';
        acct = [el.getAttribute('data-folder-name'), span && span.textContent, root ? el.id : ''].map(lower).find(a => a && keys.includes(a)) || '';
      }
      if (acct) setAttr(el, 'data-olkt-acct', acct);
      else if (el.hasAttribute('data-olkt-acct')) el.removeAttribute('data-olkt-acct');
    }
  }

  // Header above the first account tree. Inserted next to Outlook's nodes, never moving them.
  function ensureAccountsHeader() {
    if (!cfg.accountsHeading) return;
    const root = document.querySelector(ACCT_ROOT);
    const wrapEl = root && root.parentElement;
    if (!wrapEl || !wrapEl.parentElement) return;
    let h = wrapEl.parentElement.querySelector(':scope > .olkt-accounts');
    if (!h) {
      h = document.createElement('button');
      h.type = 'button';
      h.className = 'olkt-head olkt-accounts';
      for (const cls of ['olkt-chev', 'olkt-lbl']) {
        const s = document.createElement('span');
        s.className = cls;
        h.appendChild(s);
      }
      onPress(h, () => toggleFold(ACCOUNTS));
      wrapEl.parentElement.insertBefore(h, wrapEl);
    }
    setText(h.querySelector('.olkt-lbl'), cfg.accountsHeading.toUpperCase());
    setAttr(h, 'aria-expanded', String(!folds[ACCOUNTS]));
  }

  // After a drag, swallow the click its release turns into, and only that one: the
  // listener goes on the next tick, so a release that makes no click cannot leave the
  // user's next real click eaten.
  function swallowNextClick() {
    const swallow = e => { e.stopPropagation(); e.preventDefault(); };
    document.addEventListener('click', swallow, { capture: true, once: true });
    setTimeout(() => document.removeEventListener('click', swallow, true), 0);
  }

  // Drag an account root up or down under "All folders" to reorder. A press
  // without movement stays a normal click (expand or collapse).
  let acctListBound = null;
  function ensureAccountDrag() {
    const root = document.querySelector(ACCT_ROOT);
    const listEl = root && root.parentElement && root.parentElement.parentElement;
    if (!listEl || acctListBound === listEl) return;
    if (acctListBound) acctListBound.removeEventListener('pointerdown', onAcctPress, true);
    acctListBound = listEl;
    listEl.addEventListener('pointerdown', onAcctPress, true);
  }

  function onAcctPress(ev) {
    if (ev.button !== 0) return;
    const item = ev.target.closest(ACCT_ROOT);
    if (!item) return;
    const listEl = acctListBound;
    const startY = ev.clientY;
    let line = null;
    let dropIndex = -1;
    const roots = () => [...listEl.querySelectorAll(`:scope > div > ${ACCT_ROOT}`)]
      .filter(r => r.getBoundingClientRect().height > 0)
      .sort((a, b) => a.getBoundingClientRect().top - b.getBoundingClientRect().top);
    const move = e => {
      if (!line && Math.abs(e.clientY - startY) < 6) return;
      if (!line) {
        line = document.createElement('div');
        line.className = 'olkt-acct-drop';
        document.body.appendChild(line);
        listEl.classList.add('olkt-dragging');
      }
      const rs = roots();
      dropIndex = rs.findIndex(r => { const b = r.parentElement.getBoundingClientRect(); return e.clientY < b.top + b.height / 2; });
      if (dropIndex < 0) dropIndex = rs.length;
      const ref = rs[Math.min(dropIndex, rs.length - 1)].parentElement.getBoundingClientRect();
      const y = dropIndex < rs.length ? ref.top : ref.bottom;
      const lb = listEl.getBoundingClientRect();
      Object.assign(line.style, { left: lb.left + 8 + 'px', width: lb.width - 16 + 'px', top: y - 1 + 'px' });
    };
    const up = () => {
      document.removeEventListener('pointermove', move, true);
      document.removeEventListener('pointerup', up, true);
      if (!line) return;
      line.remove();
      listEl.classList.remove('olkt-dragging');
      swallowNextClick();
      const order = roots().map(r => r.getAttribute('data-folder-name'));
      const dragged = item.getAttribute('data-folder-name');
      const from = order.indexOf(dragged);
      if (from < 0) return;
      order.splice(from, 1);
      order.splice(dropIndex > from ? dropIndex - 1 : dropIndex, 0, dragged);
      const next = {};
      for (const a of order) next[a] = (cfg.accounts || {})[a] || '';
      for (const [a, label] of Object.entries(cfg.accounts || {})) if (!(a in next)) next[a] = label;
      cfg.accounts = next;
      save();
    };
    document.addEventListener('pointermove', move, true);
    document.addEventListener('pointerup', up, true);
  }

  // A favorite dropped onto Favorites joins the spot where it was dropped: after
  // the folder it was released on, or first inside the group header it was
  // released on. Only right after a real drop: while Outlook boots, its list
  // briefly shows placeholder folder names that must not be adopted. A favorite
  // added another way, or there before the drop, stays at the top until moved
  // (Shift+right-click).
  function adoptNewFavorites(list) {
    const fresh = lastDrop && Date.now() - lastDrop.at < 15000;
    const drop = fresh ? (lastDrop.group ? findGroup(lastDrop.group) : findFolder(lastDrop.folder)) : null;
    if (!drop || !cfg.favorites.length) return false;
    const before = lastDrop.before;
    const hidden = new Set(cfg.hide);
    let prev = null;
    let changed = false;
    for (const wrapEl of list.children) {
      const item = wrapEl.firstElementChild;
      if (!item || item.getAttribute('role') !== 'treeitem') continue;
      const folder = item.getAttribute('data-folder-name');
      if (!folder || hidden.has(folder) || matchesAnyGroup(folder)) continue;
      let node = findFolder(folder);
      if (!node && !before.has(folder)) {
        node = { folder };
        if (isGroup(drop)) {
          drop.items.unshift(node);
          if (folds[drop.id]) folds[drop.id] = false;
        } else {
          const at = locate(drop || prev);
          if (at) at.siblings.splice(at.index + 1, 0, node);
          else cfg.favorites.push(node);
        }
        lastDrop = null;
        changed = true;
      }
      prev = node;
    }
    return changed;
  }

  // Drag a favorite to move it: onto the upper or lower half of another favorite to
  // land before or after it, onto a group header's upper half to land above the group,
  // its lower half to land first inside it. Outlook's own drag of the row is cancelled
  // for the press (the tree's order is ours; a native drop would only reorder Outlook's
  // hidden list). A press without movement stays a normal click.
  // The drag holds names, not tree nodes: fresh state from the mod (asked for when the
  // pointer comes into the window, for one) replaces cfg.favorites, so a node taken at
  // the press can be gone by the release. Names resolve against whatever tree is
  // current when the drop lands.
  const movable = name => name && !matchesAnyGroup(name) && !cfg.hide.includes(name);
  function onFavPress(ev) {
    const item = ev.button === 0 && ev.target.closest('[role="treeitem"]');
    if (!item || !item.parentElement || item.parentElement.parentElement !== boundList) return;
    const folder = item.getAttribute('data-folder-name');
    if (!cfg.favorites.length || !movable(folder)) return;
    const list = boundList;
    const startY = ev.clientY;
    const noNative = e => e.preventDefault();
    let line = null, last = null;
    const target = e => {
      const cur = favoritesList() || list;
      const el = document.elementFromPoint(e.clientX, e.clientY);
      const head = el && el.closest('.olkt-head[data-group]');
      const row = !head && el && el.closest('[role="treeitem"]');
      const hit = head || row;
      if (!hit || !cur.contains(hit)) return null;
      const box = hit.getBoundingClientRect();
      const low = e.clientY > box.top + box.height / 2;
      if (head) return findGroup(head.dataset.group) ? { group: head.dataset.group, into: low, y: low ? box.bottom : box.top } : null;
      const name = row.getAttribute('data-folder-name');
      return row.parentElement.parentElement === cur && name !== folder && movable(name) ? { folder: name, after: low, y: low ? box.bottom : box.top } : null;
    };
    const show = e => {
      const drop = target(e);
      const lb = (favoritesList() || list).getBoundingClientRect();
      Object.assign(line.style, drop ? { display: '', left: lb.left + 8 + 'px', width: lb.width - 16 + 'px', top: drop.y - 1 + 'px' } : { display: 'none' });
    };
    const move = e => {
      if (!line && Math.abs(e.clientY - startY) < 6) return;
      if (!line) {
        line = document.createElement('div');
        line.className = 'olkt-acct-drop';
        document.body.appendChild(line);
        list.classList.add('olkt-dragging');
      }
      last = e;
      show(e);
    };
    // A wheel scroll mid-drag moves the rows under a still pointer.
    const scrolled = () => { if (line && last) show(last); };
    const end = e => {
      document.removeEventListener('pointermove', move, true);
      document.removeEventListener('pointerup', end, true);
      document.removeEventListener('pointercancel', end, true);
      document.removeEventListener('scroll', scrolled, true);
      document.removeEventListener('dragstart', noNative, true);
      if (!line) return;
      line.remove();
      list.classList.remove('olkt-dragging');
      swallowNextClick();
      const drop = e.type === 'pointerup' && target(e);
      if (drop) placeAt(folder, drop);
    };
    // On the document, not the list: Outlook may swap the list element mid-press.
    document.addEventListener('dragstart', noNative, true);
    document.addEventListener('pointermove', move, true);
    document.addEventListener('pointerup', end, true);
    document.addEventListener('pointercancel', end, true);
    document.addEventListener('scroll', scrolled, true);
  }

  // Favorites not yet in the tree join it only once a drop has landed on a target that
  // still exists, so an abandoned drag changes nothing, and the move is a single save.
  function placeAt(folder, drop) {
    if (drop.group ? !findGroup(drop.group) : !movable(drop.folder)) return;
    if (!findFolder(folder) || (drop.folder && !findFolder(drop.folder))) placeUnplaced(true);
    const node = findFolder(folder);
    const ref = drop.group ? findGroup(drop.group) : findFolder(drop.folder);
    const at = node && locate(node);
    if (!at || !ref) return;
    at.siblings.splice(at.index, 1);
    if (drop.into) {
      ref.items.unshift(node);
      if (folds[ref.id]) toggleFold(ref.id);
    } else {
      const t = locate(ref);
      if (!t) { at.siblings.splice(at.index, 0, node); return; }
      t.siblings.splice(t.index + (drop.after ? 1 : 0), 0, node);
    }
    save();
  }

  // ==== pane resize ====
  function ensureResize() {
    if (!S.resizablePane) return;
    const pane = document.querySelector(PANE);
    if (!pane || pane.querySelector(':scope > .olkt-resize')) return;
    const handle = document.createElement('div');
    handle.className = 'olkt-resize';
    handle.title = 'Drag to resize; double-click to reset';
    handle.addEventListener('pointerdown', ev => {
      if (ev.button !== 0) return;
      ev.preventDefault();
      ev.stopPropagation();
      handle.setPointerCapture(ev.pointerId);
      handle.classList.add('dragging');
      const startX = ev.clientX;
      // From Outlook's own width the first time; the width rule starts with the drag.
      if (!paneWidth) { paneWidth = Math.round(pane.getBoundingClientRect().width); render(); }
      const startW = paneWidth;
      const move = e => {
        paneWidth = Math.max(140, Math.min(420, Math.round(startW + e.clientX - startX)));
        document.documentElement.style.setProperty('--olkt-pane-w', paneWidth + 'px');
      };
      const up = () => {
        handle.classList.remove('dragging');
        handle.removeEventListener('pointermove', move);
        try { store.setItem(WIDTH_KEY, String(paneWidth)); } catch {}
      };
      handle.addEventListener('pointermove', move);
      handle.addEventListener('pointerup', up, { once: true });
      handle.addEventListener('pointercancel', up, { once: true });
    });
    handle.addEventListener('dblclick', () => {
      paneWidth = cfg.paneWidth;
      try { store.removeItem(WIDTH_KEY); } catch {}
      render();
    });
    pane.appendChild(handle);
  }

  // ==== calendar and Other inbox through Outlook's own service ====
  // The same JSON calls Outlook's page makes to its mail service, sent with the headers
  // kept above. Property names are EWS field URIs; one unknown name fails a whole call.
  const OWA_HEADER = { __type: 'JsonRequestHeaders:#Exchange', RequestServerVersion: 'V2018_01_08', TimeZoneContext: { __type: 'TimeZoneContext:#Exchange', TimeZoneDefinition: { __type: 'TimeZoneDefinitionType:#Exchange', Id: 'UTC' } } };
  const PROP = f => ({ __type: 'PropertyUri:#Exchange', FieldURI: f });
  let owaCount = 0;
  // multi: a batch whose per-item results the caller checks itself.
  // The handful of actions that answer with a bare object rather than the usual envelope.
  const BARE_REPLY = new Set(['GetCalendarFolders']);
  // via: the session to send through; a popped-out window uses the main window's.
  async function owa(acct, action, body, multi, via = session) {
    const res = await via.call(acct.anchor, action, JSON.stringify({ __type: action + 'JsonRequest:#Exchange', Header: OWA_HEADER, Body: body }), ++owaCount);
    if (!res.ok) throw new Error(action + ' failed (' + res.status + ')');
    const json = await res.json();
    const out = (json && json.Body) || (BARE_REPLY.has(action) ? json : null);
    if (!out) throw new Error(action + ': empty reply');
    if (out.ErrorCode || out.ExceptionName) throw new Error(action + ': ' + (out.ExceptionName || out.ErrorCode));
    const msg = out.ResponseMessages && out.ResponseMessages.Items ? out.ResponseMessages.Items[0] : out;
    if (!multi && msg && msg.ResponseClass && msg.ResponseClass !== 'Success') throw new Error(action + ': ' + (msg.MessageText || msg.ResponseCode || msg.ResponseClass));
    return out;
  }

  // Outlook's accounts: address, the mailbox id its requests are routed by, our label and
  // the compose button's color. Primary first, then the saved account order.
  function accountMap() {
    const seen = new Set(), out = [];
    for (let i = 0; i < localStorage.length; i++) {
      const k = localStorage.key(i);
      if (!k || !k.startsWith('olk-Microsoft.AccountStorage.Coprincipal.Item.')) continue;
      try {
        const a = JSON.parse(localStorage.getItem(k));
        const address = a && a.emailAddress && a.routingHint ? lower(a.emailAddress) : '';
        if (address && !seen.has(address)) { seen.add(address); out.push({ address, anchor: String(a.routingHint) }); }
      } catch {}
    }
    const order = Object.keys(cfg.accounts), p = primary();
    const rank = a => a.address === p ? -1 : order.indexOf(a.address) < 0 ? order.length : order.indexOf(a.address);
    out.sort((a, b) => rank(a) - rank(b) || a.address.localeCompare(b.address));
    for (const a of out) {
      a.label = labels[a.address] || a.address.split('@')[0];
      a.color = (cfg.compose.find(c => c.account === a.address) || {}).color;
    }
    return out;
  }

  // Join links: a meeting link is trusted by its host (and, for Teams and Zoom, its path),
  // never by a provider's name elsewhere in the URL; punctuation that plain text leaves on
  // the end is dropped. Sources: the server's own field, the location or preview, else
  // (agenda days only) the invite's text, read in one batch.
  const MEETING_HOSTS = [['teams.microsoft.com', 'Teams'], ['teams.live.com', 'Teams'], ['zoom.us', 'Zoom'], ['meet.google.com', 'Meet'], ['webex.com', 'Webex']];
  const URLS_IN_TEXT = /https:\/\/[^\s"'<>]+/g;
  function meetingLink(text) {
    for (const raw of String(text || '').match(URLS_IN_TEXT) || []) {
      let u;
      try { u = new URL(raw.replace(/[.,;:)\]]+$/, '')); } catch { continue; }
      const host = u.hostname.toLowerCase();
      const hit = MEETING_HOSTS.find(([h]) => host === h || host.endsWith('.' + h));
      if (!hit) continue;
      if (hit[1] === 'Teams' && !/^\/(l\/meetup-join|meet)\//.test(u.pathname)) continue;
      if (hit[1] === 'Zoom' && !/^\/[jw]\//.test(u.pathname)) continue;
      return { url: u.href, kind: hit[1] };
    }
    return undefined;
  }
  const joinIn = (...texts) => { for (const t of texts) { const j = meetingLink(t); if (j) return j; } return undefined; };
  // Outlook's 25 category colors, in the order its color index uses.
  const CATEGORY_COLORS = ('#d13438 #ca5010 #8e562e #c19c00 #498205 #038387 #5c7e10 #0078d4 #8764b8 #c30052 ' +
    '#69797e #394146 #7a7574 #525252 #000000 #750b1c #8e3b05 #4d291c #817400 #0b6a0b ' +
    '#005b70 #3a4d00 #004e8c #5c2e91 #77004d').split(' ');
  const categoryColor = (acct, categories) => {
    const palette = session.palette(acct.anchor);
    if (!palette || !categories) return '';
    for (const name of categories) {
      const i = palette.get(name);
      if (i >= 0 && i < CATEGORY_COLORS.length) return CATEGORY_COLORS[i];
    }
    return '';
  };

  const calendarCache = new Map(); // address -> { byFolder, fallback, at }
  const CAL_COLOR_TTL = 1800000;
  async function calendarColors(acct) {
    const cached = calendarCache.get(acct.address);
    if (cached && Date.now() - cached.at < (cached.failed ? 300000 : CAL_COLOR_TTL)) return cached.failed ? null : cached;
    let j;
    try { j = await owa(acct, 'GetCalendarFolders', {}); }
    catch (err) {
      // Remembered for five minutes so every refresh does not retry a call that is failing.
      calendarCache.set(acct.address, { failed: true, at: Date.now(), byFolder: new Map(), fallback: '' });
      throw err;
    }
    const byFolder = new Map();
    let fallback = '';
    for (const g of j.CalendarGroups || []) {
      for (const c of g.Calendars || []) {
        const id = c.CalendarFolderId && c.CalendarFolderId.Id;
        const hex = String(c.HexColorString || '');
        if (!/^#[0-9a-f]{6}$/i.test(hex) || hex === '#000000') continue;
        if (id) byFolder.set(id, hex);
        if (c.IsDefaultCalendar) fallback = hex;
      }
    }
    const rec = { byFolder, fallback, at: Date.now() };
    calendarCache.set(acct.address, rec);
    return rec;
  }

  const CAL_PROPS = ['calendar:IsAllDayEvent', 'calendar:IsCancelled', 'calendar:IsSeriesCancelled', 'calendar:Location', 'calendar:IsOnlineMeeting', 'calendar:JoinOnlineMeetingUrl', 'calendar:StartWallClock', 'calendar:EndWallClock', 'item:Categories', 'item:Preview', 'calendar:UID', 'item:ParentFolderId'].map(PROP);
  const dateOnly = s => String(s).slice(0, 10) + 'T00:00:00Z'; // all-day events: the item's own date
  const instant = s => new Date(s).toISOString();
  // One account's events between from and to (occurrences expanded), as the agenda draws them.
  async function readAccount(acct, from, to, joinsUntil) {
    // Outlook colors an event by its calendar; a failure here only costs the colors.
    const colors = await calendarColors(acct).catch(() => null);
    const found = await owa(acct, 'FindItem', { ItemShape: { __type: 'ItemResponseShape:#Exchange', BaseShape: 'Default', AdditionalProperties: CAL_PROPS }, ParentFolderIds: [{ __type: 'DistinguishedFolderId:#Exchange', Id: 'calendar' }], Traversal: 'Shallow', Paging: { __type: 'CalendarPageView:#Exchange', StartDate: from.toISOString(), EndDate: to.toISOString() } });
    const msg = found.ResponseMessages && found.ResponseMessages.Items && found.ResponseMessages.Items[0];
    const root = msg && msg.RootFolder;
    const events = [], bodies = [];
    const now = new Date();
    for (const i of (root && root.Items) || []) {
      if (i.IsCancelled || i.IsSeriesCancelled || i.ResponseType === 'Decline') continue;
      const allDay = !!i.IsAllDayEvent;
      const place = (i.Location && i.Location.DisplayName) || '';
      const e = {
        id: i.ItemId && i.ItemId.Id,
        uid: i.UID,
        subject: i.Subject || '(no title)',
        start: allDay ? dateOnly(i.StartWallClock || i.Start) : instant(i.Start),
        end: allDay ? dateOnly(i.EndWallClock || i.End) : instant(i.End),
        allDay, free: i.FreeBusyType === 'Free', account: acct.address, label: acct.label,
        color: categoryColor(acct, i.Categories)
          || (colors && (colors.byFolder.get(i.ParentFolderId && i.ParentFolderId.Id) || colors.fallback))
          || acct.color,
        repeating: i.CalendarItemType === 'Occurrence' || i.CalendarItemType === 'Exception',
        categories: i.Categories && i.Categories.length ? i.Categories : undefined,
        where: meetingLink(place) || /^microsoft teams meeting$/i.test(place) ? '' : place,
        join: joinIn(i.JoinOnlineMeetingUrl, place, i.Preview),
      };
      if (!e.join && joinsUntil && e.id && !allDay && (i.IsOnlineMeeting || /teams|zoom|webex|meet\b/i.test(place))
        && new Date(e.start) < joinsUntil && new Date(e.end) > now) bodies.push(e);
      events.push(e);
    }
    if (!session.palette(acct.anchor) && events.some(e => e.categories && e.categories.length)) {
      // The next read paints them; this one keeps the calendar colors it already has.
      session.palettes(acct.anchor).then(n => { if (n && current()) ensureAgendaData(true); }, () => {});
    }
    if (bodies.length) {
      // The invite text holds the link when the field above is empty (most Teams invites).
      // A failure here only loses join buttons, never the events.
      try {
        const got = await owa(acct, 'GetItem', { ItemIds: bodies.slice(0, 20).map(e => ({ __type: 'ItemId:#Exchange', Id: e.id })), ItemShape: { __type: 'ItemResponseShape:#Exchange', BaseShape: 'IdOnly', BodyType: 'Text', AdditionalProperties: [PROP('item:Body')] } }, true);
        ((got.ResponseMessages && got.ResponseMessages.Items) || []).forEach((m, k) => {
          const item = m.ResponseClass === 'Success' && m.Items && m.Items[0];
          if (item && bodies[k]) bodies[k].join = joinIn(item.Body && item.Body.Value);
        });
      } catch {}
    }
    return events;
  }

  // Every account's events between from and to: declined and cancelled ones dropped, the
  // same meeting kept on two calendars shown once. An account Outlook has not signed a call
  // for yet is reported as waiting; a failed read is reported too.
  // Copies of one meeting on two mailboxes carry different UIDs, so the match is subject,
  // start and end together; two different items on ONE calendar are both kept, even when
  // they share a subject and start.
  const eventKey = e => e.subject + '|' + e.start + '|' + e.end;
  async function readEvents(from, to, joinsUntil) {
    const accounts = accountMap();
    const events = [], errors = [], failed = [];
    let asked = 0, succeeded = 0;
    await Promise.all(accounts.map(async acct => {
      if (!session.has(acct.anchor)) { failed.push(acct.address); errors.push(acct.label + ': waiting for Outlook'); return; }
      asked++;
      try { events.push(...await readAccount(acct, from, to, joinsUntil)); succeeded++; }
      catch (err) { failed.push(acct.address); errors.push(acct.label + ': ' + err.message); }
    }));
    const order = accounts.map(a => a.address);
    events.sort((a, b) => a.start.localeCompare(b.start) || order.indexOf(a.account) - order.indexOf(b.account));
    const first = new Map(); // subject|start|end -> the copy being shown
    const seen = new Set();   // account + occurrence, so one occurrence never lands twice
    const out = [];
    for (const e of events) {
      // A recurring series shares its UID, so the occurrence is the item plus its start.
      const occurrence = e.account + '|' + (e.uid || e.id || '') + '|' + e.start;
      if (e.uid || e.id) { if (seen.has(occurrence)) continue; seen.add(occurrence); }
      const kept = first.get(eventKey(e));
      if (kept && kept.account !== e.account) {
        // The same meeting on another calendar: the first copy stays, and takes what it lacks.
        for (const f of ['join', 'where', 'categories']) if (!kept[f] && e[f]) kept[f] = e[f];
        continue;
      }
      if (!kept) first.set(eventKey(e), e);
      out.push(e);
    }
    return { events: out, errors, failed, asked, succeeded, broke: asked > succeeded };
  }

  // Busy minutes per local day (timed events not marked free), clipped to each day.
  function heatFor(events, from, to) {
    const heat = {};
    for (const e of events) {
      if (e.allDay || e.free) continue;
      let s = new Date(e.start);
      const end = new Date(e.end);
      while (s < end) {
        const dayEnd = new Date(s.getFullYear(), s.getMonth(), s.getDate() + 1);
        const stop = end < dayEnd ? end : dayEnd;
        if (s >= from && s < to) heat[ymd(s)] = (heat[ymd(s)] || 0) + Math.round((stop - s) / 60000);
        s = stop;
      }
    }
    return heat;
  }

  const AGENDA_REFRESH = 300000;
  const addHeat = (into, heat) => { for (const [k, v] of Object.entries(heat || {})) into[k] = (into[k] || 0) + v; return into; };
  // The upcoming feed (today plus the next days) and, with the month grid on, this month's
  // events and heat, in one read. An account that fails keeps its events and heat from the
  // previous agenda; the result is marked stale and read again a minute later.
  async function fetchAgenda(prev) {
    const now = new Date();
    const days = cfg.agendaDays;
    const end = new Date(now); end.setDate(end.getDate() + days); end.setHours(0, 0, 0, 0);
    const monthStart = new Date(now.getFullYear(), now.getMonth(), 1);
    const monthEnd = new Date(now.getFullYear(), now.getMonth() + 1, 1);
    const month = ym(monthStart);
    const wholeMonth = !!cfg.monthHeatMap;
    const from = wholeMonth ? monthStart : dayStart(now);
    const to = wholeMonth && monthEnd > end ? monthEnd : end;
    const { events, errors, failed, succeeded, broke } = await readEvents(from, to, end);
    if (!succeeded) throw new Error(errors.join('; ') || 'waiting for Outlook');
    const today = ymd(now);
    const live = e => new Date(e.start) < end && (e.allDay ? e.end.slice(0, 10) > today : new Date(e.end) >= now);
    // Heat per account, so a failed account's last known heat can stand in for it.
    const heatBy = {};
    if (wholeMonth) for (const acct of accountMap()) heatBy[acct.address] = heatFor(events.filter(e => e.account === acct.address), monthStart, monthEnd);
    const monthEvents = wholeMonth ? events : undefined;
    const fetched = now.toISOString();
    if (!broke) return { fetched, days, month, events: events.filter(live), monthEvents, heat: Object.values(heatBy).reduce(addHeat, {}), heatBy, errors, stale: false, lastGood: fetched };
    const carry = prev && prev.month === month ? prev : null;
    const have = new Set(events.map(eventKey));
    const kept = carry ? carry.events.filter(e => failed.includes(e.account) && live(e) && !have.has(eventKey(e))) : [];
    const order = accountMap().map(a => a.address);
    const merged = events.filter(live).concat(kept).sort((a, b) => a.start.localeCompare(b.start) || order.indexOf(a.account) - order.indexOf(b.account));
    if (carry && carry.heatBy) for (const a of failed) if (carry.heatBy[a]) heatBy[a] = carry.heatBy[a];
    // The read time stays the last good one, so the agenda counts as due and is retried.
    return { fetched: prev ? prev.fetched : new Date(0).toISOString(), days, month, events: merged, monthEvents, heat: Object.values(heatBy).reduce(addHeat, {}), heatBy, errors, stale: true, lastGood: prev ? prev.lastGood : null };
  }

  // A whole month, for the grid's arrows and for picking a day outside the feed.
  async function fetchMonth(key) {
    const [y, m] = key.split('-').map(Number);
    const from = new Date(y, m - 1, 1), to = new Date(y, m, 1);
    const { events, errors, succeeded } = await readEvents(from, to, null);
    if (!succeeded) throw new Error(errors.join('; ') || 'waiting for Outlook');
    return { month: key, heat: heatFor(events, from, to), events, errors };
  }

  // The newest Other conversations of one inbox, newest first, as the card draws them.
  async function fetchOther(account, limit) {
    const acct = accountMap().find(a => a.address === account);
    if (!acct) throw new Error('unknown account');
    const max = Math.max(1, Math.min(1000, Math.floor(limit) || 40));
    const by = f => ({ __type: 'SortResults:#Exchange', Order: 'Descending', Path: PROP(f) });
    const out = await owa(acct, 'FindConversation', {
      ParentFolderId: { __type: 'TargetFolderId:#Exchange', BaseFolderId: { __type: 'DistinguishedFolderId:#Exchange', Id: 'inbox' } },
      ConversationShape: { __type: 'ConversationResponseShape:#Exchange', BaseShape: 'IdOnly', AdditionalProperties: [PROP('ConversationInferenceClassification')] },
      ShapeName: 'ReactConversationListView',
      Paging: { __type: 'IndexedPageView:#Exchange', BasePoint: 'Beginning', Offset: 0, MaxEntriesReturned: max },
      ViewFilter: 'All', FocusedViewFilter: 1,
      SortOrder: [by('ConversationLastDeliveryOrRenewTime'), by('ConversationLastDeliveryTime')],
    });
    const convs = out.Conversations || [];
    return {
      account, fetched: new Date().toISOString(), more: convs.length >= max,
      messages: convs.map(c => ({
        id: (c.ItemIds && c.ItemIds[0] && c.ItemIds[0].Id) || (c.ConversationId && c.ConversationId.Id) || '',
        subject: c.ConversationTopic || '',
        from: (c.LastSender && c.LastSender.Mailbox && c.LastSender.Mailbox.Name) || (c.UniqueSenders && c.UniqueSenders[0]) || '',
        received: c.LastDeliveryOrRenewTime || c.LastDeliveryTime,
        read: !(c.UnreadCount > 0),
        preview: (c.Preview || '').replace(/\s+/g, ' ').trim().slice(0, 160),
      })),
    };
  }

  // The agenda is read when due (every AGENDA_REFRESH, a minute after a failure or a stale
  // result, and soon after Outlook signs a call for a new account), only in a window with a
  // folder pane. Only the newest request may answer: a new account's headers can arrive
  // mid-read and start another.
  let agendaAsked = 0, agendaRun = 0;
  function ensureAgendaData(force) {
    if (!cfg.agenda || !current() || !document.querySelector(PANE)) return;
    const due = force || !agenda || Date.now() - Date.parse(agenda.fetched) > AGENDA_REFRESH;
    if (!due || (!force && Date.now() - agendaAsked < 60000)) return;
    agendaAsked = Date.now();
    const run = ++agendaRun;
    fetchAgenda(agenda).then(data => {
      if (run !== agendaRun || !current()) return;
      if (!data.stale) agendaAsked = 0;
      setAgenda(data);
    }, () => {});
  }
  let sessionTimer = 0;
  const onSession = () => {
    if (!current()) return;
    clearTimeout(sessionTimer);
    sessionTimer = setTimeout(() => { if (!current()) return; ensureAgendaData(true); if (other && other.error) askOther(); }, 1500);
  };
  session.on(onSession);

  // ==== agenda: a scrolling feed of the next few days, pinned to the bottom of the folder pane ====
  // fetchAgenda() reads it through Outlook's session and hands it to setAgenda(data).
  // Height: fills the free space below the folder tree until dragged; drag the top
  // edge to fix a height, double-click it to go back to filling.
  const AGENDA = '__agenda';
  const ALLDAY = '__allday';
  const HEIGHT_KEY = 'olkt-agenda-height';
  if (!(ALLDAY in folds)) folds[ALLDAY] = true;
  let agenda = null;
  let agendaEl = null;
  let agendaHeight = Number(store.getItem(HEIGHT_KEY)) || 0; // 0 = fill free space
  const fmtTime = d => d.toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' });
  const dayKey = d => d.toDateString();
  // Local midnight that starts d's day, and whether a timed event overlaps that day
  // (a multi-day event shows on every day it touches, not just its first).
  const dayStart = d => new Date(d.getFullYear(), d.getMonth(), d.getDate());
  const nextDay = d => new Date(d.getFullYear(), d.getMonth(), d.getDate() + 1);
  const onDay = (e, d) => new Date(e.start) < nextDay(d) && new Date(e.end) > dayStart(d);
  const duration = ms => {
    const m = Math.round(ms / 60000);
    return m < 60 ? `${m}m` : m % 60 ? `${Math.floor(m / 60)}h ${m % 60}m` : `${m / 60}h`;
  };

  function setAgenda(data) { agenda = data; renderAgenda(); return 'agenda ' + data.events.length; }

  // Outlook's own event icons ("charms") are not drawn here: their art lives on a
  // Microsoft CDN, and a mod fetches nothing from the network.

  function el(tag, cls, text) {
    const e = document.createElement(tag);
    if (cls) e.className = cls;
    if (text != null) e.textContent = text;
    return e;
  }

  function saveFolds() { try { store.setItem(FOLD_KEY, JSON.stringify(folds)); } catch {} }

  function foldButton(label, key, count) {
    const b = el('button', 'olkt-head');
    b.type = 'button';
    b.append(el('span', 'olkt-chev'), el('span', 'olkt-lbl', label), el('span', 'olkt-sum', count && folds[key] ? String(count) : ''));
    b.setAttribute('aria-expanded', String(!folds[key]));
    onPress(b, () => { folds[key] = !folds[key]; saveFolds(); renderAgenda(); });
    return b;
  }

  function eventRow(e, now, d) {
    const row = el('div', 'olkt-ev' + (e.free ? ' free' : ''));
    row.style.setProperty('--olkt-ev-color', e.color || '#4aa3f0');
    row.title = [e.subject, e.label, e.categories && e.categories.join(', '), e.where].filter(Boolean).join(' · ');
    const start = new Date(e.start), end = new Date(e.end);
    // Carried over from an earlier day: say when it ends here, or that it runs on.
    const carried = !e.allDay && d && start < dayStart(d);
    const when = e.allDay ? 'All day'
      : carried ? (end > nextDay(d) ? 'Continues' : `Until ${fmtTime(end)}`)
      : `${fmtTime(start)} · ${duration(end - start)}`;
    const title = el('b', null, e.subject);
    if (e.repeating) {
      const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
      svg.setAttribute('viewBox', '0 0 16 16');
      svg.setAttribute('class', 'olkt-rep');
      const p = document.createElementNS('http://www.w3.org/2000/svg', 'path');
      // A loop with an arrow head, the way Outlook draws a repeating event.
      p.setAttribute('d', 'M4 6.5a4 4 0 0 1 6.9-2.2M12 9.5a4 4 0 0 1-6.9 2.2M10.4 4.3h2.2V2.1M5.6 11.7H3.4v2.2');
      svg.appendChild(p);
      const wrap = el('span', 'olkt-repwrap');
      wrap.title = 'Repeating event';
      wrap.appendChild(svg);
      title.prepend(wrap);
    }
    row.append(title, el('small', null, e.where ? `${when} · ${e.where}` : when));
    if (e.join) {
      // A camera in the meeting app's color: Teams purple, Zoom blue, Meet green, Webex teal.
      const join = el('button', 'olkt-join');
      join.type = 'button';
      join.dataset.kind = e.join.kind;
      join.title = `Join in ${e.join.kind}`;
      join.setAttribute('aria-label', `Join ${e.subject} in ${e.join.kind}`);
      const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
      svg.setAttribute('viewBox', '0 0 16 16');
      const cam = document.createElementNS('http://www.w3.org/2000/svg', 'path');
      cam.setAttribute('d', 'M2 5.5A1.5 1.5 0 0 1 3.5 4h6A1.5 1.5 0 0 1 11 5.5v5A1.5 1.5 0 0 1 9.5 12h-6A1.5 1.5 0 0 1 2 10.5zM12 6.6l2.2-1.4a.5.5 0 0 1 .8.4v4.8a.5.5 0 0 1-.8.4L12 9.4z');
      svg.appendChild(cam);
      join.appendChild(svg);
      if (now >= new Date(start - 10 * 60000) && now < end) join.classList.add('soon');
      onPress(join, () => { window.open(e.join.url); });
      row.appendChild(join);
    }
    return row;
  }

  // Month grid, Monday first: each day shaded by booked hours, today in bold. The
  // arrows change month (other months are read on demand);
  // clicking a day jumps the feed to it, or shows that day's events if it is
  // outside the upcoming feed.
  let viewMonth = null;      // first day of the month shown; null = the current month
  let selectedDay = null;    // Date picked in the grid, or null for the upcoming feed
  const monthCache = {};     // 'YYYY-MM' -> { heat, events, at } (at: when it arrived)
  const ymd = d => `${d.getFullYear()}-${String(d.getMonth() + 1).padStart(2, '0')}-${String(d.getDate()).padStart(2, '0')}`;
  const ym = d => ymd(d).slice(0, 7);

  // One request in flight per month (a failed one may retry after a minute), and a
  // cached month is fetched again once it is older than the agenda's refresh interval;
  // the cached copy stays on screen meanwhile.
  const monthPending = new Map(); // 'YYYY-MM' -> when it was asked for
  const refreshMs = () => AGENDA_REFRESH;
  function askMonth(key) {
    const cached = monthCache[key];
    if (cached && Date.now() - cached.at < refreshMs()) return;
    if (Date.now() - (monthPending.get(key) || 0) < 60000) return;
    monthPending.set(key, Date.now());
    fetchMonth(key).then(data => { if (current()) setMonth(data); }, () => monthPending.delete(key));
  }

  function setMonth(data) {
    monthPending.delete(data.month);
    monthCache[data.month] = { ...data, at: Date.now() };
    renderAgenda();
    return 'month ' + data.month;
  }

  function monthData(d) {
    const key = ym(d);
    if (key === ym(new Date())) return { heat: agenda.heat || {}, events: monthCache[key] ? monthCache[key].events : (agenda.monthEvents || null) };
    return monthCache[key] || null;
  }

  function monthGrid(now) {
    const shown = viewMonth || new Date(now.getFullYear(), now.getMonth(), 1);
    const data = monthData(shown);
    // The current month's heat comes with the agenda; any other month (or the current
    // one once its events were asked for) is fetched, or refreshed when old.
    if (!data || monthCache[ym(shown)]) askMonth(ym(shown));
    const wrap = el('div', 'olkt-month');
    const bar = el('div', 'olkt-month-bar');
    const nav = (label, delta) => {
      const b = el('button', 'olkt-month-nav', label);
      b.type = 'button';
      b.setAttribute('aria-label', delta < 0 ? 'Previous month' : 'Next month');
      onPress(b, () => { viewMonth = new Date(shown.getFullYear(), shown.getMonth() + delta, 1); renderAgenda(); });
      return b;
    };
    const title = el('button', 'olkt-month-title', shown.toLocaleDateString([], { month: 'long', year: 'numeric' }));
    title.type = 'button';
    title.title = 'Back to this month and the upcoming feed';
    onPress(title, () => { viewMonth = null; selectedDay = null; renderAgenda(); });
    bar.append(nav('‹', -1), title, nav('›', 1));
    wrap.appendChild(bar);

    const grid = el('div', 'olkt-month-grid');
    for (const d of ['M', 'T', 'W', 'T', 'F', 'S', 'S']) grid.appendChild(el('span', 'olkt-dow', d));
    const first = new Date(shown);
    const start = new Date(first); start.setDate(1 - ((first.getDay() + 6) % 7));
    const last = new Date(shown.getFullYear(), shown.getMonth() + 1, 0);
    const cells = Math.ceil(((first.getDay() + 6) % 7 + last.getDate()) / 7) * 7;
    for (let i = 0; i < cells; i++) {
      const d = new Date(start); d.setDate(start.getDate() + i);
      const inMonth = d.getMonth() === shown.getMonth();
      const mins = inMonth && data ? data.heat[ymd(d)] || 0 : 0;
      const level = !mins ? 0 : mins < 120 ? 1 : mins < 240 ? 2 : mins < 420 ? 3 : 4;
      const cls = `olkt-cell h${level}` + (inMonth ? '' : ' out') + (dayKey(d) === dayKey(now) ? ' today' : '')
        + (selectedDay && dayKey(d) === dayKey(selectedDay) ? ' picked' : '');
      const c = el('button', cls, String(d.getDate()));
      c.type = 'button';
      if (mins) c.title = `${Math.round(mins / 6) / 10} h booked`;
      onPress(c, () => pickDay(d));
      grid.appendChild(c);
    }
    wrap.appendChild(grid);
    return wrap;
  }

  function pickDay(d) {
    const now = new Date();
    const startOfToday = new Date(now); startOfToday.setHours(0, 0, 0, 0);
    const offset = Math.round((new Date(d.getFullYear(), d.getMonth(), d.getDate()) - startOfToday) / 86400000);
    if (offset >= 0 && offset < (agenda.days || 2)) {
      // Inside the upcoming feed: snap to that day's divider.
      selectedDay = null;
      renderAgenda();
      const feed = agendaEl.querySelector('.olkt-feed');
      const mark = feed && feed.querySelector(`[data-day="${ymd(d)}"]`);
      if (feed) feed.scrollTop = mark ? mark.offsetTop - feed.firstElementChild.offsetTop : 0;
      return;
    }
    selectedDay = d;
    if (d.getMonth() !== (viewMonth || now).getMonth() || d.getFullYear() !== (viewMonth || now).getFullYear()) viewMonth = new Date(d.getFullYear(), d.getMonth(), 1);
    renderAgenda();
  }

  // One day's rows: an "All day (n)" fold, then timed events in order.
  function dayRows(feed, events, d, now, emptyText) {
    const noon = iso => new Date(iso.slice(0, 10) + 'T12:00:00');
    const mid = new Date(d); mid.setHours(12, 0, 0, 0);
    // All-day events carry UTC-midnight dates and can span days: show them on
    // every calendar day from start up to (not including) end.
    const allDay = events.filter(e => e.allDay && mid >= noon(e.start) && mid < noon(e.end));
    const timed = events.filter(e => !e.allDay && onDay(e, d));
    if (allDay.length) {
      const fold = foldButton(`All day (${allDay.length})`, ALLDAY, 0);
      fold.classList.add('olkt-allday');
      feed.appendChild(fold);
      if (!folds[ALLDAY]) for (const e of allDay) feed.appendChild(eventRow(e, now));
    }
    if (!timed.length) feed.appendChild(el('div', 'olkt-none', emptyText));
    for (const e of timed) feed.appendChild(eventRow(e, now, d));
  }

  function renderAgenda() {
    const pane = document.querySelector(PANE);
    if (!pane || !agenda) return;
    if (!agendaEl || !agendaEl.isConnected) {
      agendaEl = el('div', 'olkt-agenda');
      pane.appendChild(agendaEl);
    }
    // Match the pane's own background so the tree does not show through. Only an opaque
    // color will do: a picture theme leaves every ancestor transparent or translucent, and
    // then the theme's own background token stands in.
    // Legacy rgba(r, g, b, a) or the slash form any other color function uses (/ a, / a%,
    // / none). Anything unreadable counts as see-through, so it is never the cover.
    const alpha = c => {
      if (c === 'transparent') return 0;
      const slash = /\/\s*([^\s)]+)\s*\)$/.exec(c);
      const legacy = !slash && /^rgba\([^)]*,\s*([^\s)]+)\)$/.exec(c);
      const v = (slash || legacy || [])[1];
      if (v === undefined) return 1;
      const n = v.endsWith('%') ? Number(v.slice(0, -1)) / 100 : Number(v);
      return Number.isFinite(n) ? n : 0;
    };
    let bgEl = pane, bg = '';
    while (bgEl && !bg) { const c = getComputedStyle(bgEl).backgroundColor; if (alpha(c) === 1) bg = c; bgEl = bgEl.parentElement; }
    if (!bg) bg = 'var(--colorNeutralBackground1,#1f1f1f)';
    agendaEl.style.background = bg;
    agendaEl.style.setProperty('--olkt-pane-bg', bg);

    const now = new Date();
    const events = agenda.events.filter(e => e.allDay || new Date(e.end) > now);
    const oldFeed = agendaEl.querySelector('.olkt-feed');
    const keepScroll = oldFeed ? oldFeed.scrollTop : 0;
    agendaEl.replaceChildren();

    const grip = el('div', 'olkt-agenda-grip');
    grip.title = 'Drag to resize; double-click to fill the free space';
    bindGrip(grip);
    agendaEl.appendChild(grip);
    const left = events.filter(e => !e.allDay && onDay(e, now)).length;
    const head = foldButton('TODAY  ' + now.toLocaleDateString([], { weekday: 'short', month: 'numeric', day: 'numeric' }), AGENDA, left);
    head.title = agenda.errors.length ? 'Some calendars failed: ' + agenda.errors.join('; ') : 'Updated ' + fmtTime(new Date(agenda.fetched));
    // Stale: a calendar read failed (older events kept), or no update for two refresh periods.
    const old = Date.now() - new Date(agenda.fetched) > 2 * refreshMs();
    if (agenda.stale || old) {
      const badge = el('span', 'olkt-stale', 'stale');
      const good = agenda.lastGood ? fmtTime(new Date(agenda.lastGood)) : 'never';
      badge.title = [agenda.errors.length ? 'Calendar read failed: ' + agenda.errors.join('; ') : 'No update since ' + fmtTime(new Date(agenda.fetched)),
        'Last good read: ' + good].join('\n');
      head.title = badge.title;
      head.querySelector('.olkt-lbl').after(badge);
    }
    agendaEl.appendChild(head);

    if (!folds[AGENDA]) {
      if (cfg.monthHeatMap) agendaEl.appendChild(monthGrid(now));
      const feed = el('div', 'olkt-feed');
      if (selectedDay) {
        // A day outside the upcoming feed: its events, and a way back.
        const back = el('button', 'olkt-back', 'Back to upcoming');
        back.type = 'button';
        onPress(back, () => { selectedDay = null; viewMonth = null; renderAgenda(); });
        feed.appendChild(back);
        const label = el('div', 'olkt-day', selectedDay.toLocaleDateString([], { weekday: 'long', month: 'numeric', day: 'numeric' }));
        feed.appendChild(label);
        const md = monthData(selectedDay);
        if (md && md.events) dayRows(feed, md.events, selectedDay, now, 'Nothing scheduled');
        else feed.appendChild(el('div', 'olkt-none', 'Loading...'));
        if (!md || !md.events) askMonth(ym(selectedDay));
      } else {
        for (let i = 0; i < (agenda.days || 2); i++) {
          const d = new Date(now); d.setDate(d.getDate() + i);
          if (i > 0) {
            const label = el('div', 'olkt-day', i === 1 ? 'Tomorrow' : d.toLocaleDateString([], { weekday: 'long', month: 'numeric', day: 'numeric' }));
            label.dataset.day = ymd(d);
            feed.appendChild(label);
          }
          dayRows(feed, events, d, now, i === 0 ? 'Nothing else today' : 'Nothing scheduled');
        }
      }
      agendaEl.appendChild(feed);
      feed.scrollTop = keepScroll;
    }
    layoutAgenda();
  }

  // The folder tree: one role="tree" holding two scroll areas, Favorites (which Outlook
  // caps at clamp(20%, 462px, 70%) of the tree) and the account trees below it (which
  // take the rest). Both carry Outlook's customScrollBar class. With the agenda on, the
  // olkt-tree class turns the two into one list that the tree itself scrolls.
  function treeBox(pane) {
    const list = favoritesList();
    return (list && list.closest('[role="tree"]')) || pane.querySelector('[role="tree"]');
  }

  // Size the agenda (fixed height, or the space the folder tree leaves free) and keep
  // the tree scrollable above it.
  function layoutAgenda() {
    const pane = document.querySelector(PANE);
    if (!pane || !agendaEl || !agendaEl.isConnected) return;
    const max = Math.round(pane.clientHeight * 0.85);
    const tree = treeBox(pane);
    let h;
    if (folds[AGENDA]) h = 0;
    else if (agendaHeight) h = Math.min(agendaHeight, max);
    else {
      // Free space = pane bottom minus where the folder tree's content actually ends
      // (scrollHeight never drops below the visible height, so it cannot be used),
      // measured as if the tree were scrolled to the top.
      let treeEnd = pane.getBoundingClientRect().top;
      for (const n of pane.querySelectorAll('[role="treeitem"], .olkt-head, .olkt-compose')) {
        if (agendaEl.contains(n)) continue;
        const r = n.getBoundingClientRect();
        const end = r.bottom + (tree && tree.contains(n) ? tree.scrollTop : 0);
        if (r.height && end > treeEnd) treeEnd = end;
      }
      h = Math.max(150, Math.min(max, Math.round(pane.getBoundingClientRect().bottom - treeEnd - 12)));
    }
    agendaEl.style.height = h ? h + 'px' : '';
    // The tree scrolls as one, at the pane's full height (the olkt-tree rules): Favorites
    // and the account trees keep their own sizes however tall the agenda is, the agenda
    // covers the bottom of the pane, and bottom padding as tall as the agenda lets the
    // last folders scroll up above it. (Fitting the tree into the space above the agenda
    // squeezed Favorites each time the agenda grew; capping one scroll area left the
    // other behind the agenda.)
    if (!tree) return;
    tree.classList.add('olkt-tree');
    const paneBottom = pane.getBoundingClientRect().bottom;
    const box = agendaEl.getBoundingClientRect();
    // A hidden agenda (navigation pane collapsed, or printing) covers nothing.
    const cover = box.height ? Math.round(paneBottom - box.top) + 'px' : '';
    tree.style.paddingBottom = cover;
    tree.style.scrollPaddingBottom = cover;  // keyboard focus scrolls rows clear of it too
    tree.style.setProperty('--olkt-cover', cover || '0px');
  }

  function bindGrip(grip) {
    grip.addEventListener('pointerdown', ev => {
      if (ev.button !== 0) return;
      ev.preventDefault();
      ev.stopPropagation();
      grip.setPointerCapture(ev.pointerId);
      const startY = ev.clientY;
      const startH = agendaEl.offsetHeight;
      const move = e => { agendaHeight = Math.max(80, Math.round(startH - (e.clientY - startY))); layoutAgenda(); };
      const up = () => {
        grip.removeEventListener('pointermove', move);
        try { store.setItem(HEIGHT_KEY, String(agendaHeight)); } catch {}
      };
      grip.addEventListener('pointermove', move);
      grip.addEventListener('pointerup', up, { once: true });
      grip.addEventListener('pointercancel', up, { once: true });
    });
    grip.addEventListener('dblclick', () => {
      agendaHeight = 0;
      try { store.removeItem(HEIGHT_KEY); } catch {}
      layoutAgenda();
    });
  }
  const agendaTimer = setInterval(() => { if (!current()) { clearInterval(agendaTimer); return; } ensureAgendaData(); renderAgenda(); }, 60000);

  // ==== menus and rename ====
  function closeMenus() {
    document.querySelectorAll('.olkt-menu, .olkt-rename').forEach(n => n.remove());
  }

  function showMenu(x, y, entries) {
    closeMenus();
    const menu = document.createElement('div');
    menu.className = 'olkt-menu';
    menu.setAttribute('role', 'menu');
    for (const e of entries) {
      if (e === '-') { const s = document.createElement('div'); s.className = 'olkt-sep'; menu.appendChild(s); continue; }
      if (e.heading) { const s = document.createElement('div'); s.className = 'olkt-sub'; s.textContent = e.heading; menu.appendChild(s); continue; }
      const b = document.createElement('button');
      b.type = 'button';
      b.setAttribute('role', 'menuitem');
      b.textContent = e.label;
      if (e.indent) b.style.paddingLeft = (12 + e.indent * 12) + 'px';
      if (e.disabled) b.disabled = true;
      if (e.swatch !== undefined) {
        const sw = document.createElement('span');
        sw.style.cssText = 'display:inline-block;width:10px;height:10px;border-radius:2px;margin-right:8px;vertical-align:-1px;' + (e.swatch ? 'background:' + e.swatch : 'border:1px solid currentColor;opacity:.6');
        b.prepend(sw);
      }
      b.addEventListener('click', ev => { ev.stopPropagation(); closeMenus(); e.run(); });
      menu.appendChild(b);
    }
    document.body.appendChild(menu);
    const r = menu.getBoundingClientRect();
    menu.style.left = Math.min(x, innerWidth - r.width - 8) + 'px';
    menu.style.top = Math.min(y, innerHeight - r.height - 8) + 'px';
    const first = menu.querySelector('button:not(:disabled)');
    if (first) first.focus();
  }

  function rename(anchor, value, commit) {
    closeMenus();
    const r = anchor.getBoundingClientRect();
    const input = document.createElement('input');
    input.className = 'olkt-rename';
    input.value = value;
    input.style.left = r.left + 'px';
    input.style.top = r.top + 'px';
    input.style.width = Math.max(120, r.width) + 'px';
    input.style.height = r.height + 'px';
    let done = false;
    const finish = ok => {
      if (done) return;
      done = true;
      input.remove();
      if (ok) commit(input.value.trim());
    };
    input.addEventListener('keydown', ev => {
      ev.stopPropagation();
      if (ev.key === 'Enter') finish(true);
      if (ev.key === 'Escape') finish(false);
    });
    input.addEventListener('blur', () => finish(true));
    document.body.appendChild(input);
    input.focus();
    input.select();
  }

  const newId = () => 'g' + Date.now().toString(36) + Math.random().toString(36).slice(2, 5);

  function addGroupAfter(node) {
    const at = locate(node);
    const g = { id: newId(), label: 'New group', items: [] };
    if (at) at.siblings.splice(at.index + 1, 0, g); else cfg.favorites.push(g);
    save();
    renameGroupSoon(g);
  }

  function renameGroupSoon(g) {
    requestAnimationFrame(() => {
      const h = document.querySelector(`.olkt-head[data-group=${q(g.id)}]`);
      // By id at commit: fresh state may have replaced the tree while the box was open.
      if (h) rename(h, g.label, v => { const live = findGroup(g.id); if (v && live) { live.label = v; save(); } });
    });
  }

  function move(node, delta) {
    const at = locate(node);
    if (!at) return;
    const to = at.index + delta;
    if (to < 0 || to >= at.siblings.length) return;
    at.siblings.splice(at.index, 1);
    at.siblings.splice(to, 0, node);
    save();
  }

  function moveTo(node, group) {
    const at = locate(node);
    if (!at) return;
    at.siblings.splice(at.index, 1);
    (group ? group.items : cfg.favorites).push(node);
    if (group && folds[group.id]) toggleFold(group.id);
    save();
  }

  function groupMenu(g, header, x, y) {
    const at = locate(g);
    // Each action finds the group by id when it runs; fresh state since the menu opened
    // may have replaced the tree, and a group another window deleted is left alone.
    const live = fn => () => { const cur = findGroup(g.id); if (cur) fn(cur); };
    showMenu(x, y, [
      { label: 'Rename group', run: () => rename(header, g.label, v => { const cur = findGroup(g.id); if (v && cur) { cur.label = v; save(); } }) },
      { label: 'New group below', run: live(cur => addGroupAfter(cur)) },
      { label: 'New subgroup', run: live(cur => {
        const sub = { id: newId(), label: 'New group', items: [] };
        cur.items.push(sub);
        if (folds[cur.id]) folds[cur.id] = false;
        save();
        renameGroupSoon(sub);
      }) },
      '-',
      { label: 'Move up', disabled: !at || at.index === 0, run: live(cur => move(cur, -1)) },
      { label: 'Move down', disabled: !at || at.index === at.siblings.length - 1, run: live(cur => move(cur, 1)) },
      '-',
      { label: 'Delete group (keeps its folders)', run: live(cur => {
        const pos = locate(cur);
        if (!pos) return;
        pos.siblings.splice(pos.index, 1, ...cur.items);
        delete folds[cur.id];
        save();
      }) },
    ]);
  }

  function folderMenu(node, item, x, y) {
    const at = locate(node);
    const title = item.getAttribute('title') || '';
    const stripped = title.replace(/ - [\d,]+ items?( \([\d,]+ unread\))?$/, '');
    const original = stripped !== title ? stripped : (folderData(item) || {}).name || title || node.folder;
    // Each action looks its nodes up again when it runs: fresh state since the menu
    // opened may have replaced the tree these were read from.
    const self = () => findFolder(node.folder) || node;
    const targets = [{ heading: 'MOVE TO' }, { label: 'Top level', indent: 0, disabled: !at || !at.parent, run: () => moveTo(self(), null) }];
    for (const { n: g, depth } of groups()) {
      // A group deleted since the menu opened is no target; moving into its old copy
      // would take the folder out of the tree.
      targets.push({ label: g.label, indent: depth + 1, disabled: at && at.parent === g, run: () => { const cur = findGroup(g.id); if (cur) moveTo(self(), cur); } });
    }
    showMenu(x, y, [
      { label: 'Color...', run: () => colorMenu(item, x, y) },
      '-',
      { label: 'Rename (short label)', run: () => rename(item, node.label || original, v => { self().label = v && v !== original ? v : undefined; save(); }) },
      { label: 'Use original name', disabled: !node.label, run: () => { delete self().label; save(); } },
      { label: 'New group below', run: () => addGroupAfter(self()) },
      '-',
      { label: 'Move up', disabled: !at || at.index === 0, run: () => move(self(), -1) },
      { label: 'Move down', disabled: !at || at.index === at.siblings.length - 1, run: () => move(self(), 1) },
      '-',
      ...targets,
    ]);
  }

  function onListContextMenu(ev) {
    // Plain right-click keeps Outlook's own menu; Shift+right-click opens ours.
    if (!ev.shiftKey) return;
    const item = ev.target.closest('[role="treeitem"]');
    const folder = item && item.getAttribute('data-folder-name');
    let node = folder && findFolder(folder);
    if (!node && folder && cfg.favorites.length && !matchesAnyGroup(folder) && placeUnplaced()) node = findFolder(folder);
    if (!node) { onColorContextMenu(ev); return; }
    ev.preventDefault();
    ev.stopPropagation();
    folderMenu(node, item, ev.clientX, ev.clientY);
  }

  // ==== folder colors ====
  // Outlook colors a folder icon through the custom property --customColor on the
  // element around the icon, and offers no way to set it on a shared mailbox's folders.
  // Here any folder row, shared or not, takes one of the 15 colors Outlook's own picker
  // offers, in its order, with its dark and light theme values (read from Outlook's
  // FolderColorPicker). Shift+right-click, Color... A choice is saved as the color's name
  // per folder, so it follows the theme. The row's icon box gets data-olkt-color and a
  // stylesheet rule overrides --customColor with !important, which outranks Outlook's own
  // inline value without touching it, so "Automatic" (dropping the attribute) shows
  // whatever Outlook draws now.
  // name, label, dark theme, light theme
  const FOLDER_COLORS = [
    ['cranberry', 'Red', '#DC626D', '#C50F1F'], ['peach', 'Orange', '#FFBA66', '#FF8C00'],
    ['gold', 'Yellow', '#F2C661', '#EAA300'], ['bronze', 'Copper', '#CA8057', '#A74109'],
    ['lime', 'Light green', '#A4CC6C', '#73AA24'],
    ['dark_green', 'Green', '#4DA64D', '#0B6A0B'], ['light_teal', 'Aqua', '#58D3DB', '#00B7C3'],
    ['dark_teal', 'Teal', '#41A3A3', '#006666'], ['light_blue', 'Light blue', '#83BDEB', '#3A96DD'],
    ['dark_blue', 'Steel blue', '#4178A3', '#003966'],
    ['lavender', 'Lavender', '#A79CF1', '#7160E8'], ['dark_purple', 'Purple', '#7E5CA7', '#401B6C'],
    ['pink', 'Pink', '#EF85C8', '#E43BA6'], ['magenta', 'Magenta', '#D957A8', '#BF0077'],
    ['silver', 'Silver', '#B3BFC2', '#859599'],
  ];
  let folderColors = {};
  // Read from the theme's background token: Outlook keeps the "dark" class on the html
  // element after a switch to the light theme, so the class is only a fallback.
  function isDarkTheme() {
    const h = document.documentElement;
    // A skin writes its colors as rgb(); Outlook as #rrggbb. Either decides, so folder colors
    // follow a light skin on a dark Outlook too.
    const v = getComputedStyle(h).getPropertyValue('--colorNeutralBackground1').trim();
    const m = /^#([0-9a-f]{6})$/i.exec(v), c = /^rgb\((\d+), (\d+), (\d+)\)$/.exec(v);
    const n = m ? parseInt(m[1], 16) : c ? (c[1] << 16) | (c[2] << 8) | +c[3] : -1;
    if (n >= 0) return ((n >> 16) * 299 + ((n >> 8) & 255) * 587 + (n & 255) * 114) / 1000 < 128;
    if (h.classList.contains('dark')) return true;
    if (h.classList.contains('light')) return false;
    return matchMedia('(prefers-color-scheme: dark)').matches;
  }
  function loadColors() {
    try { const v = JSON.parse(store.getItem(COLORS_KEY) || '{}'); folderColors = v && typeof v === 'object' && !Array.isArray(v) ? v : {}; } catch { folderColors = {}; }
  }
  loadColors();
  const colorIcon = row => row.querySelector(':scope > div > div > i');
  // A folder is known by Outlook's folder id, which its Favorites row and its tree row share
  // and which survives a rename. A row drawn without one (a mailbox root) falls back to its
  // account and name.
  function colorKey(row) {
    const id = drawnProp(row, 'folderId', 4, v => (typeof v === 'string' ? v : ''));
    if (id) return 'id:' + id;
    const name = row.getAttribute('data-folder-name') || '';
    return accountOf(name, row) + '|' + name.replace(/ \([^()]+@[^()]+\)$/, '');
  }
  let colorsDark = null;
  let colorStyle = null;
  function ensureFolderColors() {
    const any = Object.keys(folderColors).length > 0;
    if (!any && !document.querySelector('[data-olkt-color]')) return;
    const dark = isDarkTheme();
    if (!colorStyle || !colorStyle.isConnected || dark !== colorsDark) {
      colorsDark = dark;
      if (!colorStyle || !colorStyle.isConnected) {
        colorStyle = document.createElement('style');
        colorStyle.id = 'olkt-colors';
        document.head.appendChild(colorStyle);
      }
      colorStyle.textContent = FOLDER_COLORS.map(c => `[data-olkt-color="${c[0]}"]{--customColor:${c[dark ? 2 : 3]}!important}`).join('');
    }
    for (const row of document.querySelectorAll(`${PANE} [role="treeitem"][data-folder-name]`)) {
      const icon = colorIcon(row);
      const box = icon && icon.parentElement;
      if (!box) continue;
      const name = any ? folderColors[colorKey(row)] : '';
      if (name && FOLDER_COLORS.some(c => c[0] === name)) setAttr(box, 'data-olkt-color', name);
      else if (box.hasAttribute('data-olkt-color')) box.removeAttribute('data-olkt-color');
    }
  }
  // The mod keeps a value only up to 32,767 characters (what Windhawk's portable storage
  // reads back whole), so a color that would push the list past that is refused, with a note.
  const COLORS_MAX = 32767;
  function setFolderColor(key, name, x, y) {
    const next = { ...folderColors };
    if (name) next[key] = name; else delete next[key];
    const text = JSON.stringify(next);
    if (text.length > COLORS_MAX) {
      showMenu(x, y, [{ heading: 'TOO MANY FOLDER COLORS' }, { label: 'Set some folders back to Automatic first', disabled: true, run: () => {} }]);
      return;
    }
    folderColors = next;
    try { store.setItem(COLORS_KEY, text); } catch {}
    ensureFolderColors();
  }
  // The folder is looked up once, when the menu opens: Outlook may redraw or reuse the row
  // before an entry is clicked.
  function colorMenu(row, x, y) {
    const key = colorKey(row);
    const cur = folderColors[key];
    const dark = isDarkTheme();
    showMenu(x, y, [
      { heading: 'COLOR' },
      { label: 'Automatic', swatch: '', disabled: !cur, run: () => setFolderColor(key, null, x, y) },
      '-',
      ...FOLDER_COLORS.map(c => ({ label: c[1] + (cur === c[0] ? ' (current)' : ''), swatch: c[dark ? 2 : 3], run: () => setFolderColor(key, c[0], x, y) })),
    ]);
  }
  function onColorContextMenu(ev) {
    if (!ev.shiftKey) return;
    const row = ev.target.closest('[role="treeitem"][data-folder-name]');
    if (!row || !row.closest(PANE) || !colorIcon(row)) return;
    if (boundList && boundList.contains(row) && ev.currentTarget !== boundList) return;  // the list's own handler takes it
    ev.preventDefault();
    ev.stopPropagation();
    colorMenu(row, ev.clientX, ev.clientY);
  }
  // A theme switch changes no element the observer watches, so the colors check the theme
  // every two seconds, and only while one is set.
  let themeTimer = 0;
  const onThemeTick = () => {
    store.arm();
    // arm() can start a newer copy (see pullOpener), which has already removed this one.
    if (!current()) return;
    listen(); applySkin(); if (Object.keys(folderColors).length && isDarkTheme() !== colorsDark) ensureFolderColors();
  };
  function restoreFolderColors() {
    document.querySelectorAll('[data-olkt-color]').forEach(box => box.removeAttribute('data-olkt-color'));
    if (colorStyle) colorStyle.remove();
  }

  // Favorites that are in no group yet (all of them, on a new install) show at the
  // top in Outlook's order. The first time one is edited, all of them join the tree
  // there, in that order, so the list looks the same and each can then be moved.
  // A caller about to save anyway passes unsaved, so the edit goes out as one save.
  function placeUnplaced(unsaved) {
    const hidden = new Set(cfg.hide);
    const names = favoriteNames().filter(n => !hidden.has(n) && !findFolder(n) && !matchesAnyGroup(n));
    if (!names.length) return false;
    cfg.favorites.unshift(...names.map(folder => ({ folder })));
    if (!unsaved) save();
    return true;
  }

  // ==== calendar module ====
  // Left list: one row per account (the expanded account heading and "Show all" go, and
  // each account's "Calendar" row shows the account's short label); a narrower pane.
  // Time zones: compact columns with labels like "10p", the primary zone (the column
  // next to the grid) bright, the others dim and darker outside 9 to 5 in their zone.
  // Tiles: title and time; the location and organizer lines go.
  const CAL = cfg.calendar || {};
  // Hooks that hold in every display language: the module's data-app-section, Outlook's own
  // ids for the left pane, and roles. (The region's aria-label, "date selection", is translated.)
  const CALPANE = '[data-app-section="CalendarModule"] #leftPaneScrollContainer';
  const CALNAV = `${CALPANE} > [role="navigation"]`;
  const CALTILE = '[data-calitemid] [role="button"]';
  // Each calendar pass reads Outlook's English labels first (what it was built on) and, where
  // they are missing or in another language, the data Outlook draws from: the event behind a
  // tile, the calendar behind a row, the Date behind a gutter label.
  const fiberOf = el => el ? liveFiber(el) : null;
  const upProp = (el, prop, depth, ok) => {
    try { for (let f = fiberOf(el), i = 0; f && i < depth; f = f.return, i++) { const v = f.memoizedProps && f.memoizedProps[prop]; if (v && ok(v)) return v; } } catch {}
    return null;
  };
  const calItem = el => upProp(el && el.closest('[data-calitemid]'), 'item', 3, v => v.Start instanceof Date && v.End instanceof Date);
  const calEntry = opt => upProp(opt, 'calendarEntry', 9, v => typeof v === 'object' && typeof v.CalendarName === 'string');
  const gutterHour = t => { const d = upProp(t, 'time', 2, v => v instanceof Date); return d ? d.getHours() : null; };
  // Outlook's dates keep its own time zone (getHours and the rest answer in it), so a time is
  // put from those fields on a plain local date: formatting the instant would use Windows' zone.
  // Outlook's clock (12 or 24-hour) shows in its own day-view gutter: a label drawn for 1 PM to
  // 9 PM starts with one digit on a 12-hour clock and two on a 24-hour one, in any script's
  // digits. Until a gutter has been seen (month view), the locale's own clock is used and the
  // gutter looked for again.
  let hhmm = null, clockLooked = 0;
  const outlookClock = () => {
    for (const t of document.querySelectorAll('time')) {
      const h = gutterHour(t);
      if (h === null || h < 13 || h > 21 || t.parentElement.querySelectorAll(':scope > time').length < 12) continue;
      const run = (/\p{Nd}+/u.exec(t.textContent) || [''])[0].length;
      if (run === 1) return 'h12';
      if (run === 2) return 'h23';
    }
    return null;
  };
  const fmt = () => {
    if (hhmm && (hhmm.known || Date.now() - clockLooked < 2000)) return hhmm.f;
    clockLooked = Date.now();
    const cycle = outlookClock();
    hhmm = { known: !!cycle, f: new Intl.DateTimeFormat([], cycle ? { hour: 'numeric', minute: '2-digit', hourCycle: cycle } : { hour: 'numeric', minute: '2-digit' }) };
    return hhmm.f;
  };
  const wall = d => new Date(2000, 0, 1, d.getHours(), d.getMinutes());
  // An event ending at midnight ends before it starts on the plain local date; a range across
  // two dates would print them, so its two times are put side by side instead.
  const timeRange = (a, b) => { const s = wall(a), e = wall(b); return e < s ? `${fmt().format(s)} \u2013 ${fmt().format(e)}` : fmt().formatRange(s, e); };
  const timeOf = d => fmt().format(wall(d));
  // A timed event within one day: the only kind whose time fits a tile line.
  // Read through the date's own fields, which answer in Outlook's zone; an end at midnight the
  // next day still counts as the same day.
  const sameDay = it => !it.IsAllDayEvent && (ymd(it.Start) === ymd(it.End)
    || (it.End.getHours() === 0 && it.End.getMinutes() === 0 && ymd(it.End) === ymd(new Date(it.Start.getFullYear(), it.Start.getMonth(), it.Start.getDate() + 1))));
  function calendarCss(out) {
    const w = CAL.paneWidth;
    if (w) {
      // Not while the navigation pane is hidden: Outlook then slides the view left by its own
      // pane width (234px), so a narrowed pane would leave the view's edge under the left rail.
      out.push(`html:not([data-olkt-nav-hidden]) body:not(:has(button[aria-label="Show navigation pane"])) ${CALPANE}{width:${w}px!important;min-width:${w}px!important;max-width:${w}px!important}`);
      // The month picker is a fixed 7 x 28px table in 12px padding; tighten both to fit.
      out.push(`${CALNAV} div:has(> [role="grid"]){padding-left:4px!important;padding-right:4px!important}`);
      out.push(`${CALNAV} div:has([role="grid"]){width:auto!important;max-width:100%!important;box-sizing:border-box}`);
      out.push(`${CALNAV} [role="grid"]{margin-left:0!important;width:auto!important}`);
      out.push(`${CALNAV} .fui-CalendarDay__header{width:auto!important}`);
      // The month and year label (a button, or a plain div while the month is collapsed) also
      // carries a 20px left indent, which at a narrowed pane is the difference between fitting
      // and not: measured at 180px, the header splits as 20px margin, 91px button and 56px
      // arrows, while the longest labels ("September 2027") need 104px and the button clips at
      // overflow hidden. Dropping the indent gives it 111px.
      // Outlook's "Date selector" chevron (collapse or expand the month) is absolutely placed
      // 9px in and 32px wide, right over that indent, so it covers the month's first letters.
      // Pull it to the pane edge at 22px and start the label's text 15px in, just past it; the
      // two arrows go from 28px to 22px each to pay for that, leaving 108px of text.
      out.push(`${CALNAV} .fui-CalendarDay__monthAndYear{flex:1 1 auto!important;min-width:0!important;width:auto!important;margin-left:0!important;padding-left:15px!important}`);
      out.push(`${CALNAV} button[aria-expanded]:has(+ div [role="grid"]){margin-left:0!important;width:22px!important;min-width:22px!important;padding:0!important}`);
      out.push(`${CALNAV} .fui-CalendarDay__headerIconButton{flex-basis:22px!important;width:22px!important;min-width:22px!important}`);
      out.push(`${CALNAV} [role="grid"] :is(td,th){padding-left:0!important;padding-right:0!important}`);
    }
    if (S.calendarRowPerAccount) {
      out.push(`${CALNAV} div:has(> [id^="calendarAccountGroupHeader"][aria-expanded="true"]):has(~ div [data-olkt-label]){display:none}`);
      out.push(`${CALNAV} :is(button[title="Show all calendars"], div:has(> [id^="calendarAccountGroupHeader"]) + div > button:last-child){display:none}`);
      out.push(`[data-olkt-label]{visibility:hidden;position:relative}`);
      out.push(`[data-olkt-label]::after{content:attr(data-olkt-label);visibility:visible;position:absolute;left:0;top:0;white-space:nowrap}`);
    }
    if (S.compactTimeZones) {
      const zw = 32;  // the width Outlook gives a time-zone column once it is compact
      out.push(`[data-olkt-tz]{width:${zw}px!important;min-width:${zw}px!important;max-width:${zw}px!important}`);
      out.push(`time[data-olkt-short]{font-size:0!important}`);
      out.push(`time[data-olkt-short]::after{content:attr(data-olkt-short);font-size:10.5px;font-variant-numeric:tabular-nums}`);
      out.push(`[data-olkt-tz="pri"] time{color:var(--colorNeutralForeground1,#e6e6e6)!important;font-weight:600}`);
      out.push(`[data-olkt-tz="sec"] time{color:var(--colorNeutralForeground3,#9a9a9a)!important}`);
      out.push(`[data-olkt-tz="sec"] time[data-olkt-off]{color:var(--colorNeutralForeground4,#555)!important}`);
      out.push(`[data-olkt-tz] p{font-size:10.5px!important}`);
    }
    // Tiles only in the hourly grid (Day, Work week, Week); Month view tiles are one line.
    const GRID = 'body:has([data-tabid="surfaceHeader_timeStripHeader"])';
    if (S.tileTimes) {
      // Only tiles whose time was read (data-olkt-time): all-day and unusual tiles keep every line.
      // The lines after the title go; a Join button row before it stays, beside the title.
      out.push(`${GRID} ${CALTILE} > div > [data-olkt-time] ~ div:not(:has(i)){display:none!important}`);
      out.push(`${GRID} ${CALTILE} > div:has(> [data-olkt-time]) > div:has(> button:only-child):not([data-olkt-time]){float:right;margin-left:4px}`);
      out.push(`${GRID} [data-olkt-time]::after{content:attr(data-olkt-time);display:block;font-weight:400;font-size:11.5px;opacity:.8}`);
    }
    // Overlaps (ensureOverlap): two events cascade, the later one 18px in and on top;
    // three or more become one merged tile listing them, over the hidden originals.
    out.push(`[data-olkt-ov="c0"]{left:0!important;right:0!important}`);
    for (let i = 1; i < 4; i++) out.push(`[data-olkt-ov="c${i}"]{left:${i * 18}px!important;right:0!important;z-index:${i + 1};box-shadow:-2px 0 0 var(--olkt-cal-bg,#1f1f1f)}`);
    out.push(`[data-olkt-ov^="c"]:hover{z-index:4!important}`);
    out.push(`[data-olkt-ov="m"]{opacity:0!important;pointer-events:none!important}`);
    out.push(`.olkt-merge{position:absolute;left:0;right:0;margin:1px 2px;z-index:3;box-sizing:border-box;display:flex;overflow:hidden;border-radius:4px;border:1px solid var(--colorNeutralStroke1,#474747);background:var(--colorNeutralBackground3,#2b2b2b);color:var(--colorNeutralForeground1,#fff);font-size:11.5px;line-height:15px}`);
    out.push(`.olkt-merge:is(:hover,:focus-within){height:auto!important;min-height:var(--h);z-index:6;box-shadow:0 4px 12px rgba(0,0,0,.5)}`);
    // The rail carries one segment per event at its true offset and duration, each in a lane
    // of its own so two that overlap never cover each other.
    // The rail keeps the calendar's own scale: its height is the cluster's real span in
    // pixels and it does not stretch, so expanding the card on hover cannot restretch the
    // segments away from the rows, which are placed in those same pixels.
    out.push(`.olkt-merge .rail{position:relative;flex:none;align-self:flex-start;width:calc(var(--lanes,1) * 5px + 3px);background:var(--colorNeutralBackground1,#201f1e);border-right:1px solid var(--colorNeutralStroke2,#3a3a38)}`);
    out.push(`.olkt-merge .rail i{position:absolute;width:4px;border-radius:3px;background:var(--edge,#479ef5)}`);
    // The rows' full height lives on the spacer inside the body rather than on the body, so
    // a collapsed card scrolls through them instead of being exactly as tall as they are.
    out.push(`.olkt-merge .body{flex:1;min-width:0;overflow-y:auto;scrollbar-width:none}`);
    out.push(`.olkt-merge .pad{position:relative}`);
    out.push(`.olkt-merge .cn{position:absolute;top:2px;right:3px;z-index:4;font-size:9.5px;font-weight:700;line-height:1;color:var(--colorNeutralForeground3,#adadad);background:var(--colorNeutralStroke2,#3a3a38);border-radius:8px;padding:2px 6px;pointer-events:none}`);
    out.push(`.olkt-merge .crow{position:absolute;left:4px;right:4px;border-left:3px solid var(--edge,#479ef5);padding-left:4px;border-radius:2px;cursor:pointer}`);
    out.push(`.olkt-merge .crow:hover{background:var(--colorNeutralBackground1Hover,#333)}`);
    out.push(`.olkt-merge .crow b{display:block;font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}`);
    // Both lines stay on one line each: a wrapped time would make the row taller than the
    // height the rows are spaced by, and they would then sit on top of one another.
    out.push(`.olkt-merge .crow small{display:block;opacity:.75;font-variant-numeric:tabular-nums;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}`);
  }

  // ==== Other inbox under Focused ====
  // While an inbox shows its Focused tab, the bottom of the message list holds the Other
  // tab's newest conversations (read through Outlook's session), with a drag grip on its top
  // edge. A row opens that message in its own Outlook window.
  const OTHER_H_KEY = 'olkt-other-height';
  const OTHER_REFRESH = 120000;
  let otherEl = null;
  let other = null;          // { account, messages } or { account, error }
  let otherAccount = null;
  let otherAsked = 0;
  const OTHER_PAGE = 40;
  const OTHER_WAIT = 20000; // no reply by then: show Outlook's own Other tab again
  let otherLimit = OTHER_PAGE;
  let otherHeight = Number(store.getItem(OTHER_H_KEY)) || 0; // 0 = 40% of the column

  function setOther(data) {
    if (data && data.account === otherAccount) {
      // A failed refresh or "Show more" keeps the messages already shown.
      const keep = data.error && other && other.messages && other.messages.length;
      if (!keep) other = data;
      else if (otherLimit > other.messages.length) otherLimit = Math.max(OTHER_PAGE, otherLimit - OTHER_PAGE); // that page failed
      renderOther();
    }
    return 'other ' + ((data && data.messages) || []).length; }
  let otherRun = 0;
  function askOther() {
    otherAsked = Date.now();
    // Only the newest request may answer: a refresh and a "Show more" can overlap.
    const account = otherAccount, run = ++otherRun;
    fetchOther(account, otherLimit).then(data => { if (run === otherRun && current()) setOther(data); }, err => { if (run === otherRun && current()) setOther({ account, error: err.message }); });
  }

  function otherCss(out) {
    // Sizes come from a live Outlook header and row (measureList), so density changes carry over.
    // A section that failed (data-err) steps aside and Outlook's Other tab comes back.
    out.push(`body:has(.olkt-other:not([data-err])) [data-olkt-othertab]{display:none!important}`);
    out.push(`.olkt-other[data-err]{display:none!important}`);
    out.push(`.olkt-other{flex:none;position:relative;display:flex;flex-direction:column;box-sizing:border-box;min-height:80px;margin-top:8px;border-top:1px solid var(--olkt-stroke,#525252);font-size:var(--o-fs,12px);line-height:var(--o-lh,16px);color:var(--colorNeutralForeground1,#d6d6d6)}`);
    // The gap paints over the column's side borders, so Focused and Other read as two cards.
    out.push(`.olkt-other::before{content:"";position:absolute;left:-1px;right:-1px;top:-9px;height:8px;background:var(--olkt-ground,#141414);border-top:1px solid var(--olkt-stroke,#525252)}`);
    out.push(`:has(> [role="tablist"] + .olkt-other-toggle){display:flex!important;flex-direction:row!important;align-items:center}`);
    out.push(`.olkt-other-toggle[aria-pressed="true"]{color:var(--colorBrandForeground1,#479ef5)}`);
    out.push(`.olkt-other-toggle svg{width:16px;height:16px;fill:none;stroke:currentColor;stroke-width:1.2}`);
    out.push(`.olkt-other-grip{position:absolute;left:0;right:0;top:-9px;height:8px;cursor:row-resize;z-index:2;display:flex;align-items:center;justify-content:center}`);
    out.push(`.olkt-other-grip::after{content:"";width:40px;height:3px;border-radius:2px;background:var(--colorNeutralStroke1,#474747)}`);
    out.push(`.olkt-other-grip:hover::after{background:var(--colorBrandStroke1,#4aa3f0)}`);
    out.push(`.olkt-other-head{flex:none;display:flex;align-items:center;height:38px;padding-left:var(--o-x,67px);background:var(--o-rowbg,#292929);border-bottom:1px solid var(--olkt-ground,#141414)}`);
    out.push(`.olkt-other-head span{position:relative;font-size:14px;line-height:20px;font-weight:600;color:var(--colorNeutralForeground1,#fff)}`);
    out.push(`.olkt-other-head span::after{content:"";position:absolute;left:0;right:0;bottom:-5px;height:3px;border-radius:2px;background:var(--colorBrandStroke1,#479ef5)}`);
    out.push(`.olkt-other-list{flex:1;min-height:0;overflow-y:auto;background:var(--olkt-ground,#141414)}`);
    out.push(`.olkt-ogrp{display:flex;align-items:center;height:var(--o-gh,25px);padding-left:var(--o-gx,67px);position:relative;background:var(--o-gbg,#141414);font-size:var(--o-gfs,12px);font-weight:600;color:var(--colorNeutralForeground1,#fff);cursor:pointer;user-select:none}`);
    out.push(`.olkt-ogrp svg{position:absolute;left:calc(var(--o-gx,67px) - 28px);width:12px;height:12px;fill:none;stroke:currentColor;stroke-width:1.4;transition:transform .12s}`);
    out.push(`.olkt-ogrp[aria-expanded="false"] svg{transform:rotate(-90deg)}`);
    out.push(`.olkt-orow{position:relative;display:grid;grid-template-columns:1fr auto;column-gap:8px;padding:var(--o-pad,6px) 24px var(--o-pad,6px) var(--o-x,67px);background:var(--o-rowbg,#292929);border-bottom:1px solid var(--olkt-ground,#141414);cursor:pointer}`);
    out.push(`.olkt-orow:hover{background:var(--colorNeutralBackground1Hover,#333)}`);
    out.push(`.olkt-orow > *{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}`);
    out.push(`.olkt-orow .olkt-ofrom{grid-column:1 / span 2;color:var(--colorNeutralForeground1,#fff)}`);
    out.push(`.olkt-orow .olkt-osubj{color:var(--colorNeutralForeground1,#fff)}`);
    out.push(`.olkt-orow .olkt-otime{text-align:right;color:var(--colorNeutralForeground1,#fff);font-variant-numeric:tabular-nums}`);
    out.push(`.olkt-orow .olkt-oprev{grid-column:1 / span 2;color:var(--colorNeutralForeground3,#adadad)}`);
    out.push(`.olkt-coin{position:absolute;left:var(--o-avx,calc(var(--o-x,67px) - var(--o-av,28px) - 9px));top:var(--o-avy,var(--o-pad,6px));width:var(--o-av,28px);height:var(--o-av,28px);border-radius:50%;display:flex;align-items:center;justify-content:center;font-size:calc(var(--o-av,28px) * .4);font-weight:600;overflow:visible}`);
    out.push(`.olkt-orow.unread::before{content:"";position:absolute;left:0;top:0;bottom:0;width:3px;background:var(--colorBrandForeground1,#479ef5)}`);
    out.push(`.olkt-orow.unread .olkt-ofrom{font-weight:600}`);
    out.push(`.olkt-orow.unread .olkt-osubj,.olkt-orow.unread .olkt-otime{font-weight:600;color:var(--colorBrandForeground1,#479ef5)}`);
    out.push(`.olkt-other .olkt-none{padding:10px var(--o-x,67px);color:var(--colorNeutralForeground3,#a3a3a3)}`);
    out.push(`.olkt-other .olkt-omore{display:block;padding:10px var(--o-x,67px);color:var(--colorBrandForeground1,#479ef5);cursor:pointer}`);
    out.push(`.olkt-other .olkt-omore:hover{text-decoration:underline}`);
    out.push(`.olkt-orow:focus-visible,.olkt-ogrp:focus-visible,.olkt-omore:focus-visible,.olkt-nrow:focus-visible,.olkt-ngrp:focus-visible{outline:2px solid var(--colorStrokeFocus2,#fff);outline-offset:-2px}`);
    // Cloned (native) parts: Outlook's classes draw them; only the header, fold and scrollbar are ours.
    out.push(`.olkt-other-head.native{padding-left:0;border-bottom:0;align-items:center}`);
    out.push(`.olkt-other-head.native > *{flex:none}`);
    out.push(`.olkt-nrow{cursor:pointer}`);
    out.push(`.olkt-ngrp[aria-expanded="false"] > i{transform:rotate(-90deg)}`);
    out.push(`.olkt-other-list{scrollbar-width:thin;scrollbar-color:var(--colorNeutralStroke1,#5c5c5c) transparent}`);
  }

  // The selected folder's account when it is an inbox ("inbox (name@domain)").
  function inboxAccount() {
    const sel = document.querySelector('[role="treeitem"][aria-selected="true"]');
    if (!sel) {
      // Right after startup no folder is selected yet; the URL still says which inbox shows.
      // A cold start sits at /mail/ (or /mail/<address>/) with no folder named at all, and
      // that is the account's inbox, so the folder part is optional.
      let path = location.pathname;
      try { path = decodeURIComponent(path); } catch {}
      const u = /^\/mail\/(?:([^/]+@[^/]+)\/)?(?:inbox)?(?:\/|$)/i.exec(path);
      return u ? ((u[1] || primary()).toLowerCase() || null) : null;
    }
    const name = sel.getAttribute('data-folder-name') || '';
    const type = (folderData(sel) || {}).type;
    if (type ? type !== 'inbox' : !/^inbox\b/i.test(name)) return null;
    const m = /\(([^)\s]+@[^)\s]+)\)/.exec(name);
    return ((m ? m[1] : primary()) || '').toLowerCase() || null;
  }
  // Outlook's Focused and Other tabs: by their English names, or else, in another display
  // language, the message list's two-tab list (Focused first). A tab's name is its text leaf
  // that is not a number (the unread count).
  function inboxTabs() {
    const tabs = [...document.querySelectorAll('[role="tab"]')];
    let focused = tabs.find(t => t.textContent.startsWith('Focused'));
    let other = tabs.find(t => t.textContent.startsWith('Other'));
    if (!focused) {
      const list = [...document.querySelectorAll('[data-app-section="MessageList"] [role="tablist"]')].find(l => l.querySelectorAll('[role="tab"]').length === 2);
      if (list) [focused, other] = list.querySelectorAll('[role="tab"]');
    }
    return { focused: focused || null, other: other || null };
  }
  const tabName = tab => tab && [...tab.querySelectorAll('span')].find(x => !x.children.length && x.textContent.trim() && !/^[\d,]+$/.test(x.textContent.trim()));
  function focusedTabActive() {
    const tab = inboxTabs().focused;
    return !!tab && tab.getAttribute('aria-selected') === 'true';
  }

  function ensureOther() {
    const col = cfg.otherCard && document.querySelector(MSGLIST);
    if (col) ensureOtherToggle();
    const account = col && otherSplit && focusedTabActive() ? inboxAccount() : null;
    if (!account) { if (otherEl) { otherEl.remove(); otherEl = null; } return; }
    // Other shows below Focused, so its tab goes (CSS hides it while the section works).
    const otherTab = inboxTabs().other;
    if (otherTab && !otherTab.hasAttribute('data-olkt-othertab')) otherTab.setAttribute('data-olkt-othertab', '');
    if (account !== otherAccount) { other = null; otherAccount = account; otherLimit = OTHER_PAGE; askOther(); }
    else if (Date.now() - otherAsked > OTHER_REFRESH) askOther();
    else if (!other && Date.now() - otherAsked > OTHER_WAIT) { other = { account, error: 'no reply' }; renderOther(); }
    if (!otherEl || !otherEl.isConnected || otherEl.parentElement !== col) {
      if (otherEl) otherEl.remove();
      otherEl = el('div', 'olkt-other');
      col.appendChild(otherEl);
      renderOther();
    } else if (otherEl.dataset.account !== account) renderOther();
  }

  function renderOther() {
    if (!otherEl || !otherEl.isConnected) return;
    const col = otherEl.parentElement;
    let bgEl = col, bg = 'rgba(0, 0, 0, 0)';
    while (bgEl && (bg === 'rgba(0, 0, 0, 0)' || bg === 'transparent')) { bgEl = bgEl.parentElement; bg = bgEl ? getComputedStyle(bgEl).backgroundColor : bg; }
    otherEl.style.setProperty('--olkt-ground', bg);
    otherEl.style.setProperty('--olkt-stroke', getComputedStyle(col).borderTopColor);
    otherEl.style.height = Math.min(otherHeight || Math.round(col.clientHeight * 0.4), Math.round(col.clientHeight * 0.8)) + 'px';
    otherEl.dataset.account = otherAccount;
    otherEl.toggleAttribute('data-err', !!(other && other.error));
    Object.assign(listMetrics, measureList(col));
    for (const [k, v] of Object.entries(listMetrics)) otherEl.style.setProperty('--o-' + k, v);
    captureTemplates(col);
    const keepScroll = otherEl.querySelector('.olkt-other-list')?.scrollTop || 0;
    otherEl.replaceChildren();
    const grip = el('div', 'olkt-other-grip');
    grip.title = 'Drag to resize; double-click to reset';
    bindOtherGrip(grip);
    const msgs = other && other.messages;
    const head = el('div', 'olkt-other-head');
    let ourLabel = null, liveLabel = null, tabEl = null;
    if (tpl.tab) {
      // Outlook's own Focused tab, relabeled, at the same spot in a header of the same size.
      const tab = tpl.tab.node.cloneNode(true);
      let label = null;
      // Named as Outlook names its own Other tab, in whatever language that is.
      const otherName = (tabName(inboxTabs().other) || {}).textContent || 'Other';
      // Every span with the Focused name: Fluent draws it twice, once to reserve the width.
      const focusedName = (tabName(tab) || {}).textContent;
      if (focusedName) for (const s of tab.querySelectorAll('span')) if (!s.children.length && s.textContent === focusedName) { s.textContent = otherName.trim(); label = s; }
      for (const b of tab.querySelectorAll('[role="tab"]')) { b.setAttribute('role', 'presentation'); b.tabIndex = -1; }
      // Lined up with the live Focused tab rather than the offset measured when the template
      // was taken: the card sits inside the message column, so that offset counted the
      // column's own padding a second time.
      const live = [inboxTabs().focused].find(t => t && t.getBoundingClientRect().height > 0);
      const from = otherEl.getBoundingClientRect().x;
      const offset = live && live.parentElement ? Math.round(live.parentElement.getBoundingClientRect().x - from) : tpl.tab.x;
      tab.style.marginLeft = Math.max(0, offset) + 'px';
      tabEl = tab;
      ourLabel = label;
      liveLabel = live ? tabName(live) || live : null;
      head.classList.add('native');
      head.style.height = tpl.tab.h + 'px';
      if (tpl.tab.bg) head.style.background = tpl.tab.bg;
      head.append(tab);
    } else head.append(el('span', null, ((tabName(inboxTabs().other) || {}).textContent || 'Other').trim()));
    const list = el('div', 'olkt-other-list');
    if (!other) list.appendChild(el('div', 'olkt-none', 'Loading...'));
    else if (other.error) list.appendChild(el('div', 'olkt-none', 'Other inbox not available for this account'));
    else if (!msgs.length) list.appendChild(el('div', 'olkt-none', 'Nothing in Other'));
    else {
      // Date groups as Outlook draws them, each folding like Outlook's own.
      const now = new Date();
      let group = null;
      for (const m of msgs) {
        const g = dateGroup(new Date(m.received), now);
        if (g !== group) {
          group = g;
          const native = cloneGroup(g, !otherFolds[g]);
          if (native) {
            const key = g;
            onPress(native, () => { otherFolds[key] = !otherFolds[key]; try { store.setItem(OTHER_FOLD_KEY, JSON.stringify(otherFolds)); } catch {} renderOther(); });
            list.appendChild(native);
            if (!otherFolds[g]) list.appendChild(otherRow(m, now));
            continue;
          }
          const hdr = el('div', 'olkt-ogrp');
          hdr.setAttribute('role', 'button');
          hdr.tabIndex = 0;
          hdr.setAttribute('aria-expanded', String(!otherFolds[g]));
          const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
          svg.setAttribute('viewBox', '0 0 12 12');
          const p = document.createElementNS('http://www.w3.org/2000/svg', 'path');
          p.setAttribute('d', 'M2.5 4.5 6 8l3.5-3.5');
          svg.appendChild(p);
          hdr.append(svg, el('span', null, g));
          const key = g;
          onPress(hdr, () => { otherFolds[key] = !otherFolds[key]; try { store.setItem(OTHER_FOLD_KEY, JSON.stringify(otherFolds)); } catch {} renderOther(); });
          list.appendChild(hdr);
        }
        if (!otherFolds[g]) list.appendChild(otherRow(m, now));
      }
      // One FindConversation page holds at most 1000, so paging stops there.
      if (other.more && otherLimit < 1000) {
        const more = el('div', 'olkt-omore', 'Show more');
        more.setAttribute('role', 'button');
        more.tabIndex = 0;
        onPress(more, () => {
          more.textContent = 'Loading...';
          otherLimit += OTHER_PAGE;
          askOther();
          setTimeout(() => { if (more.isConnected) more.textContent = 'Show more'; }, OTHER_WAIT);
        });
        list.appendChild(more);
      }
    }
    otherEl.append(grip, head, list);
    // Line the word up with the word above it, on the next frame: measured in this one the
    // card has not been laid out yet and every rectangle reads as zero.
    if (tabEl && ourLabel && liveLabel) requestAnimationFrame(() => {
      if (!current() || !ourLabel.isConnected || !liveLabel.isConnected) return;
      const drift = Math.round(liveLabel.getBoundingClientRect().x - ourLabel.getBoundingClientRect().x);
      if (!drift) return;
      const margin = parseFloat(tabEl.style.marginLeft) || 0;
      tabEl.style.marginLeft = Math.max(0, Math.round(margin + drift)) + 'px';
    });
    list.scrollTop = keepScroll;
    // Unless dragged, the section is as tall as its messages (the rows' own heights, since the
    // list stretches to fill whatever height it has), up to 45% of the column.
    if (!otherHeight) {
      const content = [...list.children].reduce((h, c) => h + c.offsetHeight, 0);
      otherEl.style.height = Math.max(80, Math.min(head.offsetHeight + content + 2, Math.round(col.clientHeight * 0.45))) + 'px';
    }
  }

  // The on/off button by the tabs: a copy of Outlook's own header button (Filter), so it
  // looks and hovers like its neighbors. Off: no section, and Outlook's Other tab is back.
  const OTHER_SPLIT_KEY = 'olkt-other-split';
  let otherSplit = true;
  try { otherSplit = store.getItem(OTHER_SPLIT_KEY) !== '0'; } catch {}
  let otherToggle = null;
  function ensureOtherToggle() {
    const tab = inboxTabs().focused;
    const tablist = tab && tab.closest('[role="tablist"]');
    if (!tablist || !inboxAccount()) { if (otherToggle) { otherToggle.remove(); otherToggle = null; } return; }
    if (!otherToggle) {
      const model = document.querySelector(`${MSGLIST} #mailListFilterMenu`) || [...document.querySelectorAll(`${MSGLIST} button[aria-label]`)].find(b => b.getAttribute('aria-label') === 'Filter');
      otherToggle = model ? model.cloneNode(false) : el('button');
      for (const a of ['id', 'aria-haspopup', 'aria-expanded', 'data-tabid']) otherToggle.removeAttribute(a);
      otherToggle.classList.add('olkt-other-toggle');
      otherToggle.style.marginLeft = '6px';
      otherToggle.style.alignSelf = 'center';
      const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
      svg.setAttribute('viewBox', '0 0 16 16');
      for (const d of ['M2.5 2.5h11v11h-11z', 'M2.5 8.5h11']) {
        const p = document.createElementNS('http://www.w3.org/2000/svg', 'path');
        p.setAttribute('d', d);
        svg.appendChild(p);
      }
      otherToggle.appendChild(svg);
      onPress(otherToggle, () => {
        otherSplit = !otherSplit;
        try { store.setItem(OTHER_SPLIT_KEY, otherSplit ? '1' : '0'); } catch {}
        ensureOther();
      });
    }
    const label = otherSplit ? 'Show Other as a tab' : 'Show Other below Focused';
    if (otherToggle.title !== label) { otherToggle.title = label; otherToggle.setAttribute('aria-label', label); }
    setAttr(otherToggle, 'aria-pressed', String(otherSplit));
    if (otherToggle.previousElementSibling !== tablist) tablist.after(otherToggle);
  }

  const OTHER_FOLD_KEY = 'olkt-other-folds';
  let otherFolds = {};
  try { otherFolds = JSON.parse(store.getItem(OTHER_FOLD_KEY) || '{}'); } catch {}
  const listMetrics = {};

  // Sizes from Outlook's own list: a date header and the shortest unselected row.
  function measureList(col) {
    const v = {};
    const lb = col.querySelector('[role="listbox"]');
    if (!lb) return v;
    const cx = col.getBoundingClientRect().x;
    const px = n => Math.round(n) + 'px';
    // Real words only, in any script: icon fonts draw their glyphs as text too, from the
    // private use area, which is neither letter nor digit.
    const leafText = (root, minX) => [...root.querySelectorAll('*')].find(e => e.children.length === 0 && /[\p{L}\p{N}]{2}/u.test(e.textContent) && e.getBoundingClientRect().height > 0 && e.getBoundingClientRect().x >= minX);
    const g = lb.querySelector('[role="button"][aria-expanded]');
    if (g) {
      const s = getComputedStyle(g), gt = leafText(g, 0);
      v.gh = px(g.getBoundingClientRect().height); v.gbg = s.backgroundColor;
      if (gt) { v.gfs = getComputedStyle(gt).fontSize; v.gx = px(gt.getBoundingClientRect().x - cx); }
    }
    // The least indented unselected row (children of an expanded conversation sit further in).
    let best = null;
    const shown = [...lb.querySelectorAll('[role="option"]')].filter(o => o.getBoundingClientRect().height > 0);
    const unselected = shown.filter(o => o.getAttribute('aria-selected') !== 'true');
    for (const row of (unselected.length ? unselected : shown).slice(0, 12)) {
      const coin = [...row.querySelectorAll('*')].find(e => {
        const r = e.getBoundingClientRect();
        return r.width >= 20 && r.width <= 48 && Math.abs(r.width - r.height) < 1.5 && getComputedStyle(e).borderRadius.includes('50%');
      });
      const cr = coin && coin.getBoundingClientRect();
      const text = leafText(row, cr ? cr.right : 0);
      if (!text) continue;
      const tx = text.getBoundingClientRect().x;
      if (!best || tx < best.tx) best = { row, coin: cr, text, tx };
    }
    if (!best) return v;
    const rr = best.row.getBoundingClientRect(), tr = best.text.getBoundingClientRect(), ts = getComputedStyle(best.text);
    const bg = getComputedStyle(best.row).backgroundColor;
    if (bg !== 'rgba(0, 0, 0, 0)' && best.row.getAttribute('aria-selected') !== 'true') v.rowbg = bg;
    v.x = px(tr.x - cx); v.pad = px(tr.y - rr.y); v.fs = ts.fontSize; v.lh = ts.lineHeight;
    if (best.coin) { v.av = px(best.coin.width); v.avx = px(best.coin.x - cx); v.avy = px(best.coin.y - rr.y); }
    return v;
  }

  // Outlook's list groups: Today, Yesterday, This Week, Last Week, This Month, Last Month, Older.
  function dateGroup(d, now) {
    const day = x => new Date(x.getFullYear(), x.getMonth(), x.getDate());
    const t = day(now), dd = day(d);
    const diff = Math.round((t - dd) / 864e5);
    if (diff <= 0) return 'Today';
    if (diff === 1) return 'Yesterday';
    const week = new Date(t); week.setDate(t.getDate() - t.getDay());
    if (dd >= week) return 'This Week';
    const last = new Date(week); last.setDate(week.getDate() - 7);
    if (dd >= last) return 'Last Week';
    if (dd.getFullYear() === t.getFullYear() && dd.getMonth() === t.getMonth()) return 'This Month';
    if (dd >= new Date(t.getFullYear(), t.getMonth() - 1, 1)) return 'Last Month';
    return 'Older';
  }
  // Outlook's time column: 1:46 PM today, Tue 11:09 AM this week, Mon 10/19 before that.
  function listTime(d, now) {
    const days = (now - d) / 864e5;
    const wd = d.toLocaleDateString([], { weekday: 'short' });
    if (dayKey(d) === dayKey(now)) return fmtTime(d);
    if (days < 6) return `${wd} ${fmtTime(d)}`;
    if (d.getFullYear() === now.getFullYear()) return `${wd} ${d.toLocaleDateString([], { month: 'numeric', day: 'numeric' })}`;
    return d.toLocaleDateString([], { year: 'numeric', month: 'numeric', day: 'numeric' });
  }
  // Avatar coins in the dark persona colors, picked from the sender's name.
  const COINS = [['#750b1c', '#f1bbbc'], ['#8e562e', '#f6d1b8'], ['#5c2e91', '#d8c7ed'], ['#0b556a', '#a6e9ed'], ['#2c3c85', '#c5cbfa'], ['#3b6d2c', '#c9e7b9'],
    ['#6b2a5a', '#ecc0e0'], ['#804d00', '#fbe2a6'], ['#004e8c', '#b3d6f2'], ['#005e50', '#a6e5dc'], ['#4b1d5c', '#e0c6ea'], ['#3d3d3d', '#d6d6d6']];
  function coin(name) {
    const words = name.replace(/[^\p{L}\p{N} ]/gu, ' ').trim().split(/\s+/).filter(Boolean);
    const initials = ((words[0] || '?')[0] + (words.length > 1 ? words[words.length - 1][0] : '')).toUpperCase();
    let h = 0; for (const ch of name) h = (h * 31 + ch.codePointAt(0)) >>> 0;
    const [bg, fg] = COINS[h % COINS.length];
    const c = el('span', 'olkt-coin', initials);
    c.style.background = bg;
    c.style.color = fg;
    return c;
  }

  // Templates cloned from Outlook's own list (a read row, an unread row, a date header, the
  // Focused tab), so the Other section is drawn by Outlook's CSS. Cached, because the list
  // only renders what is on screen; the hand-built rows below are the fallback.
  const tpl = { read: null, unread: null, group: null, tab: null };
  // A message row's unread state, from the data Outlook draws it with (any display language),
  // else from its English "Mark as read" button.
  function rowUnread(row) {
    try {
      for (let f = liveFiber(row), i = 0; f && i < 6; f = f.return, i++) {
        const d = f.memoizedProps && f.memoizedProps.mailListItemDataProps;
        if (d && typeof d.unreadCount === 'number') return d.unreadCount > 0;
      }
    } catch {}
    return !!row.querySelector('button[title="Mark as read"]');
  }
  const pathOf = (node, root) => { const p = []; for (let n = node; n !== root; n = n.parentElement) p.unshift([...n.parentElement.children].indexOf(n)); return p; };
  const nodeAt = (root, path) => path.reduce((n, i) => n && n.children[i], root);
  function captureTemplates(col) {
    const lb = col.querySelector('[role="listbox"]');
    if (!lb) return;
    const seen = {};
    for (const row of lb.querySelectorAll('[role="option"]')) {
      if (row.getAttribute('aria-selected') === 'true' || row.querySelector('[aria-expanded]') || row.getBoundingClientRect().height === 0) continue;
      const kind = rowUnread(row) ? 'unread' : 'read';
      if (seen[kind]) continue;
      const img = row.querySelector('[role="img"]');
      const initials = img && [...img.querySelectorAll('span')].find(s => s.children.length === 0 && s.textContent.trim());
      // Text lines by position: sender; subject and time; preview. Rows with more (attachments) are skipped.
      const leaves = [...row.querySelectorAll('span, div')].filter(e => e.children.length === 0 && e.textContent.trim() && !e.closest('[role="img"]') && e.getBoundingClientRect().height > 0);
      const lines = [];
      for (const e of leaves) {
        const r = e.getBoundingClientRect();
        const line = lines.find(l => Math.abs(l.y - r.y) < 5);
        if (line) line.items.push({ e, x: r.x }); else lines.push({ y: r.y, items: [{ e, x: r.x }] });
      }
      lines.sort((a, b) => a.y - b.y).forEach(l => l.items.sort((a, b) => a.x - b.x));
      if (!initials || lines.length !== 3 || lines[0].items.length !== 1 || lines[1].items.length !== 2 || lines[2].items.length !== 1) continue;
      seen[kind] = true;
      tpl[kind] = {
        node: row.cloneNode(true),
        paths: { img: pathOf(img, row), initials: pathOf(initials, row), from: pathOf(lines[0].items[0].e, row), subj: pathOf(lines[1].items[0].e, row), time: pathOf(lines[1].items[1].e, row), prev: pathOf(lines[2].items[0].e, row) },
      };
    }
    const g = lb.querySelector('[role="button"][aria-expanded="true"]');
    const gt = g && g.querySelector('[title]');
    if (gt) tpl.group = { node: g.cloneNode(true), title: pathOf(gt, g) };
    const tab = [inboxTabs().focused].find(t => t && t.getAttribute('aria-selected') === 'true');
    if (tab) {
      const wrap = tab.parentElement;
      let bar = wrap;
      while (bar.parentElement && bar.parentElement !== col && bar.getBoundingClientRect().width < col.clientWidth - 4) bar = bar.parentElement;
      let bg = 'rgba(0, 0, 0, 0)';
      for (let b = bar; b && b !== col.parentElement && (bg === 'rgba(0, 0, 0, 0)' || bg === 'transparent'); b = b.parentElement) bg = getComputedStyle(b).backgroundColor;
      const br = bar.getBoundingClientRect();
      tpl.tab = { node: wrap.cloneNode(true), x: Math.round(wrap.getBoundingClientRect().x - col.getBoundingClientRect().x), h: Math.round(br.height), bg: bg === 'rgba(0, 0, 0, 0)' ? '' : bg };
    }
  }
  // Clones keep Outlook's classes but none of its handlers; strip what would mislead
  // (action buttons, ids, focus stops) and keep the read-state bar as decoration.
  function stripClone(n) {
    n.removeAttribute('id');
    for (const e of n.querySelectorAll('[id]')) e.removeAttribute('id');
    for (const e of n.querySelectorAll('[tabindex], input, button')) e.tabIndex = -1;
    for (const b of n.querySelectorAll('button[aria-label]')) b.remove();
    // A message row's hover actions (Delete, or whichever are set in Outlook) are titled icons
    // with no text, and what is left of its buttons is the unread bar ("Mark as read"), kept
    // as decoration. Group headers keep everything but those English titles.
    const row = n.matches('[role="option"]');
    for (const d of n.querySelectorAll('[title]')) if (d.title === 'Delete' || (row && !d.textContent.trim() && d.querySelector(':scope > svg'))) { d.replaceChildren(); d.removeAttribute('title'); }
    for (const e of n.querySelectorAll(row ? 'button[title]' : 'button[title^="Mark as"]')) e.removeAttribute('title');
  }
  function cloneGroup(name, open) {
    if (!tpl.group) return null;
    const g = tpl.group.node.cloneNode(true);
    stripClone(g);
    const t = nodeAt(g, tpl.group.title);
    if (t) { t.textContent = name; t.title = name; }
    g.setAttribute('aria-label', name);
    g.setAttribute('aria-expanded', String(open));
    g.classList.add('olkt-ngrp');
    g.tabIndex = 0;
    return g;
  }
  function cloneRow(m, now) {
    // Read and unread look different; until Outlook has shown that kind, the drawn row stands in.
    const t = m.read ? tpl.read : tpl.unread;
    if (!t) return null;
    const row = t.node.cloneNode(true);
    stripClone(row);
    // Status icons (replied, attachment, flag) belong to the template's message, not this one.
    for (const e of row.querySelectorAll('svg, i')) if (!e.closest('[role="img"]')) e.remove();
    const set = (k, text, title) => { const n = nodeAt(row, t.paths[k]); if (n) { n.textContent = text; if (title) n.title = title; else n.removeAttribute('title'); } };
    const when = new Date(m.received);
    set('from', m.from || '?', m.from);
    set('subj', m.subject || '(no subject)');
    set('time', listTime(when, now), when.toLocaleString());
    set('prev', m.preview);
    const c = coin(m.from || '?');
    const img = nodeAt(row, t.paths.img);
    if (img) { img.style.background = c.style.background; img.style.color = c.style.color; img.removeAttribute('aria-label'); }
    set('initials', c.textContent);
    row.setAttribute('role', 'button');
    row.removeAttribute('aria-selected');
    row.setAttribute('aria-label', `${m.from}: ${m.subject}`);
    row.classList.add('olkt-nrow');
    row.tabIndex = 0;
    return row;
  }

  function otherRow(m, now) {
    const native = cloneRow(m, now);
    const row = native || el('div', 'olkt-orow' + (m.read ? '' : ' unread'));
    row.title = `${m.from}: ${m.subject}`;
    row.setAttribute('role', 'button');
    row.tabIndex = 0;
    if (!native) row.append(coin(m.from || '?'), el('span', 'olkt-ofrom', m.from), el('span', 'olkt-osubj', m.subject || '(no subject)'),
      el('span', 'olkt-otime', listTime(new Date(m.received), now)), el('span', 'olkt-oprev', m.preview));
    onPress(row, () => {
      m.read = true;
      otherAsked = Date.now() - OTHER_REFRESH + 8000; // refetch shortly, once Outlook has marked it read
      openInOther(m);
    });
    return row;
  }

  // The reading pane only opens messages from the list Outlook has loaded, so a row switches
  // the inbox to its Other tab and selects the message there (Focused comes back with its tab).
  // Plain clicks work on the tab and on list rows. Not found after scrolling: its own window.
  // Rows carry no id, so a message is found by subject and sender; among look-alikes
  // (a weekly newsletter) its rank in our newest-first list picks the same rank in Outlook's.
  let openRun = 0;
  async function openInOther(m) {
    const run = ++openRun, account = otherAccount;
    const otherTab = () => inboxTabs().other;
    const tab = otherTab();
    if (!tab) return;
    tab.click();
    const same = x => x.subject === m.subject && x.from === m.from;
    const rank = ((other && other.messages) || []).filter(same).findIndex(x => x.id === m.id);
    const needle = (m.subject || m.from || '').trim();
    const time = listTime(new Date(m.received), new Date());
    let shown = false;
    for (let i = 0; i < 40; i++) {
      await sleep(150);
      // Given up when another row was clicked, the tweaks were replaced, or the user left the Other tab.
      if (run !== openRun || !current() || inboxAccount() !== account) return;
      const t = otherTab();
      const selected = !!t && t.getAttribute('aria-selected') === 'true';
      if (shown && !selected) return;
      shown = shown || selected;
      const lb = document.querySelector(`${MSGLIST} [role="listbox"]`);
      if (!lb || !selected || !needle) continue;
      const found = [...lb.querySelectorAll('[role="option"]')].filter(o => {
        const label = o.getAttribute('aria-label') || '';
        return label.includes(needle) && (!m.from || label.includes(m.from));
      });
      // The list time tells look-alikes apart when it is unique; otherwise rank decides.
      const byTime = found.filter(o => (o.getAttribute('aria-label') || '').includes(time));
      const opt = byTime.length === 1 ? byTime[0] : rank >= 0 ? found[rank] : found[0];
      if (opt) { opt.scrollIntoView({ block: 'nearest' }); opt.click(); return; }
      // Older messages are not rendered yet: page the list down (every few tries, once it has loaded).
      if (i % 4 === 3) {
        let sc = lb;
        while (sc && sc !== document.body && !/(auto|scroll)/.test(getComputedStyle(sc).overflowY)) sc = sc.parentElement;
        if (sc && sc !== document.body) sc.scrollTop += sc.clientHeight;
      }
    }
    // Not found while still on Other: its own window (deeplinks only reach the primary mailbox).
    if (run === openRun && current() && account === primary())
      window.open('https://outlook.office.com/mail/deeplink/read/' + encodeURIComponent(m.id));
  }

  function bindOtherGrip(grip) {
    grip.addEventListener('pointerdown', ev => {
      ev.preventDefault();
      ev.stopPropagation();
      const col = otherEl.parentElement, startY = ev.clientY, startH = otherEl.getBoundingClientRect().height;
      grip.setPointerCapture(ev.pointerId);
      const move = e => {
        otherHeight = Math.max(80, Math.min(col.clientHeight - 120, Math.round(startH + startY - e.clientY)));
        otherEl.style.height = otherHeight + 'px';
      };
      const up = () => {
        grip.removeEventListener('pointermove', move);
        grip.removeEventListener('pointerup', up);
        grip.removeEventListener('pointercancel', up);
        try { store.setItem(OTHER_H_KEY, String(otherHeight)); } catch {}
      };
      grip.addEventListener('pointermove', move);
      grip.addEventListener('pointerup', up);
      grip.addEventListener('pointercancel', up, { once: true });
    });
    grip.addEventListener('dblclick', () => { otherHeight = 0; try { store.removeItem(OTHER_H_KEY); } catch {} renderOther(); });
  }

  // ==== reading pane ====
  // To and Cc share one line (click it for the full list); the blocked-content bar shrinks
  // to a chip with its two buttons; the body stops at about 90 characters a line.
  const WELL = '[data-testid="RecipientWell"]';
  // ==== print ====
  // Outlook prints the page itself (Ctrl+P goes straight to the browser's print view), so
  // print is a stylesheet: everything but the open message is hidden, the panes that scroll
  // are released so the whole message prints, and the message is laid out for paper.
  const READING = ':is([role="main"][aria-label="Reading Pane"], [role="main"][data-app-section="MailReadCompose"])';
  const BODY = ':is([role="document"][aria-label="Message body"], [data-test-id="mailMessageBodyContainer"] [role="document"])';
  // A4 and Letter are both at least 8.27in wide; 7.3in of that is printable at the usual
  // half-inch margins, which is 700px at the 96dpi CSS inch.
  const PRINT_WIDTH = 700;
  function printCss(out) {
    const p = cfg.print;
    out.push('@media print{');
    // Only when a message is open: printing the calendar or any other view must stay
    // Outlook's business, and hiding everything there would print a blank page.
    const HAS = `body:has(${READING})`;
    // Hidden, not removed: Outlook's layout assumes its panes exist.
    out.push(`${HAS} *{visibility:hidden!important}`);
    // Scoped the same way, or the rule above (more specific now) would hide the message too.
    out.push(`${HAS} ${READING},${HAS} ${READING} *{visibility:visible!important}`);
    out.push(`${READING}{position:absolute!important;left:0!important;top:0!important;width:100%!important;max-width:none!important;height:auto!important;overflow:visible!important}`);
    // Every scroller and fixed height between the pane and the message body, or only the
    // part that happens to be on screen reaches the paper.
    out.push(`${READING} *{height:auto!important;max-height:none!important;overflow:visible!important}`);
    out.push(`${BODY}{max-width:none!important;width:auto!important}`);
    // Nothing interactive belongs on paper, except the recipients: Outlook draws the whole
    // To and Cc line as one button, so the well is exempt or the names leave with it.
    out.push(`${READING} [role="toolbar"],${READING} [role="menubar"],${READING} input,${READING} textarea{display:none!important}`);
    out.push(`${READING} button:not(${WELL}):not(${WELL} button),${READING} [role="button"]:not(${WELL}):not(${WELL} [role="button"]){display:none!important}`);
    out.push(`.olkt-agenda,.olkt-other,.olkt-other-toggle,.olkt-compose,.olkt-head,.olkt-resize{display:none!important}`);
    // Paper is white. Under a dark theme Outlook rewrites the message with inline
    // `color: ... !important`, which no stylesheet can outrank, so the text is painted black
    // through its fill color, which those inline rules do not set.
    out.push(`${READING}{background:#fff!important}`);
    out.push(`${READING} *{background-color:transparent!important;box-shadow:none!important}`);
    out.push(`${READING},${READING} *{color:#000!important;-webkit-text-fill-color:#000!important}`);
    out.push(`${BODY} a{text-decoration:underline}`);
    // The one-line recipients rule relies on clipping, which print undoes, so the names would
    // otherwise spill across the date. On paper they wrap instead.
    // Written through the pane so these outrank the screen rule, which is more specific than a
    // bare `WELL` selector and would otherwise keep the line in its one-line form.
    const printWell = `${READING} ${WELL}:not([data-olkt-open])`;
    out.push(`${printWell}{display:block!important}`);
    out.push(`${printWell} > div{flex:none!important;display:block!important;max-width:100%!important;overflow:visible!important}`);
    // Outlook measures each line and pins its width inline, so the names must be let out of it.
    out.push(`${printWell} .EditorClass{display:block!important;width:auto!important;max-width:100%!important;white-space:normal!important;overflow:visible!important;text-overflow:clip!important}`);
    out.push(`${READING} [data-olkt-collapsed]{display:none!important}`);
    if (p.compactHeader) {
      // The sender block, its avatar and the chips above the message take a third of page one.
      // Scoped out of the message body: an email's own picture can carry the same markup as
      // a sender avatar, and a hidden one cannot be brought back by a later rule.
      out.push(`${READING} img[alt][role="img"]:not(${BODY} *),${READING} [data-testid="persona-coin"]:not(${BODY} *),${READING} .fui-Avatar:not(${BODY} *){display:none!important}`);
      out.push(`${WELL}{flex-direction:row!important;flex-wrap:wrap!important;gap:6px!important;font-size:11px!important}`);
      out.push(`${READING} [role="heading"]{font-size:15px!important;line-height:1.25!important;margin:0 0 2px!important}`);
      out.push(`${READING} .fui-MessageBar,${READING} [data-olkt-chip]{display:none!important}`);
    }
    if (p.keepWhole) out.push(`${BODY} img,${BODY} table,${BODY} figure,${BODY} svg,${BODY} pre{break-inside:avoid;page-break-inside:avoid;max-width:100%!important}`);
    if (p.quoted !== 'show') {
      // Each form repeats the pane, because the black fill above outranks a bare attribute.
      const parts = [`${READING} [data-olkt-quoted]`, `${BODY} blockquote`, `${BODY} #divRplyFwdMsg`, `${BODY} #divRplyFwdMsg ~ *`, `${BODY} [id^="appendonsend"]`, `${BODY} .OutlookMessageHeader`, `${BODY} .gmail_quote`];
      const quoted = parts.join(',');
      if (p.quoted === 'hide') out.push(`${quoted}{display:none!important}`);
      else {
        // The text itself sits in descendants, and each one needs its own selector: a list
        // followed by " *" would only reach the children of its last entry.
        out.push(`${parts.concat(parts.map(x => x + ' *')).join(',')}{color:#666!important;-webkit-text-fill-color:#666!important}`);
        out.push(`${quoted}{font-size:97%!important}`);
      }
    }
    if (p.fit !== 'none') {
      // Only when the pass below found something too wide: a transformed box is a single unit
      // in paged layout, so scaling a message that fits would cost every page after the first.
      out.push(`[data-olkt-fit] ${BODY}{transform:scale(var(--olkt-print-scale,1));transform-origin:top left;width:calc(100% / var(--olkt-print-scale,1))!important}`);
    }
    out.push('}');
  }

  // Just before the print view renders, measure the widest thing in the message and, when it
  // cannot fit the page, scale the body down so a receipt or a fixed-width table arrives whole
  // instead of cropped. 'always' fits every message to the page width.
  function printScale() {
    const p = cfg.print;
    if (p.fit === 'none') return 1;
    const body = document.querySelector(BODY);
    if (!body) return 1;
    // The body itself is held to the reading width, so measuring it would scale down a
    // message that fits. What matters is the widest thing inside it.
    let widest = 0;
    for (const e of body.querySelectorAll('table,img,pre,figure,div,p')) widest = Math.max(widest, e.scrollWidth || 0);
    if (!widest) return 1;
    if (p.fit === 'overflow' && widest <= PRINT_WIDTH) return 1;
    return Math.max(0.4, Math.min(1, PRINT_WIDTH / widest));
  }
  // A thread's older messages carry no class or id of their own: the history starts at a rule
  // whose next elements are the previous message's "From:" block. Marked here rather than in
  // the stylesheet, so a rule used inside a real message is left alone.
  const QUOTED_HEAD = /^\s*from\s*:/i;
  // Two fields or more: one "Date:" line in a receipt is not a quoted message.
  const QUOTED_FIELDS = /[\n\r]\s*(sent|date|to|cc|subject)\s*:/gi;
  const looksQuotedHead = text => {
    const t = (text || '').trim();
    return QUOTED_HEAD.test(t) && (t.match(QUOTED_FIELDS) || []).length >= 1;
  };
  // "+2 others" and the like: the short form of a recipient line, which print would otherwise
  // draw over the full list it stands in for.
  const COLLAPSED = /^\s*\+\s*\d+\s+(others?|more)\b/i;
  function markCollapsed() {
    const pane = document.querySelector(READING);
    const well = pane && pane.querySelector(WELL);
    if (!well) return;
    for (const e of well.querySelectorAll('*')) {
      if (e.children.length) continue;
      if (COLLAPSED.test(e.textContent || '')) {
        let n = e;
        // The chip is usually a span inside a small wrapper; hide the wrapper when it holds
        // nothing else, so its spacing goes too.
        while (n.parentElement && n.parentElement !== well && n.parentElement.children.length === 1) n = n.parentElement;
        n.setAttribute('data-olkt-collapsed', '');
      }
    }
  }
  const clearCollapsed = () => document.querySelectorAll('[data-olkt-collapsed]').forEach(n => n.removeAttribute('data-olkt-collapsed'));
  function markQuoted() {
    const body = document.querySelector(BODY);
    if (!body) return;
    const mark = from => { for (let n = from; n; n = n.nextElementSibling) n.setAttribute('data-olkt-quoted', ''); };
    // A rule followed by the previous message's header. Spacer nodes carry no text and sit
    // between the two in most threads, so they are stepped over rather than counted.
    for (const hr of body.querySelectorAll('hr')) {
      let looks = false, checked = 0;
      for (let n = hr.nextElementSibling; n && checked < 4 && !looks; n = n.nextElementSibling) {
        const t = (n.innerText || '').trim();
        if (!t) continue;
        checked++;
        looks = looksQuotedHead(t);
      }
      if (looks) mark(hr);
    }
    // Or the header block itself, for a thread that separates with spacing instead of a rule.
    for (const e of body.querySelectorAll('div,p,blockquote,table')) {
      if (e.hasAttribute('data-olkt-quoted') || e === body.firstElementChild) continue;
      const t = (e.innerText || '').trim();
      // Only the header block itself, never a wrapper that happens to begin with one: marking
      // an ancestor would take the whole message with it.
      if (!looksQuotedHead(t)) continue;
      if (e.querySelector('div,p,blockquote,table') && t.length > 600) continue;
      mark(e);
    }
  }
  const clearQuoted = () => document.querySelectorAll('[data-olkt-quoted]').forEach(n => n.removeAttribute('data-olkt-quoted'));
  const onBeforePrint = () => {
    try {
      // A print that never reported finishing leaves its marks behind.
      clearQuoted();
      clearCollapsed();
      if (cfg.print.quoted !== 'show') markQuoted();
      markCollapsed();
      const scale = printScale();
      document.documentElement.toggleAttribute('data-olkt-fit', scale < 1);
      document.documentElement.style.setProperty('--olkt-print-scale', String(Math.round(scale * 1000) / 1000));
    } catch {}
  };
  const onAfterPrint = () => {
    try {
      clearQuoted();
      clearCollapsed();
      document.documentElement.removeAttribute('data-olkt-fit');
      document.documentElement.style.removeProperty('--olkt-print-scale');
    } catch {}
  };

  function readingCss(out) {
    if (S.oneLineRecipients) {
      out.push(`${WELL}:not([data-olkt-open]){flex-direction:row!important;flex-wrap:nowrap!important;gap:14px;overflow:hidden;cursor:pointer}`);
      // Outlook fits names to each line's measured width, so give the lines fixed shares.
      out.push(`${WELL}:not([data-olkt-open]) > div{flex:1 1 0;min-width:0;overflow:hidden}`);
      out.push(`${WELL}:not([data-olkt-open]) > div:first-child{flex:0 0 52%}`);
      out.push(`${WELL}:not([data-olkt-open]) .EditorClass{white-space:nowrap!important;overflow:hidden;text-overflow:ellipsis}`);
    }
    if (S.blockedContentChip) {
      out.push(`[data-olkt-chip]{min-height:0!important;padding-top:2px!important;padding-bottom:2px!important}`);
      out.push(`[data-olkt-chip] .fui-MessageBarBody > *{display:none!important}`);
      out.push(`[data-olkt-chip] .fui-MessageBarBody::before{content:"Blocked content";font-size:12px;line-height:20px}`);
      out.push(`[data-olkt-chip] .fui-MessageBarActions button{min-height:22px!important;height:22px!important;padding:0 8px!important;font-size:12px!important}`);
    }
    // A CSS length only (letters, digits, dot, percent), so a typo cannot break out of the rule.
    if (/^[\w.%]+$/.test(cfg.readingWidth)) out.push(`${BODY}{max-width:${cfg.readingWidth}}`);
  }
  function ensureReading() {
    if (!S.blockedContentChip) return;
    // Every bar, every pass: Outlook reuses the bar node for a different message.
    for (const bar of document.querySelectorAll('.fui-MessageBar')) {
      const blocked = /content in this message has been blocked/i.test(bar.textContent);
      if (blocked !== bar.hasAttribute('data-olkt-chip')) bar.toggleAttribute('data-olkt-chip', blocked);
    }
  }
  // An opened recipient line closes again when another message is picked (the well node is reused).
  const MSGLIST = ':is([role="complementary"][aria-label="Message list"], [data-app-section="MessageList"] > [role="complementary"])';
  const closeWells = () => document.querySelectorAll(`${WELL}[data-olkt-open]`).forEach(w => w.removeAttribute('data-olkt-open'));
  const onWellPress = ev => {
    if (!S.oneLineRecipients || !ev.target.closest) return;
    if (ev.target.closest(`${MSGLIST} [role="option"]`)) return closeWells();
    const well = ev.target.closest(WELL);
    if (well && !well.hasAttribute('data-olkt-open')) well.setAttribute('data-olkt-open', '');
  };
  const onWellKey = ev => {
    if (/^(ArrowUp|ArrowDown|Home|End|PageUp|PageDown)$/.test(ev.key) && ev.target.closest && ev.target.closest(MSGLIST)) closeWells();
  };

  const shortHour = t => { const m = /^(\d{1,2})(?::\d{2})?\s*([AP])M$/i.exec(t.trim()); return m && { label: m[1] + m[2].toLowerCase(), h24: (Number(m[1]) % 12) + (/p/i.test(m[2]) ? 12 : 0) }; };
  // A hidden navigation pane shows only as a negative inline-start margin on the view beside
  // it (the toggle's label is the one other sign, and it is translated): Outlook moves that
  // margin to minus its own pane width, in a 0.2s slide that reduced motion does not stop.
  // In Calendar nothing the mutation observer sees changes, but the view's width follows the
  // margin, so a ResizeObserver catches it on the first frame. Mail swaps the element beside
  // its pane (a 2px splitter at -2px while the pane shows, hence the -20px threshold), which
  // ensure() sees. A slide still running is judged by where it is headed (its last keyframe).
  const MARGINS = { 'margin-left': 'marginLeft', 'margin-right': 'marginRight' };
  const navHidden = view => {
    const slide = view.getAnimations().find(a => MARGINS[a.transitionProperty]);
    const to = slide?.effect?.getKeyframes().at(-1)?.[MARGINS[slide.transitionProperty]] ?? null;
    const cs = getComputedStyle(view);
    return parseFloat(to ?? Math.min(parseFloat(cs.marginLeft), parseFloat(cs.marginRight))) < -20;
  };
  const setNavHidden = h => { if (h !== document.documentElement.hasAttribute('data-olkt-nav-hidden')) document.documentElement.toggleAttribute('data-olkt-nav-hidden', h); };
  let navWatched = null;
  const navResize = new ResizeObserver(() => { if (navWatched && navWatched.isConnected) setNavHidden(navHidden(navWatched)); });
  function ensureNavHidden() {
    // Calendar (only with a narrowed pane, the one rule there that reads it), else Mail.
    const calNav = CAL.paneWidth ? [document.querySelector(CALNAV)].find(n => n && n.checkVisibility()) : null;
    const view = calNav ? calNav.closest('#leftPaneContainer')?.parentElement?.nextElementSibling
      : document.querySelector('[data-olkt-pane]')?.nextElementSibling;
    if ((view || null) === navWatched) return;
    navResize.disconnect();
    navWatched = view || null;
    if (view) navResize.observe(view);
    setNavHidden(!!view && navHidden(view));
  }
  function ensureCalendar() {
    const nav = document.querySelector(CALNAV);
    if (!nav) return;
    // Account rows: label each account's default calendar row with the account's short name.
    // The heading's title holds the address, in whatever words the display language puts around it.
    for (const head of S.calendarRowPerAccount ? nav.querySelectorAll('[id^="calendarAccountGroupHeader"]') : []) {
      const email = (/[^\s'"\u2018\u2019\u201c\u201d\u00ab\u00bb\u201e()<>]+@[^\s'"\u2018\u2019\u201c\u201d\u00ab\u00bb\u201e()<>]+/.exec(head.title) || [])[0];
      if (!email) continue;
      const key = email.toLowerCase();
      const label = (CAL.labels && CAL.labels[key]) || (cfg.accounts || {})[key] || key.split('@')[0];
      const group = head.parentElement.parentElement;
      for (const opt of group.querySelectorAll('[role="option"]')) {
        let name = (opt.title || '').endsWith(" calendar 'Calendar'") ? 'Calendar' : '';
        if (!name) { const entry = calEntry(opt); name = entry && entry.IsDefaultCalendar ? entry.CalendarName : ''; }
        if (!name) continue;
        const lbl = [...opt.querySelectorAll('div')].find(d => d.textContent.trim() === name);
        if (lbl && lbl.getAttribute('data-olkt-label') !== label) lbl.setAttribute('data-olkt-label', label);
      }
    }
    // Time-zone gutters (Outlook can draw more than one strip): in each strip the columns
    // run left to right and the last one, next to the grid, is the primary zone.
    const mark = (list, strip) => {
      const groups = new Map();
      for (const c of list) { const k = strip(c); if (!groups.has(k)) groups.set(k, []); groups.get(k).push(c); }
      for (const g of groups.values()) {
        g.sort((a, b) => a.getBoundingClientRect().x - b.getBoundingClientRect().x);
        g.forEach((c, i) => { const v = i === g.length - 1 ? 'pri' : 'sec'; if (c.getAttribute('data-olkt-tz') !== v) c.setAttribute('data-olkt-tz', v); });
      }
    };
    // Gutter labels are whole hours stacked in one column; event tiles use <time> too. In
    // another language (or 24-hour time) the hour comes from the label's Date, shown as is.
    const timeCols = !S.compactTimeZones ? [] : [...new Set([...document.querySelectorAll('time')].map(t => t.parentElement))];
    const hourCol = test => c => [...c.children].filter(t => t.tagName === 'TIME' && test(t)).length >= 12;
    let cols = timeCols.filter(hourCol(t => /^\d{1,2} [AP]M$/i.test(t.textContent.trim())));
    const fromData = !cols.length;
    if (fromData) cols = timeCols.filter(hourCol(t => gutterHour(t) !== null));
    const hourOf = fromData ? t => { const h = gutterHour(t); return h === null ? null : { label: String(h), h24: h }; } : t => shortHour(t.textContent);
    const times = cols.flatMap(c => [...c.children].filter(t => t.tagName === 'TIME' && hourOf(t)));
    // Ordering reads layout, so it runs only when a column is new or no column is primary
    // (zones removed or swapped); this loop runs every frame.
    const stale = list => list.length && (list.some(c => !c.hasAttribute('data-olkt-tz')) || !list.some(c => c.getAttribute('data-olkt-tz') === 'pri'));
    if (stale(cols)) mark(cols, c => c.parentElement);
    for (const header of S.compactTimeZones ? document.querySelectorAll('[data-tabid="surfaceHeader_timeStripHeader"]') : []) {
      const heads = [...header.querySelectorAll('p')].map(p => p.parentElement);
      if (stale(heads)) mark(heads, () => header);
    }
    for (const t of times) {
      const s = hourOf(t);
      if (t.getAttribute('data-olkt-short') !== s.label) t.setAttribute('data-olkt-short', s.label);
      t.toggleAttribute('data-olkt-off', s.h24 < 9 || s.h24 >= 17);
    }
    // Tiles: the time from the tile's own label, under the title. A meeting about to start
    // has a row holding only its Join button before the title, so that row is skipped.
    const joinRow = r => r.children.length === 1 && r.firstElementChild.tagName === 'BUTTON';
    for (const tile of S.tileTimes ? document.querySelectorAll(CALTILE) : []) {
      const m = /(\d{1,2}:\d{2}) ([AP]M) to (\d{1,2}:\d{2}) ([AP]M)/.exec(tile.getAttribute('aria-label') || '');
      const rows = tile.firstElementChild ? [...tile.firstElementChild.children] : [];
      const title = rows.find(r => !joinRow(r));
      // Outlook reuses tile nodes, and the Join row comes and goes: no other row keeps a mark.
      for (const r of rows) if (r !== title && r.hasAttribute('data-olkt-time')) r.removeAttribute('data-olkt-time');
      if (!title) continue;
      const it = m ? null : calItem(tile);
      if (!m && !(it && sameDay(it))) { title.removeAttribute('data-olkt-time'); continue; } // Outlook reuses tile nodes
      const when = !m ? timeRange(it.Start, it.End) : m[2] === m[4] ? `${m[1]} to ${m[3]} ${m[4]}` : `${m[1]} ${m[2]} to ${m[3]} ${m[4]}`;
      if (title.getAttribute('data-olkt-time') !== when) title.setAttribute('data-olkt-time', when);
    }
    if (cfg.calendarOverlap !== false && document.querySelector('[data-tabid="surfaceHeader_timeStripHeader"]')) ensureOverlap();
  }

  // Timed tiles sit in one container per day with a percent inset (top and bottom are the
  // times), so overlaps come from the styles alone, with no layout reads. A container is
  // redone only when its tiles change (its signature), which keeps this loop from feeding itself.
  const overlapDays = new Set(); // day boxes holding marks or merged tiles, to clean when they empty
  function ensureOverlap() {
    const days = new Map();
    for (const it of document.querySelectorAll('[data-calitemid]')) {
      const top = parseFloat(it.style.top), bottom = parseFloat(it.style.bottom);
      if (!it.style.top.endsWith('%') || !it.style.bottom.endsWith('%') || !it.parentElement) continue;
      // Each tile has a wrapper of its own; the day is the positioned box holding the wrappers.
      const day = it.parentElement.children.length === 1 && it.parentElement.parentElement ? it.parentElement.parentElement : it.parentElement;
      if (!days.has(day)) days.set(day, []);
      days.get(day).push({ it, s: top, e: 100 - bottom });
    }
    for (const day of overlapDays) {
      if (days.has(day)) continue;
      overlapDays.delete(day);
      day.querySelectorAll(':scope > .olkt-merge').forEach(n => n.remove());
      delete day.dataset.olktSig;
    }
    for (const [day, evs] of days) {
      // Redone when tiles move, are renamed, or are re-created as new nodes (which lose their marks).
      const label = it => (it.querySelector('[role="button"]') || it).getAttribute('aria-label') || '';
      // One read per day. Rows are placed in pixels, so the day's height belongs in the
      // signature too: resize the window and the percentages are unchanged while every row
      // offset is wrong, which the old signature could not see.
      const dayH = day.getBoundingClientRect().height;
      const sig = evs.map(v => `${v.it.getAttribute('data-calitemid')}@${v.s},${v.e}:${label(v.it)}`).sort().join('|') + `#${Math.round(dayH)}`;
      const marked = evs.filter(v => v.it.hasAttribute('data-olkt-ov')).length;
      if (day.dataset.olktSig === sig && marked === Number(day.dataset.olktMarked || 0) &&
        day.querySelectorAll(':scope > .olkt-merge').length === Number(day.dataset.olktMerges || 0)) continue;
      day.dataset.olktSig = sig;
      overlapDays.add(day);
      day.querySelectorAll(':scope > .olkt-merge').forEach(n => n.remove());
      evs.sort((a, b) => a.s - b.s || (b.e - b.s) - (a.e - a.s));
      const clusters = [];
      for (const v of evs) {
        const c = clusters[clusters.length - 1];
        if (c && v.s < c.end - 0.01) { c.list.push(v); c.end = Math.max(c.end, v.e); } else clusters.push({ list: [v], end: v.e });
      }
      for (const { list } of clusters) {
        const mode = list.length === 1 ? null : list.length < (CAL.mergeAt || 3) ? 'c' : 'm';
        list.forEach((v, i) => {
          const val = mode === 'c' ? 'c' + Math.min(i, 3) : mode;
          if (val) v.it.setAttribute('data-olkt-ov', val); else v.it.removeAttribute('data-olkt-ov');
        });
        if (mode === 'm') day.appendChild(mergedTile(list, dayH));
      }
      day.dataset.olktMerges = clusters.filter(c => c.list.length > 1 && c.list.length >= (CAL.mergeAt || 3)).length;
      day.dataset.olktMarked = clusters.reduce((n, c) => n + (c.list.length > 1 ? c.list.length : 0), 0);
    }
  }
  // "8:30 AM to 9:30 AM" is wider than a day column in week view, and the end time is the
  // half that gets clipped. Both times in one half of the day need the AM or PM said once.
  const span = (from, to) => {
    if (!from || !to) return from || to || '';
    const m = /\s([AP]M)$/.exec(from);
    return m && to.endsWith(m[1]) ? `${from.slice(0, -3)} to ${to}` : `${from} to ${to}`;
  };
  // Double-clicking an Outlook tile opens the event in a window of its own. A synthetic
  // dblclick on the tile does nothing, so the route is the one a person would take: the press
  // that started the double-click has already opened the peek, and the peek carries a
  // "View event" button that opens the window. The peek takes a moment to arrive, so this
  // waits for it rather than firing once and missing.
  function openFull() {
    let tries = 0;
    const tick = () => {
      const b = [...document.querySelectorAll('button,[role="button"]')]
        .find(n => n.offsetParent && (/view event/i.test(n.getAttribute('aria-label') || '') || (!!n.closest('.ms-Callout') && !!n.querySelector('[data-icon-name="FullScreen"]'))));
      if (b) { b.click(); return; }
      if (++tries < 25) setTimeout(tick, 100);
    };
    tick();
  }

  function mergedTile(list, dayH) {
    const parse = v => {
      const label = (v.it.querySelector('[role="button"]') || v.it).getAttribute('aria-label') || '';
      const m = /^(.*?), (\d{1,2}:\d{2} [AP]M) to (\d{1,2}:\d{2} [AP]M), /.exec(label);
      // Events with an icon start their label with it ("Gym icon, Gym Session, ...").
      const title = s => s.replace(/^[A-Za-z ]+ icon, /, '');
      if (m) return { title: title(m[1]), from: m[2], to: m[3] };
      const it = calItem(v.it);
      const subject = it && typeof it.Subject === 'string' ? it.Subject : title(label).split(',')[0];
      return it && sameDay(it) ? { title: subject, from: timeOf(it.Start), to: timeOf(it.End), start: it.Start, end: it.End } : { title: subject, from: '', to: '' };
    };
    // English times read "8:30 to 9:30 AM"; times read from the event are put as the locale puts a range.
    const range = (a, b) => a.start && b.end ? timeRange(a.start, b.end) : `${a.from} to ${b.to}`;
    const s = Math.min(...list.map(v => v.s)), e = Math.max(...list.map(v => v.e));
    const first = parse(list.find(v => v.s === s)), last = parse(list.find(v => v.e === e));
    const t = el('div', 'olkt-merge');
    t.style.top = s + '%';
    t.style.height = (e - s) + '%';
    t.style.setProperty('--h', (e - s) + '%');
    // Lanes for the rail: the first lane whose previous event has already ended, or a new one.
    // Without this two overlapping segments would sit in the same column and hide each other.
    const order = [...list].sort((a, b) => a.s - b.s || a.e - b.e);
    const laneEnd = [], lane = new Map();
    for (const v of order) {
      let n = laneEnd.findIndex(end => end <= v.s + 0.01);
      if (n < 0) n = laneEnd.length;
      laneEnd[n] = v.e;
      lane.set(v, n);
    }
    const rail = el('div', 'rail');
    rail.style.setProperty('--lanes', String(laneEnd.length));
    if (dayH > 0) rail.style.height = ((e - s) / 100) * dayH + 'px';
    const body = el('div', 'body'), pad = el('div', 'pad');
    const cn = el('div', 'cn', String(list.length));
    cn.title = `${list.length} events, ${range(first, last)}`;
    // Rows sit at their own start rather than in list order, so each lines up with its rail
    // segment. Starts closer together than a row is tall would collide, so a row is pushed
    // down to clear the one above it; the body scrolls, and hovering expands the card.
    const ROW = 31, GAP = 2;
    let floor = 0;
    for (const v of order) {
      const info = parse(v);
      const btn = v.it.querySelector('[role="button"]');
      const r = el('div', 'crow');
      r.setAttribute('role', 'button');
      r.tabIndex = 0;
      r.title = `${info.title}, ${range(info, info)}`;
      // The tile's own color strip (a narrow colored box at its left) marks the row and segment.
      const strip = [...v.it.querySelectorAll('div')].find(d => d.getBoundingClientRect().width <= 8 && getComputedStyle(d).backgroundColor !== 'rgba(0, 0, 0, 0)');
      const edge = strip ? getComputedStyle(strip).backgroundColor : '';
      if (edge) r.style.setProperty('--edge', edge);
      const seg = el('i');
      seg.style.top = ((v.s - s) / (e - s)) * 100 + '%';
      seg.style.height = ((v.e - v.s) / (e - s)) * 100 + '%';
      seg.style.left = (lane.get(v) * 5 + 3) + 'px';
      if (edge) seg.style.setProperty('--edge', edge);
      rail.append(seg);
      // dayH is the day box in pixels, so the row's own offset is its share of that box.
      const want = dayH > 0 ? ((v.s - s) / 100) * dayH : floor;
      const top = Math.max(want, floor);
      floor = top + ROW + GAP;
      r.style.top = top + 'px';
      const name = el('b', null, info.title);
      // Only the title shares a line with the count badge, so the time keeps the full width.
      if (top < 18) name.style.paddingRight = '26px';
      r.append(name, el('small', null, info.start ? timeRange(info.start, info.end) : span(info.from, info.to)));
      const id = v.it.getAttribute('data-calitemid');
      // Looked up at press time: Outlook may have re-created the tile since this was built.
      const live = () => document.querySelector(`[data-calitemid="${CSS.escape(id)}"]`);
      const target = () => { const t2 = live(); return (t2 && t2.querySelector('[role="button"]')) || t2 || btn; };
      onPress(r, () => { const b = target(); if (b) b.click(); }); // Outlook opens its own event card
      // A row answers the same three gestures an Outlook tile does. Anything left unhandled
      // travels to the day grid underneath, which answers for itself: a double-click there
      // means "new event here" and a right-click there offers New event and Go to today.
      r.addEventListener('contextmenu', ev => {
        ev.preventDefault();
        ev.stopPropagation();
        const b = target();
        if (!b) return;
        // Forwarded with the pointer's own coordinates so Outlook places its menu at the row.
        b.dispatchEvent(new MouseEvent('contextmenu', { bubbles: true, cancelable: true, view: window,
          button: 2, buttons: 2, clientX: ev.clientX, clientY: ev.clientY }));
      }, true);
      r.addEventListener('dblclick', ev => { ev.preventDefault(); ev.stopPropagation(); openFull(); }, true);
      pad.append(r);
    }
    // Abspos rows give the spacer no height of its own, so it is set from the last row.
    pad.style.height = Math.max(0, floor - GAP) + 'px';
    body.append(pad);
    t.append(rail, body, cn);
    // The count header and the gaps between rows are not press targets, so a double-click
    // landing on them would still reach the day grid underneath.
    t.addEventListener('dblclick', ev => { ev.preventDefault(); ev.stopPropagation(); });
    return t;
  }

  // ==== render loop ====
  let style;
  let boundList = null;
  let lastNames = '';
  function unbindList(list) {
    list.removeEventListener('contextmenu', onListContextMenu, true);
    list.removeEventListener('drop', onListRelease, true);
    list.removeEventListener('pointerup', onListRelease, true);
    list.removeEventListener('pointerdown', onFavPress, true);
  }
  // ==== snooze choices ====
  // Outlook's snooze menus (the Snooze flyout in a message's right-click menu, and the
  // ribbon's Snooze button) offer fixed presets. With the setting on, every preset but
  // "Later today" makes way for these, at 9 AM or 1 PM in Outlook's time zone. "This
  // weekend", "Next Monday" and "Next Tuesday" mean the next one after today. A choice goes
  // to Outlook's own snooze action, so the message is snoozed the way Outlook's presets do it.
  const SNOOZE_CHOICES = [
    { label: 'Tomorrow AM', hour: 9 },
    { label: 'Tomorrow PM', hour: 13 },
    { label: 'This weekend', day: 6, hour: 9 },
    { label: 'Next Monday', day: 1, hour: 9 },
    { label: 'Next Tuesday', day: 2, hour: 9 },
  ];
  // Days from today: one for tomorrow, else to the next given weekday after today.
  const snoozeDays = (c, dow) => c.day === undefined ? 1 : (c.day - dow + 7) % 7 || 7;
  // Outlook's clock (12 or 24-hour) shows in its own presets' times: a 12-hour time carries a
  // day-period mark (AM, PM, or a locale's own), a 24-hour one none. A Latin or one-letter
  // mark counts only with no letter beside it, so "sam." (French Saturday) is not "am" and
  // the "م" inside an Arabic weekday is not PM; longer marks in other scripts count
  // anywhere. The marks are gathered on first use, once Outlook has set its page language.
  let dayMarks = null;
  const snoozeH12 = time => {
    if (!dayMarks) {
      const marks = new Set(['AM', 'PM']);
      for (const loc of [undefined, document.documentElement.lang || undefined, ...(navigator.languages || [])]) {
        try {
          const f = new Intl.DateTimeFormat(loc, { hour: 'numeric', hourCycle: 'h12' });
          for (const h of [1, 13]) for (const p of f.formatToParts(new Date(2000, 0, 1, h))) {
            const m = p.type === 'dayPeriod' && p.value.replace(/\s+/g, ' ').trim();
            if (m) marks.add(m);
          }
        } catch {}
      }
      dayMarks = [...marks].map(m => {
        if (!/[A-Za-z]/.test(m) && [...m].length > 1) return m;
        const esc = m.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
        return new RegExp(`(?<!\\p{L})${esc}(?!\\p{L})`, 'u');
      });
    }
    const t = time.replace(/\s+/g, ' ');
    return dayMarks.some(m => typeof m === 'string' ? t.includes(m) : m.test(t));
  };
  // A label's time, from a date's own wall clock (Outlook's dates give it in their own zone),
  // on Outlook's clock. A week out it carries the date too, so "This weekend" on a Saturday
  // does not read as today.
  const snoozeFormats = new Map();
  const snoozeWhen = (d, h12, far) => {
    const k = `${h12} ${far}`;
    if (!snoozeFormats.has(k)) snoozeFormats.set(k, new Intl.DateTimeFormat([], { weekday: 'short', ...(far ? { month: 'short', day: 'numeric' } : {}), hour: 'numeric', minute: '2-digit', hourCycle: h12 ? 'h12' : 'h23' }));
    return snoozeFormats.get(k).format(new Date(d.getFullYear(), d.getMonth(), d.getDate(), d.getHours(), d.getMinutes()));
  };
  // The calendar day an Outlook date falls on in its own zone: its text starts with it.
  const owaDay = d => String(d).slice(0, 10);
  // Outlook's module loader, reached by handing it an empty chunk. The loader keeps every
  // chunk handed to it in its list; ours carries nothing, so it is taken out again. Without
  // the loader (an Outlook built some other way) Outlook's own menus are left as they are.
  // A window Outlook opens on its own (a message or draft popped out) draws with the main
  // window's code; that window is the one whose modules and dispatcher are used.
  const owaHost = () => {
    if (window.rspackChunkOwa) return window;
    try { const o = window.opener; return o && o.rspackChunkOwa ? o : null; } catch { return null; }
  };
  let owaRequire = null;
  const owaModules = () => {
    if (!owaRequire) {
      try {
        const q = (owaHost() || window).rspackChunkOwa;
        if (q && typeof q.push === 'function') {
          const chunk = [[Symbol('olkt')], {}, r => { owaRequire = r; }];
          q.push(chunk);
          const i = Array.prototype.lastIndexOf.call(q, chunk);
          if (i >= 0) Array.prototype.splice.call(q, i, 1);
        }
      } catch {}
    }
    return owaRequire;
  };
  // Outlook's own date builder, owaDate(timeZone, year, month, day, hours, minutes): a date
  // in that zone carrying the zone's offset on that day, which is what its snooze action
  // takes. Its module also holds copies of it bound to a zone, which give "now" in UTC or
  // in the zone set in Outlook; owaZone() reads that zone from them. Both are found by the
  // module's error text and the builder's own source, since the bundle's names change with
  // every Outlook build. Looked for at most every 30 s; Outlook's modules are searched three
  // times in all, so an Outlook they are not in keeps its own menus without being searched
  // again. Tries that cannot reach the loader yet do not count.
  let owaDateFn = null, owaNowFn = null, owaDateLooked = 0, owaDateTries = 0;
  function owaDate() {
    if (owaDateFn || owaDateTries >= 3 || Date.now() - owaDateLooked < 30000) return owaDateFn;
    owaDateLooked = Date.now();
    const req = owaModules();
    if (!req || !req.m) return null;
    owaDateTries++;
    const text = f => { try { return Function.prototype.toString.call(f); } catch { return ''; } };
    for (const id of Object.keys(req.m)) {
      if (!text(req.m[id]).includes('Invalid owaDate: ')) continue;
      let ex;
      try { ex = req(id); } catch { continue; }
      const fns = [];
      for (const k of Object.keys(ex)) { try { if (typeof ex[k] === 'function') fns.push(ex[k]); } catch {} }
      const make = fns.find(f => f.length === 1 && text(f).includes('assumeOffset') && text(f).includes('"UTC"'));
      if (!make) continue;
      let utc = null;
      for (const f of fns) {
        if (f.length || f.name !== 'bound ' + make.name) continue;
        let d;
        try { d = f(); } catch { continue; }
        if (!(d instanceof Date) || typeof d.tz !== 'string') continue;
        if (d.tz !== 'UTC') { owaNowFn = f; break; }
        utc = utc || f;
      }
      owaNowFn = owaNowFn || utc;
      return (owaDateFn = make);
    }
    return null;
  }
  const owaZone = () => {
    if (!owaDate() || !owaNowFn) return null;
    try { const d = owaNowFn(); return (d && typeof d.tz === 'string' && d.tz) || null; } catch { return null; }
  };
  // Now, and a choice's date, in zone `tz`.
  const snoozeNow = tz => {
    const make = owaDate();
    if (!make || !tz) return null;
    try { return make(tz) || null; } catch { return null; }
  };
  const snoozeDate = (c, tz) => {
    const now = snoozeNow(tz);
    if (!now) return null;
    try { return owaDateFn(tz, now.getFullYear(), now.getMonth(), now.getDate() + snoozeDays(c, now.getDay()), c.hour, 0) || null; } catch { return null; }
  };
  // The right-click flyout's own component holds Outlook's presets ({ name, secondaryText,
  // date }, "Later today" first while the day has room for it) and the function its items
  // call with a date.
  const snoozeListProps = menu => {
    for (let f = liveFiber(menu), i = 0; f && i < 12; f = f.return, i++) {
      const p = f.memoizedProps;
      if (p && typeof p.onScheduleItemClicked === 'function' && Array.isArray(p.dates)) return p;
    }
    return null;
  };
  // Closes a flyout and the menu it opened from, the way a clicked item does: through the
  // menu's own open state. Escape is the fallback.
  function closeSnoozeMenu(menu, ev) {
    for (let f = liveFiber(menu), i = 0; f && i < 40; f = f.return, i++) {
      const v = f.memoizedProps && f.memoizedProps.value;
      const ctx = v && (typeof v.setOpen === 'function' ? v : v.value && v.value.current);
      if (ctx && typeof ctx.setOpen === 'function') {
        try { ctx.setOpen(ev, { open: false, keyboard: false, bubble: true, type: 'menuItemClick', event: ev }); return; } catch {}
      }
    }
    menu.dispatchEvent(new KeyboardEvent('keydown', { key: 'Escape', bubbles: true }));
  }
  // The ribbon's preset items run Outlook's snooze action with a time of their own, so a
  // choice there runs the hidden "Tomorrow" item and swaps our time into that one action on
  // its way through Outlook's dispatcher: only an action for tomorrow, the day that item
  // carries. One swap is armed at a time; it lets go after that action or 3 s.
  let snoozeArm = null;
  function disarmSnooze() {
    const s = snoozeArm;
    if (!s) return;
    snoozeArm = null;
    clearTimeout(s.timer);
    if (s.ctx.dispatchWithMiddleware === s.ours) s.ctx.dispatchWithMiddleware = s.orig;
  }
  function armSnooze(when, day) {
    disarmSnooze();
    const ctx = globalThis.__satchelGlobalContext;
    const orig = ctx && ctx.dispatchWithMiddleware;
    if (typeof orig !== 'function') return false;
    const ours = function (a) {
      if (a && a.type === 'SCHEDULE_ROWS' && snoozeArm && snoozeArm.ours === ours && a.scheduleReturnTime && owaDay(a.scheduleReturnTime) === day) {
        disarmSnooze();
        a.scheduleReturnTime = when;
      }
      return orig.apply(this, arguments);
    };
    snoozeArm = { ctx, orig, ours, timer: setTimeout(disarmSnooze, 3000) };
    ctx.dispatchWithMiddleware = ours;
    return true;
  }
  // The leaf element showing `from`, given `to` instead; false if there is none.
  const setLeaf = (root, from, to) => {
    if (!from) return false;
    for (const el of root.querySelectorAll('*')) if (!el.children.length && el.textContent === from) { el.textContent = to; return true; }
    return false;
  };
  const unplaceSnooze = menu => {
    menu.querySelectorAll('.olkt-snooze').forEach(n => n.remove());
    menu.querySelectorAll('[data-olkt-snz-hide]').forEach(n => n.removeAttribute('data-olkt-snz-hide'));
  };
  const snoozeKey = new WeakMap();
  // Hides Outlook's `presets` and puts ours next to `anchor` (after it, or before it when
  // `before`), copied from one of Outlook's own items so they look and move like them.
  // `tpl` is that item (or its list entry), showing `name` and `time`; labels give the times
  // in zone `tz`, on the clock `time` is shown on; `pick` runs a choice. If anything is
  // missing, the menu is left as Outlook has it.
  function placeSnooze(menu, anchor, before, presets, tpl, name, time, tz, pick) {
    const now = snoozeNow(tz);
    const dates = SNOOZE_CHOICES.map(c => snoozeDate(c, tz));
    if (!now || !name || !time || dates.some(d => !d)) return unplaceSnooze(menu);
    const h12 = snoozeH12(time);
    const whens = SNOOZE_CHOICES.map((c, i) => snoozeWhen(dates[i], h12, snoozeDays(c, now.getDay()) >= 7));
    // Outlook's items that are no longer presets here (the menu changed while open) show again.
    const hide = () => {
      for (const n of menu.querySelectorAll('[data-olkt-snz-hide]')) if (!presets.includes(n)) n.removeAttribute('data-olkt-snz-hide');
      for (const p of presets) if (!p.hasAttribute('data-olkt-snz-hide')) p.setAttribute('data-olkt-snz-hide', '');
    };
    const key = `${dates.join()} ${whens.join()}`;
    const placed = menu.querySelectorAll('.olkt-snooze');
    const inPlace = placed.length === SNOOZE_CHOICES.length
      && (before ? anchor.previousElementSibling === placed[placed.length - 1] : anchor.nextElementSibling === placed[0]);
    if (inPlace && snoozeKey.get(menu) === key) return hide();
    const nodes = [];
    for (const [i, c] of SNOOZE_CHOICES.entries()) {
      const node = tpl.cloneNode(true);
      node.removeAttribute('data-olkt-snz-hide');
      const item = node.matches('[role="menuitem"]') ? node : node.querySelector('[role="menuitem"]');
      const when = whens[i];
      if (!item || !setLeaf(node, name, c.label) || !setLeaf(node, time, when)) return unplaceSnooze(menu);
      node.classList.add('olkt-snooze');
      for (const a of ['id', 'data-unique-id', 'name', 'aria-describedby', 'data-ktp-target', 'data-ktp-execute-target', 'aria-posinset', 'aria-setsize']) item.removeAttribute(a);
      item.setAttribute('aria-label', `${c.label}, ${when}`);
      const run = ev => { ev.preventDefault(); ev.stopPropagation(); pick(c, ev); };
      item.addEventListener('click', run);
      item.addEventListener('keydown', ev => { if (ev.key === 'Enter' || ev.key === ' ') run(ev); });
      nodes.push(node);
    }
    placed.forEach(n => n.remove());
    hide();
    if (before) anchor.before(...nodes); else anchor.after(...nodes);
    snoozeKey.set(menu, key);
  }
  function snoozeFlyout(menu) {
    const p = snoozeListProps(menu);
    if (!p || p.dates.length < 2 || !owaDate()) return;
    const items = [...menu.querySelectorAll('[role="menuitem"]:not(.olkt-snooze)')];
    // Outlook's items follow its presets, in order; anything else is left alone.
    const shows = (it, d) => !!d && typeof d.name === 'string' && (it.getAttribute('aria-label') || it.textContent || '').startsWith(d.name);
    if (items.length < p.dates.length || !p.dates.every((d, i) => shows(items[i], d))) return unplaceSnooze(menu);
    const zone = () => { const q = snoozeListProps(menu) || p; const d = q.dates[0] && q.dates[0].date; return (d && d.tz) || owaZone(); };
    // "Later today" (a first preset on today's date) stays and ours follow it; late in the
    // day Outlook leaves it out, and ours take the presets' place.
    const first = p.dates[0].date, today = snoozeNow(zone());
    const later = !!(first && today) && owaDay(first) === owaDay(today);
    const sample = p.dates[1];
    placeSnooze(menu, items[0], !later, items.slice(later ? 1 : 0, p.dates.length), items[1], sample.name, sample.secondaryText, zone(), (c, ev) => {
      const when = snoozeDate(c, zone());
      if (!when) return;
      disarmSnooze();
      (snoozeListProps(menu) || p).onScheduleItemClicked(when, false);
      closeSnoozeMenu(menu, ev);
    });
  }
  // The ribbon's menu, only while it acts on the message list: Outlook keeps it in the page,
  // hidden, between uses. A message open on its own snoozes another way, so there it is
  // left as Outlook has it.
  const RIBBON_PRESETS = ['Ribbon-628', 'Ribbon-629', 'Ribbon-630', 'Ribbon-631'];
  const listedRow = () => { const row = document.querySelector(`${MSGLIST} [role="option"][aria-selected="true"]`); return !!(row && row.checkVisibility()); };
  function snoozeRibbon(menu) {
    const keep = menu.querySelector('[data-unique-id="Ribbon-627"]');
    const tpl = menu.querySelector('[data-unique-id="Ribbon-629"]');
    const presets = RIBBON_PRESETS.map(id => menu.querySelector(`[data-unique-id="${id}"]`)).filter(Boolean);
    const ctx = globalThis.__satchelGlobalContext;
    if (!tpl || !listedRow() || !ctx || typeof ctx.dispatchWithMiddleware !== 'function') return unplaceSnooze(menu);
    const tz = owaZone();
    if (!tz) return unplaceSnooze(menu);
    const name = tpl.getAttribute('name') || '';
    const label = tpl.getAttribute('aria-label') || '';
    const time = label.startsWith(name + ', ') ? label.slice(name.length + 2) : '';
    const li = b => b.closest('li') || b;
    // "Later today" stays when Outlook offers it and ours follow it; without it, ours take
    // the presets' place.
    placeSnooze(menu, li(keep || presets[0]), !keep, presets.map(li), li(tpl), name, time, tz, c => {
      const target = menu.querySelector('[data-unique-id="Ribbon-629"]');
      const zone = owaZone();
      const when = snoozeDate(c, zone), tomorrow = snoozeDate({ hour: 9 }, zone);
      if (target && when && tomorrow && listedRow() && armSnooze(when, owaDay(tomorrow))) target.click();
    });
  }
  function ensureSnooze() {
    if (!cfg.snooze) return;
    for (const menu of document.querySelectorAll('[role="menu"]')) {
      if (menu.querySelector('[data-unique-id="Ribbon-629"]')) snoozeRibbon(menu);
      else if (menu.querySelector('[role="menuitem"]')) snoozeFlyout(menu);
    }
  }

  // ==== From: another account, same window ====
  // Outlook can already move a draft to another account in the same window ("form reuse"):
  // it keeps the recipients, puts in the new account's signature, saves the draft in the
  // new mailbox and, for a reply, copies the original across so the reply stays in its
  // thread. It ships switched off behind its flag cmp-form-reuse, so Outlook opens a blank
  // message instead. The flag is turned on only while a draft's From menu hands Outlook an
  // address in another account, and put back straight after, so choices inside one account
  // (an alias, a shared mailbox) keep Outlook's own behavior. Whether items may move between
  // the two accounts is the organization's policy (ItemsToOtherAccountsEnabled), which
  // Outlook checks and the mod leaves alone; where it says no, Outlook still opens a new
  // message, and the recipients, subject and the text written so far are carried into it.
  // Outlook's in-place path leaves the old draft in the first account's Drafts and, for a
  // reply, its copy of the original in the new account's Drafts; once the new draft is found
  // saved, both go to Deleted Items. A forward keeps its copy, which Outlook may still read
  // for the forwarded content when it sends.
  const FORM_REUSE = 'cmp-form-reuse';
  // Outlook's flag setter and flag store, and its recipient-line builder, found by their own
  // source like owaDate above; looked for at most three times, 30 s apart.
  let fromApi = null, fromApiLooked = 0, fromApiTries = 0;
  function owaFromApi() {
    if (fromApi || fromApiTries >= 3 || Date.now() - fromApiLooked < 30000) return fromApi;
    fromApiLooked = Date.now();
    const req = owaModules();
    if (!req || !req.m) return null;
    fromApiTries++;
    const text = f => { try { return Function.prototype.toString.call(f); } catch { return ''; } };
    let set = null, read = null, line = null;
    for (const id of Object.keys(req.m)) {
      const src = text(req.m[id]);
      if (!src.includes('featureFlags.set(') && !src.includes('featureFlags:new Map') && !src.includes('recipientWellId:')) continue;
      let ex;
      try { ex = req(id); } catch { continue; }
      for (const k of Object.keys(ex)) {
        let f;
        try { f = ex[k]; } catch { continue; }
        if (typeof f !== 'function') continue;
        const s = text(f);
        if (!set && f.length === 3 && s.includes('featureFlags.set(') && s.includes('.toLowerCase()')) set = f;
        else if (!read && f.length === 1 && s.includes('featureFlags:new Map')) read = f;
        else if (!line && s.includes('recipientWellId:') && s.includes('findPeopleFeedbackManager')) line = f;
      }
      if (set && read && line) break;
    }
    return (fromApi = set && read ? { set, read, line } : null);
  }
  const sameAccount = (a, b) => !!a && !!b && (a.userIdentity && b.userIdentity ? a.userIdentity === b.userIdentity : lower(a.mailboxSmtpAddress) === lower(b.mailboxSmtpAddress));
  // The props of the From menu option under `el`: the draft's view state and the account
  // the option's address belongs to.
  function fromOption(el) {
    const item = el && el.closest && el.closest('[role="menuitemradio"]');
    if (!item) return null;
    for (let f = liveFiber(item), i = 0; f && i < 12; f = f.return, i++) {
      const p = f.memoizedProps;
      if (p && p.composeViewState && p.mailboxInfo && typeof p.fromAddress === 'string') return p;
    }
    return null;
  }
  // Runs before Outlook's own click handler (capture), keyboard choices included: Outlook's
  // menu turns Enter into a click.
  let fromRestore = null;
  function onFromPick(ev) {
    if (!cfg.fromSwitch) return;
    const p = fromOption(ev.target);
    if (!p || sameAccount(p.mailboxInfo, p.composeViewState.mailboxInfo)) return;
    const api = owaFromApi();
    if (!api) return;
    let on;
    try { on = api.read().featureFlags.get(FORM_REUSE) === true; } catch { return; }
    // A popped-out draft runs on the main window's dispatcher, so the main window's copy of
    // the mod watches it: the watch, its timer and the cleanup then outlive this window.
    const host = owaHost();
    const hostWatch = host && host !== window && host.__olkt && host.__olkt.watchFrom;
    (typeof hostWatch === 'function' ? hostWatch : watchFrom)(p.composeViewState, api.line);
    if (on) return;
    clearTimeout(fromRestore);
    fromRestore = setTimeout(() => { try { api.set(FORM_REUSE, false); } catch {} }, 0);
    try { api.set(FORM_REUSE, true); } catch {}
  }
  // Outlook's actions for that one draft, read on their way through its dispatcher until the
  // switch finishes or 60 s pass. Only one draft is watched at a time.
  let fromWatch = null, fromSeq = 0;
  function unwatchFrom() {
    const w = fromWatch;
    if (!w) return;
    fromWatch = null;
    clearTimeout(w.timer);
    if (w.ctx.dispatchWithMiddleware === w.ours) w.ctx.dispatchWithMiddleware = w.orig;
  }
  function watchFrom(vs, line) {
    unwatchFrom();
    const host = owaHost();
    const ctx = host && host.__satchelGlobalContext;
    const orig = ctx && ctx.dispatchWithMiddleware;
    if (typeof orig !== 'function') return;
    const w = { ctx, orig, vs, line, seq: ++fromSeq, timer: setTimeout(unwatchFrom, 60000) };
    w.ours = function (a) {
      if (fromWatch === w && a) { try { onFromAction(w, a); } catch {} }
      return orig.apply(this, arguments);
    };
    ctx.dispatchWithMiddleware = w.ours;
    fromWatch = w;
  }
  function onFromAction(w, a) {
    const args = a.args || [];
    if (a.type === 'updateComposeFromMenuMailbox' && a.viewState === w.vs) {
      // Sent once Outlook has finished saving the draft where it is, before the move: the
      // draft's id and mailbox here are the old ones.
      const it = w.vs.itemId;
      w.srcBox = w.vs.mailboxInfo;
      w.src = it && it.Id ? it.Id : null;
    } else if (a.type === 'setReferenceItemIdForMailboxChange' && args[0] === w.vs && args[1] && args[1].Id) {
      w.ref = args[1].Id;
    } else if (a.type === 'finishComposeFromMenuMailboxChange' && args[0] === w.vs && w.srcBox) {
      unwatchFrom();
      tidyFrom(w).catch(() => {});
    } else if (a.type === 'COMPOSE_FROM_MENU_TASK' && a.task && a.task.task === 'CreateAndOpenCompose' && a.task.oldComposeViewState === w.vs) {
      // Outlook opens a new message instead (the policy said no, or its move failed).
      unwatchFrom();
      carryInto(a.task, w.line);
    }
  }
  const hostSession = () => {
    const h = owaHost();
    const s = h && h !== window && h.__olktSession;
    return s && s.v === SESSION_V ? s : session;
  };
  const fromAccount = box => {
    const addr = lower(box && box.mailboxSmtpAddress);
    return (box && box.type === 'UserMailbox' && addr && accountMap().find(a => a.address === addr)) || null;
  };
  const itemIds = id => [{ __type: 'ItemId:#Exchange', Id: id }];
  const trash = id => ({ __type: 'DeleteItemRequest:#Exchange', ItemIds: itemIds(id), DeleteType: 'MoveToDeletedItems', SendMeetingCancellations: 'SendToNone', AffectedTaskOccurrences: 'AllOccurrences', SuppressReadReceipts: true });
  // Whether item `id` sits in that account's own Drafts folder.
  async function inDrafts(acct, id, via) {
    try {
      const [item, box] = await Promise.all([
        owa(acct, 'GetItem', { __type: 'GetItemRequest:#Exchange', ItemShape: { __type: 'ItemResponseShape:#Exchange', BaseShape: 'IdOnly', AdditionalProperties: [PROP('item:ParentFolderId')] }, ItemIds: itemIds(id) }, false, via),
        owa(acct, 'GetFolder', { __type: 'GetFolderRequest:#Exchange', FolderShape: { __type: 'FolderResponseShape:#Exchange', BaseShape: 'IdOnly' }, FolderIds: [{ __type: 'DistinguishedFolderId:#Exchange', Id: 'drafts' }] }, false, via),
      ]);
      const it = item.ResponseMessages.Items[0].Items[0], f = box.ResponseMessages.Items[0].Folders[0];
      return !!(it.ParentFolderId && f.FolderId && it.ParentFolderId.Id === f.FolderId.Id);
    } catch { return false; }
  }
  // After an in-place switch: the old draft, and a reply's copy of the original, go to
  // Deleted Items once the new draft is found in the new mailbox, each only if it sits in
  // its account's Drafts. Nothing is touched for a mailbox that is not one of the signed-in
  // accounts' own, and it all stops if the mod is reloaded or another switch starts.
  async function tidyFrom(w) {
    const vs = w.vs, via = hostSession(), box = vs.mailboxInfo;
    if (!w.src && !w.ref) return;
    if (sameAccount(box, w.srcBox)) return;
    const from = fromAccount(w.srcBox), to = fromAccount(box);
    if (!from || !to) return;
    const live = () => current() && cfg.fromSwitch && w.seq === fromSeq && sameAccount(vs.mailboxInfo, box);
    let saved = false;
    for (let i = 0; i < 20 && !saved; i++) {
      await sleep(1000);
      if (!live()) return;
      const id = vs.itemId && vs.itemId.Id;
      if (!id || id === w.src) continue;
      try { await owa(to, 'GetItem', { __type: 'GetItemRequest:#Exchange', ItemShape: { __type: 'ItemResponseShape:#Exchange', BaseShape: 'IdOnly' }, ItemIds: itemIds(id) }, false, via); saved = true; } catch {}
    }
    if (!saved) return;
    if (w.src && live() && await inDrafts(from, w.src, via) && live()) { try { await owa(from, 'DeleteItem', trash(w.src), false, via); } catch {} }
    if (w.ref && (vs.operation === 1 || vs.operation === 2) && live() && await inDrafts(to, w.ref, via) && live()) { try { await owa(to, 'DeleteItem', trash(w.ref), false, via); } catch {} }
  }
  // The new message Outlook opens gets the draft's recipients, subject, importance and the
  // text written so far; the quoted original and the old signature stay behind, and the new
  // account's signature is added by Outlook. Recipients are copied, not shared.
  const carriedTasks = new WeakSet();
  function carryInto(task, line) {
    const old = task.oldComposeViewState, init = task.initializeCompose;
    if (carriedTasks.has(task) || typeof init !== 'function' || !old) return;
    carriedTasks.add(task);
    task.initializeCompose = function (n) {
      const r = init.apply(this, arguments);
      try { fillCompose(n, old, line); } catch {}
      return r;
    };
  }
  function fillCompose(n, old, line) {
    if (!n.subject && old.subject) n.subject = old.subject;
    if (old.importance) n.importance = old.importance;
    try { carryRecipients(n, old, line); } catch {}
    const text = writtenPart(old.content, old.bodyType);
    if (text) n.content = asBodyType(text, old.bodyType, n.bodyType);
  }
  function carryRecipients(n, old, line) {
    const base = n.toRecipientWell;
    if (!base || typeof line !== 'function') return;
    const rows = well => (well && well.recipients ? Array.prototype.map.call(well.recipients, r => JSON.parse(JSON.stringify(r))) : []);
    const make = list => {
      const w = line(n.mailboxInfo, base.findPeopleFeedbackManager, base.searchScenario, base.postMessageToHostOnComposeDirty, undefined, list);
      return w && typeof w === 'object' && w.recipients && w.recipients.length === list.length ? w : null;
    };
    const to = rows(old.toRecipientWell), cc = rows(old.ccRecipientWell), bcc = rows(old.bccRecipientWell);
    let made;
    if (to.length && (made = make(to))) n.toRecipientWell = made;
    if (cc.length && (made = make(cc))) { n.ccRecipientWell = made; n.isCcShown = true; }
    if (bcc.length && (made = make(bcc))) { n.bccRecipientWell = made; n.isBccShown = true; }
  }
  // Text written in one body format, for a message in the other: plain text becomes escaped
  // lines, HTML becomes its text (no DOMParser: Outlook enforces Trusted Types). Unchanged
  // when the formats match or one is unknown.
  function asBodyType(text, fromType, toType) {
    const a = lower(fromType), b = lower(toType);
    if (!a || !b || a === b) return text;
    if (a === 'text') return '<div>' + text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/\r?\n/g, '<br>') + '</div>';
    const named = { amp: '&', lt: '<', gt: '>', quot: '"', apos: "'", nbsp: ' ' };
    return text
      .replace(/<(style|script|head)\b[^]*?<\/\1\s*>/gi, '')
      .replace(/<br\s*\/?>/gi, '\n').replace(/<\/(div|p|li|tr|h[1-6])\s*>/gi, '\n')
      .replace(/<!--[^]*?-->|<[^>]*>/g, '')
      .replace(/&(#x[0-9a-f]+|#\d+|[a-z]+);/gi, (m, e) => {
        if (e[0] !== '#') return named[e.toLowerCase()] ?? m;
        const c = e[1] === 'x' || e[1] === 'X' ? parseInt(e.slice(2), 16) : parseInt(e.slice(1), 10);
        return c > 0 && c <= 0x10FFFF ? String.fromCodePoint(c) : m;
      })
      .replace(/[ \t]+\n/g, '\n').replace(/\n{3,}/g, '\n\n').trim();
  }
  // The body up to Outlook's reply marker, without the signature block.
  function writtenPart(content, type) {
    let s = String(content || '');
    if (lower(type) === 'text') {
      const i = s.indexOf('\n________________________________');
      return (i >= 0 ? s.slice(0, i) : s).trim();
    }
    for (const mark of ['id="appendonsend"', 'id="divRplyFwdMsg"']) {
      const i = s.indexOf(mark);
      if (i >= 0) s = s.slice(0, s.lastIndexOf('<', i));
    }
    const sig = s.indexOf('id="Signature"');
    if (sig >= 0) {
      // Where its end can't be found the signature stays, so nothing written after it is lost.
      const start = s.lastIndexOf('<', sig), end = closingEnd(s, start);
      if (end > 0) s = s.slice(0, start) + s.slice(end);
    }
    return s.trim();
  }
  // Where the element opened at `start` closes, or -1.
  function closingEnd(s, start) {
    const name = (/^<([a-zA-Z0-9]+)/.exec(s.slice(start)) || [])[1];
    if (!name) return -1;
    const tag = new RegExp(`<(/?)${name}\\b[^>]*>`, 'gi');
    tag.lastIndex = start;
    let depth = 0, m;
    while ((m = tag.exec(s))) {
      if (m[1]) { if (--depth === 0) return tag.lastIndex; }
      else if (!m[0].endsWith('/>')) depth++;
    }
    return -1;
  }

  let agendaShown = false;
  // ==== Skins ====
  // A skin recolors the whole window by overriding Outlook's own color variables (Fluent's, on
  // its FluentProvider rules, and the older OWA set Outlook writes on the html element): grays go
  // through the skin's ramp (dark gray to the skin's background, white to its text), Outlook's
  // blues turn to the skin's accent, other colors (categories, avatars, red) stay. The table and
  // the math are Skins for Office's (office-skins.wh.cpp, skincolor::Remap), so a skin looks the
  // same in Outlook as in Word. Mail bodies keep their own colors. The Skins tab on the ribbon
  // picks one; the "skin" setting is the fallback where the tab cannot be placed.
  const SKIN_SRC = [0x00, 0x14, 0x29, 0x3d, 0x5c, 0x8f, 0xd6, 0xff];
  // id, name, family (0 Everyday, 1 Vintage, 2 Fun), ramp (black to white), accent, and
  // optionally the other version's ramp and accent, used in place of the flip below.
  // From kSkins in office-skins.wh.cpp; keep the two in step, and kSkinIds in mod.cpp too.
  const SKINS = [
    ['ae', 'Analytic Endeavors', 0, [0x0a1628, 0x0d121a, 0x1a222e, 0x2a3a5a, 0x3d4f73, 0x8d8d9e, 0xd6dbe6, 0xffffff], 0x009999],
    ['blue', 'Blue Hills', 0, [0xece9d8, 0xf1efe2, 0xffffff, 0xd6d2c2, 0xaca899, 0x716f64, 0x1f1f1f, 0x000000], 0x316ac5],
    ['classic', 'Classic Gray', 0, [0xd4d0c8, 0xd4d0c8, 0xffffff, 0xc0c0c0, 0x808080, 0x404040, 0x000000, 0x000000], 0x0a246a],
    ['orchid', 'Midnight Orchid', 0, [0x21222c, 0x282a36, 0x343746, 0x44475a, 0x565a72, 0xa4abcf, 0xe6e6e0, 0xf8f8f2], 0xbd93f9],
    ['frost', 'Arctic Frost', 0, [0x272c36, 0x2e3440, 0x3b4252, 0x434c5e, 0x4c566a, 0xaab4c8, 0xd8dee9, 0xeceff4], 0x88c0d0],
    ['paper', 'Graph Paper', 0, [0xf3eee1, 0xf7f3e8, 0xfffdf7, 0xe4dccb, 0xb5ab98, 0x66625a, 0x45484d, 0x33363a], 0xc8102e],
    ['ink', 'High Contrast Ink', 0, [0xffffff, 0xffffff, 0xf5f5f5, 0xe0e0e0, 0x6e6e6e, 0x262626, 0x000000, 0x000000], 0x0033a0],
    ['vintageblue', 'Vintage Blue', 1, [0xbfdbff, 0xd6e8ff, 0xe3efff, 0xa4c3eb, 0x8db2e3, 0x4f7bb3, 0x15428b, 0x0b2a59], 0xf5a623],
    ['vintagesilver', 'Vintage Silver', 1, [0xd2d7e1, 0xe2e6ee, 0xf0f2f6, 0xc3c8d2, 0xa7acb7, 0x6d727c, 0x3b3b3b, 0x1e1e1e], 0xf5a623],
    ['vintageblack', 'Vintage Black', 1, [0x1c1c1c, 0x2a2a2a, 0x3c3c3c, 0x4b4b4b, 0x5f5f5f, 0x9b9b9b, 0xe8e8e8, 0xffffff], 0xf0a830],
    ['phosphor', 'Phosphor Terminal', 2, [0x020a04, 0x041208, 0x072010, 0x0c3318, 0x145226, 0x2f9a50, 0x6dff9a, 0xb8ffcc], 0x33ff77],
    ['neon', 'Neon Grid', 2, [0x000308, 0x02070f, 0x061224, 0x0b1f3a, 0x123158, 0x4a7fb0, 0xbff4ff, 0xe8fdff], 0x00e5ff],
    ['starship', 'Starship Console', 2, [0x000000, 0x05050a, 0x101018, 0x22222e, 0x3a3a4a, 0x9a8fb0, 0xf0d8b0, 0xffe6c8], 0xff9966],
    ['hazard', 'Hazard Suit', 2, [0x070604, 0x0f0c07, 0x19140b, 0x2a2111, 0x4a3a1c, 0xc8963c, 0xffb43a, 0xffd27a], 0xff9d00],
    ['orc', 'Orc Hall', 2, [0x0e0b09, 0x1b1612, 0x2a221b, 0x40342a, 0x5e4c3b, 0xa08a6a, 0xefdcae, 0xfff1cc], 0xb3121b],
    ['terran', 'Terran Console', 2, [0x05090b, 0x0b1419, 0x13212a, 0x1d3240, 0x2e4d5f, 0x7f97a6, 0xd4dee5, 0xf0f5f8], 0xffb020],
    ['eggplant', 'Eggplant', 2, [0xc8dad4, 0xb4cac3, 0x9fbab2, 0x88a69e, 0x668880, 0x304040, 0x000000, 0x000000], 0x800080,
      // Its own dark version: a mid-tone skin flipped stays mid-tone, so this one is drawn by hand.
      [0x18221f, 0x1f2b28, 0x263532, 0x31443f, 0x425a54, 0x8aa8a0, 0xe4ece9, 0xffffff], 0xd58fd5],
    ['noir', 'Noir', 2, [0x0c0d10, 0x15171c, 0x1e2128, 0x2c3039, 0x3d4250, 0x8a93a8, 0xe6ebf2, 0xffffff], 0x55b24a],
  ].map(([id, name, family, ramp, accent, altRamp, altAccent]) => ({ id, name, family, ramp, accent, alt: altRamp ? { ramp: altRamp, accent: altAccent } : null }));
  const SKIN_FAMILIES = ['Everyday', 'Vintage', 'Fun'];
  const skinById = id => SKINS.find(s => s.id === id) || null;
  const SKIN_KEY = 'olkt-skin';

  // Python's round() (halves to even), as the Office mod's math, so both give the same color.
  const pyRound = x => { const f = Math.floor(x), d = x - f; return d > 0.5 ? f + 1 : d < 0.5 ? f : (f % 2 === 0 ? f : f + 1); };
  const mod1 = x => x - Math.floor(x);
  function rgbToHls(r, g, b) {
    const mx = Math.max(r, g, b), mn = Math.min(r, g, b), sum = mx + mn, rng = mx - mn, l = sum / 2;
    if (mx === mn) return [0, l, 0];
    const s = l <= 0.5 ? rng / sum : rng / (2 - mx - mn);
    const rc = (mx - r) / rng, gc = (mx - g) / rng, bc = (mx - b) / rng;
    return [mod1((r === mx ? bc - gc : g === mx ? 2 + rc - bc : 4 + gc - rc) / 6), l, s];
  }
  const hlsV = (m1, m2, h) => { h = mod1(h); return h < 1 / 6 ? m1 + (m2 - m1) * h * 6 : h < 0.5 ? m2 : h < 2 / 3 ? m1 + (m2 - m1) * (2 / 3 - h) * 6 : m1; };
  function hlsToRgb(h, l, s) {
    if (s === 0) return [l, l, l];
    const m2 = l <= 0.5 ? l * (1 + s) : l + s - l * s, m1 = 2 * l - m2;
    return [hlsV(m1, m2, h + 1 / 3), hlsV(m1, m2, h), hlsV(m1, m2, h - 1 / 3)];
  }
  const rgbLum = c => pyRound(0.2126 * ((c >> 16) & 255) + 0.7152 * ((c >> 8) & 255) + 0.0722 * (c & 255));
  const hex6 = c => '#' + c.toString(16).padStart(6, '0');
  function rampAt(ramp, gray) {
    for (let i = 0; i < 7; i++) {
      const g0 = SKIN_SRC[i], g1 = SKIN_SRC[i + 1];
      if (gray > g1) continue;
      const t = (gray - g0) / Math.max(1, g1 - g0);
      let out = 0;
      for (const sh of [16, 8, 0]) { const a = (ramp[i] >> sh) & 255, b = (ramp[i + 1] >> sh) & 255; out |= pyRound(a + (b - a) * t) << sh; }
      return out;
    }
    return ramp[7];
  }
  // One color through the skin: 0xRRGGBB out, or -1 to keep it. srcLight: Outlook is in light
  // mode, so lightness is flipped first to match the dark source the ramps expect.
  function skinRemap(r, g, b, skin, srcLight) {
    if (Math.max(r, g, b) - Math.min(r, g, b) <= 14) {
      const l = pyRound(0.2126 * r + 0.7152 * g + 0.0722 * b);
      return rampAt(skin.ramp, srcLight ? 255 - l : l);
    }
    let [h, l, s] = rgbToHls(r / 255, g / 255, b / 255);
    if (!(h >= 0.52 && h <= 0.70 && s > 0.25)) return -1;  // Outlook's blue family only
    const ac = skin.accent;
    const [ah, al, as] = rgbToHls(((ac >> 16) & 255) / 255, ((ac >> 8) & 255) / 255, (ac & 255) / 255);
    const skinLight = skin.light != null ? skin.light : skinIsLight(skin);
    if (srcLight !== skinLight) { l = 1 - l; if (srcLight && l > al) l = al + (l - al) * 0.3; }
    const sat = Math.min(1, s, as);
    const pack = ([rr, gg, bb]) => (pyRound(rr * 255) << 16) | (pyRound(gg * 255) << 8) | pyRound(bb * 255);
    let out = pack(hlsToRgb(ah, l, sat));
    // The same lightness in another hue is not the same contrast (green, yellow and cyan come
    // out far brighter than Outlook's blue), so the color is moved away from the skin's surface
    // until it reads as well as Outlook's own did there, or at 4.5:1. In dark mode only the
    // light (text and icon) blues move: the darker ones are fills that carry white text.
    if (srcLight || l >= 0.5) {
      const rgb = (r << 16) | (g << 8) | b;
      const bg = skin.ramp[srcLight ? 0 : 2];
      const want = Math.min(4.5, contrastOf(rgb, srcLight ? 0xffffff : 0x292929));
      while (contrastOf(out, bg) < want && (srcLight ? l > 0.02 : l < 0.98)) {
        l += srcLight ? -0.02 : 0.02;
        out = pack(hlsToRgb(ah, l, sat));
      }
    }
    return out;
  }
  // WCAG contrast ratio of two 0xRRGGBB colors.
  const relLum = c => [16, 8, 0].reduce((sum, sh, i) => {
    const v = ((c >> sh) & 255) / 255;
    return sum + [0.2126, 0.7152, 0.0722][i] * (v <= 0.03928 ? v / 12.92 : ((v + 0.055) / 1.055) ** 2.4);
  }, 0);
  const contrastOf = (a, b) => { const x = relLum(a), y = relLum(b); return (Math.max(x, y) + 0.05) / (Math.min(x, y) + 0.05); };
  // A CSS color value through the skin, or null to keep it. See-through grays are tints over
  // whatever is under them, which already follows the skin, so they stay.
  function skinValue(v, skin, srcLight) {
    v = v.trim();
    let m, r, g, b, a = null;
    if ((m = /^#([0-9a-f]{3,8})$/i.exec(v))) {
      let h = m[1];
      if (h.length < 5) h = [...h].map(c => c + c).join('');
      if (h.length !== 6 && h.length !== 8) return null;
      r = parseInt(h.slice(0, 2), 16); g = parseInt(h.slice(2, 4), 16); b = parseInt(h.slice(4, 6), 16);
      if (h.length === 8) a = parseInt(h.slice(6, 8), 16) / 255;
    } else if ((m = /^rgba?\(\s*([\d.]+)[\s,]+([\d.]+)[\s,]+([\d.]+)(?:\s*[,/]\s*([\d.]+%?))?\s*\)$/i.exec(v))) {
      r = +m[1]; g = +m[2]; b = +m[3];
      if (m[4] != null) a = m[4].endsWith('%') ? parseFloat(m[4]) / 100 : +m[4];
    } else return null;
    if (a != null && a < 1 && Math.max(r, g, b) - Math.min(r, g, b) <= 14) return null;
    const o = skinRemap(r, g, b, skin, srcLight);
    if (o < 0) return null;
    const rgb = `${(o >> 16) & 255}, ${(o >> 8) & 255}, ${o & 255}`;
    return a == null ? `rgb(${rgb})` : `rgba(${rgb}, ${+a.toFixed(3)})`;
  }
  // The override sheet: each rule that defines a color variable gets the same selector with the
  // skinned value, marked important so it also wins over the values Outlook writes inline.
  // Whether Outlook itself is light, read from its own inline --white (the page background; the
  // skin's override is a sheet, so the inline value stays Outlook's). The "dark" class stays on
  // after a switch to the light theme, so it is only a fallback.
  function sourceLight() {
    const h = document.documentElement, v = h.style.getPropertyValue('--white').trim();
    const m = /^#([0-9a-f]{6})$/i.exec(v);
    if (m) return rgbLum(parseInt(m[1], 16)) >= 128;
    return !h.classList.contains('dark');
  }
  // Outlook's own sheets, and how many rules they hold: a skin is rebuilt when that changes.
  function* sourceSheets() {
    for (const sh of document.styleSheets) {
      const own = sh.ownerNode && sh.ownerNode.id;
      if (own !== 'olkt-skin' && own !== 'olkt-style') yield sh;
    }
  }
  function sourceRuleCount() {
    let k = 0, n = 0;
    for (const sh of sourceSheets()) { k++; try { n += sh.cssRules.length; } catch {} }
    return `${k}:${n}`;
  }
  function skinCss(skin, srcLight) {
    // One block per source rule, in source order, so the cascade between them is kept.
    const out = [];
    const take = (sel, st, wrap) => {
      const list = [];
      for (const p of st) {
        if (!p.startsWith('--') || p.startsWith('--olkt') || p === '--customColor') continue;
        const n = skinValue(st.getPropertyValue(p), skin, srcLight);
        if (n) list.push(`${p}:${n} !important`);
      }
      if (list.length) out.push(wrap.reduceRight((css, w) => `${w}{${css}}`, `${sel}{${list.join(';')}}`));
    };
    const walk = (rules, wrap) => {
      for (const r of rules) {
        if (r.style && r.selectorText) { if (r.style.length && !r.selectorText.includes('olkt')) take(r.selectorText, r.style, wrap); }
        else if (r.cssRules) {
          // Media, supports and container blocks keep their condition; layers keep their name.
          const head = r.conditionText != null ? `@${r.constructor === CSSMediaRule ? 'media' : r.constructor === CSSSupportsRule ? 'supports' : 'container'} ${r.conditionText}`
            : r.name != null && typeof CSSLayerBlockRule !== 'undefined' && r instanceof CSSLayerBlockRule ? `@layer ${r.name}` : null;
          walk(r.cssRules, head ? [...wrap, head] : wrap);
        }
      }
    };
    for (const sh of sourceSheets()) { try { walk(sh.cssRules, []); } catch {} }
    // Outlook's inline values on html come last and match more strongly, as inline values do.
    // Where nothing is drawn (the app bar down the left side), Outlook shows its window behind
    // the page; a skin paints it, as the Office mod draws the frame solid instead of Mica.
    const back = skinRemap(srcLight ? 250 : 10, srcLight ? 250 : 10, srcLight ? 250 : 10, skin, srcLight);
    const before = out.length;
    take(':root:root', document.documentElement.style, []);
    const bg = `background-color:${hex6(back)} !important`;
    if (out.length > before) out[out.length - 1] = out[out.length - 1].replace(/}$/, `;${bg}}`);
    else out.push(`:root:root{${bg}}`);
    // Screen only: printing keeps Outlook's own colors.
    return `@media screen{\n${out.join('\n')}\n}`;
  }
  // A cheap fingerprint of Outlook's inline values, so a changed color (not just a changed
  // count) rebuilds the skin.
  function inlineHash() {
    const t = document.documentElement.style.cssText;
    let h = 2166136261;
    for (let i = 0; i < t.length; i++) h = Math.imul(h ^ t.charCodeAt(i), 16777619);
    return h >>> 0;
  }

  // The skin in use: the one picked on the Skins tab, unless the "skin" setting has changed since
  // that pick (then the setting's). '' is Outlook's own colors.
  // The skin that would be in use under a given "skin" setting, without touching the saved pick.
  function skinUnder(setting) {
    let saved = null;
    try { saved = JSON.parse(store.getItem(SKIN_KEY) || 'null'); } catch {}
    if (saved && typeof saved === 'object' && saved.setting === setting && (saved.id === '' || skinById(saved.id))) return saved.id;
    return skinById(setting) ? setting : '';
  }
  function chosenSkin() {
    let saved = null;
    try { saved = JSON.parse(store.getItem(SKIN_KEY) || 'null'); } catch {}
    const setting = cfg.skin;
    if (saved && typeof saved === 'object' && saved.setting === setting && (saved.id === '' || skinById(saved.id))) return saved.id;
    // A changed setting replaces the pick for good, so setting it back does not bring the pick back.
    if (saved) { try { store.removeItem(SKIN_KEY); } catch {} }
    return skinById(setting) ? setting : '';
  }
  // The other version of a skin, for Outlook's other mode: each color keeps its hue and has its
  // lightness flipped, with the text colors held where they still read on the new background;
  // the accent is lifted (or deepened) where it would not read. Outlook's own Light or Dark
  // setting picks the version, so the remap never has to invert lightness.
  function flipColor(c, f) {
    const [h, l, s] = rgbToHls(((c >> 16) & 255) / 255, ((c >> 8) & 255) / 255, (c & 255) / 255);
    const [nl, ns] = f(l, s);
    const [r, g, b] = hlsToRgb(h, nl, ns);
    return (pyRound(r * 255) << 16) | (pyRound(g * 255) << 8) | pyRound(b * 255);
  }
  const skinIsLight = skin => rgbLum(skin.ramp[0]) > rgbLum(skin.ramp[7]);
  // Outlook draws hover, pressed and drag-over shades a step or two from its background, so a
  // skin whose first steps sit close together (Phosphor's near-blacks, or any skin flipped, or
  // the Office-built ramps whose first steps are chrome colors in any order) hides them. Steps 1
  // to 4 are kept in order away from step 0, at least Outlook's own gap apart in a light version
  // and 75% of it in a dark one (so near-black skins keep their black); hue and saturation stay.
  function skinSteps(ramp, light) {
    const hls = ramp.map(c => rgbToHls(((c >> 16) & 255) / 255, ((c >> 8) & 255) / 255, (c & 255) / 255));
    const dir = light ? -1 : 1, k = light ? 1 : 0.75;
    const out = ramp.slice();
    let prev = hls[0][1];
    const maxChroma = Math.max(...hls.slice(0, 5).map(([, hl, hs]) => hs * (1 - Math.abs(2 * hl - 1))));
    for (let i = 1; i <= 4; i++) {
      const floor = k * (SKIN_SRC[i] - SKIN_SRC[i - 1]) / 255;
      const l = Math.min(1, Math.max(0, dir > 0 ? Math.max(hls[i][1], prev + floor) : Math.min(hls[i][1], prev - floor)));
      // A moved step keeps its saturation, but is no more colorful (chroma) than the skin's most
      // colorful surface step: a tinted near-white or near-black has saturation near 1, which at
      // a middle lightness would become a strong color the skin never had (Graph Paper's olive).
      if (l !== hls[i][1]) out[i] = flipColor(ramp[i], (_, sat) => {
        const room = 1 - Math.abs(2 * l - 1);
        return [l, room > 0 ? Math.min(sat, maxChroma / room) : 0];
      });
      prev = l;
    }
    return out;
  }
  // The version of a skin shown in Outlook's current mode: the skin itself when its lightness
  // matches, otherwise its flip. light is set on each, and the remap reads it from there.
  const skinVersions = new Map();
  function skinVersion(skin, light) {
    if (!skin) return skin;
    const id = `${skin.id}|${light}`;
    let v = skinVersions.get(id);
    if (v) return v;
    if (skinIsLight(skin) === light) v = { ...skin, ramp: skinSteps(skin.ramp, light), light };
    else if (skin.alt) v = { ...skin, ramp: skinSteps(skin.alt.ramp, light), accent: skin.alt.accent, light };
    else {
      const toDark = !light;
      const ramp = skin.ramp.map((c, i) => flipColor(c, (l, s) => {
        let n = 1 - l;
        if (toDark) n = i >= 6 ? Math.max(n, 0.85) : i === 5 ? Math.max(n, 0.65) : n;
        else n = i >= 6 ? Math.min(n, 0.22) : i === 5 ? Math.min(n, 0.4) : n;
        return [n, i >= 5 ? Math.min(s, 0.7) : s];
      }));
      const accent = flipColor(skin.accent, (l, s) => toDark ? (l < 0.55 ? [0.62, Math.min(1, s + 0.1)] : [l, s]) : (l > 0.5 ? [0.38, s] : [l, s]));
      v = { ...skin, ramp: skinSteps(ramp, light), accent, light };
    }
    skinVersions.set(id, v);
    return v;
  }
  let skinStyle = null, skinSig = '', skinShown = '';
  function applySkin(force) {
    const base = skinById(chosenSkin());
    // Rebuilt only when something it reads changed: the skin, Outlook's theme, or its sheets.
    const srcLight = sourceLight();
    const skin = skinVersion(base, srcLight);
    const sig = skin ? `${skin.id}|${srcLight}|${sourceRuleCount()}|${inlineHash()}` : '';
    if (!force && sig === skinSig && (!skin || (skinStyle && skinStyle.isConnected))) return;
    skinSig = sig;
    if (!skin) { if (skinStyle) skinStyle.remove(); skinStyle = null; }
    else {
      if (!skinStyle || !skinStyle.isConnected) {
        skinStyle = document.createElement('style');
        skinStyle.id = 'olkt-skin';
        document.head.appendChild(skinStyle);
      }
      skinStyle.textContent = skinCss(skin, srcLight);
    }
    // Our own panes read their background from Outlook's at draw time: draw them again.
    // Also on a mode switch with no skin: the gallery's chips show the version for the mode.
    if (`${skin ? skin.id : ''}|${srcLight}` !== skinShown) {
      skinShown = `${skin ? skin.id : ''}|${srcLight}`;
      try { if (agenda) renderAgenda(); } catch {}
      try { renderOther(); } catch {}
      if (skinBar) fillSkinBar();
    }
  }
  function pickSkin(id) {
    store.setItem(SKIN_KEY, JSON.stringify({ id, setting: cfg.skin }));
    applySkin(true);
  }

  // The Skins tab: a ribbon tab beside Outlook's own, drawn as a copy of one of them, with a
  // gallery in place of the ribbon's commands while it is open (as the Skins tab in Word).
  let skinTab = null, skinBar = null, skinPanel = null, skinTabs = null, skinSel = null;
  const ribbonTabs = () => [...document.querySelectorAll('[role="tablist"]')].find(t => t.querySelector('[role="tab"].pivot-header-root'));
  function ensureSkinTab() {
    const list = ribbonTabs();
    if (!list) return;
    if (skinTab && skinTab.isConnected && skinTab.parentElement === list) return;
    closeSkinBar();
    if (skinTab) skinTab.remove();
    const tabs = [...list.querySelectorAll('[role="tab"]')];
    const plain = tabs.find(t => t.getAttribute('aria-selected') !== 'true');
    if (!plain) return;
    skinTab = plain.cloneNode(true);
    for (const a of ['id', 'value', 'aria-controls', 'data-unique-id', 'data-tabster', 'controlgroups', 'scalingsteps', 'keytipprops', 'styles', 'initialscalingsteps']) skinTab.removeAttribute(a);
    skinTab.classList.add('olkt-skintab');
    skinTab.setAttribute('aria-selected', 'false');
    skinTab.dataset.olktPlain = skinTab.className;
    // A tab's label is drawn twice (the second, bold and hidden, holds the width).
    const walker = document.createTreeWalker(skinTab, NodeFilter.SHOW_TEXT);
    for (let n; (n = walker.nextNode());) if (n.nodeValue.trim()) n.nodeValue = 'Skins';
    skinTab.addEventListener('click', ev => { ev.preventDefault(); ev.stopPropagation(); skinBar ? closeSkinBar() : openSkinBar(); }, true);
    list.appendChild(skinTab);
    if (skinTabs && skinTabs !== list) skinTabs.removeEventListener('click', onRibbonTabClick, true);
    skinTabs = list;
    list.addEventListener('click', onRibbonTabClick, true);
  }
  function onRibbonTabClick(ev) {
    const t = ev.target.closest('[role="tab"]');
    if (t && t !== skinTab && skinBar) closeSkinBar();
  }
  function openSkinBar() {
    const list = skinTabs, sel = list && list.querySelector('[role="tab"][aria-selected="true"]:not(.olkt-skintab)');
    if (!sel) return;
    const panelId = sel && sel.getAttribute('aria-controls');
    skinPanel = panelId && document.getElementById(panelId);
    if (!skinPanel) return;
    // Outlook's selected tab is drawn as a plain one and ours as selected, by swapping classes.
    skinSel = sel;
    sel.dataset.olktSel = sel.className;
    sel.className = skinTab.dataset.olktPlain.replace(/(^| )olkt-skintab(?= |$)/, '').trim();
    sel.setAttribute('aria-selected', 'false');
    skinTab.className = sel.dataset.olktSel + ' olkt-skintab';
    skinTab.setAttribute('aria-selected', 'true');
    skinPanel.setAttribute('data-olkt-skins-open', '');
    skinBar = document.createElement('div');
    skinBar.className = 'olkt-skinbar';
    skinBar.setAttribute('role', 'toolbar');
    skinBar.setAttribute('aria-label', 'Skins');
    skinPanel.prepend(skinBar);
    fillSkinBar();
  }
  function closeSkinBar() {
    if (skinBar) skinBar.remove();
    skinBar = null;
    if (skinPanel) skinPanel.removeAttribute('data-olkt-skins-open');
    if (skinSel && skinSel.dataset.olktSel != null) { skinSel.className = skinSel.dataset.olktSel; skinSel.setAttribute('aria-selected', 'true'); delete skinSel.dataset.olktSel; }
    skinSel = null;
    if (skinTab) { skinTab.className = skinTab.dataset.olktPlain; skinTab.setAttribute('aria-selected', 'false'); }
  }
  function skinChip(skin) {
    const b = document.createElement('button');
    b.type = 'button';
    b.className = 'olkt-skinchip';
    const cur = skinById(chosenSkin());
    if ((skin ? skin.id : '') === (cur ? cur.id : '')) b.setAttribute('aria-pressed', 'true');
    b.title = skin ? skin.name : 'No skin (Outlook\'s own colors)';
    b.setAttribute('aria-label', b.title);
    if (skin) {
      const v = skinVersion(skin, sourceLight()), r = v.ramp;
      b.style.setProperty('--sk-bg', hex6(r[1]));
      b.style.setProperty('--sk-top', hex6(r[0]));
      b.style.setProperty('--sk-ac', hex6(v.accent));
      b.style.setProperty('--sk-tx', hex6(r[6]));
    } else b.classList.add('olkt-skinnone');
    // Outlook enforces Trusted Types, so no innerHTML.
    for (const t of ['i', 'b', 'u']) b.appendChild(document.createElement(t));
    b.addEventListener('click', () => { pickSkin(skin ? skin.id : ''); fillSkinBar(); });
    return b;
  }
  function fillSkinBar() {
    if (!skinBar) return;
    // The button that had focus has it again after the redraw, for the keyboard's sake.
    const focused = [...skinBar.querySelectorAll('button')].indexOf(document.activeElement);
    skinBar.replaceChildren();
    const group = (label, chips) => {
      const g = document.createElement('div');
      g.className = 'olkt-skingroup';
      const row = document.createElement('div');
      row.className = 'olkt-skinrow';
      chips.forEach(c => row.appendChild(c));
      const lb = document.createElement('span');
      lb.className = 'olkt-skinlabel';
      lb.textContent = label;
      g.append(row, lb);
      skinBar.appendChild(g);
    };
    group('Default', [skinChip(null)]);
    SKIN_FAMILIES.forEach((f, i) => group(f, SKINS.filter(s => s.family === i).map(skinChip)));
    syncBtn = office.found ? syncButton() : null;
    if (syncBtn) group('Sync', [syncBtn]);
    const again = focused >= 0 && skinBar.querySelectorAll('button')[focused];
    if (again) again.focus();
  }

  // Sync with Office: one switch shared with Skins for Office, shown only where that mod is
  // installed (the mod reads its choices file). Turning it on while the two show different
  // skins asks which one both should use; Office's side asks the same from its own tab.
  let syncBtn = null, syncDialog = null, syncNamed = null;
  const skinLabel = id => { const s = skinById(id); return s ? s.name : 'no skin'; };
  function syncButton() {
    const b = el('button', 'olkt-syncbtn');
    b.type = 'button';
    // Icon only, as Outlook's ribbon draws a small button: with its words the Sync group made
    // the strip 95px wider than a 1516px window. The name lives in the label and tooltip.
    b.title = 'Sync with Office: use the same skin in Outlook and in Word, Excel and PowerPoint';
    b.setAttribute('aria-label', 'Sync with Office');
    b.setAttribute('aria-pressed', String(office.sync));
    const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
    svg.setAttribute('viewBox', '0 0 16 16');
    svg.setAttribute('aria-hidden', 'true');
    const p = document.createElementNS('http://www.w3.org/2000/svg', 'path');
    // Two arrows chasing each other, the agenda's repeating-event loop.
    p.setAttribute('d', 'M4 6.5a4 4 0 0 1 6.9-2.2M12 9.5a4 4 0 0 1-6.9 2.2M10.4 4.3h2.2V2.1M5.6 11.7H3.4v2.2');
    svg.appendChild(p);
    b.append(svg);
    b.addEventListener('click', () => {
      if (office.sync) { setOfficeSync('off'); return; }
      const mine = chosenSkin(), theirs = skinById(office.skin) ? office.skin : '';
      // Already the same: Office's pick is left exactly as it is.
      if (mine === theirs) setOfficeSync('on-office');
      else openSyncDialog(mine, theirs);
    });
    return b;
  }
  function setOfficeSync(value) {
    // Nothing changes on screen when the message cannot be sent.
    if (!store.officeSync(value)) return;
    office = { ...office, sync: value !== 'off' };
    if (syncBtn) syncBtn.setAttribute('aria-pressed', String(office.sync));
  }
  // A modal dialog drawn as Outlook's own are, with Outlook's colors (so it follows light and
  // dark and the skin). Esc and Cancel change nothing; Tab stays inside; focus goes back to
  // the button.
  function openSyncDialog(mine, theirs) {
    closeSyncDialog();
    syncNamed = { mine, theirs };
    const back = el('div', 'olkt-syncback');
    const dlg = el('div', 'olkt-syncdlg');
    dlg.setAttribute('role', 'dialog');
    dlg.setAttribute('aria-modal', 'true');
    dlg.setAttribute('aria-labelledby', 'olkt-sync-title');
    dlg.setAttribute('aria-describedby', 'olkt-sync-body');
    const title = el('h2', 'olkt-synctitle', 'Sync skins with Office?');
    title.id = 'olkt-sync-title';
    const body = el('p', 'olkt-syncbody', 'Outlook and Office use different skins. Which one should both use?');
    body.id = 'olkt-sync-body';
    const choice = (main, note, value) => {
      const b = el('button', 'olkt-synccl');
      b.type = 'button';
      b.append(el('b', null, main), el('span', null, note));
      b.addEventListener('click', () => { closeSyncDialog(); setOfficeSync(value); });
      return b;
    };
    const useMine = choice(`Use Outlook's skin (${skinLabel(mine)})`,
      mine ? `Word, Excel and PowerPoint switch to ${skinLabel(mine)}.` : 'Word, Excel and PowerPoint go back to their own colors.', 'on-outlook');
    const useTheirs = choice(`Use Office's skin (${skinLabel(theirs)})`,
      theirs ? `Outlook switches to ${skinLabel(theirs)}.` : 'Outlook goes back to its own colors.', 'on-office');
    const cancel = el('button', 'olkt-synccancel', 'Cancel');
    cancel.type = 'button';
    cancel.addEventListener('click', () => closeSyncDialog());
    const foot = el('div', 'olkt-syncfoot');
    foot.append(cancel);
    dlg.append(title, body, useMine, useTheirs, foot);
    back.append(dlg);
    // A press beside the dialog does nothing, and leaves the focus where it is.
    back.addEventListener('pointerdown', ev => { if (ev.target === back) ev.preventDefault(); });
    document.body.appendChild(back);
    syncDialog = back;
    window.addEventListener('keydown', onSyncKey, true);
    useMine.focus();
  }
  // Ahead of Outlook's own handlers, so none of its shortcuts runs behind the dialog.
  function onSyncKey(ev) {
    if (!syncDialog) return;
    ev.stopPropagation();
    if (ev.key === 'Escape') { ev.preventDefault(); closeSyncDialog(); return; }
    if (ev.key !== 'Tab') return;
    ev.preventDefault();
    const items = [...syncDialog.querySelectorAll('button')], at = items.indexOf(document.activeElement);
    const next = at < 0 ? (ev.shiftKey ? items.length - 1 : 0) : (at + (ev.shiftKey ? items.length - 1 : 1)) % items.length;
    items[next].focus();
  }
  // An answer that changed either skin the open dialog names closes it with nothing changed,
  // so a choice never applies a skin other than the one it names.
  function checkSyncDialog() {
    if (!syncDialog || !syncNamed) return;
    const theirs = skinById(office.skin) ? office.skin : '';
    if (theirs !== syncNamed.theirs || chosenSkin() !== syncNamed.mine) closeSyncDialog();
  }
  function closeSyncDialog() {
    if (!syncDialog) return;
    syncDialog.remove();
    syncDialog = null;
    window.removeEventListener('keydown', onSyncKey, true);
    if (syncBtn && syncBtn.isConnected) syncBtn.focus();
  }
  function skinBarCss() {
    return [
      `[data-olkt-skins-open]>:not(.olkt-skinbar){visibility:hidden}`,
      `[data-olkt-skins-open]{position:relative}`,
      `.olkt-skinbar{position:absolute;inset:0;z-index:2;display:flex;align-items:stretch;gap:0;padding:4px 8px 2px;background:transparent;overflow-x:auto;overflow-y:hidden}`,
      // When the window is too narrow for every chip the strip scrolls. Its scrollbar is drawn
      // like the folder tree's (Outlook's own look): thin, no arrows, a rounded thumb in the
      // theme's stroke color, shown while the pointer is over the strip. Without these rules
      // WebView2 draws its default light scrollbar, whatever the theme.
      `.olkt-skinbar::-webkit-scrollbar{height:8px}`,
      `.olkt-skinbar::-webkit-scrollbar-button{display:none;width:0}`,
      `.olkt-skinbar::-webkit-scrollbar-track{background:transparent}`,
      `.olkt-skinbar::-webkit-scrollbar-thumb{background-color:transparent;border:2px solid transparent;border-radius:4px;background-clip:padding-box}`,
      `.olkt-skinbar:hover::-webkit-scrollbar-thumb{background-color:var(--colorNeutralStroke1,#666)}`,
      `.olkt-skinbar::-webkit-scrollbar-thumb:hover{background-color:var(--colorNeutralStroke1Hover,#888)}`,
      `.olkt-skingroup{display:flex;flex-direction:column;align-items:center;justify-content:space-between;padding:0 6px;border-right:1px solid var(--colorNeutralStroke2,#3a3a3a)}`,
      `.olkt-skingroup:last-child{border-right:0}`,
      `.olkt-skinrow{display:flex;gap:5px;align-items:center;flex:1}`,
      `.olkt-skinlabel{font-size:var(--fontSizeBase100,10px);color:var(--colorNeutralForeground3,#adadad);padding-bottom:1px}`,
      `.olkt-skinchip{position:relative;width:52px;height:40px;padding:0;border-radius:var(--borderRadiusMedium,4px);border:1px solid var(--colorNeutralStroke1,#666);background:var(--sk-bg);overflow:hidden;cursor:pointer}`,
      `.olkt-skinchip:hover{outline:2px solid var(--colorNeutralStroke1Hover,#888);outline-offset:1px}`,
      `.olkt-skinchip[aria-pressed="true"]{outline:2px solid var(--colorBrandStroke1,var(--colorBrandBackground));outline-offset:1px}`,
      `.olkt-skinchip i{position:absolute;left:0;right:0;bottom:0;height:9px;background:var(--sk-top)}`,
      `.olkt-skinchip b{position:absolute;left:6px;top:6px;width:24px;height:5px;border-radius:2px;background:var(--sk-ac)}`,
      `.olkt-skinchip u{position:absolute;left:6px;top:15px;width:34px;height:4px;border-radius:2px;background:var(--sk-tx);opacity:.75}`,
      `.olkt-skinnone{background:linear-gradient(135deg,var(--colorNeutralBackground1,#292929) 50%,var(--colorNeutralBackground3,#141414) 50%)}`,
      `.olkt-skinnone::after{content:'';position:absolute;left:50%;top:-6px;bottom:-6px;width:2px;background:var(--colorPaletteRedForeground1,#e37d80);transform:rotate(45deg)}`,
      // Sync with Office, pressed as Outlook's ribbon shows a toggle that is on.
      `.olkt-syncbtn{display:flex;align-items:center;justify-content:center;width:32px;height:32px;padding:0;box-sizing:border-box;border:1px solid transparent;border-radius:var(--borderRadiusMedium,4px);background:transparent;color:var(--colorNeutralForeground1,#e6e6e6);cursor:pointer}`,
      `.olkt-syncbtn:hover{background:var(--colorSubtleBackgroundHover,rgba(128,128,128,.15))}`,
      `.olkt-syncbtn[aria-pressed="true"]{background:var(--colorBrandBackground2,rgba(71,158,245,.15));border-color:var(--colorBrandStroke2,#479ef5)}`,
      `.olkt-syncbtn[aria-pressed="true"]:hover{background:var(--colorBrandBackground2Hover,rgba(71,158,245,.22))}`,
      `.olkt-syncbtn svg{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:1.2;stroke-linecap:round;stroke-linejoin:round}`,
      `.olkt-syncbtn:focus-visible,.olkt-synccl:focus-visible,.olkt-synccancel:focus-visible{outline:2px solid var(--colorStrokeFocus2,#fff);outline-offset:1px}`,
      // Its dialog, as Outlook's own: a rounded surface over a dimmed window.
      `.olkt-syncback{position:fixed;inset:0;z-index:100002;display:flex;align-items:center;justify-content:center;background:var(--colorBackgroundOverlay,rgba(0,0,0,.4))}`,
      `.olkt-syncdlg{box-sizing:border-box;width:min(480px,calc(100vw - 32px));max-height:calc(100vh - 48px);overflow:auto;padding:24px;display:flex;flex-direction:column;gap:8px;background:var(--colorNeutralBackground1,#292929);color:var(--colorNeutralForeground1,#e6e6e6);border:1px solid var(--colorTransparentStroke,transparent);border-radius:var(--borderRadiusXLarge,8px);box-shadow:var(--shadow64,0 32px 64px rgba(0,0,0,.24),0 0 8px rgba(0,0,0,.2));font-family:var(--fontFamilyBase,inherit);font-size:var(--fontSizeBase300,14px);line-height:var(--lineHeightBase300,20px)}`,
      `.olkt-synctitle{margin:0 0 4px;font-size:var(--fontSizeBase500,20px);line-height:var(--lineHeightBase500,28px);font-weight:var(--fontWeightSemibold,600)}`,
      `.olkt-syncbody{margin:0 0 8px}`,
      `.olkt-synccl{display:flex;flex-direction:column;align-items:flex-start;gap:2px;width:100%;box-sizing:border-box;padding:10px 12px;text-align:left;font:inherit;color:inherit;background:var(--colorNeutralBackground1,#292929);border:1px solid var(--colorNeutralStroke1,#666);border-radius:var(--borderRadiusMedium,4px);cursor:pointer}`,
      `.olkt-synccl:hover{background:var(--colorNeutralBackground1Hover,#3d3d3d);border-color:var(--colorNeutralStroke1Hover,#757575)}`,
      `.olkt-synccl b{font-weight:var(--fontWeightSemibold,600)}`,
      `.olkt-synccl span{font-size:var(--fontSizeBase200,12px);line-height:var(--lineHeightBase200,16px);color:var(--colorNeutralForeground2,#d6d6d6)}`,
      `.olkt-syncfoot{display:flex;justify-content:flex-end;margin-top:16px}`,
      `.olkt-synccancel{min-width:96px;padding:5px 12px;font:inherit;font-weight:var(--fontWeightSemibold,600);color:inherit;background:var(--colorNeutralBackground1,#292929);border:1px solid var(--colorNeutralStroke1,#666);border-radius:var(--borderRadiusMedium,4px);cursor:pointer}`,
      `.olkt-synccancel:hover{background:var(--colorNeutralBackground1Hover,#3d3d3d)}`,
    ].join('\n');
  }
  function removeSkins() {
    closeSkinBar();
    closeSyncDialog();
    if (skinTabs) skinTabs.removeEventListener('click', onRibbonTabClick, true);
    if (skinTab) skinTab.remove();
    skinTab = null; skinTabs = null;
    if (skinStyle) skinStyle.remove();
    skinStyle = null; skinSig = '';
  }

  function ensure() {
    const navBlock = document.querySelector('[data-app-section="NavigationPane"]');
    const paneRegion = navBlock && navBlock.closest('[role="region"]');
    if (paneRegion && !paneRegion.hasAttribute('data-olkt-pane')) paneRegion.setAttribute('data-olkt-pane', '');
    for (const old of document.querySelectorAll('[data-olkt-pane]')) if (old !== paneRegion) old.removeAttribute('data-olkt-pane');
    ensureNavHidden();
    applySkin();
    ensureSkinTab();
    ensureSnooze();
    ensureCalendar();
    ensureReading();
    ensureAgendaData();
    ensureOther();
    ensureFolderColors();
    // Account trees are labelled whether or not there is a Favorites list.
    tagSharedRoots();
    // The agenda hides with a collapsed navigation pane; the tree is fitted again when
    // it comes back, not a minute later.
    const shown = !!(agendaEl && agendaEl.isConnected && agendaEl.offsetParent);
    if (shown !== agendaShown) { agendaShown = shown; layoutAgenda(); }
    const list = favoritesList();
    if (!list) return;
    if (!list.hasAttribute('data-olkt-favs')) list.setAttribute('data-olkt-favs', '');
    if (boundList !== list) {
      if (boundList) unbindList(boundList);
      boundList = list;
      list.addEventListener('contextmenu', onListContextMenu, true);
      list.addEventListener('drop', onListRelease, true);
      list.addEventListener('pointerup', onListRelease, true);
      list.addEventListener('pointerdown', onFavPress, true);
    }
    // The agenda's padding is measured from this list, which does not exist on the first
    // pass, so the first stylesheet is built from the fallbacks. Rebuild it once, as soon as
    // the real numbers differ; buildCss records them, so this settles in one pass. Only when
    // the agenda is on: nothing else uses the insets, and measuring here forces a layout on
    // every mutation batch.
    if (cfg.agenda) {
      const inset = agendaInsets();
      if (!lastInset || inset.left !== lastInset.left || inset.right !== lastInset.right) { render(); return; }
    }
    ensureCompose(list);
    if (adoptNewFavorites(list)) { save(); return; }
    // Favorites added or renamed by Outlook change what the pattern groups hold.
    const names = favoriteNames().join('|');
    if (names !== lastNames) { lastNames = names; render(); return; }
    ensureHeaders(list);
    ensureAccountsHeader();
    ensureAccountDrag();
    ensureResize();
    if (agenda && (!agendaEl || !agendaEl.isConnected)) renderAgenda();
  }

  function render() {
    if (!current()) { observer.disconnect(); return; }
    document.documentElement.style.setProperty('--olkt-pane-w', paneWidth + 'px');
    if (!style || !style.isConnected) {
      style = document.createElement('style');
      style.id = 'olkt-style';
      document.head.appendChild(style);
    }
    style.textContent = buildCss();
    ensure();
  }

  // Typing in a message body and our own redraws (agenda, Other card, menus) cannot
  // change anything ensure() looks at, so those batches are skipped.
  const EDITING = '[contenteditable]:not([contenteditable="false"])';
  const ignorable = r => {
    const t = r.target.nodeType === 1 ? r.target : r.target.parentElement;
    return !!t && !!t.closest(`${EDITING}, ${OURS}`);
  };

  let pending = false;
  const observer = new MutationObserver(records => {
    if (!current()) { observer.disconnect(); return; }
    if (pending || records.every(ignorable)) return;
    pending = true;
    requestAnimationFrame(() => {
      pending = false;
      // First time the tree appears: rebuild the CSS with Outlook's real label size.
      if (!fs && document.querySelector('[role="treeitem"] > span')) render(); else ensure();
    });
  });

  // A resize can leave Outlook's own list rebuilt with nothing of ours in it, and the
  // mutations that did it are the kind we skip, so the pane is rebuilt here instead.
  let resizeTimer = 0;
  const onResize = () => {
    clearTimeout(resizeTimer);
    // The tree's height is set from the agenda's top edge, so it is worked out again too.
    resizeTimer = setTimeout(() => { if (current()) { render(); layoutAgenda(); } }, 250);
  };
  const onDocPointer = ev => { if (!ev.target.closest('.olkt-menu, .olkt-rename')) closeMenus(); };
  const onDocKey = ev => { if (ev.key === 'Escape') { closeMenus(); if (skinBar) closeSkinBar(); } };

  function start() {
    // A copy replaced before the page finished loading never starts.
    if (!current()) return;
    render();
    listen();
    themeTimer = setInterval(onThemeTick, 2000);
  }
  // Adding a listener twice is a no-op, so this runs again from the theme timer: a window that
  // document.open() refilled (see the store's arm()) gets its listeners and observer back.
  let observedBody = null;
  function listen() {
    if (document.body && document.body !== observedBody) {
      observedBody = document.body;
      observer.observe(document.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['title'] });
    }
    document.addEventListener('pointerdown', onDocPointer, true);
    document.addEventListener('pointerdown', onWellPress, true);
    document.addEventListener('keydown', onDocKey, true);
    document.addEventListener('keydown', onWellKey, true);
    document.addEventListener('contextmenu', onColorContextMenu, true);
    document.addEventListener('click', onFromPick, true);
    window.addEventListener('resize', onResize);
    window.addEventListener('beforeprint', onBeforePrint);
    window.addEventListener('afterprint', onAfterPrint);
  }

  window.__olkt = {
    // The saved state, for a window this one opened (see pullOpener).
    state() {
      if (!current()) return null;
      const { key, ...config } = S;
      return { values: store.snapshot(), config };
    },
    set(key, value) {
      if (!current() || !STORE_KEYS.includes(key)) return;
      if (value == null) store.removeItem(key); else store.setItem(key, String(value));
    },
    // A popped-out window's copy hands its From watch to this one (see onFromPick).
    watchFrom(vs, line) { if (current() && cfg.fromSwitch) watchFrom(vs, line); },
    // `full` is passed by the mod when it is being disabled or unloaded: on top of the
    // handover cleanup it puts fetch and XHR back, so nothing of ours is left running in
    // a window that stays open. A newer install calls it without `full` and re-wraps.
    remove(full) {
      observer.disconnect();
      window.__olktGen = gen + 1;
      document.removeEventListener('pointerdown', onDocPointer, true);
      document.removeEventListener('pointerdown', onWellPress, true);
      document.removeEventListener('keydown', onDocKey, true);
      document.removeEventListener('keydown', onWellKey, true);
      document.removeEventListener('contextmenu', onColorContextMenu, true);
      document.removeEventListener('click', onFromPick, true);
      unwatchFrom();
      navResize.disconnect();
      clearInterval(themeTimer);
      restoreFolderColors();
      window.removeEventListener('resize', onResize);
      clearTimeout(resizeTimer);
      window.removeEventListener('beforeprint', onBeforePrint);
      window.removeEventListener('afterprint', onAfterPrint);
      onAfterPrint();
      session.off(onSession);
      clearTimeout(sessionTimer);
      if (boundList) unbindList(boundList);
      if (acctListBound) acctListBound.removeEventListener('pointerdown', onAcctPress, true);
      clearInterval(agendaTimer);
      disarmSnooze();
      removeSkins();
      document.querySelectorAll(`${PANE} [role="tree"]`).forEach(n => {
        n.classList.remove('olkt-tree');
        n.style.paddingBottom = ''; n.style.scrollPaddingBottom = ''; n.style.removeProperty('--olkt-cover');
      });
      document.querySelectorAll(OURS).forEach(n => n.remove());
      document.querySelectorAll('[data-olkt-favs]').forEach(n => n.removeAttribute('data-olkt-favs'));
      for (const a of ['data-olkt-pane', 'data-olkt-nav-hidden', 'data-olkt-label', 'data-olkt-tz', 'data-olkt-short', 'data-olkt-off', 'data-olkt-time', 'data-olkt-chip', 'data-olkt-open', 'data-olkt-othertab', 'data-olkt-ov', 'data-olkt-sig', 'data-olkt-merges', 'data-olkt-marked', 'data-olkt-quoted', 'data-olkt-collapsed', 'data-olkt-acct', 'data-olkt-snz-hide'])document.querySelectorAll(`[${a}]`).forEach(n => n.removeAttribute(a));
      delete window.__olkt;
      store.stop();
      if (full) session.stop();
      return 'removed';
    },
  };

  // Anything read from the saved state at startup is read again once the mod answers,
  // and the panes are drawn a second time. Values an older version left in Outlook's
  // own storage move across here, where the answer is already in hand, so a migration
  // can never overwrite something newer.
  // The folds the code sets up at startup: every group's own `folded`, the accounts
  // header and the all-day row. A saved map holds only what has been toggled since,
  // so it goes on top of these rather than in place of them.
  function foldDefaults(target) {
    for (const { n } of groups()) if (!(n.id in target)) target[n.id] = !!n.folded;
    if (!(ACCOUNTS in target)) target[ACCOUNTS] = true;
    if (!(ALLDAY in target)) target[ALLDAY] = true;
    return target;
  }

  function applyState() {
    if (S.favoritesGroups) cfg.favorites = stored(FAVORITES_KEY, DEFAULT_FAVORITES);
    cfg.accounts = orderedAccounts(stored(ACCOUNT_ORDER_KEY, []));
    loadColors();
    // A value an older version left behind is deleted only once the mod has it: a
    // write it refuses, for being too large, must not take the last copy with it.
    for (const key of STORE_KEYS) {
      try {
        const old = localStorage.getItem(key);
        if (old == null) continue;
        if (store.getItem(key) === old) localStorage.removeItem(key);
        else if (store.getItem(key) == null) store.setItem(key, old);
      } catch {}
    }
    let saved = {};
    try { saved = JSON.parse(store.getItem(FOLD_KEY) || '{}') || {}; } catch {}
    folds = foldDefaults({ ...saved });
    if (S.resizablePane) paneWidth = (Number(store.getItem(WIDTH_KEY)) || 0) || Number(S.paneWidth) || 0;
    agendaHeight = Number(store.getItem(HEIGHT_KEY)) || 0;
    otherHeight = Number(store.getItem(OTHER_H_KEY)) || 0;
    otherSplit = store.getItem(OTHER_SPLIT_KEY) !== '0';
    try { otherFolds = JSON.parse(store.getItem(OTHER_FOLD_KEY) || '{}') || {}; } catch { otherFolds = {}; }
    if (!current() || !document.body) return 'state applied before start';
    render();
    applySkin(true);
    try { renderAgenda(); } catch {}
    try { renderOther(); } catch {}
    return 'state applied';
  }

  if (document.body) start(); else addEventListener('DOMContentLoaded', start, { once: true });
  return 'installed';
};
runPage(OLKT_CONFIG))olkt";

// ==== settings to OLKT_CONFIG ====

// A JSON string literal. U+2028 and U+2029 are escaped too: JSON allows them raw,
// older JavaScript string literals do not.
std::wstring JsonString(PCWSTR text) {
    std::wstring out = L"\"";
    for (const wchar_t* p = text; *p; ++p) {
        wchar_t c = *p;
        if (c == L'"' || c == L'\\') {
            out += L'\\';
            out += c;
        } else if (c < 0x20 || c == 0x2028 || c == 0x2029) {
            wchar_t buf[8];
            swprintf(buf, 8, L"\\u%04x", (unsigned)c);
            out += buf;
        } else {
            out += c;
        }
    }
    return out + L"\"";
}

std::wstring StringSetting(PCWSTR name, ...) {
    va_list args;
    va_start(args, name);
    wchar_t key[128];
    vswprintf(key, 128, name, args);
    va_end(args);
    PCWSTR value = Wh_GetStringSetting(key);
    std::wstring out = value;
    Wh_FreeStringSetting(value);
    return out;
}

void AddField(std::wstring& json, PCWSTR name, const std::wstring& value) {
    if (json.size() > 1) json += L",";
    json += JsonString(name) + L":" + value;
}

void AddBool(std::wstring& json, PCWSTR name) { AddField(json, name, Wh_GetIntSetting(name) ? L"true" : L"false"); }
void AddInt(std::wstring& json, PCWSTR name) { AddField(json, name, std::to_wstring(Wh_GetIntSetting(name))); }
void AddString(std::wstring& json, PCWSTR name) { AddField(json, name, JsonString(StringSetting(name).c_str())); }

// A list setting as a JSON array. `fields` empty: a list of strings; otherwise a
// list of objects with those fields. Entries whose first field is empty are skipped.
void AddList(std::wstring& json, PCWSTR name, std::initializer_list<PCWSTR> fields) {
    std::wstring arr = L"[";
    for (int i = 0; i < 100; ++i) {
        std::wstring item;
        if (fields.size() == 0) {
            std::wstring value = StringSetting(L"%s[%d]", name, i);
            if (value.empty()) continue;
            item = JsonString(value.c_str());
        } else {
            item = L"{";
            bool first = true;
            for (PCWSTR field : fields) {
                std::wstring value = StringSetting(L"%s[%d].%s", name, i, field);
                if (first && value.empty()) break;
                if (!first) item += L",";
                item += JsonString(field) + L":" + JsonString(value.c_str());
                first = false;
            }
            if (first) continue;
            item += L"}";
        }
        if (arr.size() > 1) arr += L",";
        arr += item;
    }
    AddField(json, name, arr + L"]");
}

// ==== the mod's own saved state ====

// Edits made inside Outlook (groups, renames, folds, account order, folder colors, pane and card
// sizes) are the mod's state, not Outlook's, so they live in Windhawk's storage and
// leave with the mod. The page asks for them over the WebView's message channel, again
// whenever its window is shown or focused or the pointer or a drag comes into it, and
// sends each change back the same way (see MessageReceived). Only the asking window is
// ever answered, on its own thread: nothing is pushed to other WebViews, which may be
// showing third-party pages.
constexpr PCWSTR kStoreKeys[] = {
    L"olkt-favorites", L"olkt-account-order", L"olkt-folds",        L"olkt-pane-width",
    L"olkt-agenda-height", L"olkt-other-height", L"olkt-other-split", L"olkt-other-folds",
    L"olkt-folder-colors", L"olkt-skin",
};
constexpr size_t kStoreMaxChars = 65536;  // read buffer, so a larger value an older version saved still loads
// The longest value written: Windhawk's portable storage (an INI file) accepts more but reads
// back only the length modulo 32,768.
constexpr size_t kStoreMaxWriteChars = 32767;

SRWLOCK g_storeLock = SRWLOCK_INIT;
std::map<std::wstring, std::wstring> g_store;

void LoadStore() {
    std::vector<wchar_t> buffer(kStoreMaxChars);
    AcquireSRWLockExclusive(&g_storeLock);
    g_store.clear();
    for (PCWSTR key : kStoreKeys) {
        buffer[0] = L'\0';
        if (Wh_GetStringValue(key, buffer.data(), buffer.size()) && buffer[0]) g_store[key] = buffer.data();
    }
    ReleaseSRWLockExclusive(&g_storeLock);
}

// The saved state as a JSON object, for the answer to a page that asks for it. The
// current settings ride along under "config", so an open window that started on older
// ones can start again on these, and Skins for Office's state under "office".
std::wstring StateJson(const std::wstring& config, const std::wstring& office) {
    std::wstring object = L"{\"config\":" + (config.empty() ? std::wstring(L"null") : config) + L",\"office\":" + office;
    AcquireSRWLockShared(&g_storeLock);
    for (const auto& [key, value] : g_store) {
        object += L"," + JsonString(key.c_str()) + L":" + JsonString(value.c_str());
    }
    ReleaseSRWLockShared(&g_storeLock);
    return object + L"}";
}

// A key made at load time and put in the page script, which no other page can read.
// Every message must carry it, so a page in another WebView, an add-in dialog for
// instance, cannot ask for the state or change it even though it shares the channel.
std::wstring g_key;

void MakeKey() {
    unsigned char bytes[16] = {};
    if (!BCRYPT_SUCCESS(BCryptGenRandom(nullptr, bytes, sizeof(bytes), BCRYPT_USE_SYSTEM_PREFERRED_RNG))) {
        // No randomness is a reason to carry no state, not a reason to accept anyone's.
        g_key.clear();
        return;
    }
    static constexpr wchar_t kHex[] = L"0123456789abcdef";
    g_key.clear();
    for (unsigned char b : bytes) {
        g_key += kHex[b >> 4];
        g_key += kHex[b & 0xF];
    }
}

SRWLOCK g_scriptLock = SRWLOCK_INIT;
std::wstring g_script;
std::wstring g_config; // the settings without the key, for state answers
std::wstring g_skinSetting; // the "skin" setting, for Sync with Office

// Wraps the page as `{ const OLKT_CONFIG = {...}; <page> }`. Windows created after a
// settings change get the new settings; open windows get them in their next state
// answer and start the page again on them.
void BuildScript() {
    std::wstring json = L"{";
    AddBool(json, L"favoritesGroups");
    AddList(json, L"hiddenFolders", {});
    AddList(json, L"composeButtons", {L"account", L"label", L"color"});
    AddList(json, L"accountLabels", {L"account", L"label"});
    AddString(json, L"primaryAccount");
    AddString(json, L"accountsHeading");
    AddBool(json, L"hideAccountTrees");
    AddBool(json, L"hideAddAccount");
    AddBool(json, L"resizablePane");
    AddInt(json, L"paneWidth");
    AddBool(json, L"agenda");
    AddInt(json, L"agendaDays");
    AddBool(json, L"monthHeatMap");
    AddBool(json, L"otherCard");
    AddBool(json, L"calendarRowPerAccount");
    AddInt(json, L"calendarPaneWidth");
    AddBool(json, L"compactTimeZones");
    AddBool(json, L"tileTimes");
    AddString(json, L"overlapLayout");
    AddInt(json, L"mergeAt");
    AddBool(json, L"oneLineRecipients");
    AddBool(json, L"blockedContentChip");
    AddString(json, L"readingWidth");
    AddBool(json, L"hideRibbonGroupLabels");
    AddBool(json, L"snoozeChoices");
    AddBool(json, L"fromSwitch");
    AddString(json, L"skin");
    AddBool(json, L"printCompactHeader");
    AddString(json, L"printFit");
    AddBool(json, L"printKeepChartsWhole");
    AddString(json, L"printQuotedReplies");
    // The key stays out of what is answered: an answer can land on a page that has just
    // navigated away from Outlook.
    std::wstring config = json + L"}";
    AddField(json, L"key", JsonString(g_key.c_str()));
    json += L"}";
    std::wstring script = L"{\nconst OLKT_CONFIG = " + json + L";\n" + kPageScript + L"\n}";
    std::wstring skin = StringSetting(L"skin");
    AcquireSRWLockExclusive(&g_scriptLock);
    g_script.swap(script);
    g_config.swap(config);
    g_skinSetting.swap(skin);
    ReleaseSRWLockExclusive(&g_scriptLock);
}

std::wstring CurrentConfig() {
    AcquireSRWLockShared(&g_scriptLock);
    std::wstring config = g_config;
    ReleaseSRWLockShared(&g_scriptLock);
    return config;
}

// ==== WebView2 hooks ====

void* Slot(IUnknown* obj, int index) {
    return (*reinterpret_cast<void***>(obj))[index];
}

// COM objects of ours that WebView2 still holds. Their code lives in this DLL, so
// Wh_ModUninit waits for them: a call into an unloaded mod would crash Outlook.
std::atomic<int> g_liveObjects{0};

using Invoke_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HRESULT, IUnknown*);
HRESULT Forward(IUnknown* handler, HRESULT hr, IUnknown* result) {
    return reinterpret_cast<Invoke_t>(Slot(handler, kHandler_Invoke))(handler, hr, result);
}

// Set while the mod is being taken out: no new window is touched from here on.
std::atomic<bool> g_unloading{false};

// EventRegistrationToken from eventtoken.h: one INT64, so an add/remove pair can be
// called through the vtable without pulling in the WinRT headers.
struct EventToken {
    INT64 value;
};

// ==== state the page sends back ====

// The hosts Outlook itself serves, the same list the page script checks. The host comes
// from the URL parser, so it carries no user name, port or brackets, and an IDN host is
// already punycode; only a trailing dot and case are left to deal with.
bool OutlookHost(std::wstring_view host) {
    // The same eight the page script's own regex accepts; the two lists have to agree,
    // or the script runs on a host whose writes are then thrown away here.
    static constexpr std::wstring_view kHosts[] = {
        L"outlook.office.com",        L"outlook.office365.com",     L"outlook.live.com",
        L"outlook-sdf.office.com",    L"outlook-sdf.office365.com", L"outlook-sdf.live.com",
        L"outlook.cloud.microsoft",   L"outlook-sdf.cloud.microsoft",
    };
    if (!host.empty() && host.back() == L'.') host.remove_suffix(1);
    std::wstring lowered(host);
    for (wchar_t& c : lowered) c = (c >= L'A' && c <= L'Z') ? (wchar_t)(c - L'A' + L'a') : c;
    for (std::wstring_view known : kHosts) {
        if (lowered == known) return true;
        // A label boundary, so outlook.office.com.example.net is not a match.
        if (lowered.size() > known.size() + 1 && lowered.ends_with(known) &&
            lowered[lowered.size() - known.size() - 1] == L'.') {
            return true;
        }
    }
    return false;
}

// The document that sent the message, as the browser recorded it, not as the page says.
// Anything that is not https on one of Outlook's own hosts is refused, about:blank,
// data: and srcdoc documents included.
bool FromOutlook(PCWSTR url) {
    if (!url || !*url) return false;
    IUri* uri = nullptr;
    if (FAILED(CreateUri(url, Uri_CREATE_CANONICALIZE, 0, &uri)) || !uri) return false;
    BSTR scheme = nullptr;
    BSTR host = nullptr;
    // The scheme by name rather than by enum value: one less number to get wrong.
    bool https = SUCCEEDED(uri->GetSchemeName(&scheme)) && scheme &&
                 CompareStringOrdinal(scheme, -1, L"https", -1, TRUE) == CSTR_EQUAL;
    bool ok = https && SUCCEEDED(uri->GetHost(&host)) && host && OutlookHost(host);
    if (scheme) SysFreeString(scheme);
    if (host) SysFreeString(host);
    uri->Release();
    return ok;
}

// Puts one value in the store, or takes it out when the value is empty. The caller has
// checked the key and the size.
void PutValue(const std::wstring& key, const std::wstring& value) {
    AcquireSRWLockExclusive(&g_storeLock);
    if (value.empty()) {
        g_store.erase(key);
        Wh_DeleteValue(key.c_str());
    } else {
        g_store[key] = value;
        Wh_SetStringValue(key.c_str(), value.c_str());
    }
    ReleaseSRWLockExclusive(&g_storeLock);
}

// ==== Sync with Office ====

// Skins for Office keeps its picks in choices-<SID>.ini in its own storage folder, beside
// this mod's. That file's [Choices] SyncOutlook=1 is the one switch both mods show. While
// it is on, a skin picked on Outlook's Skins tab becomes Office's shared pick (and open
// Word, Excel and PowerPoint windows are told to read it), and Office's shared pick becomes
// Outlook's the next time a window asks for the state. [Outlook] Present and Skin tell
// Office that Outlook is here and what it shows. The file and its folder are never
// created here: without Skins for Office, none of this does anything.
// The skin ids, in step with the page's SKINS table and Skins for Office's kSkins: a skin added to
// one list goes into all three.
constexpr std::wstring_view kSkinIds[] = {
    L"ae",           L"blue",          L"classic",      L"orchid",   L"frost",   L"paper",
    L"ink",          L"vintageblue",   L"vintagesilver", L"vintageblack", L"phosphor", L"neon",
    L"starship",     L"hazard",        L"orc",          L"terran",   L"eggplant", L"noir",
};
const std::wstring kSkinKey = L"olkt-skin";
constexpr wchar_t kOfficeWindowClass[] = L"OfficeSkinsChoices";
constexpr UINT kOfficeReread = WM_APP + 1;

bool KnownSkin(std::wstring_view id) {
    for (std::wstring_view known : kSkinIds) {
        if (id == known) return true;
    }
    return false;
}

std::wstring g_officeFiles[2];  // where Skins for Office's choices file can be, set at start

std::wstring UserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return {};
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::vector<BYTE> buffer(size ? size : 1);
    std::wstring sid;
    LPWSTR text = nullptr;
    if (size && GetTokenInformation(token, TokenUser, buffer.data(), size, &size) &&
        ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid, &text)) {
        sid = text;
        LocalFree(text);
    }
    CloseHandle(token);
    return sid;
}

// `storage` is this mod's own storage folder; Skins for Office's sits beside it, under
// its plain id or, for a local build, its local@ one.
void FindOfficeFiles(std::wstring storage) {
    std::wstring sid = UserSid();
    while (!storage.empty() && (storage.back() == L'\\' || storage.back() == L'/')) storage.pop_back();
    size_t slash = storage.find_last_of(L"\\/");
    if (sid.empty() || slash == std::wstring::npos) return;
    std::wstring parent = storage.substr(0, slash + 1);
    g_officeFiles[0] = parent + L"office-skins\\choices-" + sid + L".ini";
    g_officeFiles[1] = parent + L"local@office-skins\\choices-" + sid + L".ini";
}

bool FileTime(const std::wstring& file, FILETIME& time) {
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (file.empty() || !GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &data) ||
        (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return false;
    }
    time = data.ftLastWriteTime;
    return true;
}

bool FileExists(const std::wstring& file) {
    FILETIME time;
    return FileTime(file, time);
}

// [Office] Started in a choices file: the decimal 64-bit FILETIME Skins for Office wrote at
// its last start, read whole (digits only, no overflow), else 0.
unsigned long long OfficeStarted(const std::wstring& file) {
    wchar_t buffer[64] = {};
    GetPrivateProfileStringW(L"Office", L"Started", L"", buffer, 64, file.c_str());
    std::wstring_view text(buffer);
    if (text.empty() || text.size() > 20) return 0;
    unsigned long long value = 0;
    for (wchar_t c : text) {
        if (c < L'0' || c > L'9') return 0;
        unsigned digit = c - L'0';
        if (value > (~0ULL - digit) / 10) return 0;
        value = value * 10 + digit;
    }
    return value;
}

// The choices file in use, or empty when there is none. The folder whose file has the larger
// [Office] Started is the Office build running now (Skins for Office writes it at every start).
// Without a valid Started in either: the folder with the newer targets.ini (Office writes it
// beside its choices file and Outlook never does, but it is only rewritten on a cache miss, so
// it is the weaker sign); only when neither folder has a targets.ini, the choices file written last.
std::wstring OfficeFile() {
    std::wstring best, bestTarget, bestStarted;
    FILETIME bestTime = {}, bestTargetTime = {};
    unsigned long long startedMax = 0;
    for (const std::wstring& file : g_officeFiles) {
        size_t slash = file.find_last_of(L'\\');
        FILETIME time, targetTime;
        if (slash != std::wstring::npos && FileTime(file.substr(0, slash + 1) + L"targets.ini", targetTime) &&
            (bestTarget.empty() || CompareFileTime(&targetTime, &bestTargetTime) > 0)) {
            bestTarget = file;
            bestTargetTime = targetTime;
        }
        if (FileTime(file, time) && (best.empty() || CompareFileTime(&time, &bestTime) > 0)) {
            best = file;
            bestTime = time;
        }
        unsigned long long started = OfficeStarted(file);
        if (started > startedMax) {
            startedMax = started;
            bestStarted = file;
        }
    }
    if (!bestStarted.empty()) return bestStarted;
    if (!bestTarget.empty()) return FileExists(bestTarget) ? bestTarget : std::wstring();
    return best;
}

std::wstring IniString(const std::wstring& file, PCWSTR section, PCWSTR key) {
    wchar_t buffer[64] = {};
    GetPrivateProfileStringW(section, key, L"", buffer, 64, file.c_str());
    return buffer;
}

bool IniFlag(const std::wstring& file, PCWSTR section, PCWSTR key) {
    // As Office reads it: the whole value must be a decimal number, else 0.
    std::wstring text = IniString(file, section, key);
    size_t at = !text.empty() && text[0] == L'-' ? 1 : 0;
    if (at >= text.size()) return false;
    bool nonzero = false;
    for (; at < text.size(); ++at) {
        if (text[at] < L'0' || text[at] > L'9') return false;
        nonzero = nonzero || text[at] != L'0';
    }
    return nonzero;
}

void IniWrite(const std::wstring& file, PCWSTR section, PCWSTR key, const std::wstring& value) {
    WritePrivateProfileStringW(section, key, value.c_str(), file.c_str());
}

bool WindowsLight() {
    DWORD value = 1, size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS) {
        return true;
    }
    return value != 0;
}

// Office's shared skin as Skins for Office reads it: a skin id, or "none" for no skin.
std::wstring OfficeSkin(const std::wstring& file) {
    bool autoLightDark = IniFlag(file, L"Choices", L"AutoLightDark");
    bool light = autoLightDark && WindowsLight();
    std::wstring id = IniString(file, L"Choices", !autoLightDark ? L"Skin" : light ? L"LightSkin" : L"DarkSkin");
    if (id == L"none" || KnownSkin(id)) return id;
    return light ? L"blue" : L"ae";
}

std::wstring SkinSetting() {
    AcquireSRWLockShared(&g_scriptLock);
    std::wstring setting = g_skinSetting;
    ReleaseSRWLockShared(&g_scriptLock);
    return setting;
}

// One string field of the page's skin pick, {"id":"...","setting":"..."}. False when it is
// missing or holds an escape, which no skin id or setting value the mod offers does.
bool PickField(std::wstring_view pick, std::wstring_view name, std::wstring& out) {
    std::wstring tag = L"\"" + std::wstring(name) + L"\":\"";
    size_t at = pick.find(tag);
    if (at == std::wstring_view::npos) return false;
    at += tag.size();
    size_t end = pick.find(L'"', at);
    if (end == std::wstring_view::npos) return false;
    out = pick.substr(at, end - at);
    return out.find(L'\\') == std::wstring::npos;
}

// Outlook's skin as the page shows it (chosenSkin in the page script): the tab's pick while
// the setting it was made under is still the current one, otherwise the setting's. Empty
// for Outlook's own colors.
std::wstring OutlookSkin(const std::wstring& pick, const std::wstring& setting) {
    std::wstring id, pickedUnder;
    if (PickField(pick, L"id", id) && PickField(pick, L"setting", pickedUnder) && pickedUnder == setting &&
        (id.empty() || KnownSkin(id))) {
        return id;
    }
    return KnownSkin(setting) ? setting : L"";
}

std::wstring CurrentOutlookSkin() {
    std::wstring setting = SkinSetting(), pick;
    AcquireSRWLockShared(&g_storeLock);
    auto it = g_store.find(kSkinKey);
    if (it != g_store.end()) pick = it->second;
    ReleaseSRWLockShared(&g_storeLock);
    return OutlookSkin(pick, setting);
}

// The file [Outlook] was last written to, so a file that shows up later (Office started after
// Outlook, or a different build) gets the section too.
SRWLOCK g_publishedLock = SRWLOCK_INIT;
std::wstring g_publishedFile;

void WriteOutlookSection(const std::wstring& file) {
    if (!FileExists(file)) return;  // never recreate a file Office removed
    IniWrite(file, L"Outlook", L"Present", L"1");
    IniWrite(file, L"Outlook", L"Skin", CurrentOutlookSkin());
    AcquireSRWLockExclusive(&g_publishedLock);
    g_publishedFile = file;
    ReleaseSRWLockExclusive(&g_publishedLock);
}

// Turning the mod off takes [Outlook] out of every choices file it may have written, so Skins for
// Office stops offering Office and Outlook and reads sync as off. Not run when Outlook exits:
// Windhawk does not unload mods then, so the section stays while the mod is merely closed.
void NotifyOffice();
void RemoveOutlookSections() {
    bool removed = false;
    for (const std::wstring& file : g_officeFiles) {
        if (!FileExists(file)) continue;  // never create a file
        WritePrivateProfileStringW(L"Outlook", nullptr, nullptr, file.c_str());
        removed = true;
    }
    if (removed) NotifyOffice();
}

#ifdef OLKT_SYNC_TEST
int g_officeNotified = 0;  // the test counts instead of posting to real Office windows
#endif

// Open Word, Excel and PowerPoint windows each have a hidden window of this class, and read
// the choices file again when it gets this message.
void NotifyOffice() {
#ifdef OLKT_SYNC_TEST
    ++g_officeNotified;
#else
    for (HWND window = nullptr; (window = FindWindowExW(nullptr, window, kOfficeWindowClass, nullptr));) {
        PostMessageW(window, kOfficeReread, 0, 0);
    }
#endif
}

// On each ask: a file that [Outlook] has not been written to yet gets it, and Office is told.
void PublishToNewFile(const std::wstring& file) {
    if (file.empty()) return;
    AcquireSRWLockShared(&g_publishedLock);
    bool same = file == g_publishedFile;
    ReleaseSRWLockShared(&g_publishedLock);
    if (same) return;
    WriteOutlookSection(file);
    NotifyOffice();
}

// Outlook's skin becomes Office's shared pick: Skin, and with Auto light and dark on, the
// pick for the mode Windows apps are in now.
void GiveSkinToOffice(const std::wstring& file) {
    if (!FileExists(file)) return;
    std::wstring id = CurrentOutlookSkin();
    std::wstring value = id.empty() ? L"none" : id;
    IniWrite(file, L"Choices", L"Skin", value);
    if (IniFlag(file, L"Choices", L"AutoLightDark")) {
        IniWrite(file, L"Choices", WindowsLight() ? L"LightSkin" : L"DarkSkin", value);
    }
    NotifyOffice();
}

// Office's shared pick becomes Outlook's, stored as a pick on the Skins tab is.
void TakeSkinFromOffice(const std::wstring& file) {
    std::wstring office = OfficeSkin(file);
    std::wstring id = office == L"none" ? L"" : office;
    if (id == CurrentOutlookSkin()) return;
    PutValue(kSkinKey, L"{\"id\":" + JsonString(id.c_str()) + L",\"setting\":" + JsonString(SkinSetting().c_str()) + L"}");
    WriteOutlookSection(file);
}

// After Outlook's skin changed here: a pick on the tab, or a new "skin" setting.
void SkinChanged() {
    std::wstring file = OfficeFile();
    if (file.empty()) return;
    WriteOutlookSection(file);
    if (IniFlag(file, L"Choices", L"SyncOutlook")) GiveSkinToOffice(file);
}

// Before a state answer, so the answer carries Office's pick.
void SyncBeforeAnswer(const std::wstring& file) {
    if (!file.empty() && IniFlag(file, L"Choices", L"SyncOutlook")) TakeSkinFromOffice(file);
}

// The Sync with Office button: "on-outlook" turns sync on with Outlook's skin for both,
// "on-office" with Office's, "off" turns it off. Anything else is ignored.
void SetOfficeSync(std::wstring_view value) {
    bool outlook = value == L"on-outlook", office = value == L"on-office";
    if (!outlook && !office && value != L"off") return;
    std::wstring file = OfficeFile();
    if (file.empty() || !FileExists(file)) return;
    IniWrite(file, L"Choices", L"SyncOutlook", outlook || office ? L"1" : L"0");
    if (outlook) {
        GiveSkinToOffice(file);
        return;
    }
    if (office) TakeSkinFromOffice(file);
    NotifyOffice();  // Office's Skins tab shows the switch too
}

// The "skin" setting as last seen, in Windhawk's own storage and not in kStoreKeys, so the page
// never sees it. It tells a setting changed while Outlook was closed even when no pick was saved.
constexpr PCWSTR kLastSettingKey = L"olkt-last-skin-setting";

#ifdef OLKT_SYNC_TEST
std::wstring g_testLastSetting;  // the test has no Windhawk storage
#endif

bool LoadLastSetting(std::wstring& out) {
#ifdef OLKT_SYNC_TEST
    out = g_testLastSetting;
    return !out.empty();
#else
    wchar_t buffer[256] = {};
    if (!Wh_GetStringValue(kLastSettingKey, buffer, 256) || !buffer[0]) return false;
    out = buffer;
    return true;
#endif
}

void SaveLastSetting(const std::wstring& setting) {
#ifdef OLKT_SYNC_TEST
    g_testLastSetting = setting;
#else
    if (!setting.empty()) Wh_SetStringValue(kLastSettingKey, setting.c_str());
#endif
}

// At mod start. A "skin" setting changed while Outlook was closed counts as a new pick (as in
// Wh_ModSettingsChanged), found two ways: the saved tab pick was made under another setting, or
// the setting differs from the one last seen (which also covers no saved pick). Either way the
// setting's skin becomes the pick, goes to Office when sync is on, and is not replaced by Office's
// skin on the first ask. With no setting seen before, only the baseline is recorded. Then
// Office is told that Outlook is here and what it shows.
void OfficeAtStart() {
    std::wstring pick, pickedUnder, last;
    AcquireSRWLockShared(&g_storeLock);
    auto it = g_store.find(kSkinKey);
    if (it != g_store.end()) pick = it->second;
    ReleaseSRWLockShared(&g_storeLock);
    std::wstring setting = SkinSetting();
    bool stale = (PickField(pick, L"setting", pickedUnder) && pickedUnder != setting) ||
                 (LoadLastSetting(last) && last != setting);
    SaveLastSetting(setting);
    if (stale) {
        std::wstring id = KnownSkin(setting) ? setting : std::wstring();
        PutValue(kSkinKey, L"{\"id\":" + JsonString(id.c_str()) + L",\"setting\":" + JsonString(setting.c_str()) + L"}");
    }
    std::wstring file = OfficeFile();
    if (file.empty()) return;
    WriteOutlookSection(file);
    if (stale && IniFlag(file, L"Choices", L"SyncOutlook")) GiveSkinToOffice(file);
    NotifyOffice();
}

// For the page: whether Skins for Office is there, whether sync is on, and Office's skin.
std::wstring OfficeJson(const std::wstring& file) {
    if (file.empty()) return L"{\"found\":false,\"sync\":false,\"skin\":\"none\"}";
    return std::wstring(L"{\"found\":true,\"sync\":") + (IniFlag(file, L"Choices", L"SyncOutlook") ? L"true" : L"false") +
           L",\"skin\":" + JsonString(OfficeSkin(file).c_str()) + L"}";
}

// Writes the saved state. The caller has already checked who sent the message.
void StoreValue(std::wstring_view name, std::wstring_view text) {
    std::wstring key(name), value(text);
    // Only the mod's own keys, and nothing big enough to bloat the registry.
    bool known = false;
    for (PCWSTR k : kStoreKeys) known = known || key == k;
    if (!known || value.size() > kStoreMaxWriteChars) return;
    PutValue(key, value);
    if (key == kSkinKey) SkinChanged();
}

// A line the page sent, once the sender has been vouched for:
//   olkt-get <key>                 asks for the saved state, answered on the same channel
//   olkt-set <key> <name> <value>  writes one value; an empty value deletes it. The name
//                                  olkt-office-sync sets the Sync with Office switch
// Every line carries the key from the script, so a page that never saw the script is
// turned away even on an Outlook host. Outlook's own messages are JSON and never match.
void HandleMessage(IUnknown* sender, PCWSTR text) {
    static constexpr std::wstring_view kGet = L"olkt-get\n";
    static constexpr std::wstring_view kSet = L"olkt-set\n";
    static_assert(kGet.size() == kSet.size());
    std::wstring_view message(text);
    bool get = message.starts_with(kGet);
    bool set = message.starts_with(kSet);
    if (!get && !set) return;
    message.remove_prefix(kGet.size());
    size_t line = message.find(L'\n');
    std::wstring_view key = line == std::wstring_view::npos ? message : message.substr(0, line);
    if (g_key.empty() || key != g_key) return;
    if (set) {
        if (line == std::wstring_view::npos) return;
        message.remove_prefix(line + 1);
        size_t name = message.find(L'\n');
        if (name == std::wstring_view::npos) return;
        // Not a stored value: the Sync with Office switch, which lives in Office's file.
        if (message.substr(0, name) == L"olkt-office-sync") {
            SetOfficeSync(message.substr(name + 1));
            return;
        }
        // Stored only. Another open window takes it up by asking, when it is shown or
        // focused or the pointer or a drag comes into it.
        StoreValue(message.substr(0, name), message.substr(name + 1));
        return;
    }
    std::wstring officeFile = OfficeFile();  // once, so the sync and the answer use the same file
    PublishToNewFile(officeFile);
    SyncBeforeAnswer(officeFile);
    std::wstring answer = L"olkt-state\n" + StateJson(CurrentConfig(), OfficeJson(officeFile));
    using Post_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
    reinterpret_cast<Post_t>(Slot(sender, kWebView_PostWebMessageAsString))(sender, answer.c_str());
}

class MessageReceived final : public IUnknown {
    std::atomic<ULONG> refs_{1};

   public:
    MessageReceived() { ++g_liveObjects; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_WebMessageReceived)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) {
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(IUnknown* sender, IUnknown* args) {
        using GetString_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPWSTR*);
        LPWSTR source = nullptr;
        if (FAILED(reinterpret_cast<GetString_t>(Slot(args, kArgs_GetSource))(args, &source)) || !source) {
            return S_OK;
        }
        bool trusted = FromOutlook(source);
        CoTaskMemFree(source);
        if (!trusted) return S_OK;
        LPWSTR text = nullptr;
        // Not a string message (Outlook posts objects): nothing of ours.
        if (FAILED(reinterpret_cast<GetString_t>(Slot(args, kArgs_TryGetWebMessageAsString))(args, &text)) || !text) {
            return S_OK;
        }
        HandleMessage(sender, text);
        CoTaskMemFree(text);
        return S_OK;
    }
};

// ==== the WebViews our script is in ====

// One per live Outlook window, so disabling the mod can take the script out again
// instead of leaving it running until Outlook restarts. `controller` is kept as an
// identity only, never called, so it holds no reference and no window alive.
struct PageView {
    IUnknown* webview;
    void* controller;
    HWND window;
    DWORD thread;  // the WebView's own thread: its window may be destroyed before unload
    std::wstring scriptId;
    EventToken token;
};

SRWLOCK g_viewsLock = SRWLOCK_INIT;
std::vector<PageView> g_views;

void ReleaseView(const PageView& view, bool removeScript);

void AddView(IUnknown* webview, void* controller, HWND window, PCWSTR scriptId) {
    // The teardown has already run for the windows it knew about, and this one arrived
    // too late to be on that list. Undo it here instead, on the thread it belongs to,
    // rather than leave a half-modded window behind.
    if (g_unloading) {
        PageView late{webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", EventToken{}};
        webview->AddRef();  // ReleaseView drops it again
        ReleaseView(late, true);
        return;
    }
    MessageReceived* handler = new MessageReceived();
    EventToken token{};
    using Add_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown*, EventToken*);
    HRESULT hr = reinterpret_cast<Add_t>(Slot(webview, kWebView_AddWebMessageReceived))(webview, handler, &token);
    handler->Release();
    if (FAILED(hr)) Wh_Log(L"add_WebMessageReceived failed: 0x%08X", hr);
    webview->AddRef();
    AcquireSRWLockExclusive(&g_viewsLock);
    // Checked again under the lock: the teardown may have started while the handler was
    // being registered, in which case this view would never be torn down.
    if (g_unloading) {
        ReleaseSRWLockExclusive(&g_viewsLock);
        ReleaseView({webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", token}, true);
        return;
    }
    g_views.push_back({webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", token});
    ReleaseSRWLockExclusive(&g_viewsLock);
}

// Lets go of one WebView on its own thread: the script comes off, what is already on
// the page is undone, and the message handler goes with it.
void ReleaseView(const PageView& view, bool removeScript) {
    using RemoveScript_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
    using Execute_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
    using RemoveMessage_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, EventToken);
    if (removeScript) {
        if (!view.scriptId.empty()) {
            reinterpret_cast<RemoveScript_t>(Slot(view.webview, kWebView_RemoveScriptOnDocumentCreated))(
                view.webview, view.scriptId.c_str());
        }
        reinterpret_cast<Execute_t>(Slot(view.webview, kWebView_ExecuteScript))(
            view.webview, L"window.__olkt && window.__olkt.remove(true)", nullptr);
    }
    if (view.token.value) {
        reinterpret_cast<RemoveMessage_t>(Slot(view.webview, kWebView_RemoveWebMessageReceived))(view.webview,
                                                                                                 view.token);
    }
    view.webview->Release();
}

// Completion handler for AddScriptToExecuteOnDocumentCreated. Holds back Outlook's
// controller handler until the script is registered, because Outlook navigates from
// that handler and the window's first document must already get the script.
class ScriptAdded final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    std::atomic<bool> forwarded_{false};
    IUnknown* outlook_;
    IUnknown* controller_;
    IUnknown* webview_;
    void* controllerKey_;
    HWND window_;

   public:
    ScriptAdded(IUnknown* outlook, IUnknown* controller, IUnknown* webview, void* controllerKey, HWND window)
        : outlook_(outlook), controller_(controller), webview_(webview), controllerKey_(controllerKey), window_(window) {
        outlook_->AddRef();
        controller_->AddRef();
        webview_->AddRef();
        ++g_liveObjects;
    }
    // Hands Outlook its controller, once only.
    void ForwardOnce() {
        if (!forwarded_.exchange(true)) Forward(outlook_, S_OK, controller_);
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_ScriptAdded)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) {
            ForwardOnce();  // dropped without a completion: Outlook still gets its window
            outlook_->Release();
            controller_->Release();
            webview_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, LPCWSTR id) {
        if (FAILED(hr)) {
            Wh_Log(L"Page script not added: hr=0x%08X", hr);
        } else {
            AddView(webview_, controllerKey_, window_, id);
        }
        ForwardOnce();
        return S_OK;
    }
};

// Stands in for Outlook's completion handler. `handle` gets the result and Outlook's
// handler, and is responsible for passing the result on to it.
using Handle_t = HRESULT (*)(HRESULT hr, IUnknown* result, IUnknown* outlook);

class WrappedHandler final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    GUID iid_;
    IUnknown* inner_;
    Handle_t handle_;

   public:
    WrappedHandler(REFIID iid, IUnknown* inner, Handle_t handle) : iid_(iid), inner_(inner), handle_(handle) {
        inner_->AddRef();
        ++g_liveObjects;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, iid_)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) {
            inner_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, IUnknown* result) { return handle_(hr, result, inner_); }
};

// Set while one of our controller hooks runs, so an implementation that calls
// another hooked method internally is wrapped only once.
thread_local int g_inCreate = 0;

using ControllerClose_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*);
ControllerClose_t ControllerClose_Original;

// Outlook closes a window's controller when the window goes. Dropping our reference
// here keeps the mod from holding dead WebViews alive for the rest of the session.
HRESULT STDMETHODCALLTYPE ControllerClose_Hook(IUnknown* controller) {
    PageView view{};
    bool found = false;
    AcquireSRWLockExclusive(&g_viewsLock);
    for (auto it = g_views.begin(); it != g_views.end(); ++it) {
        if (it->controller == controller) {
            view = *it;
            found = true;
            g_views.erase(it);
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_viewsLock);
    // Close is called on the WebView's own thread, so this is the right place for it.
    if (found) ReleaseView(view, false);
    return ControllerClose_Original(controller);
}

std::atomic<bool> g_controllerHooked{false};

// Controllers share one vtable, so this hook covers every window Outlook opens.
void HookControllerClose(IUnknown* controller) {
    if (g_controllerHooked.exchange(true)) return;
    Wh_SetFunctionHook(Slot(controller, kController_Close), (void*)ControllerClose_Hook,
                       (void**)&ControllerClose_Original);
    Wh_ApplyHookOperations();
    Wh_Log(L"Controller Close hooked");
}

// Adds the page script to each new WebView, then hands Outlook its controller once
// the script is registered (ScriptAdded). Any failure hands it over at once.
HRESULT OnController(HRESULT result_hr, IUnknown* result, IUnknown* outlook) {
    if (FAILED(result_hr) || !result) return Forward(outlook, result_hr, result);
    // Being taken out: hand Outlook its window untouched. This is the only place that
    // keeps a window from being half modded, because by the time the script completion
    // comes back the script has already run on the window's first document.
    if (g_unloading) return Forward(outlook, result_hr, result);
    IUnknown* controller = nullptr;
    if (FAILED(result->QueryInterface(kIID_Controller, (void**)&controller))) {
        Wh_Log(L"Controller interface missing");
        return Forward(outlook, result_hr, result);
    }
    IUnknown* webview = nullptr;
    using Get_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown**);
    HRESULT hr = reinterpret_cast<Get_t>(Slot(controller, kController_GetCoreWebView2))(controller, &webview);
    // The window the WebView lives in: taking the script out again later has to happen
    // on that window's own thread.
    HWND window = nullptr;
    using GetWindow_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND*);
    reinterpret_cast<GetWindow_t>(Slot(controller, kController_GetParentWindow))(controller, &window);
    HookControllerClose(controller);
    void* controllerKey = controller;
    controller->Release();
    if (FAILED(hr) || !webview) {
        Wh_Log(L"get_CoreWebView2 failed: 0x%08X", hr);
        return Forward(outlook, result_hr, result);
    }
    AcquireSRWLockShared(&g_scriptLock);
    std::wstring script = g_script;
    ReleaseSRWLockShared(&g_scriptLock);
    auto* done = new ScriptAdded(outlook, result, webview, controllerKey, window);
    using Add_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
    hr = reinterpret_cast<Add_t>(Slot(webview, kWebView_AddScriptOnDocumentCreated))(webview, script.c_str(), done);
    webview->Release();
    Wh_Log(L"New WebView: AddScriptToExecuteOnDocumentCreated hr=0x%08X", hr);
    if (FAILED(hr)) done->ForwardOnce();  // no completion will come
    done->Release();
    return S_OK;
}

using CreateController_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND, IUnknown*);
using CreateControllerOpt_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND, IUnknown*, IUnknown*);
CreateController_t CreateController_Original;
CreateController_t CreateComposition_Original;
CreateControllerOpt_t CreateControllerOpt_Original;
CreateControllerOpt_t CreateCompositionOpt_Original;

HRESULT CallWrapped(REFIID iid, IUnknown* handler, auto call) {
    ++g_inCreate;
    IUnknown* h = handler;
    if (h && g_inCreate == 1) {
        h = new WrappedHandler(iid, handler, OnController);
    } else if (h) {
        h->AddRef();
    }
    HRESULT hr = call(h);
    if (h) h->Release();
    --g_inCreate;
    return hr;
}

HRESULT STDMETHODCALLTYPE CreateController_Hook(IUnknown* env, HWND parent, IUnknown* handler) {
    return CallWrapped(kIID_ControllerCompleted, handler,
                       [&](IUnknown* h) { return CreateController_Original(env, parent, h); });
}

HRESULT STDMETHODCALLTYPE CreateComposition_Hook(IUnknown* env, HWND parent, IUnknown* handler) {
    return CallWrapped(kIID_CompositionCompleted, handler,
                       [&](IUnknown* h) { return CreateComposition_Original(env, parent, h); });
}

HRESULT STDMETHODCALLTYPE CreateControllerOpt_Hook(IUnknown* env, HWND parent, IUnknown* opts, IUnknown* handler) {
    return CallWrapped(kIID_ControllerCompleted, handler,
                       [&](IUnknown* h) { return CreateControllerOpt_Original(env, parent, opts, h); });
}

HRESULT STDMETHODCALLTYPE CreateCompositionOpt_Hook(IUnknown* env, HWND parent, IUnknown* opts, IUnknown* handler) {
    return CallWrapped(kIID_CompositionCompleted, handler,
                       [&](IUnknown* h) { return CreateCompositionOpt_Original(env, parent, opts, h); });
}

std::atomic<bool> g_envMethodsHooked{false};

// The environment's methods live in the WebView2 runtime and are shared by every
// environment, so hooking them once covers every window Outlook opens.
void HookEnvironment(IUnknown* env) {
    if (g_envMethodsHooked.exchange(true)) return;
    Wh_SetFunctionHook(Slot(env, kEnv_CreateController), (void*)CreateController_Hook, (void**)&CreateController_Original);
    IUnknown* env3 = nullptr;
    if (SUCCEEDED(env->QueryInterface(kIID_Env3, (void**)&env3))) {
        Wh_SetFunctionHook(Slot(env3, kEnv3_CreateCompositionController), (void*)CreateComposition_Hook,
                           (void**)&CreateComposition_Original);
        env3->Release();
    }
    IUnknown* env10 = nullptr;
    if (SUCCEEDED(env->QueryInterface(kIID_Env10, (void**)&env10))) {
        Wh_SetFunctionHook(Slot(env10, kEnv10_CreateControllerWithOptions), (void*)CreateControllerOpt_Hook,
                           (void**)&CreateControllerOpt_Original);
        Wh_SetFunctionHook(Slot(env10, kEnv10_CreateCompositionControllerWithOptions), (void*)CreateCompositionOpt_Hook,
                           (void**)&CreateCompositionOpt_Original);
        env10->Release();
    }
    Wh_ApplyHookOperations();
    Wh_Log(L"Environment methods hooked");
}

HRESULT OnEnvironment(HRESULT hr, IUnknown* env, IUnknown* outlook) {
    if (SUCCEEDED(hr) && env) HookEnvironment(env);
    return Forward(outlook, hr, env);
}

using CreateEnv_t = HRESULT(WINAPI*)(PCWSTR, PCWSTR, IUnknown*, IUnknown*);
CreateEnv_t CreateEnv_Original;

HRESULT WINAPI CreateEnv_Hook(PCWSTR browserFolder, PCWSTR userDataFolder, IUnknown* options, IUnknown* handler) {
    if (!handler) return CreateEnv_Original(browserFolder, userDataFolder, options, handler);
    auto* wrapped = new WrappedHandler(kIID_EnvCompleted, handler, OnEnvironment);
    HRESULT hr = CreateEnv_Original(browserFolder, userDataFolder, options, wrapped);
    wrapped->Release();
    return hr;
}

std::atomic<bool> g_loaderHooked{false};

bool HookLoader(bool apply) {
    HMODULE loader = GetModuleHandleW(L"WebView2Loader.dll");
    if (!loader || g_loaderHooked.exchange(true)) return false;
    void* target = (void*)GetProcAddress(loader, "CreateCoreWebView2EnvironmentWithOptions");
    if (!target) {
        Wh_Log(L"CreateCoreWebView2EnvironmentWithOptions not exported");
        return false;
    }
    Wh_SetFunctionHook(target, (void*)CreateEnv_Hook, (void**)&CreateEnv_Original);
    if (apply) Wh_ApplyHookOperations();
    Wh_Log(L"WebView2Loader hooked");
    return true;
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
LoadLibraryExW_t LoadLibraryExW_Original;

// WebView2Loader.dll can arrive as a dependency of another DLL, so check after every load.
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_loaderHooked) HookLoader(true);
    return module;
}

// ==== unload ====

// WebView2 objects answer only on the thread that made them, so the teardown is sent
// to each window's own thread, the way Windhawk's taskbar mods do it.
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    PVOID param;
};

UINT g_runFromWindowThreadMessage;

LRESULT CALLBACK CallWndProcForRunFromWindowThread(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runFromWindowThreadMessage) {
            auto* param = (RunFromWindowThreadParam*)cwp->lParam;
            param->proc(param->param);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// A plain send, the way Windhawk's own mods do it: it is dispatched as soon as the
// target thread pumps in any way, so the teardown always completes rather than being
// abandoned half way, which is what lets the module unload cleanly.
bool RunOnThread(DWORD thread, HWND window, RunFromWindowThreadProc_t proc, PVOID procParam) {
    if (!thread || !window) return false;
    if (thread == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }
    HHOOK hook = SetWindowsHookEx(WH_CALLWNDPROC, CallWndProcForRunFromWindowThread, nullptr, thread);
    if (!hook) return false;
    RunFromWindowThreadParam parcel{proc, procParam};
    SendMessage(window, g_runFromWindowThreadMessage, 0, (LPARAM)&parcel);
    UnhookWindowsHookEx(hook);
    return true;
}

struct FindWindowOnThread {
    DWORD thread;
    HWND found;
};

BOOL CALLBACK TakeFirstWindow(HWND window, LPARAM param) {
    auto* search = (FindWindowOnThread*)param;
    search->found = window;
    return FALSE;
}

// The view's own window may already be destroyed, through a close path the Close hook
// never saw. Any live window of the same thread will carry the message just as well.
bool RunForView(const PageView& view, RunFromWindowThreadProc_t proc, PVOID procParam) {
    DWORD thread = view.window ? GetWindowThreadProcessId(view.window, nullptr) : 0;
    if (thread) return RunOnThread(thread, view.window, proc, procParam);
    FindWindowOnThread search{view.thread, nullptr};
    EnumThreadWindows(view.thread, TakeFirstWindow, (LPARAM)&search);
    return RunOnThread(view.thread, search.found, proc, procParam);
}

void WINAPI ReleaseViewOnThread(PVOID param) {
    ReleaseView(*(const PageView*)param, true);
}

// Runs while the hooks are still in place, so every open Outlook window gives the script
// back before the DLL goes: the styling, the timers and the wrapped fetch all stop at
// once, with no restart needed.
void Wh_ModBeforeUninit() {
    g_unloading = true;
    AcquireSRWLockExclusive(&g_viewsLock);
    std::vector<PageView> views;
    views.swap(g_views);
    ReleaseSRWLockExclusive(&g_viewsLock);  // released before any send, or the UI thread deadlocks
    for (const PageView& view : views) {
        if (RunForView(view, ReleaseViewOnThread, (PVOID)&view)) continue;
        // Nothing of that thread is left to carry the message, so the window it belonged
        // to is gone and there is nothing to take the script out of.
        Wh_Log(L"No window left on a WebView's thread; nothing to undo there");
    }
}

BOOL Wh_ModInit() {
    g_runFromWindowThreadMessage = RegisterWindowMessage(L"Windhawk_RunFromWindowThread_outlook-refined");
    MakeKey();
    LoadStore();
    BuildScript();
    wchar_t storage[MAX_PATH] = {};
    size_t chars = Wh_GetModStoragePath(storage, MAX_PATH);
    if (chars && chars < MAX_PATH) FindOfficeFiles(std::wstring(storage, chars));
    OfficeAtStart();
    if (HookLoader(false)) return TRUE;
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    void* target = kernelBase ? (void*)GetProcAddress(kernelBase, "LoadLibraryExW") : nullptr;
    if (!target) return FALSE;
    Wh_SetFunctionHook(target, (void*)LoadLibraryExW_Hook, (void**)&LoadLibraryExW_Original);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    std::wstring skin = SkinSetting();
    BuildScript();
    // A new Skin setting replaces the tab's pick, so it counts as a pick for Office too.
    if (SkinSetting() != skin) {
        SaveLastSetting(SkinSetting());
        SkinChanged();
    }
}

// Runs after Windhawk has removed the hooks, so no new handlers appear. Waits up to
// two minutes for WebView2 to release the ones it still holds before the DLL unloads.
void Wh_ModUninit() {
    RemoveOutlookSections();
    // Every view was torn down on its own thread above, so what is left is completion
    // handlers for windows that were being created during the disable. WebView2 lets
    // those go as soon as it finishes them, and the DLL must not be unmapped first.
    for (int i = 0; i < 2400 && g_liveObjects > 0; ++i) Sleep(50);
    if (g_liveObjects > 0) Wh_Log(L"WebView2 still holds %d handlers after two minutes", g_liveObjects.load());
}
