## 0.13.1 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e860b4049de9dbdf2e7b131f9d695f8dfebf141f/mods/outlook-refined.wh.cpp))

* Sync with Office: with Skins for Office installed, the new Sync with Office button on the Skins tab gives Outlook and Word, Excel and PowerPoint one skin. A pick in any of them shows in the others.

## 0.12.4 ([Dec 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3f7d59ce62d9ea2d75943eae80fa49c701a36e02/mods/outlook-refined.wh.cpp))

* 18 skins for the new Outlook, the same as in Skins for Office, recoloring the whole window. Pick one from the new Skins tab on the ribbon, or with the new Skin setting. Each skin has a light and a dark version that follows Outlook's own mode, and the skin reaches the Settings and popped-out compose windows.
* Outlook's Moved to and Deleted notices are no longer cut off by the reading pane.

## 0.10.0 ([Dec 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5e9dbbe49db55251a0e896cf78b6468999abca2a/mods/outlook-refined.wh.cpp))

* Picking another account in a draft's From menu moves the draft to that account in the same window instead of opening a blank message; where the organization blocks moving items between accounts, the new message gets the recipients, subject and text written so far. New setting: Switch From in place.
* The readme now opens with what the mod does, followed by a short note on Analytic Endeavors, who made it, with a link to its website.

## 0.9.1 ([Dec 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/61116a2f1ce703ae72ab03ef000620b80f366572/mods/outlook-refined.wh.cpp))

* Snooze choices: Outlook's snooze menus (the right-click Snooze flyout and the ribbon's Snooze button) now offer Later today, Tomorrow AM (9:00 AM), Tomorrow PM (1:00 PM), This weekend (Saturday 9:00 AM), Next Monday and Next Tuesday (9:00 AM), and Choose a date. "Next" means the next one after today. The new Snooze choices setting turns it off. Times follow Outlook's 12 or 24-hour clock, a choice a week out shows its date, and late in the day, when Outlook leaves out Later today, the choices take the presets' place. A message open in a window of its own keeps Outlook's presets.
* The whole mod now works in any Outlook display language and with a 24-hour clock: the folder pane, Favorites groups and counts, compose buttons, the Other inbox card, the agenda, the reading pane and print layout, and every calendar tweak (account rows, compact time zones, event times, overlap cascading and merging). It used to rely on English labels.
* Still English only: the compact blocked-content bar (Outlook's English notice), print's handling of quoted-reply headers and the "+2 others" recipient chip, "Hide 'Add account'" on its own, and hiding the agenda's "Microsoft Teams meeting" location.
* The calendar's month name is no longer covered by the new date selector arrow when the calendar pane is narrowed, and the longest month names still fit, with the month expanded or collapsed.

## 0.7.0 ([Nov 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ed8c3d55fbc5176147fbf0dcd155757337628d73/mods/outlook-refined.wh.cpp))

* Shift+right-click any folder, then Color..., to give it one of Outlook's own 15 folder colors. This works in Favorites and in the account trees, including shared mailboxes, where Outlook offers no color. Each color uses its light or dark shade to match the theme, and Automatic gives back Outlook's color.
* Account labels also apply to shared mailboxes, matched by their address.
* The Favorites heading is no longer replaced by the primary account's label.
* American spelling in a setting label ("gray").

## 0.6.5 ([Nov 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/63b4770b5de06f02844e2d0e9cb283d281dd8819/mods/outlook-refined.wh.cpp))

* A changed setting now reaches open Outlook windows the next time you switch to them, with no restart.
* With "Calendar, times on event tiles" on, a meeting that is about to start keeps its title on its tile. Outlook adds a row holding only the Join button before the title, and that row was taken for the title, so the tile showed only "Join".
* Stop the calendar's month and year label clipping when the navigation pane is narrowed. The button carries a 20px left indent on top of its own padding, which at a 180px pane leaves it 91px while the longest labels need 104px, so the text was cut off mid-word under the header's hidden overflow. Dropping the indent gives the button 111px and the label fits at every pane width the mod allows.
* Double-clicking an event in a merged tile opens it, and the merged tile shows how long each event runs.
* Right-click and double-click on a row of a merged tile act the way they do on an Outlook event tile.
* The readme says where to turn on the agenda, the month grid and the Other inbox card.

## 0.6.2 ([Nov 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/87d003102cd41f3f7d71e51b44ab84ce8a0f1d7f/mods/outlook-refined.wh.cpp))

* Credit the author in the readme, with a link to their site.
* Align the agenda and its divider with the favorites list above them. The agenda was positioned against the navigation pane while the list sits inside Outlook's own scrolling container, so the two halves of the pane never shared an edge.
* Give the folder names back 18px. The element holding the folder tree reserves a scrollbar gutter while its own overflow is hidden, so nothing is ever drawn in it; releasing the reservation takes the pane from 163px of usable width to 181px on a 197px pane and leaves 8px on both sides.

## 0.6.1 ([Nov 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e4a1aeceacc4da99b4b2f1848ef84b6655ee5250/mods/outlook-refined.wh.cpp))

* Favorites collected by the Outgoing and Junk groups are labelled with their own account when no other account has a favorite of the same name. They were labelled with the primary account.

## 0.6 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/990c27e145efb3be3be4a934663578ea209ed651/mods/outlook-refined.wh.cpp))

Initial release.
