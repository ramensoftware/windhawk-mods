## 1.1.4 ([Dec 31, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d7a4401caf7c69e11a918123c65c01697e8b7376/mods/smart-process-priority-ram-optimizer.wh.cpp))

- Verify each active app's identity before boosting its priority so a newly launched program cannot be boosted by mistake
- Prevent audio monitoring glitches and missed audio cleanup when sound-playing apps start or exit
- Prevent resource leaks during background memory cleanup and make mod shutdown more reliable
- General bug fixes and stability improvements

## 1.1.3 ([Dec 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/5321542ef5830511a92abdf90c5c68545937a33f/mods/smart-process-priority-ram-optimizer.wh.cpp))

- React much faster when available RAM gets low instead of waiting too long at startup or between cleanup passes, and reclaim memory from idle browser tabs and inactive background apps sooner while keeping active apps and audio protected
- Keep background CPU throttling and memory cleanup active on plugged-in laptops even when Windows Energy Saver is turned on
- Switch active audio detection to instant Windows audio notifications instead of periodic polling and prevent unrelated apps from being shielded together
- Fix foreground priority tracking when switching between apps launched from third-party file managers or elevated windows
- General bug fixes and stability improvements

## 1.1.2 ([Dec 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ef9b60c1d6fce206c14905657af10ad521763b5a/mods/smart-process-priority-ram-optimizer.wh.cpp))

- Stop treating Windows shell overlays, fullscreen browser videos, media players, and code editors as 3D games
- Fix High Performance power plan activation failing with an invalid parameter error
- Fix inactive browser tabs, closed video streams, and idle high-memory apps staying locked in memory
- Use smooth auto-adaptive memory thresholds for any RAM size starting from 4 GB, with manual override still supported
- Prevent aggressive memory trimming when plenty of free RAM is available and back off automatically if an app reloads pages
- Protect active disk writes, compilers, and language servers from background CPU throttling
- General bug fixes and stability improvements

## 1.1.1 ([Nov 23, 2026](https://github.com/ramensoftware/windhawk-mods/blob/796dc6024cf28ef0f8046323f1b4a184a6781ffb/mods/smart-process-priority-ram-optimizer.wh.cpp))

- Enhance game detection for full-screen and registered Windows games
- Automatically reduce RAM usage of inactive browser tabs
- Protect modern online gaming and voice traffic (Discord)
- Prevent OBS Studio from being trimmed in the background
- Improve power plan switching stability

## 1.1.0 ([Nov 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/87f4f812edb83933de2b471578fe6f03ab1dd669/mods/smart-process-priority-ram-optimizer.wh.cpp))

- Support custom power plan GUID and Ultimate Performance with strict AC check
- Add live settings transition logging for key configuration toggles
- Add minimize delay guard with cancellation on restore via WinEvent hooks
- Complete and update documentation and schema for all 27 configuration settings

## 1.0.3 ([Nov 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/568f435119377c2e880191bb82cffe0d5498f2ce/mods/smart-process-priority-ram-optimizer.wh.cpp))

- add WASAPI capture-endpoint audio scanning (microphones/line-in) with 5-second silence hysteresis
- implement network transfer shielding via extended TCP and UDP owner tables
- route early memory-cap sweeps through SystemActionArbiter with fast working-set pre-filtering
- replace hardcoded browser process names with command-line role detection (`--type=renderer` and `-contentproc`)
- preserve full process families in immunity sets to prevent active browser and Electron UI renderers from being trimmed
- add minimize-aware and multitasking-adaptive memory trim grace periods
- throttle runaway background tasks when saturating a single CPU core (>= 80%)
- add borderless full-screen window geometry detection for gaming sanctuary
- preserve original application EcoQoS power-throttling state across throttling cycles
- reduce foreground focus debounce to 200 ms with bounded focus history
- include touchpad driver helpers in essential system security process immunity
- use native Windows SDK `<iphlpapi.h>` definitions and link `-liphlpapi` directly

## 1.0.2 ([Oct 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/25462332c30b60131ce2d02809ed23eecb17fe46/mods/smart-process-priority-ram-optimizer.wh.cpp))

- Decouple immune family processes from handled PID set in memory trim arbiter
- Protect descendants of visible non-minimized windows during working set trim
- Report working set reduction as trimmed bytes rather than ambient memory noise
- Separate hard memory reclamation from soft priority demotion accounting
- Remove residual standby accounting and sort top entries by trimmed bytes
- Prevent side-effecting map mutation in const EvaluatePreOpen arbiter method
- Guard power scheme state persistence against failed PowerSetActiveScheme invocations
- Eliminate hardcoded kNonGames blacklist in favor of native GameConfigStore
- Evaluate D3D exclusive fullscreen and game folders before the packaged app filter
- Avoid game launcher false positives by dropping ambiguous launcher folders
- Add configurable game Alt-Tab grace period setting (default 30 seconds)
- Remove generic -m CLI marker and add jittered TTL to AI inference cache
- Calibrate automatic memory thresholds for systems with 32 GB or more RAM
- Count only actually boosted processes in ProBalance logs
- Fix access-denied count in the unload session report
- Streamline ProBalance process tree logging and normalize log statements

## 1.0.1 ([Oct 21, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f6287775fe5cae1cda1d96364d744d008dd3db07/mods/smart-process-priority-ram-optimizer.wh.cpp))

Initial release.
