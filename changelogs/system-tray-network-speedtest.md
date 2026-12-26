## 1.1.1 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fa8fd8ac3c15b3a944a571f020d7ef6d3a121c6a/mods/system-tray-network-speedtest.wh.cpp))

* New history button next to the close button: opens the test history without finishing a test. If a test is running, it is canceled and not recorded.
* Copy several tests at once: tick the box that appears when you point at a row, then click Copy. With nothing ticked, Copy takes the newest test.
* In the history, Space ticks the focused row and Enter opens its result page.
* Holding Enter or Space no longer activates a control repeatedly.
* The Copy button is wide enough for its "Copied" label.

## 1.1 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e6e9d8a839eb83ea4732cd4d32059d48db98ccf8/mods/system-tray-network-speedtest.wh.cpp))

* The flyout now finds the Speedtest CLI on its own: the path in the settings, a file you select, or winget's package folder. Each candidate must answer `--version` as Ookla's CLI.
* New setup card when the CLI is missing: install it with winget (per user, no admin), select speedtest.exe, or download it manually. After that, the first test follows the "Start the test automatically" setting.
* Screen readers now reach every control of the flyout.
* Numbers, the history and the CLI output no longer depend on the process locale.
* Fixed a possible crash when the mod was disabled while a previous test was still finishing.

## 1.0 ([Nov 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a27c37d29fd6e31d56bd6ecbd78138b0429c98d6/mods/system-tray-network-speedtest.wh.cpp))

Initial release.
