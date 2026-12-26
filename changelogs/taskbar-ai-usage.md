## 1.0.5 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/70dea6595be165d43a9a455a6cdbd70040252f58/mods/taskbar-ai-usage.wh.cpp))

* Antigravity CLI: the hidden runs no longer let the CLI's updater open a console window that took focus from full-screen games, and automatic runs wait while a full-screen app is active.
* Antigravity CLI: it is also found when installed with WinGet.
* Antigravity CLI: when it can't read the quota, the flyout says why, for example that the CLI needs you to sign in. After repeated failures it is tried less often until it works again.
* Antigravity: if the app doesn't report the Gemini quota, the mod asks the CLI when you allowed it and adds its Gemini quota if the rest agrees with the app. Otherwise it says that Gemini wasn't reported, and also when the CLI may be signed in to another account.
* Antigravity: an older reading no longer replaces a newer one, switching between the app and the CLI no longer raises an alert unless the same quota window crossed the threshold, and with the app closed, CLI readings no longer show a plan badge that may belong to another account.
* **Find accounts** and **Rescan** also add Antigravity when its app, IDE, VS Code extension or CLI is installed. If you already answered that question, use **Rescan** to add it.
* Antigravity: another editor is no longer taken for Antigravity because of a workspace or user folder with that name.
* Notifications: after you sign in to Windows, new ones show the mod's name and icon again instead of an internal ID. The mod's earlier notifications are cleared before the first new one after each sign-in.
* The "+" tile no longer keeps saying that the stored settings could not be read after they are saved again.
* Claude: accounts that keep being rate-limited no longer retry at the same moment.

## 1.0.4 ([Dec 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5539763901bfc0b5c2b2101372b7c41963564224/mods/taskbar-ai-usage.wh.cpp))

* Important for Antigravity users: the mod no longer signs in to Google or calls Google's internal quota API, which Google says can get accounts flagged. It reads the quota from the running Antigravity app or, if you allow it, the Antigravity CLI. A sign-in saved by 1.0.3 is revoked and deleted when 1.0.4 loads.
* Antigravity on a paid plan (Google AI Pro): the Gemini and Gemini weekly meters show again.
* Antigravity: when the app doesn't answer, the flyout offers the Antigravity CLI, or links to its install page if it isn't installed. After the app closes, the last reading stays, marked as stale.
* Antigravity: image, lite, autocomplete, embedding and similar models no longer count toward the Gemini meter.
* Antigravity: additional quota rows that repeat a meter already shown (such as the Orchestrator entries, which use the Gemini quota) are hidden; the others show the app's model names instead of internal identifiers, and a long name no longer squeezes the flyout's bars.
* Antigravity: unused pools show "Not yet started" instead of "Reset time unavailable", and the account editor explains that a Gemini limit Google doesn't report leaves its arc empty.
* Remote Desktop and display changes: the settings window's taskbar button keeps its icon, and its layout no longer shows stale copies of controls while moving.

## 1.0.3 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e08c9769e04e12187c90c3dfd84bd2eb9348cab4/mods/taskbar-ai-usage.wh.cpp))

* Antigravity: newer Antigravity versions keep the local server's token off its command line, so the quota showed as unavailable. The mod now reads the token from the discovery file the server writes, and only from a file that names the same process (approach from Taskbar AI Quota Bars 2.28.0 by Cleroth).
* Antigravity: a quota bucket that reports a reset time but no remaining fraction now counts as used up instead of disappearing from the flyout.
* Antigravity sign-in: the account request uses the platform value Google now requires, so the quota includes Gemini again and the plan name shows. A refused subscription no longer asks to sign in again.
* Antigravity: new per-account option "Use the Antigravity CLI when the app isn't running" (off by default) reads the quota with `agy usage` when only the CLI is in use.
* Taskbar at the top, left or right: the flyout opens away from the taskbar, and on a left or right taskbar the tiles stack vertically. Moving the taskbar rebuilds the tiles.

## 1.0.2 ([Nov 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8f087f9652d831e96376083d1f795e987f0c2662/mods/taskbar-ai-usage.wh.cpp))

* Claude rate limits (HTTP 429): the first two without a usable `Retry-After` retry at the selected interval, then the wait grows in five-minute steps up to 15 minutes. Waits sent by the server are honored, the streak survives reloads, and a successful reading resets it.
* Default flyout material in dark mode: the wallpaper color is now blended over a dark base, so the card keeps a steady dark tone as the wallpaper changes. Light mode is unchanged.
* The "+" setup tile has an accessible name ("Add an AI account").
* Removed dead code, unused strings and legacy paths.
* Fixed a Spanish string.

## 1.0.1 ([Nov 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f4350f743d2adcf3fa2efe4c869ad6d9feaf0126/mods/taskbar-ai-usage.wh.cpp))

Initial release.
