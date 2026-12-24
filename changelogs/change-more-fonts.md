## 1.3.0 ([Dec 24, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f6bd369481c3b97216bbe1ff3837ef44aab869e4/mods/change-more-fonts.wh.cpp))

* Fixed classic dialogs, such as Delete File and Run, using a bold bitmap font.
* Fixed the font sometimes not being applied after a restart. The mod now applies a font as soon as Windows makes it available, including one you install while the mod is running.
* Set **Font for classic dialogs** to give dialogs such as Delete File, Run, and Properties their own font.
* Segoe UI Black is replaced along with the other Segoe UI fonts.
* Classic text in some apps that was skipped as fixed-width by mistake now uses your font.

## 1.2.0 ([Dec 9, 2026](https://github.com/ramensoftware/windhawk-mods/blob/7114cd6b6605cc83e8e3d6db11c37670465de3a2/mods/change-more-fonts.wh.cpp))

* Tick apps under **Apps** to use your font in Notepad, Paint, Task Manager, Registry Editor, management consoles, Character Map, and System Information.
* If you added one of these apps to the mod's **Process inclusion list** in 1.1.0, tick it under **Apps** to keep your font there.
* Turn on **Apps > Only change the apps I pick** to leave File Explorer, the taskbar, Start, and Settings alone and use your font only in the apps you pick.
* Turn on **Change title bar text** to use your font in window title bars. It needs `dwm.exe` in Windhawk's process inclusion list.
* A **Process overrides** row can list several executables separated by commas.
* End a name in **Also replace these fonts**, **Keep these fonts**, or a rule's source with `*` to match every family that starts with it.
* DirectWrite layout ranges that switch to a replaced family now get the configured font weight.
* Font fallback reuses the system font collection loaded with the settings instead of querying it on every call.
* The mod now also runs in 32-bit apps.
* **Text size (%)** scales text that switches to your font. A **Process overrides** row can set its own size for one app.
* **Refresh open windows**, on by default, asks open windows to reload their fonts when the mod starts, stops, or its settings change.
* If a font family isn't installed, the log suggests the closest installed name.
* The readme starts with a quick-start table.

## 1.1.0 ([Nov 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9a71122b19fc848f4eaa6acf412ddbc396fa8f55/mods/change-more-fonts.wh.cpp))

* Set a font or weight for each executable, or turn off replacement just for that app. If the override font is unavailable, the app uses the global font.
* Give a source font its own replacement, including a specific monospace font. List-only mode limits replacements to the families and rules you enter.
* Keep the full DirectWrite fallback list if any entry is in **Keep these fonts**.
* Fix Arial Bold showing up as Arial Black in classic controls. GDI and DirectWrite preserve the weight implied by family names like Segoe UI Semibold.
* Keep the replacement family when apps create bold or underlined variants of it.
* Skip font lookup and hook setup for renderers that start disabled.
* Refresh DirectWrite's font list when you save settings. The mod readme now explains what to check when a font doesn't change.

## 1.0.0 ([Nov 19, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6c8d723b7e8dfef68d6b706de29dcf9a933cea70/mods/change-more-fonts.wh.cpp))

Initial release.
