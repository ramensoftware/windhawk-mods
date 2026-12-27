## 2.2.0 ([Dec 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a66473f67f2ee8b02f63416342466b291d8ee58a/mods/siri-plus-launchpad.wh.cpp))

* **New Siri theme**, now the default: two glasses measured on the macOS 27 Siri, with living colors, a hairline of light and a soft shadow. Glass buttons are off and the menu selection is blue by default. What you already set stays.
* **Siri's sphere, sounds and cards:** a lens of light that follows your voice, a ring of dots while it thinks, sounds for listening, thinking and answering (with their own volume), a compact weather card, and a redesigned conversation, Apps and Files.
* **Menus that glide:** one highlight moves smoothly from row to row with the mouse, in menus, results and power options.
* **Clipboard as on macOS 27:** each copy shows its app, type and time, with a copy button; *Clear History* in **⋯**. Copies stay 8 hours by default.
* **Preview what you copied:** right-click → *Preview* shows the whole text or the larger picture. It can open with a click instead (*Preview with*), and each kind can be turned off.
* **Drop:** a copy button on every item, files included, to paste them in a folder or a chat. With the Mac OS 27 Finder Bar, the shelf opens from its desktops pill.
* **Weather:** the right city (São Paulo is São Paulo), and as many days as you ask for, up to 7: *weather in São Paulo for the next 5 days*.
* **Hey Siri:** answers from the first call, without clicking the microphone first, and with the settings open.
* **Last conversation in the categories menu:** optional, off by default.
* **Spoken replies** are now on by default: what you ask by voice is answered aloud, with a Windows voice. *Spoken replies → Off* turns them off.
* **AI voice:** long answers are no longer cut short.
* **Privacy and safety:** each AI key is only used with the service it was given for; the Drop's list and pictures and the phone's files are kept in your own user folder; backup, reminders and keys survive a failed write.
* **Other fixes:** reminders for other days show their date and keep the hour across daylight saving; `-2^2` is `-4`.

## 2.1.0 ([Dec 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a55b7f74b8564ff39c8539c8ad983ce130c54e9b/mods/siri-plus-launchpad.wh.cpp))

* The settings' scroll bar and the page dots beside the apps can be dragged. Touchpads scroll smoothly in the apps' grid, and touchpad drivers that scroll with scroll-bar messages now work too.
* New option: a shortcut of your own that opens and closes the launcher from any program (none by default).
* New option: Original Siri can open with Applications already shown.
* Tabs can be reordered: right-click a tab → Move left / Move right.
* New option for docks that hide when Windows' Start or Search comes up (such as Nexus Dock): the Windows key alone opens the launcher without Windows activating Start or Search behind it.
* An HTTP 403 from the AI service now explains that it usually comes from the country or the network, not the key, and points to Windows voice typing, which needs no key.
* App icons that Windows returns without color while its icon cache is busy are requested again and replaced.
* New option: Mac-style icon tiles. Every app's icon becomes a rounded-square tile. Square icons and round (Android) icons fill the tile, and logos sit on a tile that is automatic, light, dark, a custom color or the icon's most common color. Off by default.
* The mod's page and its Help link to the Windhawk Mods by Thiago Discord server.

## 2.0.1 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8026b3a18cd04cca3a455e32562671dc6bb261c5/mods/siri-plus-launchpad.wh.cpp))

* Turning on the Drop shelf in the launcher's own settings now works at once: dragging a file to the top of the screen or shaking it opens the shelf. Before, it only started after the setting was changed in Windhawk.
* Turning on the Phone category in the launcher's settings shows the phone's notifications at once.
* A new icon size set in the launcher's settings reloads the icons sharp at that size, without closing the launcher.
* The What's new card no longer opens again for a fix release.

## 2.0.0 ([Dec 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/52318df729c9adbf98d0be23be6ba7e172d6dc1b/mods/siri-plus-launchpad.wh.cpp))

* Voice: the microphone in the bar, a voice shortcut (Alt+Space by default) or "Hey Siri" / "Oi Siri" (Windows' offline recognizer, off by default, with a sensitivity setting). An AI with the user's own key (Groq, Gemini, OpenAI, Mistral or another OpenAI-compatible service) or Windows voice typing writes what was said.
* Voice commands: open, close and switch to apps; open folders and find files; timers and reminders; media keys (pause, next, previous); shut down, restart and hibernate with 5 seconds to cancel; quick actions; the weather.
* Timers and reminders: kept on this PC; while a timer runs, a Windows notification counts down (or a pill in the theme's colors); when it's due, a notification stays on screen with a sound.
* Conversation with Siri: a card that answers with the same AI and can run what is asked; a side list of kept conversations, or an anonymous mode that keeps and sends nothing about the PC.
* Spoken replies (off by default): a Windows voice (offline) or a natural AI voice.
* Weather card with the next hours and 7 days (Open-Meteo, only when asked).
* Previews of pictures, videos, songs, PDFs and Office documents; the Drop shelf at the top of the screen.
* Smoke glass theme (replaces the Siri gradient theme; its users move to Smoke glass).
* Help section in the settings panel: an index, its own search, a 5-minute start, the free Groq key step by step, and a voice and microphone test. A one-time card shows what's new after installing or updating.
* The AI key is stored encrypted for the Windows user (DPAPI), never in Windhawk's settings, a log or a backup.
* Fixes: the glass no longer keeps the color of a closed window; busy AI services (503) are retried; Whisper's hallucinated "Thank you." on silence is ignored.

## 1.3.0 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/039477d3c35bbc563d7fb23074499391aaa47425/mods/siri-plus-launchpad.wh.cpp))

* **Themes reorganized**: Glass (clear glass, as in the Mac OS 27 Finder Bar), Liquid glass and Custom glass, plus Light, Siri, Dark and OLED. Each theme keeps its own customization right under it in Appearance, the panel only shows what applies to the chosen theme and mode, and *Restore theme defaults* brings a theme back to how the mod comes.
* **Glass buttons**: buttons, tabs, shortcut keys, menu icons and the settings controls drawn as clear, polished glass (can be turned off).
* **Animated backlight** (off by default): a colored glow around the bar, the results box, the menus and the buttons, with 1 to 5 colors turning around them and an intensity setting.
* **Chrome details**: an animated chrome border around the bar, the box and the menus (on by default only on OLED) and a chrome ring on the settings button under the mouse. They work on every theme: graphite on light surfaces, and still in Fullscreen. Both can be turned off.
* **Every selection in every theme**: Glass, Colored, Frosted color and Two colors blended, with their colors, for the menus **and the search results** (the result under the mouse and the one Enter opens), instead of a dim veil.
* **OLED starts deep black**: no glass effect and no backlight by default.
* **Text size of the results**: 80 to 160 % (Apps and icons); rows grow with bigger text.
* **The settings window's own look**: follow the theme, or a light or dark glass of its own with its own blur and transparency (Backup and defaults).
* **macOS-style alerts**: backup and restore messages and confirmations (also "already exists, replace it?") are drawn inside the launcher, in the settings window's look, instead of Windows message boxes.
* **Floating mode**:
  * The results box can open on mouse over.
  * Files and Clipboard stay open with nothing typed: recent searches, copied items, or a line saying there are none yet.
  * Applications gets the app tabs (All, the categories and your own tabs) in a row under the categories, and the first row of recent or most used apps, as in Original Siri.
  * Several selected apps can be put in a tab, added to a tab or removed from it at once.
* **Search ignores accents** (on by default, can be turned off): "acao" also finds "ação" and the other way around, in apps, files, actions and the other categories.
* **Phone category (Phone Link)**, off by default, in its own settings section:
  * The linked phone (battery and connection) and its notifications as they arrive.
  * Shortcuts to Messages, Calls, Photos and Send files.
  * Notifications can be cleared one by one or all at once, and they scroll inside the box when there are more than it shows (1 to 10).
  * Ctrl+5 opens it in Original Siri.
  * Everything is read on this PC only; nothing in Phone Link is changed.
* **Fixed**: Glass and Liquid glass no longer look smudged; they blur the background themselves in every mode.
* **Fixed**: lowering the glass transparency no longer turns the glass smoky.
* **Fixed**: Light performance mode no longer looks yellowish over light wallpapers.
* **Fixed**: the Glass effect option now works on Dark and OLED.
* **Fixed**: Liquid glass now bends all four edges.
* **Fixed**: in lists with a remove button (Clipboard, Phone), the hover highlight no longer covers the button or the scroll bar.
* **Fixed**: the Phone tab was missing in Floating and Window modes.
* **Fixed**: the "Recent searches" title was cut off in translated languages.
* **Fixed**: folders and tabs could be lost on PCs with very many apps in portable Windhawk.
* **Fixed**: a Ctrl+click on empty space could crash Explorer.

## 1.2.0 ([Nov 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a93589dee0307dd5b6f697293cf296e6b55bdb30/mods/siri-plus-launchpad.wh.cpp))

New

* Custom liquid glass theme: your color (black to start with) solid at the top, thinning out smoothly into clear glass, with a fine line of light along the bottom edge. Its own settings: color strength at the top, how far down the color goes, the glass color, and the selection color in menus.
* The app list follows installs and removals by itself (installers and Microsoft Store apps), without turning the mod off and on.
* Keeps working right after a Windows update: when the symbols for twinui.pcshell.dll aren't available yet, the launcher still opens with the Windows key and the Start button in a temporary way, and goes back to the normal hook the next time the mod loads with the symbols available.

Changed

* Stronger refraction: above 60 % the liquid glass edge gets wider and deeper. The default is now 70 %.
* Glass themes start with the Liquid glass style.
* The background blur chosen in the settings panel is now kept for each theme, like the glass transparency.
* The selection color in menus also works in the Custom liquid glass theme.

Fixed

* A newly installed app only showed up after the mod was turned off and on.

## 1.1.0 ([Nov 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/180c307cae12a0c45412f9394ff035f6a67a7ab9/mods/siri-plus-launchpad.wh.cpp))

New

* Search everything (Original Siri): typing in "Search" lists apps, actions, folders and files together in one list, like Spotlight. "Show all" opens the category with what you typed. Can be turned off.
* Windows Settings in the search: about 60 Settings pages (Display, Startup apps, Personalization, Windows Update, Wi-Fi...) are found by name or by what you would type to look for them, and open with Enter. They follow the Actions tab being on.
* Right-click a file or folder found by the search: "Open file location" shows it in File Explorer.
* Calculator: type a calculation (2+2, 15% * 80, (3+4)^2) and its result shows first; Enter copies it. Start with = or calc to always calculate (=5-3). Can be turned off.
* New settings window in the style of macOS System Settings: it grows out of the bar, its content comes in step by step, and it switches off in place like an old TV (CRT) when closed. A search field sits on top of the sections.
* Settings reorganized into 12 sections (General, Appearance, Custom theme, Search, Siri bar, Results size, Window and Fullscreen, Animations, Keyboard shortcuts, Apps and icons, Performance, Backup and defaults), with group titles and a short description for every setting.
* Settings that have no effect with your current choices are dimmed in gray, say why, and turn blue again when they can be used; whole sections (such as Custom theme) dim the same way.
* Glass style: Translucent glass (flat glass with a soft live blur, light on the PC) or Liquid glass (the background bends at the edges, Floating and Original Siri modes); the description follows the choice.
* Performance: Light mode works with any theme (no liquid glass, no live blur, no blur behind menus, no shadows, at most 60 fps, calmer animations), a frame rate limit, and an experimental option to draw with the processor instead of the graphics card.
* Clear glass theme: the selection in menus can be Glass, Colored (like macOS) or Frosted color, with a color of your choice.
* Floating power button: left or right of the bar.
* Create desktop shortcut in an app's right-click menu (also for several selected apps).
* Floating mode: the category icon in the bar turns into a back arrow, as in Original Siri.
* The "..." button turns into a soft gear under the mouse.
* Blinking text cursor in the bar and in the settings search.
* Simplified Chinese (follows Windows, or pick it in Language).

Changed

* A single "Change icon..." option: it opens your icon folder (asked for the first time). The single-file picker was removed.
* New defaults: Siri bar height 96 px; floating power button off. Users who changed these keep their values.
* Settings that only apply to some modes say so in their description, in Windhawk's settings too.

Fixed

* Clear areas of the glass let the mouse through, which made the settings button and the result rows slow to respond or skip; they now answer right away.
* Folder, file and color pickers are no longer covered by the launcher or its glass.
* Backspace with an empty search no longer switches to Applications.
* Faster drawing: shadows, gradients, settings reads and the blur behind menus are cached, and the settings rows are only rebuilt when they change.

## 1.0.0 ([Nov 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/91b08e11456122862911513f39e4ca8f79542c49/mods/siri-plus-launchpad.wh.cpp))

Initial release.
