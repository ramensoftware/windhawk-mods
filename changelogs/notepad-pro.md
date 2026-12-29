## 1.6.0 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0e9c7ce35452d020ef4ca2db0b191f0a89dd55eb/mods/notepad-pro.wh.cpp))

* Optimized typing, cut, paste and backspace in large files
* Fixed the freeze when opening large files
* Fixed syntax highlighting that turned plain for a moment while typing, erasing or undoing
* Fixed mod shortcuts that did not work on larger files
* Fixed line numbers that did not match the editor on very long lines with word wrap off
* Fixed the gutter width and minimap drawing in large files ([#21](https://github.com/armaninyow/Notepad-Pro/issues/21))

## 1.5.1 ([Dec 14, 2026](https://github.com/ramensoftware/windhawk-mods/blob/a409bc8fe062fe692e5fbaf2b7a3090e14d78604/mods/notepad-pro.wh.cpp))

* Fixed the Pro and Shortcuts menus not showing on Notepad's menu bar (thanks to [allelimo](https://github.com/allelimo))

## 1.5.0 ([Dec 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b392193ee4e01ca63f30e2ecbc5231d1cfba9699/mods/notepad-pro.wh.cpp))

* Improved syntax highlighting
* Changed syntax highlighting colors to be configurable
* Replaced default syntax colors to white in dark mode and black in light mode (if you want the previous default theme, click [here](https://github.com/armaninyow/Notepad-Pro))
* Added Filled current line highlight style
* Fixed unsaved tabs taking a language from their first line
* Moved the mod's menu items from the system menu to the Notepad's menu bar ([#8539](https://github.com/ramensoftware/windhawk-mods/issues/8539))

## 1.4.0 ([Dec 9, 2026](https://github.com/ramensoftware/windhawk-mods/blob/48d2d4ecaf31894eaf97f5d0f6098c9263c21634/mods/notepad-pro.wh.cpp))

* Added Go, HTML, and Rust syntax highlighting support
* Added HTML preview support (WebView2)
* Added a collapsible Folder Tree sidebar with 2 new context menu items

## 1.3.0 ([Dec 5, 2026](https://github.com/ramensoftware/windhawk-mods/blob/6c630e27b2d16b2c7e77e7753ecd30d129228461/mods/notepad-pro.wh.cpp))

* Moved every option from the Windhawk settings page into Notepad's window menu (right-click the title bar or Alt+Space), previous 1.2.0 values reset to defaults and need to be set again
* Improved the Preview context menu item, which is now dimmed for files without a supported preview
* Added Indent Guides, Markers and Syntax Highlighting toggles to the menu
* Added a Show only changed lines option to the Unsaved Changes submenu, which shows each change with three unchanged lines around it and collapses the rest into unmodified line counts
* Added a line-number gutter to the Unsaved Changes pane, shown when Show only changed lines is enabled and Line Numbers is on
* Added five optional status bar items (Find Matches, Selection, Last Action, Indent, and Language)
* Added a Status Bar submenu that turns every status bar item on or off individually
* Added a Shortcuts group to Notepad's window menu with a master toggle and editable Basic Editing, Rich Languages Editing, and Multi-cursor Editing shortcut keys ([#8080](https://github.com/ramensoftware/windhawk-mods/issues/8080))
* Added a Horizontal Scrolling toggle that enables horizontal scrolling in the editor, Preview, and Unsaved Changes panes when Shift is held
* Added an Auto-close Pairs toggle that types the matching closing character for `(`, `[`, `{`, `"`, and `'`, or surrounds selected text
* Added a Maximize on Open toggle to the Window settings group that maximizes the Notepad window when it is opened

## 1.2.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8c22863a92f04cd17161d0f50abf06d582668a39/mods/notepad-pro.wh.cpp))

* Added Unsaved Changes pane
* Added syntax highlighting support for XML and CSS
* Added a Preview setting to choose the Minimap and Preview pane order
* Added an Unsaved Changes setting to scroll the pane with the editor
* Fixed the Minimap scroll handle snapping to the last line when dragged to the bottom ([#8019](https://github.com/ramensoftware/windhawk-mods/issues/8019))

## 1.1.0 ([Nov 27, 2026](https://github.com/ramensoftware/windhawk-mods/blob/97851a77d9d23e0628f73d2c9b5445fe2c91b1b0/mods/notepad-pro.wh.cpp))

* Added indent guides, faint vertical lines inside the indentation
* Added a live preview pane for Markdown, RTF, CSV, TSV, JSON, XML and INI files
* Fixed the change markers being partly hidden when the window is maximized
* Improved syntax highlighting

## 1.0.0 ([Nov 25, 2026](https://github.com/ramensoftware/windhawk-mods/blob/f25ef647911aa78ccd08b23778d2e96b51dd3de1/mods/notepad-pro.wh.cpp))

Initial release.
