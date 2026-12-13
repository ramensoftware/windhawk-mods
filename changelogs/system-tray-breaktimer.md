## 0.2.3 ([Dec 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/56cedc6ea3a869b06fc9ee8c52685b702d5aa02f/mods/system-tray-breaktimer.wh.cpp))

- Added **Start work intervals on the next whole minute**, disabled by default. With this option off, a fresh work interval starts immediately. With it on, the tray shows **S** until the next whole minute, then starts the full interval.
- Applied the selected start mode consistently to Unpause, Reset, Skip Break, closing the break window, completing a break, and returning from an automatic pause.
- Added support for changing the start mode while the mod is running. Changing it during work or Standby starts a fresh interval in the new mode. During a break, the new mode applies afterward. A paused timer stays paused.
- Changing **Break every** during Standby immediately updates the upcoming work interval and its tooltip, while keeping the same whole-minute start time. An already running work interval keeps its current deadline.
- Changed the default for **Monitor idle time** to off. Existing installations retain their saved settings.
- Added **Idle time (minutes)**, with a default of 5 minutes. This controls how long the keyboard and mouse can remain inactive before the timer pauses. It must be at least 1 minute and shorter than the **Break every** interval. If the value is too high, the mod uses one minute less than the work interval. This setting is ignored when idle monitoring is off.
- Improved idle detection. Idle checks run independently of whole-minute alignment and tray countdown updates. Successful readings schedule the next check for when the idle limit can be reached, reducing unnecessary checks. Failed readings retry after one second, and an idle pause checks every second for your return.
- Rewrote the description and help text in clearer language, including an explanation of every setting. Updated the preview image to show that Standby is optional, and added a recommendation linking to the **Always show all taskbar tray icons** mod.
- Updated the author name and GitHub profile link to **hyobd**. This is still the same GitHub account.

## 0.1.8 ([Nov 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9bf6636b4044a0a18d75174ff84f2e478ebb81f7/mods/system-tray-breaktimer.wh.cpp))

Initial release.
