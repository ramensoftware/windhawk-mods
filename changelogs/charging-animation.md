## 1.2.0 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c87e720ef1cd25af8aea829669dcf0e8a21a86b3/mods/charging-animation.wh.cpp))

* Added four new background animations: Soft Bloom, Glass Sheen, Caustic Ripples, and Mica Drift.
* Added four new card styles: Fluent Banner, Fluent Inline, Fluent Meter, and Fluent Slider.
* Added battery alerts: low battery and charging milestone notifications with an optional sound and card. All alert options are off by default.
* Added a Monitor setting to choose between the monitor under the cursor and the primary monitor.
* Added a Theme setting for the stats panel (Follow Windows Theme, Dark, Light).
* Added a Volume setting for sounds, and expanded WAV support to 24-bit, 32-bit, and 32-bit float files. System sound aliases also fall back to the machine-wide default sound scheme.
* The red low-battery state on cards now follows the configured low battery level instead of a fixed 20%.
* Fixed alert captions not showing in Halo Dial, Half Gauge, and Dot Matrix, or disappearing when Details is off.
* Fixed low battery alerts not firing when the charger is unplugged shortly after being plugged in.
* Quiet mode now skips alerts as well.
* Rewrote the readme with compact tables and bullets, and shortened the longest setting descriptions.

## 1.1.0 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c54356831d0987a31c493a22134ac721483b69e7/mods/charging-animation.wh.cpp))

* Introduce Aurora Ribbons, Hex Grid Pulse, Energy Fill, Particle Sparks, and Radar Sweep effects
* Expand total effect count from six to eleven with detailed effect behaviors and parameters
* Add new card styles: Capsule (Gradient), Halo Dial (Segments), Dot Matrix (Mono), Half Gauge (Arc), Ticker Strip (Marquee)
* Update animation parameters to apply to new effects including Strength, Duration, Motion, and Opacity
* Enhance unplug direction support for additional effects with detailed control
* Modify rendering logic to support new effects with optimized frame rates for performance
* Improve visual and interaction details for cards and animations, including dynamic coloring and positioning options
* Refactor code for effect initialization, rendering, and resource management to accommodate new effects

## 1.0.0 ([Nov 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/e08adc83efe20a754ebb2e18bf528578b3822bf5/mods/charging-animation.wh.cpp))

Initial release.
