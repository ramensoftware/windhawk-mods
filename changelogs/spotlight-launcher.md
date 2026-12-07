## 1.3.1 ([Dec 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0f819e9bd962e465b009b7990285d3307563bd2c/mods/spotlight-launcher.wh.cpp))

* **Clipboard history catches text copies from Chrome, Notepad and Office.** Windows posts
  `WM_CLIPBOARDUPDATE` several times per real copy, and the source app often still holds the
  clipboard for the first few milliseconds. The old capture opened the clipboard once per format
  (opt-out marker, file, text, image) and gave up on the first failure, so a copy that lost the
  race left nothing in `clip:`. A screenshot writes once and releases, which is why only pictures
  came through. The capture now opens the clipboard a single time per copy and reads every format
  in that one window, deduplicates the repeat notifications with `GetClipboardSequenceNumber`, and
  when the clipboard is busy reschedules the open with a Windows timer instead of sleeping, the
  message pump keeps running, which is exactly what the OLE handoff Chrome and Office use needs.
* **Diagnosable skips.** When a copy cannot be stored, the Windhawk log now names the reason:
  the source app marked it as private, the text was over the 8,000-character limit, or the
  clipboard stayed busy past the retry budget. Previously the copy was dropped in silence.
* **Glass effect gets a liquid finish.** The Glass background now layers a soft white veil,
  a top-to-bottom sheen and a touch of grain over the DWM blur, so the card looks like a
  real frosted panel with light catching the upper edge instead of a plain blurred colour.
  The tuning started from the Liquid Search mod (shared by its author with permission) and
  was raised so the effect reads on dark wallpapers.

## 1.3.0 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b256288a57106c8f21f050e787ee7c4d95ed88d4/mods/spotlight-launcher.wh.cpp))

* **Write in your own language.** The bar takes input from the Windows language bar and its input
  method, so Chinese, Japanese, Korean and every other IME work: type the reading, see the
  composition underlined in the search field with the candidate list under the caret, and the
  characters you pick land in the search. Nothing is searched until you accept a candidate, and the
  text goes into the field you are editing - the search, the path bar, a custom entry or the entry
  manager.
* **The Windows key as the shortcut.** Pick **Win** under Shortcuts and pressing the Windows key
  opens the bar. The Windows Start menu is kept closed so only one panel appears; the candidate
  list, the result list and the rest of the bar work the same as with any other shortcut.
* **Shortcut help follows the setting.** The F1 sheet and the settings page show the Windows key as
  the shortcut when that is what you picked.

## 1.2.0 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5326f7de9026c3f96e05533c51e1ab382eff70ea/mods/spotlight-launcher.wh.cpp))

* **Run the tools on your PATH.** Type a program's exact name - `git`, `python`, `cargo`, `code` - and
  it appears below your apps, ready to run, with no Start menu shortcut to create. A partial name never
  lists them, so hundreds of tools stay out of the way. A tool installed later shows up after a
  reindex, and one whose executable carries no icon of its own uses the same generic application icon
  Windows draws for it.
* **Match app descriptions** (Settings > Search, off by default). A search option that also matches the
  description Windows stores for a program, and shows it beside the app name, so a word that only
  appears there still finds the app. The text is the one its shortcut declares when it has one, and the
  program's own description otherwise. Off by default because a description is read from every program
  while indexing, which makes the first index slower.
* **Apps are ranked the way PowerToys Run ranks them.** A match that covers a large part of the name,
  starting near its beginning, now ranks above one that merely contains the query. Frequency, pins and
  an app you pick after typing a few words still apply on top, so the list keeps learning from you.
* **Tools found on the PATH sit below the apps.** A command never pushes the application you meant down
  the list.
* **Shortcuts that no longer lead anywhere are gone.** A Start menu entry whose program was uninstalled,
  and a saved web link, no longer appear as a row with an empty icon. Game launchers such as `steam://`
  are kept, and Microsoft Store apps are unaffected.
* **Microsoft Store apps always show their icon.** The logo is now read from the installed package
  instead of asking the shell, so an app on another drive, an app that was never opened, or a cold icon
  cache no longer leaves a blank page. A small icon is no longer drawn tiny in the corner of the slot.
* **Classic apps show the icon their shortcut declares.** Shortcuts that point at a console, an iconless
  launcher or a `.cmd` now use the artwork the shortcut names. A program with no icon of its own falls
  back to the generic application icon Windows uses, never to an empty slot.
* **Chromium web apps stay out of the way.** An app installed from Chrome or Edge no longer appears while
  you search for the browser itself, but it is still listed when you type its name.

## 1.1.1 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/89c1a71fccf3768d9e5d5b5b6da2c2701bf684a1/mods/spotlight-launcher.wh.cpp))

* **Panel position.** A new Appearance option decides what stays centered while the details panel is
  open: the bar together with the panel (the bar slides left, the default) or the bar on its own (the
  panel opens to its right without moving it).
* **Solid is the new default background effect.** A fresh install now starts with a plain, opaque
  colour instead of Acrylic. Anyone who already saved the settings keeps their choice. If the settings
  tab was never saved, the mod starts from the defaults, so the effect may change after this update.
* **Live acrylic is off by default, and it is a Windows 11 option.** The live blur is drawn by Windows
  in a separate layer behind the bar, so while the details panel animates that layer can trail the bar
  by a frame and leave a slight seam at the edges. Off, the same effects come from a single snapshot
  taken when the bar opens: smoother and lighter on laptops. On Windows 10 the option is ignored and
  the snapshot is always used, because the compositor trails the most there.
* **The details panel wipes instead of fading in live mode.** Windows cannot fade the blur layer, so
  the panel now animates its width with an opaque card: both layers are the same shape at every frame.
* **The last strip of the closing panel.** Below a certain width Windows collapses the rounded blur
  layer into a minimum pill, which stayed on screen after the card had shrunk past it. The last few
  pixels are now drawn as a tinted tail that dissolves with the card, and the blur layer is hidden
  before it reaches that size.

## 1.1.0 ([Nov 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4d0e222da8df9e1d8a040cdb0c9cf3d2f46d9c7f/mods/spotlight-launcher.wh.cpp))

* **Actions on the window switcher.** `win:` no longer only brings a window to the front. **Ctrl + M**
  minimizes it, **Ctrl + Shift + M** maximizes or restores it, **Ctrl + Shift + T** keeps it always on
  top, **Ctrl + Shift + ← / →** moves it to the previous or next monitor, and **Ctrl + W** closes it —
  with a second **Ctrl + W** to confirm, because the app decides whether to ask about unsaved work.
  **Ctrl + Enter** opens the folder of its `.exe` and **Ctrl + Shift + C** copies its path. Every action
  leaves the bar open, so several windows can be handled in a row, and none of them steals the keyboard:
  the bar takes it back. **Ctrl + I** shows the same card the app list uses, with the actions and the
  window's process, state and path.
* **Always-on-top feedback.** A window kept on top wears a gold pin on its icon, says **On top** in the
  list and reports it in the panel, and toggling it says so in the footer. Windows has no indicator of
  its own, so a forgotten pin is easy to spot and easy to undo.
* **Date and size filters.** The file browser and `find:` both accept `size:>10mb`, `size:<500kb`,
  `size:1mb..10mb`, `modified:today`, `modified:week`, `modified:2026-10-31`, `modified:>2026-06-01` and
  the rest, mixed with the words and the existing filters in any order. Sizes are binary (`1mb` =
  1,048,576 bytes), a lone date covers that whole day in local time, a space after the operator is
  accepted, and a row without a known size or date is left out rather than guessed. The active filters
  are listed in the path bar.
* **Everything now answers with size and date.** The query asks its index for both, so file rows from
  Everything show the same metadata as the built-in scan instead of the type alone, and the filters are
  translated to Everything's own syntax (`size:>=1048576`, `datemodified:>=2026-10-31`) instead of
  filtering a handful of arbitrary matches.
* **`find:` shows the full metadata line.** Every result reads *type · size · date · folder*, so the
  folder no longer hides the size when the row is narrow.
* **The footer says “Searching.”** while a `find:` scan is still running, the way Files already did.
* **Icons for packaged apps** come from the tile image the Start menu uses, so Notepad, Terminal, Paint
  and the rest no longer fall back to a blank page.
* **Run as administrator for packaged apps.** A full-trust package (Notepad, Terminal, Paint, Photos,
  Snippets…) now offers the action, resolved from the executable its manifest declares; UWP apps such as
  Calculator or Settings do not, because launching them without their package identity does nothing.
* **Minimizing or closing a window no longer closes the launcher.** The focus the action takes away is
  no longer read as a click outside, and the bar keeps the keyboard.
* **A closed window leaves the list** even when the app takes a moment to shut down: Chromium-based
  browsers destroy their window asynchronously, so the list is re-read for up to two seconds instead of
  once.
* **`find:` results** show their size and modified date with either engine.
* **Clipboard history at startup.** With the feature off and nothing stored, the mod no longer creates
  its image folder or writes empty values for accounts that never enabled it.
* **A clipboard entry stored as plain text** (only possible in the first 1.0.0 build) is re-encrypted
  when it is loaded instead of being written back unencrypted.
* **The clipboard image folder** is resolved once, thread-safely, so the thumbnail worker and the UI can
  no longer write the same cached path at the same time.

## 1.0.0 ([Oct 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/baa44b7b054e315d6b522775ecd1bb5a13594546/mods/spotlight-launcher.wh.cpp))

* **Clipboard history.** An opt-in feature (off by default) that keeps the last 30 things you copied
  and adds a `clip:` prefix to search them. **Enter** pastes the selected entry into the window you
  came from, **Ctrl + Enter** copies it, **Ctrl + D** pins it, **Ctrl + Shift + R** removes it, and
  the **Clear Clipboard History** command erases everything. Stored locally per user.
* **Images in the clipboard history.** Copied pictures are kept too: each one is saved as a
  compressed PNG inside the mod's own folder (scaled down to 2560 px on its long side when bigger),
  shows its own thumbnail in the list, and pastes back as an image. The file name is a hash of the
  pixels, so copying the same picture twice reuses one file and one entry. `clip: image` narrows the
  list to pictures.
* **Clipboard retention.** A **Clipboard retention (days)** setting (3 by default) deletes entries
  older than that, deleting their image files with them; pinned entries never expire, and `0` keeps
  entries until the 30-entry limit drops them. Files with no entry are cleaned up on load.
* **Pinned clipboard entries.** Pinned entries stay at the top of `clip:` and survive both the
  30-entry trim and the retention.
* **Recent files.** The empty bar gains a **Recent files** section with the files and folders from
  Windows' Recent list, and `recent:` searches them. Enter opens, Ctrl+Enter opens the folder,
  Ctrl+Shift+C copies the path. Read locally from the Recent folder; can be turned off in the
  settings. Windows must be recording recent items (Settings → Personalization → Start), or the list
  stays empty.
* **Global file search.** `find:` searches file and folder names under Home (Documents, Downloads,
  Desktop, Pictures and the rest) and any extra folders configured in the settings. It runs in a
  worker thread, shows partial results while scanning, stops when the bar closes, and builds no
  index. Enter opens, Ctrl+Enter opens the folder, Ctrl+Shift+C copies the path.
* **Window switcher.** `win:` lists the open windows with their title and process; **Enter** activates
  the selected one (restoring it if minimized). Launching a classic desktop app that already has a
  visible window now focuses it instead of starting a second instance; launches with arguments and
  packaged apps keep their normal behaviour.
* **Coloured feedback.** Anything the launcher has to tell you now carries a colour and a small dot
  in the footer: green when something is done (**Copied**), amber when it had to work around a problem
  (**Everything not running · built-in scan**) and red for what needs care (a destructive command
  asking for a second Enter, a path that does not exist, a preview that could not be opened). The
  empty list uses the same language: the accent while it is still searching, amber when a problem is
  the reason it is empty.
* **Everything as an optional index.** With **File search engine** set to **Everything** (voidtools),
  both `find:` and the deep search inside Files go to Everything's IPC instead of scanning: every
  drive (or just the folder you are browsing), answers in milliseconds, and Everything's own syntax
  (`*.pdf`, `"exact phrase"`, `!excluded`). No DLL is shipped or loaded, the built-in scan stays the
  default, and it takes over automatically when Everything is not running or does not answer within a
  second, with the footer saying *Everything not running · built-in scan*.
* **Sort the Files list.** **Ctrl + S** (or **Sort…** in the actions menu) opens a sort list with the
  order in use marked: name (A-Z and Z-A), type, modified date (newest and oldest) and size (largest
  and smallest). Folders stay on top, the order also applies while filtering, and deep-search results
  keep their relevance order. **Remember file sort** (off by default) keeps the chosen order across
  closes and restarts; while it is off the order only lives while the bar is open and Files starts
  again at Name (A-Z).
* **Learning from your choices.** Picking an app after typing a few words puts that app first the next
  time you type those same words — even when it was a weak match (`ex` + **Firefox** puts Firefox
  above Excel). One pick is enough, only those words are affected, the pairs live in the mod storage
  (capped at 200, forgotten after 90 days without a pick), and **Learn from your choices** in the
  settings turns it off.
* **Modes as results.** Typing the name of a mode (for example **Open Windows** — also found by
  *windows manager* or *switcher* — **Bookmarks**, **Clipboard History**, **Recent Files**, **All
  Files** or **Commands**) shows it as one more result, like an app; **Enter** switches into that mode
  and fills in its prefix, so the prefixes are optional. A mode row only appears while its feature is
  enabled, and it never filters: `win: chrome` is still how a list is narrowed.
* **The Settings tab is grouped by what each option configures**: Appearance, Behavior, Shortcuts,
  Apps, Search (web search, bookmarks, recent files, learning and the file search engine), Files
  (browser, start drive, remembered sort), Clipboard, Calculator and Sounds. Options that moved
  between sections keep their saved values; the tab shows the defaults until you save it once, so it
  is worth a look the first time.
* **The F1 sheet** lists every shortcut, prefix and filter (including the newer ones: sort, preview,
  pin, the clipboard keys and the mode names) and scrolls with the wheel or the arrow keys when a
  page is taller than the bar.
* **Feedback has a colour**: green when something is done, amber when a problem had to be worked
  around and red for what needs care, with a small dot in the footer and the same tones in the empty
  list and the error bands.
* Disabled features no longer claim their prefixes: `bm:`, `clip:` and the web prefixes (`?`, `g:`,
  `b:`, `d:`, `y:`, `w:`) are only recognized while the matching feature is enabled; otherwise the
  text is searched as a normal query.

## 0.7.1 ([Oct 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/29d1380647b00ebd4049d838db77d2773779aad1/mods/spotlight-launcher.wh.cpp))

* **A chip for every drive.** File mode now shows a chip (with a disk icon) for each of your drives on a **second row**, kept apart from the location chips so the two groups do not read as one list. A chip is added for every fixed and removable drive that is ready; empty card readers, optical drives with no disc and network drives are skipped, so nothing ever raises a "there is no disk" dialog. The row appears only when you have **two or more** drives (with a single drive there is nothing to switch to). The chips are detected automatically, no setup.
* **A "This PC" drives view.** Going up from a drive root — **←** or **Backspace** on an empty box, or **Alt + ↑** — now opens a list of all your drives instead of doing nothing, so you can move between drives with the arrows alone. **Enter** or **→** opens the highlighted drive; each row shows its label and free space.
* **Location chips follow moved folders.** The Home, Downloads, Documents, Pictures, Music and Videos chips now resolve to each folder's real location, so they still work when a folder has been moved to another drive or redirected (for example a `OneDrive`-backed Documents).
* **Switch drives with Ctrl + Tab.** `Ctrl + Tab` cycles forward through the drive chips and `Ctrl + Shift + Tab` backward (the six location chips are left out, since they are a separate idea). `Ctrl + 1…9` now jumps to any chip — locations first, then drives — and typing a path such as `D:\` in the path bar still works.
* **Start drive setting.** A new **Start drive** option (a single drive letter) chooses which drive the file browser opens on the first time you use it in a session. Empty — or a drive that is not available, such as an unplugged USB stick — opens on Home, as before.
* The F1 cheat sheet and the README shortcut tables list the new keys.
* **The F1 help sheet no longer resets the bar.** It now overlays the current view and closing it returns exactly where you were — the same folder and selection in the file browser, or the calculation you were working on — instead of starting over as if the launcher had just opened.

## 0.7.0 ([Oct 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6fcd3d85b84e3caf6c8ff1add265132f272a0735/mods/spotlight-launcher.wh.cpp))

* Added a **Files** mode: browse drives and folders in the launcher with location chips, a path bar, folder history, an actions menu (rename, copy, new folder, terminal, properties, Recycle Bin), filters and image thumbnails.
* Added **deep search** in the current folder and all its subfolders, with results appearing while the background scan runs.
* Added **web search** results with a configurable engine (Google, Bing, DuckDuckGo, YouTube, Wikipedia) and `?`, `g:`, `b:`, `d:`, `y:`, `w:` prefixes.
* Added **Windows Settings** results for common settings pages.
* Added an **F1 help sheet** with all shortcuts, prefixes and file filters, plus a second page documenting the calculator syntax.
* Added the **Open on monitor** setting (monitor with the mouse, active window or primary).
* Added the **File browser** setting to turn Files mode off; the folder button is hidden and Tab goes back to the app list.
* Grouped the settings into **Appearance**, **Behavior**, **Shortcuts**, **Apps**, **Features** and **Sounds**.
* Improved Files performance: metadata is built lazily, very large folders are capped at 5,000 folders and 5,000 files, and image previews decode in the background (network and cloud placeholders are skipped).
* **Live acrylic** now also drives Glass in real time; **Blur strength** applies to Mica and, while Live acrylic is off, to the other effects.
* Removed **Open with** from the Files actions menu.
* Fixed the bar closing after deleting a file or folder, and the acrylic backdrop lingering briefly after the bar is hidden.

## 0.6.0 ([Oct 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c3497a2ea65f5c7e110ce53dcc52de7012342217/mods/spotlight-launcher.wh.cpp))

* Added a built-in calculator: type an expression in the search box and the result appears as a highlighted card and/or faintly inline. Enter copies it, and recent results are kept in a reusable history.
* Added soft interface sounds for opening the launcher, opening/closing the details panel, and typing. Everything is generated inside the mod, so it works offline.
* Added a "Live acrylic (real time)" setting: Acrylic, Frosted and Aurora now follow the background in real time, and Glass keeps refreshing its blur. It can be turned off to use a single snapshot taken on open, which is lighter on the CPU and battery.
* The details panel background now animates together with the panel as it opens and closes.
* Softened the tint of the Acrylic, Frosted, Aurora and Mica effects.
* The Glass effect now follows the "Live acrylic" setting (single static capture when it is disabled).
* Rewrote every setting description and the README in clearer, plain language.

## 0.5.11 ([Oct 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/002d01efc7998c0c2c45cd7f0a44650aef7f3955/mods/spotlight-launcher.wh.cpp))

Initial release.
