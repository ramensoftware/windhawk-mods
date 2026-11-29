## 2.28.0 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d1352416b601121a8f682376f0955e539a7ed243/mods/taskbar-ai-quota.wh.cpp))

**Pace and projections**
- Add a Work days only setting that counts pace and projections of weekly and monthly quotas over your work days.
- Improve the projection line to read "At this rate", keeping it on one line in more languages.

**Details flyout**
- Add time span settings for the flyout's weekly and monthly charts; pointing at a quota row now zooms its chart to 24 hours each side of now.
- Fix the first click on the flyout's buttons only closing it while another window was active.
- Fix the flyout's sign-in hint to point at the account instead of its bars.
- Fix the details flyout opening off the screen on top taskbars with the new taskbar layout of Windows 11 26H2 (26300.10075).

**Accounts**
- Add polling of hidden accounts at their own interval, every hour by default.
- Add each account's usage and time to reset to the Accounts page, hidden accounts included, and its usage to the Show on taskbar menu.
- Fix an account showing the previous sign-in's usage after signing out or signing in again.
- Fix an account with a hidden identity showing nothing on the taskbar when signed out or failing before its first reading.
- Fix rare cases of renaming an account losing or overwriting a stored sign-in.

**Polling**
- Improve retries after rate limits that name no wait: they follow the poll interval and back off, instead of retrying every two minutes.
- Improve saving settings the bars don't depend on, such as the poll interval, to leave the taskbar bars in place.
- Fix a due retry sometimes waiting for the next scheduled poll.

**Notifications**
- Add a notification when a taskbar quota reaches its limit, in addition to the one at your threshold.

**Usage history**
- Improve Anthropic extra usage with a spending limit to draw one budget line that also names the dollars spent.
- Fix usage history leading with the regular weekly quota for accounts that show only the Fable weekly bar.

**Settings**
- Improve Settings to show dependent options only while they apply, instead of greying them out.

**Antigravity**
- Fix Antigravity reading "not running" while newer app builds run.
- Improve Antigravity's error to say its quota is unavailable when the app runs but can't be read.

Note: the mod is renamed Taskbar AI Usage Quota; settings and sign-ins carry over. Hidden accounts are now polled, every hour by default; Settings > Behavior > Hidden accounts changes that or turns it off.

## 2.21.2 ([Nov 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f5ea1a16e2eaa9677ded54fae897752525e0a323/mods/taskbar-ai-quota.wh.cpp))

- Add a chart for Anthropic extra usage to the details flyout, with its monthly reset time, pace and projected limit time.
- Add an Extra usage chart setting to chart it over the month or the weekly window, or keep the bar.
- Add the pace mark to the Anthropic extra usage bar, and the reset time and projection to its notifications.
- Improve the Gauge % tile style to show a gauge for each quota.
- Improve the details flyout to list Anthropic's free resets by kind, each with its count and next expiry.
- Improve reset times a week or more ahead to show the date instead of the weekday.
- Fix Claude's renamed Max and Ultra plans showing their old names.
- Fix settings being replaced by defaults when they fail to load.
- Fix the details flyout opening on another screen, cut off or away from its bars near an end of the taskbar.
- Fix taskbar buttons' right-click menus opening too far left with the bars on the Left side.

## 2.18.1 ([Nov 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ad20837f5bc018842c571112b1e60019e831e4a4/mods/taskbar-ai-quota.wh.cpp))

**Taskbar**
- Add eight tile styles: usage graph, segmented ring, concentric rings, gauge, clock pies, rounded square, headline % and quota matrix.
- Add provider logos as account identity, with number badges for accounts that share a provider.
- Add a Position setting for where the bars sit on the taskbar, and support for left and right taskbars.
- Add warning marks on accounts while their provider's status page reports a problem.
- Improve clicks: click a column to refresh it, and right-click it to hide the account or open its history.

**Details flyout**
- Add a details flyout on hover, replacing the tooltip, with usage charts, reset times, pace and when each limit is projected to run out.
- Add model and extra limits, the Claude plan, free resets and Antigravity's other quotas.

**Usage history**
- Add usage history, recorded on this PC and on by default.
- Add a history window that charts accounts together, overlays the previous week and exports CSV.

**Providers**
- Add GitHub Copilot support for its monthly AI credits.
- Add OpenCode Go support with its 5-hour, weekly and monthly limits.
- Add Antigravity's Gemini Argon weekly quota.

**Sign-in**
- Improve sign-in with a window to open or copy the link, Anthropic sign-in without pasting a code, and one-button Copilot sign-in.
- Improve sign-in security by never following HTTP redirects.
- Fix a new sign-in being overwritten by a token refresh that was already running.

**Settings and notifications**
- Improve settings with a redesigned window and a live taskbar preview.
- Add a custom usage color palette and a choice of window material.
- Add notification levels; notifications now show under the mod's name, include the projected limit time and open the provider's dashboard.

**Languages**
- Add German, Spanish, French, Japanese, Portuguese (Brazil), Russian and Chinese translations.
- Improve numbers to follow your Windows regional format.

**Fixes**
- Fix duplicate polls, duplicate notifications and lost sign-ins when Explorer runs extra processes.
- Fix a possible Explorer crash when the mod is disabled while a link opens.

Note: settings and sign-ins carry over, and the mod is renamed Taskbar AI Quota. Usage history recording is on by default; samples stay on this PC, and Settings > History turns it off.

## 1.6.5 ([Sep 17, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c037cba16d2734813aab18acabc5302060439454/mods/taskbar-ai-quota.wh.cpp))

- Fix quota bars not appearing on newer Windows 11 taskbars.
- Fix Anthropic extra-usage amounts and unlimited detection.
- Fix OpenAI credits-only quota reporting.

## 1.6.2 ([Sep 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0a4b26cb2cb709280cbafe70422c4f9aefce092b/mods/taskbar-ai-quota.wh.cpp))

- Add OpenAI credits bar: balance shown against a per-account max, with thresholds and notifications
- Add option to show $ or credit amounts on extra-usage/credits bars instead of percentages
- Fix Anthropic extra-usage bar vanishing at the start of each monthly cycle
- Hide extra OpenAI rate limits (Codex Spark, gpt-reserve) behind one opt-in toggle

## 1.5.8 ([Aug 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d8be922fa99b327d58f6085971c84cfea5863f47/mods/taskbar-ai-quota.wh.cpp))

- Add a new settings system (Right Click taskbar -> Settings) with account management and display controls.
- Add Google Antigravity quota support through its running local app or CLI session.
- Add per-account quota selection, Anthropic Fable and extra-usage bars, pace ticks, compact labels, percentage alignment, and visual previews.
- Improve monitor selection, DPI rendering, tooltip readability, and taskbar layouts.
- Fixed minor bugs and rare crashes (harden OAuth, HTTP retry handling, taskbar lifecycle)

Note: existing Windhawk settings are imported automatically, and stored credentials are preserved.

## 0.10.3 ([Jul 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bb827ab3f6f8cd2dfa0348865e30cb50c3f99fdc/mods/taskbar-ai-quota.wh.cpp))

- Fix tooltip hover being inconsistent (occasionally not showing or not dismissing)

## 0.10.2 ([Jun 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3b5be7d2026357e86981da619e48f0e58af30ecf/mods/taskbar-ai-quota.wh.cpp))

- Built-in OAuth: the mod now signs you in to Anthropic and OpenAI through your browser instead of reading CLI credential files. Tokens are stored encrypted and refreshed automatically. Sign in / Sign out from a column's right-click menu.
- Show/hide individual accounts from the right-click menu.
- Fix: bars no longer overlap the clock/tray on a cold start.
- More robust sign-in and token-refresh handling.

Note: accounts are now just provider + label, so re-check your account settings after updating.

## 0.9.2 ([Jun 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c780b0a668666da572a14c43a7e8f8f22f84cb5d/mods/taskbar-ai-quota.wh.cpp))

Adds a "Bar mode" setting to show remaining quota instead of used

## 0.9.1 ([Jun 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/abc86d1f587043340096e5fafc9019caa29cc2e7/mods/taskbar-ai-quota.wh.cpp))

Initial release.
