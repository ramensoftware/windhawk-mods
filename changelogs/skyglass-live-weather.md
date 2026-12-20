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
