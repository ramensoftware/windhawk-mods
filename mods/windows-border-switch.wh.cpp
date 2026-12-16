// ==WindhawkMod==
// @id              windows-border-switch
// @name            Windows Border Switch
// @description     Hide or recolor borders and adjust corner rounding for windows and system panels
// @description:ru-RU Скрытие и изменение цвета рамок, настройка скругления углов окон и системных панелей
// @description:es-ES Oculta los bordes o cambia su color y ajusta el redondeo de las esquinas de las ventanas y los paneles del sistema
// @description:de-DE Rahmen von Fenstern und Systembereichen ausblenden oder umfärben und die Rundung der Ecken anpassen
// @description:pt-BR Oculte as bordas ou mude sua cor e ajuste o arredondamento dos cantos de janelas e painéis do sistema
// @description:zh-CN 隐藏窗口和系统面板的边框或更改边框颜色，并调整圆角大小
// @version         2.1.8
// @author          CTravkin
// @github          https://github.com/CTravkin
// @homepage        https://ctravkin.ru
// @license         MIT
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         SearchApp.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @include         WidgetBoard.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -luuid -ladvapi32
// ==/WindhawkMod==
// Build: 84

// ==WindhawkModReadme==
/*
# Windows Border Switch

**English** · [Русский](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/Windows_Border_Switch/README.ru.md)

Windows Border Switch changes border colors and corner rounding for active windows, inactive windows, and dialogs in Windows 11. It also controls borders on the taskbar, Task View, the Start menu, Search, notifications, Quick Settings, the keyboard layout switcher, and Widgets.

## Features

![Windows, the keyboard layout switcher, and the Phone Link panel with default borders on the left and custom border colors and corners on the right. The active window on the right has no border or title bar accent.](https://raw.githubusercontent.com/CTravkin/DSN_Windhawk_Mods/main/Windows_Border_Switch/Assets/Screenshots/Border_Comparison.png)

- **Window borders.** Borders can be hidden or recolored separately for each window category. Classic dialogs keep their own settings even when they lose focus.
- **System panel borders.** The mod changes the top edge of the taskbar and the border around the virtual desktops strip in Task View. Start menu settings also apply to the Phone Link panel. Notification settings cover the calendar and banners. The media panel shares its border settings with Quick Settings.
- **Border colors.** Use a custom RGB color or the Windows accent color. Borders that use the accent color update automatically when it changes.
- **Corner rounding.** Each window category can use a different Windows corner style. Most system panels accept a radius in pixels.
- **App settings.** Individual apps can have their own border colors and corner styles.
- **Window title bars.** The accent color can be turned off for title bars independently of window borders.
- **Interface languages.** English, Russian, Spanish, German, Brazilian Portuguese, and Simplified Chinese.

The mod uses built-in Windows features to style app windows and changes the properties of existing UI elements on system panels.

It responds to window and panel events without drawing extra borders over the interface or continuously polling windows.

### Limitations

- Apps that draw their own window frames may ignore some or all border and title bar settings.
- Border and title bar settings may have no effect on apps running as administrator, including Windhawk.
- Windows may ignore corner preferences for maximized or snapped windows and windows with custom frames.
- Hiding a border leaves the size of the window and its content unchanged. Some apps may still show a one-pixel line or step along the edge.
- The available styling options for system panels depend on the Windows build and the version of the Windows Web Experience Pack.
- Some changes may require reopening a panel or restarting an app or Windows Explorer. In some cases, you may need to sign out and back in.

## Platforms

Requires Windows 11 x64 or ARM64.

### Compatibility

Mods that change the same property can override each other. For example, one mod can control the border color while another sets the corner radius.

**Window borders and corners**

- [Invisible Window Borders](https://windhawk.net/mods/invisible-borders) hides window borders. [Windows 11 Accent Window Border](https://windhawk.net/mods/win11-accent-border) keeps the accent color on the border only.
- [Hyprland Windows](https://windhawk.net/mods/hyprland-windows) combines border and corner settings with window management. [Round Everything Interface](https://windhawk.net/mods/round-everything) sets a common border color and corner radius for windows and also styles the screen edges and taskbar.
- [Custom Window Corner Radius](https://windhawk.net/mods/custom-corner-radius) sets an arbitrary radius in DWM. Windows Border Switch uses the corner styles provided by Windows.

**Window title bars**

[Windows 11 Custom Title Bar Colours](https://windhawk.net/mods/win11-custom-title-bar-colours) and [Auto Custom Titlebar Colors](https://windhawk.net/mods/auto-custom-titlebar-colors) set active and inactive title bar colors. The latter also follows theme changes. Leave **Disable accent color** off when using these settings.

**System panels**

To use Windows Border Switch for system panels only, leave the border color blank and set corner rounding to **Windows-defined** for all three window categories. Remove any app rules and leave **Disable accent color** off.

- [Sharp & Flush](https://windhawk.net/mods/sharp-and-flush) squares panel corners and removes gaps between panels and the taskbar.
- [Windows 11 Start Menu Styler](https://windhawk.net/mods/windows-11-start-menu-styler) — styles the Start menu and Search panel ([styling guide](https://github.com/ramensoftware/windows-11-start-menu-styling-guide)).
- [Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler) — styles the taskbar, including its edge ([styling guide](https://github.com/ramensoftware/windows-11-taskbar-styling-guide)).
- [Windows 11 Notification Center Styler](https://windhawk.net/mods/windows-11-notification-center-styler) — styles notifications, the calendar, Quick Settings, and media controls ([styling guide](https://github.com/ramensoftware/windows-11-notification-center-styling-guide)).

If a Styler theme already sets the border color or corner radius of a panel, leave the corresponding field blank.

## Usage

### Default settings

By default, the mod keeps the active window’s original border, hides borders on inactive windows, dialogs, and system panels, and turns off the accent color on title bars. Corner rounding stays unchanged.

### Border color

| Value | Result |
| --- | --- |
| Blank | Keep the original appearance |
| `hide` | Hide the border |
| `accent` | Use the Windows accent color |
| `#RRGGBB` | Use a custom color, for example `#0078D4` |

The leading `#` is optional.

### Window corner rounding

| Setting | Result |
| --- | --- |
| Windows-defined | Windows chooses the corner style for each window |
| Off | Square corners |
| Small radius | Less rounding than on a standard Windows 11 window |
| Standard radius | The usual rounded corners of a Windows 11 window |

### System panel corner rounding

The radius is a nonnegative integer in logical pixels. Leave it blank to keep the original corners or enter `0` for square corners. Example radii are `4` for small, `8` for standard, and `16` for large.

Only border color and visibility can be changed for the taskbar and Widgets.

### App settings

Enter the executable name in **Process**, for example `steam.exe`. Each app can have separate border colors for active windows, inactive windows, and dialogs.

Rules match the process that owns the window. Some UWP windows belong to `ApplicationFrameHost.exe`, so a rule for the app’s own executable may have no effect.

A blank color field inherits the general setting for that window category. Use `default` to keep the Windows border even if the general setting hides it or specifies a different color.

The selected corner style applies to all windows of the app. Choose **General settings** to use the corner style set for each window category.

### Window title bars

**Disable accent color** keeps the usual title bar color even when the accent color for title bars is enabled in Windows personalization settings. This setting applies to all apps.

### Upgrading from earlier versions

Version 2.0 introduced a new settings layout. Settings and exceptions from version 1.x do not carry over.

## Links

- [Windows Border Switch on GitHub](https://github.com/CTravkin/DSN_Windhawk_Mods/tree/main/Windows_Border_Switch)
- [DSN Windhawk Mods](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/README.md)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- borders:
    - activeWindow:
        - color: ""
          $name: "Border color"
          $name:ru-RU: "Цвет рамки"
          $name:es-ES: "Color del borde"
          $name:de-DE: "Rahmenfarbe"
          $name:pt-BR: "Cor da borda"
          $name:zh-CN: "边框颜色"
        - corners: default
          $name: "Corner rounding"
          $name:ru-RU: "Скругление углов"
          $name:es-ES: "Redondeo de esquinas"
          $name:de-DE: "Eckenrundung"
          $name:pt-BR: "Arredondamento dos cantos"
          $name:zh-CN: "圆角"
          $options:
          - default: "Windows-defined"
          - off: "Off"
          - small: "Small radius"
          - round: "Standard radius"
          $options:ru-RU:
          - default: "Определено Windows"
          - off: "Отключено"
          - small: "Малый радиус"
          - round: "Стандартный радиус"
          $options:es-ES:
          - default: "Definido por Windows"
          - off: "Desactivado"
          - small: "Radio pequeño"
          - round: "Radio estándar"
          $options:de-DE:
          - default: "Von Windows festgelegt"
          - off: "Aus"
          - small: "Kleiner Radius"
          - round: "Standardradius"
          $options:pt-BR:
          - default: "Definido pelo Windows"
          - off: "Desativado"
          - small: "Raio pequeno"
          - round: "Raio padrão"
          $options:zh-CN:
          - default: "由 Windows 决定"
          - off: "关闭"
          - small: "小半径"
          - round: "标准半径"
      $name: "Active window"
      $name:ru-RU: "Активное окно"
      $name:es-ES: "Ventana activa"
      $name:de-DE: "Aktives Fenster"
      $name:pt-BR: "Janela ativa"
      $name:zh-CN: "活动窗口"
      $description: "Focused window"
      $description:ru-RU: "Окно в фокусе"
      $description:es-ES: "Ventana con el foco"
      $description:de-DE: "Fenster mit Fokus"
      $description:pt-BR: "Janela em foco"
      $description:zh-CN: "焦点窗口"
    - inactiveWindow:
        - color: hide
          $name: "Border color"
          $name:ru-RU: "Цвет рамки"
          $name:es-ES: "Color del borde"
          $name:de-DE: "Rahmenfarbe"
          $name:pt-BR: "Cor da borda"
          $name:zh-CN: "边框颜色"
        - corners: default
          $name: "Corner rounding"
          $name:ru-RU: "Скругление углов"
          $name:es-ES: "Redondeo de esquinas"
          $name:de-DE: "Eckenrundung"
          $name:pt-BR: "Arredondamento dos cantos"
          $name:zh-CN: "圆角"
          $options:
          - default: "Windows-defined"
          - off: "Off"
          - small: "Small radius"
          - round: "Standard radius"
          $options:ru-RU:
          - default: "Определено Windows"
          - off: "Отключено"
          - small: "Малый радиус"
          - round: "Стандартный радиус"
          $options:es-ES:
          - default: "Definido por Windows"
          - off: "Desactivado"
          - small: "Radio pequeño"
          - round: "Radio estándar"
          $options:de-DE:
          - default: "Von Windows festgelegt"
          - off: "Aus"
          - small: "Kleiner Radius"
          - round: "Standardradius"
          $options:pt-BR:
          - default: "Definido pelo Windows"
          - off: "Desativado"
          - small: "Raio pequeno"
          - round: "Raio padrão"
          $options:zh-CN:
          - default: "由 Windows 决定"
          - off: "关闭"
          - small: "小半径"
          - round: "标准半径"
      $name: "Inactive windows"
      $name:ru-RU: "Неактивные окна"
      $name:es-ES: "Ventanas inactivas"
      $name:de-DE: "Inaktive Fenster"
      $name:pt-BR: "Janelas inativas"
      $name:zh-CN: "非活动窗口"
      $description: "Windows without focus"
      $description:ru-RU: "Окна вне фокуса"
      $description:es-ES: "Ventanas sin foco"
      $description:de-DE: "Fenster ohne Fokus"
      $description:pt-BR: "Janelas sem foco"
      $description:zh-CN: "非焦点窗口"
    - dialog:
        - color: hide
          $name: "Border color"
          $name:ru-RU: "Цвет рамки"
          $name:es-ES: "Color del borde"
          $name:de-DE: "Rahmenfarbe"
          $name:pt-BR: "Cor da borda"
          $name:zh-CN: "边框颜色"
        - corners: default
          $name: "Corner rounding"
          $name:ru-RU: "Скругление углов"
          $name:es-ES: "Redondeo de esquinas"
          $name:de-DE: "Eckenrundung"
          $name:pt-BR: "Arredondamento dos cantos"
          $name:zh-CN: "圆角"
          $options:
          - default: "Windows-defined"
          - off: "Off"
          - small: "Small radius"
          - round: "Standard radius"
          $options:ru-RU:
          - default: "Определено Windows"
          - off: "Отключено"
          - small: "Малый радиус"
          - round: "Стандартный радиус"
          $options:es-ES:
          - default: "Definido por Windows"
          - off: "Desactivado"
          - small: "Radio pequeño"
          - round: "Radio estándar"
          $options:de-DE:
          - default: "Von Windows festgelegt"
          - off: "Aus"
          - small: "Kleiner Radius"
          - round: "Standardradius"
          $options:pt-BR:
          - default: "Definido pelo Windows"
          - off: "Desativado"
          - small: "Raio pequeno"
          - round: "Raio padrão"
          $options:zh-CN:
          - default: "由 Windows 决定"
          - off: "关闭"
          - small: "小半径"
          - round: "标准半径"
      $name: "Dialogs"
      $name:ru-RU: "Диалоговые окна"
      $name:es-ES: "Cuadros de diálogo"
      $name:de-DE: "Dialogfelder"
      $name:pt-BR: "Caixas de diálogo"
      $name:zh-CN: "对话框"
      $description: "Classic dialogs with or without focus"
      $description:ru-RU: "Классические диалоговые окна, независимо от фокуса"
      $description:es-ES: "Cuadros de diálogo clásicos con o sin foco"
      $description:de-DE: "Klassische Dialoge mit oder ohne Fokus"
      $description:pt-BR: "Caixas de diálogo clássicas com ou sem foco"
      $description:zh-CN: "经典对话框，无论是否有焦点"
    - panels:
        - taskbar:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
          $name: "Taskbar"
          $name:ru-RU: "Панель задач"
          $name:es-ES: "Barra de tareas"
          $name:de-DE: "Taskleiste"
          $name:pt-BR: "Barra de tarefas"
          $name:zh-CN: "任务栏"
          $description: "Top edge of the taskbar"
          $description:ru-RU: "Верхняя кромка панели задач"
          $description:es-ES: "Borde superior de la barra de tareas"
          $description:de-DE: "Oberkante der Taskleiste"
          $description:pt-BR: "Borda superior da barra de tarefas"
          $description:zh-CN: "任务栏上边缘"
        - taskView:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
            - radius: ""
              $name: "Corner rounding"
              $name:ru-RU: "Скругление углов"
              $name:es-ES: "Redondeo de esquinas"
              $name:de-DE: "Eckenrundung"
              $name:pt-BR: "Arredondamento dos cantos"
              $name:zh-CN: "圆角"
          $name: "Task View"
          $name:ru-RU: "Представление задач"
          $name:es-ES: "Vista de tareas"
          $name:de-DE: "Taskansicht"
          $name:pt-BR: "Visão de Tarefas"
          $name:zh-CN: "任务视图"
          $description: "Virtual desktops strip"
          $description:ru-RU: "Панель виртуальных рабочих столов"
          $description:es-ES: "Barra de escritorios virtuales"
          $description:de-DE: "Leiste der virtuellen Desktops"
          $description:pt-BR: "Barra de áreas de trabalho virtuais"
          $description:zh-CN: "虚拟桌面栏"
        - startMenu:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
            - radius: ""
              $name: "Corner rounding"
              $name:ru-RU: "Скругление углов"
              $name:es-ES: "Redondeo de esquinas"
              $name:de-DE: "Eckenrundung"
              $name:pt-BR: "Arredondamento dos cantos"
              $name:zh-CN: "圆角"
          $name: "Start menu"
          $name:ru-RU: "Меню Пуск"
          $name:es-ES: "Menú Inicio"
          $name:de-DE: "Startmenü"
          $name:pt-BR: "Menu Iniciar"
          $name:zh-CN: "“开始”菜单"
          $description: "Start menu and its Phone Link panel"
          $description:ru-RU: "Меню Пуск и панель Телефон"
          $description:es-ES: "Menú Inicio y su panel Enlace Móvil"
          $description:de-DE: "Startmenü und sein Bereich Smartphone-Link"
          $description:pt-BR: "Menu Iniciar e seu painel Vincular ao Celular"
          $description:zh-CN: "“开始”菜单及其手机连接面板"
        - search:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
            - radius: ""
              $name: "Corner rounding"
              $name:ru-RU: "Скругление углов"
              $name:es-ES: "Redondeo de esquinas"
              $name:de-DE: "Eckenrundung"
              $name:pt-BR: "Arredondamento dos cantos"
              $name:zh-CN: "圆角"
          $name: "Search"
          $name:ru-RU: "Поиск"
          $name:es-ES: "Búsqueda"
          $name:de-DE: "Suche"
          $name:pt-BR: "Pesquisa"
          $name:zh-CN: "搜索"
          $description: "Outer border of the Windows Search panel"
          $description:ru-RU: "Внешняя рамка панели поиска"
          $description:es-ES: "Borde exterior del panel de búsqueda de Windows"
          $description:de-DE: "Außenrahmen des Windows-Suchbereichs"
          $description:pt-BR: "Borda externa do painel de pesquisa do Windows"
          $description:zh-CN: "Windows 搜索面板的外边框"
        - notificationCenter:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
            - radius: ""
              $name: "Corner rounding"
              $name:ru-RU: "Скругление углов"
              $name:es-ES: "Redondeo de esquinas"
              $name:de-DE: "Eckenrundung"
              $name:pt-BR: "Arredondamento dos cantos"
              $name:zh-CN: "圆角"
          $name: "Notifications"
          $name:ru-RU: "Уведомления"
          $name:es-ES: "Notificaciones"
          $name:de-DE: "Benachrichtigungen"
          $name:pt-BR: "Notificações"
          $name:zh-CN: "通知"
          $description: "Notification center, calendar, and desktop banners"
          $description:ru-RU: "Центр уведомлений, календарь и баннеры на рабочем столе"
          $description:es-ES: "Centro de notificaciones, calendario y banners del escritorio"
          $description:de-DE: "Benachrichtigungscenter, Kalender und Desktopbanner"
          $description:pt-BR: "Central de notificações, calendário e banners na área de trabalho"
          $description:zh-CN: "通知中心、日历和桌面横幅"
        - quickSettings:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
            - radius: ""
              $name: "Corner rounding"
              $name:ru-RU: "Скругление углов"
              $name:es-ES: "Redondeo de esquinas"
              $name:de-DE: "Eckenrundung"
              $name:pt-BR: "Arredondamento dos cantos"
              $name:zh-CN: "圆角"
          $name: "Quick Settings"
          $name:ru-RU: "Быстрые настройки"
          $name:es-ES: "Configuración rápida"
          $name:de-DE: "Schnelleinstellungen"
          $name:pt-BR: "Configurações rápidas"
          $name:zh-CN: "快速设置"
          $description: "Quick Settings and the media controls above them"
          $description:ru-RU: "Панель быстрых настроек и элементы управления воспроизведением"
          $description:es-ES: "Configuración rápida y los controles multimedia situados encima"
          $description:de-DE: "Schnelleinstellungen und die Mediensteuerung darüber"
          $description:pt-BR: "Configurações rápidas e os controles de mídia acima delas"
          $description:zh-CN: "快速设置及其上方的媒体控件"
        - keyboardLayout:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
            - radius: ""
              $name: "Corner rounding"
              $name:ru-RU: "Скругление углов"
              $name:es-ES: "Redondeo de esquinas"
              $name:de-DE: "Eckenrundung"
              $name:pt-BR: "Arredondamento dos cantos"
              $name:zh-CN: "圆角"
          $name: "Keyboard layout"
          $name:ru-RU: "Раскладка клавиатуры"
          $name:es-ES: "Distribución del teclado"
          $name:de-DE: "Tastaturlayout"
          $name:pt-BR: "Layout do teclado"
          $name:zh-CN: "键盘布局"
          $description: "Outer border of the keyboard layout selector"
          $description:ru-RU: "Панель выбора раскладки клавиатуры"
          $description:es-ES: "Borde exterior del selector de distribución del teclado"
          $description:de-DE: "Außenrahmen der Tastaturlayout-Auswahl"
          $description:pt-BR: "Borda externa do seletor de layout do teclado"
          $description:zh-CN: "键盘布局选择面板的外边框"
        - widgets:
            - color: hide
              $name: "Border color"
              $name:ru-RU: "Цвет рамки"
              $name:es-ES: "Color del borde"
              $name:de-DE: "Rahmenfarbe"
              $name:pt-BR: "Cor da borda"
              $name:zh-CN: "边框颜色"
          $name: "Widgets"
          $name:ru-RU: "Мини-приложения"
          $name:es-ES: "Widgets"
          $name:de-DE: "Widgets"
          $name:pt-BR: "Widgets"
          $name:zh-CN: "小组件"
          $description: "Outer border of the widgets board"
          $description:ru-RU: "Внешняя рамка панели мини-приложений"
          $description:es-ES: "Borde exterior del panel de widgets"
          $description:de-DE: "Außenrahmen des Widget-Boards"
          $description:pt-BR: "Borda externa do painel de widgets"
          $description:zh-CN: "小组件面板的外边框"
      $name: "System panels"
      $name:ru-RU: "Системные панели"
      $name:es-ES: "Paneles del sistema"
      $name:de-DE: "Systembereiche"
      $name:pt-BR: "Painéis do sistema"
      $name:zh-CN: "系统面板"
      $description: |-
        Corner radius in pixels:
        Empty field — Windows-defined
        0 — Square corners
        4 — Small radius
        8 — Standard radius
        16 — Large radius
      $description:ru-RU: |-
        Радиус скругления углов в пикселях:
        Пустое поле — определено Windows
        0 — прямые углы
        4 — малый радиус
        8 — стандартный радиус
        16 — большой радиус
      $description:es-ES: |-
        Radio de las esquinas en píxeles:
        Campo vacío — Definido por Windows
        0 — Esquinas rectas
        4 — Radio pequeño
        8 — Radio estándar
        16 — Radio grande
      $description:de-DE: |-
        Eckenradius in Pixeln:
        Leeres Feld — Von Windows festgelegt
        0 — Eckige Kanten
        4 — Kleiner Radius
        8 — Standardradius
        16 — Großer Radius
      $description:pt-BR: |-
        Raio dos cantos em pixels:
        Campo vazio — Definido pelo Windows
        0 — Cantos retos
        4 — Raio pequeno
        8 — Raio padrão
        16 — Raio grande
      $description:zh-CN: |-
        圆角半径（像素）：
        留空 — 由 Windows 决定
        0 — 直角
        4 — 小半径
        8 — 标准半径
        16 — 大半径
    - apps:
        - - process: ""
            $name: "Process"
            $name:ru-RU: "Процесс"
            $name:es-ES: "Proceso"
            $name:de-DE: "Prozess"
            $name:pt-BR: "Processo"
            $name:zh-CN: "进程"
            $description: "Executable name, e.g. steam.exe"
            $description:ru-RU: "Имя исполняемого файла, например steam.exe"
            $description:es-ES: "Nombre del ejecutable, por ejemplo steam.exe"
            $description:de-DE: "Name der Programmdatei, z. B. steam.exe"
            $description:pt-BR: "Nome do executável, por exemplo steam.exe"
            $description:zh-CN: "可执行文件名，例如 steam.exe"
          - activeWindow: ""
            $name: "Active window"
            $name:ru-RU: "Активное окно"
            $name:es-ES: "Ventana activa"
            $name:de-DE: "Aktives Fenster"
            $name:pt-BR: "Janela ativa"
            $name:zh-CN: "活动窗口"
          - inactiveWindow: ""
            $name: "Inactive window"
            $name:ru-RU: "Неактивное окно"
            $name:es-ES: "Ventana inactiva"
            $name:de-DE: "Inaktives Fenster"
            $name:pt-BR: "Janela inativa"
            $name:zh-CN: "非活动窗口"
          - dialog: ""
            $name: "Dialogs"
            $name:ru-RU: "Диалоговые окна"
            $name:es-ES: "Cuadros de diálogo"
            $name:de-DE: "Dialogfelder"
            $name:pt-BR: "Caixas de diálogo"
            $name:zh-CN: "对话框"
          - corners: inherit
            $name: "Corner rounding"
            $name:ru-RU: "Скругление углов"
            $name:es-ES: "Redondeo de esquinas"
            $name:de-DE: "Eckenrundung"
            $name:pt-BR: "Arredondamento dos cantos"
            $name:zh-CN: "圆角"
            $description: "Applies to all windows of the app"
            $description:ru-RU: "Применяется для всех окон приложения"
            $description:es-ES: "Se aplica a todas las ventanas de la aplicación"
            $description:de-DE: "Gilt für alle Fenster der App"
            $description:pt-BR: "Aplica-se a todas as janelas do aplicativo"
            $description:zh-CN: "应用于该应用的所有窗口"
            $options:
            - inherit: "General settings"
            - default: "Windows-defined"
            - off: "Off"
            - small: "Small radius"
            - round: "Standard radius"
            $options:ru-RU:
            - inherit: "Общие настройки"
            - default: "Определено Windows"
            - off: "Отключено"
            - small: "Малый радиус"
            - round: "Стандартный радиус"
            $options:es-ES:
            - inherit: "Configuración general"
            - default: "Definido por Windows"
            - off: "Desactivado"
            - small: "Radio pequeño"
            - round: "Radio estándar"
            $options:de-DE:
            - inherit: "Allgemeine Einstellungen"
            - default: "Von Windows festgelegt"
            - off: "Aus"
            - small: "Kleiner Radius"
            - round: "Standardradius"
            $options:pt-BR:
            - inherit: "Configurações gerais"
            - default: "Definido pelo Windows"
            - off: "Desativado"
            - small: "Raio pequeno"
            - round: "Raio padrão"
            $options:zh-CN:
            - inherit: "常规设置"
            - default: "由 Windows 决定"
            - off: "关闭"
            - small: "小半径"
            - round: "标准半径"
      $name: "App settings"
      $name:ru-RU: "Настройки приложений"
      $name:es-ES: "Configuración de aplicaciones"
      $name:de-DE: "App-Einstellungen"
      $name:pt-BR: "Configurações de aplicativos"
      $name:zh-CN: "应用设置"
      $description: |-
        Per-app window borders
        Empty field — General settings
        default — Windows-defined
      $description:ru-RU: |-
        Индивидуальные настройки рамок окон приложений
        Пустое поле — общие настройки
        default — определено Windows
      $description:es-ES: |-
        Bordes de ventana por aplicación
        Campo vacío — Configuración general
        default — Definido por Windows
      $description:de-DE: |-
        Fensterrahmen pro App
        Leeres Feld — Allgemeine Einstellungen
        default — Von Windows festgelegt
      $description:pt-BR: |-
        Bordas das janelas por aplicativo
        Campo vazio — Configurações gerais
        default — Definido pelo Windows
      $description:zh-CN: |-
        各应用的窗口边框设置
        留空 — 常规设置
        default — 由 Windows 决定
  $name: "Window and panel borders"
  $name:ru-RU: "Рамки окон и панелей"
  $name:es-ES: "Bordes de ventanas y paneles"
  $name:de-DE: "Fenster- und Panelrahmen"
  $name:pt-BR: "Bordas de janelas e painéis"
  $name:zh-CN: "窗口和面板边框"
  $description: |-
    Border color values:
    Empty field — Windows-defined
    hide — Hide border
    accent — Windows accent color
    #RRGGBB — Custom color
  $description:ru-RU: |-
    Допустимые значения цвета:
    Пустое поле — определено Windows
    hide — скрыть рамку
    accent — акцентный цвет Windows
    #RRGGBB — собственный цвет
  $description:es-ES: |-
    Valores de color:
    Campo vacío — Definido por Windows
    hide — Ocultar borde
    accent — Color de énfasis de Windows
    #RRGGBB — Color personalizado
  $description:de-DE: |-
    Mögliche Farbwerte:
    Leeres Feld — Von Windows festgelegt
    hide — Rahmen ausblenden
    accent — Windows-Akzentfarbe
    #RRGGBB — Eigene Farbe
  $description:pt-BR: |-
    Valores de cor:
    Campo vazio — Definido pelo Windows
    hide — Ocultar borda
    accent — Cor de destaque do Windows
    #RRGGBB — Cor personalizada
  $description:zh-CN: |-
    颜色值：
    留空 — 由 Windows 决定
    hide — 隐藏边框
    accent — Windows 主题色
    #RRGGBB — 自定义颜色
- titles:
    - disableAccent: true
      $name: "Disable accent color"
      $name:ru-RU: "Отключить акцентный цвет"
      $name:es-ES: "Desactivar el color de énfasis"
      $name:de-DE: "Akzentfarbe deaktivieren"
      $name:pt-BR: "Desativar cor de destaque"
      $name:zh-CN: "禁用主题色"
      $description: "Keep the usual color in the title bar area"
      $description:ru-RU: "Сохранить обычный цвет в области заголовка окна"
      $description:es-ES: "Conservar el color habitual en la barra de título de la ventana"
      $description:de-DE: "Die übliche Farbe der Titelleiste beibehalten"
      $description:pt-BR: "Manter a cor habitual da barra de título da janela"
      $description:zh-CN: "保留窗口标题栏的原有颜色"
  $name: "Window title bars"
  $name:ru-RU: "Заголовки окон"
  $name:es-ES: "Barras de título de las ventanas"
  $name:de-DE: "Fenstertitelleisten"
  $name:pt-BR: "Barras de título das janelas"
  $name:zh-CN: "窗口标题栏"
  $description: "Appearance and behavior of the title bar area"
  $description:ru-RU: "Внешний вид и поведение области заголовков окон"
  $description:es-ES: "Aspecto y comportamiento del área de la barra de título"
  $description:de-DE: "Aussehen und Verhalten des Titelleistenbereichs"
  $description:pt-BR: "Aparência e comportamento da área da barra de título"
  $description:zh-CN: "窗口标题栏区域的外观和行为"
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <optional>
#include <string_view>

namespace {

constexpr std::wstring_view Trim(std::wstring_view value) {
    constexpr auto whitespace = L" \t\r\n";
    const auto first = value.find_first_not_of(whitespace);
    if (first == value.npos) return {};
    return value.substr(first, value.find_last_not_of(whitespace) - first + 1);
}

constexpr wchar_t Lower(wchar_t c) {
    return c >= L'A' && c <= L'Z' ? c + (L'a' - L'A') : c;
}

constexpr bool Keyword(std::wstring_view value, std::wstring_view word) {
    if (value.size() != word.size()) return false;
    for (size_t i = 0; i < value.size(); ++i) {
        if (Lower(value[i]) != word[i]) return false;
    }
    return true;
}

enum class ColorMode { Default, Hide, Accent, Custom, Inherit };

struct BorderColor {
    ColorMode mode = ColorMode::Default;
    COLORREF rgb = 0;

    bool operator==(const BorderColor&) const = default;
    constexpr COLORREF Resolve(COLORREF accent) const {
        switch (mode) {
            case ColorMode::Custom: return rgb;
            case ColorMode::Accent: return accent;
            case ColorMode::Hide: return DWMWA_COLOR_NONE;
            default: return DWMWA_COLOR_DEFAULT;
        }
    }
};

constexpr std::optional<BorderColor> TryParseColor(std::wstring_view value, bool perApp = false) {
    value = Trim(value);
    if (value.empty()) return BorderColor{perApp ? ColorMode::Inherit : ColorMode::Default};
    if (perApp && Keyword(value, L"default")) return BorderColor{};
    if (Keyword(value, L"hide")) return BorderColor{ColorMode::Hide};
    if (Keyword(value, L"accent")) return BorderColor{ColorMode::Accent};
    if (value.starts_with(L'#')) value.remove_prefix(1);
    if (value.size() != 6) return {};
    unsigned rgb = 0;
    for (auto c : value) {
        c = Lower(c);
        if (c >= L'0' && c <= L'9') rgb = rgb * 16 + c - L'0';
        else if (c >= L'a' && c <= L'f') rgb = rgb * 16 + c - L'a' + 10;
        else return {};
    }
    return BorderColor{ColorMode::Custom, RGB(rgb >> 16, rgb >> 8, rgb)};
}

// Empty is distinct from zero (square corners). Reject malformed values and overflow.
constexpr int ParseRadius(std::wstring_view value) {
    value = Trim(value);
    if (value.empty()) return -1;
    int radius = 0;
    for (auto c : value) {
        if (c < L'0' || c > L'9' || radius > (INT_MAX - (c - L'0')) / 10) return -1;
        radius = radius * 10 + c - L'0';
    }
    return radius;
}

using Corner = DWM_WINDOW_CORNER_PREFERENCE;

constexpr Corner ParseCorner(std::wstring_view value) {
    if (value == L"off") return DWMWCP_DONOTROUND;
    if (value == L"small") return DWMWCP_ROUNDSMALL;
    if (value == L"round") return DWMWCP_ROUND;
    return DWMWCP_DEFAULT;
}

struct WindowStyle {
    BorderColor color;
    Corner corners = DWMWCP_DEFAULT;
    bool operator==(const WindowStyle&) const = default;
};

struct WindowSettings {
    WindowStyle active, inactive, dialog;
    bool disableAccent = false;

    constexpr bool AnyEnabled() const {
        return disableAccent || active != WindowStyle{} || inactive != WindowStyle{} || dialog != WindowStyle{};
    }
    bool operator==(const WindowSettings&) const = default;
};

struct AppStyle {
    BorderColor active{ColorMode::Inherit};
    BorderColor inactive{ColorMode::Inherit};
    BorderColor dialog{ColorMode::Inherit};
    std::optional<Corner> corners;
    bool operator==(const AppStyle&) const = default;
};

constexpr WindowStyle ResolveStyle(const WindowSettings& settings, const AppStyle& app,
                                   bool active, bool dialog) {
    auto style = dialog ? settings.dialog : active ? settings.active : settings.inactive;
    const auto color = dialog ? app.dialog : active ? app.active : app.inactive;
    if (color.mode != ColorMode::Inherit) style.color = color;
    if (app.corners) style.corners = *app.corners;
    return style;
}

enum class CaptionEffect { Default, Transparent, Neutral };

constexpr CaptionEffect CaptionFor(bool disableAccent, bool active, bool clientAtTop) {
    if (!disableAccent) return CaptionEffect::Default;
    // A translucent client can reveal the DWM caption even after deactivation.
    if (clientAtTop) return CaptionEffect::Transparent;
    return active ? CaptionEffect::Neutral : CaptionEffect::Default;
}

enum class ShellHost { Unknown, Explorer, Start, Search, Flyouts, Widgets };
enum class ShellBorder {
    None, Taskbar, TaskView, Start, Search, Notifications, QuickSettings, Widgets, KeyboardLayout, Count
};

struct ShellSetting {
    ShellHost host;
    ShellBorder border;
    const wchar_t* key;
};

constexpr ShellSetting kShellSettings[] = {
    {ShellHost::Explorer, ShellBorder::Taskbar, L"taskbar"},
    {ShellHost::Explorer, ShellBorder::TaskView, L"taskView"},
    {ShellHost::Explorer, ShellBorder::KeyboardLayout, L"keyboardLayout"},
    {ShellHost::Start, ShellBorder::Start, L"startMenu"},
    {ShellHost::Search, ShellBorder::Search, L"search"},
    {ShellHost::Flyouts, ShellBorder::Notifications, L"notificationCenter"},
    {ShellHost::Flyouts, ShellBorder::QuickSettings, L"quickSettings"},
    {ShellHost::Widgets, ShellBorder::Widgets, L"widgets"},
};

constexpr unsigned BorderBit(ShellBorder border) {
    return border == ShellBorder::None ? 0 : 1u << static_cast<unsigned>(border);
}

constexpr ShellBorder ShellBorderFor(ShellHost host,
                                     std::wstring_view type,
                                     std::wstring_view name) {
    if (host == ShellHost::Start && name == L"AcrylicBorder" &&
        type == L"Windows.UI.Xaml.Controls.Border") {
        return ShellBorder::Start;
    }
    if (host == ShellHost::Explorer && name == L"BackgroundStroke" &&
        type == L"Windows.UI.Xaml.Shapes.Rectangle") {
        return ShellBorder::Taskbar;
    }
    if (host == ShellHost::Explorer && type == L"Windows.UI.Xaml.Controls.Border" &&
        (name == L"VirtualDesktopBarBackground" || name == L"VirtualDesktopSwitcherBackground")) {
        return ShellBorder::TaskView;
    }
    if (host == ShellHost::Search && (name == L"AppBorder" || name == L"AccentAppBorder") &&
        type == L"Windows.UI.Xaml.Controls.Border") {
        return ShellBorder::Search;
    }
    if (host == ShellHost::Flyouts && type == L"Windows.UI.Xaml.Controls.Grid") {
        if (name == L"NotificationCenterGrid" || name == L"CalendarCenterGrid") {
            return ShellBorder::Notifications;
        }
        if (name == L"ControlCenterRegion" || name == L"MediaTransportControlsRegion") {
            return ShellBorder::QuickSettings;
        }
    }
    if (host == ShellHost::Flyouts && type == L"Windows.UI.Xaml.Controls.Border" &&
        (name == L"ToastBackgroundBorder" || name == L"ToastBackgroundBorder2" ||
         name == L"CalendarHeaderMinimizedOverlay")) {
        return ShellBorder::Notifications;
    }
    if (host == ShellHost::Widgets) {
        if (name == L"NavigationViewBorder" && type == L"Microsoft.UI.Xaml.Controls.Border") {
            return ShellBorder::Widgets;
        }
        if (name == L"WidgetBoardHost" && type == L"Microsoft.UI.Xaml.Controls.Grid") {
            return ShellBorder::Widgets;
        }
        if (name == L"WidgetBoardContent" &&
            (type == L"Microsoft.UI.Xaml.Controls.Grid" ||
             type == L"WidgetBoard.WidgetHostContentControl")) {
            return ShellBorder::Widgets;
        }
    }
    return ShellBorder::None;
}

constexpr bool IsStartPane(std::wstring_view name) {
    return name == L"MainMenu" || name == L"CompanionRoot";
}

constexpr bool IsStartBorderParent(std::wstring_view name, std::wstring_view type) {
    return IsStartPane(name) || (name.empty() && type == L"Windows.UI.Xaml.Controls.Grid");
}

constexpr bool IsKeyboardLayoutBorder(std::wstring_view type, std::wstring_view parent,
                                      std::wstring_view content, std::wstring_view owner) {
    return type == L"Windows.UI.Xaml.Controls.Grid" &&
           parent == L"Windows.UI.Xaml.Controls.ContentPresenter" &&
           content == L"Windows.UI.Xaml.Controls.ContentControl" &&
           owner == L"WindowsInternal.ComposableShell.Experiences.TextInput.Common.InputSwitcher";
}

}  // namespace

#include <roapi.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winstring.h>
#include <windhawk_utils.h>

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

namespace Foundation = winrt::Windows::Foundation;
namespace Xaml = winrt::Windows::UI::Xaml;
namespace WinUI = winrt::Microsoft::UI::Xaml;

ShellHost g_shellHost;

struct Worker {
    HANDLE thread = nullptr;
    HANDLE stop = nullptr;

    void Start(LPTHREAD_START_ROUTINE run) {
        if (thread) {
            if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0) {
                return;
            }
            Stop();
        }
        stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!stop) {
            return;
        }
        thread = CreateThread(nullptr, 0, run, stop, 0, nullptr);
        if (!thread) {
            CloseHandle(std::exchange(stop, nullptr));
        }
    }

    void Stop() {
        if (!thread) {
            return;
        }
        SetEvent(stop);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(std::exchange(thread, nullptr));
        CloseHandle(std::exchange(stop, nullptr));
    }
};

WindowSettings g_windowSettings;
struct AppRule {
    std::wstring name;
    AppStyle style;

    bool operator==(AppRule const&) const = default;
};

std::vector<AppRule> g_appRules;
std::vector<AppRule> g_requestedAppRules;
struct WindowOwner {
    DWORD pid;
    AppStyle style;
    ULONGLONG retryAfter = 0;
};

std::unordered_map<HWND, WindowOwner> g_windowOwners;
std::mutex g_windowSettingsMutex;
WindowSettings g_requestedWindowSettings;
winrt::handle g_windowSettingsChanged;
Worker g_windowWorker;
struct AppliedFrame {
    COLORREF border = DWMWA_COLOR_DEFAULT;
    COLORREF caption = DWMWA_COLOR_DEFAULT;
    Corner corners = DWMWCP_DEFAULT;

    bool operator==(const AppliedFrame&) const = default;
};

std::unordered_map<HWND, AppliedFrame> g_changedWindows;
std::unordered_set<HWND> g_pendingWindows;
UINT_PTR g_frameTimer;
HWND g_foreground;

bool ClassIs(HWND window, std::wstring_view name) {
    WCHAR buffer[96];
    int length = GetClassNameW(window, buffer, ARRAYSIZE(buffer));
    return std::wstring_view(buffer, length) == name;
}

bool IsMainExplorer() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetShellWindow(), &pid);
    return pid == GetCurrentProcessId();
}

thread_local bool g_shellWindowChanged;
thread_local HWND g_previousShellWindow;

void CALLBACK OnShellWindowEvent(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child,
                                DWORD, DWORD) {
    if (object != OBJID_WINDOW || child != CHILDID_SELF || !window) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        if (window == g_previousShellWindow) {
            g_previousShellWindow = nullptr;
            g_shellWindowChanged = true;
        }
    } else if (ClassIs(window, L"Progman") || ClassIs(window, L"Shell_TrayWnd") ||
               ClassIs(window, L"Windows.UI.Core.CoreWindow") ||
               ClassIs(window, L"Windows.UI.Composition.DesktopWindowContentBridge") ||
               ClassIs(window, L"Microsoft.UI.Content.DesktopChildSiteBridge") ||
               ClassIs(window, L"ControlCenterWindow")) {
        g_shellWindowChanged = true;
    }
}

bool WaitForShellActivity(HANDLE stop, DWORD delay) {
    ULONGLONG deadline = GetTickCount64() + delay;
    while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT) {
        if (std::exchange(g_shellWindowChanged, false)) {
            return true;
        }
        ULONGLONG now = GetTickCount64();
        DWORD remaining = delay == INFINITE ? INFINITE
                          : now < deadline ? static_cast<DWORD>(deadline - now)
                                           : 0;
        DWORD result = MsgWaitForMultipleObjects(1, &stop, FALSE, remaining, QS_ALLINPUT);
        if (result == WAIT_TIMEOUT) {
            return true;
        }
        if (result != WAIT_OBJECT_0 + 1) {
            break;
        }
        MSG message;
        while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT &&
               PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    return false;
}

bool WaitForShellOwnership(HANDLE stop) {
    if (IsMainExplorer()) {
        return true;
    }
    HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr,
                                       OnShellWindowEvent, GetCurrentProcessId(), 0,
                                       WINEVENT_OUTOFCONTEXT);
    if (!hook) {
        Wh_Log(L"Unable to watch for the Explorer shell window");
        return false;
    }
    while (!IsMainExplorer() && WaitForSingleObject(stop, 0) == WAIT_TIMEOUT) {
        g_previousShellWindow = GetShellWindow();
        DWORD previousPid = 0;
        if (g_previousShellWindow) {
            GetWindowThreadProcessId(g_previousShellWindow, &previousPid);
        }
        HWINEVENTHOOK previousHook = nullptr;
        if (previousPid && previousPid != GetCurrentProcessId()) {
            previousHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr,
                                           OnShellWindowEvent, previousPid, 0,
                                           WINEVENT_OUTOFCONTEXT);
        }
        // A taskbar creation or the loss of the old desktop can precede
        // registration of the new desktop by several messages.
        constexpr DWORD settleDelays[] = {50, 150, 500, 1500, 5000};
        for (DWORD delay : settleDelays) {
            if (IsMainExplorer() || !WaitForShellActivity(stop, delay)) {
                break;
            }
        }
        bool changed = false;
        if (!IsMainExplorer()) {
            changed = g_previousShellWindow != GetShellWindow() ||
                      WaitForShellActivity(stop, INFINITE);
        }
        if (previousHook) {
            UnhookWinEvent(previousHook);
        }
        g_previousShellWindow = nullptr;
        if (!changed) {
            break;
        }
    }
    UnhookWinEvent(hook);
    return WaitForSingleObject(stop, 0) == WAIT_TIMEOUT && IsMainExplorer();
}

constexpr wchar_t kDwmKey[] = L"Software\\Microsoft\\Windows\\DWM";

COLORREF ReadAccent() {
    DWORD color = 0, size = sizeof(color);
    if (RegGetValueW(HKEY_CURRENT_USER, kDwmKey, L"AccentColor", RRF_RT_REG_DWORD,
                     nullptr, &color, &size) == ERROR_SUCCESS) {
        return color & 0x00FFFFFF;
    }
    BOOL opaque;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
        return RGB(color >> 16, color >> 8, color);
    }
    return GetSysColor(COLOR_HIGHLIGHT);
}

// Each subscription shares its worker's existing wait loop.
struct ColorWatch {
    HKEY key = nullptr;
    winrt::handle changed{CreateEventW(nullptr, FALSE, FALSE, nullptr)};

    explicit ColorWatch(PCWSTR path) {
        if (changed && RegOpenKeyExW(HKEY_CURRENT_USER, path, 0, KEY_NOTIFY, &key) == ERROR_SUCCESS) {
            Arm();
        }
    }
    void Arm() {
        if (RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET,
                                    changed.get(), TRUE) != ERROR_SUCCESS) {
            RegCloseKey(std::exchange(key, nullptr));
        }
    }
    ~ColorWatch() {
        if (key) RegCloseKey(key);
    }
};

COLORREF g_windowAccent;

bool CaptionAccentEnabled() {
    HIGHCONTRASTW contrast{sizeof(contrast), 0, nullptr};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
        (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        return false;
    }
    DWORD value = 0;
    DWORD size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, kDwmKey,
                        L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &value,
                        &size) == ERROR_SUCCESS &&
           value != 0;
}

bool SetFrameColor(HWND window, DWORD attribute, COLORREF color) {
    HRESULT result = DwmSetWindowAttribute(window, attribute, &color, sizeof(color));
    if (SUCCEEDED(result)) {
        Wh_Log(L"DWM window %p attribute %lu = %08lX", window, attribute, color);
    }
    return SUCCEEDED(result);
}

bool ClientReachesTop(HWND window) {
    RECT frame{};
    POINT client{};
    return SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_EXTENDED_FRAME_BOUNDS,
                                           &frame, sizeof(frame))) &&
           ClientToScreen(window, &client) && client.y <= frame.top;
}

constexpr wchar_t kPersonalizeKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

COLORREF NeutralCaptionColor(HWND window) {
    BOOL supportsDark = FALSE;
    DWORD light = 1;
    DWORD size = sizeof(light);
    DwmGetWindowAttribute(window, DWMWA_USE_IMMERSIVE_DARK_MODE, &supportsDark,
                          sizeof(supportsDark));
    if (supportsDark && RegGetValueW(HKEY_CURRENT_USER, kPersonalizeKey,
                                    L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                                    &size) == ERROR_SUCCESS && !light) {
        return RGB(32, 32, 32);
    }
    return GetSysColor(COLOR_BTNFACE);
}

std::optional<AppStyle> FindAppRule(DWORD pid) {
    winrt::handle process{OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)};
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    std::wstring longPath;
    std::wstring_view filename;
    if (QueryFullProcessImageNameW(process.get(), 0, path, &length)) {
        filename = {path, length};
    } else if (GetLastError() == ERROR_INSUFFICIENT_BUFFER) {
        longPath.resize(32768);
        length = static_cast<DWORD>(longPath.size());
        if (QueryFullProcessImageNameW(process.get(), 0, longPath.data(), &length)) {
            filename = {longPath.data(), length};
        }
    }
    if (filename.empty()) {
        return {};
    }
    filename.remove_prefix(filename.find_last_of(L"\\/") + 1);

    for (auto const& entry : g_appRules) {
        if (CompareStringOrdinal(filename.data(), static_cast<int>(filename.size()),
                                 entry.name.c_str(), -1, TRUE) == CSTR_EQUAL) {
            return entry.style;
        }
    }
    return AppStyle{};  // A successful lookup with no matching rule is cacheable.
}

AppStyle StyleForOwner(HWND window, bool* retry = nullptr) {
    if (g_appRules.empty()) {
        return {};
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (!pid) {
        return {};
    }
    auto entry = g_windowOwners.find(window);
    const bool first = entry == g_windowOwners.end() || entry->second.pid != pid;
    if (first || (entry->second.retryAfter && GetTickCount64() >= entry->second.retryAfter)) {
        const auto style = FindAppRule(pid);
        // Retry once with the activation pass. Persistent failures are retried
        // only on a later window event, at most once per five seconds.
        const bool immediate = !style && first && retry;
        if (immediate) *retry = true;
        const ULONGLONG next = style ? 0 : immediate ? 1 : GetTickCount64() + 5000;
        entry = g_windowOwners.insert_or_assign(window, WindowOwner{pid, style.value_or(AppStyle{}), next}).first;
    }
    return entry->second.style;
}

AppliedFrame DesiredFrame(HWND window, std::optional<bool> captionAccent = std::nullopt,
                          bool* retry = nullptr) {
    if (!IsWindowVisible(window) || IsIconic(window)) {
        return {};
    }
    auto style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    bool hasCaption = (style & WS_CAPTION) == WS_CAPTION;
    bool dialog = ClassIs(window, L"#32770");
    if ((style & WS_CHILD) || !(dialog || hasCaption || (style & WS_THICKFRAME))) {
        return {};
    }
    bool active = window == g_foreground;
    const auto styleForWindow = ResolveStyle(g_windowSettings, StyleForOwner(window, retry), active, dialog);
    AppliedFrame desired;
    desired.border = styleForWindow.color.Resolve(g_windowAccent);
    desired.corners = styleForWindow.corners;
    if (hasCaption && g_windowSettings.disableAccent) {
        const bool enabled = captionAccent ? *captionAccent : CaptionAccentEnabled();
        switch (CaptionFor(enabled, active, enabled && ClientReachesTop(window))) {
            case CaptionEffect::Transparent: desired.caption = DWMWA_COLOR_NONE; break;
            case CaptionEffect::Neutral: desired.caption = NeutralCaptionColor(window); break;
            default: break;
        }
    }
    return desired;
}

bool ApplyWindowBorder(HWND window, bool reapply = false,
                       std::optional<bool> captionAccent = std::nullopt) {
    if (!window || GetAncestor(window, GA_ROOT) != window) {
        return false;
    }
    bool retry = false;
    AppliedFrame desired = DesiredFrame(window, captionAccent, &retry);
    auto changed = g_changedWindows.find(window);
    AppliedFrame applied = changed == g_changedWindows.end() ? AppliedFrame{} : changed->second;
    if ((applied.border != desired.border || (reapply && desired.border != DWMWA_COLOR_DEFAULT)) &&
        SetFrameColor(window, DWMWA_BORDER_COLOR, desired.border)) {
        applied.border = desired.border;
    }
    if ((applied.caption != desired.caption ||
         (reapply && desired.caption != DWMWA_COLOR_DEFAULT)) &&
        SetFrameColor(window, DWMWA_CAPTION_COLOR, desired.caption)) {
        applied.caption = desired.caption;
    }
    if ((applied.corners != desired.corners || (reapply && desired.corners != DWMWCP_DEFAULT)) &&
        SUCCEEDED(DwmSetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE,
                                        &desired.corners, sizeof(desired.corners)))) {
        applied.corners = desired.corners;
    }
    if (applied == AppliedFrame{}) {
        g_changedWindows.erase(window);
    } else {
        g_changedWindows.insert_or_assign(window, applied);
    }
    return retry || applied != desired;
}

void ScheduleFrameRetry(HWND window) {
    g_pendingWindows.insert(window);
    if (!g_frameTimer) {
        g_frameTimer = SetTimer(nullptr, 0, 80, nullptr);
        if (!g_frameTimer) g_pendingWindows.clear();
    }
}

void UpdateWindowFrame(HWND window) {
    // Retry a failed first write even when nothing has been recorded yet.
    // Also reapply successful overrides after the app's activation sequence.
    if (!window || GetAncestor(window, GA_ROOT) != window) return;
    if (ApplyWindowBorder(window, true) || g_changedWindows.contains(window)) {
        ScheduleFrameRetry(window);
    }
}

void RefreshWindows(bool reapply = false) {
    g_windowAccent = ReadAccent();
    g_foreground = GetForegroundWindow();
    // Read the system preference and high contrast once per enumeration.
    struct Refresh {
        bool reapply;
        bool captionAccent;
    } refresh{reapply, g_windowSettings.disableAccent && CaptionAccentEnabled()};
    EnumWindows([](HWND window, LPARAM param) -> BOOL {
        const auto& state = *reinterpret_cast<const Refresh*>(param);
        if (ApplyWindowBorder(window, state.reapply, state.captionAccent)) ScheduleFrameRetry(window);
        return TRUE;
    }, reinterpret_cast<LPARAM>(&refresh));
}

void CALLBACK OnWindowEvent(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child,
                            DWORD, DWORD) {
    if (object != OBJID_WINDOW || child != CHILDID_SELF) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        g_windowOwners.erase(window);
        g_changedWindows.erase(window);
        g_pendingWindows.erase(window);
    } else if (event == EVENT_OBJECT_HIDE) {
        g_pendingWindows.erase(window);
        ApplyWindowBorder(window);
    } else if (event == EVENT_OBJECT_SHOW || event == EVENT_SYSTEM_MINIMIZEEND ||
               event == EVENT_SYSTEM_MOVESIZEEND) {
        UpdateWindowFrame(window);
    } else if (event == EVENT_SYSTEM_FOREGROUND) {
        HWND previous = std::exchange(g_foreground, GetForegroundWindow());
        if (previous != g_foreground) {
            UpdateWindowFrame(previous);
        }
        UpdateWindowFrame(g_foreground);
    }
}

DWORD WINAPI RunWindowWorker(void* stopParameter) {
    HANDLE stop = static_cast<HANDLE>(stopParameter);
    if (!WaitForShellOwnership(stop)) {
        return 0;
    }
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const std::array hooks = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                        OnWindowEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr,
                        OnWindowEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND, nullptr,
                        OnWindowEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZEEND, EVENT_SYSTEM_MINIMIZEEND, nullptr,
                        OnWindowEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
    };

    if (hooks[0] && hooks[1]) {
        ColorWatch theme(kPersonalizeKey), dwm(kDwmKey);
        UINT_PTR themeTimer = 0;
        auto loadSettings = [] {
            std::lock_guard guard(g_windowSettingsMutex);
            g_windowSettings = g_requestedWindowSettings;
            if (g_appRules != g_requestedAppRules) {
                g_appRules = g_requestedAppRules;
                g_windowOwners.clear();
            }
        };
        loadSettings();
        RefreshWindows();
        for (;;) {
            HANDLE events[4] = {stop, g_windowSettingsChanged.get()};
            DWORD count = 2;
            if (theme.key) events[count++] = theme.changed.get();
            if (dwm.key) events[count++] = dwm.changed.get();
            const DWORD result = MsgWaitForMultipleObjects(count, events, FALSE, INFINITE,
                                                            QS_ALLINPUT);
            if (result == WAIT_OBJECT_0 + 1) {
                loadSettings();
                RefreshWindows();
                continue;
            }
            if (result >= WAIT_OBJECT_0 + 2 && result < WAIT_OBJECT_0 + count) {
                (events[result - WAIT_OBJECT_0] == theme.changed.get() ? theme : dwm).Arm();
                if (!themeTimer) {
                    // Let applications apply the new theme before reading their DWM flags.
                    themeTimer = SetTimer(nullptr, 0, 250, nullptr);
                    if (!themeTimer) {
                        RefreshWindows(true);
                    }
                }
                continue;
            }
            if (result != WAIT_OBJECT_0 + count) {
                break;
            }
            MSG message;
            while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT &&
                   PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (!message.hwnd && message.message == WM_TIMER &&
                    themeTimer && message.wParam == themeTimer) {
                    KillTimer(nullptr, std::exchange(themeTimer, 0));
                    RefreshWindows(true);
                    continue;
                }
                if (!message.hwnd && message.message == WM_TIMER &&
                    g_frameTimer && message.wParam == g_frameTimer) {
                    KillTimer(nullptr, std::exchange(g_frameTimer, 0));
                    for (HWND window : g_pendingWindows) {
                        ApplyWindowBorder(window, true);
                    }
                    g_pendingWindows.clear();
                    continue;
                }
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        if (themeTimer) {
            KillTimer(nullptr, themeTimer);
        }
    } else {
        Wh_Log(L"Unable to subscribe to window events");
    }

    for (HWINEVENTHOOK hook : hooks) {
        if (hook) {
            UnhookWinEvent(hook);
        }
    }
    if (g_frameTimer) {
        KillTimer(nullptr, std::exchange(g_frameTimer, 0));
    }
    g_pendingWindows.clear();
    g_windowOwners.clear();
    for (auto [window, frame] : g_changedWindows) {
        if (frame.border != DWMWA_COLOR_DEFAULT) {
            SetFrameColor(window, DWMWA_BORDER_COLOR, DWMWA_COLOR_DEFAULT);
        }
        if (frame.corners != DWMWCP_DEFAULT) {
            Corner reset = DWMWCP_DEFAULT;
            DwmSetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE, &reset, sizeof(reset));
        }
        if (frame.caption != DWMWA_COLOR_DEFAULT) {
            SetFrameColor(window, DWMWA_CAPTION_COLOR, DWMWA_COLOR_DEFAULT);
        }
    }
    g_changedWindows.clear();
    return 0;
}

struct PanelStyle {
    BorderColor color;
    int radius = -1;
    bool operator==(const PanelStyle&) const = default;
};
using PanelStyles = std::array<PanelStyle, static_cast<size_t>(ShellBorder::Count)>;
PanelStyles g_panelStyles{};
std::atomic<COLORREF> g_panelAccent;
std::mutex g_shellXamlMutex;

PanelStyle CurrentPanelStyle(ShellBorder border) {
    std::lock_guard guard(g_shellXamlMutex);
    return g_panelStyles[static_cast<size_t>(border)];
}

bool UsesPanelAccent() {
    std::lock_guard guard(g_shellXamlMutex);
    return std::ranges::any_of(g_panelStyles, [](const auto& style) {
        return style.color.mode == ColorMode::Accent;
    });
}

enum class EditKind { Brush, Opacity, BackgroundSizing, ShadowOrder, Radius };

struct EditValue {
    EditKind kind;
    DWORD value;
    bool operator==(const EditValue&) const = default;
};

// Windows can recycle a thread ID immediately. Track the lifetime of the
// actual owner once, not one OS handle per element or saved property.
struct PanelThread {
    DWORD id;
    uint64_t generation;
    bool operator==(PanelThread const&) const = default;
};

std::atomic<bool> g_shellXamlStopping;
std::mutex g_ownerMutex;
struct PanelOwner {
    winrt::handle handle;
    DWORD id;
    HWND endpoint = nullptr;
    HWND* cookie = nullptr;
};
std::unordered_map<uint64_t, PanelOwner> g_panelOwners;

void PruneClosedIslands();

PanelThread CurrentPanelThread() {
    static std::atomic<uint64_t> next{};
    thread_local const PanelThread owner = [] {
        // Only on the first use of a new UI thread, outside the source and edit locks.
        PruneClosedIslands();
        PanelThread result{GetCurrentThreadId(), ++next};
        winrt::handle handle{OpenThread(SYNCHRONIZE, FALSE, result.id)};
        if (handle) {
            std::lock_guard guard(g_ownerMutex);
            g_panelOwners.emplace(result.generation, PanelOwner{std::move(handle), result.id});
        }
        return result;
    }();
    return owner;
}

// A private message-only window survives the last flyout. Use the system
// STATIC class: it has no pointer into this module and needs no message loop
// of its own. Allocate at most one per participating UI thread.
HWND PanelEndpoint() {
    thread_local HWND endpoint;
    if (endpoint && GetPropW(endpoint, L"Windhawk.WBS.Owner") == &endpoint) return endpoint;
    endpoint = nullptr;
    const auto owner = CurrentPanelThread();
    if (g_shellXamlStopping) return nullptr;
    HWND window = CreateWindowExW(0, L"STATIC", nullptr, 0, 0, 0, 0, 0,
                                  HWND_MESSAGE, nullptr, nullptr, nullptr);
    if (!window) return nullptr;
    if (!SetPropW(window, L"Windhawk.WBS.Owner", &endpoint)) {
        DestroyWindow(window);
        return nullptr;
    }
    {
        std::lock_guard guard(g_ownerMutex);
        auto it = g_panelOwners.find(owner.generation);
        if (it != g_panelOwners.end() && !g_shellXamlStopping && !endpoint) {
            it->second.cookie = &endpoint;
            it->second.endpoint = endpoint = window;
            return endpoint;
        }
    }
    RemovePropW(window, L"Windhawk.WBS.Owner");
    DestroyWindow(window);
    return endpoint;
}

template<class Element, class Property>
struct PanelEdit {
    winrt::weak_ref<Element> element;
    Property property;
    Foundation::IInspectable previous, applied;
    EditValue value;
    ShellBorder border;
    PanelThread thread;
};

using XamlBorder = PanelEdit<Xaml::FrameworkElement, Xaml::DependencyProperty>;
using WidgetEdit = PanelEdit<WinUI::FrameworkElement, WinUI::DependencyProperty>;

// Release the edited properties on their UI threads, never at process detach.
[[clang::no_destroy]] std::optional<std::vector<XamlBorder>> g_shellXamlEdits{std::in_place};
std::atomic<uint64_t> g_panelRevision;
std::atomic<unsigned> g_shellXamlMask;

Worker g_shellXamlWorker;
winrt::handle g_shellContentChanged;
Worker g_shellSymbolWorker;
winrt::handle g_shellSymbolWake;

// Once the lookup has succeeded or exhausted its retries the worker can exit.
// A missing DLL is different: a later show/content event may still load it.
std::atomic<bool> g_shellSymbolsFinished;

void WakeShellSymbolWorker() {
    if (!g_shellSymbolsFinished && g_shellSymbolWake) {
        SetEvent(g_shellSymbolWake.get());
    }
}

std::mutex g_contentMutex;
std::unordered_set<DWORD> g_contentThreads;
std::atomic<bool> g_cleanupPending;

void NotifyShellContentChanged() {
    if (g_shellXamlStopping || (!g_shellXamlMask && !g_cleanupPending)) {
        return;
    }
    if (g_shellContentChanged) {
        {
            std::lock_guard guard(g_contentMutex);
            g_contentThreads.insert(GetCurrentThreadId());
        }
        SetEvent(g_shellContentChanged.get());
    }
    WakeShellSymbolWorker();
}

std::mutex g_sourcesMutex;

template<class Source>
struct XamlSources {
    std::vector<std::pair<PanelThread, winrt::weak_ref<Source>>> sources;

    bool Add(Source const& source) {
        const auto thread = CurrentPanelThread();
        std::lock_guard guard(g_sourcesMutex);
        if (g_shellXamlStopping) return false;
        bool known = false;
        std::erase_if(sources, [&](auto const& entry) {
            if (entry.first != thread) {
                return false;
            }
            auto existing = entry.second.get();
            known |= existing == source;
            return !existing;
        });
        if (known) {
            return false;
        }
        sources.emplace_back(thread, winrt::make_weak(source));
        return true;
    }

    std::vector<Source> OnCurrentThread() {
        const auto thread = CurrentPanelThread();
        std::lock_guard guard(g_sourcesMutex);
        std::vector<Source> current;
        std::erase_if(sources, [&](auto const& entry) {
            if (entry.first != thread) {
                return false;
            }
            if (auto source = entry.second.get()) {
                current.push_back(std::move(source));
                return false;
            }
            return true;
        });
        return current;
    }
};

using WidgetSource = WinUI::Hosting::DesktopWindowXamlSource;
using ShellSource = Xaml::Hosting::DesktopWindowXamlSource;
XamlSources<WidgetSource> g_widgetSources;
XamlSources<ShellSource> g_shellSources;
XamlSources<Xaml::FrameworkElement> g_taskViewRoots;
XamlSources<Xaml::FrameworkElement> g_controlCenterElements;

struct MeasuredTaskbar {
    PanelThread thread;
    winrt::weak_ref<Xaml::FrameworkElement> frame;
    winrt::weak_ref<Xaml::FrameworkElement> stroke;
};
std::vector<MeasuredTaskbar> g_measuredTaskbars;

decltype(&RoGetActivationFactory) g_getActivationFactory;
using CreateXamlSource = HRESULT(WINAPI*)(void*, void*, void**, void**);
CreateXamlSource g_createXamlSource;
using SetXamlContent = HRESULT(WINAPI*)(IUnknown*, void*);
SetXamlContent g_setXamlContent;
using ActivateInstance = HRESULT(WINAPI*)(void*, void**);
ActivateInstance g_createMetadata, g_activateXamlType;
using GetXamlType = HRESULT(WINAPI*)(void*, HSTRING, void**);
GetXamlType g_getXamlType;
std::mutex g_factoryMutex;

bool IsShellXamlWindow(HWND window);

HWND ShellSourceWindow(ShellSource const& source) {
    HWND island = nullptr;
    auto native = source.try_as<IDesktopWindowXamlSourceNative>();
    return native && SUCCEEDED(native->get_WindowHandle(&island)) && island
        ? GetAncestor(island, GA_ROOT) : nullptr;
}

bool CurrentThreadOwnsShellXamlWindow() {
    bool found = false;
    EnumThreadWindows(GetCurrentThreadId(), [](HWND window, LPARAM result) -> BOOL {
        if (!IsShellXamlWindow(window)) {
            return TRUE;
        }
        *reinterpret_cast<bool*>(result) = true;
        return FALSE;
    }, reinterpret_cast<LPARAM>(&found));
    return found;
}

template<class Method, class Interface>
void HookFactoryMethod(Interface const& instance, size_t slot, Method hook, Method& original) {
    std::lock_guard guard(g_factoryMutex);
    if (!original && !g_shellXamlStopping) {
        auto table = *reinterpret_cast<void***>(winrt::get_abi(instance));
        if (WindhawkUtils::SetFunctionHook(reinterpret_cast<Method>(table[slot]), hook, &original)) {
            Wh_ApplyHookOperations();
        }
    }
}

HRESULT WINAPI CaptureShellContent(IUnknown* self, void* content) {
    const HRESULT hr = g_setXamlContent(self, content);
    if (SUCCEEDED(hr) && content && !g_shellXamlStopping) {
        try {
            ShellSource source{nullptr};
            winrt::copy_from_abi(source, self);
            bool notify = true;
            if (g_shellHost == ShellHost::Explorer) {
                if (const HWND window = ShellSourceWindow(source)) {
                    if (!IsShellXamlWindow(window)) {
                        return hr;
                    }
                } else {
                    // Content can be set before the island has a native window.
                    notify = CurrentThreadOwnsShellXamlWindow();
                }
            }
            g_shellSources.Add(source);
            if (notify) {
                NotifyShellContentChanged();
            }
        } catch (...) {
            Wh_Log(L"Unable to track XAML island content: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

template<class Source>
HRESULT WINAPI CaptureXamlSource(void* factory, void* outer, void** inner, void** result) {
    const HRESULT hr = g_createXamlSource(factory, outer, inner, result);
    if (SUCCEEDED(hr) && result && *result && !g_shellXamlStopping) {
        try {
            Source source{nullptr};
            winrt::copy_from_abi(source, *result);
            if constexpr (std::is_same_v<Source, WidgetSource>) {
                g_widgetSources.Add(source);
                NotifyShellContentChanged();
            } else {
                // IDesktopWindowXamlSource::put_Content follows get_Content.
                HookFactoryMethod(source, 7, CaptureShellContent, g_setXamlContent);
                g_shellSources.Add(source);
            }
        } catch (...) {
            Wh_Log(L"Unable to track XAML source: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

constexpr std::wstring_view kSwitcherMetadata =
    L"WindowsInternal.ComposableShell.Experiences.Switcher.Switcher_XamlTypeInfo.XamlMetaDataProvider";
constexpr std::wstring_view kVirtualDesktopBar =
    L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement";
constexpr std::wstring_view kKeyboardLayoutType =
    L"WindowsInternal.ComposableShell.Experiences.TextInput.Common.InputSwitcher";
constexpr std::wstring_view kTextInputMetadata =
    L"TextInput.Extensions.TextInputExtensionsXamlMetadataProvider";
XamlSources<Xaml::FrameworkElement> g_keyboardLayoutElements;
ActivateInstance g_activateKeyboardLayout;
ActivateInstance g_createTextInputMetadata;
GetXamlType g_getTextInputXamlType;

HRESULT WINAPI CaptureKeyboardLayout(void* factory, void** result) {
    const HRESULT hr = g_activateKeyboardLayout(factory, result);
    if (SUCCEEDED(hr) && result && *result && !g_shellXamlStopping) {
        try {
            Foundation::IInspectable value{nullptr};
            winrt::copy_from_abi(value, *result);
            if (winrt::get_class_name(value) == kKeyboardLayoutType) {
                if (auto element = value.try_as<Xaml::FrameworkElement>()) {
                    g_keyboardLayoutElements.Add(element);
                    NotifyShellContentChanged();
                    Wh_Log(L"Discovered keyboard layout selector on thread %lu", GetCurrentThreadId());
                }
            }
        } catch (...) {
            Wh_Log(L"Unable to track the keyboard layout selector: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

HRESULT WINAPI FindKeyboardLayoutType(void* provider, HSTRING name, void** result) {
    const HRESULT hr = g_getTextInputXamlType(provider, name, result);
    if (SUCCEEDED(hr) && name && result && *result && !g_shellXamlStopping &&
        std::wstring_view(WindowsGetStringRawBuffer(name, nullptr)) == kKeyboardLayoutType) {
        try {
            Xaml::Markup::IXamlType type{nullptr};
            winrt::copy_from_abi(type, *result);
            HookFactoryMethod(type, 18, CaptureKeyboardLayout, g_activateKeyboardLayout);
        } catch (...) {
            Wh_Log(L"Unable to hook keyboard layout activation: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

HRESULT WINAPI CaptureTextInputMetadata(void* factory, void** result) {
    const HRESULT hr = g_createTextInputMetadata(factory, result);
    if (SUCCEEDED(hr) && result && *result && !g_shellXamlStopping) {
        try {
            Foundation::IInspectable value{nullptr};
            winrt::copy_from_abi(value, *result);
            if (auto provider = value.try_as<Xaml::Markup::IXamlMetadataProvider>()) {
                HookFactoryMethod(provider, 7, FindKeyboardLayoutType, g_getTextInputXamlType);
            }
        } catch (...) {
            Wh_Log(L"Unable to hook text input metadata: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

HRESULT WINAPI CaptureTaskView(void* factory, void** result) {
    const HRESULT hr = g_activateXamlType(factory, result);
    if (SUCCEEDED(hr) && result && *result && !g_shellXamlStopping) {
        try {
            Foundation::IInspectable value{nullptr};
            winrt::copy_from_abi(value, *result);
            if (winrt::get_class_name(value) == kVirtualDesktopBar) {
                if (auto root = value.try_as<Xaml::FrameworkElement>()) {
                    g_taskViewRoots.Add(root);
                    NotifyShellContentChanged();
                }
            }
        } catch (...) {
            Wh_Log(L"Unable to track Task View content: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

HRESULT WINAPI FindTaskViewType(void* provider, HSTRING name, void** result) {
    const HRESULT hr = g_getXamlType(provider, name, result);
    if (SUCCEEDED(hr) && name && result && *result && !g_shellXamlStopping &&
        std::wstring_view(WindowsGetStringRawBuffer(name, nullptr)) == kVirtualDesktopBar) {
        try {
            Xaml::Markup::IXamlType type{nullptr};
            winrt::copy_from_abi(type, *result);
            // IXamlType::ActivateInstance follows the twelve type properties.
            HookFactoryMethod(type, 18, CaptureTaskView, g_activateXamlType);
        } catch (...) {
            Wh_Log(L"Unable to hook Task View activation: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

HRESULT WINAPI CaptureSwitcherMetadata(void* factory, void** result) {
    const HRESULT hr = g_createMetadata(factory, result);
    if (SUCCEEDED(hr) && result && *result && !g_shellXamlStopping) {
        try {
            Foundation::IInspectable value{nullptr};
            winrt::copy_from_abi(value, *result);
            if (auto provider = value.try_as<Xaml::Markup::IXamlMetadataProvider>()) {
                // GetXamlTypeByFullName is the second method after IInspectable.
                HookFactoryMethod(provider, 7, FindTaskViewType, g_getXamlType);
            }
        } catch (...) {
            Wh_Log(L"Unable to hook Task View metadata: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

template<class Source, class Factory>
void HookXamlSource(Foundation::IInspectable const& object) {
    if (auto factory = object.try_as<Factory>()) {
        // The composable factory declares CreateInstance immediately after IInspectable.
        HookFactoryMethod(factory, 6, CaptureXamlSource<Source>, g_createXamlSource);
    }
}

HRESULT WINAPI FindShellFactory(HSTRING classId, REFIID iid, void** result) {
    const HRESULT hr = g_getActivationFactory(classId, iid, result);
    if (FAILED(hr) || !classId || !result || !*result || g_shellXamlStopping) {
        return hr;
    }
    try {
        const std::wstring_view name = WindowsGetStringRawBuffer(classId, nullptr);
        Foundation::IInspectable object{nullptr};
        if (g_shellHost == ShellHost::Widgets && name == winrt::name_of<WidgetSource>()) {
            winrt::copy_from_abi(object, *result);
            HookXamlSource<WidgetSource, WinUI::Hosting::IDesktopWindowXamlSourceFactory>(object);
        } else if ((g_shellHost == ShellHost::Explorer || g_shellHost == ShellHost::Flyouts) &&
                   name == winrt::name_of<ShellSource>()) {
            winrt::copy_from_abi(object, *result);
            HookXamlSource<ShellSource, Xaml::Hosting::IDesktopWindowXamlSourceFactory>(object);
        } else if (g_shellHost == ShellHost::Explorer && name == kSwitcherMetadata) {
            winrt::copy_from_abi(object, *result);
            if (auto factory = object.try_as<Foundation::IActivationFactory>()) {
                HookFactoryMethod(factory, 6, CaptureSwitcherMetadata, g_createMetadata);
            }
        } else if (g_shellHost == ShellHost::Explorer && name == kTextInputMetadata) {
            winrt::copy_from_abi(object, *result);
            if (auto factory = object.try_as<Foundation::IActivationFactory>()) {
                HookFactoryMethod(factory, 6, CaptureTextInputMetadata, g_createTextInputMetadata);
            }
        }
    } catch (...) {
        Wh_Log(L"Unable to hook shell XAML factory: %08X", winrt::to_hresult());
    }
    return hr;
}

[[clang::no_destroy]] std::optional<std::vector<WidgetEdit>> g_widgetEdits{std::in_place};

// ReadLocalValue can re-box structs. Compare their values and use identity
// for brushes so a later replacement by the shell or another mod wins on unload.
template<class Edit>
bool StillApplied(const Edit& edit, const Foundation::IInspectable& local) {
    if (edit.applied == local) return true;
    auto same = [&]<class T>() {
        auto value = local.try_as<Foundation::IReference<T>>();
        return value && value.Value() == winrt::unbox_value<T>(edit.applied);
    };
    switch (edit.value.kind) {
        case EditKind::Opacity: return same.template operator()<double>();
        case EditKind::BackgroundSizing:
            return same.template operator()<Xaml::Controls::BackgroundSizing>();
        case EditKind::ShadowOrder:
            return same.template operator()<int32_t>();
        case EditKind::Radius:
            return same.template operator()<Xaml::CornerRadius>();
        case EditKind::Brush:
            return false;
    }
    return false;
}

template<class Edit, class Property>
void RestorePanelProperties(std::vector<Edit>& edits, Property const& unset);

// UnhookWindowsHookEx can return while a callback is executing. Keep the
// lifetime of a callback independent of the request slot, which can be
// reused as soon as the sender times out. No lock is held while entering XAML.
std::mutex g_callbackMutex;
std::condition_variable g_callbacksIdle;
unsigned g_shellCallbacks;

struct ShellCallback {
    ShellCallback() {
        std::lock_guard guard(g_callbackMutex);
        ++g_shellCallbacks;
    }
    ~ShellCallback() {
        std::lock_guard guard(g_callbackMutex);
        if (!--g_shellCallbacks && g_shellXamlStopping) g_callbacksIdle.notify_all();
    }
};

void WaitForShellCallbacks() {
    std::unique_lock lock(g_callbackMutex);
    g_callbacksIdle.wait(lock, [] { return !g_shellCallbacks; });
}

// Do not hold the journal lock across SetValue: it can reenter layout.
unsigned g_panelWriters;
std::condition_variable g_panelIdle;
struct PanelWrite {
    bool admitted = false;

    PanelWrite() {
        std::lock_guard guard(g_shellXamlMutex);
        if (!g_shellXamlStopping) {
            ++g_panelWriters;
            admitted = true;
        }
    }

    ~PanelWrite() {
        if (!admitted) return;
        std::lock_guard guard(g_shellXamlMutex);
        if (!--g_panelWriters && g_shellXamlStopping) g_panelIdle.notify_all();
    }
};

template<class Edit, class Element, class Property, class Create>
void SetPanelProperty(std::vector<Edit>& edits, Element const& element, Property const& property,
                      ShellBorder border, EditValue value, Create create) {
    if (g_shellXamlStopping) return;
    const auto thread = CurrentPanelThread();
    auto previous = element.ReadLocalValue(property);
    Foundation::IInspectable applied{nullptr};
    {
        std::lock_guard guard(g_shellXamlMutex);
        auto it = std::find_if(edits.begin(), edits.end(), [&](auto const& edit) {
            return edit.thread == thread && edit.property == property && edit.element.get() == element;
        });
        if (it != edits.end()) {
            const bool owned = StillApplied(*it, previous);
            if (owned && it->value == value) return;
            if (owned) previous = it->previous;
            if (it->value == value) applied = it->applied;
        }
    }
    if (!applied) applied = create();
    // Setting a property can synchronously trigger layout on this UI thread.
    PanelWrite write;
    if (!write.admitted || !PanelEndpoint() || g_shellXamlStopping) return;
    element.SetValue(property, applied);
    {
        std::lock_guard guard(g_shellXamlMutex);
        std::erase_if(edits, [&](auto const& edit) {
            if (edit.thread != thread) return false;
            auto live = edit.element.get();
            return !live || (live == element && edit.property == property);
        });
        edits.push_back({winrt::make_weak(element), property, previous, applied, value, border, thread});
    }
    // A stop during SetValue can be handled immediately on the owner thread.
    if (g_shellXamlStopping) {
        RestorePanelProperties(edits, Property::UnsetValue());
        return;
    }
    Wh_Log(L"Panel %u property %u = %08lX", static_cast<unsigned>(border),
           static_cast<unsigned>(value.kind), value.value);
}

constexpr bool KeepProperty(PanelStyle style, EditKind kind, ShellBorder border) {
    if (border == ShellBorder::Taskbar) {
        // Hiding the dedicated stroke must leave its theme-bound Fill alone.
        if (style.color.mode == ColorMode::Hide) return kind == EditKind::Opacity;
        return kind == EditKind::Brush && style.color.mode != ColorMode::Default;
    }
    if (kind == EditKind::Opacity) return false;
    if (kind == EditKind::Radius) return style.radius >= 0;
    if (kind == EditKind::BackgroundSizing) return style.color.mode == ColorMode::Hide;
    return style.color.mode != ColorMode::Default;
}

template<class Edit, class Property>
void RestorePanelProperties(std::vector<Edit>& edits, Property const& unset) {
    std::vector<Edit> restore;
    const auto thread = CurrentPanelThread();
    {
        std::lock_guard guard(g_shellXamlMutex);
        for (auto it = edits.begin(); it != edits.end();) {
            const auto& style = g_panelStyles[static_cast<size_t>(it->border)];
            if (it->thread == thread &&
                (g_shellXamlStopping || !KeepProperty(style, it->value.kind, it->border))) {
                restore.push_back(std::move(*it));
                it = edits.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (auto const& edit : restore) {
        try {
            auto element = edit.element.get();
            if (!element || !StillApplied(edit, element.ReadLocalValue(edit.property))) continue;
            if (edit.previous == unset) {
                element.ClearValue(edit.property);
            } else {
                element.SetValue(edit.property, edit.previous);
            }
        } catch (...) {
            Wh_Log(L"Unable to restore a panel property: %08X", winrt::to_hresult());
        }
    }
}

template<class Brush, class Edit, class Element, class Property>
void ApplyPanelBrush(std::vector<Edit>& edits, Element const& element, ShellBorder border,
                     Property const& property, BorderColor color) {
    if (color.mode == ColorMode::Default) return;
    // Leave the original inset intact, even when hiding the border.
    const auto rgb = color.Resolve(g_panelAccent.load());
    SetPanelProperty(edits, element, property, border, {EditKind::Brush, rgb}, [&] {
        winrt::Windows::UI::Color value{};
        if (rgb != DWMWA_COLOR_NONE) value = {255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
        return Brush{value};
    });
}

constexpr bool SupportsPanelRadius(ShellBorder border) {
    return border != ShellBorder::Taskbar && border != ShellBorder::Widgets &&
           border != ShellBorder::None && border != ShellBorder::Count;
}

constexpr bool IsRadiusLayer(ShellHost host, std::wstring_view name) {
    if (host == ShellHost::Start) {
        return name == L"AcrylicOverlay" || name == L"StartDropShadow" ||
               name == L"RootGridDropShadow" || name == L"DropShadow" ||
               name == L"RightCompanionDropShadow" || name == L"LeftCompanionDropShadow";
    }
    return host == ShellHost::Search &&
           (name == L"LayerBorder" || name == L"AccentLayerBorder" || name == L"dropshadow");
}

void ApplyXamlBorder(Xaml::FrameworkElement const& element, ShellBorder border, bool layer = false) {
    using namespace Xaml::Controls;
    const auto style = CurrentPanelStyle(border);
    auto& edits = *g_shellXamlEdits;
    if (border == ShellBorder::Taskbar) {
        if (style.color.mode == ColorMode::Hide) {
            SetPanelProperty(edits, element, Xaml::UIElement::OpacityProperty(), border,
                             {EditKind::Opacity, 0}, [] { return winrt::box_value(0.0); });
        } else {
            ApplyPanelBrush<Xaml::Media::SolidColorBrush>(
                edits, element, border, Xaml::Shapes::Shape::FillProperty(), style.color);
        }
        return;
    }

    const bool grid = !layer && element.try_as<Grid>();
    if (layer) {
        // Search declares its shadow after the frame. Keep it behind the custom edge.
        if (border == ShellBorder::Search && element.Name() == L"dropshadow" &&
            KeepProperty(style, EditKind::ShadowOrder, border)) {
            SetPanelProperty(edits, element, Canvas::ZIndexProperty(), border,
                             {EditKind::ShadowOrder, 0}, [] { return winrt::box_value(int32_t{-1}); });
        }
    } else {
        if (KeepProperty(style, EditKind::BackgroundSizing, border)) {
            // Extend the panel's own background underneath the transparent brush.
            auto sizing = grid ? Grid::BackgroundSizingProperty() : Border::BackgroundSizingProperty();
            SetPanelProperty(edits, element, sizing, border, {EditKind::BackgroundSizing, 0}, [] {
                return winrt::box_value(BackgroundSizing::OuterBorderEdge);
            });
        }
        auto brush = grid ? Grid::BorderBrushProperty() : Border::BorderBrushProperty();
        ApplyPanelBrush<Xaml::Media::SolidColorBrush>(edits, element, border, brush, style.color);
    }
    if (style.radius >= 0) {
        const double r = style.radius;
        auto radius = grid ? Grid::CornerRadiusProperty() : Border::CornerRadiusProperty();
        SetPanelProperty(edits, element, radius, border,
                         {EditKind::Radius, static_cast<DWORD>(style.radius)},
                         [&] { return winrt::box_value(Xaml::CornerRadius{r, r, r, r}); });
    }
}

// Islands created before the activation hooks were installed may not have
// a CoreWindow. Learn their root from focus without retaining the subtree.
XamlSources<Xaml::UIElement> g_focusedRoots;
XamlSources<WinUI::UIElement> g_widgetRoots;
// XAML can keep a snapshot of the delegate after successful revocation,
// even after the originating UI thread exits. Count actual delegate lifetimes
// separately from subscriptions, so re-enabling can subscribe immediately.
unsigned g_focusDelegates;
struct FocusLifetime {
    std::atomic<bool> active{true};

    FocusLifetime() {
        std::lock_guard guard(g_callbackMutex);
        ++g_focusDelegates;
    }
    ~FocusLifetime() {
        std::lock_guard guard(g_callbackMutex);
        if (!--g_focusDelegates && g_shellXamlStopping) g_callbacksIdle.notify_all();
    }
};

struct FocusSubscription {
    winrt::event_token token{};
    std::weak_ptr<FocusLifetime> lifetime;

    bool ResumeIfLive() const {
        auto alive = lifetime.lock();
        if (!alive) return false;
        // A failed revoke leaves the original subscription in place.
        // A zero token means registration is still in progress.
        if (token.value) alive->active = true;
        return true;
    }
};
std::unordered_map<uint64_t, FocusSubscription> g_focusTokens;

template<class Manager, class Element>
void WatchIslandFocus(XamlSources<Element>& roots) noexcept try {
    if (!PanelEndpoint()) return;
    const auto thread = CurrentPanelThread().generation;
    std::shared_ptr<FocusLifetime> lifetime;
    {
        std::lock_guard guard(g_sourcesMutex);
        if (g_shellXamlStopping) return;
        auto& subscription = g_focusTokens[thread];
        if (subscription.ResumeIfLive()) return;
        // Reserve before subscribing: registration itself can reenter XAML.
        lifetime = std::make_shared<FocusLifetime>();
        subscription = {{}, lifetime};
    }
    const auto token = Manager::GotFocus([&roots, lifetime](auto const&, auto const& args) noexcept {
        ShellCallback callback;
        if (!lifetime->active || !g_shellXamlMask || g_shellXamlStopping) return;
        try {
            auto element = args.NewFocusedElement().template try_as<Element>();
            if (!element) return;
            auto root = element.XamlRoot();
            if (!root) return;
            auto content = root.Content();
            if (!content) return;
            if (!roots.Add(content)) return;
            Wh_Log(L"Discovered focused island on thread %lu", GetCurrentThreadId());
            NotifyShellContentChanged();
        } catch (...) {
            Wh_Log(L"Cannot read focused island: %08X", winrt::to_hresult());
        }
    });
    std::lock_guard guard(g_sourcesMutex);
    g_focusTokens.at(thread).token = token;
} catch (...) {
    {
        const auto generation = CurrentPanelThread().generation;
        std::lock_guard guard(g_sourcesMutex);
        g_focusTokens.erase(generation);
    }
    Wh_Log(L"Cannot watch focus: %08X", winrt::to_hresult());
}

// The projected event remover discards the HRESULT. Only retire the token
// on success, independently of any snapshots still held by the event source.
template<class Manager, class Statics>
void RevokeFocus(winrt::event_token token) {
    auto factory = winrt::get_activation_factory<Manager, Statics>();
    auto abi = static_cast<winrt::impl::abi_t<Statics>*>(winrt::get_abi(factory));
    winrt::check_hresult(abi->remove_GotFocus(token));
}

void StopWatchingFocus() noexcept try {
    const auto thread = CurrentPanelThread().generation;
    winrt::event_token token{};
    {
        std::lock_guard guard(g_sourcesMutex);
        auto node = g_focusTokens.find(thread);
        if (node == g_focusTokens.end()) return;
        if (!node->second.token.value) return;  // A reentrant registration is still in progress.
        auto alive = node->second.lifetime.lock();
        if (!alive) {
            g_focusTokens.erase(node);
            return;
        }
        alive->active = false;
        token = node->second.token;
    }
    if (g_shellHost == ShellHost::Widgets) {
        RevokeFocus<WinUI::Input::FocusManager, WinUI::Input::IFocusManagerStatics>(token);
    } else {
        RevokeFocus<Xaml::Input::FocusManager, Xaml::Input::IFocusManagerStatics6>(token);
    }
    std::lock_guard guard(g_sourcesMutex);
    const auto node = g_focusTokens.find(thread);
    if (node != g_focusTokens.end() && node->second.token.value == token.value) g_focusTokens.erase(node);
} catch (...) {
    Wh_Log(L"Cannot remove focus subscription: %08X", winrt::to_hresult());
}

unsigned ScanWidgetTree(WinUI::DependencyObject const& node, unsigned depth = 0) {
    if (!node || depth == 36) return 0;
    unsigned found = 0;
    using namespace WinUI::Controls;
    if (auto element = node.try_as<WinUI::FrameworkElement>()) {
        auto border = ShellBorderFor(ShellHost::Widgets, winrt::get_class_name(element), element.Name());
        if (border == ShellBorder::Widgets) {
            WinUI::DependencyProperty brush{nullptr};
            if (element.try_as<Grid>()) {
                brush = Grid::BorderBrushProperty();
            } else if (element.try_as<Border>()) {
                brush = Border::BorderBrushProperty();
            } else if (element.try_as<Control>()) {
                brush = Control::BorderBrushProperty();
            }
            if (brush) {
                found |= BorderBit(border);
                ApplyPanelBrush<WinUI::Media::SolidColorBrush>(
                    *g_widgetEdits, element, border, brush, CurrentPanelStyle(border).color);
            }
        }
    }
    const int count = WinUI::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int child = 0; child < count; ++child) {
        found |= ScanWidgetTree(WinUI::Media::VisualTreeHelper::GetChild(node, child), depth + 1);
    }
    return found;
}

unsigned RefreshWidgets() {
    auto sources = g_widgetSources.OnCurrentThread();
    auto roots = g_widgetRoots.OnCurrentThread();
    unsigned found = 0;
    for (auto const& source : sources) found |= ScanWidgetTree(source.Content());
    if (!found) {
        for (auto const& root : roots) found |= ScanWidgetTree(root);
        if (!found) WatchIslandFocus<WinUI::Input::FocusManager>(g_widgetRoots);
    }
    return found;
}

enum class ShellScan { Discover, Settings, Shutdown };

unsigned ScanShellTree(Xaml::DependencyObject const& node, unsigned mask, unsigned depth = 0,
                       Xaml::FrameworkElement* stroke = nullptr) {
    if (!node || depth == 36) return 0;
    unsigned found = 0;
    if (auto element = node.try_as<Xaml::FrameworkElement>()) {
        const auto type = winrt::get_class_name(element);
        const auto name = element.Name();
        // Thumbnail flyouts contain another Rectangle#BackgroundStroke.
        if (g_shellHost == ShellHost::Explorer && name == L"HoverFlyoutBackgroundControl") return 0;
        auto border = ShellBorderFor(g_shellHost, type, name);
        const bool layer = type == L"Windows.UI.Xaml.Controls.Border" && IsRadiusLayer(g_shellHost, name);
        if (layer) {
            border = g_shellHost == ShellHost::Start ? ShellBorder::Start : ShellBorder::Search;
        }
        if ((mask & BorderBit(ShellBorder::KeyboardLayout)) && element.try_as<Xaml::Controls::Grid>()) {
            auto presenter = Xaml::Media::VisualTreeHelper::GetParent(element);
            auto content = presenter ? Xaml::Media::VisualTreeHelper::GetParent(presenter) : nullptr;
            auto owner = content ? Xaml::Media::VisualTreeHelper::GetParent(content) : nullptr;
            if (owner && IsKeyboardLayoutBorder(type, winrt::get_class_name(presenter),
                                                winrt::get_class_name(content), winrt::get_class_name(owner))) {
                border = ShellBorder::KeyboardLayout;
            }
        }
        if (mask & BorderBit(border)) {
            auto parent = !layer && border == ShellBorder::Start
                ? Xaml::Media::VisualTreeHelper::GetParent(element).try_as<Xaml::FrameworkElement>()
                : nullptr;
            if (layer || border != ShellBorder::Start ||
                (parent && IsStartBorderParent(parent.Name(), winrt::get_class_name(parent)))) {
                ApplyXamlBorder(element, border, layer);
                if (!layer) found |= BorderBit(border);
                if (stroke && border == ShellBorder::Taskbar && !*stroke) {
                    *stroke = element;
                }
            }
        }
    }
    const int count = Xaml::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int child = 0; child < count; ++child) {
        found |= ScanShellTree(Xaml::Media::VisualTreeHelper::GetChild(node, child), mask, depth + 1, stroke);
    }
    return found;
}

Xaml::UIElement ShellSourceContent(ShellSource const& source) noexcept try {
    return source.Content();
} catch (...) {
    Wh_Log(L"Unable to read XAML island content: %08X", winrt::to_hresult());
    return nullptr;
}

template<class Visit>
void VisitControlCenter(Visit const& visit) {
    auto sources = g_shellSources.OnCurrentThread();
    auto elements = g_controlCenterElements.OnCurrentThread();
    std::vector<Xaml::XamlRoot> scanned;
    auto scan = [&](Xaml::UIElement const& element) {
        if (!element) {
            return;
        }
        try {
            if (auto root = element.XamlRoot(); !root) {
                visit(element);
            } else if (std::ranges::find(scanned, root) == scanned.end()) {
                scanned.push_back(root);
                visit(root.Content());
                for (auto popup : Xaml::Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
                    visit(popup.Child());
                }
            }
        } catch (...) {
            Wh_Log(L"Unable to scan Quick Settings XAML root: %08X", winrt::to_hresult());
        }
    };
    for (auto const& source : sources) {
        scan(ShellSourceContent(source));
    }
    for (auto const& element : elements) {
        scan(element);
    }
}

unsigned ScanPanels(unsigned mask) {
    if (!mask) return 0;
    unsigned found = 0;
    std::vector<Xaml::UIElement> scanned;
    auto visit = [&](Xaml::UIElement const& root) {
        if (!root || std::ranges::find(scanned, root) != scanned.end()) return;
        scanned.push_back(root);
        found |= ScanShellTree(root, mask);
    };

    if (g_shellHost == ShellHost::Flyouts && (mask & BorderBit(ShellBorder::QuickSettings))) {
        VisitControlCenter(visit);
    }
    if (auto window = Xaml::Window::Current()) {
        visit(window.Content());
        for (auto popup : Xaml::Media::VisualTreeHelper::GetOpenPopups(window)) {
            visit(popup.Child());
        }
    }
    return found;
}

// The layout selector can start a fresh UI thread on every invocation.
// Drop only entries whose owner has exited. Never resolve another thread's
// weak reference or touch its UI. Release saved property values outside locks.
void PruneClosedIslands() {
    std::unordered_set<uint64_t> closed;
    {
        std::lock_guard guard(g_ownerMutex);
        std::erase_if(g_panelOwners, [&](auto const& entry) {
            if (WaitForSingleObject(entry.second.handle.get(), 0) != WAIT_OBJECT_0) return false;
            closed.insert(entry.first);
            return true;
        });
    }
    if (closed.empty()) return;
    {
        std::lock_guard guard(g_sourcesMutex);
        std::erase_if(g_focusTokens, [&](auto const& entry) {
            return closed.contains(entry.first);
        });
        auto stale = [&](auto const& entry) { return closed.contains(entry.first.generation); };
        std::erase_if(g_shellSources.sources, stale);
        std::erase_if(g_keyboardLayoutElements.sources, stale);
        std::erase_if(g_taskViewRoots.sources, stale);
        std::erase_if(g_focusedRoots.sources, stale);
        std::erase_if(g_controlCenterElements.sources, stale);
        std::erase_if(g_widgetRoots.sources, stale);
        std::erase_if(g_widgetSources.sources, stale);
        std::erase_if(g_measuredTaskbars, [&](auto const& item) { return closed.contains(item.thread.generation); });
    }
    std::vector<XamlBorder> expired;
    std::vector<WidgetEdit> expiredWidgets;
    {
        std::lock_guard guard(g_shellXamlMutex);
        const auto prune = [&](auto& edits, auto& removed) {
            std::erase_if(edits, [&](auto& edit) {
                if (!closed.contains(edit.thread.generation)) return false;
                removed.push_back(std::move(edit));
                return true;
            });
        };
        if (g_shellXamlEdits) prune(*g_shellXamlEdits, expired);
        if (g_widgetEdits) prune(*g_widgetEdits, expiredWidgets);
    }
    Wh_Log(L"Retired %zu UI threads and %zu panel properties", closed.size(), expired.size() + expiredWidgets.size());
}

bool IsKeyboardLayoutWindow(HWND window) {
    return ClassIs(window, L"Shell_InputSwitchTopLevelWindow");
}

bool ApplyMeasuredTaskbar(Xaml::FrameworkElement const& frame, unsigned mask);

unsigned ScanShellOnUiThread(HWND hwnd, ShellScan scan) noexcept try {
    const unsigned mask = g_shellXamlStopping ? 0 : g_shellXamlMask.load();
    unsigned found = 0;
    // A missed settings message must be recovered on the next discovery,
    // even if this thread's last configured border was just disabled.
    thread_local uint64_t restoredRevision;
    const auto revision = g_panelRevision.load();
    if (scan == ShellScan::Shutdown || restoredRevision != revision) scan = ShellScan::Settings;
    if (scan == ShellScan::Settings && !g_shellXamlStopping) PruneClosedIslands();
    if (!mask || (g_shellHost == ShellHost::Explorer && !(mask & BorderBit(ShellBorder::TaskView)))) {
        StopWatchingFocus();
    }
    if (g_shellXamlStopping) {
        // A discovery-only owner may never have initialized XAML. No need
        // to activate a framework to tear down an empty journal.
        std::lock_guard guard(g_shellXamlMutex);
        if (g_widgetEdits->empty() && g_shellXamlEdits->empty()) return 0;
    }
    if (g_shellHost == ShellHost::Widgets) {
        if (scan == ShellScan::Settings) {
            RestorePanelProperties(*g_widgetEdits, WinUI::DependencyProperty::UnsetValue());
            restoredRevision = revision;
        }
        return mask ? RefreshWidgets() : 0;
    }
    if (scan == ShellScan::Settings) {
        RestorePanelProperties(*g_shellXamlEdits, Xaml::DependencyProperty::UnsetValue());
        restoredRevision = revision;
    }
    if (mask && g_shellHost == ShellHost::Explorer) {
        // Explorer may already have cached the factory before the mod loaded.
        static std::once_flag installSource;
        if (GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
            std::call_once(installSource, [] {
                auto factory = winrt::try_get_activation_factory<ShellSource,
                    Xaml::Hosting::IDesktopWindowXamlSourceFactory>();
                if (factory) HookXamlSource<ShellSource, Xaml::Hosting::IDesktopWindowXamlSourceFactory>(factory);
            });
        }
        const unsigned keyboardMask = mask & BorderBit(ShellBorder::KeyboardLayout);
        const unsigned shellMask = mask & ~keyboardMask;
        const bool keyboardWindow = keyboardMask && IsKeyboardLayoutWindow(hwnd);
        if (keyboardWindow && scan != ShellScan::Settings) PruneClosedIslands();
        auto sources = g_shellSources.OnCurrentThread();
        auto taskViews = g_taskViewRoots.OnCurrentThread();
        std::vector<Xaml::FrameworkElement> measuredTaskbars;
        if (mask & BorderBit(ShellBorder::Taskbar)) {
            const auto thread = CurrentPanelThread();
            std::lock_guard guard(g_sourcesMutex);
            for (auto const& entry : g_measuredTaskbars) {
                if (entry.thread == thread) {
                    if (auto frame = entry.frame.get()) {
                        measuredTaskbars.push_back(std::move(frame));
                    }
                }
            }
        }
        for (auto const& source : sources) {
            const HWND window = ShellSourceWindow(source);
            if (window && !IsShellXamlWindow(window)) {
                continue;
            }
            if (keyboardWindow && (!window || window == hwnd)) {
                found |= ScanShellTree(ShellSourceContent(source), keyboardMask);
            } else if (shellMask) {
                found |= ScanShellTree(ShellSourceContent(source), shellMask);
            }
        }
        for (auto const& frame : measuredTaskbars) {
            if (ApplyMeasuredTaskbar(frame, BorderBit(ShellBorder::Taskbar))) {
                found |= BorderBit(ShellBorder::Taskbar);
            }
        }
        for (auto const& taskView : taskViews) {
            if (shellMask) {
                found |= ScanShellTree(taskView, shellMask);
            }
        }
        if (keyboardMask) {
            auto keyboardLayouts = g_keyboardLayoutElements.OnCurrentThread();
            for (auto const& layout : keyboardLayouts) {
                found |= ScanShellTree(layout, keyboardMask);
            }
            if (keyboardWindow) {
                if (auto window = Xaml::Window::Current()) {
                    found |= ScanShellTree(window.Content(), keyboardMask);
                    for (auto popup : Xaml::Media::VisualTreeHelper::GetOpenPopups(window)) {
                        found |= ScanShellTree(popup.Child(), keyboardMask);
                    }
                }
            }
        }
        const unsigned missing = shellMask & BorderBit(ShellBorder::TaskView) & ~found;
        if (missing && !keyboardWindow &&
            (ClassIs(hwnd, L"Windows.UI.Core.CoreWindow") || ClassIs(hwnd, L"XamlExplorerHostIslandWindow"))) {
            auto roots = g_focusedRoots.OnCurrentThread();
            for (auto const& root : roots) found |= ScanShellTree(root, missing);
            if (!(found & missing)) WatchIslandFocus<Xaml::Input::FocusManager>(g_focusedRoots);
        }
    } else if (g_shellHost != ShellHost::Explorer) {
        found = ScanPanels(mask);
    }
    return found;
} catch (...) {
    Wh_Log(L"Shell XAML scan failed: %08X", winrt::to_hresult());
    return 0;
}

using ControlCenterFocus = HRESULT(WINAPI*)(IUnknown*, void*);
using ControlCenterConnect = HRESULT(WINAPI*)(IUnknown*, int, IUnknown*);
ControlCenterFocus g_controlCenterFocus;
ControlCenterConnect g_controlCenterConnect;

void RememberControlCenterElement(IUnknown* object) noexcept try {
    if (!object || g_shellXamlStopping) {
        return;
    }
    Xaml::FrameworkElement element{nullptr};
    if (FAILED(object->QueryInterface(winrt::guid_of<Xaml::FrameworkElement>(), winrt::put_abi(element)))) {
        return;
    }
    if (!g_controlCenterElements.Add(element)) return;
    NotifyShellContentChanged();
    Wh_Log(L"Discovered Quick Settings content on thread %lu", GetCurrentThreadId());
} catch (...) {
    Wh_Log(L"Unable to track Quick Settings content: %08X", winrt::to_hresult());
}

HRESULT WINAPI ControlCenterFocusHook(IUnknown* self, void* args) {
    const HRESULT hr = g_controlCenterFocus(self, args);
    if (SUCCEEDED(hr)) {
        RememberControlCenterElement(self);
    }
    return hr;
}

HRESULT WINAPI ControlCenterConnectHook(IUnknown* self, int id, IUnknown* target) {
    const HRESULT hr = g_controlCenterConnect(self, id, target);
    if (SUCCEEDED(hr)) {
        // Connect runs inside InitializeComponent. Track the constructed child
        // so the deferred scan can find its root once it is attached.
        RememberControlCenterElement(target);
    }
    return hr;
}

enum class ControlCenterHookResult { Installed, Missing, Retry, Failed };

ControlCenterHookResult HookControlCenter(HMODULE module) {
    void* focus = nullptr;
    void* connect = nullptr;
    const WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
         &focus, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Markup::IComponentConnector>::Connect(int,void *))"},
         &connect, nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(module, controlCenterDllHooks, ARRAYSIZE(controlCenterDllHooks))) {
        return ControlCenterHookResult::Retry;
    }
    if (!focus && !connect) {
        Wh_Log(L"Quick Settings discovery symbols are unavailable on this build");
        return ControlCenterHookResult::Missing;
    }
    std::lock_guard guard(g_factoryMutex);
    if (g_shellXamlStopping) {
        return ControlCenterHookResult::Failed;
    }
    const bool focusHook = focus && WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ControlCenterFocus>(focus), ControlCenterFocusHook, &g_controlCenterFocus);
    const bool connectHook = connect && WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ControlCenterConnect>(connect), ControlCenterConnectHook, &g_controlCenterConnect);
    const bool installed = (focusHook || connectHook) && Wh_ApplyHookOperations();
    Wh_Log(L"Quick Settings discovery hooks: %s", installed ? L"ready" : L"unavailable");
    return installed ? ControlCenterHookResult::Installed : ControlCenterHookResult::Failed;
}

struct ControlCenterHookRetry {
    size_t retries = 0;
    ULONGLONG nextAttempt = 0;
    bool finished = false;

    DWORD Update() {
        if (finished) {
            return INFINITE;
        }
        HMODULE module = GetModuleHandleW(L"ControlCenter.dll");
        if (!module) {
            return INFINITE;
        }
        const ULONGLONG now = GetTickCount64();
        if (nextAttempt > now) {
            return static_cast<DWORD>(nextAttempt - now);
        }
        // Allow Windhawk's regular and startup failure caches to expire.
        constexpr DWORD delays[] = {65'000, 4 * 60 * 60 * 1'000 + 2'000};
        if (HookControlCenter(module) != ControlCenterHookResult::Retry) {
            finished = true;
            return INFINITE;
        }
        if (retries == ARRAYSIZE(delays)) {
            Wh_Log(L"Quick Settings symbol lookup exhausted its retries");
            finished = true;
            return INFINITE;
        }
        const DWORD delay = delays[retries++];
        nextAttempt = GetTickCount64() + delay;
        return delay;
    }
};

// Keep the retry budget if the shell worker is stopped and restarted by settings.
ControlCenterHookRetry g_controlCenterHookRetry;

using MeasureTaskbarFrame = HRESULT(WINAPI*)(IUnknown*, Foundation::Size, Foundation::Size*);
MeasureTaskbarFrame g_measureTaskbarFrame;
bool g_taskbarLayoutHookInstalled;

bool ApplyMeasuredTaskbar(Xaml::FrameworkElement const& frame, unsigned mask) {
    const auto thread = CurrentPanelThread();
    Xaml::FrameworkElement stroke{nullptr};
    {
        std::lock_guard guard(g_sourcesMutex);
        auto entry = std::find_if(g_measuredTaskbars.begin(), g_measuredTaskbars.end(),
                                  [&](auto const& item) { return item.thread == thread && item.frame.get() == frame; });
        if (entry != g_measuredTaskbars.end()) {
            stroke = entry->stroke.get();
            if (!stroke || !stroke.IsLoaded() || stroke.XamlRoot() != frame.XamlRoot()) {
                stroke = nullptr;
                g_measuredTaskbars.erase(entry);
            }
        }
        if (!stroke) {
            std::erase_if(g_measuredTaskbars, [thread](auto const& item) {
                return item.thread == thread && !item.frame.get();
            });
        }
    }
    if (stroke) {
        ApplyXamlBorder(stroke, ShellBorder::Taskbar);
        return true;
    }

    ScanShellTree(frame, mask, 0, &stroke);
    if (stroke && !g_shellXamlStopping) {
        std::lock_guard guard(g_sourcesMutex);
        g_measuredTaskbars.push_back({thread, winrt::make_weak(frame), winrt::make_weak(stroke)});
    }
    return static_cast<bool>(stroke);
}

HRESULT WINAPI MeasureTaskbarFrameHook(IUnknown* self, Foundation::Size available, Foundation::Size* result) {
    const HRESULT hr = g_measureTaskbarFrame(self, available, result);
    ShellCallback callback;
    const unsigned mask = g_shellXamlStopping ? 0 : g_shellXamlMask.load() & BorderBit(ShellBorder::Taskbar);
    if (SUCCEEDED(hr) && mask) {
        try {
            Xaml::FrameworkElement frame{nullptr};
            if (SUCCEEDED(self->QueryInterface(winrt::guid_of<Xaml::FrameworkElement>(), winrt::put_abi(frame)))) {
                ApplyMeasuredTaskbar(frame, mask);
            }
        } catch (...) {
            Wh_Log(L"Unable to update the taskbar frame: %08X", winrt::to_hresult());
        }
    }
    return hr;
}

enum class TaskbarHookResult { Installed, Missing, Retry };

TaskbarHookResult HookTaskbarLayout(HMODULE module) {
    void* measure = nullptr;
    // Taskbar.View.dll, ExplorerExtensions.dll
    const WindhawkUtils::SYMBOL_HOOK hook[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &measure, nullptr, true},
    };
    if (!WindhawkUtils::HookSymbols(module, hook, ARRAYSIZE(hook))) {
        return TaskbarHookResult::Retry;
    }
    if (!measure) {
        return TaskbarHookResult::Missing;
    }
    std::lock_guard guard(g_factoryMutex);
    if (g_shellXamlStopping) {
        return TaskbarHookResult::Missing;
    }
    // Windhawk removes disabled hooks after applying, including failed installs.
    return WindhawkUtils::SetFunctionHook(reinterpret_cast<MeasureTaskbarFrame>(measure),
                                          MeasureTaskbarFrameHook, &g_measureTaskbarFrame) &&
                   Wh_ApplyHookOperations()
        ? TaskbarHookResult::Installed
        : TaskbarHookResult::Retry;
}

struct TaskbarLayoutRetry {
    std::pair<HMODULE, HMODULE> modules{};
    size_t retries = 0;
    ULONGLONG nextAttempt = 0;

    DWORD Update() {
        if (g_taskbarLayoutHookInstalled) {
            return INFINITE;
        }
        DWORD owner = 0;
        GetWindowThreadProcessId(FindWindowW(L"Shell_TrayWnd", nullptr), &owner);
        if (owner != GetCurrentProcessId()) {
            return INFINITE;
        }

        const std::pair loaded{GetModuleHandleW(L"Taskbar.View.dll"),
                               GetModuleHandleW(L"ExplorerExtensions.dll")};
        if (modules != loaded) {
            *this = TaskbarLayoutRetry{loaded};
        }
        const ULONGLONG now = GetTickCount64();
        if (nextAttempt > now) {
            return static_cast<DWORD>(nextAttempt - now);
        }

        // Windhawk can cache a lookup failure for one minute, or four hours on startup.
        constexpr DWORD delays[] = {2'000, 65'000, 4 * 60 * 60 * 1'000 + 2'000};
        if (retries > ARRAYSIZE(delays)) {
            return INFINITE;
        }
        for (HMODULE module : {modules.first, modules.second}) {
            if (!module) {
                continue;
            }
            switch (HookTaskbarLayout(module)) {
                case TaskbarHookResult::Installed:
                    g_taskbarLayoutHookInstalled = true;
                    Wh_Log(L"Taskbar layout hook installed");
                    return INFINITE;
                case TaskbarHookResult::Missing:
                    continue;
                case TaskbarHookResult::Retry:
                    Wh_Log(L"Taskbar layout hook could not be installed");
                    if (retries < ARRAYSIZE(delays)) {
                        const DWORD delay = delays[retries++];
                        nextAttempt = GetTickCount64() + delay;
                        return delay;
                    }
                    continue;
            }
        }
        retries = ARRAYSIZE(delays) + 1;
        return INFINITE;
    }
};

DWORD WINAPI RunShellSymbolWorker(void* parameter) {
    const HANDLE stop = static_cast<HANDLE>(parameter);
    const HANDLE handles[] = {stop, g_shellSymbolWake.get()};
    const DWORD count = g_shellSymbolWake ? ARRAYSIZE(handles) : 1;
    TaskbarLayoutRetry taskbarLayout;
    while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT && !g_shellXamlStopping) {
        const unsigned mask = g_shellXamlMask.load();
        DWORD timeout = INFINITE;
        if (g_shellHost == ShellHost::Explorer && (mask & BorderBit(ShellBorder::Taskbar))) {
            timeout = taskbarLayout.Update();
        } else if (g_shellHost == ShellHost::Flyouts && (mask & BorderBit(ShellBorder::QuickSettings))) {
            timeout = g_controlCenterHookRetry.Update();
        }
        if (g_taskbarLayoutHookInstalled || g_controlCenterHookRetry.finished) {
            g_shellSymbolsFinished = true;
            break;
        }
        const DWORD result = WaitForMultipleObjects(count, handles, FALSE, timeout);
        if (result != WAIT_TIMEOUT && (count == 1 || result != WAIT_OBJECT_0 + 1)) {
            break;
        }
    }
    return 0;
}

UINT ShellScanMessage() {
    static const UINT message = RegisterWindowMessageW(L"Windhawk.WindowsBorderSwitch.ScanShellXaml");
    return message;
}

// Only the sending thread changes the hook registration. Never forget a
// failed removal or stack another hook on that thread while one is pending.
std::mutex g_shellScanMutex;
std::unordered_map<DWORD, HHOOK> g_pendingUnhooks;

bool RemoveShellHook(HHOOK hook) {
    return UnhookWindowsHookEx(hook) || GetLastError() == ERROR_INVALID_HOOK_HANDLE;
}

void DrainShellHooks() {
    std::lock_guard guard(g_shellScanMutex);
    while (!g_pendingUnhooks.empty()) {
        std::erase_if(g_pendingUnhooks, [](auto const& entry) {
            return RemoveShellHook(entry.second);
        });
        if (!g_pendingUnhooks.empty()) Sleep(50);
    }
}
struct ShellDispatch {
    WPARAM id;
    HWND window;
    DWORD thread;
    bool claimed;
    ShellScan scan;
    std::optional<unsigned> result;
};
std::mutex g_dispatchMutex;
ShellDispatch g_dispatch{};

LRESULT CALLBACK ShellScanHook(int code, WPARAM wParam, LPARAM lParam) {
    ShellCallback callback;
    if (code == HC_ACTION) {
        const auto& message = *reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (message.message == ShellScanMessage()) {
            std::optional<ShellScan> scan;
            const auto id = message.wParam;
            {
                std::lock_guard lock(g_dispatchMutex);
                if (id && id == g_dispatch.id && !g_dispatch.claimed && message.hwnd == g_dispatch.window &&
                    GetCurrentThreadId() == g_dispatch.thread) {
                    g_dispatch.claimed = true;
                    scan = g_dispatch.scan;
                }
            }
            if (scan) {
                const auto result = *scan == ShellScan::Shutdown || PanelEndpoint()
                    ? ScanShellOnUiThread(message.hwnd, *scan) : 0;
                std::lock_guard lock(g_dispatchMutex);
                if (id == g_dispatch.id) g_dispatch.result = result;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

unsigned RequestShellScan(HWND window, ShellScan scan, bool* delivered = nullptr) {
    if (delivered) *delivered = false;
    DWORD pid = 0;
    const DWORD thread = GetWindowThreadProcessId(window, &pid);
    const UINT message = ShellScanMessage();
    if (!thread || pid != GetCurrentProcessId() || !message) return 0;
    if (thread == GetCurrentThreadId()) {
        ShellCallback callback;
        if (g_shellXamlStopping && scan != ShellScan::Shutdown) return 0;
        if (delivered) *delivered = true;
        return ScanShellOnUiThread(window, scan);
    }
    std::lock_guard guard(g_shellScanMutex);
    if (g_shellXamlStopping && scan != ShellScan::Shutdown) return 0;
    if (auto it = g_pendingUnhooks.find(thread); it != g_pendingUnhooks.end()) {
        if (!RemoveShellHook(it->second)) return 0;
        g_pendingUnhooks.erase(it);
    }
    const auto hook = SetWindowsHookExW(WH_CALLWNDPROC, ShellScanHook, nullptr, thread);
    if (!hook) return 0;
    static WPARAM nextId;
    const auto id = ++nextId;
    {
        std::lock_guard lock(g_dispatchMutex);
        g_dispatch = {id, window, thread, false, scan, std::nullopt};
    }
    if (scan == ShellScan::Shutdown) {
        SendMessageW(window, message, id, 0);
    } else {
        SendMessageTimeoutW(window, message, id, 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT, 1000, nullptr);
    }
    ShellDispatch completed;
    {
        // Revoke even a claimed request. A stalled or dead owner cannot block
        // other threads, and a late result cannot complete their requests.
        std::lock_guard lock(g_dispatchMutex);
        completed = std::exchange(g_dispatch, ShellDispatch{});
    }
    // The sender owns the hook on every path, including a vanished HWND.
    if (!RemoveShellHook(hook)) {
        const DWORD error = GetLastError();
        g_pendingUnhooks.emplace(thread, hook);
        Wh_Log(L"Shell hook removal failed on thread %lu: %lu", thread, error);
    }
    if (delivered) *delivered = completed.result.has_value();
    return completed.result.value_or(0);
}
constexpr PCWSTR kCoreWindow = L"Windows.UI.Core.CoreWindow";

template<class Visit>
void VisitShellClasses(ShellHost host, Visit visit) {
    if (host == ShellHost::Widgets) {
        visit(L"WindowsDashboard");
        return;
    }
    visit(kCoreWindow);
    if (host == ShellHost::Explorer) {
        visit(L"Shell_TrayWnd");
        visit(L"Shell_SecondaryTrayWnd");
        visit(L"XamlExplorerHostIslandWindow");
        visit(L"Shell_InputSwitchTopLevelWindow");
    } else if (host == ShellHost::Flyouts) {
        visit(L"ControlCenterWindow");
    }
}

bool IsShellXamlWindow(HWND window) {
    WCHAR name[96];
    if (!GetClassNameW(window, name, ARRAYSIZE(name))) {
        return false;
    }
    bool match = false;
    VisitShellClasses(g_shellHost, [&](PCWSTR cls) { match |= std::wstring_view(name) == cls; });
    return match;
}

bool VisibleShellWindow(HWND window) {
    DWORD cloaked = 0;
    return IsWindowVisible(window) &&
           (FAILED(DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) || !cloaked);
}

// EnumWindows and EnumThreadWindows can omit packaged CoreWindows, including
// Search and Notification Center. Use the same class lookup for unload, too.
std::unordered_map<DWORD, HWND> ShellWindows(bool visibleOnly) {
    std::unordered_map<DWORD, HWND> windows;
    VisitShellClasses(g_shellHost, [&](PCWSTR cls) {
        HWND window = nullptr;
        // Bound the walk even if windows change Z order during enumeration.
        for (int i = 0; i < 256; ++i) {
            window = FindWindowExW(nullptr, window, cls, nullptr);
            if (!window) break;
            DWORD pid = 0;
            const DWORD thread = GetWindowThreadProcessId(window, &pid);
            if (!thread || pid != GetCurrentProcessId() || (visibleOnly && !VisibleShellWindow(window))) continue;
            const auto [it, inserted] = windows.try_emplace(thread, window);
            if (!inserted && g_shellHost == ShellHost::Explorer && IsKeyboardLayoutWindow(window)) {
                it->second = window;
            }
        }
    });
    return windows;
}

// At most one deferred pass for owners that missed both direct attempts.
// The existing shell worker sleeps until the deadline or the next event.
struct MissedSettings {
    DWORD thread;
    HWND window;
};
std::vector<MissedSettings> g_missedSettings;
ULONGLONG g_settingsDeadline;

DWORD RetryMissedSettings() {
    std::vector<MissedSettings> missed;
    {
        std::lock_guard guard(g_contentMutex);
        if (g_missedSettings.empty()) return INFINITE;
        const auto now = GetTickCount64();
        if (now < g_settingsDeadline) return static_cast<DWORD>(g_settingsDeadline - now);
        missed.swap(g_missedSettings);
    }
    for (auto [thread, window] : missed) {
        if (g_shellXamlStopping) break;
        if (GetWindowThreadProcessId(window, nullptr) == thread && IsShellXamlWindow(window)) {
            RequestShellScan(window, ShellScan::Settings);
        }
    }
    return INFINITE;
}

bool RefreshShellXamlWindows(ShellScan scan) {
    std::vector<MissedSettings> missed;
    for (const auto& [thread, window] : ShellWindows(false)) {
        bool delivered;
        RequestShellScan(window, scan, &delivered);
        // A zero mask is a valid result when clearing the last property.
        // Give only a missed owner a second chance, never rescan all panels.
        if (!delivered && scan == ShellScan::Settings &&
            GetWindowThreadProcessId(window, nullptr) == thread) {
            RequestShellScan(window, scan, &delivered);
            if (!delivered) missed.push_back({thread, window});
        }
    }
    const bool complete = missed.empty();
    if (scan == ShellScan::Settings) {
        std::lock_guard guard(g_contentMutex);
        g_missedSettings = std::move(missed);
        g_settingsDeadline = GetTickCount64() + 1500;
        if (!complete && g_shellContentChanged) SetEvent(g_shellContentChanged.get());
    }
    return complete;
}

// One bounded burst per window. Delayed XAML can arrive after SHOW, but
// an unchanged, open panel must never keep a timer running.
struct PanelDiscovery {
    ULONGLONG due;
    unsigned attempt = 0;

    constexpr bool Retry(ULONGLONG now, bool found, bool composite = false) {
        // The phone, calendar and media panels can arrive after their sibling.
        // Allow one settling pass, even on a partial match, then sleep.
        if (found && composite && attempt < 3) {
            due = now + 900;
            attempt = 3;
            return true;
        }
        constexpr DWORD delays[] = {250, 750};
        if (found || attempt >= ARRAYSIZE(delays)) return false;
        due = now + delays[attempt++];
        return true;
    }
};

using PanelQueue = std::unordered_map<HWND, PanelDiscovery>;
thread_local PanelQueue* g_pendingPanels;

void ScheduleShellScan(PanelQueue& queue, HWND window, ULONGLONG now) {
    auto [it, added] = queue.try_emplace(window, PanelDiscovery{now + 100});
    if (!added && it->second.attempt) {
        it->second = {std::min(it->second.due, now + 100)};
    }
}

void CALLBACK OnShellXamlWindow(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child, DWORD, DWORD) {
    if (!g_pendingPanels || !window || object != OBJID_WINDOW || child != CHILDID_SELF) return;
    if (event == EVENT_OBJECT_DESTROY || event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_CLOAKED) {
        g_pendingPanels->erase(window);
        return;
    }
    if (g_shellHost == ShellHost::Explorer && event == EVENT_OBJECT_CREATE &&
        ClassIs(window, L"Windows.UI.Composition.DesktopWindowContentBridge")) {
        window = GetAncestor(window, GA_ROOT);
    }
    if (!window || !IsShellXamlWindow(window)) return;
    ScheduleShellScan(*g_pendingPanels, window, GetTickCount64());
    WakeShellSymbolWorker();
}

constexpr bool CompositePanel(ShellHost host) {
    return host == ShellHost::Start || host == ShellHost::Search || host == ShellHost::Flyouts;
}

DWORD ScanDuePanels(PanelQueue& queue, HANDLE stop = nullptr) {
    if (queue.empty()) return INFINITE;
    std::unordered_map<DWORD, unsigned> results;
    const auto now = GetTickCount64();
    ULONGLONG next = now + INFINITE;
    for (auto it = queue.begin(); it != queue.end();) {
        const HWND window = it->first;
        auto& pending = it->second;
        if (pending.due <= now) {
            DWORD pid = 0;
            if (stop && WaitForSingleObject(stop, 0) != WAIT_TIMEOUT) return INFINITE;
            const auto thread = GetWindowThreadProcessId(window, &pid);
            if (!thread || pid != GetCurrentProcessId() ||
                !IsShellXamlWindow(window) || !VisibleShellWindow(window)) {
                it = queue.erase(it);
                continue;
            }
            auto [result, inserted] = results.try_emplace(thread);
            if (inserted || g_shellHost == ShellHost::Explorer) {
                if (g_shellHost == ShellHost::Flyouts) WakeShellSymbolWorker();
                result->second = RequestShellScan(window, ShellScan::Discover);
                Wh_Log(L"Panel discovery attempt %u, borders %X", pending.attempt, result->second);
            }
            unsigned expected = g_shellXamlMask.load();
            if (IsKeyboardLayoutWindow(window)) expected &= BorderBit(ShellBorder::KeyboardLayout);
            if (ClassIs(window, L"XamlExplorerHostIslandWindow")) expected &= BorderBit(ShellBorder::TaskView);
            if (!expected || !pending.Retry(now, (result->second & expected) != 0, CompositePanel(g_shellHost))) {
                it = queue.erase(it);
                continue;
            }
        }
        next = std::min(next, pending.due);
        ++it;
    }
    if (queue.empty()) return INFINITE;
    const auto end = GetTickCount64();
    return next > end ? static_cast<DWORD>(next - end) : 0;
}

DWORD WINAPI RunShellXamlWorker(void* parameter) {
    HANDLE stop = static_cast<HANDLE>(parameter);
    const DWORD pid = GetCurrentProcessId();
    PanelQueue queue;
    g_pendingPanels = &queue;
    const auto show = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr,
                                      OnShellXamlWindow, pid, 0, WINEVENT_OUTOFCONTEXT);
    const auto uncloak = SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                                         OnShellXamlWindow, pid, 0, WINEVENT_OUTOFCONTEXT);
    ColorWatch dwm(kDwmKey);
    g_panelAccent = ReadAccent();
    // Subscribe first so a panel opening during initial discovery isn't lost.
    for (const auto& [thread, window] : ShellWindows(false)) {
        const unsigned found = RequestShellScan(window, ShellScan::Discover);
        if (VisibleShellWindow(window)) {
            PanelDiscovery followUp{};
            if (followUp.Retry(GetTickCount64(), found != 0, CompositePanel(g_shellHost))) {
                queue.try_emplace(window, followUp);
            }
        }
    }
    while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT) {
        HANDLE wakeHandles[3] = {stop};
        DWORD wakeCount = 1;
        if (g_shellContentChanged) wakeHandles[wakeCount++] = g_shellContentChanged.get();
        if (dwm.key) wakeHandles[wakeCount++] = dwm.changed.get();
        const DWORD panelTimeout = ScanDuePanels(queue, stop);
        const DWORD timeout = std::min(panelTimeout, RetryMissedSettings());
        const DWORD result = MsgWaitForMultipleObjects(wakeCount, wakeHandles, FALSE, timeout, QS_ALLINPUT);
        if (result > WAIT_OBJECT_0 && result < WAIT_OBJECT_0 + wakeCount) {
            if (wakeHandles[result - WAIT_OBJECT_0] == dwm.changed.get()) {
                dwm.Arm();
                const auto accent = ReadAccent();
                if (g_panelAccent.exchange(accent) != accent && UsesPanelAccent()) {
                    RefreshShellXamlWindows(ShellScan::Discover);
                }
            } else {
                std::unordered_set<DWORD> changed;
                {
                    std::lock_guard guard(g_contentMutex);
                    changed.swap(g_contentThreads);
                }
                for (DWORD thread : changed) {
                    // Only the island owner can have new content. Its host is
                    // a desktop window, unlike the packaged CoreWindow case.
                    EnumThreadWindows(thread, [](HWND window, LPARAM context) -> BOOL {
                        if (IsShellXamlWindow(window) && VisibleShellWindow(window)) {
                            ScheduleShellScan(*reinterpret_cast<PanelQueue*>(context), window, GetTickCount64());
                        }
                        return TRUE;
                    }, reinterpret_cast<LPARAM>(&queue));
                }
            }
        } else if (result != WAIT_OBJECT_0 + wakeCount && result != WAIT_TIMEOUT) {
            break;
        }
        MSG message;
        while (WaitForSingleObject(stop, 0) == WAIT_TIMEOUT &&
               PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    if (show) UnhookWinEvent(show);
    if (uncloak) UnhookWinEvent(uncloak);
    g_pendingPanels = nullptr;
    return 0;
}

void ApplyShellXamlSettings(unsigned mask, PanelStyles const& styles) {
    bool changed;
    {
        std::lock_guard guard(g_shellXamlMutex);
        changed = g_panelStyles != styles;
        g_panelStyles = styles;
    }
    // Once running, the worker is the only publisher of accent updates.
    if (!g_shellXamlWorker.thread) g_panelAccent = ReadAccent();
    const auto previous = g_shellXamlMask.exchange(mask);
    bool pending = false;
    if (g_shellXamlWorker.thread && (previous != mask || changed || !mask)) {
        ++g_panelRevision;
        pending = !RefreshShellXamlWindows(ShellScan::Settings);
    }
    if (!mask && g_shellXamlWorker.thread) {
        std::lock_guard guard(g_shellXamlMutex);
        pending |= !g_shellXamlEdits->empty() || !g_widgetEdits->empty();
    }
    // After the last bounded retry, only a new event can wake a missed owner.
    g_cleanupPending = !mask && pending;
    if (mask || pending) {
        g_shellXamlWorker.Start(RunShellXamlWorker);
    } else {
        g_shellXamlWorker.Stop();
    }
    if (!g_shellSymbolsFinished &&
        (mask & (BorderBit(ShellBorder::Taskbar) | BorderBit(ShellBorder::QuickSettings)))) {
        g_shellSymbolWorker.Start(RunShellSymbolWorker);
    }
    WakeShellSymbolWorker();
}

using Setting = WindhawkUtils::StringSetting;

BorderColor ReadColor(PCWSTR value, PCWSTR key, int app = -1) {
    if (auto color = TryParseColor(value, app >= 0)) return *color;
    if (app >= 0) {
        Wh_Log(L"Invalid border color for apps[%d].%s: %.64s", app, key, value);
    } else {
        Wh_Log(L"Invalid border color for %s: %.64s", key, value);
    }
    return {};
}

WindowStyle ReadWindowStyle(PCWSTR key) {
    auto color = Setting::make(L"borders.%s.color", key);
    auto corners = Setting::make(L"borders.%s.corners", key);
    return {ReadColor(color.get(), key), ParseCorner(corners.get())};
}

std::vector<AppRule> ReadAppRules() {
    std::vector<AppRule> rules;
    for (int i = 0;; ++i) {
        auto process = Setting::make(L"borders.apps[%d].process", i);
        auto active = Setting::make(L"borders.apps[%d].activeWindow", i);
        auto inactive = Setting::make(L"borders.apps[%d].inactiveWindow", i);
        auto dialog = Setting::make(L"borders.apps[%d].dialog", i);
        auto corners = Setting::make(L"borders.apps[%d].corners", i);
        if (!*process.get() && !*active.get() && !*inactive.get() && !*dialog.get() && !*corners.get()) {
            break;
        }
        auto name = Trim(process.get());
        if (name.empty()) continue;
        AppStyle style{ReadColor(active.get(), L"activeWindow", i), ReadColor(inactive.get(), L"inactiveWindow", i),
                       ReadColor(dialog.get(), L"dialog", i), std::nullopt};
        const std::wstring_view preference = corners.get();
        if (!preference.empty() && preference != L"inherit") {
            style.corners = ParseCorner(preference);
        }
        if (style != AppStyle{}) rules.push_back({std::wstring(name), style});
    }
    return rules;
}

void ApplySettings() {
    if (g_windowSettingsChanged) {
        WindowSettings settings{ReadWindowStyle(L"activeWindow"), ReadWindowStyle(L"inactiveWindow"),
                                ReadWindowStyle(L"dialog"), Wh_GetIntSetting(L"titles.disableAccent") != 0};
        auto rules = ReadAppRules();
        const bool enabled = settings.AnyEnabled() || !rules.empty();
        bool changed;
        {
            std::lock_guard guard(g_windowSettingsMutex);
            changed = settings != g_requestedWindowSettings || rules != g_requestedAppRules;
            g_requestedWindowSettings = settings;
            g_requestedAppRules = std::move(rules);
        }
        if (!enabled) {
            g_windowWorker.Stop();
        } else {
            if (changed && g_windowWorker.thread) SetEvent(g_windowSettingsChanged.get());
            g_windowWorker.Start(RunWindowWorker);
        }
    }

    unsigned mask = 0;
    PanelStyles styles{};
    for (const auto& setting : kShellSettings) {
        if (setting.host != g_shellHost) continue;
        auto& style = styles[static_cast<size_t>(setting.border)];
        auto color = Setting::make(L"borders.panels.%s.color", setting.key);
        style.color = ReadColor(color.get(), setting.key);
        if (SupportsPanelRadius(setting.border)) {
            auto radius = Setting::make(L"borders.panels.%s.radius", setting.key);
            style.radius = ParseRadius(radius.get());
            if (style.radius < 0 && !Trim(radius.get()).empty()) {
                Wh_Log(L"Invalid corner radius for %s: %.64s", setting.key, radius.get());
            }
        }
        if (style != PanelStyle{}) mask |= BorderBit(setting.border);
    }
    ApplyShellXamlSettings(mask, styles);
}

}  // namespace

BOOL Wh_ModInit() {
    WCHAR executable[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, executable, ARRAYSIZE(executable));
    if (!length || length == ARRAYSIZE(executable)) {
        return FALSE;
    }
    PCWSTR name = wcsrchr(executable, L'\\');
    if (!name) {
        return FALSE;
    }
    ++name;
    if (_wcsicmp(name, L"explorer.exe") == 0) {
        g_shellHost = ShellHost::Explorer;
        g_windowSettingsChanged.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    } else if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) {
        g_shellHost = ShellHost::Start;
    } else if (_wcsicmp(name, L"SearchHost.exe") == 0 || _wcsicmp(name, L"SearchApp.exe") == 0) {
        g_shellHost = ShellHost::Search;
    } else if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0 || _wcsicmp(name, L"ShellHost.exe") == 0) {
        g_shellHost = ShellHost::Flyouts;
    } else if (_wcsicmp(name, L"WidgetBoard.exe") == 0) {
        g_shellHost = ShellHost::Widgets;
    }
    g_shellContentChanged.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    if (g_shellHost == ShellHost::Explorer || g_shellHost == ShellHost::Flyouts) {
        g_shellSymbolWake.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    }
    if (g_shellHost == ShellHost::Explorer || g_shellHost == ShellHost::Widgets ||
        g_shellHost == ShellHost::Flyouts) {
        auto combase = GetModuleHandleW(L"combase.dll");
        auto factory = combase ? reinterpret_cast<decltype(g_getActivationFactory)>(
                                    GetProcAddress(combase, "RoGetActivationFactory")) : nullptr;
        if ((!factory || !WindhawkUtils::SetFunctionHook(factory, FindShellFactory, &g_getActivationFactory)) &&
            g_shellHost != ShellHost::Flyouts) {
            return FALSE;
        }
    }
    return g_shellHost != ShellHost::Unknown;
}

void Wh_ModAfterInit() {
    ApplySettings();
}

void Wh_ModSettingsChanged() {
    ApplySettings();
}

bool PanelRestored(uint64_t generation) {
    {
        std::lock_guard guard(g_sourcesMutex);
        if (g_focusTokens.contains(generation)) return false;
    }
    std::lock_guard guard(g_shellXamlMutex);
    auto belongs = [generation](auto const& edit) { return edit.thread.generation == generation; };
    return std::none_of(g_shellXamlEdits->begin(), g_shellXamlEdits->end(), belongs) &&
           std::none_of(g_widgetEdits->begin(), g_widgetEdits->end(), belongs);
}

void Wh_ModBeforeUninit() {
    {
        // Close hook registration after any operation already holding the lock.
        std::lock_guard guard(g_factoryMutex);
        g_shellXamlStopping = true;
    }
    g_shellXamlWorker.Stop();
    g_shellSymbolWorker.Stop();
    DrainShellHooks();
    WaitForShellCallbacks();
    {
        std::unique_lock lock(g_shellXamlMutex);
        g_panelIdle.wait(lock, [] { return !g_panelWriters; });
    }
    PruneClosedIslands();
    // Endpoint ownership is independent of the lifetime of the flyout. Wait
    // for the callback bodies above, then cross the UI thread synchronously:
    // this also covers the return from an already unhooked, timed-out scan.
    std::unordered_map<uint64_t, PanelOwner> owners;
    {
        std::lock_guard guard(g_ownerMutex);
        owners.swap(g_panelOwners);
    }
    for (auto& [generation, owner] : owners) {
        if (!owner.endpoint) continue;
        do {
            if (WaitForSingleObject(owner.handle.get(), 0) == WAIT_OBJECT_0) break;
            bool delivered = false;
            HWND target = owner.endpoint;
            if (GetPropW(target, L"Windhawk.WBS.Owner") != owner.cookie) {
                if (PanelRestored(generation)) break;
                auto windows = ShellWindows(false);
                target = windows.contains(owner.id) ? windows.at(owner.id) : nullptr;
            }
            if (target && GetWindowThreadProcessId(target, nullptr) == owner.id) {
                RequestShellScan(target, ShellScan::Shutdown, &delivered);
            }
            DrainShellHooks();
            WaitForShellCallbacks();
            if (delivered && PanelRestored(generation)) {
                if (GetPropW(owner.endpoint, L"Windhawk.WBS.Owner") == owner.cookie) {
                    RemovePropW(owner.endpoint, L"Windhawk.WBS.Owner");
                    SendMessageW(owner.endpoint, WM_CLOSE, 0, 0);
                }
                break;
            }
            // Retry only this owner if installing the hook or revoking focus failed.
        } while (WaitForSingleObject(owner.handle.get(), 100) == WAIT_TIMEOUT);
    }
    {
        std::unique_lock lock(g_callbackMutex);
        g_callbacksIdle.wait(lock, [] { return !g_focusDelegates && !g_shellCallbacks; });
    }
    g_windowWorker.Stop();
    g_windowSettingsChanged.close();
}

void Wh_ModUninit() {
    // All surviving owners released their XAML values on their UI threads.
    std::lock_guard guard(g_shellXamlMutex);
    g_shellXamlEdits.reset();
    g_widgetEdits.reset();
}
