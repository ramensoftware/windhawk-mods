## 2.0.0 ([Dec 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d6ca616577cea2d0200042aa27d86d5c46aa37aa/mods/voicemeeter-auto-output-select.wh.cpp))

* Added optional ordered priority device lists per hardware output bus (`A1`-`A5`) for automatic failover when a preferred device disconnects and automatic failback when it returns
* Enforced exact, case-insensitive full device name matching (no partial/fuzzy guessing) to avoid wrong-device conflicts, with optional `WDM:`, `KS:`, `MME:`, or `ASIO:` driver prefixes
* Preserved existing single-device recovery behavior unchanged for buses without a configured priority list

## 1.0.0 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a70b7945c8b5b7306de3c2a43fba3cae53ddc694/mods/voicemeeter-auto-output-select.wh.cpp))

Initial release.
