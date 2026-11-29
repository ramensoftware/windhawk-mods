## 1.1.0 ([Nov 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/526a9a1d18237a5577a32853e12bab4cd90506e2/mods/uninstall-here.wh.cpp))

- **Search support:** Uninstall Here now works with Start menu search results, from both the right-click menu and the **Options** button.
- **New confirmation dialog:** It looks the same from Start and Search, follows the Windows light or dark mode and accent color, and keeps **Cancel** as the default.
- **More apps recognized:**
  - Start shortcuts of Chromium browsers such as Brave and Chrome, Squirrel apps such as Discord, Java Control Panel pages (including **About Java** and **Check For Updates**), and Git Bash and Git CMD.
  - Some apps whose only matching uninstaller is in the same folder as the app. In this case, commands that a launcher registers to remove items it manages, such as Steam games, are ignored.
  - Some MSI apps without a registered install folder, when Windows Installer records show that the product installed the app's executable.
- Shortcuts with unrecognized arguments, such as web apps, are still handled by Windows.

### Technical changes

The mod now also loads into `SearchHost.exe` and `explorer.exe`. Start and Search send the selected shortcut to Explorer over a local named pipe, and Explorer handles the app lookup, confirmation, and uninstaller launch. This is needed because Search runs in a sandbox that can't see every installed app or start an uninstaller properly. Explorer accepts requests only from Start and Search, and the mod installs no hooks in it.

## 1.0.0 ([Nov 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/44e2f253e00c07eeba6ec5de7c111d1600850018/mods/uninstall-here.wh.cpp))

Initial release.
