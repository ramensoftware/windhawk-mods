## 1.7.0 ([Dec 10, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8604b100f1ebb3cbfbc0b71857e90ea0f2698ab1/mods/taskbar-audio-flipper.wh.cpp))

* **Show on** in the right-click menu, and the **Show on display** setting, put the widget on another display's taskbar, when Windows shows the taskbar on all displays.
* In the volume flyout's mixer, scrolling over an app's volume turns it up or down, and scrolling over the apps' icons scrolls a long list.

## 1.6.0 ([Dec 1, 2026](https://github.com/ramensoftware/windhawk-mods/blob/ac512658e0f99cc41c6da2b66c61ec8c125b2f6f/mods/taskbar-audio-flipper.wh.cpp))

* On a taskbar made shorter (with Taskbar height and icon size, say), the widget fits it, and no longer moves the notification area's icons down.
* **Icon size** in the right-click menu makes the icons smaller or larger.
* **Change icons…** can give each output or input an icon of its own, which it keeps while muted, struck through. **Change device icons…** in the Output and Input submenus opens it.
* **Change volume by scrolling** in the menu turns scrolling over the widget off.
* The icon picker keeps its glyphs in view, and opens at the chosen icon's glyph.

## 1.5.0 ([Nov 13, 2026](https://github.com/ramensoftware/windhawk-mods/blob/b84c547aa1792f8da203658b97e95ce84c60c987/mods/taskbar-audio-flipper.wh.cpp))

* **Icons only** in the right-click menu shows just the icons, without the device names, volume levels and bars. Switching the output or input then shows its name in a popup for a moment.
* **Show volume flyout on hover** in the menu turns the volume flyout off.
* **Position** in the menu moves the widget, like the **Position** setting; whichever you changed last is used.
* At the left end of the taskbar, the widget goes right of the Widgets button instead of over it.
* The devices taken out of the rotation and the webcam names are now kept in portable Windhawk too.

## 1.4.0 ([Nov 2, 2026](https://github.com/ramensoftware/windhawk-mods/blob/44ac102d6a6a5925e36c52f488b4e5173920f41a/mods/taskbar-audio-flipper.wh.cpp))

* **Change icons…** in the right-click menu gives the widget's icons other glyphs from the Windows icon font: each kind of device (speakers, headphones, headset, display, microphone), muted output and input, and the webcam. Choose an icon, then a glyph, or type its code; **Default** puts its own back.
* The same picker shows the icons of Taskbar Snipper and Taskbar RDP Launcher when they're running, and changes theirs too.

## 1.3.0 ([Oct 29, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dd4a1eb36146f43188ef7f099ec9ef0cc7387d03/mods/taskbar-audio-flipper.wh.cpp))

* The widget is part of the taskbar's own layout now, which makes room for it, rather than a window placed over it. The new **Position** setting puts it left of the notification area, of the Wi-Fi, volume and battery icons, or of the clock, or at the left end of the taskbar. It's no longer dragged.
* With Taskbar Snipper or Taskbar RDP Launcher in the same position, the widgets sit side by side: **Move left** and **Move right** in the right-click menu change their order. They replace **Link widgets**.
* The output's volume flyout has a volume mixer, like Windows': each app using the output, with its icon (click it to mute the app) and its volume, a gear for Windows' volume mixer settings, and **More volume settings**. The input's has **More sound settings**.
* The flyouts and menus are Windows' own XAML ones, and the flyout closes once the mouse moves off it and its section.
* Each section is as wide as its text, without dividers.
* The mod needs Windows 11 now. The first time it starts, Windhawk downloads the taskbar's symbols.

## 1.2.0 ([Oct 22, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fa94df932028eee4def35698ec8a469ac68a030b/mods/taskbar-audio-flipper.wh.cpp))

* The widget is inside the taskbar now: the mod is loaded into Explorer instead of running in a windhawk.exe process of its own. It moves and auto-hides with the taskbar, and full-screen apps and the Start menu cover it as they do the rest of the taskbar.
* Update linked widgets together (Taskbar Audio Flipper and Taskbar RDP Launcher 1.2, Taskbar Snipper 1.1): older versions don't look for widgets inside the taskbar, so they overlap them and don't follow them.

## 1.1.0 ([Oct 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0559a0e550149979f1896abf7be76c006b5594b7/mods/taskbar-audio-flipper.wh.cpp))

* Devices are shown with a Fluent icon for their kind (speakers, headphones, headset, monitor or microphone) in the taskbar's color, like the rest of Windows 11, struck through while muted. The webcam's icon is a Fluent glyph too. The icons chosen in the Sound control panel are no longer shown, and **Rename or change device icons…** is now **Rename devices…**.
* The widget links with up to two others now: Taskbar RDP Launcher and the new Taskbar Snipper. **Link widgets** in the right-click menu has **Link with** for each of them, and **Move this widget left** and **right** to put them in order. A link made with Taskbar RDP Launcher in 1.0 carries over.
* The readme shows the three widgets linked, with links to each mod.

## 1.0.0 ([Oct 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/50db4c4d6c2dd9c6822ad676c7787c78cd5aba4f/mods/taskbar-audio-flipper.wh.cpp))

Initial release.
