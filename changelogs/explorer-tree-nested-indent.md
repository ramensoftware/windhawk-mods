## 1.7.0 ([Dec 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0f0665d3de5d5f7301b571aaf1ffd785984e6681/mods/explorer-tree-nested-indent.wh.cpp))

- Fixed vertical guide lines becoming invisible under translucent-window mods (such as *Windows 11 File Explorer Styler* with the entire-window effect) by setting the alpha channel of drawn guide line pixels to opaque.
- Added **Custom line color** (`customLineColor`) and **Line color** (`lineColor`) settings to allow specifying a fixed guide line color instead of auto-adapting to the theme.
- Updated the README settings documentation.

## 1.6.0 ([Dec 3, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ee4130790857d75c9194c153a722f3148f793c55/mods/explorer-tree-nested-indent.wh.cpp))

- Added the **Custom indent width** (`customIndent`) toggle to enable or disable the horizontal indent shift independently of vertical guide lines.
- Updated vertical guide line color calculation to sample the actual tree background pixel (`GetPixel`) and adjust luminance automatically for better contrast across themes.
- Changed the default indent width from `7` spaces (previously `12`).

## 1.5.0 ([Dec 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d08f6aaf488f4482fa2fc5589fab5483fd78b20f/mods/explorer-tree-nested-indent.wh.cpp))

Initial release.
