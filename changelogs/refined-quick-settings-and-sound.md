## 0.9.13 ([Dec 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9571117e2fec50ccaaa10d6ad6d2a4641d6a0a25/mods/refined-quick-settings-and-sound.wh.cpp))

* Add configurable Quick Settings shortcuts, tile rows, and pill-shaped tiles and Sound selectors.
* Add optional microphone volume and mute controls, input/output device settings shortcuts, and spatial-sound visibility settings.
* Keep the native built-in brightness slider in the mod's brightness row and add Windows SDR-content brightness adjustment for external HDR monitors.
* Improve compatibility with newer Control Center layouts, Night light toggle detection, and restoring native controls.
* Fix Wi-Fi footer text leaking into Quick Settings and extra layout changes during Quick Settings/Sound transitions.
* Align device-selector and mixer glyphs with their text at fractional display scales.
* Use compact native slider value tooltips with Windows materials and animations, and safely clean up handlers when a Sound page is replaced or the mod is disabled.
* Restore native navigation commands on replaced pages and cancel pending render/timer work before unload.
* Attach volume/network icons to existing secondary taskbars and use glyph/registry change notifications for updates.
* Group settings into Taskbar, Sound and Quick Settings. Customized values for moved settings need to be selected again after updating.

## 0.1.154 ([Oct 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9c7175f4a37662b14e99df140efbb33936871863/mods/refined-quick-settings-and-sound.wh.cpp))

Initial release.
