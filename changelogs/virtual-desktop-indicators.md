## 0.9.1 ([Dec 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/9a1b8255a1152a21be90a82c948d8c61874577c8/mods/virtual-desktop-indicators.wh.cpp))

**Fixed**
- The badge number is easier to read in light mode. By default, the badge now
  uses the same darker accent shade as in dark mode. Before, the lighter shade
  could end up with black text on a mid-tone blue.
  An accent border on it also uses the same lighter shade as in dark mode.

## 0.9 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0b6eeeb478e2e75ae5c2322d4e9a9a212f78c1b5/mods/virtual-desktop-indicators.wh.cpp))

**New**
- **Task View button text** shows the desktop name, number and total on the Task
  View button. Combine your own text with patterns such as `%name%`, `%number%`
  and `%total%`. Color, font, size, weight and position can be customized.
  Contributed by [Asteski](https://github.com/Asteski).
- **Button size** sets a fixed Task View button size. By default, the button
  fits its text.
- **Hide Task View icon** leaves only the text on the button.
- **Vertical offset** moves the taskbar markers up or down.
- **Font family** for taskbar markers, in all modes. Leave it empty to keep the
  taskbar font, or use an icon font such as Segoe Fluent Icons to use its glyphs
  as marker symbols.
- **Separate inactive marker symbol** lets inactive desktops use a different
  symbol from the active one. Leave it empty to use Marker symbol for all
  markers.
- **Custom indicator size** sets an exact marker font size, from 6 to 28.
- **"accent"** can be entered in the marker and badge color fields to use the
  Windows accent color. It follows light and dark mode and accent changes.
  Inactive markers set to "accent" still use the inactive marker opacity.

**Changed**
- Number and name markers now fit the current desktop's label instead of
  reserving space for the longest one, so nearby items can move when you switch
  desktops.

**Fixed**
- Marker text is centered when the taskbar is thinner than the text.

## 0.7 ([Dec 8, 2026](https://github.com/ramensoftware/windhawk-mods/blob/d6f26aded07141abf547fedcfaa4184eb088144e/mods/virtual-desktop-indicators.wh.cpp))

Initial release.
