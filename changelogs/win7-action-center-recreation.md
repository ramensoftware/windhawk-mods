## 3.1.0 ([Dec 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4a3487b91706f0c8523500c3b5d2b09f07a95530/mods/win7-action-center-recreation.wh.cpp))

- Improved the Action Center tray icon recovery after the taskbar restarts

## 3.0.0 ([Dec 15, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ae2207e833d828c98942cd65f422f85a51b989e1/mods/win7-action-center-recreation.wh.cpp))

- Added restoration of the original Windows 7/8.1 Action Center tray icon and flyout alongside the existing custom Windows 7/8.1 recreation
- Changed the default implementation from the custom recreation to the original component. Updating users now enter the download-and-load path unless they explicitly select Custom Windows 7/8.1 recreation, which avoids downloading and running the legacy DLL
- Added blue Windows 7 and white flag options for the original flyout header
- Added a per-user, pinned SHA-256-verified DLL cache independent of language, generated resource hash and mod version directory. Verified cached bytes are reused for each language-specific resource directory
- Added a process-architecture guard before original-mode hook installation. Non-AMD64 processes fall back to the custom recreation without downloading the legacy DLL
- Removed the original mode's global low-level mouse hook and standard/recovery input-path setting. Retained non-waiting launch recovery for the exact legacy Action Center Control Panel command
- Added process-filtered flyout visibility events delivered on the worker thread. Mouse-button sampling runs only while the flyout is visible, and idle shutdown uses a stop event instead of periodic stop checks
- Added optional modern firewall and antivirus status reporting in the original component's tray tooltip
- Added locally generated language resources for the original component using all 11 supported languages
- Improved translations and consolidated equivalent text across the original component, recreation and Control Panel links while preserving context-specific wording
- Updated tray toggle and dismissal handling, including support for visibility events from other threads in Explorer and direct visibility checks on foreground changes
- Improved resource management, initialization, cleanup and error handling
- Kept classic Control Panel links independent of the selected tray implementation and preserved existing recreation settings
- Expanded the README with download and cache behavior, the changed default, the network-free recreation option, architecture fallback and compatibility limitations

## 2.2.0 ([Aug 28, 2026](https://github.com/ramensoftware/windhawk-mods/blob/802bccd599b938159d1bfa5cbcacac3b7ba50cc9/mods/win7-action-center-recreation.wh.cpp))

- Improved the positioning of the flyout
- Mitigated the issue where bottom-row system tray icons became unclickable on multi-row taskbars by ensuring flyout hook checks for taskbar bounds before being closed

## 2.1.0 ([Aug 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6f1803eb78a36c6578c05d1fc6c35d68473f8cfc/mods/win7-action-center-recreation.wh.cpp))

- Fixed an icon inaccuracy
- Simplified the code
- Added a Turkish translation (credits to cips_35)

## 2.0.0 ([Aug 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4f710981ae49bf9530bf615bfc85012888d2a95f/mods/win7-action-center-recreation.wh.cpp))

- Added support for the high contrast theme
- Startup notification now waits 12 seconds to avoid lost balloons
- Fixed glass/shadow issues
- Improved the multi-monitor positioning
- Added the translations for Dutch, Polish and Romanian
- Fixed some minor DPI scaling issues
- Various stability improvements

## 1.8.0 ([Jul 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/4c3838df0a95bb15de69714e65eb2f6fc8d0a4ba/mods/win7-action-center-recreation.wh.cpp))

- Added the new Auto/Light/Dark theme setting with live updates
- Adjusted the flyout size to match Windows 7/8.1 original
- Made the window appearance cleaner
- Added the Battery warning notification (if it is below 20%)
- Added the pending Windows Update reboot notification
- Added the BitLocker encryption status notification
- Added Portuguese and German languages
- Added automatic language detection
- Added targeted MSDT diagnostics (network, security, Windows Update, battery) for relevant problem types, falling back to the generic troubleshooter when unavailable
- Added partial multi-monitor support
- Various stability improvements

## 1.5.0 ([Jul 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/16034bdcfe218948d5917d77a0d8823e8e460b19/mods/win7-action-center-recreation.wh.cpp))

Initial release.
