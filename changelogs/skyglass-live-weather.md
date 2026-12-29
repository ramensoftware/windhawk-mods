## 1.2.2 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/56fb633044f78f95fae93c454fb68ec22a5a8bdc/mods/skyglass-live-weather.wh.cpp))

* Several monitors: "Show on all monitors" is now on by default. The sky continues on every taskbar, and the weather capsule stays on the main one. Requested by Andr3WTF.
* New setting: weather capsule on every monitor (off by default).
* The capsule no longer disappears next to Taskbar Stacks – App Folders. Reported by mattzen-hue.

## 1.2.1 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/34387833875a6f392e11517dedec267fda422e52/mods/skyglass-live-weather.wh.cpp))

* Lock screen: the card no longer covers the media player. Reported by Reizaru404.
* Lock screen: the wallpaper behind the hourly forecast is blurred. Requested by Reizaru404.
* New setting: invert touchpad scrolling. Requested by Reizaru404.
* Lock screen: less work when the display is off.

## 1.2.0 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/bf8273712a81084398f409d4b06d64123e6f1b7f/mods/skyglass-live-weather.wh.cpp))

* New: volumetric clouds. They grow, tear and drift with the real wind, and follow the low, middle and high cloud layers of the forecast.
* New: gusty wind, lightning bolts, snow that piles up, better fog and northern lights, sunbeams and distant rain.
* New: drag along the graph under the hours to play the day forward. Tap a day of the week to see its hours.
* New: the forecast says in how many minutes rain or snow starts or stops.
* New: weather on the lock screen instead of the Windows widgets. Off by default. Thanks to Reizaru404 for pointing out that it is possible.
* New: weather on the taskbars of all monitors. Off by default: it is new and has been tested little. Requested by hoangqt6c.
* New: Hungarian. Requested by Ladis92.
* Touchpad scrolling: support for touchpads that report one finger at a time, and a mouse wheel no longer turns it off.
* Smoother motion on the taskbar: leaves, clouds, rain and snow no longer jerk.
* The moon no longer turns over at midnight.
* Labels are centered; the bright spot under the mouse in the forecast is gone.

## 1.1.3 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/03f5e2d6478be672699780a1966540b60beda2c3/mods/skyglass-live-weather.wh.cpp))

* Fixed the mod being enabled but invisible on some newer Windows builds. Thanks to Ladis92 for finding the cause.
* New: air quality card (US AQI, PM2.5, PM10) in the forecast panel, with a setting to turn it off.
* Two-finger touchpad scrolling now works in the forecast panel.
* In energy saver mode the sky stays on the taskbar (still, not animated), so the text on it stays readable.
* The mod logs why it can't find the taskbar, which helps with bug reports.
* New: tap an hour in the hourly forecast and the sky, temperature and cards switch to that hour. Tap it again, or "Now", to go back. Requested in ramensoftware/windhawk-mods#8488.
* The stat cards tilt slightly under the mouse like a 3D card instead of highlighting.
* The taskbar capsule now fits its text instead of leaving empty space. Requested in ramensoftware/windhawk-mods#8487.
* Air quality older than 3 hours is no longer shown, and it isn't requested after a failed forecast.

## 1.1.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/3e51b7a533d1c89e0472c6ea9481a4ff5ef6e345/mods/skyglass-live-weather.wh.cpp))

* 12 new languages: German, French, Spanish, Portuguese, Italian, Polish, Turkish, Ukrainian, Chinese (Simplified), Japanese, Korean and Vietnamese. By default the mod follows the Windows display language.
* The mod name, description and settings are translated too.
* City names are shown in your language in City mode as well, also where Open-Meteo has no translation.
* "Show city name" now hides the name in City mode too.
* In French the 7-day list makes room for "Aujourd’hui".
* The README (the long description) is English only and mentions how to move the capsule.

## 1.0.2 ([Dec 7, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2dfcc1fe806a91cd4127ead5468a999f9de8091f/mods/skyglass-live-weather.wh.cpp))

Initial release.
