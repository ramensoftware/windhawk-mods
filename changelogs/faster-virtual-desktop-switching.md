## 1.6.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/92aa06444dad2798ca7dec93ef57c2ac55b2c0c7/mods/faster-virtual-desktop-switching.wh.cpp))

- Touchpad swipes start faster: a swipe reuses a window kept ready instead of creating a new one, Windows' search for the desktop window is shortened, and the next desktop's wallpaper is scaled up by the GPU instead of the CPU.
- The wallpaper file lookup is remembered until the file changes.
- Simpler settings: one "Faster swipe start" switch covers the swipe changes. The performance boost is always requested, and the background quiet period is fixed at 100 ms.
- Shorter readme and log: only problems are logged.

## 1.5.0 ([Nov 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/2a1753c5df5e0a840f4f281f0bfbaf033e27aa5b/mods/faster-virtual-desktop-switching.wh.cpp))

- Caches local wallpapers and prepares nearby desktops in the background, including when Explorer starts.
- Skips hidden windows during the transition and requests a brief Windows performance boost when a switch starts. Both options can be turned off.
- Adds controls for cache memory and how many nearby desktops to prepare. Set the thumbnail size limit to 0 to remove the cap.

## 1.0.1 ([Sep 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b7df6a5c2e3bb491dce85d8fe5bc65040f8d91a0/mods/faster-virtual-desktop-switching.wh.cpp))

* Updated the author's GitHub profile URL after the username changed from `Meteony` to `Meteoni`.
* Updated screenshot and GIF URLs to use the renamed `Meteoni/meteoni-assets` repository.

## 1.0 ([Sep 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/318648f4d4d5bbec3ffc2901e396b6969bd159f0/mods/faster-virtual-desktop-switching.wh.cpp))

Initial release.
