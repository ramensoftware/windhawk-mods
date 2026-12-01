## 1.1 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e6e9d8a839eb83ea4732cd4d32059d48db98ccf8/mods/system-tray-network-speedtest.wh.cpp))

* The flyout now finds the Speedtest CLI on its own: the path in the settings, a file you select, or winget's package folder. Each candidate must answer `--version` as Ookla's CLI.
* New setup card when the CLI is missing: install it with winget (per user, no admin), select speedtest.exe, or download it manually. After that, the first test follows the "Start the test automatically" setting.
* Screen readers now reach every control of the flyout.
* Numbers, the history and the CLI output no longer depend on the process locale.
* Fixed a possible crash when the mod was disabled while a previous test was still finishing.

## 1.0 ([Nov 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a27c37d29fd6e31d56bd6ecbd78138b0429c98d6/mods/system-tray-network-speedtest.wh.cpp))

Initial release.
