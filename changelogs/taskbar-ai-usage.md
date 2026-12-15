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
