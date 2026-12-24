## 1.2.1 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/cbea13da6b34103e41184c3f3ff3bbff930d0076/mods/chrome-acrylic-titlebar.wh.cpp))

* Fix the tab, toolbar and tab strip button colors on Chrome 159 and Helium 0.23. These versions store Chrome's color names in a new format, so the mod couldn't find the colors: the active tab and the address bar stayed opaque, and separators showed between tabs.

## 1.2.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9153ebcdf0f908b2167cb921e91732288641bba1/mods/chrome-acrylic-titlebar.wh.cpp))

* Support Helium. The symbol cache covers its releases too.
* Show the backdrop behind vertical tabs. When the collapsed strip expands over the page, it becomes translucent over a blurred view of the page.
* Keep the hover highlight on inactive tabs in Helium.
* Installed web apps keep their own title bar by default, so their title text stays readable. The new "Installed web apps" setting shows the effect in them too.
* The symbol cache also covers builds in a partial rollout and builds that stopped rolling out in the last 7 days.

## 1.1.0 ([Dec 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0bf55da7fc46e7f20083419f0cb4e763e2768216/mods/chrome-acrylic-titlebar.wh.cpp))

* Get the locations of the parts of Chrome the mod changes from a small author-hosted symbol cache on GitHub (a few KB per Chrome build) instead of downloading Chrome's debug symbols (about 1.1 GB to download, 6 GB on disk). The effect now applies on the first Chrome start.
* Replace the "Download symbols from Google" setting with "Use the online symbol cache". It keeps the on/off choice made in version 1.0.
* The cache covers Chrome Stable and Beta. For Extended Stable, Dev, Canary and some Stable builds that Google gives only to part of its users, turn on the new "Download symbols from Google as a fallback" setting (off by default) to download Chrome's debug symbols as before; otherwise Chrome works as usual, without the effect.
* Check that every address from the cache is in chrome.dll's code before hooking.

## 1.0.0 ([Nov 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dd8b4574aa7a29152f00022068d3512b54ad8723/mods/chrome-acrylic-titlebar.wh.cpp))

Initial release.
