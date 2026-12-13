## 0.24.2 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a978e1990dc399da486a2f3ae4b69a04f89af09f/mods/snap-sentry.wh.cpp))

* Fixed a rare case where cleanup could send a newer screenshot to the Recycle Bin.
* Keeps the screenshot if its Recycle Bin path would be too long.
* Clears empty recycling folders when it starts watching a folder.

## 0.24.1 ([Nov 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/63d4c4446923e66196601f466bfa7e844e93245f/mods/snap-sentry.wh.cpp))

* Shorter, simpler descriptions for every setting. The details are still in the readme

## 0.24.0 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bdcfeae3c89b790c4ede7aefb587e06ba091bd23/mods/snap-sentry.wh.cpp))

* Optional small picture of the screenshot in the notification
* Optional line showing the folder the screenshot was saved in
* Choose what clicking the notification does: copy, open the screenshot, open its folder, or keep it without copying. A click never deletes
* Any of the three buttons can be hidden
* One button (Keep, Copy + delete, or Delete) can be highlighted, and the fallback dialog starts on that choice too
* The fallback dialog's title bar follows dark mode
* The log says why the dialog was used instead of a notification, and why a picture was left out, without file paths

## 0.23.0 ([Nov 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/af08e3162218984b6e83d0f10f3738e63ab94795/mods/snap-sentry.wh.cpp))

* 0.23.0: The notification no longer leaves a Start Menu shortcut or a registry entry behind. SnapSentry's name and icon now come from a temporary entry that Windows discards at sign-out.
* Windows keeps your notification banner and sound settings for SnapSentry when the mod is disabled or updated.
* Screenshots are renamed as soon as they appear, before the popup, so other tools watching the folder see the final name right away.
* Screenshots you keep are renamed too.
* When the window in front has no title, the program's name is used instead of skipping the rename.
* New "Name by time only" setting, which names each file with just the timestamp.

## 0.22.0 ([Oct 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/aa98356ec7e6636ffed55ee598f18d6d9bdad12b/mods/snap-sentry.wh.cpp))

* Before deleting or recycling a screenshot, SnapSentry now checks that it is still the same file with the same contents it copied. A file replaced or edited during the countdown is kept.
* Each new screenshot is copied straight away instead of waiting behind earlier countdowns. Popups still appear one at a time.
* Renaming uses the window that was in front when the screenshot appeared, not when it was processed. If another program briefly holds the new file, SnapSentry waits a moment for it rather than skipping the rename.
* Clipboard writes use a proper owner window and retry briefly when another app holds the clipboard.
* File and Path modes no longer offer a Delete button, since the clipboard still points at the file.
* Very large images are left alone, and the number of screenshots waiting at once is limited.
* New Capture sessions option: start a session from the tray icon or Ctrl+Alt+F8 (any of F1 to F11), then review, include or leave out, reorder and caption the screenshots, and export them as a packet of numbered copies with a contact sheet and a Markdown page. Export runs in the background, and session screenshots are never deleted.
* The readme now notes that Windows forgets a "notifications off" choice for SnapSentry when the mod is disabled or updated.

## 0.21.3 ([Oct 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/57d182b9e16e49ebcce006c381dc3331caaded78/mods/snap-sentry.wh.cpp))

* A screenshot taken just as settings change now follows the new settings instead of being skipped.
* A screenshot still waiting when you change the watched folder is now skipped instead of being handled under the new one.
* Turning the notification on while a screenshot is being handled now shows it instead of the dialog.
* A duplicate that was kept is remembered, even if the earlier copy was edited, so a later identical screenshot is still caught.
* The readme now shows renaming, duplicate removal and the Markdown path in action.
* The log now notes when a screenshot can't be checked for duplicates.
* Tightened a few loose ends.

## 0.21.2 ([Sep 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b69a191a8b6059d3f3a929a4e4e7526c9bc06f45/mods/snap-sentry.wh.cpp))

* Bug reports and feature requests now go to the SnapSentry issues page on GitHub.

## 0.21.1 ([Sep 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e79dd48287abe987ba9e3869db2ca45983891469/mods/snap-sentry.wh.cpp))

* Added an optional setting to remove duplicate screenshots. When the same image is captured again, the extra copy is moved to the Recycle Bin so the folder does not fill up with identical shots. It is off by default.
* Only exact, byte-for-byte duplicates taken during the current session are removed, and only while SnapSentry is set to copy the image itself. Files that were already in the folder are left alone.
* A removed duplicate always goes to the Recycle Bin so it can be restored, even when normal deletion is set to permanent. The earlier copy is kept, and SnapSentry confirms it is still there before removing anything.
* The log now records the outcome for each screenshot: copied, kept, recycled, skipped, or deleted.
* Screenshots are still copied to the clipboard when Windows cannot show a notification.
* Fixed a watched folder being ignored when its path had a stray space at the start or end.

## 0.18.8 ([Aug 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d2af22192847759b3de9d7df43f2364b75331c58/mods/snap-sentry.wh.cpp))

- When a multi-page or animated image is kept instead of deleted, a notice now says so. Before, that only appeared in the log.
- More reliable folder watching on network or sync-backed locations that don't deliver change notifications.
- Copies large images using less memory.
- Deleting to the Recycle Bin works again for a watched folder whose path ends in a separator. The composed path was not in the form the shell accepts, so the delete failed and the file was kept.

## 0.17.3 ([Aug 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fa893122b9e544bd3605075f8fed427f84e6141a/mods/snap-sentry.wh.cpp))

* Recognizes .tif, .tiff, and .jfif images in a watched folder, alongside the PNG, JPEG, BMP, GIF, and WebP it already handled.

## 0.17.2 ([Aug 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f863c7afea97a688a83ef22cc951a99b9d5111d0/mods/snap-sentry.wh.cpp))

* The watched folder is described as your own to pick, in the mod description, the readme, and the folder setting.
* Shorter settings descriptions.
* New readme screenshot showing a renamed capture in the notification.
* Fixed a stray colon in a setting description that broke the settings YAML.
* Says what happens when SnapSentry's notifications are turned off in Windows.
* The Recycle Bin note covers automatic deletions, not just the popup buttons.
* Names the Start Menu shortcut and registry entry the popup leaves behind.

## 0.16.0 ([Aug 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e9237a6f4eb990817987ed34d41c00842f43dadd/mods/snap-sentry.wh.cpp))

Initial release.
