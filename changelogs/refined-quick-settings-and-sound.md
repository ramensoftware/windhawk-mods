## 1.0.0 ([Dec 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/639ad9627325dc2864cea9b20cc9c1d244bb54c8/mods/refined-quick-settings-and-sound.wh.cpp))

### What's new

* Open Sound, Bluetooth devices, available networks and Quick Settings from separate tray buttons. The active button stays highlighted. Click it again to close its panel. On devices with a battery, its button opens power settings.
* Drag tray buttons to reorder them. Release to save or press Esc to cancel.
* Hide the media widget above Quick Settings while playback continues.

### What's changed

* Opening Sound from the tray uses a single slide-up animation. Navigation inside Quick Settings keeps the usual horizontal transition.
* Sound loads audio devices as the panel opens and defers loading app controls while the mixer is collapsed.
* The speaker icon stays centered across volume levels in Quick Settings, Sound and the tray.
* Display settings appears beside the brightness slider or in the Settings row when the slider has no display button. Four additional shortcuts are customizable.
* The defaults now include separate tray buttons, middle-click to mute, three rows of pill-shaped tiles, rounded Sound selectors and a hidden media widget. Ethernet uses its Windows icon by default.

### What's fixed

* Quick Settings could briefly show two rows of tiles on first open before applying the configured row count.
* Sound could jump in height while opening.
* Repeatedly opening Sound could leave old device menus in memory.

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
