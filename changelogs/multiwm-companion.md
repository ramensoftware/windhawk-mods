## 0.6.0 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/05b6b9ea059aa8310831797edd9bee40a6f08235/mods/multiwm-companion.wh.cpp))

**Compatibility note**
- **Requires MultiWM 1.18.3.** Update both mods together; Companion 0.5.1 works
  only with MultiWM 1.18.1 and 1.18.2. See the version chart in the mod's readme.

**Changes**
- Windows are placed however they are shown, also by another program.
- A window minimized on another desktop restores straight into its tile.
- More floating windows open where they will float.

**Fixes**
- Firefox and LibreWolf no longer jump between their tile and their saved
  position when they start.
- An app that moves itself just as MultiWM resizes it, such as Notepad, no longer
  bounces back to its old size.
- Minor bug fixes and improvements.

## 0.5.1 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/c52fab26f8cbd62f50e7996de9fe385b5ec2edcb/mods/multiwm-companion.wh.cpp))

**Compatibility note**
- **Requires MultiWM 1.18.1.** Update both mods together; Companion 0.4.0
  works only with MultiWM 1.17.0. See the version chart in the mod's readme.

**New**
- **Disable Minimum Size for Windows** lets chosen windows shrink below their
  app's minimum.
- Apps can't replace MultiWM's border colors.

**Changes**
- New windows stay where MultiWM puts them, also when the app restores its
  saved position late.

**Fixes**
- Minor bug fixes and improvements.

## 0.4.0 ([Nov 30, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a5a8fc93846c9f3049104f839ec9bc0bf7825568/mods/multiwm-companion.wh.cpp))

**Compatibility note**
- **Requires MultiWM 1.17.0.** Update both mods together; Companion 0.3.2
  works only with MultiWM 1.16.1. See the version chart in the mod's readme.

**Changes**
- **BSP:** new windows open in the right tile across every tile MultiWM tries
  for them, not only the first few. A window that fits none of them is left
  where the app puts it, and MultiWM then moves it.

**Fixes**
- Touchpad desktop swipes and Ctrl+Win+Arrow switches are no longer slowed down
  by the companion.

## 0.3.2 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/06b03acabc00a697cb9daf1518086a2c0c09191f/mods/multiwm-companion.wh.cpp))

Initial release.
