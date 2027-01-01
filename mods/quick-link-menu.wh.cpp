// ==WindhawkMod==
// @id              quick-link-menu
// @name            Quick Link Menu
// @description     Customize the Win+X menu and add more commands (right-click the Start button)
// @description:ru-RU Кастомизация и расширение возможностей меню Win+X (правый клик по кнопке «Пуск»)
// @description:es-ES Personaliza el menú Win+X y añade más comandos (clic derecho en el botón Inicio)
// @description:de-DE Das Win+X-Menü anpassen und um weitere Befehle ergänzen (Rechtsklick auf die Startschaltfläche)
// @description:pt-BR Personalize o menu Win+X e adicione mais comandos (clique com o botão direito no botão Iniciar)
// @description:zh-CN 自定义 Win+X 菜单并添加更多命令（右键单击“开始”按钮）
// @version         2.6.11
// @author          CTravkin
// @github          https://github.com/CTravkin
// @homepage        https://ctravkin.ru
// @donateUrl       https://hipolink.net/ctravkin
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lcomctl32 -lruntimeobject -lole32 -loleaut32 -lshell32 -lshlwapi -ladvapi32 -liphlpapi -luuid -ldwrite -lversion -lwindowscodecs -ld2d1
// ==/WindhawkMod==
// Build: 92

// ==WindhawkModReadme==
/*
# Quick Link Menu

**English** · [Русский](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/Quick_Link_Menu/README.ru.md)

Quick Link Menu lets you add commands, submenus, icons, and quick launch keys
to the native Windows 11 menu. Press **Win+X** or right-click Start to open it.

## Features

![Windows 11 Win+X and four Quick Link Menu configurations, including the Development, Projects and Windhawk submenus](https://raw.githubusercontent.com/CTravkin/DSN_Windhawk_Mods/d27a5e00773facd816fe6f4fdf230e6aef37e025/Quick_Link_Menu/Assets/Previews/Comparison.png)

### Menu sections

- **Settings** — Windows pages such as Display, Sound, VPN, and Windows Update.
- **Control Panel** — Device Manager, Network Connections, Power Options, and more.
- **Administration** — Services, Event Viewer, Registry Editor, and Terminal.
- **Basic commands** — Run, Task Manager, File Explorer, Search, Desktop, and power actions.

File Explorer opens its configured start page. Search, Desktop, and the Documents
and Pictures shortcuts under File Explorer are hidden by default.

### General settings

- **Open submenus** on hover (default), after a delay, on arrow hover, or on arrow click.
- **Quick launch keys** are off by default. **Visible only** covers open menus.
  **All commands** also opens closed submenus and focuses the match.
- **Run as administrator** is on by default. Hold **Shift** with a click,
  **Enter**, or a quick launch key.
- **Hide administrator commands** filters out built-in admin commands when
  credentials are required or elevation is blocked. Commands that only need
  UAC consent stay visible.
- **Command indication** shows a hand cursor over clickable commands.

If elevation is unavailable, commands run normally. Canceling UAC stops the launch.

### Start button

- **Open Win+X with a left click** swaps the mouse buttons on Start. Right-click
  to open the Start menu. **Win** and **Win+X** keep their usual actions.
- **Start button icon** offers **Default**, **Cutouts**, and **Rotation**.
  Both custom shapes use the Windows colors and animation.

Both changes are optional and independent. Unsupported taskbar layouts keep
the original icon.

### Special settings

- **Terminal as administrator** swaps the two commands, names, and keys without
  moving the submenu. Terminal (Admin) is hidden by default. **Shift** still works.
- **Power action** — **one click shuts down Windows by default**. Choose **None**
  to open the submenu instead. Shut down and Restart switches include update variants.

### Customize commands

Select a command by its original path to rename it or change its icon.
Built-in labels follow the Windows display language.

- The first single `&` before a letter or digit sets the key. Use `&Tasks` for **T**
  or `&&` for a literal `&`.
- Without a marker, built-in commands keep their original shortcut, if any.

### Additional commands

- **Path** is enough to add a program, script, shortcut, folder, document, URL,
  or protocol. Spaces and environment variables are supported.
- **Arguments** and **Working directory** are separate. Elevated `cmd.exe` may
  start in `%SystemRoot%\System32` instead of the specified folder.
- **Display name** comes from Windows, the app, File Explorer, or the web host.
  Fallbacks are the identifier, then the file name.
- **Identifier** links a command to placement rules. For a submenu without an
  action, set an identifier, leave the path blank, and add children.

Unplaced commands appear below a separator at the bottom in list order.
Unavailable custom commands stay in the menu.

### Placement

Choose a command, its **Position**, and a **Related item**.

- **Before item** or **After item** places the command at the same level as the related item.
- **Start of submenu** or **End of submenu** places it before or after the
  existing children, creating the submenu if needed.
- **Default** keeps the current position.
- **Separator** adds a line before the command only if one is missing.

A command moves with its submenu. Each group follows rule order. If rules
conflict, the latest valid rule takes precedence. There is no fixed depth limit,
but submenus may overlap near the screen edge. The lists exclude the power menu
and its actions.

#### Example — add Notepad to the File Explorer submenu

1. In **Additional commands**, enter `notepad` as the identifier, `notepad.exe`
   as the path, and `&Notepad` as the display name.
2. In **Placement**, enter `notepad` under **Additional command**. Choose
   **End of submenu** and select **File Explorer** as the related item.

Remove the rule to return Notepad to the bottom group. Remove the command
to take it off the menu.

### Icons

| Icon field | Result |
| --- | --- |
| Empty | Built-in icon or `auto` for additional commands |
| `auto` | Icon based on command type |
| `explorer` | File Explorer icon for the target |
| `none` | No icon |
| `Folder` or `E8B7` | Supported Segoe Fluent Icons name or hex code |
| `C:\Icons\Folder.png` | PNG or ICO file |
| `shell32.dll,3` | Icon from a DLL or EXE, with an optional index |

Separate light and dark theme icons with `|`, as in `Folder | explorer`
or `C:\Icons\Light.png | C:\Icons\Dark.png`.

In `auto` mode, recognized Windows commands and Settings pages use their own
icons. Other icons depend on the command type.

- Programs, installers, consoles, and scripts.
- Submenus, folders, drives, and `.lnk` shortcuts.
- Web links, `.url` shortcuts, and other protocols.
- Windows Settings, MMC snap-ins, and Control Panel items.
- Documents, archives, images, audio, video, and other files.

While an icon source is unavailable, the automatic icon is used. Reopen the menu
after the icon loads. Network icon files and Explorer icons for network paths
use automatic icons. A local icon file still works for a network command.

### Rules and limits

- Each list accepts up to 64 consecutive blank rows. A longer gap ends the list.
- Disabling a section preserves its settings. Later rules override earlier values
  for the same property. Blank names and **Default** positions preserve earlier assignments.
- Identifiers override built-in selections on either side of a rule.
  Rules with unknown identifiers are skipped.
- Matching ignores case and surrounding spaces. Only the first entry keeps
  a duplicate identifier. Later entries still work. Windhawk logs a warning.
- Disabled parents hide their children but can open paths to explicitly moved
  commands without running their own actions.
- Windows edition, components, hardware, and policies affect built-in commands.
  Available children remain if a parent action is unavailable. Empty menus
  fall back to standard Win+X.

## Platforms

Requires Windows 11 x64 or ARM64.
Settings are available in English, Russian, Spanish, German, Brazilian Portuguese,
and Simplified Chinese.

Win+X was tested on x64. ARM64 checks cover native builds and automated
command availability tests in GitHub Actions.

### Compatibility

Quick Link Menu requires the native Win+X menu. Mods that replace it are incompatible,
including [Windows 10 Win+X restorer on Win11 24H2](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-10-winx-restorer.wh.cpp).

## Usage

Open **Windhawk → Quick Link Menu → Settings**. Section switches appear below
their descriptions. Command switches follow menu order.

- **Click the label** or press **Enter** to run a command or open a submenu with no action.
- **Click the arrow** or press **→** to open the submenu.
- A **quick launch key** runs a visible command or opens a submenu with no
  main action. If several commands share a key, press it again to cycle
  through them and **Enter** to run the selected command.

## Links

- [Quick Link Menu on GitHub](https://github.com/CTravkin/DSN_Windhawk_Mods/tree/main/Quick_Link_Menu)
- [DSN Windhawk Mods](https://github.com/CTravkin/DSN_Windhawk_Mods/blob/main/README.md)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- general:
  - submenuHover: immediate
    $name: "Open submenus"
    $name:ru-RU: "Раскрытие подменю"
    $name:es-ES: "Apertura de submenús"
    $name:de-DE: "Untermenüs öffnen"
    $name:pt-BR: "Abrir submenus"
    $name:zh-CN: "打开子菜单"
    $description: "Controls how to open additional commands from the main menu"
    $description:ru-RU: "Определяет, как открывается список дополнительных команд из основного меню"
    $description:es-ES: "Determina cómo se abre la lista de comandos adicionales desde el menú principal"
    $description:de-DE: "Legt fest, wie sich die Liste zusätzlicher Befehle aus dem Hauptmenü öffnen lässt"
    $description:pt-BR: "Define como a lista de comandos adicionais é aberta a partir do menu principal"
    $description:zh-CN: "设置如何从主菜单打开附加命令列表"
    $options:
      - immediate: "Immediately"
      - delayed: "With a delay"
      - arrow: "On arrow hover"
      - click: "On arrow click"
    $options:ru-RU:
      - immediate: "Сразу"
      - delayed: "С задержкой"
      - arrow: "При наведении на стрелку"
      - click: "При нажатии на стрелку"
    $options:es-ES:
      - immediate: "Inmediatamente"
      - delayed: "Con retardo"
      - arrow: "Al pasar el puntero sobre la flecha"
      - click: "Al hacer clic en la flecha"
    $options:de-DE:
      - immediate: "Sofort"
      - delayed: "Mit Verzögerung"
      - arrow: "Beim Darüberfahren über den Pfeil"
      - click: "Beim Klicken auf den Pfeil"
    $options:pt-BR:
      - immediate: "Imediatamente"
      - delayed: "Com atraso"
      - arrow: "Ao passar o ponteiro sobre a seta"
      - click: "Ao clicar na seta"
    $options:zh-CN:
      - immediate: "立即打开"
      - delayed: "延迟打开"
      - arrow: "悬停在箭头上时打开"
      - click: "单击箭头时打开"
  - quickLaunchKeys: none
    $name: "Quick launch keys"
    $name:ru-RU: "Клавиши быстрого запуска"
    $name:es-ES: "Teclas de acceso"
    $name:de-DE: "Zugriffstasten"
    $name:pt-BR: "Teclas de acesso"
    $name:zh-CN: "菜单访问键"
    $description: "Use the underlined letters from the standard Win+X menu to run commands, focus items, or open submenus"
    $description:ru-RU: "Подчеркнутые буквы из штатного меню Win+X позволяют запускать команды, выделять пункты или открывать подменю"
    $description:es-ES: "Las letras subrayadas del menú Win+X estándar permiten ejecutar comandos, poner el foco en elementos o abrir submenús"
    $description:de-DE: "Mit den unterstrichenen Buchstaben aus dem Win+X-Standardmenü lassen sich Befehle ausführen, Einträge fokussieren oder Untermenüs öffnen"
    $description:pt-BR: "As letras sublinhadas do menu Win+X padrão permitem executar comandos, colocar o foco em itens ou abrir submenus"
    $description:zh-CN: "使用标准 Win+X 菜单中带下划线的字母可运行命令、将焦点移到菜单项或打开子菜单"
    $options:
      - none: "None"
      - visible: "Visible only"
      - all: "All commands"
    $options:ru-RU:
      - none: "Нет"
      - visible: "Только видимые"
      - all: "Все команды"
    $options:es-ES:
      - none: "Ninguna"
      - visible: "Solo elementos visibles"
      - all: "Todos los comandos"
    $options:de-DE:
      - none: "Keine"
      - visible: "Nur sichtbare Einträge"
      - all: "Alle Befehle"
    $options:pt-BR:
      - none: "Nenhuma"
      - visible: "Somente itens visíveis"
      - all: "Todos os comandos"
    $options:zh-CN:
      - none: "无"
      - visible: "仅可见项"
      - all: "所有命令"
  - shiftAsAdmin: true
    $name: "Run as administrator"
    $name:ru-RU: "Запуск от имени администратора"
    $name:es-ES: "Ejecutar como administrador"
    $name:de-DE: "Als Administrator ausführen"
    $name:pt-BR: "Executar como administrador"
    $name:zh-CN: "以管理员身份运行"
    $description: "Hold Shift to run a command as administrator"
    $description:ru-RU: "При удержании Shift команда запускается с правами администратора"
    $description:es-ES: "Al mantener pulsada Mayús, el comando se ejecuta con derechos de administrador"
    $description:de-DE: "Bei gedrückter Umschalttaste wird der Befehl mit Administratorrechten ausgeführt"
    $description:pt-BR: "Com Shift pressionado, o comando é executado como administrador"
    $description:zh-CN: "按住 Shift 时以管理员身份运行命令"
  - hideAdminCommands: false
    $name: "Hide administrator commands"
    $name:ru-RU: "Скрытие команд администратора"
    $name:es-ES: "Ocultar comandos de administrador"
    $name:de-DE: "Administratorbefehle ausblenden"
    $name:pt-BR: "Ocultar comandos de administrador"
    $name:zh-CN: "隐藏管理员命令"
    $description: "A command is hidden if the current user lacks permission to run it or if elevation is blocked"
    $description:ru-RU: "Если выполнение команды запрещено текущему пользователю или повышение прав запрещено, она скрывается"
    $description:es-ES: "Se oculta el comando si el usuario actual no tiene permiso para ejecutarlo o si se bloquea la elevación de privilegios"
    $description:de-DE: "Ein Befehl wird ausgeblendet, wenn dem aktuellen Benutzer die Berechtigung zur Ausführung fehlt oder die Rechteerhöhung gesperrt ist"
    $description:pt-BR: "O comando é ocultado se o usuário atual não tiver permissão para executá-lo ou se a elevação de privilégios estiver bloqueada"
    $description:zh-CN: "如果当前用户无权执行某条命令，或系统禁止提升权限，该命令将被隐藏"
  - showHandCursor: true
    $name: "Command indication"
    $name:ru-RU: "Индикация активных команд"
    $name:es-ES: "Indicación de comandos activos"
    $name:de-DE: "Aktive Befehle kennzeichnen"
    $name:pt-BR: "Indicação de comandos ativos"
    $name:zh-CN: "指示可执行命令"
    $description: "The pointer becomes a hand over an area where clicking runs a command"
    $description:ru-RU: "При наведении на область, нажатие в которой выполняет команду, указатель принимает форму руки"
    $description:es-ES: "El puntero toma la forma de una mano al pasar por un área donde un clic ejecuta un comando"
    $description:de-DE: "Der Mauszeiger wird zur Hand, sobald er sich über einem Bereich befindet, in dem ein Klick einen Befehl ausführt"
    $description:pt-BR: "O ponteiro assume a forma de uma mão ao passar sobre uma área em que um clique executa um comando"
    $description:zh-CN: "将指针移到单击即可执行命令的区域时，指针会变成手形"
  $name: "General settings"
  $name:ru-RU: "Общие настройки"
  $name:es-ES: "Configuración general"
  $name:de-DE: "Allgemeine Einstellungen"
  $name:pt-BR: "Configurações gerais"
  $name:zh-CN: "常规设置"
  $description: "Global settings for the menu and its commands"
  $description:ru-RU: "Глобальные параметры меню и команд"
  $description:es-ES: "Opciones globales del menú y sus comandos"
  $description:de-DE: "Globale Einstellungen für das Menü und seine Befehle"
  $description:pt-BR: "Configurações globais do menu e de seus comandos"
  $description:zh-CN: "菜单及其命令的全局设置"
- startButton:
  - leftClick: false
    $name: "Open Win+X with a left click"
    $name:ru-RU: "Меню Win+X по левому клику"
    $name:es-ES: "Abrir Win+X con un clic izquierdo"
    $name:de-DE: "Win+X mit Linksklick öffnen"
    $name:pt-BR: "Abrir Win+X com um clique esquerdo"
    $name:zh-CN: "左键单击打开 Win+X 菜单"
    $description: "Open the Quick Link menu with the left mouse button and the Start menu with the right mouse button"
    $description:ru-RU: "Открытие меню быстрых ссылок нажатием левой кнопки мыши, а меню «Пуск» — правой"
    $description:es-ES: "El botón izquierdo abre el menú de vínculos rápidos y el derecho, el menú Inicio"
    $description:de-DE: "Die linke Maustaste öffnet das Schnellzugriffsmenü, die rechte das Startmenü"
    $description:pt-BR: "O botão esquerdo abre o menu de links rápidos e o direito abre o menu Iniciar"
    $description:zh-CN: "单击鼠标左键打开快速链接菜单，单击右键打开“开始”菜单"
  - icon: default
    $name: "Start button icon"
    $name:ru-RU: "Значок кнопки «Пуск»"
    $name:es-ES: "Icono del botón Inicio"
    $name:de-DE: "Symbol der Startschaltfläche"
    $name:pt-BR: "Ícone do botão Iniciar"
    $name:zh-CN: "“开始”按钮图标"
    $description: "Style the Windows logo to resemble the letter X"
    $description:ru-RU: "Стилизация логотипа Windows под букву X"
    $description:es-ES: "Dar al logotipo de Windows la forma de la letra X"
    $description:de-DE: "Das Windows-Logo in Form des Buchstabens X gestalten"
    $description:pt-BR: "Estilizar o logotipo do Windows no formato da letra X"
    $description:zh-CN: "将 Windows 徽标设计为字母 X 的形状"
    $options:
      - default: "Default"
      - cutouts: "Cutouts"
      - rotation: "Rotation"
    $options:ru-RU:
      - default: "По умолчанию"
      - cutouts: "Вырезы"
      - rotation: "Поворот"
    $options:es-ES:
      - default: "Predeterminado"
      - cutouts: "Recortes"
      - rotation: "Rotación"
    $options:de-DE:
      - default: "Standard"
      - cutouts: "Aussparungen"
      - rotation: "Drehung"
    $options:pt-BR:
      - default: "Padrão"
      - cutouts: "Recortes"
      - rotation: "Rotação"
    $options:zh-CN:
      - default: "默认"
      - cutouts: "切角"
      - rotation: "旋转"
  $name: "Start button"
  $name:ru-RU: "Кнопка «Пуск»"
  $name:es-ES: "Botón Inicio"
  $name:de-DE: "Startschaltfläche"
  $name:pt-BR: "Botão Iniciar"
  $name:zh-CN: "“开始”按钮"
  $description: "Mouse button actions and taskbar icon appearance"
  $description:ru-RU: "Действия кнопок мыши и внешний вид значка на панели задач"
  $description:es-ES: "Acciones de los botones del ratón y aspecto del icono de la barra de tareas"
  $description:de-DE: "Maustastenaktionen und Aussehen des Symbols auf der Taskleiste"
  $description:pt-BR: "Ações dos botões do mouse e aparência do ícone na barra de tarefas"
  $description:zh-CN: "鼠标按键操作和任务栏图标外观"
- commandOptions:
  - terminalAsAdmin: false
    $name: "Terminal as administrator"
    $name:ru-RU: "Терминал от имени администратора"
    $name:es-ES: "Terminal como administrador"
    $name:de-DE: "Terminal als Administrator"
    $name:pt-BR: "Terminal como administrador"
    $name:zh-CN: "以管理员身份运行终端"
    $description: "Swap the positions of Terminal and Terminal (Administrator)"
    $description:ru-RU: "Изменение взаимного расположения команд «Терминал» и «Терминал (Администратор)»"
    $description:es-ES: "Intercambia las posiciones de Terminal y Terminal (administrador)"
    $description:de-DE: "Vertauscht die Positionen von Terminal und Terminal (Administrator)"
    $description:pt-BR: "Troca as posições de Terminal e Terminal (administrador)"
    $description:zh-CN: "交换终端和终端（管理员）的位置"
  - primaryPowerAction: shutdown
    $name: "Power action"
    $name:ru-RU: "Завершение работы"
    $name:es-ES: "Acción de apagado"
    $name:de-DE: "Aktion beim Herunterfahren"
    $name:pt-BR: "Ação de energia"
    $name:zh-CN: "电源操作"
    $description: "Clicking the power menu item runs the selected action"
    $description:ru-RU: "Нажатие на список способов завершения работы выполняет выбранное действие"
    $description:es-ES: "Al hacer clic en la opción de apagado del menú, se ejecuta la acción seleccionada"
    $description:de-DE: "Ein Klick auf den Eintrag für Energieoptionen führt die ausgewählte Aktion aus"
    $description:pt-BR: "Um clique no item de energia do menu executa a ação selecionada"
    $description:zh-CN: "单击电源菜单项即可执行所选操作"
    $options:
      - none: "None"
      - lock: "Lock"
      - signOut: "Sign out"
      - sleep: "Sleep"
      - hibernate: "Hibernate"
      - shutdown: "Shut down"
      - restart: "Restart"
    $options:ru-RU:
      - none: "Нет"
      - lock: "Заблокировать"
      - signOut: "Выход"
      - sleep: "Спящий режим"
      - hibernate: "Гибернация"
      - shutdown: "Завершение работы"
      - restart: "Перезагрузка"
    $options:es-ES:
      - none: "Ninguna"
      - lock: "Bloquear"
      - signOut: "Cerrar sesión"
      - sleep: "Suspender"
      - hibernate: "Hibernar"
      - shutdown: "Apagar"
      - restart: "Reiniciar"
    $options:de-DE:
      - none: "Keine"
      - lock: "Sperren"
      - signOut: "Abmelden"
      - sleep: "Energie sparen"
      - hibernate: "Ruhezustand"
      - shutdown: "Herunterfahren"
      - restart: "Neu starten"
    $options:pt-BR:
      - none: "Nenhuma"
      - lock: "Bloquear"
      - signOut: "Sair"
      - sleep: "Suspender"
      - hibernate: "Hibernar"
      - shutdown: "Desligar"
      - restart: "Reiniciar"
    $options:zh-CN:
      - none: "无"
      - lock: "锁定"
      - signOut: "注销"
      - sleep: "睡眠"
      - hibernate: "休眠"
      - shutdown: "关机"
      - restart: "重启"
  $name: "Special settings"
  $name:ru-RU: "Особые настройки"
  $name:es-ES: "Ajustes especiales"
  $name:de-DE: "Spezielle Einstellungen"
  $name:pt-BR: "Configurações especiais"
  $name:zh-CN: "特殊设置"
  $description: "Additional settings for individual commands"
  $description:ru-RU: "Дополнительные параметры конкретных команд"
  $description:es-ES: "Opciones adicionales para comandos específicos"
  $description:de-DE: "Zusätzliche Einstellungen für einzelne Befehle"
  $description:pt-BR: "Configurações adicionais para comandos específicos"
  $description:zh-CN: "特定命令的附加设置"
- windowsSettingsEnabled: true
  $name: "Settings"
  $name:ru-RU: "Параметры"
  $name:es-ES: "Configuración"
  $name:de-DE: "Einstellungen"
  $name:pt-BR: "Configurações"
  $name:zh-CN: "设置"
  $description: "Windows Settings categories and pages"
  $description:ru-RU: "Разделы и страницы стандартного приложения «Параметры»"
  $description:es-ES: "Categorías y páginas de Configuración de Windows"
  $description:de-DE: "Kategorien und Seiten der Windows-Einstellungen"
  $description:pt-BR: "Categorias e páginas das Configurações do Windows"
  $description:zh-CN: "Windows 设置的类别和页面"
- windowsSettings:
  - systemVisible: true
    $name: "System"
    $name:ru-RU: "Система"
    $name:es-ES: "Sistema"
    $name:de-DE: "System"
    $name:pt-BR: "Sistema"
    $name:zh-CN: "系统"
  - system:
    - display: true
      $name: "Display"
      $name:ru-RU: "Дисплей"
      $name:es-ES: "Pantalla"
      $name:de-DE: "Bildschirm"
      $name:pt-BR: "Tela"
      $name:zh-CN: "屏幕"
    - sound: true
      $name: "Sound"
      $name:ru-RU: "Звук"
      $name:es-ES: "Sonido"
      $name:de-DE: "Sound"
      $name:pt-BR: "Som"
      $name:zh-CN: "声音"
    - power: false
      $name: "Power"
      $name:ru-RU: "Питание"
      $name:es-ES: "Inicio/Apagado"
      $name:de-DE: "Leistung"
      $name:pt-BR: "Desligar"
      $name:zh-CN: "电源"
    - storage: true
      $name: "Storage"
      $name:ru-RU: "Память"
      $name:es-ES: "Almacenamiento"
      $name:de-DE: "Speicher"
      $name:pt-BR: "Armazenamento"
      $name:zh-CN: "存储"
    - advanced: false
      $name: "Advanced"
      $name:ru-RU: "Дополнительно"
      $name:es-ES: "Avanzado"
      $name:de-DE: "Erweitert"
      $name:pt-BR: "Avançado"
      $name:zh-CN: "高级"
    - about: true
      $name: "About"
      $name:ru-RU: "О системе"
      $name:es-ES: "Información"
      $name:de-DE: "Info"
      $name:pt-BR: "Sobre"
      $name:zh-CN: "系统信息"
    $name: " "
  - devicesVisible: true
    $name: "Bluetooth & devices"
    $name:ru-RU: "Bluetooth и устройства"
    $name:es-ES: "Bluetooth y dispositivos"
    $name:de-DE: "Bluetooth und Geräte"
    $name:pt-BR: "Bluetooth e dispositivos"
    $name:zh-CN: "蓝牙和其他设备"
  - devices:
    - devices: true
      $name: "Devices"
      $name:ru-RU: "Устройства"
      $name:es-ES: "Dispositivos"
      $name:de-DE: "Geräte"
      $name:pt-BR: "Dispositivos"
      $name:zh-CN: "设备"
    - printers: false
      $name: "Printers & scanners"
      $name:ru-RU: "Принтеры и сканеры"
      $name:es-ES: "Impresoras y escáneres"
      $name:de-DE: "Drucker und Scanner"
      $name:pt-BR: "Impressoras e scanners"
      $name:zh-CN: "打印机和扫描仪"
    - cameras: false
      $name: "Cameras"
      $name:ru-RU: "Камеры"
      $name:es-ES: "Cámaras"
      $name:de-DE: "Kameras"
      $name:pt-BR: "Câmeras"
      $name:zh-CN: "摄像头"
    - mouse: false
      $name: "Mouse"
      $name:ru-RU: "Мышь"
      $name:es-ES: "Mouse"
      $name:de-DE: "Maus"
      $name:pt-BR: "Mouse"
      $name:zh-CN: "鼠标"
    - keyboard: false
      $name: "Keyboard"
      $name:ru-RU: "Клавиатура"
      $name:es-ES: "Teclado"
      $name:de-DE: "Tastatur"
      $name:pt-BR: "Teclado"
      $name:zh-CN: "键盘"
    $name: " "
  - networkVisible: true
    $name: "Network & internet"
    $name:ru-RU: "Сеть и Интернет"
    $name:es-ES: "Red e Internet"
    $name:de-DE: "Netzwerk und Internet"
    $name:pt-BR: "Rede e Internet"
    $name:zh-CN: "网络和 Internet"
  - network:
    - ethernet: true
      $name: "Ethernet"
      $name:ru-RU: "Ethernet"
      $name:es-ES: "Ethernet"
      $name:de-DE: "Ethernet"
      $name:pt-BR: "Ethernet"
      $name:zh-CN: "以太网"
    - wifi: true
      $name: "Wi-Fi"
      $name:ru-RU: "Wi-Fi"
      $name:es-ES: "Wi-Fi"
      $name:de-DE: "WLAN"
      $name:pt-BR: "Wi-Fi"
      $name:zh-CN: "WLAN"
    - hotspot: true
      $name: "Mobile hotspot"
      $name:ru-RU: "Мобильный хот-спот"
      $name:es-ES: "Zona con cobertura inalámbrica móvil"
      $name:de-DE: "Mobiler Hotspot"
      $name:pt-BR: "Hotspot móvel"
      $name:zh-CN: "移动热点"
    - vpn: false
      $name: "VPN"
      $name:ru-RU: "VPN"
      $name:es-ES: "VPN"
      $name:de-DE: "VPN"
      $name:pt-BR: "VPN"
      $name:zh-CN: "VPN"
    - proxy: true
      $name: "Proxy"
      $name:ru-RU: "Прокси-сервер"
      $name:es-ES: "Proxy"
      $name:de-DE: "Proxy"
      $name:pt-BR: "Proxy"
      $name:zh-CN: "代理"
    - advancedNetwork: false
      $name: "Advanced network settings"
      $name:ru-RU: "Дополнительные сетевые параметры"
      $name:es-ES: "Configuración de red avanzada"
      $name:de-DE: "Erweiterte Netzwerkeinstellungen"
      $name:pt-BR: "Configurações avançadas de rede"
      $name:zh-CN: "高级网络设置"
    $name: " "
  - personalizationVisible: false
    $name: "Personalization"
    $name:ru-RU: "Персонализация"
    $name:es-ES: "Personalización"
    $name:de-DE: "Personalisierung"
    $name:pt-BR: "Personalização"
    $name:zh-CN: "个性化"
  - personalization:
    - background: true
      $name: "Background"
      $name:ru-RU: "Фон"
      $name:es-ES: "Fondo"
      $name:de-DE: "Hintergrund"
      $name:pt-BR: "Tela de fundo"
      $name:zh-CN: "背景"
    - colors: true
      $name: "Colors"
      $name:ru-RU: "Цвета"
      $name:es-ES: "Colores"
      $name:de-DE: "Farben"
      $name:pt-BR: "Cores"
      $name:zh-CN: "颜色"
    - themes: false
      $name: "Themes"
      $name:ru-RU: "Темы"
      $name:es-ES: "Temas"
      $name:de-DE: "Designs"
      $name:pt-BR: "Temas"
      $name:zh-CN: "主题"
    - lockScreen: true
      $name: "Lock screen"
      $name:ru-RU: "Экран блокировки"
      $name:es-ES: "Pantalla de bloqueo"
      $name:de-DE: "Sperrbildschirm"
      $name:pt-BR: "Tela de bloqueio"
      $name:zh-CN: "锁屏界面"
    - start: true
      $name: "Start"
      $name:ru-RU: "Пуск"
      $name:es-ES: "Inicio"
      $name:de-DE: "Start"
      $name:pt-BR: "Iniciar"
      $name:zh-CN: "开始"
    - taskbar: true
      $name: "Taskbar"
      $name:ru-RU: "Панель задач"
      $name:es-ES: "Barra de tareas"
      $name:de-DE: "Taskleiste"
      $name:pt-BR: "Barra de Tarefas"
      $name:zh-CN: "任务栏"
    $name: " "
  - appsVisible: true
    $name: "Apps"
    $name:ru-RU: "Приложения"
    $name:es-ES: "Aplicaciones"
    $name:de-DE: "Apps"
    $name:pt-BR: "Aplicativos"
    $name:zh-CN: "应用"
  - apps:
    - installed: true
      $name: "Installed apps"
      $name:ru-RU: "Установленные приложения"
      $name:es-ES: "Aplicaciones instaladas"
      $name:de-DE: "Installierte Apps"
      $name:pt-BR: "Aplicativos instalados"
      $name:zh-CN: "安装的应用"
    - defaults: true
      $name: "Default apps"
      $name:ru-RU: "Приложения по умолчанию"
      $name:es-ES: "Aplicaciones predeterminadas"
      $name:de-DE: "Standard-Apps"
      $name:pt-BR: "Aplicativos padrão"
      $name:zh-CN: "默认应用"
    - startup: true
      $name: "Startup"
      $name:ru-RU: "Автозагрузка"
      $name:es-ES: "Inicio"
      $name:de-DE: "Autostart"
      $name:pt-BR: "Inicialização"
      $name:zh-CN: "启动"
    $name: " "
  - accountsVisible: false
    $name: "Accounts"
    $name:ru-RU: "Учетные записи"
    $name:es-ES: "Cuentas"
    $name:de-DE: "Konten"
    $name:pt-BR: "Contas"
    $name:zh-CN: "帐户"
  - accounts:
    - signIn: true
      $name: "Sign-in options"
      $name:ru-RU: "Варианты входа"
      $name:es-ES: "Opciones de inicio de sesión"
      $name:de-DE: "Anmeldeoptionen"
      $name:pt-BR: "Opções de entrada"
      $name:zh-CN: "登录选项"
    - backup: false
      $name: "Windows Backup"
      $name:ru-RU: "Архивация Windows"
      $name:es-ES: "Copias de seguridad de Windows"
      $name:de-DE: "Windows-Sicherung"
      $name:pt-BR: "Backup do Windows"
      $name:zh-CN: "Windows 备份"
    - passkeys: true
      $name: "Passkeys"
      $name:ru-RU: "Ключи доступа"
      $name:es-ES: "Claves de acceso"
      $name:de-DE: "Hauptschlüssel"
      $name:pt-BR: "Chaves de acesso"
      $name:zh-CN: "通行密钥"
    $name: " "
  - timeLanguageVisible: false
    $name: "Time & language"
    $name:ru-RU: "Время и язык"
    $name:es-ES: "Hora e idioma"
    $name:de-DE: "Zeit und Sprache"
    $name:pt-BR: "Hora e idioma"
    $name:zh-CN: "时间和语言"
  - timeLanguage:
    - dateTime: true
      $name: "Date & time"
      $name:ru-RU: "Дата и время"
      $name:es-ES: "Fecha y hora"
      $name:de-DE: "Datum und Zeit"
      $name:pt-BR: "Data e hora"
      $name:zh-CN: "日期和时间"
    - language: true
      $name: "Language & region"
      $name:ru-RU: "Язык и регион"
      $name:es-ES: "Idioma y región"
      $name:de-DE: "Sprache und Region"
      $name:pt-BR: "Idioma e região"
      $name:zh-CN: "语言和区域"
    - typing: false
      $name: "Typing"
      $name:ru-RU: "Ввод"
      $name:es-ES: "Escritura"
      $name:de-DE: "Eingabe"
      $name:pt-BR: "Digitação"
      $name:zh-CN: "输入"
    $name: " "
  - gaming: false
    $name: "Gaming"
    $name:ru-RU: "Игры"
    $name:es-ES: "Juegos"
    $name:de-DE: "Spielen"
    $name:pt-BR: "Jogos"
    $name:zh-CN: "游戏"
  - accessibility: true
    $name: "Accessibility"
    $name:ru-RU: "Специальные возможности"
    $name:es-ES: "Accesibilidad"
    $name:de-DE: "Barrierefreiheit"
    $name:pt-BR: "Acessibilidade"
    $name:zh-CN: "辅助功能"
  - privacy: false
    $name: "Privacy & security"
    $name:ru-RU: "Конфиденциальность и защита"
    $name:es-ES: "Privacidad y seguridad"
    $name:de-DE: "Datenschutz und Sicherheit"
    $name:pt-BR: "Privacidade e segurança"
    $name:zh-CN: "隐私和安全性"
  - update: true
    $name: "Windows Update"
    $name:ru-RU: "Центр обновления Windows"
    $name:es-ES: "Windows Update"
    $name:de-DE: "Windows Update"
    $name:pt-BR: "Windows Update"
    $name:zh-CN: "Windows 更新"
  $name: " "
- controlPanelEnabled: true
  $name: "Control Panel"
  $name:ru-RU: "Панель управления"
  $name:es-ES: "Panel de control"
  $name:de-DE: "Systemsteuerung"
  $name:pt-BR: "Painel de Controle"
  $name:zh-CN: "控制面板"
  $description: "Classic Control Panel categories and windows"
  $description:ru-RU: "Категории и окна классической панели управления"
  $description:es-ES: "Categorías y ventanas clásicas del Panel de control"
  $description:de-DE: "Kategorien und klassische Fenster der Systemsteuerung"
  $description:pt-BR: "Categorias e janelas clássicas do Painel de Controle"
  $description:zh-CN: "控制面板类别和经典窗口"
- controlPanel:
  - securityVisible: true
    $name: "System and Security"
    $name:ru-RU: "Система и безопасность"
    $name:es-ES: "Sistema y seguridad"
    $name:de-DE: "System und Sicherheit"
    $name:pt-BR: "Sistema e Segurança"
    $name:zh-CN: "系统和安全"
  - security:
    - maintenance: false
      $name: "Security and Maintenance"
      $name:ru-RU: "Центр безопасности и обслуживания"
      $name:es-ES: "Seguridad y mantenimiento"
      $name:de-DE: "Sicherheit und Wartung"
      $name:pt-BR: "Segurança e Manutenção"
      $name:zh-CN: "安全和维护"
    - firewall: true
      $name: "Windows Defender Firewall"
      $name:ru-RU: "Брандмауэр Защитника Windows"
      $name:es-ES: "Firewall de Windows Defender"
      $name:de-DE: "Windows Defender Firewall"
      $name:pt-BR: "Windows Defender Firewall"
      $name:zh-CN: "Windows Defender 防火墙"
    - powerOptions: true
      $name: "Power Options"
      $name:ru-RU: "Электропитание"
      $name:es-ES: "Opciones de energía"
      $name:de-DE: "Energieoptionen"
      $name:pt-BR: "Opções de Energia"
      $name:zh-CN: "电源选项"
    - bitlocker: true
      $name: "BitLocker Drive Encryption"
      $name:ru-RU: "Шифрование диска BitLocker"
      $name:es-ES: "Cifrado de unidad BitLocker"
      $name:de-DE: "BitLocker-Laufwerkverschlüsselung"
      $name:pt-BR: "Criptografia de Unidade de Disco BitLocker"
      $name:zh-CN: "BitLocker 驱动器加密"
    $name: " "
  - networkVisible: false
    $name: "Network and Internet"
    $name:ru-RU: "Сеть и Интернет"
    $name:es-ES: "Redes e Internet"
    $name:de-DE: "Netzwerk und Internet"
    $name:pt-BR: "Rede e Internet"
    $name:zh-CN: "网络和 Internet"
  - network:
    - sharing: false
      $name: "Network and Sharing Center"
      $name:ru-RU: "Центр управления сетями и общим доступом"
      $name:es-ES: "Centro de redes y recursos compartidos"
      $name:de-DE: "Netzwerk- und Freigabecenter"
      $name:pt-BR: "Central de Rede e Compartilhamento"
      $name:zh-CN: "网络和共享中心"
    - connections: true
      $name: "Network Connections"
      $name:ru-RU: "Сетевые подключения"
      $name:es-ES: "Conexiones de red"
      $name:de-DE: "Netzwerkverbindungen"
      $name:pt-BR: "Conexões de Rede"
      $name:zh-CN: "网络连接"
    - internetOptions: true
      $name: "Internet Options"
      $name:ru-RU: "Свойства браузера"
      $name:es-ES: "Opciones de Internet"
      $name:de-DE: "Internetoptionen"
      $name:pt-BR: "Opções da Internet"
      $name:zh-CN: "Internet 选项"
    $name: " "
  - hardwareVisible: true
    $name: "Hardware and Sound"
    $name:ru-RU: "Оборудование и звук"
    $name:es-ES: "Hardware y sonido"
    $name:de-DE: "Hardware und Sound"
    $name:pt-BR: "Hardware e Sons"
    $name:zh-CN: "硬件和声音"
  - hardware:
    - deviceManager: true
      $name: "Device Manager"
      $name:ru-RU: "Диспетчер устройств"
      $name:es-ES: "Administrador de dispositivos"
      $name:de-DE: "Geräte-Manager"
      $name:pt-BR: "Gerenciador de Dispositivos"
      $name:zh-CN: "设备管理器"
    - sound: true
      $name: "Sound"
      $name:ru-RU: "Звук"
      $name:es-ES: "Sonido"
      $name:de-DE: "Sound"
      $name:pt-BR: "Som"
      $name:zh-CN: "声音"
    - mouse: true
      $name: "Mouse"
      $name:ru-RU: "Мышь"
      $name:es-ES: "Mouse"
      $name:de-DE: "Maus"
      $name:pt-BR: "Mouse"
      $name:zh-CN: "鼠标"
    - keyboard: false
      $name: "Keyboard"
      $name:ru-RU: "Клавиатура"
      $name:es-ES: "Teclado"
      $name:de-DE: "Tastatur"
      $name:pt-BR: "Teclado"
      $name:zh-CN: "键盘"
    - controllers: false
      $name: "Game Controllers"
      $name:ru-RU: "Игровые устройства"
      $name:es-ES: "Dispositivos de juego"
      $name:de-DE: "Gamecontroller"
      $name:pt-BR: "Controladores de Jogo"
      $name:zh-CN: "游戏控制器"
    $name: " "
  - programsVisible: false
    $name: "Programs"
    $name:ru-RU: "Программы"
    $name:es-ES: "Programas"
    $name:de-DE: "Programme"
    $name:pt-BR: "Programas"
    $name:zh-CN: "程序"
  - programs:
    - programsFeatures: true
      $name: "Programs and Features"
      $name:ru-RU: "Программы и компоненты"
      $name:es-ES: "Programas y características"
      $name:de-DE: "Programme und Features"
      $name:pt-BR: "Programas e Recursos"
      $name:zh-CN: "程序和功能"
    - windowsFeatures: true
      $name: "Turn Windows features on or off"
      $name:ru-RU: "Включение или отключение компонентов Windows"
      $name:es-ES: "Activar o desactivar las características de Windows"
      $name:de-DE: "Windows-Features aktivieren oder deaktivieren"
      $name:pt-BR: "Ativar ou desativar recursos do Windows"
      $name:zh-CN: "启用或关闭 Windows 功能"
    $name: " "
  - userAccountsVisible: false
    $name: "User Accounts"
    $name:ru-RU: "Учетные записи пользователей"
    $name:es-ES: "Cuentas de usuario"
    $name:de-DE: "Benutzerkonten"
    $name:pt-BR: "Contas de Usuário"
    $name:zh-CN: "用户帐户"
  - userAccounts:
    - credentials: true
      $name: "Credential Manager"
      $name:ru-RU: "Диспетчер учетных данных"
      $name:es-ES: "Administrador de credenciales"
      $name:de-DE: "Anmeldeinformationsverwaltung"
      $name:pt-BR: "Gerenciador de Credenciais"
      $name:zh-CN: "凭据管理器"
    - uac: true
      $name: "Change User Account Control settings"
      $name:ru-RU: "Изменение параметров контроля учетных записей"
      $name:es-ES: "Cambiar configuración de Control de cuentas de usuario"
      $name:de-DE: "Einstellungen der Benutzerkontensteuerung ändern"
      $name:pt-BR: "Alterar configurações de Controle de Conta de Usuário"
      $name:zh-CN: "更改用户帐户控制设置"
    $name: " "
  - appearanceVisible: true
    $name: "Appearance and Personalization"
    $name:ru-RU: "Оформление и персонализация"
    $name:es-ES: "Apariencia y personalización"
    $name:de-DE: "Darstellung und Anpassung"
    $name:pt-BR: "Aparência e Personalização"
    $name:zh-CN: "外观和个性化"
  - appearance:
    - explorerOptions: true
      $name: "File Explorer Options"
      $name:ru-RU: "Параметры Проводника"
      $name:es-ES: "Opciones del Explorador de archivos"
      $name:de-DE: "Explorer-Optionen"
      $name:pt-BR: "Opções do Explorador de Arquivos"
      $name:zh-CN: "文件资源管理器选项"
    - desktopIcons: true
      $name: "Desktop Icon Settings"
      $name:ru-RU: "Параметры значков рабочего стола"
      $name:es-ES: "Configuración de iconos de escritorio"
      $name:de-DE: "Desktopsymboleinstellungen"
      $name:pt-BR: "Configurações dos Ícones da Área de Trabalho"
      $name:zh-CN: "桌面图标设置"
    - colorManagement: false
      $name: "Color Management"
      $name:ru-RU: "Управление цветом"
      $name:es-ES: "Administración del color"
      $name:de-DE: "Farbverwaltung"
      $name:pt-BR: "Gerenciamento de Cores"
      $name:zh-CN: "颜色管理"
    $name: " "
  - clockRegionVisible: false
    $name: "Clock and Region"
    $name:ru-RU: "Часы и регион"
    $name:es-ES: "Reloj y región"
    $name:de-DE: "Zeit und Region"
    $name:pt-BR: "Relógio e Região"
    $name:zh-CN: "时钟和区域"
  - clockRegion:
    - dateTime: true
      $name: "Date and Time"
      $name:ru-RU: "Дата и время"
      $name:es-ES: "Fecha y hora"
      $name:de-DE: "Datum und Uhrzeit"
      $name:pt-BR: "Data e Hora"
      $name:zh-CN: "日期和时间"
    - region: true
      $name: "Region"
      $name:ru-RU: "Региональные стандарты"
      $name:es-ES: "Región"
      $name:de-DE: "Region"
      $name:pt-BR: "Região"
      $name:zh-CN: "区域"
    $name: " "
  - accessibility: false
    $name: "Ease of Access"
    $name:ru-RU: "Специальные возможности"
    $name:es-ES: "Accesibilidad"
    $name:de-DE: "Erleichterte Bedienung"
    $name:pt-BR: "Facilidade de Acesso"
    $name:zh-CN: "轻松使用"
  $name: " "
- administrationEnabled: true
  $name: "Administration"
  $name:ru-RU: "Администрирование"
  $name:es-ES: "Administración"
  $name:de-DE: "Verwaltung"
  $name:pt-BR: "Administração"
  $name:zh-CN: "管理"
  $description: "System consoles, diagnostics, and terminals"
  $description:ru-RU: "Программы для управления системой, диагностика и терминалы"
  $description:es-ES: "Consolas del sistema, diagnóstico y terminales"
  $description:de-DE: "Systemkonsolen, Diagnose und Terminals"
  $description:pt-BR: "Consoles do sistema, diagnóstico e terminais"
  $description:zh-CN: "系统控制台、诊断和终端"
- administration:
  - toolsVisible: false
    $name: "Windows Tools"
    $name:ru-RU: "Инструменты Windows"
    $name:es-ES: "Herramientas de Windows"
    $name:de-DE: "Windows-Tools"
    $name:pt-BR: "Ferramentas do Windows"
    $name:zh-CN: "Windows 工具"
  - tools:
    - userCertificates: true
      $name: "Certificates - Current User"
      $name:ru-RU: "Сертификаты - текущий пользователь"
      $name:es-ES: "Certificados: usuario actual"
      $name:de-DE: "Zertifikate - Aktueller Benutzer"
      $name:pt-BR: "Certificados - Usuário Atual"
      $name:zh-CN: "证书 - 当前用户"
    - machineCertificates: true
      $name: "Certificates (Local Computer)"
      $name:ru-RU: "Сертификаты (локальный компьютер)"
      $name:es-ES: "Certificados (equipo local)"
      $name:de-DE: "Zertifikate (Lokaler Computer)"
      $name:pt-BR: "Certificados (computador local)"
      $name:zh-CN: "证书(本地计算机)"
    - firewallAdvanced: true
      $name: "Windows Defender Firewall with Advanced Security"
      $name:ru-RU: "Монитор брандмауэра Защитника Windows в режиме повышенной безопасности"
      $name:es-ES: "Windows Defender Firewall con seguridad avanzada"
      $name:de-DE: "Windows Defender Firewall mit erweiterter Sicherheit"
      $name:pt-BR: "Windows Defender Firewall com Segurança Avançada"
      $name:zh-CN: "高级安全 Windows Defender 防火墙"
    $name: " "
  - computerManagementVisible: true
    $name: "Computer Management"
    $name:ru-RU: "Управление компьютером"
    $name:es-ES: "Administración de equipos"
    $name:de-DE: "Computerverwaltung"
    $name:pt-BR: "Gerenciamento do Computador"
    $name:zh-CN: "计算机管理"
  - computerManagement:
    - sharedFolders: true
      $name: "Shared Folders"
      $name:ru-RU: "Общие папки"
      $name:es-ES: "Carpetas compartidas"
      $name:de-DE: "Freigegebene Ordner"
      $name:pt-BR: "Pastas compartilhadas"
      $name:zh-CN: "共享文件夹"
    - localUsers: true
      $name: "Local Users and Groups"
      $name:ru-RU: "Локальные пользователи и группы"
      $name:es-ES: "Usuarios y grupos locales"
      $name:de-DE: "Lokale Benutzer und Gruppen"
      $name:pt-BR: "Usuários e Grupos Locais"
      $name:zh-CN: "本地用户和组"
    - wmi: false
      $name: "WMI Control"
      $name:ru-RU: "Управляющий элемент WMI"
      $name:es-ES: "Control WMI"
      $name:de-DE: "WMI-Steuerung"
      $name:pt-BR: "Controle WMI"
      $name:zh-CN: "WMI 控件"
    $name: " "
  - diskManagementVisible: true
    $name: "Disk Management"
    $name:ru-RU: "Управление дисками"
    $name:es-ES: "Administración de discos"
    $name:de-DE: "Datenträgerverwaltung"
    $name:pt-BR: "Gerenciamento de Disco"
    $name:zh-CN: "磁盘管理"
  - diskManagement:
    - optimize: true
      $name: "Defragment and Optimize Drives"
      $name:ru-RU: "Оптимизация дисков"
      $name:es-ES: "Desfragmentar y optimizar unidades"
      $name:de-DE: "Laufwerke defragmentieren und optimieren"
      $name:pt-BR: "Desfragmentar e Otimizar Unidades"
      $name:zh-CN: "碎片整理和优化驱动器"
    - cleanup: true
      $name: "Disk Cleanup"
      $name:ru-RU: "Очистка диска"
      $name:es-ES: "Liberador de espacio en disco"
      $name:de-DE: "Datenträgerbereinigung"
      $name:pt-BR: "Limpeza de Disco"
      $name:zh-CN: "磁盘清理"
    - recoveryDrive: false
      $name: "Recovery Drive"
      $name:ru-RU: "Диск восстановления"
      $name:es-ES: "Unidad de recuperación"
      $name:de-DE: "Wiederherstellungslaufwerk"
      $name:pt-BR: "Unidade de Recuperação"
      $name:zh-CN: "恢复驱动器"
    $name: " "
  - servicesVisible: true
    $name: "Services"
    $name:ru-RU: "Службы"
    $name:es-ES: "Servicios"
    $name:de-DE: "Dienste"
    $name:pt-BR: "Serviços"
    $name:zh-CN: "服务"
  - services:
    - taskScheduler: true
      $name: "Task Scheduler"
      $name:ru-RU: "Планировщик задач"
      $name:es-ES: "Programador de tareas"
      $name:de-DE: "Aufgabenplanung"
      $name:pt-BR: "Agendador de Tarefas"
      $name:zh-CN: "任务计划程序"
    - componentServices: true
      $name: "Component Services"
      $name:ru-RU: "Службы компонентов"
      $name:es-ES: "Servicios de componentes"
      $name:de-DE: "Komponentendienste"
      $name:pt-BR: "Serviços de Componentes"
      $name:zh-CN: "组件服务"
    $name: " "
  - eventViewerVisible: true
    $name: "Event Viewer"
    $name:ru-RU: "Просмотр событий"
    $name:es-ES: "Visor de eventos"
    $name:de-DE: "Ereignisanzeige"
    $name:pt-BR: "Visualizador de Eventos"
    $name:zh-CN: "事件查看器"
  - eventViewer:
    - performance: true
      $name: "Performance Monitor"
      $name:ru-RU: "Системный монитор"
      $name:es-ES: "Monitor de rendimiento"
      $name:de-DE: "Leistungsüberwachung"
      $name:pt-BR: "Monitor de Desempenho"
      $name:zh-CN: "性能监视器"
    - resources: true
      $name: "Resource Monitor"
      $name:ru-RU: "Монитор ресурсов"
      $name:es-ES: "Monitor de recursos"
      $name:de-DE: "Ressourcenmonitor"
      $name:pt-BR: "Monitor de Recursos"
      $name:zh-CN: "资源监视器"
    - reliability: false
      $name: "Reliability Monitor"
      $name:ru-RU: "Монитор стабильности системы"
      $name:es-ES: "Monitor de confiabilidad"
      $name:de-DE: "Zuverlässigkeitsüberwachung"
      $name:pt-BR: "Monitor de Confiabilidade"
      $name:zh-CN: "可靠性监视程序"
    - systemInfo: true
      $name: "System Information"
      $name:ru-RU: "Сведения о системе"
      $name:es-ES: "Información del sistema"
      $name:de-DE: "Systeminformationen"
      $name:pt-BR: "Informações do sistema"
      $name:zh-CN: "系统信息"
    - memoryDiagnostic: false
      $name: "Windows Memory Diagnostic"
      $name:ru-RU: "Средство проверки памяти Windows"
      $name:es-ES: "Diagnóstico de memoria de Windows"
      $name:de-DE: "Windows-Speicherdiagnose"
      $name:pt-BR: "Diagnóstico de Memória do Windows"
      $name:zh-CN: "Windows 内存诊断"
    $name: " "
  - registryVisible: true
    $name: "Registry Editor"
    $name:ru-RU: "Редактор реестра"
    $name:es-ES: "Editor del Registro"
    $name:de-DE: "Registrierungs-Editor"
    $name:pt-BR: "Editor do Registro"
    $name:zh-CN: "注册表编辑器"
  - registry:
    - systemConfiguration: true
      $name: "System Configuration"
      $name:ru-RU: "Конфигурация системы"
      $name:es-ES: "Configuración del sistema"
      $name:de-DE: "Systemkonfiguration"
      $name:pt-BR: "Configuração do Sistema"
      $name:zh-CN: "系统配置"
    - groupPolicy: true
      $name: "Local Group Policy Editor"
      $name:ru-RU: "Редактор локальной групповой политики"
      $name:es-ES: "Editor de directivas de grupo local"
      $name:de-DE: "Editor für lokale Gruppenrichtlinien"
      $name:pt-BR: "Editor de Política de Grupo Local"
      $name:zh-CN: "本地组策略编辑器"
    - localSecurity: false
      $name: "Local Security Policy"
      $name:ru-RU: "Локальная политика безопасности"
      $name:es-ES: "Directiva de seguridad local"
      $name:de-DE: "Lokale Sicherheitsrichtlinie"
      $name:pt-BR: "Política de Segurança Local"
      $name:zh-CN: "本地安全策略"
    $name: " "
  - terminalVisible: true
    $name: "Terminal"
    $name:ru-RU: "Терминал"
    $name:es-ES: "Terminal"
    $name:de-DE: "Terminal"
    $name:pt-BR: "Terminal"
    $name:zh-CN: "终端"
  - terminal:
    - terminalAdmin: false
      $name: "Terminal (Admin)"
      $name:ru-RU: "Терминал (Администратор)"
      $name:es-ES: "Terminal (Administrador)"
      $name:de-DE: "Terminal (Administrator)"
      $name:pt-BR: "Terminal (Administrador)"
      $name:zh-CN: "终端管理员"
    - powershell: true
      $name: "Windows PowerShell"
      $name:ru-RU: "Windows PowerShell"
      $name:es-ES: "Windows PowerShell"
      $name:de-DE: "Windows PowerShell"
      $name:pt-BR: "Windows PowerShell"
      $name:zh-CN: "Windows PowerShell"
    - commandPrompt: false
      $name: "Command Prompt"
      $name:ru-RU: "Командная строка"
      $name:es-ES: "Símbolo del sistema"
      $name:de-DE: "Eingabeaufforderung"
      $name:pt-BR: "Prompt de Comando"
      $name:zh-CN: "命令提示符"
    $name: " "
  $name: " "
- commandsEnabled: true
  $name: "Basic commands"
  $name:ru-RU: "Основные команды"
  $name:es-ES: "Comandos básicos"
  $name:de-DE: "Grundbefehle"
  $name:pt-BR: "Comandos básicos"
  $name:zh-CN: "基本命令"
  $description: "File Explorer, system actions, and power"
  $description:ru-RU: "Проводник, системные действия и питание"
  $description:es-ES: "Explorador de archivos, acciones del sistema y energía"
  $description:de-DE: "Datei-Explorer, Systemaktionen und Energie"
  $description:pt-BR: "Explorador de Arquivos, ações do sistema e energia"
  $description:zh-CN: "文件资源管理器、系统操作和电源"
- commands:
  - run: true
    $name: "Run"
    $name:ru-RU: "Выполнить"
    $name:es-ES: "Ejecutar"
    $name:de-DE: "Ausführen"
    $name:pt-BR: "Executar"
    $name:zh-CN: "运行"
  - taskManager: true
    $name: "Task Manager"
    $name:ru-RU: "Диспетчер задач"
    $name:es-ES: "Administrador de tareas"
    $name:de-DE: "Task-Manager"
    $name:pt-BR: "Gerenciador de Tarefas"
    $name:zh-CN: "任务管理器"
  - explorerVisible: true
    $name: "File Explorer"
    $name:ru-RU: "Проводник"
    $name:es-ES: "Explorador de archivos"
    $name:de-DE: "Explorer"
    $name:pt-BR: "Explorador de Arquivos"
    $name:zh-CN: "文件资源管理器"
  - explorer:
    - desktop: true
      $name: "Desktop"
      $name:ru-RU: "Рабочий стол"
      $name:es-ES: "Escritorio"
      $name:de-DE: "Desktop"
      $name:pt-BR: "Área de Trabalho"
      $name:zh-CN: "桌面"
    - computer: true
      $name: "This PC"
      $name:ru-RU: "Этот компьютер"
      $name:es-ES: "Este equipo"
      $name:de-DE: "Dieser PC"
      $name:pt-BR: "Este Computador"
      $name:zh-CN: "此电脑"
    - personal: true
      $name: "Personal Folder"
      $name:ru-RU: "Личная папка"
      $name:es-ES: "Carpeta personal"
      $name:de-DE: "Persönlicher Ordner"
      $name:pt-BR: "Pasta Pessoal"
      $name:zh-CN: "个人文件夹"
    - documents: false
      $name: "Documents"
      $name:ru-RU: "Документы"
      $name:es-ES: "Documentos"
      $name:de-DE: "Dokumente"
      $name:pt-BR: "Documentos"
      $name:zh-CN: "文档"
    - pictures: false
      $name: "Pictures"
      $name:ru-RU: "Изображения"
      $name:es-ES: "Imágenes"
      $name:de-DE: "Bilder"
      $name:pt-BR: "Imagens"
      $name:zh-CN: "图片"
    - downloads: false
      $name: "Downloads"
      $name:ru-RU: "Загрузки"
      $name:es-ES: "Descargas"
      $name:de-DE: "Downloads"
      $name:pt-BR: "Downloads"
      $name:zh-CN: "下载"
    - recycleBin: true
      $name: "Recycle Bin"
      $name:ru-RU: "Корзина"
      $name:es-ES: "Papelera de reciclaje"
      $name:de-DE: "Papierkorb"
      $name:pt-BR: "Lixeira"
      $name:zh-CN: "回收站"
    $name: " "
  - find: false
    $name: "Search"
    $name:ru-RU: "Найти"
    $name:es-ES: "Buscar"
    $name:de-DE: "Suchen"
    $name:pt-BR: "Pesquisar"
    $name:zh-CN: "搜索"
  - desktop: false
    $name: "Desktop"
    $name:ru-RU: "Рабочий стол"
    $name:es-ES: "Escritorio"
    $name:de-DE: "Desktop"
    $name:pt-BR: "Área de Trabalho"
    $name:zh-CN: "桌面"
  - powerVisible: true
    $name: "Shut down or sign out"
    $name:ru-RU: "Завершение работы или выход из системы"
    $name:es-ES: "Apagar o cerrar sesión"
    $name:de-DE: "Herunterfahren oder abmelden"
    $name:pt-BR: "Desligar ou sair"
    $name:zh-CN: "关机或注销"
  - power:
    - lock: true
      $name: "Lock"
      $name:ru-RU: "Заблокировать"
      $name:es-ES: "Bloquear"
      $name:de-DE: "Sperren"
      $name:pt-BR: "Bloquear"
      $name:zh-CN: "锁定"
    - signOut: true
      $name: "Sign out"
      $name:ru-RU: "Выход"
      $name:es-ES: "Cerrar sesión"
      $name:de-DE: "Abmelden"
      $name:pt-BR: "Sair"
      $name:zh-CN: "注销"
    - sleep: true
      $name: "Sleep"
      $name:ru-RU: "Спящий режим"
      $name:es-ES: "Suspender"
      $name:de-DE: "Energie sparen"
      $name:pt-BR: "Suspender"
      $name:zh-CN: "睡眠"
    - hibernate: true
      $name: "Hibernate"
      $name:ru-RU: "Гибернация"
      $name:es-ES: "Hibernar"
      $name:de-DE: "Ruhezustand"
      $name:pt-BR: "Hibernar"
      $name:zh-CN: "休眠"
    - shutdown: true
      $name: "Shut down"
      $name:ru-RU: "Завершение работы"
      $name:es-ES: "Apagar"
      $name:de-DE: "Herunterfahren"
      $name:pt-BR: "Desligar"
      $name:zh-CN: "关机"
    - restart: true
      $name: "Restart"
      $name:ru-RU: "Перезагрузка"
      $name:es-ES: "Reiniciar"
      $name:de-DE: "Neu starten"
      $name:pt-BR: "Reiniciar"
      $name:zh-CN: "重启"
    $name: " "
  $name: " "
- commandOverridesEnabled: true
  $name: "Customize commands"
  $name:ru-RU: "Настройка команд"
  $name:es-ES: "Personalizar comandos"
  $name:de-DE: "Befehle anpassen"
  $name:pt-BR: "Personalizar comandos"
  $name:zh-CN: "自定义命令"
  $description: "Change the settings of built-in menu items"
  $description:ru-RU: "Изменение параметров предустановленных пунктов меню"
  $description:es-ES: "Cambiar la configuración de los elementos de menú predefinidos"
  $description:de-DE: "Einstellungen der vordefinierten Menüeinträge ändern"
  $description:pt-BR: "Alterar as configurações dos itens de menu predefinidos"
  $description:zh-CN: "更改内置菜单项的设置"
- commandOverrides:
  - - item: none
      $name: "Command"
      $name:ru-RU: "Команда"
      $name:es-ES: "Comando"
      $name:de-DE: "Befehl"
      $name:pt-BR: "Comando"
      $name:zh-CN: "命令"
      $options:
        - none: "None"
        - system: "System"
        - display: "System / Display"
        - sound: "System / Sound"
        - power: "System / Power"
        - storage: "System / Storage"
        - advanced_system: "System / Advanced"
        - about: "System / About"
        - devices: "Bluetooth & devices"
        - device_list: "Bluetooth & devices / Devices"
        - printers: "Bluetooth & devices / Printers & scanners"
        - cameras: "Bluetooth & devices / Cameras"
        - mouse: "Bluetooth & devices / Mouse"
        - keyboard: "Bluetooth & devices / Keyboard"
        - network: "Network & internet"
        - ethernet: "Network & internet / Ethernet"
        - wifi: "Network & internet / Wi-Fi"
        - hotspot: "Network & internet / Mobile hotspot"
        - vpn: "Network & internet / VPN"
        - proxy: "Network & internet / Proxy"
        - advanced_network: "Network & internet / Advanced network settings"
        - personalization: "Personalization"
        - background: "Personalization / Background"
        - colors: "Personalization / Colors"
        - themes: "Personalization / Themes"
        - lock_screen: "Personalization / Lock screen"
        - start: "Personalization / Start"
        - taskbar: "Personalization / Taskbar"
        - apps: "Apps"
        - installed_apps: "Apps / Installed apps"
        - defaults: "Apps / Default apps"
        - startup: "Apps / Startup"
        - accounts: "Accounts"
        - sign_in: "Accounts / Sign-in options"
        - backup: "Accounts / Windows Backup"
        - passkeys: "Accounts / Passkeys"
        - time_language: "Time & language"
        - date_time: "Time & language / Date & time"
        - language: "Time & language / Language & region"
        - typing: "Time & language / Typing"
        - gaming: "Gaming"
        - accessibility: "Accessibility"
        - privacy: "Privacy & security"
        - update: "Windows Update"
        - security: "System and Security"
        - maintenance: "System and Security / Security and Maintenance"
        - firewall: "System and Security / Windows Defender Firewall"
        - powercfg: "System and Security / Power Options"
        - bitlocker: "System and Security / BitLocker Drive Encryption"
        - control_network: "Network and Internet"
        - sharing: "Network and Internet / Network and Sharing Center"
        - ncpa: "Network and Internet / Network Connections"
        - inetcpl: "Network and Internet / Internet Options"
        - hardware: "Hardware and Sound"
        - devmgmt: "Hardware and Sound / Device Manager"
        - mmsys: "Hardware and Sound / Sound"
        - control_mouse: "Hardware and Sound / Mouse"
        - control_keyboard: "Hardware and Sound / Keyboard"
        - joy: "Hardware and Sound / Game Controllers"
        - programs: "Programs"
        - appwiz: "Programs / Programs and Features"
        - optionalfeatures: "Programs / Turn Windows features on or off"
        - user_accounts: "User Accounts"
        - credentials: "User Accounts / Credential Manager"
        - uac: "User Accounts / Change User Account Control settings"
        - appearance: "Appearance and Personalization"
        - explorer_options: "Appearance and Personalization / File Explorer Options"
        - desktop_icons: "Appearance and Personalization / Desktop Icon Settings"
        - colorcpl: "Appearance and Personalization / Color Management"
        - clock_region: "Clock and Region"
        - timedate: "Clock and Region / Date and Time"
        - intl: "Clock and Region / Region"
        - control_accessibility: "Ease of Access"
        - tools: "Windows Tools"
        - certmgr: "Windows Tools / Certificates - Current User"
        - certlm: "Windows Tools / Certificates (Local Computer)"
        - wf: "Windows Tools / Windows Defender Firewall with Advanced Security"
        - compmgmt: "Computer Management"
        - fsmgmt: "Computer Management / Shared Folders"
        - lusrmgr: "Computer Management / Local Users and Groups"
        - wmimgmt: "Computer Management / WMI Control"
        - diskmgmt: "Disk Management"
        - dfrgui: "Disk Management / Defragment and Optimize Drives"
        - cleanmgr: "Disk Management / Disk Cleanup"
        - recoverydrive: "Disk Management / Recovery Drive"
        - services: "Services"
        - taskschd: "Services / Task Scheduler"
        - comexp: "Services / Component Services"
        - eventvwr: "Event Viewer"
        - perfmon: "Event Viewer / Performance Monitor"
        - resmon: "Event Viewer / Resource Monitor"
        - reliability: "Event Viewer / Reliability Monitor"
        - msinfo32: "Event Viewer / System Information"
        - mdsched: "Event Viewer / Windows Memory Diagnostic"
        - regedit: "Registry Editor"
        - msconfig: "Registry Editor / System Configuration"
        - gpedit: "Registry Editor / Local Group Policy Editor"
        - secpol: "Registry Editor / Local Security Policy"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Admin)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Command Prompt"
        - run: "Run"
        - taskmgr: "Task Manager"
        - explorer: "File Explorer"
        - desktop_folder: "File Explorer / Desktop"
        - this_pc: "File Explorer / This PC"
        - personal: "File Explorer / Personal Folder"
        - documents: "File Explorer / Documents"
        - pictures: "File Explorer / Pictures"
        - downloads: "File Explorer / Downloads"
        - recycle_bin: "File Explorer / Recycle Bin"
        - search: "Search"
        - desktop: "Desktop"
      $options:ru-RU:
        - none: "Нет"
        - system: "Система"
        - display: "Система / Дисплей"
        - sound: "Система / Звук"
        - power: "Система / Питание"
        - storage: "Система / Память"
        - advanced_system: "Система / Дополнительно"
        - about: "Система / О системе"
        - devices: "Bluetooth и устройства"
        - device_list: "Bluetooth и устройства / Устройства"
        - printers: "Bluetooth и устройства / Принтеры и сканеры"
        - cameras: "Bluetooth и устройства / Камеры"
        - mouse: "Bluetooth и устройства / Мышь"
        - keyboard: "Bluetooth и устройства / Клавиатура"
        - network: "Сеть и Интернет (Параметры)"
        - ethernet: "Сеть и Интернет / Ethernet"
        - wifi: "Сеть и Интернет / Wi-Fi"
        - hotspot: "Сеть и Интернет / Мобильный хот-спот"
        - vpn: "Сеть и Интернет / VPN"
        - proxy: "Сеть и Интернет / Прокси-сервер"
        - advanced_network: "Сеть и Интернет / Дополнительные сетевые параметры"
        - personalization: "Персонализация"
        - background: "Персонализация / Фон"
        - colors: "Персонализация / Цвета"
        - themes: "Персонализация / Темы"
        - lock_screen: "Персонализация / Экран блокировки"
        - start: "Персонализация / Пуск"
        - taskbar: "Персонализация / Панель задач"
        - apps: "Приложения"
        - installed_apps: "Приложения / Установленные приложения"
        - defaults: "Приложения / Приложения по умолчанию"
        - startup: "Приложения / Автозагрузка"
        - accounts: "Учетные записи"
        - sign_in: "Учетные записи / Варианты входа"
        - backup: "Учетные записи / Архивация Windows"
        - passkeys: "Учетные записи / Ключи доступа"
        - time_language: "Время и язык"
        - date_time: "Время и язык / Дата и время"
        - language: "Время и язык / Язык и регион"
        - typing: "Время и язык / Ввод"
        - gaming: "Игры"
        - accessibility: "Специальные возможности (Параметры)"
        - privacy: "Конфиденциальность и защита"
        - update: "Центр обновления Windows"
        - security: "Система и безопасность"
        - maintenance: "Система и безопасность / Центр безопасности и обслуживания"
        - firewall: "Система и безопасность / Брандмауэр Защитника Windows"
        - powercfg: "Система и безопасность / Электропитание"
        - bitlocker: "Система и безопасность / Шифрование диска BitLocker"
        - control_network: "Сеть и Интернет (Панель управления)"
        - sharing: "Сеть и Интернет / Центр управления сетями и общим доступом"
        - ncpa: "Сеть и Интернет / Сетевые подключения"
        - inetcpl: "Сеть и Интернет / Свойства браузера"
        - hardware: "Оборудование и звук"
        - devmgmt: "Оборудование и звук / Диспетчер устройств"
        - mmsys: "Оборудование и звук / Звук"
        - control_mouse: "Оборудование и звук / Мышь"
        - control_keyboard: "Оборудование и звук / Клавиатура"
        - joy: "Оборудование и звук / Игровые устройства"
        - programs: "Программы"
        - appwiz: "Программы / Программы и компоненты"
        - optionalfeatures: "Программы / Включение или отключение компонентов Windows"
        - user_accounts: "Учетные записи пользователей"
        - credentials: "Учетные записи пользователей / Диспетчер учетных данных"
        - uac: "Учетные записи пользователей / Изменение параметров контроля учетных записей"
        - appearance: "Оформление и персонализация"
        - explorer_options: "Оформление и персонализация / Параметры Проводника"
        - desktop_icons: "Оформление и персонализация / Параметры значков рабочего стола"
        - colorcpl: "Оформление и персонализация / Управление цветом"
        - clock_region: "Часы и регион"
        - timedate: "Часы и регион / Дата и время"
        - intl: "Часы и регион / Региональные стандарты"
        - control_accessibility: "Специальные возможности (Панель управления)"
        - tools: "Инструменты Windows"
        - certmgr: "Инструменты Windows / Сертификаты - текущий пользователь"
        - certlm: "Инструменты Windows / Сертификаты (локальный компьютер)"
        - wf: "Инструменты Windows / Монитор брандмауэра Защитника Windows в режиме повышенной безопасности"
        - compmgmt: "Управление компьютером"
        - fsmgmt: "Управление компьютером / Общие папки"
        - lusrmgr: "Управление компьютером / Локальные пользователи и группы"
        - wmimgmt: "Управление компьютером / Управляющий элемент WMI"
        - diskmgmt: "Управление дисками"
        - dfrgui: "Управление дисками / Оптимизация дисков"
        - cleanmgr: "Управление дисками / Очистка диска"
        - recoverydrive: "Управление дисками / Диск восстановления"
        - services: "Службы"
        - taskschd: "Службы / Планировщик задач"
        - comexp: "Службы / Службы компонентов"
        - eventvwr: "Просмотр событий"
        - perfmon: "Просмотр событий / Системный монитор"
        - resmon: "Просмотр событий / Монитор ресурсов"
        - reliability: "Просмотр событий / Монитор стабильности системы"
        - msinfo32: "Просмотр событий / Сведения о системе"
        - mdsched: "Просмотр событий / Средство проверки памяти Windows"
        - regedit: "Редактор реестра"
        - msconfig: "Редактор реестра / Конфигурация системы"
        - gpedit: "Редактор реестра / Редактор локальной групповой политики"
        - secpol: "Редактор реестра / Локальная политика безопасности"
        - terminal: "Терминал"
        - terminal_admin: "Терминал / Терминал (Администратор)"
        - powershell: "Терминал / Windows PowerShell"
        - cmd: "Терминал / Командная строка"
        - run: "Выполнить"
        - taskmgr: "Диспетчер задач"
        - explorer: "Проводник"
        - desktop_folder: "Проводник / Рабочий стол"
        - this_pc: "Проводник / Этот компьютер"
        - personal: "Проводник / Личная папка"
        - documents: "Проводник / Документы"
        - pictures: "Проводник / Изображения"
        - downloads: "Проводник / Загрузки"
        - recycle_bin: "Проводник / Корзина"
        - search: "Найти"
        - desktop: "Рабочий стол"
      $options:es-ES:
        - none: "Ninguno"
        - system: "Sistema"
        - display: "Sistema / Pantalla"
        - sound: "Sistema / Sonido"
        - power: "Sistema / Inicio/Apagado"
        - storage: "Sistema / Almacenamiento"
        - advanced_system: "Sistema / Avanzado"
        - about: "Sistema / Información"
        - devices: "Bluetooth y dispositivos"
        - device_list: "Bluetooth y dispositivos / Dispositivos"
        - printers: "Bluetooth y dispositivos / Impresoras y escáneres"
        - cameras: "Bluetooth y dispositivos / Cámaras"
        - mouse: "Bluetooth y dispositivos / Mouse"
        - keyboard: "Bluetooth y dispositivos / Teclado"
        - network: "Red e Internet"
        - ethernet: "Red e Internet / Ethernet"
        - wifi: "Red e Internet / Wi-Fi"
        - hotspot: "Red e Internet / Zona con cobertura inalámbrica móvil"
        - vpn: "Red e Internet / VPN"
        - proxy: "Red e Internet / Proxy"
        - advanced_network: "Red e Internet / Configuración de red avanzada"
        - personalization: "Personalización"
        - background: "Personalización / Fondo"
        - colors: "Personalización / Colores"
        - themes: "Personalización / Temas"
        - lock_screen: "Personalización / Pantalla de bloqueo"
        - start: "Personalización / Inicio"
        - taskbar: "Personalización / Barra de tareas"
        - apps: "Aplicaciones"
        - installed_apps: "Aplicaciones / Aplicaciones instaladas"
        - defaults: "Aplicaciones / Aplicaciones predeterminadas"
        - startup: "Aplicaciones / Inicio"
        - accounts: "Cuentas"
        - sign_in: "Cuentas / Opciones de inicio de sesión"
        - backup: "Cuentas / Copias de seguridad de Windows"
        - passkeys: "Cuentas / Claves de acceso"
        - time_language: "Hora e idioma"
        - date_time: "Hora e idioma / Fecha y hora"
        - language: "Hora e idioma / Idioma y región"
        - typing: "Hora e idioma / Escritura"
        - gaming: "Juegos"
        - accessibility: "Accesibilidad (Configuración)"
        - privacy: "Privacidad y seguridad"
        - update: "Windows Update"
        - security: "Sistema y seguridad"
        - maintenance: "Sistema y seguridad / Seguridad y mantenimiento"
        - firewall: "Sistema y seguridad / Firewall de Windows Defender"
        - powercfg: "Sistema y seguridad / Opciones de energía"
        - bitlocker: "Sistema y seguridad / Cifrado de unidad BitLocker"
        - control_network: "Redes e Internet"
        - sharing: "Redes e Internet / Centro de redes y recursos compartidos"
        - ncpa: "Redes e Internet / Conexiones de red"
        - inetcpl: "Redes e Internet / Opciones de Internet"
        - hardware: "Hardware y sonido"
        - devmgmt: "Hardware y sonido / Administrador de dispositivos"
        - mmsys: "Hardware y sonido / Sonido"
        - control_mouse: "Hardware y sonido / Mouse"
        - control_keyboard: "Hardware y sonido / Teclado"
        - joy: "Hardware y sonido / Dispositivos de juego"
        - programs: "Programas"
        - appwiz: "Programas / Programas y características"
        - optionalfeatures: "Programas / Activar o desactivar las características de Windows"
        - user_accounts: "Cuentas de usuario"
        - credentials: "Cuentas de usuario / Administrador de credenciales"
        - uac: "Cuentas de usuario / Cambiar configuración de Control de cuentas de usuario"
        - appearance: "Apariencia y personalización"
        - explorer_options: "Apariencia y personalización / Opciones del Explorador de archivos"
        - desktop_icons: "Apariencia y personalización / Configuración de iconos de escritorio"
        - colorcpl: "Apariencia y personalización / Administración del color"
        - clock_region: "Reloj y región"
        - timedate: "Reloj y región / Fecha y hora"
        - intl: "Reloj y región / Región"
        - control_accessibility: "Accesibilidad (Panel de control)"
        - tools: "Herramientas de Windows"
        - certmgr: "Herramientas de Windows / Certificados: usuario actual"
        - certlm: "Herramientas de Windows / Certificados (equipo local)"
        - wf: "Herramientas de Windows / Windows Defender Firewall con seguridad avanzada"
        - compmgmt: "Administración de equipos"
        - fsmgmt: "Administración de equipos / Carpetas compartidas"
        - lusrmgr: "Administración de equipos / Usuarios y grupos locales"
        - wmimgmt: "Administración de equipos / Control WMI"
        - diskmgmt: "Administración de discos"
        - dfrgui: "Administración de discos / Desfragmentar y optimizar unidades"
        - cleanmgr: "Administración de discos / Liberador de espacio en disco"
        - recoverydrive: "Administración de discos / Unidad de recuperación"
        - services: "Servicios"
        - taskschd: "Servicios / Programador de tareas"
        - comexp: "Servicios / Servicios de componentes"
        - eventvwr: "Visor de eventos"
        - perfmon: "Visor de eventos / Monitor de rendimiento"
        - resmon: "Visor de eventos / Monitor de recursos"
        - reliability: "Visor de eventos / Monitor de confiabilidad"
        - msinfo32: "Visor de eventos / Información del sistema"
        - mdsched: "Visor de eventos / Diagnóstico de memoria de Windows"
        - regedit: "Editor del Registro"
        - msconfig: "Editor del Registro / Configuración del sistema"
        - gpedit: "Editor del Registro / Editor de directivas de grupo local"
        - secpol: "Editor del Registro / Directiva de seguridad local"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Administrador)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Símbolo del sistema"
        - run: "Ejecutar"
        - taskmgr: "Administrador de tareas"
        - explorer: "Explorador de archivos"
        - desktop_folder: "Explorador de archivos / Escritorio"
        - this_pc: "Explorador de archivos / Este equipo"
        - personal: "Explorador de archivos / Carpeta personal"
        - documents: "Explorador de archivos / Documentos"
        - pictures: "Explorador de archivos / Imágenes"
        - downloads: "Explorador de archivos / Descargas"
        - recycle_bin: "Explorador de archivos / Papelera de reciclaje"
        - search: "Buscar"
        - desktop: "Escritorio"
      $options:de-DE:
        - none: "Keiner"
        - system: "System"
        - display: "System / Bildschirm"
        - sound: "System / Sound"
        - power: "System / Leistung"
        - storage: "System / Speicher"
        - advanced_system: "System / Erweitert"
        - about: "System / Info"
        - devices: "Bluetooth und Geräte"
        - device_list: "Bluetooth und Geräte / Geräte"
        - printers: "Bluetooth und Geräte / Drucker und Scanner"
        - cameras: "Bluetooth und Geräte / Kameras"
        - mouse: "Bluetooth und Geräte / Maus"
        - keyboard: "Bluetooth und Geräte / Tastatur"
        - network: "Netzwerk und Internet (Einstellungen)"
        - ethernet: "Netzwerk und Internet / Ethernet"
        - wifi: "Netzwerk und Internet / WLAN"
        - hotspot: "Netzwerk und Internet / Mobiler Hotspot"
        - vpn: "Netzwerk und Internet / VPN"
        - proxy: "Netzwerk und Internet / Proxy"
        - advanced_network: "Netzwerk und Internet / Erweiterte Netzwerkeinstellungen"
        - personalization: "Personalisierung"
        - background: "Personalisierung / Hintergrund"
        - colors: "Personalisierung / Farben"
        - themes: "Personalisierung / Designs"
        - lock_screen: "Personalisierung / Sperrbildschirm"
        - start: "Personalisierung / Start"
        - taskbar: "Personalisierung / Taskleiste"
        - apps: "Apps"
        - installed_apps: "Apps / Installierte Apps"
        - defaults: "Apps / Standard-Apps"
        - startup: "Apps / Autostart"
        - accounts: "Konten"
        - sign_in: "Konten / Anmeldeoptionen"
        - backup: "Konten / Windows-Sicherung"
        - passkeys: "Konten / Hauptschlüssel"
        - time_language: "Zeit und Sprache"
        - date_time: "Zeit und Sprache / Datum und Zeit"
        - language: "Zeit und Sprache / Sprache und Region"
        - typing: "Zeit und Sprache / Eingabe"
        - gaming: "Spielen"
        - accessibility: "Barrierefreiheit"
        - privacy: "Datenschutz und Sicherheit"
        - update: "Windows Update"
        - security: "System und Sicherheit"
        - maintenance: "System und Sicherheit / Sicherheit und Wartung"
        - firewall: "System und Sicherheit / Windows Defender Firewall"
        - powercfg: "System und Sicherheit / Energieoptionen"
        - bitlocker: "System und Sicherheit / BitLocker-Laufwerkverschlüsselung"
        - control_network: "Netzwerk und Internet (Systemsteuerung)"
        - sharing: "Netzwerk und Internet / Netzwerk- und Freigabecenter"
        - ncpa: "Netzwerk und Internet / Netzwerkverbindungen"
        - inetcpl: "Netzwerk und Internet / Internetoptionen"
        - hardware: "Hardware und Sound"
        - devmgmt: "Hardware und Sound / Geräte-Manager"
        - mmsys: "Hardware und Sound / Sound"
        - control_mouse: "Hardware und Sound / Maus"
        - control_keyboard: "Hardware und Sound / Tastatur"
        - joy: "Hardware und Sound / Gamecontroller"
        - programs: "Programme"
        - appwiz: "Programme / Programme und Features"
        - optionalfeatures: "Programme / Windows-Features aktivieren oder deaktivieren"
        - user_accounts: "Benutzerkonten"
        - credentials: "Benutzerkonten / Anmeldeinformationsverwaltung"
        - uac: "Benutzerkonten / Einstellungen der Benutzerkontensteuerung ändern"
        - appearance: "Darstellung und Anpassung"
        - explorer_options: "Darstellung und Anpassung / Explorer-Optionen"
        - desktop_icons: "Darstellung und Anpassung / Desktopsymboleinstellungen"
        - colorcpl: "Darstellung und Anpassung / Farbverwaltung"
        - clock_region: "Zeit und Region"
        - timedate: "Zeit und Region / Datum und Uhrzeit"
        - intl: "Zeit und Region / Region"
        - control_accessibility: "Erleichterte Bedienung"
        - tools: "Windows-Tools"
        - certmgr: "Windows-Tools / Zertifikate - Aktueller Benutzer"
        - certlm: "Windows-Tools / Zertifikate (Lokaler Computer)"
        - wf: "Windows-Tools / Windows Defender Firewall mit erweiterter Sicherheit"
        - compmgmt: "Computerverwaltung"
        - fsmgmt: "Computerverwaltung / Freigegebene Ordner"
        - lusrmgr: "Computerverwaltung / Lokale Benutzer und Gruppen"
        - wmimgmt: "Computerverwaltung / WMI-Steuerung"
        - diskmgmt: "Datenträgerverwaltung"
        - dfrgui: "Datenträgerverwaltung / Laufwerke defragmentieren und optimieren"
        - cleanmgr: "Datenträgerverwaltung / Datenträgerbereinigung"
        - recoverydrive: "Datenträgerverwaltung / Wiederherstellungslaufwerk"
        - services: "Dienste"
        - taskschd: "Dienste / Aufgabenplanung"
        - comexp: "Dienste / Komponentendienste"
        - eventvwr: "Ereignisanzeige"
        - perfmon: "Ereignisanzeige / Leistungsüberwachung"
        - resmon: "Ereignisanzeige / Ressourcenmonitor"
        - reliability: "Ereignisanzeige / Zuverlässigkeitsüberwachung"
        - msinfo32: "Ereignisanzeige / Systeminformationen"
        - mdsched: "Ereignisanzeige / Windows-Speicherdiagnose"
        - regedit: "Registrierungs-Editor"
        - msconfig: "Registrierungs-Editor / Systemkonfiguration"
        - gpedit: "Registrierungs-Editor / Editor für lokale Gruppenrichtlinien"
        - secpol: "Registrierungs-Editor / Lokale Sicherheitsrichtlinie"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Administrator)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Eingabeaufforderung"
        - run: "Ausführen"
        - taskmgr: "Task-Manager"
        - explorer: "Explorer"
        - desktop_folder: "Explorer / Desktop"
        - this_pc: "Explorer / Dieser PC"
        - personal: "Explorer / Persönlicher Ordner"
        - documents: "Explorer / Dokumente"
        - pictures: "Explorer / Bilder"
        - downloads: "Explorer / Downloads"
        - recycle_bin: "Explorer / Papierkorb"
        - search: "Suchen"
        - desktop: "Desktop"
      $options:pt-BR:
        - none: "Nenhum"
        - system: "Sistema"
        - display: "Sistema / Tela"
        - sound: "Sistema / Som"
        - power: "Sistema / Desligar"
        - storage: "Sistema / Armazenamento"
        - advanced_system: "Sistema / Avançado"
        - about: "Sistema / Sobre"
        - devices: "Bluetooth e dispositivos"
        - device_list: "Bluetooth e dispositivos / Dispositivos"
        - printers: "Bluetooth e dispositivos / Impressoras e scanners"
        - cameras: "Bluetooth e dispositivos / Câmeras"
        - mouse: "Bluetooth e dispositivos / Mouse"
        - keyboard: "Bluetooth e dispositivos / Teclado"
        - network: "Rede e Internet (Configurações)"
        - ethernet: "Rede e Internet / Ethernet"
        - wifi: "Rede e Internet / Wi-Fi"
        - hotspot: "Rede e Internet / Hotspot móvel"
        - vpn: "Rede e Internet / VPN"
        - proxy: "Rede e Internet / Proxy"
        - advanced_network: "Rede e Internet / Configurações avançadas de rede"
        - personalization: "Personalização"
        - background: "Personalização / Tela de fundo"
        - colors: "Personalização / Cores"
        - themes: "Personalização / Temas"
        - lock_screen: "Personalização / Tela de bloqueio"
        - start: "Personalização / Iniciar"
        - taskbar: "Personalização / Barra de Tarefas"
        - apps: "Aplicativos"
        - installed_apps: "Aplicativos / Aplicativos instalados"
        - defaults: "Aplicativos / Aplicativos padrão"
        - startup: "Aplicativos / Inicialização"
        - accounts: "Contas"
        - sign_in: "Contas / Opções de entrada"
        - backup: "Contas / Backup do Windows"
        - passkeys: "Contas / Chaves de acesso"
        - time_language: "Hora e idioma"
        - date_time: "Hora e idioma / Data e hora"
        - language: "Hora e idioma / Idioma e região"
        - typing: "Hora e idioma / Digitação"
        - gaming: "Jogos"
        - accessibility: "Acessibilidade"
        - privacy: "Privacidade e segurança"
        - update: "Windows Update"
        - security: "Sistema e Segurança"
        - maintenance: "Sistema e Segurança / Segurança e Manutenção"
        - firewall: "Sistema e Segurança / Windows Defender Firewall"
        - powercfg: "Sistema e Segurança / Opções de Energia"
        - bitlocker: "Sistema e Segurança / Criptografia de Unidade de Disco BitLocker"
        - control_network: "Rede e Internet (Painel de Controle)"
        - sharing: "Rede e Internet / Central de Rede e Compartilhamento"
        - ncpa: "Rede e Internet / Conexões de Rede"
        - inetcpl: "Rede e Internet / Opções da Internet"
        - hardware: "Hardware e Sons"
        - devmgmt: "Hardware e Sons / Gerenciador de Dispositivos"
        - mmsys: "Hardware e Sons / Som"
        - control_mouse: "Hardware e Sons / Mouse"
        - control_keyboard: "Hardware e Sons / Teclado"
        - joy: "Hardware e Sons / Controladores de Jogo"
        - programs: "Programas"
        - appwiz: "Programas / Programas e Recursos"
        - optionalfeatures: "Programas / Ativar ou desativar recursos do Windows"
        - user_accounts: "Contas de Usuário"
        - credentials: "Contas de Usuário / Gerenciador de Credenciais"
        - uac: "Contas de Usuário / Alterar configurações de Controle de Conta de Usuário"
        - appearance: "Aparência e Personalização"
        - explorer_options: "Aparência e Personalização / Opções do Explorador de Arquivos"
        - desktop_icons: "Aparência e Personalização / Configurações dos Ícones da Área de Trabalho"
        - colorcpl: "Aparência e Personalização / Gerenciamento de Cores"
        - clock_region: "Relógio e Região"
        - timedate: "Relógio e Região / Data e Hora"
        - intl: "Relógio e Região / Região"
        - control_accessibility: "Facilidade de Acesso"
        - tools: "Ferramentas do Windows"
        - certmgr: "Ferramentas do Windows / Certificados - Usuário Atual"
        - certlm: "Ferramentas do Windows / Certificados (computador local)"
        - wf: "Ferramentas do Windows / Windows Defender Firewall com Segurança Avançada"
        - compmgmt: "Gerenciamento do Computador"
        - fsmgmt: "Gerenciamento do Computador / Pastas compartilhadas"
        - lusrmgr: "Gerenciamento do Computador / Usuários e Grupos Locais"
        - wmimgmt: "Gerenciamento do Computador / Controle WMI"
        - diskmgmt: "Gerenciamento de Disco"
        - dfrgui: "Gerenciamento de Disco / Desfragmentar e Otimizar Unidades"
        - cleanmgr: "Gerenciamento de Disco / Limpeza de Disco"
        - recoverydrive: "Gerenciamento de Disco / Unidade de Recuperação"
        - services: "Serviços"
        - taskschd: "Serviços / Agendador de Tarefas"
        - comexp: "Serviços / Serviços de Componentes"
        - eventvwr: "Visualizador de Eventos"
        - perfmon: "Visualizador de Eventos / Monitor de Desempenho"
        - resmon: "Visualizador de Eventos / Monitor de Recursos"
        - reliability: "Visualizador de Eventos / Monitor de Confiabilidade"
        - msinfo32: "Visualizador de Eventos / Informações do sistema"
        - mdsched: "Visualizador de Eventos / Diagnóstico de Memória do Windows"
        - regedit: "Editor do Registro"
        - msconfig: "Editor do Registro / Configuração do Sistema"
        - gpedit: "Editor do Registro / Editor de Política de Grupo Local"
        - secpol: "Editor do Registro / Política de Segurança Local"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Administrador)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Prompt de Comando"
        - run: "Executar"
        - taskmgr: "Gerenciador de Tarefas"
        - explorer: "Explorador de Arquivos"
        - desktop_folder: "Explorador de Arquivos / Área de Trabalho"
        - this_pc: "Explorador de Arquivos / Este Computador"
        - personal: "Explorador de Arquivos / Pasta Pessoal"
        - documents: "Explorador de Arquivos / Documentos"
        - pictures: "Explorador de Arquivos / Imagens"
        - downloads: "Explorador de Arquivos / Downloads"
        - recycle_bin: "Explorador de Arquivos / Lixeira"
        - search: "Pesquisar"
        - desktop: "Área de Trabalho"
      $options:zh-CN:
        - none: "无"
        - system: "系统"
        - display: "系统 / 屏幕"
        - sound: "系统 / 声音"
        - power: "系统 / 电源"
        - storage: "系统 / 存储"
        - advanced_system: "系统 / 高级"
        - about: "系统 / 系统信息"
        - devices: "蓝牙和其他设备"
        - device_list: "蓝牙和其他设备 / 设备"
        - printers: "蓝牙和其他设备 / 打印机和扫描仪"
        - cameras: "蓝牙和其他设备 / 摄像头"
        - mouse: "蓝牙和其他设备 / 鼠标"
        - keyboard: "蓝牙和其他设备 / 键盘"
        - network: "网络和 Internet (设置)"
        - ethernet: "网络和 Internet / 以太网"
        - wifi: "网络和 Internet / WLAN"
        - hotspot: "网络和 Internet / 移动热点"
        - vpn: "网络和 Internet / VPN"
        - proxy: "网络和 Internet / 代理"
        - advanced_network: "网络和 Internet / 高级网络设置"
        - personalization: "个性化"
        - background: "个性化 / 背景"
        - colors: "个性化 / 颜色"
        - themes: "个性化 / 主题"
        - lock_screen: "个性化 / 锁屏界面"
        - start: "个性化 / 开始"
        - taskbar: "个性化 / 任务栏"
        - apps: "应用"
        - installed_apps: "应用 / 安装的应用"
        - defaults: "应用 / 默认应用"
        - startup: "应用 / 启动"
        - accounts: "帐户"
        - sign_in: "帐户 / 登录选项"
        - backup: "帐户 / Windows 备份"
        - passkeys: "帐户 / 通行密钥"
        - time_language: "时间和语言"
        - date_time: "时间和语言 / 日期和时间"
        - language: "时间和语言 / 语言和区域"
        - typing: "时间和语言 / 输入"
        - gaming: "游戏"
        - accessibility: "辅助功能"
        - privacy: "隐私和安全性"
        - update: "Windows 更新"
        - security: "系统和安全"
        - maintenance: "系统和安全 / 安全和维护"
        - firewall: "系统和安全 / Windows Defender 防火墙"
        - powercfg: "系统和安全 / 电源选项"
        - bitlocker: "系统和安全 / BitLocker 驱动器加密"
        - control_network: "网络和 Internet (控制面板)"
        - sharing: "网络和 Internet / 网络和共享中心"
        - ncpa: "网络和 Internet / 网络连接"
        - inetcpl: "网络和 Internet / Internet 选项"
        - hardware: "硬件和声音"
        - devmgmt: "硬件和声音 / 设备管理器"
        - mmsys: "硬件和声音 / 声音"
        - control_mouse: "硬件和声音 / 鼠标"
        - control_keyboard: "硬件和声音 / 键盘"
        - joy: "硬件和声音 / 游戏控制器"
        - programs: "程序"
        - appwiz: "程序 / 程序和功能"
        - optionalfeatures: "程序 / 启用或关闭 Windows 功能"
        - user_accounts: "用户帐户"
        - credentials: "用户帐户 / 凭据管理器"
        - uac: "用户帐户 / 更改用户帐户控制设置"
        - appearance: "外观和个性化"
        - explorer_options: "外观和个性化 / 文件资源管理器选项"
        - desktop_icons: "外观和个性化 / 桌面图标设置"
        - colorcpl: "外观和个性化 / 颜色管理"
        - clock_region: "时钟和区域"
        - timedate: "时钟和区域 / 日期和时间"
        - intl: "时钟和区域 / 区域"
        - control_accessibility: "轻松使用"
        - tools: "Windows 工具"
        - certmgr: "Windows 工具 / 证书 - 当前用户"
        - certlm: "Windows 工具 / 证书(本地计算机)"
        - wf: "Windows 工具 / 高级安全 Windows Defender 防火墙"
        - compmgmt: "计算机管理"
        - fsmgmt: "计算机管理 / 共享文件夹"
        - lusrmgr: "计算机管理 / 本地用户和组"
        - wmimgmt: "计算机管理 / WMI 控件"
        - diskmgmt: "磁盘管理"
        - dfrgui: "磁盘管理 / 碎片整理和优化驱动器"
        - cleanmgr: "磁盘管理 / 磁盘清理"
        - recoverydrive: "磁盘管理 / 恢复驱动器"
        - services: "服务"
        - taskschd: "服务 / 任务计划程序"
        - comexp: "服务 / 组件服务"
        - eventvwr: "事件查看器"
        - perfmon: "事件查看器 / 性能监视器"
        - resmon: "事件查看器 / 资源监视器"
        - reliability: "事件查看器 / 可靠性监视程序"
        - msinfo32: "事件查看器 / 系统信息"
        - mdsched: "事件查看器 / Windows 内存诊断"
        - regedit: "注册表编辑器"
        - msconfig: "注册表编辑器 / 系统配置"
        - gpedit: "注册表编辑器 / 本地组策略编辑器"
        - secpol: "注册表编辑器 / 本地安全策略"
        - terminal: "终端"
        - terminal_admin: "终端 / 终端管理员"
        - powershell: "终端 / Windows PowerShell"
        - cmd: "终端 / 命令提示符"
        - run: "运行"
        - taskmgr: "任务管理器"
        - explorer: "文件资源管理器"
        - desktop_folder: "文件资源管理器 / 桌面"
        - this_pc: "文件资源管理器 / 此电脑"
        - personal: "文件资源管理器 / 个人文件夹"
        - documents: "文件资源管理器 / 文档"
        - pictures: "文件资源管理器 / 图片"
        - downloads: "文件资源管理器 / 下载"
        - recycle_bin: "文件资源管理器 / 回收站"
        - search: "搜索"
        - desktop: "桌面"
    - name: ""
      $name: "Display name"
      $name:ru-RU: "Видимое имя"
      $name:es-ES: "Nombre visible"
      $name:de-DE: "Anzeigename"
      $name:pt-BR: "Nome de exibição"
      $name:zh-CN: "显示名称"
      $description: "The first & before a letter or digit assigns the quick launch key"
      $description:ru-RU: "Первый знак & перед буквой или цифрой назначает клавишу быстрого запуска"
      $description:es-ES: "El primer signo & antes de una letra o un dígito asigna la tecla de acceso"
      $description:de-DE: "Das erste & vor einem Buchstaben oder einer Ziffer legt die Zugriffstaste fest"
      $description:pt-BR: "O primeiro & antes de uma letra ou de um dígito define a tecla de acesso"
      $description:zh-CN: "第一个位于字母或数字前的 & 用于指定访问键"
    - icon: ""
      $name: "Icon"
      $name:ru-RU: "Значок"
      $name:es-ES: "Icono"
      $name:de-DE: "Symbol"
      $name:pt-BR: "Ícone"
      $name:zh-CN: "图标"
      $description: "System names, codes and file paths are supported\nauto — use the command type\nexplorer — icon from File Explorer\nnone — hide the icon"
      $description:ru-RU: "Поддерживаются системные имена, коды и пути к файлам\nauto — назначение по типу команды\nexplorer — иконка из Проводника\nnone — отображение без значка"
      $description:es-ES: "Se admiten nombres del sistema, códigos y rutas de archivos\nauto — según el tipo de comando\nexplorer — icono del Explorador de archivos\nnone — sin icono"
      $description:de-DE: "Systemnamen, Codes und Dateipfade werden unterstützt\nauto — nach Befehlstyp\nexplorer — Symbol aus dem Explorer\nnone — ohne Symbol"
      $description:pt-BR: "Aceita nomes do sistema, códigos e caminhos de arquivos\nauto — pelo tipo de comando\nexplorer — ícone do Explorador de Arquivos\nnone — sem ícone"
      $description:zh-CN: "支持系统名称、代码和文件路径\nauto — 根据命令类型选择\nexplorer — 使用文件资源管理器图标\nnone — 不显示图标"
  $name: " "
- additionalEnabled: true
  $name: "Additional commands"
  $name:ru-RU: "Дополнительные команды"
  $name:es-ES: "Comandos adicionales"
  $name:de-DE: "Zusätzliche Befehle"
  $name:pt-BR: "Comandos adicionais"
  $name:zh-CN: "附加命令"
  $description: "Custom menu items, programs, links and documents"
  $description:ru-RU: "Пользовательские пункты меню, программы, ссылки и документы"
  $description:es-ES: "Elementos de menú personalizados, programas, enlaces y documentos"
  $description:de-DE: "Eigene Menüeinträge, Programme, Links und Dokumente"
  $description:pt-BR: "Itens de menu personalizados, programas, links e documentos"
  $description:zh-CN: "自定义菜单项、程序、链接和文档"
- additional:
  - - id: ""
      $name: "Identifier"
      $name:ru-RU: "Идентификатор"
      $name:es-ES: "Identificador"
      $name:de-DE: "Kennung"
      $name:pt-BR: "Identificador"
      $name:zh-CN: "标识符"
      $description: "Unique command name for use in settings"
      $description:ru-RU: "Уникальное имя команды для использования в настройках"
      $description:es-ES: "Nombre único del comando para usar en la configuración"
      $description:de-DE: "Eindeutiger Befehlsname zur Verwendung in den Einstellungen"
      $description:pt-BR: "Nome exclusivo do comando para uso nas configurações"
      $description:zh-CN: "在设置中使用的唯一命令名称"
    - name: ""
      $name: "Display name"
      $name:ru-RU: "Видимое имя"
      $name:es-ES: "Nombre visible"
      $name:de-DE: "Anzeigename"
      $name:pt-BR: "Nome de exibição"
      $name:zh-CN: "显示名称"
      $description: "The first & before a letter or digit assigns the quick launch key"
      $description:ru-RU: "Первый знак & перед буквой или цифрой назначает клавишу быстрого запуска"
      $description:es-ES: "El primer signo & antes de una letra o un dígito asigna la tecla de acceso"
      $description:de-DE: "Das erste & vor einem Buchstaben oder einer Ziffer legt die Zugriffstaste fest"
      $description:pt-BR: "O primeiro & antes de uma letra ou de um dígito define a tecla de acesso"
      $description:zh-CN: "第一个位于字母或数字前的 & 用于指定访问键"
    - icon: auto
      $name: "Icon"
      $name:ru-RU: "Значок"
      $name:es-ES: "Icono"
      $name:de-DE: "Symbol"
      $name:pt-BR: "Ícone"
      $name:zh-CN: "图标"
      $description: "System names, codes and file paths are supported\nauto — use the command type\nexplorer — icon from File Explorer\nnone — hide the icon"
      $description:ru-RU: "Поддерживаются системные имена, коды и пути к файлам\nauto — назначение по типу команды\nexplorer — иконка из Проводника\nnone — отображение без значка"
      $description:es-ES: "Se admiten nombres del sistema, códigos y rutas de archivos\nauto — según el tipo de comando\nexplorer — icono del Explorador de archivos\nnone — sin icono"
      $description:de-DE: "Systemnamen, Codes und Dateipfade werden unterstützt\nauto — nach Befehlstyp\nexplorer — Symbol aus dem Explorer\nnone — ohne Symbol"
      $description:pt-BR: "Aceita nomes do sistema, códigos e caminhos de arquivos\nauto — pelo tipo de comando\nexplorer — ícone do Explorador de Arquivos\nnone — sem ícone"
      $description:zh-CN: "支持系统名称、代码和文件路径\nauto — 根据命令类型选择\nexplorer — 使用文件资源管理器图标\nnone — 不显示图标"
    - command:
      - path: ""
        $name: "Path"
        $name:ru-RU: "Путь"
        $name:es-ES: "Ruta"
        $name:de-DE: "Pfad"
        $name:pt-BR: "Caminho"
        $name:zh-CN: "路径"
      - arguments: ""
        $name: "Arguments"
        $name:ru-RU: "Аргументы"
        $name:es-ES: "Argumentos"
        $name:de-DE: "Argumente"
        $name:pt-BR: "Argumentos"
        $name:zh-CN: "参数"
      - directory: ""
        $name: "Working directory"
        $name:ru-RU: "Рабочая папка"
        $name:es-ES: "Carpeta de trabajo"
        $name:de-DE: "Arbeitsordner"
        $name:pt-BR: "Pasta de trabalho"
        $name:zh-CN: "工作目录"
      $name: "Command"
      $name:ru-RU: "Команда"
      $name:es-ES: "Comando"
      $name:de-DE: "Befehl"
      $name:pt-BR: "Comando"
      $name:zh-CN: "命令"
  $name: " "
- placementEnabled: true
  $name: "Placement"
  $name:ru-RU: "Расположение"
  $name:es-ES: "Ubicación"
  $name:de-DE: "Anordnung"
  $name:pt-BR: "Posição"
  $name:zh-CN: "位置"
  $description: "Change the default position of built-in and additional commands"
  $description:ru-RU: "Изменение предустановленного положения основных и дополнительных команд"
  $description:es-ES: "Cambiar la posición predeterminada de los comandos predefinidos y adicionales"
  $description:de-DE: "Standardposition der integrierten und zusätzlichen Befehle ändern"
  $description:pt-BR: "Alterar a posição padrão dos comandos predefinidos e adicionais"
  $description:zh-CN: "更改内置命令和附加命令的默认位置"
- placement:
  - - item: none
      $name: "Built-in command"
      $name:ru-RU: "Предустановленная команда"
      $name:es-ES: "Comando predefinido"
      $name:de-DE: "Integrierter Befehl"
      $name:pt-BR: "Comando predefinido"
      $name:zh-CN: "内置命令"
      $description: "The selection is ignored if an additional command identifier is specified"
      $description:ru-RU: "Выбранный пункт игнорируется, если указан идентификатор дополнительной команды"
      $description:es-ES: "La selección se ignora si se indica el identificador de un comando adicional"
      $description:de-DE: "Bei Angabe einer Kennung für einen zusätzlichen Befehl wird die Auswahl ignoriert"
      $description:pt-BR: "A seleção é ignorada quando há um identificador de comando adicional"
      $description:zh-CN: "指定附加命令标识符后，将忽略所选项"
      $options:
        - none: "None"
        - system: "System"
        - display: "System / Display"
        - sound: "System / Sound"
        - power: "System / Power"
        - storage: "System / Storage"
        - advanced_system: "System / Advanced"
        - about: "System / About"
        - devices: "Bluetooth & devices"
        - device_list: "Bluetooth & devices / Devices"
        - printers: "Bluetooth & devices / Printers & scanners"
        - cameras: "Bluetooth & devices / Cameras"
        - mouse: "Bluetooth & devices / Mouse"
        - keyboard: "Bluetooth & devices / Keyboard"
        - network: "Network & internet"
        - ethernet: "Network & internet / Ethernet"
        - wifi: "Network & internet / Wi-Fi"
        - hotspot: "Network & internet / Mobile hotspot"
        - vpn: "Network & internet / VPN"
        - proxy: "Network & internet / Proxy"
        - advanced_network: "Network & internet / Advanced network settings"
        - personalization: "Personalization"
        - background: "Personalization / Background"
        - colors: "Personalization / Colors"
        - themes: "Personalization / Themes"
        - lock_screen: "Personalization / Lock screen"
        - start: "Personalization / Start"
        - taskbar: "Personalization / Taskbar"
        - apps: "Apps"
        - installed_apps: "Apps / Installed apps"
        - defaults: "Apps / Default apps"
        - startup: "Apps / Startup"
        - accounts: "Accounts"
        - sign_in: "Accounts / Sign-in options"
        - backup: "Accounts / Windows Backup"
        - passkeys: "Accounts / Passkeys"
        - time_language: "Time & language"
        - date_time: "Time & language / Date & time"
        - language: "Time & language / Language & region"
        - typing: "Time & language / Typing"
        - gaming: "Gaming"
        - accessibility: "Accessibility"
        - privacy: "Privacy & security"
        - update: "Windows Update"
        - security: "System and Security"
        - maintenance: "System and Security / Security and Maintenance"
        - firewall: "System and Security / Windows Defender Firewall"
        - powercfg: "System and Security / Power Options"
        - bitlocker: "System and Security / BitLocker Drive Encryption"
        - control_network: "Network and Internet"
        - sharing: "Network and Internet / Network and Sharing Center"
        - ncpa: "Network and Internet / Network Connections"
        - inetcpl: "Network and Internet / Internet Options"
        - hardware: "Hardware and Sound"
        - devmgmt: "Hardware and Sound / Device Manager"
        - mmsys: "Hardware and Sound / Sound"
        - control_mouse: "Hardware and Sound / Mouse"
        - control_keyboard: "Hardware and Sound / Keyboard"
        - joy: "Hardware and Sound / Game Controllers"
        - programs: "Programs"
        - appwiz: "Programs / Programs and Features"
        - optionalfeatures: "Programs / Turn Windows features on or off"
        - user_accounts: "User Accounts"
        - credentials: "User Accounts / Credential Manager"
        - uac: "User Accounts / Change User Account Control settings"
        - appearance: "Appearance and Personalization"
        - explorer_options: "Appearance and Personalization / File Explorer Options"
        - desktop_icons: "Appearance and Personalization / Desktop Icon Settings"
        - colorcpl: "Appearance and Personalization / Color Management"
        - clock_region: "Clock and Region"
        - timedate: "Clock and Region / Date and Time"
        - intl: "Clock and Region / Region"
        - control_accessibility: "Ease of Access"
        - tools: "Windows Tools"
        - certmgr: "Windows Tools / Certificates - Current User"
        - certlm: "Windows Tools / Certificates (Local Computer)"
        - wf: "Windows Tools / Windows Defender Firewall with Advanced Security"
        - compmgmt: "Computer Management"
        - fsmgmt: "Computer Management / Shared Folders"
        - lusrmgr: "Computer Management / Local Users and Groups"
        - wmimgmt: "Computer Management / WMI Control"
        - diskmgmt: "Disk Management"
        - dfrgui: "Disk Management / Defragment and Optimize Drives"
        - cleanmgr: "Disk Management / Disk Cleanup"
        - recoverydrive: "Disk Management / Recovery Drive"
        - services: "Services"
        - taskschd: "Services / Task Scheduler"
        - comexp: "Services / Component Services"
        - eventvwr: "Event Viewer"
        - perfmon: "Event Viewer / Performance Monitor"
        - resmon: "Event Viewer / Resource Monitor"
        - reliability: "Event Viewer / Reliability Monitor"
        - msinfo32: "Event Viewer / System Information"
        - mdsched: "Event Viewer / Windows Memory Diagnostic"
        - regedit: "Registry Editor"
        - msconfig: "Registry Editor / System Configuration"
        - gpedit: "Registry Editor / Local Group Policy Editor"
        - secpol: "Registry Editor / Local Security Policy"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Admin)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Command Prompt"
        - run: "Run"
        - taskmgr: "Task Manager"
        - explorer: "File Explorer"
        - desktop_folder: "File Explorer / Desktop"
        - this_pc: "File Explorer / This PC"
        - personal: "File Explorer / Personal Folder"
        - documents: "File Explorer / Documents"
        - pictures: "File Explorer / Pictures"
        - downloads: "File Explorer / Downloads"
        - recycle_bin: "File Explorer / Recycle Bin"
        - search: "Search"
        - desktop: "Desktop"
      $options:ru-RU:
        - none: "Нет"
        - system: "Система"
        - display: "Система / Дисплей"
        - sound: "Система / Звук"
        - power: "Система / Питание"
        - storage: "Система / Память"
        - advanced_system: "Система / Дополнительно"
        - about: "Система / О системе"
        - devices: "Bluetooth и устройства"
        - device_list: "Bluetooth и устройства / Устройства"
        - printers: "Bluetooth и устройства / Принтеры и сканеры"
        - cameras: "Bluetooth и устройства / Камеры"
        - mouse: "Bluetooth и устройства / Мышь"
        - keyboard: "Bluetooth и устройства / Клавиатура"
        - network: "Сеть и Интернет (Параметры)"
        - ethernet: "Сеть и Интернет / Ethernet"
        - wifi: "Сеть и Интернет / Wi-Fi"
        - hotspot: "Сеть и Интернет / Мобильный хот-спот"
        - vpn: "Сеть и Интернет / VPN"
        - proxy: "Сеть и Интернет / Прокси-сервер"
        - advanced_network: "Сеть и Интернет / Дополнительные сетевые параметры"
        - personalization: "Персонализация"
        - background: "Персонализация / Фон"
        - colors: "Персонализация / Цвета"
        - themes: "Персонализация / Темы"
        - lock_screen: "Персонализация / Экран блокировки"
        - start: "Персонализация / Пуск"
        - taskbar: "Персонализация / Панель задач"
        - apps: "Приложения"
        - installed_apps: "Приложения / Установленные приложения"
        - defaults: "Приложения / Приложения по умолчанию"
        - startup: "Приложения / Автозагрузка"
        - accounts: "Учетные записи"
        - sign_in: "Учетные записи / Варианты входа"
        - backup: "Учетные записи / Архивация Windows"
        - passkeys: "Учетные записи / Ключи доступа"
        - time_language: "Время и язык"
        - date_time: "Время и язык / Дата и время"
        - language: "Время и язык / Язык и регион"
        - typing: "Время и язык / Ввод"
        - gaming: "Игры"
        - accessibility: "Специальные возможности (Параметры)"
        - privacy: "Конфиденциальность и защита"
        - update: "Центр обновления Windows"
        - security: "Система и безопасность"
        - maintenance: "Система и безопасность / Центр безопасности и обслуживания"
        - firewall: "Система и безопасность / Брандмауэр Защитника Windows"
        - powercfg: "Система и безопасность / Электропитание"
        - bitlocker: "Система и безопасность / Шифрование диска BitLocker"
        - control_network: "Сеть и Интернет (Панель управления)"
        - sharing: "Сеть и Интернет / Центр управления сетями и общим доступом"
        - ncpa: "Сеть и Интернет / Сетевые подключения"
        - inetcpl: "Сеть и Интернет / Свойства браузера"
        - hardware: "Оборудование и звук"
        - devmgmt: "Оборудование и звук / Диспетчер устройств"
        - mmsys: "Оборудование и звук / Звук"
        - control_mouse: "Оборудование и звук / Мышь"
        - control_keyboard: "Оборудование и звук / Клавиатура"
        - joy: "Оборудование и звук / Игровые устройства"
        - programs: "Программы"
        - appwiz: "Программы / Программы и компоненты"
        - optionalfeatures: "Программы / Включение или отключение компонентов Windows"
        - user_accounts: "Учетные записи пользователей"
        - credentials: "Учетные записи пользователей / Диспетчер учетных данных"
        - uac: "Учетные записи пользователей / Изменение параметров контроля учетных записей"
        - appearance: "Оформление и персонализация"
        - explorer_options: "Оформление и персонализация / Параметры Проводника"
        - desktop_icons: "Оформление и персонализация / Параметры значков рабочего стола"
        - colorcpl: "Оформление и персонализация / Управление цветом"
        - clock_region: "Часы и регион"
        - timedate: "Часы и регион / Дата и время"
        - intl: "Часы и регион / Региональные стандарты"
        - control_accessibility: "Специальные возможности (Панель управления)"
        - tools: "Инструменты Windows"
        - certmgr: "Инструменты Windows / Сертификаты - текущий пользователь"
        - certlm: "Инструменты Windows / Сертификаты (локальный компьютер)"
        - wf: "Инструменты Windows / Монитор брандмауэра Защитника Windows в режиме повышенной безопасности"
        - compmgmt: "Управление компьютером"
        - fsmgmt: "Управление компьютером / Общие папки"
        - lusrmgr: "Управление компьютером / Локальные пользователи и группы"
        - wmimgmt: "Управление компьютером / Управляющий элемент WMI"
        - diskmgmt: "Управление дисками"
        - dfrgui: "Управление дисками / Оптимизация дисков"
        - cleanmgr: "Управление дисками / Очистка диска"
        - recoverydrive: "Управление дисками / Диск восстановления"
        - services: "Службы"
        - taskschd: "Службы / Планировщик задач"
        - comexp: "Службы / Службы компонентов"
        - eventvwr: "Просмотр событий"
        - perfmon: "Просмотр событий / Системный монитор"
        - resmon: "Просмотр событий / Монитор ресурсов"
        - reliability: "Просмотр событий / Монитор стабильности системы"
        - msinfo32: "Просмотр событий / Сведения о системе"
        - mdsched: "Просмотр событий / Средство проверки памяти Windows"
        - regedit: "Редактор реестра"
        - msconfig: "Редактор реестра / Конфигурация системы"
        - gpedit: "Редактор реестра / Редактор локальной групповой политики"
        - secpol: "Редактор реестра / Локальная политика безопасности"
        - terminal: "Терминал"
        - terminal_admin: "Терминал / Терминал (Администратор)"
        - powershell: "Терминал / Windows PowerShell"
        - cmd: "Терминал / Командная строка"
        - run: "Выполнить"
        - taskmgr: "Диспетчер задач"
        - explorer: "Проводник"
        - desktop_folder: "Проводник / Рабочий стол"
        - this_pc: "Проводник / Этот компьютер"
        - personal: "Проводник / Личная папка"
        - documents: "Проводник / Документы"
        - pictures: "Проводник / Изображения"
        - downloads: "Проводник / Загрузки"
        - recycle_bin: "Проводник / Корзина"
        - search: "Найти"
        - desktop: "Рабочий стол"
      $options:es-ES:
        - none: "Ninguno"
        - system: "Sistema"
        - display: "Sistema / Pantalla"
        - sound: "Sistema / Sonido"
        - power: "Sistema / Inicio/Apagado"
        - storage: "Sistema / Almacenamiento"
        - advanced_system: "Sistema / Avanzado"
        - about: "Sistema / Información"
        - devices: "Bluetooth y dispositivos"
        - device_list: "Bluetooth y dispositivos / Dispositivos"
        - printers: "Bluetooth y dispositivos / Impresoras y escáneres"
        - cameras: "Bluetooth y dispositivos / Cámaras"
        - mouse: "Bluetooth y dispositivos / Mouse"
        - keyboard: "Bluetooth y dispositivos / Teclado"
        - network: "Red e Internet"
        - ethernet: "Red e Internet / Ethernet"
        - wifi: "Red e Internet / Wi-Fi"
        - hotspot: "Red e Internet / Zona con cobertura inalámbrica móvil"
        - vpn: "Red e Internet / VPN"
        - proxy: "Red e Internet / Proxy"
        - advanced_network: "Red e Internet / Configuración de red avanzada"
        - personalization: "Personalización"
        - background: "Personalización / Fondo"
        - colors: "Personalización / Colores"
        - themes: "Personalización / Temas"
        - lock_screen: "Personalización / Pantalla de bloqueo"
        - start: "Personalización / Inicio"
        - taskbar: "Personalización / Barra de tareas"
        - apps: "Aplicaciones"
        - installed_apps: "Aplicaciones / Aplicaciones instaladas"
        - defaults: "Aplicaciones / Aplicaciones predeterminadas"
        - startup: "Aplicaciones / Inicio"
        - accounts: "Cuentas"
        - sign_in: "Cuentas / Opciones de inicio de sesión"
        - backup: "Cuentas / Copias de seguridad de Windows"
        - passkeys: "Cuentas / Claves de acceso"
        - time_language: "Hora e idioma"
        - date_time: "Hora e idioma / Fecha y hora"
        - language: "Hora e idioma / Idioma y región"
        - typing: "Hora e idioma / Escritura"
        - gaming: "Juegos"
        - accessibility: "Accesibilidad (Configuración)"
        - privacy: "Privacidad y seguridad"
        - update: "Windows Update"
        - security: "Sistema y seguridad"
        - maintenance: "Sistema y seguridad / Seguridad y mantenimiento"
        - firewall: "Sistema y seguridad / Firewall de Windows Defender"
        - powercfg: "Sistema y seguridad / Opciones de energía"
        - bitlocker: "Sistema y seguridad / Cifrado de unidad BitLocker"
        - control_network: "Redes e Internet"
        - sharing: "Redes e Internet / Centro de redes y recursos compartidos"
        - ncpa: "Redes e Internet / Conexiones de red"
        - inetcpl: "Redes e Internet / Opciones de Internet"
        - hardware: "Hardware y sonido"
        - devmgmt: "Hardware y sonido / Administrador de dispositivos"
        - mmsys: "Hardware y sonido / Sonido"
        - control_mouse: "Hardware y sonido / Mouse"
        - control_keyboard: "Hardware y sonido / Teclado"
        - joy: "Hardware y sonido / Dispositivos de juego"
        - programs: "Programas"
        - appwiz: "Programas / Programas y características"
        - optionalfeatures: "Programas / Activar o desactivar las características de Windows"
        - user_accounts: "Cuentas de usuario"
        - credentials: "Cuentas de usuario / Administrador de credenciales"
        - uac: "Cuentas de usuario / Cambiar configuración de Control de cuentas de usuario"
        - appearance: "Apariencia y personalización"
        - explorer_options: "Apariencia y personalización / Opciones del Explorador de archivos"
        - desktop_icons: "Apariencia y personalización / Configuración de iconos de escritorio"
        - colorcpl: "Apariencia y personalización / Administración del color"
        - clock_region: "Reloj y región"
        - timedate: "Reloj y región / Fecha y hora"
        - intl: "Reloj y región / Región"
        - control_accessibility: "Accesibilidad (Panel de control)"
        - tools: "Herramientas de Windows"
        - certmgr: "Herramientas de Windows / Certificados: usuario actual"
        - certlm: "Herramientas de Windows / Certificados (equipo local)"
        - wf: "Herramientas de Windows / Windows Defender Firewall con seguridad avanzada"
        - compmgmt: "Administración de equipos"
        - fsmgmt: "Administración de equipos / Carpetas compartidas"
        - lusrmgr: "Administración de equipos / Usuarios y grupos locales"
        - wmimgmt: "Administración de equipos / Control WMI"
        - diskmgmt: "Administración de discos"
        - dfrgui: "Administración de discos / Desfragmentar y optimizar unidades"
        - cleanmgr: "Administración de discos / Liberador de espacio en disco"
        - recoverydrive: "Administración de discos / Unidad de recuperación"
        - services: "Servicios"
        - taskschd: "Servicios / Programador de tareas"
        - comexp: "Servicios / Servicios de componentes"
        - eventvwr: "Visor de eventos"
        - perfmon: "Visor de eventos / Monitor de rendimiento"
        - resmon: "Visor de eventos / Monitor de recursos"
        - reliability: "Visor de eventos / Monitor de confiabilidad"
        - msinfo32: "Visor de eventos / Información del sistema"
        - mdsched: "Visor de eventos / Diagnóstico de memoria de Windows"
        - regedit: "Editor del Registro"
        - msconfig: "Editor del Registro / Configuración del sistema"
        - gpedit: "Editor del Registro / Editor de directivas de grupo local"
        - secpol: "Editor del Registro / Directiva de seguridad local"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Administrador)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Símbolo del sistema"
        - run: "Ejecutar"
        - taskmgr: "Administrador de tareas"
        - explorer: "Explorador de archivos"
        - desktop_folder: "Explorador de archivos / Escritorio"
        - this_pc: "Explorador de archivos / Este equipo"
        - personal: "Explorador de archivos / Carpeta personal"
        - documents: "Explorador de archivos / Documentos"
        - pictures: "Explorador de archivos / Imágenes"
        - downloads: "Explorador de archivos / Descargas"
        - recycle_bin: "Explorador de archivos / Papelera de reciclaje"
        - search: "Buscar"
        - desktop: "Escritorio"
      $options:de-DE:
        - none: "Keiner"
        - system: "System"
        - display: "System / Bildschirm"
        - sound: "System / Sound"
        - power: "System / Leistung"
        - storage: "System / Speicher"
        - advanced_system: "System / Erweitert"
        - about: "System / Info"
        - devices: "Bluetooth und Geräte"
        - device_list: "Bluetooth und Geräte / Geräte"
        - printers: "Bluetooth und Geräte / Drucker und Scanner"
        - cameras: "Bluetooth und Geräte / Kameras"
        - mouse: "Bluetooth und Geräte / Maus"
        - keyboard: "Bluetooth und Geräte / Tastatur"
        - network: "Netzwerk und Internet (Einstellungen)"
        - ethernet: "Netzwerk und Internet / Ethernet"
        - wifi: "Netzwerk und Internet / WLAN"
        - hotspot: "Netzwerk und Internet / Mobiler Hotspot"
        - vpn: "Netzwerk und Internet / VPN"
        - proxy: "Netzwerk und Internet / Proxy"
        - advanced_network: "Netzwerk und Internet / Erweiterte Netzwerkeinstellungen"
        - personalization: "Personalisierung"
        - background: "Personalisierung / Hintergrund"
        - colors: "Personalisierung / Farben"
        - themes: "Personalisierung / Designs"
        - lock_screen: "Personalisierung / Sperrbildschirm"
        - start: "Personalisierung / Start"
        - taskbar: "Personalisierung / Taskleiste"
        - apps: "Apps"
        - installed_apps: "Apps / Installierte Apps"
        - defaults: "Apps / Standard-Apps"
        - startup: "Apps / Autostart"
        - accounts: "Konten"
        - sign_in: "Konten / Anmeldeoptionen"
        - backup: "Konten / Windows-Sicherung"
        - passkeys: "Konten / Hauptschlüssel"
        - time_language: "Zeit und Sprache"
        - date_time: "Zeit und Sprache / Datum und Zeit"
        - language: "Zeit und Sprache / Sprache und Region"
        - typing: "Zeit und Sprache / Eingabe"
        - gaming: "Spielen"
        - accessibility: "Barrierefreiheit"
        - privacy: "Datenschutz und Sicherheit"
        - update: "Windows Update"
        - security: "System und Sicherheit"
        - maintenance: "System und Sicherheit / Sicherheit und Wartung"
        - firewall: "System und Sicherheit / Windows Defender Firewall"
        - powercfg: "System und Sicherheit / Energieoptionen"
        - bitlocker: "System und Sicherheit / BitLocker-Laufwerkverschlüsselung"
        - control_network: "Netzwerk und Internet (Systemsteuerung)"
        - sharing: "Netzwerk und Internet / Netzwerk- und Freigabecenter"
        - ncpa: "Netzwerk und Internet / Netzwerkverbindungen"
        - inetcpl: "Netzwerk und Internet / Internetoptionen"
        - hardware: "Hardware und Sound"
        - devmgmt: "Hardware und Sound / Geräte-Manager"
        - mmsys: "Hardware und Sound / Sound"
        - control_mouse: "Hardware und Sound / Maus"
        - control_keyboard: "Hardware und Sound / Tastatur"
        - joy: "Hardware und Sound / Gamecontroller"
        - programs: "Programme"
        - appwiz: "Programme / Programme und Features"
        - optionalfeatures: "Programme / Windows-Features aktivieren oder deaktivieren"
        - user_accounts: "Benutzerkonten"
        - credentials: "Benutzerkonten / Anmeldeinformationsverwaltung"
        - uac: "Benutzerkonten / Einstellungen der Benutzerkontensteuerung ändern"
        - appearance: "Darstellung und Anpassung"
        - explorer_options: "Darstellung und Anpassung / Explorer-Optionen"
        - desktop_icons: "Darstellung und Anpassung / Desktopsymboleinstellungen"
        - colorcpl: "Darstellung und Anpassung / Farbverwaltung"
        - clock_region: "Zeit und Region"
        - timedate: "Zeit und Region / Datum und Uhrzeit"
        - intl: "Zeit und Region / Region"
        - control_accessibility: "Erleichterte Bedienung"
        - tools: "Windows-Tools"
        - certmgr: "Windows-Tools / Zertifikate - Aktueller Benutzer"
        - certlm: "Windows-Tools / Zertifikate (Lokaler Computer)"
        - wf: "Windows-Tools / Windows Defender Firewall mit erweiterter Sicherheit"
        - compmgmt: "Computerverwaltung"
        - fsmgmt: "Computerverwaltung / Freigegebene Ordner"
        - lusrmgr: "Computerverwaltung / Lokale Benutzer und Gruppen"
        - wmimgmt: "Computerverwaltung / WMI-Steuerung"
        - diskmgmt: "Datenträgerverwaltung"
        - dfrgui: "Datenträgerverwaltung / Laufwerke defragmentieren und optimieren"
        - cleanmgr: "Datenträgerverwaltung / Datenträgerbereinigung"
        - recoverydrive: "Datenträgerverwaltung / Wiederherstellungslaufwerk"
        - services: "Dienste"
        - taskschd: "Dienste / Aufgabenplanung"
        - comexp: "Dienste / Komponentendienste"
        - eventvwr: "Ereignisanzeige"
        - perfmon: "Ereignisanzeige / Leistungsüberwachung"
        - resmon: "Ereignisanzeige / Ressourcenmonitor"
        - reliability: "Ereignisanzeige / Zuverlässigkeitsüberwachung"
        - msinfo32: "Ereignisanzeige / Systeminformationen"
        - mdsched: "Ereignisanzeige / Windows-Speicherdiagnose"
        - regedit: "Registrierungs-Editor"
        - msconfig: "Registrierungs-Editor / Systemkonfiguration"
        - gpedit: "Registrierungs-Editor / Editor für lokale Gruppenrichtlinien"
        - secpol: "Registrierungs-Editor / Lokale Sicherheitsrichtlinie"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Administrator)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Eingabeaufforderung"
        - run: "Ausführen"
        - taskmgr: "Task-Manager"
        - explorer: "Explorer"
        - desktop_folder: "Explorer / Desktop"
        - this_pc: "Explorer / Dieser PC"
        - personal: "Explorer / Persönlicher Ordner"
        - documents: "Explorer / Dokumente"
        - pictures: "Explorer / Bilder"
        - downloads: "Explorer / Downloads"
        - recycle_bin: "Explorer / Papierkorb"
        - search: "Suchen"
        - desktop: "Desktop"
      $options:pt-BR:
        - none: "Nenhum"
        - system: "Sistema"
        - display: "Sistema / Tela"
        - sound: "Sistema / Som"
        - power: "Sistema / Desligar"
        - storage: "Sistema / Armazenamento"
        - advanced_system: "Sistema / Avançado"
        - about: "Sistema / Sobre"
        - devices: "Bluetooth e dispositivos"
        - device_list: "Bluetooth e dispositivos / Dispositivos"
        - printers: "Bluetooth e dispositivos / Impressoras e scanners"
        - cameras: "Bluetooth e dispositivos / Câmeras"
        - mouse: "Bluetooth e dispositivos / Mouse"
        - keyboard: "Bluetooth e dispositivos / Teclado"
        - network: "Rede e Internet (Configurações)"
        - ethernet: "Rede e Internet / Ethernet"
        - wifi: "Rede e Internet / Wi-Fi"
        - hotspot: "Rede e Internet / Hotspot móvel"
        - vpn: "Rede e Internet / VPN"
        - proxy: "Rede e Internet / Proxy"
        - advanced_network: "Rede e Internet / Configurações avançadas de rede"
        - personalization: "Personalização"
        - background: "Personalização / Tela de fundo"
        - colors: "Personalização / Cores"
        - themes: "Personalização / Temas"
        - lock_screen: "Personalização / Tela de bloqueio"
        - start: "Personalização / Iniciar"
        - taskbar: "Personalização / Barra de Tarefas"
        - apps: "Aplicativos"
        - installed_apps: "Aplicativos / Aplicativos instalados"
        - defaults: "Aplicativos / Aplicativos padrão"
        - startup: "Aplicativos / Inicialização"
        - accounts: "Contas"
        - sign_in: "Contas / Opções de entrada"
        - backup: "Contas / Backup do Windows"
        - passkeys: "Contas / Chaves de acesso"
        - time_language: "Hora e idioma"
        - date_time: "Hora e idioma / Data e hora"
        - language: "Hora e idioma / Idioma e região"
        - typing: "Hora e idioma / Digitação"
        - gaming: "Jogos"
        - accessibility: "Acessibilidade"
        - privacy: "Privacidade e segurança"
        - update: "Windows Update"
        - security: "Sistema e Segurança"
        - maintenance: "Sistema e Segurança / Segurança e Manutenção"
        - firewall: "Sistema e Segurança / Windows Defender Firewall"
        - powercfg: "Sistema e Segurança / Opções de Energia"
        - bitlocker: "Sistema e Segurança / Criptografia de Unidade de Disco BitLocker"
        - control_network: "Rede e Internet (Painel de Controle)"
        - sharing: "Rede e Internet / Central de Rede e Compartilhamento"
        - ncpa: "Rede e Internet / Conexões de Rede"
        - inetcpl: "Rede e Internet / Opções da Internet"
        - hardware: "Hardware e Sons"
        - devmgmt: "Hardware e Sons / Gerenciador de Dispositivos"
        - mmsys: "Hardware e Sons / Som"
        - control_mouse: "Hardware e Sons / Mouse"
        - control_keyboard: "Hardware e Sons / Teclado"
        - joy: "Hardware e Sons / Controladores de Jogo"
        - programs: "Programas"
        - appwiz: "Programas / Programas e Recursos"
        - optionalfeatures: "Programas / Ativar ou desativar recursos do Windows"
        - user_accounts: "Contas de Usuário"
        - credentials: "Contas de Usuário / Gerenciador de Credenciais"
        - uac: "Contas de Usuário / Alterar configurações de Controle de Conta de Usuário"
        - appearance: "Aparência e Personalização"
        - explorer_options: "Aparência e Personalização / Opções do Explorador de Arquivos"
        - desktop_icons: "Aparência e Personalização / Configurações dos Ícones da Área de Trabalho"
        - colorcpl: "Aparência e Personalização / Gerenciamento de Cores"
        - clock_region: "Relógio e Região"
        - timedate: "Relógio e Região / Data e Hora"
        - intl: "Relógio e Região / Região"
        - control_accessibility: "Facilidade de Acesso"
        - tools: "Ferramentas do Windows"
        - certmgr: "Ferramentas do Windows / Certificados - Usuário Atual"
        - certlm: "Ferramentas do Windows / Certificados (computador local)"
        - wf: "Ferramentas do Windows / Windows Defender Firewall com Segurança Avançada"
        - compmgmt: "Gerenciamento do Computador"
        - fsmgmt: "Gerenciamento do Computador / Pastas compartilhadas"
        - lusrmgr: "Gerenciamento do Computador / Usuários e Grupos Locais"
        - wmimgmt: "Gerenciamento do Computador / Controle WMI"
        - diskmgmt: "Gerenciamento de Disco"
        - dfrgui: "Gerenciamento de Disco / Desfragmentar e Otimizar Unidades"
        - cleanmgr: "Gerenciamento de Disco / Limpeza de Disco"
        - recoverydrive: "Gerenciamento de Disco / Unidade de Recuperação"
        - services: "Serviços"
        - taskschd: "Serviços / Agendador de Tarefas"
        - comexp: "Serviços / Serviços de Componentes"
        - eventvwr: "Visualizador de Eventos"
        - perfmon: "Visualizador de Eventos / Monitor de Desempenho"
        - resmon: "Visualizador de Eventos / Monitor de Recursos"
        - reliability: "Visualizador de Eventos / Monitor de Confiabilidade"
        - msinfo32: "Visualizador de Eventos / Informações do sistema"
        - mdsched: "Visualizador de Eventos / Diagnóstico de Memória do Windows"
        - regedit: "Editor do Registro"
        - msconfig: "Editor do Registro / Configuração do Sistema"
        - gpedit: "Editor do Registro / Editor de Política de Grupo Local"
        - secpol: "Editor do Registro / Política de Segurança Local"
        - terminal: "Terminal"
        - terminal_admin: "Terminal / Terminal (Administrador)"
        - powershell: "Terminal / Windows PowerShell"
        - cmd: "Terminal / Prompt de Comando"
        - run: "Executar"
        - taskmgr: "Gerenciador de Tarefas"
        - explorer: "Explorador de Arquivos"
        - desktop_folder: "Explorador de Arquivos / Área de Trabalho"
        - this_pc: "Explorador de Arquivos / Este Computador"
        - personal: "Explorador de Arquivos / Pasta Pessoal"
        - documents: "Explorador de Arquivos / Documentos"
        - pictures: "Explorador de Arquivos / Imagens"
        - downloads: "Explorador de Arquivos / Downloads"
        - recycle_bin: "Explorador de Arquivos / Lixeira"
        - search: "Pesquisar"
        - desktop: "Área de Trabalho"
      $options:zh-CN:
        - none: "无"
        - system: "系统"
        - display: "系统 / 屏幕"
        - sound: "系统 / 声音"
        - power: "系统 / 电源"
        - storage: "系统 / 存储"
        - advanced_system: "系统 / 高级"
        - about: "系统 / 系统信息"
        - devices: "蓝牙和其他设备"
        - device_list: "蓝牙和其他设备 / 设备"
        - printers: "蓝牙和其他设备 / 打印机和扫描仪"
        - cameras: "蓝牙和其他设备 / 摄像头"
        - mouse: "蓝牙和其他设备 / 鼠标"
        - keyboard: "蓝牙和其他设备 / 键盘"
        - network: "网络和 Internet (设置)"
        - ethernet: "网络和 Internet / 以太网"
        - wifi: "网络和 Internet / WLAN"
        - hotspot: "网络和 Internet / 移动热点"
        - vpn: "网络和 Internet / VPN"
        - proxy: "网络和 Internet / 代理"
        - advanced_network: "网络和 Internet / 高级网络设置"
        - personalization: "个性化"
        - background: "个性化 / 背景"
        - colors: "个性化 / 颜色"
        - themes: "个性化 / 主题"
        - lock_screen: "个性化 / 锁屏界面"
        - start: "个性化 / 开始"
        - taskbar: "个性化 / 任务栏"
        - apps: "应用"
        - installed_apps: "应用 / 安装的应用"
        - defaults: "应用 / 默认应用"
        - startup: "应用 / 启动"
        - accounts: "帐户"
        - sign_in: "帐户 / 登录选项"
        - backup: "帐户 / Windows 备份"
        - passkeys: "帐户 / 通行密钥"
        - time_language: "时间和语言"
        - date_time: "时间和语言 / 日期和时间"
        - language: "时间和语言 / 语言和区域"
        - typing: "时间和语言 / 输入"
        - gaming: "游戏"
        - accessibility: "辅助功能"
        - privacy: "隐私和安全性"
        - update: "Windows 更新"
        - security: "系统和安全"
        - maintenance: "系统和安全 / 安全和维护"
        - firewall: "系统和安全 / Windows Defender 防火墙"
        - powercfg: "系统和安全 / 电源选项"
        - bitlocker: "系统和安全 / BitLocker 驱动器加密"
        - control_network: "网络和 Internet (控制面板)"
        - sharing: "网络和 Internet / 网络和共享中心"
        - ncpa: "网络和 Internet / 网络连接"
        - inetcpl: "网络和 Internet / Internet 选项"
        - hardware: "硬件和声音"
        - devmgmt: "硬件和声音 / 设备管理器"
        - mmsys: "硬件和声音 / 声音"
        - control_mouse: "硬件和声音 / 鼠标"
        - control_keyboard: "硬件和声音 / 键盘"
        - joy: "硬件和声音 / 游戏控制器"
        - programs: "程序"
        - appwiz: "程序 / 程序和功能"
        - optionalfeatures: "程序 / 启用或关闭 Windows 功能"
        - user_accounts: "用户帐户"
        - credentials: "用户帐户 / 凭据管理器"
        - uac: "用户帐户 / 更改用户帐户控制设置"
        - appearance: "外观和个性化"
        - explorer_options: "外观和个性化 / 文件资源管理器选项"
        - desktop_icons: "外观和个性化 / 桌面图标设置"
        - colorcpl: "外观和个性化 / 颜色管理"
        - clock_region: "时钟和区域"
        - timedate: "时钟和区域 / 日期和时间"
        - intl: "时钟和区域 / 区域"
        - control_accessibility: "轻松使用"
        - tools: "Windows 工具"
        - certmgr: "Windows 工具 / 证书 - 当前用户"
        - certlm: "Windows 工具 / 证书(本地计算机)"
        - wf: "Windows 工具 / 高级安全 Windows Defender 防火墙"
        - compmgmt: "计算机管理"
        - fsmgmt: "计算机管理 / 共享文件夹"
        - lusrmgr: "计算机管理 / 本地用户和组"
        - wmimgmt: "计算机管理 / WMI 控件"
        - diskmgmt: "磁盘管理"
        - dfrgui: "磁盘管理 / 碎片整理和优化驱动器"
        - cleanmgr: "磁盘管理 / 磁盘清理"
        - recoverydrive: "磁盘管理 / 恢复驱动器"
        - services: "服务"
        - taskschd: "服务 / 任务计划程序"
        - comexp: "服务 / 组件服务"
        - eventvwr: "事件查看器"
        - perfmon: "事件查看器 / 性能监视器"
        - resmon: "事件查看器 / 资源监视器"
        - reliability: "事件查看器 / 可靠性监视程序"
        - msinfo32: "事件查看器 / 系统信息"
        - mdsched: "事件查看器 / Windows 内存诊断"
        - regedit: "注册表编辑器"
        - msconfig: "注册表编辑器 / 系统配置"
        - gpedit: "注册表编辑器 / 本地组策略编辑器"
        - secpol: "注册表编辑器 / 本地安全策略"
        - terminal: "终端"
        - terminal_admin: "终端 / 终端管理员"
        - powershell: "终端 / Windows PowerShell"
        - cmd: "终端 / 命令提示符"
        - run: "运行"
        - taskmgr: "任务管理器"
        - explorer: "文件资源管理器"
        - desktop_folder: "文件资源管理器 / 桌面"
        - this_pc: "文件资源管理器 / 此电脑"
        - personal: "文件资源管理器 / 个人文件夹"
        - documents: "文件资源管理器 / 文档"
        - pictures: "文件资源管理器 / 图片"
        - downloads: "文件资源管理器 / 下载"
        - recycle_bin: "文件资源管理器 / 回收站"
        - search: "搜索"
        - desktop: "桌面"
    - custom: ""
      $name: "Additional command"
      $name:ru-RU: "Дополнительная команда"
      $name:es-ES: "Comando adicional"
      $name:de-DE: "Zusätzlicher Befehl"
      $name:pt-BR: "Comando adicional"
      $name:zh-CN: "附加命令"
    - position: default
      $name: "Position"
      $name:ru-RU: "Положение"
      $name:es-ES: "Posición"
      $name:de-DE: "Position"
      $name:pt-BR: "Posição"
      $name:zh-CN: "相对位置"
      $options:
        - default: "Default"
        - before: "Before item"
        - after: "After item"
        - first: "Start of submenu"
        - last: "End of submenu"
      $options:ru-RU:
        - default: "По умолчанию"
        - before: "Перед пунктом"
        - after: "После пункта"
        - first: "В начало подменю"
        - last: "В конец подменю"
      $options:es-ES:
        - default: "Predeterminada"
        - before: "Antes del elemento"
        - after: "Después del elemento"
        - first: "Al principio del submenú"
        - last: "Al final del submenú"
      $options:de-DE:
        - default: "Standard"
        - before: "Vor dem Eintrag"
        - after: "Nach dem Eintrag"
        - first: "Am Anfang des Untermenüs"
        - last: "Am Ende des Untermenüs"
      $options:pt-BR:
        - default: "Padrão"
        - before: "Antes do item"
        - after: "Depois do item"
        - first: "No início do submenu"
        - last: "No final do submenu"
      $options:zh-CN:
        - default: "默认"
        - before: "在该项之前"
        - after: "在该项之后"
        - first: "子菜单开头"
        - last: "子菜单末尾"
    - related:
      - item: none
        $name: "Built-in command"
        $name:ru-RU: "Предустановленная команда"
        $name:es-ES: "Comando predefinido"
        $name:de-DE: "Integrierter Befehl"
        $name:pt-BR: "Comando predefinido"
        $name:zh-CN: "内置命令"
        $options:
          - none: "None"
          - system: "System"
          - display: "System / Display"
          - sound: "System / Sound"
          - power: "System / Power"
          - storage: "System / Storage"
          - advanced_system: "System / Advanced"
          - about: "System / About"
          - devices: "Bluetooth & devices"
          - device_list: "Bluetooth & devices / Devices"
          - printers: "Bluetooth & devices / Printers & scanners"
          - cameras: "Bluetooth & devices / Cameras"
          - mouse: "Bluetooth & devices / Mouse"
          - keyboard: "Bluetooth & devices / Keyboard"
          - network: "Network & internet"
          - ethernet: "Network & internet / Ethernet"
          - wifi: "Network & internet / Wi-Fi"
          - hotspot: "Network & internet / Mobile hotspot"
          - vpn: "Network & internet / VPN"
          - proxy: "Network & internet / Proxy"
          - advanced_network: "Network & internet / Advanced network settings"
          - personalization: "Personalization"
          - background: "Personalization / Background"
          - colors: "Personalization / Colors"
          - themes: "Personalization / Themes"
          - lock_screen: "Personalization / Lock screen"
          - start: "Personalization / Start"
          - taskbar: "Personalization / Taskbar"
          - apps: "Apps"
          - installed_apps: "Apps / Installed apps"
          - defaults: "Apps / Default apps"
          - startup: "Apps / Startup"
          - accounts: "Accounts"
          - sign_in: "Accounts / Sign-in options"
          - backup: "Accounts / Windows Backup"
          - passkeys: "Accounts / Passkeys"
          - time_language: "Time & language"
          - date_time: "Time & language / Date & time"
          - language: "Time & language / Language & region"
          - typing: "Time & language / Typing"
          - gaming: "Gaming"
          - accessibility: "Accessibility"
          - privacy: "Privacy & security"
          - update: "Windows Update"
          - security: "System and Security"
          - maintenance: "System and Security / Security and Maintenance"
          - firewall: "System and Security / Windows Defender Firewall"
          - powercfg: "System and Security / Power Options"
          - bitlocker: "System and Security / BitLocker Drive Encryption"
          - control_network: "Network and Internet"
          - sharing: "Network and Internet / Network and Sharing Center"
          - ncpa: "Network and Internet / Network Connections"
          - inetcpl: "Network and Internet / Internet Options"
          - hardware: "Hardware and Sound"
          - devmgmt: "Hardware and Sound / Device Manager"
          - mmsys: "Hardware and Sound / Sound"
          - control_mouse: "Hardware and Sound / Mouse"
          - control_keyboard: "Hardware and Sound / Keyboard"
          - joy: "Hardware and Sound / Game Controllers"
          - programs: "Programs"
          - appwiz: "Programs / Programs and Features"
          - optionalfeatures: "Programs / Turn Windows features on or off"
          - user_accounts: "User Accounts"
          - credentials: "User Accounts / Credential Manager"
          - uac: "User Accounts / Change User Account Control settings"
          - appearance: "Appearance and Personalization"
          - explorer_options: "Appearance and Personalization / File Explorer Options"
          - desktop_icons: "Appearance and Personalization / Desktop Icon Settings"
          - colorcpl: "Appearance and Personalization / Color Management"
          - clock_region: "Clock and Region"
          - timedate: "Clock and Region / Date and Time"
          - intl: "Clock and Region / Region"
          - control_accessibility: "Ease of Access"
          - tools: "Windows Tools"
          - certmgr: "Windows Tools / Certificates - Current User"
          - certlm: "Windows Tools / Certificates (Local Computer)"
          - wf: "Windows Tools / Windows Defender Firewall with Advanced Security"
          - compmgmt: "Computer Management"
          - fsmgmt: "Computer Management / Shared Folders"
          - lusrmgr: "Computer Management / Local Users and Groups"
          - wmimgmt: "Computer Management / WMI Control"
          - diskmgmt: "Disk Management"
          - dfrgui: "Disk Management / Defragment and Optimize Drives"
          - cleanmgr: "Disk Management / Disk Cleanup"
          - recoverydrive: "Disk Management / Recovery Drive"
          - services: "Services"
          - taskschd: "Services / Task Scheduler"
          - comexp: "Services / Component Services"
          - eventvwr: "Event Viewer"
          - perfmon: "Event Viewer / Performance Monitor"
          - resmon: "Event Viewer / Resource Monitor"
          - reliability: "Event Viewer / Reliability Monitor"
          - msinfo32: "Event Viewer / System Information"
          - mdsched: "Event Viewer / Windows Memory Diagnostic"
          - regedit: "Registry Editor"
          - msconfig: "Registry Editor / System Configuration"
          - gpedit: "Registry Editor / Local Group Policy Editor"
          - secpol: "Registry Editor / Local Security Policy"
          - terminal: "Terminal"
          - terminal_admin: "Terminal / Terminal (Admin)"
          - powershell: "Terminal / Windows PowerShell"
          - cmd: "Terminal / Command Prompt"
          - run: "Run"
          - taskmgr: "Task Manager"
          - explorer: "File Explorer"
          - desktop_folder: "File Explorer / Desktop"
          - this_pc: "File Explorer / This PC"
          - personal: "File Explorer / Personal Folder"
          - documents: "File Explorer / Documents"
          - pictures: "File Explorer / Pictures"
          - downloads: "File Explorer / Downloads"
          - recycle_bin: "File Explorer / Recycle Bin"
          - search: "Search"
          - desktop: "Desktop"
        $options:ru-RU:
          - none: "Нет"
          - system: "Система"
          - display: "Система / Дисплей"
          - sound: "Система / Звук"
          - power: "Система / Питание"
          - storage: "Система / Память"
          - advanced_system: "Система / Дополнительно"
          - about: "Система / О системе"
          - devices: "Bluetooth и устройства"
          - device_list: "Bluetooth и устройства / Устройства"
          - printers: "Bluetooth и устройства / Принтеры и сканеры"
          - cameras: "Bluetooth и устройства / Камеры"
          - mouse: "Bluetooth и устройства / Мышь"
          - keyboard: "Bluetooth и устройства / Клавиатура"
          - network: "Сеть и Интернет (Параметры)"
          - ethernet: "Сеть и Интернет / Ethernet"
          - wifi: "Сеть и Интернет / Wi-Fi"
          - hotspot: "Сеть и Интернет / Мобильный хот-спот"
          - vpn: "Сеть и Интернет / VPN"
          - proxy: "Сеть и Интернет / Прокси-сервер"
          - advanced_network: "Сеть и Интернет / Дополнительные сетевые параметры"
          - personalization: "Персонализация"
          - background: "Персонализация / Фон"
          - colors: "Персонализация / Цвета"
          - themes: "Персонализация / Темы"
          - lock_screen: "Персонализация / Экран блокировки"
          - start: "Персонализация / Пуск"
          - taskbar: "Персонализация / Панель задач"
          - apps: "Приложения"
          - installed_apps: "Приложения / Установленные приложения"
          - defaults: "Приложения / Приложения по умолчанию"
          - startup: "Приложения / Автозагрузка"
          - accounts: "Учетные записи"
          - sign_in: "Учетные записи / Варианты входа"
          - backup: "Учетные записи / Архивация Windows"
          - passkeys: "Учетные записи / Ключи доступа"
          - time_language: "Время и язык"
          - date_time: "Время и язык / Дата и время"
          - language: "Время и язык / Язык и регион"
          - typing: "Время и язык / Ввод"
          - gaming: "Игры"
          - accessibility: "Специальные возможности (Параметры)"
          - privacy: "Конфиденциальность и защита"
          - update: "Центр обновления Windows"
          - security: "Система и безопасность"
          - maintenance: "Система и безопасность / Центр безопасности и обслуживания"
          - firewall: "Система и безопасность / Брандмауэр Защитника Windows"
          - powercfg: "Система и безопасность / Электропитание"
          - bitlocker: "Система и безопасность / Шифрование диска BitLocker"
          - control_network: "Сеть и Интернет (Панель управления)"
          - sharing: "Сеть и Интернет / Центр управления сетями и общим доступом"
          - ncpa: "Сеть и Интернет / Сетевые подключения"
          - inetcpl: "Сеть и Интернет / Свойства браузера"
          - hardware: "Оборудование и звук"
          - devmgmt: "Оборудование и звук / Диспетчер устройств"
          - mmsys: "Оборудование и звук / Звук"
          - control_mouse: "Оборудование и звук / Мышь"
          - control_keyboard: "Оборудование и звук / Клавиатура"
          - joy: "Оборудование и звук / Игровые устройства"
          - programs: "Программы"
          - appwiz: "Программы / Программы и компоненты"
          - optionalfeatures: "Программы / Включение или отключение компонентов Windows"
          - user_accounts: "Учетные записи пользователей"
          - credentials: "Учетные записи пользователей / Диспетчер учетных данных"
          - uac: "Учетные записи пользователей / Изменение параметров контроля учетных записей"
          - appearance: "Оформление и персонализация"
          - explorer_options: "Оформление и персонализация / Параметры Проводника"
          - desktop_icons: "Оформление и персонализация / Параметры значков рабочего стола"
          - colorcpl: "Оформление и персонализация / Управление цветом"
          - clock_region: "Часы и регион"
          - timedate: "Часы и регион / Дата и время"
          - intl: "Часы и регион / Региональные стандарты"
          - control_accessibility: "Специальные возможности (Панель управления)"
          - tools: "Инструменты Windows"
          - certmgr: "Инструменты Windows / Сертификаты - текущий пользователь"
          - certlm: "Инструменты Windows / Сертификаты (локальный компьютер)"
          - wf: "Инструменты Windows / Монитор брандмауэра Защитника Windows в режиме повышенной безопасности"
          - compmgmt: "Управление компьютером"
          - fsmgmt: "Управление компьютером / Общие папки"
          - lusrmgr: "Управление компьютером / Локальные пользователи и группы"
          - wmimgmt: "Управление компьютером / Управляющий элемент WMI"
          - diskmgmt: "Управление дисками"
          - dfrgui: "Управление дисками / Оптимизация дисков"
          - cleanmgr: "Управление дисками / Очистка диска"
          - recoverydrive: "Управление дисками / Диск восстановления"
          - services: "Службы"
          - taskschd: "Службы / Планировщик задач"
          - comexp: "Службы / Службы компонентов"
          - eventvwr: "Просмотр событий"
          - perfmon: "Просмотр событий / Системный монитор"
          - resmon: "Просмотр событий / Монитор ресурсов"
          - reliability: "Просмотр событий / Монитор стабильности системы"
          - msinfo32: "Просмотр событий / Сведения о системе"
          - mdsched: "Просмотр событий / Средство проверки памяти Windows"
          - regedit: "Редактор реестра"
          - msconfig: "Редактор реестра / Конфигурация системы"
          - gpedit: "Редактор реестра / Редактор локальной групповой политики"
          - secpol: "Редактор реестра / Локальная политика безопасности"
          - terminal: "Терминал"
          - terminal_admin: "Терминал / Терминал (Администратор)"
          - powershell: "Терминал / Windows PowerShell"
          - cmd: "Терминал / Командная строка"
          - run: "Выполнить"
          - taskmgr: "Диспетчер задач"
          - explorer: "Проводник"
          - desktop_folder: "Проводник / Рабочий стол"
          - this_pc: "Проводник / Этот компьютер"
          - personal: "Проводник / Личная папка"
          - documents: "Проводник / Документы"
          - pictures: "Проводник / Изображения"
          - downloads: "Проводник / Загрузки"
          - recycle_bin: "Проводник / Корзина"
          - search: "Найти"
          - desktop: "Рабочий стол"
        $options:es-ES:
          - none: "Ninguno"
          - system: "Sistema"
          - display: "Sistema / Pantalla"
          - sound: "Sistema / Sonido"
          - power: "Sistema / Inicio/Apagado"
          - storage: "Sistema / Almacenamiento"
          - advanced_system: "Sistema / Avanzado"
          - about: "Sistema / Información"
          - devices: "Bluetooth y dispositivos"
          - device_list: "Bluetooth y dispositivos / Dispositivos"
          - printers: "Bluetooth y dispositivos / Impresoras y escáneres"
          - cameras: "Bluetooth y dispositivos / Cámaras"
          - mouse: "Bluetooth y dispositivos / Mouse"
          - keyboard: "Bluetooth y dispositivos / Teclado"
          - network: "Red e Internet"
          - ethernet: "Red e Internet / Ethernet"
          - wifi: "Red e Internet / Wi-Fi"
          - hotspot: "Red e Internet / Zona con cobertura inalámbrica móvil"
          - vpn: "Red e Internet / VPN"
          - proxy: "Red e Internet / Proxy"
          - advanced_network: "Red e Internet / Configuración de red avanzada"
          - personalization: "Personalización"
          - background: "Personalización / Fondo"
          - colors: "Personalización / Colores"
          - themes: "Personalización / Temas"
          - lock_screen: "Personalización / Pantalla de bloqueo"
          - start: "Personalización / Inicio"
          - taskbar: "Personalización / Barra de tareas"
          - apps: "Aplicaciones"
          - installed_apps: "Aplicaciones / Aplicaciones instaladas"
          - defaults: "Aplicaciones / Aplicaciones predeterminadas"
          - startup: "Aplicaciones / Inicio"
          - accounts: "Cuentas"
          - sign_in: "Cuentas / Opciones de inicio de sesión"
          - backup: "Cuentas / Copias de seguridad de Windows"
          - passkeys: "Cuentas / Claves de acceso"
          - time_language: "Hora e idioma"
          - date_time: "Hora e idioma / Fecha y hora"
          - language: "Hora e idioma / Idioma y región"
          - typing: "Hora e idioma / Escritura"
          - gaming: "Juegos"
          - accessibility: "Accesibilidad (Configuración)"
          - privacy: "Privacidad y seguridad"
          - update: "Windows Update"
          - security: "Sistema y seguridad"
          - maintenance: "Sistema y seguridad / Seguridad y mantenimiento"
          - firewall: "Sistema y seguridad / Firewall de Windows Defender"
          - powercfg: "Sistema y seguridad / Opciones de energía"
          - bitlocker: "Sistema y seguridad / Cifrado de unidad BitLocker"
          - control_network: "Redes e Internet"
          - sharing: "Redes e Internet / Centro de redes y recursos compartidos"
          - ncpa: "Redes e Internet / Conexiones de red"
          - inetcpl: "Redes e Internet / Opciones de Internet"
          - hardware: "Hardware y sonido"
          - devmgmt: "Hardware y sonido / Administrador de dispositivos"
          - mmsys: "Hardware y sonido / Sonido"
          - control_mouse: "Hardware y sonido / Mouse"
          - control_keyboard: "Hardware y sonido / Teclado"
          - joy: "Hardware y sonido / Dispositivos de juego"
          - programs: "Programas"
          - appwiz: "Programas / Programas y características"
          - optionalfeatures: "Programas / Activar o desactivar las características de Windows"
          - user_accounts: "Cuentas de usuario"
          - credentials: "Cuentas de usuario / Administrador de credenciales"
          - uac: "Cuentas de usuario / Cambiar configuración de Control de cuentas de usuario"
          - appearance: "Apariencia y personalización"
          - explorer_options: "Apariencia y personalización / Opciones del Explorador de archivos"
          - desktop_icons: "Apariencia y personalización / Configuración de iconos de escritorio"
          - colorcpl: "Apariencia y personalización / Administración del color"
          - clock_region: "Reloj y región"
          - timedate: "Reloj y región / Fecha y hora"
          - intl: "Reloj y región / Región"
          - control_accessibility: "Accesibilidad (Panel de control)"
          - tools: "Herramientas de Windows"
          - certmgr: "Herramientas de Windows / Certificados: usuario actual"
          - certlm: "Herramientas de Windows / Certificados (equipo local)"
          - wf: "Herramientas de Windows / Windows Defender Firewall con seguridad avanzada"
          - compmgmt: "Administración de equipos"
          - fsmgmt: "Administración de equipos / Carpetas compartidas"
          - lusrmgr: "Administración de equipos / Usuarios y grupos locales"
          - wmimgmt: "Administración de equipos / Control WMI"
          - diskmgmt: "Administración de discos"
          - dfrgui: "Administración de discos / Desfragmentar y optimizar unidades"
          - cleanmgr: "Administración de discos / Liberador de espacio en disco"
          - recoverydrive: "Administración de discos / Unidad de recuperación"
          - services: "Servicios"
          - taskschd: "Servicios / Programador de tareas"
          - comexp: "Servicios / Servicios de componentes"
          - eventvwr: "Visor de eventos"
          - perfmon: "Visor de eventos / Monitor de rendimiento"
          - resmon: "Visor de eventos / Monitor de recursos"
          - reliability: "Visor de eventos / Monitor de confiabilidad"
          - msinfo32: "Visor de eventos / Información del sistema"
          - mdsched: "Visor de eventos / Diagnóstico de memoria de Windows"
          - regedit: "Editor del Registro"
          - msconfig: "Editor del Registro / Configuración del sistema"
          - gpedit: "Editor del Registro / Editor de directivas de grupo local"
          - secpol: "Editor del Registro / Directiva de seguridad local"
          - terminal: "Terminal"
          - terminal_admin: "Terminal / Terminal (Administrador)"
          - powershell: "Terminal / Windows PowerShell"
          - cmd: "Terminal / Símbolo del sistema"
          - run: "Ejecutar"
          - taskmgr: "Administrador de tareas"
          - explorer: "Explorador de archivos"
          - desktop_folder: "Explorador de archivos / Escritorio"
          - this_pc: "Explorador de archivos / Este equipo"
          - personal: "Explorador de archivos / Carpeta personal"
          - documents: "Explorador de archivos / Documentos"
          - pictures: "Explorador de archivos / Imágenes"
          - downloads: "Explorador de archivos / Descargas"
          - recycle_bin: "Explorador de archivos / Papelera de reciclaje"
          - search: "Buscar"
          - desktop: "Escritorio"
        $options:de-DE:
          - none: "Keiner"
          - system: "System"
          - display: "System / Bildschirm"
          - sound: "System / Sound"
          - power: "System / Leistung"
          - storage: "System / Speicher"
          - advanced_system: "System / Erweitert"
          - about: "System / Info"
          - devices: "Bluetooth und Geräte"
          - device_list: "Bluetooth und Geräte / Geräte"
          - printers: "Bluetooth und Geräte / Drucker und Scanner"
          - cameras: "Bluetooth und Geräte / Kameras"
          - mouse: "Bluetooth und Geräte / Maus"
          - keyboard: "Bluetooth und Geräte / Tastatur"
          - network: "Netzwerk und Internet (Einstellungen)"
          - ethernet: "Netzwerk und Internet / Ethernet"
          - wifi: "Netzwerk und Internet / WLAN"
          - hotspot: "Netzwerk und Internet / Mobiler Hotspot"
          - vpn: "Netzwerk und Internet / VPN"
          - proxy: "Netzwerk und Internet / Proxy"
          - advanced_network: "Netzwerk und Internet / Erweiterte Netzwerkeinstellungen"
          - personalization: "Personalisierung"
          - background: "Personalisierung / Hintergrund"
          - colors: "Personalisierung / Farben"
          - themes: "Personalisierung / Designs"
          - lock_screen: "Personalisierung / Sperrbildschirm"
          - start: "Personalisierung / Start"
          - taskbar: "Personalisierung / Taskleiste"
          - apps: "Apps"
          - installed_apps: "Apps / Installierte Apps"
          - defaults: "Apps / Standard-Apps"
          - startup: "Apps / Autostart"
          - accounts: "Konten"
          - sign_in: "Konten / Anmeldeoptionen"
          - backup: "Konten / Windows-Sicherung"
          - passkeys: "Konten / Hauptschlüssel"
          - time_language: "Zeit und Sprache"
          - date_time: "Zeit und Sprache / Datum und Zeit"
          - language: "Zeit und Sprache / Sprache und Region"
          - typing: "Zeit und Sprache / Eingabe"
          - gaming: "Spielen"
          - accessibility: "Barrierefreiheit"
          - privacy: "Datenschutz und Sicherheit"
          - update: "Windows Update"
          - security: "System und Sicherheit"
          - maintenance: "System und Sicherheit / Sicherheit und Wartung"
          - firewall: "System und Sicherheit / Windows Defender Firewall"
          - powercfg: "System und Sicherheit / Energieoptionen"
          - bitlocker: "System und Sicherheit / BitLocker-Laufwerkverschlüsselung"
          - control_network: "Netzwerk und Internet (Systemsteuerung)"
          - sharing: "Netzwerk und Internet / Netzwerk- und Freigabecenter"
          - ncpa: "Netzwerk und Internet / Netzwerkverbindungen"
          - inetcpl: "Netzwerk und Internet / Internetoptionen"
          - hardware: "Hardware und Sound"
          - devmgmt: "Hardware und Sound / Geräte-Manager"
          - mmsys: "Hardware und Sound / Sound"
          - control_mouse: "Hardware und Sound / Maus"
          - control_keyboard: "Hardware und Sound / Tastatur"
          - joy: "Hardware und Sound / Gamecontroller"
          - programs: "Programme"
          - appwiz: "Programme / Programme und Features"
          - optionalfeatures: "Programme / Windows-Features aktivieren oder deaktivieren"
          - user_accounts: "Benutzerkonten"
          - credentials: "Benutzerkonten / Anmeldeinformationsverwaltung"
          - uac: "Benutzerkonten / Einstellungen der Benutzerkontensteuerung ändern"
          - appearance: "Darstellung und Anpassung"
          - explorer_options: "Darstellung und Anpassung / Explorer-Optionen"
          - desktop_icons: "Darstellung und Anpassung / Desktopsymboleinstellungen"
          - colorcpl: "Darstellung und Anpassung / Farbverwaltung"
          - clock_region: "Zeit und Region"
          - timedate: "Zeit und Region / Datum und Uhrzeit"
          - intl: "Zeit und Region / Region"
          - control_accessibility: "Erleichterte Bedienung"
          - tools: "Windows-Tools"
          - certmgr: "Windows-Tools / Zertifikate - Aktueller Benutzer"
          - certlm: "Windows-Tools / Zertifikate (Lokaler Computer)"
          - wf: "Windows-Tools / Windows Defender Firewall mit erweiterter Sicherheit"
          - compmgmt: "Computerverwaltung"
          - fsmgmt: "Computerverwaltung / Freigegebene Ordner"
          - lusrmgr: "Computerverwaltung / Lokale Benutzer und Gruppen"
          - wmimgmt: "Computerverwaltung / WMI-Steuerung"
          - diskmgmt: "Datenträgerverwaltung"
          - dfrgui: "Datenträgerverwaltung / Laufwerke defragmentieren und optimieren"
          - cleanmgr: "Datenträgerverwaltung / Datenträgerbereinigung"
          - recoverydrive: "Datenträgerverwaltung / Wiederherstellungslaufwerk"
          - services: "Dienste"
          - taskschd: "Dienste / Aufgabenplanung"
          - comexp: "Dienste / Komponentendienste"
          - eventvwr: "Ereignisanzeige"
          - perfmon: "Ereignisanzeige / Leistungsüberwachung"
          - resmon: "Ereignisanzeige / Ressourcenmonitor"
          - reliability: "Ereignisanzeige / Zuverlässigkeitsüberwachung"
          - msinfo32: "Ereignisanzeige / Systeminformationen"
          - mdsched: "Ereignisanzeige / Windows-Speicherdiagnose"
          - regedit: "Registrierungs-Editor"
          - msconfig: "Registrierungs-Editor / Systemkonfiguration"
          - gpedit: "Registrierungs-Editor / Editor für lokale Gruppenrichtlinien"
          - secpol: "Registrierungs-Editor / Lokale Sicherheitsrichtlinie"
          - terminal: "Terminal"
          - terminal_admin: "Terminal / Terminal (Administrator)"
          - powershell: "Terminal / Windows PowerShell"
          - cmd: "Terminal / Eingabeaufforderung"
          - run: "Ausführen"
          - taskmgr: "Task-Manager"
          - explorer: "Explorer"
          - desktop_folder: "Explorer / Desktop"
          - this_pc: "Explorer / Dieser PC"
          - personal: "Explorer / Persönlicher Ordner"
          - documents: "Explorer / Dokumente"
          - pictures: "Explorer / Bilder"
          - downloads: "Explorer / Downloads"
          - recycle_bin: "Explorer / Papierkorb"
          - search: "Suchen"
          - desktop: "Desktop"
        $options:pt-BR:
          - none: "Nenhum"
          - system: "Sistema"
          - display: "Sistema / Tela"
          - sound: "Sistema / Som"
          - power: "Sistema / Desligar"
          - storage: "Sistema / Armazenamento"
          - advanced_system: "Sistema / Avançado"
          - about: "Sistema / Sobre"
          - devices: "Bluetooth e dispositivos"
          - device_list: "Bluetooth e dispositivos / Dispositivos"
          - printers: "Bluetooth e dispositivos / Impressoras e scanners"
          - cameras: "Bluetooth e dispositivos / Câmeras"
          - mouse: "Bluetooth e dispositivos / Mouse"
          - keyboard: "Bluetooth e dispositivos / Teclado"
          - network: "Rede e Internet (Configurações)"
          - ethernet: "Rede e Internet / Ethernet"
          - wifi: "Rede e Internet / Wi-Fi"
          - hotspot: "Rede e Internet / Hotspot móvel"
          - vpn: "Rede e Internet / VPN"
          - proxy: "Rede e Internet / Proxy"
          - advanced_network: "Rede e Internet / Configurações avançadas de rede"
          - personalization: "Personalização"
          - background: "Personalização / Tela de fundo"
          - colors: "Personalização / Cores"
          - themes: "Personalização / Temas"
          - lock_screen: "Personalização / Tela de bloqueio"
          - start: "Personalização / Iniciar"
          - taskbar: "Personalização / Barra de Tarefas"
          - apps: "Aplicativos"
          - installed_apps: "Aplicativos / Aplicativos instalados"
          - defaults: "Aplicativos / Aplicativos padrão"
          - startup: "Aplicativos / Inicialização"
          - accounts: "Contas"
          - sign_in: "Contas / Opções de entrada"
          - backup: "Contas / Backup do Windows"
          - passkeys: "Contas / Chaves de acesso"
          - time_language: "Hora e idioma"
          - date_time: "Hora e idioma / Data e hora"
          - language: "Hora e idioma / Idioma e região"
          - typing: "Hora e idioma / Digitação"
          - gaming: "Jogos"
          - accessibility: "Acessibilidade"
          - privacy: "Privacidade e segurança"
          - update: "Windows Update"
          - security: "Sistema e Segurança"
          - maintenance: "Sistema e Segurança / Segurança e Manutenção"
          - firewall: "Sistema e Segurança / Windows Defender Firewall"
          - powercfg: "Sistema e Segurança / Opções de Energia"
          - bitlocker: "Sistema e Segurança / Criptografia de Unidade de Disco BitLocker"
          - control_network: "Rede e Internet (Painel de Controle)"
          - sharing: "Rede e Internet / Central de Rede e Compartilhamento"
          - ncpa: "Rede e Internet / Conexões de Rede"
          - inetcpl: "Rede e Internet / Opções da Internet"
          - hardware: "Hardware e Sons"
          - devmgmt: "Hardware e Sons / Gerenciador de Dispositivos"
          - mmsys: "Hardware e Sons / Som"
          - control_mouse: "Hardware e Sons / Mouse"
          - control_keyboard: "Hardware e Sons / Teclado"
          - joy: "Hardware e Sons / Controladores de Jogo"
          - programs: "Programas"
          - appwiz: "Programas / Programas e Recursos"
          - optionalfeatures: "Programas / Ativar ou desativar recursos do Windows"
          - user_accounts: "Contas de Usuário"
          - credentials: "Contas de Usuário / Gerenciador de Credenciais"
          - uac: "Contas de Usuário / Alterar configurações de Controle de Conta de Usuário"
          - appearance: "Aparência e Personalização"
          - explorer_options: "Aparência e Personalização / Opções do Explorador de Arquivos"
          - desktop_icons: "Aparência e Personalização / Configurações dos Ícones da Área de Trabalho"
          - colorcpl: "Aparência e Personalização / Gerenciamento de Cores"
          - clock_region: "Relógio e Região"
          - timedate: "Relógio e Região / Data e Hora"
          - intl: "Relógio e Região / Região"
          - control_accessibility: "Facilidade de Acesso"
          - tools: "Ferramentas do Windows"
          - certmgr: "Ferramentas do Windows / Certificados - Usuário Atual"
          - certlm: "Ferramentas do Windows / Certificados (computador local)"
          - wf: "Ferramentas do Windows / Windows Defender Firewall com Segurança Avançada"
          - compmgmt: "Gerenciamento do Computador"
          - fsmgmt: "Gerenciamento do Computador / Pastas compartilhadas"
          - lusrmgr: "Gerenciamento do Computador / Usuários e Grupos Locais"
          - wmimgmt: "Gerenciamento do Computador / Controle WMI"
          - diskmgmt: "Gerenciamento de Disco"
          - dfrgui: "Gerenciamento de Disco / Desfragmentar e Otimizar Unidades"
          - cleanmgr: "Gerenciamento de Disco / Limpeza de Disco"
          - recoverydrive: "Gerenciamento de Disco / Unidade de Recuperação"
          - services: "Serviços"
          - taskschd: "Serviços / Agendador de Tarefas"
          - comexp: "Serviços / Serviços de Componentes"
          - eventvwr: "Visualizador de Eventos"
          - perfmon: "Visualizador de Eventos / Monitor de Desempenho"
          - resmon: "Visualizador de Eventos / Monitor de Recursos"
          - reliability: "Visualizador de Eventos / Monitor de Confiabilidade"
          - msinfo32: "Visualizador de Eventos / Informações do sistema"
          - mdsched: "Visualizador de Eventos / Diagnóstico de Memória do Windows"
          - regedit: "Editor do Registro"
          - msconfig: "Editor do Registro / Configuração do Sistema"
          - gpedit: "Editor do Registro / Editor de Política de Grupo Local"
          - secpol: "Editor do Registro / Política de Segurança Local"
          - terminal: "Terminal"
          - terminal_admin: "Terminal / Terminal (Administrador)"
          - powershell: "Terminal / Windows PowerShell"
          - cmd: "Terminal / Prompt de Comando"
          - run: "Executar"
          - taskmgr: "Gerenciador de Tarefas"
          - explorer: "Explorador de Arquivos"
          - desktop_folder: "Explorador de Arquivos / Área de Trabalho"
          - this_pc: "Explorador de Arquivos / Este Computador"
          - personal: "Explorador de Arquivos / Pasta Pessoal"
          - documents: "Explorador de Arquivos / Documentos"
          - pictures: "Explorador de Arquivos / Imagens"
          - downloads: "Explorador de Arquivos / Downloads"
          - recycle_bin: "Explorador de Arquivos / Lixeira"
          - search: "Pesquisar"
          - desktop: "Área de Trabalho"
        $options:zh-CN:
          - none: "无"
          - system: "系统"
          - display: "系统 / 屏幕"
          - sound: "系统 / 声音"
          - power: "系统 / 电源"
          - storage: "系统 / 存储"
          - advanced_system: "系统 / 高级"
          - about: "系统 / 系统信息"
          - devices: "蓝牙和其他设备"
          - device_list: "蓝牙和其他设备 / 设备"
          - printers: "蓝牙和其他设备 / 打印机和扫描仪"
          - cameras: "蓝牙和其他设备 / 摄像头"
          - mouse: "蓝牙和其他设备 / 鼠标"
          - keyboard: "蓝牙和其他设备 / 键盘"
          - network: "网络和 Internet (设置)"
          - ethernet: "网络和 Internet / 以太网"
          - wifi: "网络和 Internet / WLAN"
          - hotspot: "网络和 Internet / 移动热点"
          - vpn: "网络和 Internet / VPN"
          - proxy: "网络和 Internet / 代理"
          - advanced_network: "网络和 Internet / 高级网络设置"
          - personalization: "个性化"
          - background: "个性化 / 背景"
          - colors: "个性化 / 颜色"
          - themes: "个性化 / 主题"
          - lock_screen: "个性化 / 锁屏界面"
          - start: "个性化 / 开始"
          - taskbar: "个性化 / 任务栏"
          - apps: "应用"
          - installed_apps: "应用 / 安装的应用"
          - defaults: "应用 / 默认应用"
          - startup: "应用 / 启动"
          - accounts: "帐户"
          - sign_in: "帐户 / 登录选项"
          - backup: "帐户 / Windows 备份"
          - passkeys: "帐户 / 通行密钥"
          - time_language: "时间和语言"
          - date_time: "时间和语言 / 日期和时间"
          - language: "时间和语言 / 语言和区域"
          - typing: "时间和语言 / 输入"
          - gaming: "游戏"
          - accessibility: "辅助功能"
          - privacy: "隐私和安全性"
          - update: "Windows 更新"
          - security: "系统和安全"
          - maintenance: "系统和安全 / 安全和维护"
          - firewall: "系统和安全 / Windows Defender 防火墙"
          - powercfg: "系统和安全 / 电源选项"
          - bitlocker: "系统和安全 / BitLocker 驱动器加密"
          - control_network: "网络和 Internet (控制面板)"
          - sharing: "网络和 Internet / 网络和共享中心"
          - ncpa: "网络和 Internet / 网络连接"
          - inetcpl: "网络和 Internet / Internet 选项"
          - hardware: "硬件和声音"
          - devmgmt: "硬件和声音 / 设备管理器"
          - mmsys: "硬件和声音 / 声音"
          - control_mouse: "硬件和声音 / 鼠标"
          - control_keyboard: "硬件和声音 / 键盘"
          - joy: "硬件和声音 / 游戏控制器"
          - programs: "程序"
          - appwiz: "程序 / 程序和功能"
          - optionalfeatures: "程序 / 启用或关闭 Windows 功能"
          - user_accounts: "用户帐户"
          - credentials: "用户帐户 / 凭据管理器"
          - uac: "用户帐户 / 更改用户帐户控制设置"
          - appearance: "外观和个性化"
          - explorer_options: "外观和个性化 / 文件资源管理器选项"
          - desktop_icons: "外观和个性化 / 桌面图标设置"
          - colorcpl: "外观和个性化 / 颜色管理"
          - clock_region: "时钟和区域"
          - timedate: "时钟和区域 / 日期和时间"
          - intl: "时钟和区域 / 区域"
          - control_accessibility: "轻松使用"
          - tools: "Windows 工具"
          - certmgr: "Windows 工具 / 证书 - 当前用户"
          - certlm: "Windows 工具 / 证书(本地计算机)"
          - wf: "Windows 工具 / 高级安全 Windows Defender 防火墙"
          - compmgmt: "计算机管理"
          - fsmgmt: "计算机管理 / 共享文件夹"
          - lusrmgr: "计算机管理 / 本地用户和组"
          - wmimgmt: "计算机管理 / WMI 控件"
          - diskmgmt: "磁盘管理"
          - dfrgui: "磁盘管理 / 碎片整理和优化驱动器"
          - cleanmgr: "磁盘管理 / 磁盘清理"
          - recoverydrive: "磁盘管理 / 恢复驱动器"
          - services: "服务"
          - taskschd: "服务 / 任务计划程序"
          - comexp: "服务 / 组件服务"
          - eventvwr: "事件查看器"
          - perfmon: "事件查看器 / 性能监视器"
          - resmon: "事件查看器 / 资源监视器"
          - reliability: "事件查看器 / 可靠性监视程序"
          - msinfo32: "事件查看器 / 系统信息"
          - mdsched: "事件查看器 / Windows 内存诊断"
          - regedit: "注册表编辑器"
          - msconfig: "注册表编辑器 / 系统配置"
          - gpedit: "注册表编辑器 / 本地组策略编辑器"
          - secpol: "注册表编辑器 / 本地安全策略"
          - terminal: "终端"
          - terminal_admin: "终端 / 终端管理员"
          - powershell: "终端 / Windows PowerShell"
          - cmd: "终端 / 命令提示符"
          - run: "运行"
          - taskmgr: "任务管理器"
          - explorer: "文件资源管理器"
          - desktop_folder: "文件资源管理器 / 桌面"
          - this_pc: "文件资源管理器 / 此电脑"
          - personal: "文件资源管理器 / 个人文件夹"
          - documents: "文件资源管理器 / 文档"
          - pictures: "文件资源管理器 / 图片"
          - downloads: "文件资源管理器 / 下载"
          - recycle_bin: "文件资源管理器 / 回收站"
          - search: "搜索"
          - desktop: "桌面"
      - custom: ""
        $name: "Additional command"
        $name:ru-RU: "Дополнительная команда"
        $name:es-ES: "Comando adicional"
        $name:de-DE: "Zusätzlicher Befehl"
        $name:pt-BR: "Comando adicional"
        $name:zh-CN: "附加命令"
      $name: "Related item"
      $name:ru-RU: "Связанный пункт"
      $name:es-ES: "Elemento relacionado"
      $name:de-DE: "Bezugseintrag"
      $name:pt-BR: "Item relacionado"
      $name:zh-CN: "关联项"
    - separator: false
      $name: "Separator"
      $name:ru-RU: "Разделитель"
      $name:es-ES: "Separador"
      $name:de-DE: "Trennlinie"
      $name:pt-BR: "Separador"
      $name:zh-CN: "分隔线"
      $description: "Adds a separator before the command if there isn’t one already"
      $description:ru-RU: "Устанавливается перед командой, если в этом месте нет разделителя"
      $description:es-ES: "Se añade antes del comando si no hay otro separador"
      $description:de-DE: "Wird vor dem Befehl eingefügt, wenn dort noch keine Trennlinie vorhanden ist"
      $description:pt-BR: "Adiciona um separador antes do comando se ainda não houver um"
      $description:zh-CN: "如果命令前没有分隔线，则添加一条"
  $name: " "
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <dwrite.h>
#include <d2d1.h>
#include <windowsx.h>
#include <shellapi.h>
#include <ipifcons.h>
#include <wincodec.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <netioapi.h>
#include <uiautomationclient.h>
#include <windhawk_utils.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.ViewManagement.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// Windows.Graphics.IGeometrySource2DInterop isn't declared by this MinGW SDK.
struct IQuickLinkGeometryInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry**) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry**) = 0;
};
__CRT_UUID_DECL(IQuickLinkGeometryInterop, 0x0657AF73, 0x53FD, 0x47CF, 0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3)

namespace X = winrt::Windows::UI::Xaml;
namespace C = X::Controls;
namespace P = C::Primitives;
namespace I = X::Input;
namespace AP = X::Automation::Peers;
namespace AV = X::Automation::Provider;
using Key = winrt::Windows::System::VirtualKey;
using PointerType = winrt::Windows::Devices::Input::PointerDeviceType;

namespace {

struct CatalogItem {
    PCWSTR key;
    PCWSTR uid;
    int group;
    int parent;
    wchar_t glyph;
    PCWSTR action;
    PCWSTR resource;
    std::array<PCWSTR, 6> names;
    std::array<unsigned, 2> updateCaptions{};
};

constexpr PCWSTR sectionEnabledKeys[] = {
    L"windowsSettingsEnabled",
    L"controlPanelEnabled",
    L"administrationEnabled",
    L"commandsEnabled",
};

constexpr CatalogItem catalog[] = {
    {L"windowsSettings.systemVisible", L"system", 0, -1, 0xe770, L"uri:system", L"settings:SettingsPageGroupPCSystem",
     {L"System", L"Система", L"Sistema", L"System", L"Sistema", L"系统"}},
    {L"windowsSettings.system.display", L"display", 0, 0, 0xe770, L"uri:display", L"settings:SettingsPagePCSystemDisplay",
     {L"Display", L"Дисплей", L"Pantalla", L"Bildschirm", L"Tela", L"屏幕"}},
    {L"windowsSettings.system.sound", L"sound", 0, 0, 0xe767, L"uri:sound", L"settings:SettingsPageAudio",
     {L"Sound", L"Звук", L"Sonido", L"Sound", L"Som", L"声音"}},
    {L"windowsSettings.system.power", L"power", 0, 0, 0xe7e8, L"uri:powersleep", L"settings:SettingsPagePowerAndBattery",
     {L"Power", L"Питание", L"Inicio/Apagado", L"Leistung", L"Desligar", L"电源"}},
    {L"windowsSettings.system.storage", L"storage", 0, 0, 0xeda2, L"uri:storagesense", L"settings:SettingsPageStorageSenseStorageOverview",
     {L"Storage", L"Память", L"Almacenamiento", L"Speicher", L"Armazenamento", L"存储"}},
    {L"windowsSettings.system.advanced", L"advanced_system", 0, 0, 0xec7a, L"uri:developers", L"settings:SettingsPageAdvancedSystemSettings",
     {L"Advanced", L"Дополнительно", L"Avanzado", L"Erweitert", L"Avançado", L"高级"}},
    {L"windowsSettings.system.about", L"about", 0, 0, 0xe946, L"uri:about", L"settings:SettingsPageAbout",
     {L"About", L"О системе", L"Información", L"Info", L"Sobre", L"系统信息"}},
    {L"windowsSettings.devicesVisible", L"devices", 0, -1, 0xe702, L"uri:devices", L"settings:SettingsPageGroupDevices",
     {L"Bluetooth & devices", L"Bluetooth и устройства", L"Bluetooth y dispositivos", L"Bluetooth und Geräte", L"Bluetooth e dispositivos", L"蓝牙和其他设备"}},
    {L"windowsSettings.devices.devices", L"device_list", 0, 7, 0xe772, L"uri:connecteddevices", L"settings:SettingsPageDevices",
     {L"Devices", L"Устройства", L"Dispositivos", L"Geräte", L"Dispositivos", L"设备"}},
    {L"windowsSettings.devices.printers", L"printers", 0, 7, 0xe749, L"uri:printers", L"settings:SettingsPageDevicesPrinters",
     {L"Printers & scanners", L"Принтеры и сканеры", L"Impresoras y escáneres", L"Drucker und Scanner", L"Impressoras e scanners", L"打印机和扫描仪"}},
    {L"windowsSettings.devices.cameras", L"cameras", 0, 7, 0xe722, L"uri:camera", L"settings:SettingsPageDevicesCameras",
     {L"Cameras", L"Камеры", L"Cámaras", L"Kameras", L"Câmeras", L"摄像头"}},
    {L"windowsSettings.devices.mouse", L"mouse", 0, 7, 0xe962, L"uri:mousetouchpad", L"settings:SettingsPagePCSystemDeviceSettings",
     {L"Mouse", L"Мышь", L"Mouse", L"Maus", L"Mouse", L"鼠标"}},
    {L"windowsSettings.devices.keyboard", L"keyboard", 0, 7, 0xe765, L"uri:devices-keyboard", L"settings:SettingsPageDevicesKeyboard",
     {L"Keyboard", L"Клавиатура", L"Teclado", L"Tastatur", L"Teclado", L"键盘"}},
    {L"windowsSettings.networkVisible", L"network", 0, -1, 0xe701, L"uri:network-status", L"settings:SettingsPageGroupNetwork",
     {L"Network & internet", L"Сеть и Интернет", L"Red e Internet", L"Netzwerk und Internet", L"Rede e Internet", L"网络和 Internet"}},
    {L"windowsSettings.network.ethernet", L"ethernet", 0, 13, 0xe839, L"uri:network-ethernet", L"settings:SettingsPageNetworkEthernet",
     {L"Ethernet", L"Ethernet", L"Ethernet", L"Ethernet", L"Ethernet", L"以太网"}},
    {L"windowsSettings.network.wifi", L"wifi", 0, 13, 0xe701, L"uri:network-wifi", L"settings:SettingsPageNetworkWiFi",
     {L"Wi-Fi", L"Wi-Fi", L"Wi-Fi", L"WLAN", L"Wi-Fi", L"WLAN"}},
    {L"windowsSettings.network.hotspot", L"hotspot", 0, 13, 0xe704, L"uri:network-mobilehotspot", L"settings:SettingsPageNetworkMobileHotspot",
     {L"Mobile hotspot", L"Мобильный хот-спот", L"Zona con cobertura inalámbrica móvil", L"Mobiler Hotspot", L"Hotspot móvel", L"移动热点"}},
    {L"windowsSettings.network.vpn", L"vpn", 0, 13, 0xe705, L"uri:network-vpn", L"settings:SettingsPageNetworkVPN",
     {L"VPN", L"VPN", L"VPN", L"VPN", L"VPN", L"VPN"}},
    {L"windowsSettings.network.proxy", L"proxy", 0, 13, 0xe968, L"uri:network-proxy", L"settings:SettingsPageNetworkProxy",
     {L"Proxy", L"Прокси-сервер", L"Proxy", L"Proxy", L"Proxy", L"代理"}},
    {L"windowsSettings.network.advancedNetwork", L"advanced_network", 0, 13, 0xeda3, L"uri:network-advancedsettings", L"settings:SettingsPageNetworkManageAdapterOptions",
     {L"Advanced network settings", L"Дополнительные сетевые параметры", L"Configuración de red avanzada", L"Erweiterte Netzwerkeinstellungen", L"Configurações avançadas de rede", L"高级网络设置"}},
    {L"windowsSettings.personalizationVisible", L"personalization", 0, -1, 0xe771, L"uri:personalization", L"settings:SettingsPageGroupPersonalization",
     {L"Personalization", L"Персонализация", L"Personalización", L"Personalisierung", L"Personalização", L"个性化"}},
    {L"windowsSettings.personalization.background", L"background", 0, 20, 0xeb9f, L"uri:personalization-background", L"settings:SettingsPageBackground",
     {L"Background", L"Фон", L"Fondo", L"Hintergrund", L"Tela de fundo", L"背景"}},
    {L"windowsSettings.personalization.colors", L"colors", 0, 20, 0xe2b1, L"uri:personalization-colors", L"settings:SettingsPageColors",
     {L"Colors", L"Цвета", L"Colores", L"Farben", L"Cores", L"颜色"}},
    {L"windowsSettings.personalization.themes", L"themes", 0, 20, 0xe771, L"uri:themes", L"settings:SettingsPageThemes",
     {L"Themes", L"Темы", L"Temas", L"Designs", L"Temas", L"主题"}},
    {L"windowsSettings.personalization.lockScreen", L"lock_screen", 0, 20, 0xee3f, L"uri:lockscreen", L"settings:SettingsPageLockScreen",
     {L"Lock screen", L"Экран блокировки", L"Pantalla de bloqueo", L"Sperrbildschirm", L"Tela de bloqueio", L"锁屏界面"}},
    {L"windowsSettings.personalization.start", L"start", 0, 20, 0xe8fc, L"uri:personalization-start", L"settings:SettingsPageStart",
     {L"Start", L"Пуск", L"Inicio", L"Start", L"Iniciar", L"开始"}},
    {L"windowsSettings.personalization.taskbar", L"taskbar", 0, 20, 0xe90e, L"uri:taskbar", L"settings:SettingsPageTaskbar",
     {L"Taskbar", L"Панель задач", L"Barra de tareas", L"Taskleiste", L"Barra de Tarefas", L"任务栏"}},
    {L"windowsSettings.appsVisible", L"apps", 0, -1, 0xe8a9, L"category:installed-apps;SystemSettings_StorageSense_AppSizesListFilter_DisplayStringValue", L"settings:SettingsPageGroupApps",
     {L"Apps", L"Приложения", L"Aplicaciones", L"Apps", L"Aplicativos", L"应用"}},
    {L"windowsSettings.apps.installed", L"installed_apps", 0, 27, 0xe71d, L"uri:installed-apps", L"settings:SettingsPageInstalledApps",
     {L"Installed apps", L"Установленные приложения", L"Aplicaciones instaladas", L"Installierte Apps", L"Aplicativos instalados", L"安装的应用"}},
    {L"windowsSettings.apps.defaults", L"defaults", 0, 27, 0xec74, L"uri:defaultapps", L"settings:SettingsPageAppsDefaults",
     {L"Default apps", L"Приложения по умолчанию", L"Aplicaciones predeterminadas", L"Standard-Apps", L"Aplicativos padrão", L"默认应用"}},
    {L"windowsSettings.apps.startup", L"startup", 0, 27, 0xe7b5, L"uri:startupapps", L"settings:SettingsPageStartup",
     {L"Startup", L"Автозагрузка", L"Inicio", L"Autostart", L"Inicialização", L"启动"}},
    {L"windowsSettings.accountsVisible", L"accounts", 0, -1, 0xe77b, L"uri:accounts", L"settings:SettingsPageGroupAccounts",
     {L"Accounts", L"Учетные записи", L"Cuentas", L"Konten", L"Contas", L"帐户"}},
    {L"windowsSettings.accounts.signIn", L"sign_in", 0, 31, 0xe8d7, L"uri:signinoptions", L"settings:SettingsPageSignInOptions",
     {L"Sign-in options", L"Варианты входа", L"Opciones de inicio de sesión", L"Anmeldeoptionen", L"Opções de entrada", L"登录选项"}},
    {L"windowsSettings.accounts.backup", L"backup", 0, 31, 0xe78c, L"uri:backup", L"app:MicrosoftWindows.Client.CBS_cw5n1h2txyewy!WindowsBackup",
     {L"Windows Backup", L"Архивация Windows", L"Copias de seguridad de Windows", L"Windows-Sicherung", L"Backup do Windows", L"Windows 备份"}},
    {L"windowsSettings.accounts.passkeys", L"passkeys", 0, 31, 0xee7e, L"uri:savedpasskeys", L"settings:SettingsPagePasskeysManagement",
     {L"Passkeys", L"Ключи доступа", L"Claves de acceso", L"Hauptschlüssel", L"Chaves de acesso", L"通行密钥"}},
    {L"windowsSettings.timeLanguageVisible", L"time_language", 0, -1, 0xe775, L"category:dateandtime;SystemSettings_DateTime_IsTimeSetAutomaticallyEnabled_ToggleSwitch", L"settings:SettingsPageGroupTimeRegion",
     {L"Time & language", L"Время и язык", L"Hora e idioma", L"Zeit und Sprache", L"Hora e idioma", L"时间和语言"}},
    {L"windowsSettings.timeLanguage.dateTime", L"date_time", 0, 35, 0xec92, L"uri:dateandtime", L"settings:SettingsPageTimeRegionDateTime",
     {L"Date & time", L"Дата и время", L"Fecha y hora", L"Datum und Zeit", L"Data e hora", L"日期和时间"}},
    {L"windowsSettings.timeLanguage.language", L"language", 0, 35, 0xf2b7, L"uri:regionlanguage", L"settings:SettingsPageTimeRegionLanguage",
     {L"Language & region", L"Язык и регион", L"Idioma y región", L"Sprache und Region", L"Idioma e região", L"语言和区域"}},
    {L"windowsSettings.timeLanguage.typing", L"typing", 0, 35, 0xe765, L"uri:typing", L"settings:SettingsPageTimeRegionSpelling",
     {L"Typing", L"Ввод", L"Escritura", L"Eingabe", L"Digitação", L"输入"}},
    {L"windowsSettings.gaming", L"gaming", 0, -1, 0xe7fc, L"category:gaming-gamemode;SystemSettings_Gaming_GameMode_Toggle_ToggleSwitch", L"settings:SettingsPageGroupGaming2",
     {L"Gaming", L"Игры", L"Juegos", L"Spielen", L"Jogos", L"游戏"}},
    {L"windowsSettings.accessibility", L"accessibility", 0, -1, 0xe776, L"uri:easeofaccess", L"settings:SettingsPageGroupEaseOfAccess",
     {L"Accessibility", L"Специальные возможности", L"Accesibilidad", L"Barrierefreiheit", L"Acessibilidade", L"辅助功能"}},
    {L"windowsSettings.privacy", L"privacy", 0, -1, 0xea18, L"uri:privacy", L"settings:SettingsPageGroupPrivacy",
     {L"Privacy & security", L"Конфиденциальность и защита", L"Privacidad y seguridad", L"Datenschutz und Sicherheit", L"Privacidade e segurança", L"隐私和安全性"}},
    {L"windowsSettings.update", L"update", 0, -1, 0xe895, L"uri:windowsupdate", L"settings:SettingsPageGroupRestore",
     {L"Windows Update", L"Центр обновления Windows", L"Windows Update", L"Windows Update", L"Windows Update", L"Windows 更新"}},
    {L"controlPanel.securityVisible", L"security", 1, -1, 0xf760, L"panel:5", L"shell32.dll,-32014",
     {L"System and Security", L"Система и безопасность", L"Sistema y seguridad", L"System und Sicherheit", L"Sistema e Segurança", L"系统和安全"}},
    {L"controlPanel.security.maintenance", L"maintenance", 1, 43, 0xe7c1, L"control:Microsoft.ActionCenter", L"shell:{BB64F8A7-BEE7-4E1A-AB8D-7D8273F7FDB6}",
     {L"Security and Maintenance", L"Центр безопасности и обслуживания", L"Seguridad y mantenimiento", L"Sicherheit und Wartung", L"Segurança e Manutenção", L"安全和维护"}},
    {L"controlPanel.security.firewall", L"firewall", 1, 43, 0xf5b4, L"exe:Firewall.cpl", L"shell:{4026492F-2F69-46B8-B9BF-5654FC07E423}",
     {L"Windows Defender Firewall", L"Брандмауэр Защитника Windows", L"Firewall de Windows Defender", L"Windows Defender Firewall", L"Windows Defender Firewall", L"Windows Defender 防火墙"}},
    {L"controlPanel.security.powerOptions", L"powercfg", 1, 43, 0xee63, L"exe:powercfg.cpl", L"shell:{025A5937-A6BE-4686-A844-36FE4BEC8B6D}",
     {L"Power Options", L"Электропитание", L"Opciones de energía", L"Energieoptionen", L"Opções de Energia", L"电源选项"}},
    {L"controlPanel.security.bitlocker", L"bitlocker", 1, 43, 0xe72e, L"control:Microsoft.BitLockerDriveEncryption", L"shell:{D9EF8727-CAC2-4E60-809E-86F80A666C91}",
     {L"BitLocker Drive Encryption", L"Шифрование диска BitLocker", L"Cifrado de unidad BitLocker", L"BitLocker-Laufwerkverschlüsselung", L"Criptografia de Unidade de Disco BitLocker", L"BitLocker 驱动器加密"}},
    {L"controlPanel.networkVisible", L"control_network", 1, -1, 0xee77, L"panel:3", L"shell32.dll,-32010",
     {L"Network and Internet", L"Сеть и Интернет", L"Redes e Internet", L"Netzwerk und Internet", L"Rede e Internet", L"网络和 Internet"}},
    {L"controlPanel.network.sharing", L"sharing", 1, 48, 0xec27, L"control:Microsoft.NetworkAndSharingCenter", L"shell:{8E908FC9-BECC-40F6-915B-F4CA0E70D03D}",
     {L"Network and Sharing Center", L"Центр управления сетями и общим доступом", L"Centro de redes y recursos compartidos", L"Netzwerk- und Freigabecenter", L"Central de Rede e Compartilhamento", L"网络和共享中心"}},
    {L"controlPanel.network.connections", L"ncpa", 1, 48, 0xeda3, L"exe:ncpa.cpl", L"twinui.pcshell.dll,-10912",
     {L"Network Connections", L"Сетевые подключения", L"Conexiones de red", L"Netzwerkverbindungen", L"Conexões de Rede", L"网络连接"}},
    {L"controlPanel.network.internetOptions", L"inetcpl", 1, 48, 0xe774, L"exe:inetcpl.cpl", L"shell:{A3DD4F92-658A-410F-84FD-6FBBBEF2FFFE}",
     {L"Internet Options", L"Свойства браузера", L"Opciones de Internet", L"Internetoptionen", L"Opções da Internet", L"Internet 选项"}},
    {L"controlPanel.hardwareVisible", L"hardware", 1, -1, 0xe7f3, L"panel:2", L"shell32.dll,-32008",
     {L"Hardware and Sound", L"Оборудование и звук", L"Hardware y sonido", L"Hardware und Sound", L"Hardware e Sons", L"硬件和声音"}},
    {L"controlPanel.hardware.deviceManager", L"devmgmt", 1, 52, 0xe912, L"exe:mmc.exe;devmgmt.msc", L"twinui.pcshell.dll,-10916",
     {L"Device Manager", L"Диспетчер устройств", L"Administrador de dispositivos", L"Geräte-Manager", L"Gerenciador de Dispositivos", L"设备管理器"}},
    {L"controlPanel.hardware.sound", L"mmsys", 1, 52, 0xe767, L"exe:mmsys.cpl", L"shell:{F2DDFC82-8F12-4CDD-B7DC-D4FE1425AA4D}",
     {L"Sound", L"Звук", L"Sonido", L"Sound", L"Som", L"声音"}},
    {L"controlPanel.hardware.mouse", L"control_mouse", 1, 52, 0xe962, L"exe:main.cpl", L"shell:{6C8EEC18-8D75-41B2-A177-8831D59D2D50}",
     {L"Mouse", L"Мышь", L"Mouse", L"Maus", L"Mouse", L"鼠标"}},
    {L"controlPanel.hardware.keyboard", L"control_keyboard", 1, 52, 0xe765, L"control:keyboard", L"shell:{725BE8F7-668E-4C7B-8F90-46BDB0936430}",
     {L"Keyboard", L"Клавиатура", L"Teclado", L"Tastatur", L"Teclado", L"键盘"}},
    {L"controlPanel.hardware.controllers", L"joy", 1, 52, 0xe7fc, L"exe:joy.cpl", L"joy.cpl,-1076",
     {L"Game Controllers", L"Игровые устройства", L"Dispositivos de juego", L"Gamecontroller", L"Controladores de Jogo", L"游戏控制器"}},
    {L"controlPanel.programsVisible", L"programs", 1, -1, 0xe71d, L"panel:8", L"shell32.dll,-32006",
     {L"Programs", L"Программы", L"Programas", L"Programme", L"Programas", L"程序"}},
    {L"controlPanel.programs.programsFeatures", L"appwiz", 1, 58, 0xe71d, L"exe:appwiz.cpl", L"shell:{7B81BE6A-CE2B-4676-A29E-EB907A5126C5}",
     {L"Programs and Features", L"Программы и компоненты", L"Programas y características", L"Programme und Features", L"Programas e Recursos", L"程序和功能"}},
    {L"controlPanel.programs.windowsFeatures", L"optionalfeatures", 1, 58, 0xe7b8, L"exe:OptionalFeatures.exe", L"appwiz.cpl,-188",
     {L"Turn Windows features on or off", L"Включение или отключение компонентов Windows", L"Activar o desactivar las características de Windows", L"Windows-Features aktivieren oder deaktivieren", L"Ativar ou desativar recursos do Windows", L"启用或关闭 Windows 功能"}},
    {L"controlPanel.userAccountsVisible", L"user_accounts", 1, -1, 0xe716, L"panel:9", L"shell32.dll,-32002",
     {L"User Accounts", L"Учетные записи пользователей", L"Cuentas de usuario", L"Benutzerkonten", L"Contas de Usuário", L"用户帐户"}},
    {L"controlPanel.userAccounts.credentials", L"credentials", 1, 61, 0xf540, L"control:Microsoft.CredentialManager", L"shell:{1206F5F1-0569-412C-8FEC-3204630DFB70}",
     {L"Credential Manager", L"Диспетчер учетных данных", L"Administrador de credenciales", L"Anmeldeinformationsverwaltung", L"Gerenciador de Credenciais", L"凭据管理器"}},
    {L"controlPanel.userAccounts.uac", L"uac", 1, 61, 0xe7ef, L"exe:UserAccountControlSettings.exe", L"shell32.dll,-24317",
     {L"Change User Account Control settings", L"Изменение параметров контроля учетных записей", L"Cambiar configuración de Control de cuentas de usuario", L"Einstellungen der Benutzerkontensteuerung ändern", L"Alterar configurações de Controle de Conta de Usuário", L"更改用户帐户控制设置"}},
    {L"controlPanel.appearanceVisible", L"appearance", 1, -1, 0xe7f9, L"panel:1", L"shell32.dll,-32018",
     {L"Appearance and Personalization", L"Оформление и персонализация", L"Apariencia y personalización", L"Darstellung und Anpassung", L"Aparência e Personalização", L"外观和个性化"}},
    {L"controlPanel.appearance.explorerOptions", L"explorer_options", 1, 64, 0xec50, L"control:folders", L"shell:{6DFD7C5C-2451-11D3-A299-00C04F8EF6AF}",
     {L"File Explorer Options", L"Параметры Проводника", L"Opciones del Explorador de archivos", L"Explorer-Optionen", L"Opções do Explorador de Arquivos", L"文件资源管理器选项"}},
    {L"controlPanel.appearance.desktopIcons", L"desktop_icons", 1, 64, 0xe7fb, L"exe:rundll32.exe;shell32.dll,Control_RunDLL desk.cpl,,0", L"desk.cpl,-112",
     {L"Desktop Icon Settings", L"Параметры значков рабочего стола", L"Configuración de iconos de escritorio", L"Desktopsymboleinstellungen", L"Configurações dos Ícones da Área de Trabalho", L"桌面图标设置"}},
    {L"controlPanel.appearance.colorManagement", L"colorcpl", 1, 64, 0xe790, L"exe:colorcpl.exe", L"shell:{B2C761C6-29BC-4F19-9251-E6195265BAF1}",
     {L"Color Management", L"Управление цветом", L"Administración del color", L"Farbverwaltung", L"Gerenciamento de Cores", L"颜色管理"}},
    {L"controlPanel.clockRegionVisible", L"clock_region", 1, -1, 0xe917, L"panel:6", L"shell32.dll,-32026",
     {L"Clock and Region", L"Часы и регион", L"Reloj y región", L"Zeit und Region", L"Relógio e Região", L"时钟和区域"}},
    {L"controlPanel.clockRegion.dateTime", L"timedate", 1, 68, 0xe823, L"exe:timedate.cpl", L"shell:{E2E7934B-DCE5-43C4-9576-7FE4F75E7480}",
     {L"Date and Time", L"Дата и время", L"Fecha y hora", L"Datum und Uhrzeit", L"Data e Hora", L"日期和时间"}},
    {L"controlPanel.clockRegion.region", L"intl", 1, 68, 0xe909, L"exe:intl.cpl", L"shell:{62D8ED13-C9D0-4CE8-A914-47DD628FB1B0}",
     {L"Region", L"Региональные стандарты", L"Región", L"Region", L"Região", L"区域"}},
    {L"controlPanel.accessibility", L"control_accessibility", 1, -1, 0xe776, L"panel:7", L"shell32.dll,-32000",
     {L"Ease of Access", L"Специальные возможности", L"Accesibilidad", L"Erleichterte Bedienung", L"Facilidade de Acesso", L"轻松使用"}},
    {L"administration.toolsVisible", L"tools", 2, -1, 0xe90f, L"control:Microsoft.AdministrativeTools", L"tools:Windows Tools",
     {L"Windows Tools", L"Инструменты Windows", L"Herramientas de Windows", L"Windows-Tools", L"Ferramentas do Windows", L"Windows 工具"}},
    {L"administration.tools.userCertificates", L"certmgr", 2, 72, 0xeb95, L"exe:mmc.exe;certmgr.msc", L"certmgr.dll,-246",
     {L"Certificates - Current User", L"Сертификаты - текущий пользователь", L"Certificados: usuario actual", L"Zertifikate - Aktueller Benutzer", L"Certificados - Usuário Atual", L"证书 - 当前用户"}},
    {L"administration.tools.machineCertificates", L"certlm", 2, 72, 0xeb95, L"exe:mmc.exe;certlm.msc", L"certmgr.dll,-193",
     {L"Certificates (Local Computer)", L"Сертификаты (локальный компьютер)", L"Certificados (equipo local)", L"Zertifikate (Lokaler Computer)", L"Certificados (computador local)", L"证书(本地计算机)"}},
    {L"administration.tools.firewallAdvanced", L"wf", 2, 72, 0xf5b4, L"exe:mmc.exe;WF.msc", L"tools:Windows Defender Firewall with Advanced Security",
     {L"Windows Defender Firewall with Advanced Security", L"Монитор брандмауэра Защитника Windows в режиме повышенной безопасности", L"Windows Defender Firewall con seguridad avanzada", L"Windows Defender Firewall mit erweiterter Sicherheit", L"Windows Defender Firewall com Segurança Avançada", L"高级安全 Windows Defender 防火墙"}},
    {L"administration.computerManagementVisible", L"compmgmt", 2, -1, 0xe977, L"native:10918", L"twinui.pcshell.dll,-10918",
     {L"Computer Management", L"Управление компьютером", L"Administración de equipos", L"Computerverwaltung", L"Gerenciamento do Computador", L"计算机管理"}},
    {L"administration.computerManagement.sharedFolders", L"fsmgmt", 2, 76, 0xe838, L"exe:mmc.exe;fsmgmt.msc", L"filemgmt.dll,-3500",
     {L"Shared Folders", L"Общие папки", L"Carpetas compartidas", L"Freigegebene Ordner", L"Pastas compartilhadas", L"共享文件夹"}},
    {L"administration.computerManagement.localUsers", L"lusrmgr", 2, 76, 0xe716, L"exe:mmc.exe;lusrmgr.msc", L"localsec.dll,-5026",
     {L"Local Users and Groups", L"Локальные пользователи и группы", L"Usuarios y grupos locales", L"Lokale Benutzer und Gruppen", L"Usuários e Grupos Locais", L"本地用户和组"}},
    {L"administration.computerManagement.wmi", L"wmimgmt", 2, 76, 0xec7a, L"exe:mmc.exe;WmiMgmt.msc", L"wbem\\wbemcntl.dll,-143",
     {L"WMI Control", L"Управляющий элемент WMI", L"Control WMI", L"WMI-Steuerung", L"Controle WMI", L"WMI 控件"}},
    {L"administration.diskManagementVisible", L"diskmgmt", 2, -1, 0xeda2, L"native:10917", L"twinui.pcshell.dll,-10917",
     {L"Disk Management", L"Управление дисками", L"Administración de discos", L"Datenträgerverwaltung", L"Gerenciamento de Disco", L"磁盘管理"}},
    {L"administration.diskManagement.optimize", L"dfrgui", 2, 80, 0xf0e2, L"exe:dfrgui.exe", L"tools:dfrgui",
     {L"Defragment and Optimize Drives", L"Оптимизация дисков", L"Desfragmentar y optimizar unidades", L"Laufwerke defragmentieren und optimieren", L"Desfragmentar e Otimizar Unidades", L"碎片整理和优化驱动器"}},
    {L"administration.diskManagement.cleanup", L"cleanmgr", 2, 80, 0xea99, L"exe:cleanmgr.exe", L"tools:Disk Cleanup",
     {L"Disk Cleanup", L"Очистка диска", L"Liberador de espacio en disco", L"Datenträgerbereinigung", L"Limpeza de Disco", L"磁盘清理"}},
    {L"administration.diskManagement.recoveryDrive", L"recoverydrive", 2, 80, 0xebc4, L"exe:RecoveryDrive.exe", L"tools:RecoveryDrive",
     {L"Recovery Drive", L"Диск восстановления", L"Unidad de recuperación", L"Wiederherstellungslaufwerk", L"Unidade de Recuperação", L"恢复驱动器"}},
    {L"administration.servicesVisible", L"services", 2, -1, 0xe9f5, L"exe:mmc.exe;services.msc", L"tools:services",
     {L"Services", L"Службы", L"Servicios", L"Dienste", L"Serviços", L"服务"}},
    {L"administration.services.taskScheduler", L"taskschd", 2, 84, 0xe787, L"exe:mmc.exe;taskschd.msc", L"tools:Task Scheduler",
     {L"Task Scheduler", L"Планировщик задач", L"Programador de tareas", L"Aufgabenplanung", L"Agendador de Tarefas", L"任务计划程序"}},
    {L"administration.services.componentServices", L"comexp", 2, 84, 0xe950, L"exe:mmc.exe;comexp.msc", L"tools:Component Services",
     {L"Component Services", L"Службы компонентов", L"Servicios de componentes", L"Komponentendienste", L"Serviços de Componentes", L"组件服务"}},
    {L"administration.eventViewerVisible", L"eventvwr", 2, -1, 0xf0e3, L"native:10914", L"twinui.pcshell.dll,-10914",
     {L"Event Viewer", L"Просмотр событий", L"Visor de eventos", L"Ereignisanzeige", L"Visualizador de Eventos", L"事件查看器"}},
    {L"administration.eventViewer.performance", L"perfmon", 2, 87, 0xf42f, L"exe:perfmon.exe", L"tools:Performance Monitor",
     {L"Performance Monitor", L"Системный монитор", L"Monitor de rendimiento", L"Leistungsüberwachung", L"Monitor de Desempenho", L"性能监视器"}},
    {L"administration.eventViewer.resources", L"resmon", 2, 87, 0xec49, L"exe:resmon.exe", L"tools:Resource Monitor",
     {L"Resource Monitor", L"Монитор ресурсов", L"Monitor de recursos", L"Ressourcenmonitor", L"Monitor de Recursos", L"资源监视器"}},
    {L"administration.eventViewer.reliability", L"reliability", 2, 87, 0xe9d9, L"exe:perfmon.exe;/rel", L"werconcpl.dll,-408",
     {L"Reliability Monitor", L"Монитор стабильности системы", L"Monitor de confiabilidad", L"Zuverlässigkeitsüberwachung", L"Monitor de Confiabilidade", L"可靠性监视程序"}},
    {L"administration.eventViewer.systemInfo", L"msinfo32", 2, 87, 0xe946, L"exe:msinfo32.exe", L"tools:System Information",
     {L"System Information", L"Сведения о системе", L"Información del sistema", L"Systeminformationen", L"Informações do sistema", L"系统信息"}},
    {L"administration.eventViewer.memoryDiagnostic", L"mdsched", 2, 87, 0xeea0, L"exe:MdSched.exe", L"tools:Memory Diagnostics Tool",
     {L"Windows Memory Diagnostic", L"Средство проверки памяти Windows", L"Diagnóstico de memoria de Windows", L"Windows-Speicherdiagnose", L"Diagnóstico de Memória do Windows", L"Windows 内存诊断"}},
    {L"administration.registryVisible", L"regedit", 2, -1, 0xeca5, L"exe:regedit.exe", L"tools:Registry Editor",
     {L"Registry Editor", L"Редактор реестра", L"Editor del Registro", L"Registrierungs-Editor", L"Editor do Registro", L"注册表编辑器"}},
    {L"administration.registry.systemConfiguration", L"msconfig", 2, 93, 0xe912, L"exe:msconfig.exe", L"tools:System Configuration",
     {L"System Configuration", L"Конфигурация системы", L"Configuración del sistema", L"Systemkonfiguration", L"Configuração do Sistema", L"系统配置"}},
    {L"administration.registry.groupPolicy", L"gpedit", 2, 93, 0xe8a6, L"exe:mmc.exe;gpedit.msc", L"gpedit.dll,-337",
     {L"Local Group Policy Editor", L"Редактор локальной групповой политики", L"Editor de directivas de grupo local", L"Editor für lokale Gruppenrichtlinien", L"Editor de Política de Grupo Local", L"本地组策略编辑器"}},
    {L"administration.registry.localSecurity", L"secpol", 2, 93, 0xe72e, L"exe:mmc.exe;secpol.msc", L"tools:Security Configuration Management",
     {L"Local Security Policy", L"Локальная политика безопасности", L"Directiva de seguridad local", L"Lokale Sicherheitsrichtlinie", L"Política de Segurança Local", L"本地安全策略"}},
    {L"administration.terminalVisible", L"terminal", 2, -1, 0xe756, L"native:10960", L"",
     {L"Terminal", L"Терминал", L"Terminal", L"Terminal", L"Terminal", L"终端"}},
    {L"administration.terminal.terminalAdmin", L"terminal_admin", 2, 97, 0xe7ef, L"native:10961", L"",
     {L"Terminal (Admin)", L"Терминал (Администратор)", L"Terminal (Administrador)", L"Terminal (Administrator)", L"Terminal (Administrador)", L"终端管理员"}},
    {L"administration.terminal.powershell", L"powershell", 2, 97, 0xe943, L"exe:WindowsPowerShell/v1.0/powershell.exe", L"twinui.pcshell.dll,-10928",
     {L"Windows PowerShell", L"Windows PowerShell", L"Windows PowerShell", L"Windows PowerShell", L"Windows PowerShell", L"Windows PowerShell"}},
    {L"administration.terminal.commandPrompt", L"cmd", 2, 97, 0xe756, L"exe:cmd.exe", L"twinui.pcshell.dll,-10919",
     {L"Command Prompt", L"Командная строка", L"Símbolo del sistema", L"Eingabeaufforderung", L"Prompt de Comando", L"命令提示符"}},
    {L"commands.run", L"run", 3, -1, 0xe8ad, L"native:10925", L"",
     {L"Run", L"Выполнить", L"Ejecutar", L"Ausführen", L"Executar", L"运行"}},
    {L"commands.taskManager", L"taskmgr", 3, -1, 0xf120, L"native:10921", L"",
     {L"Task Manager", L"Диспетчер задач", L"Administrador de tareas", L"Task-Manager", L"Gerenciador de Tarefas", L"任务管理器"}},
    {L"commands.explorerVisible", L"explorer", 3, -1, 0xec50, L"native:10923", L"",
     {L"File Explorer", L"Проводник", L"Explorador de archivos", L"Explorer", L"Explorador de Arquivos", L"文件资源管理器"}},
    {L"commands.explorer.desktop", L"desktop_folder", 3, 103, 0xe7fb, L"folder:B4BFCC3A-DB2C-424C-B029-7FE99A87C641", L"shell32.dll,-21769",
     {L"Desktop", L"Рабочий стол", L"Escritorio", L"Desktop", L"Área de Trabalho", L"桌面"}},
    {L"commands.explorer.computer", L"this_pc", 3, 103, 0xe7f4, L"folder:0AC0837C-BBF8-452A-850D-79D08E667CA7", L"windows.storage.dll,-9216",
     {L"This PC", L"Этот компьютер", L"Este equipo", L"Dieser PC", L"Este Computador", L"此电脑"}},
    {L"commands.explorer.personal", L"personal", 3, 103, 0xec25, L"folder:F3CE0F7C-4901-4ACC-8648-D5D44B04EF8F", L"shell32.dll,-22076",
     {L"Personal Folder", L"Личная папка", L"Carpeta personal", L"Persönlicher Ordner", L"Pasta Pessoal", L"个人文件夹"}},
    {L"commands.explorer.documents", L"documents", 3, 103, 0xf106, L"folder:FDD39AD0-238F-46AF-ADB4-6C85480369C7", L"windows.storage.dll,-21770",
     {L"Documents", L"Документы", L"Documentos", L"Dokumente", L"Documentos", L"文档"}},
    {L"commands.explorer.pictures", L"pictures", 3, 103, 0xe91b, L"folder:33E28130-4E1E-4676-835A-98395C3BC3BB", L"windows.storage.dll,-21779",
     {L"Pictures", L"Изображения", L"Imágenes", L"Bilder", L"Imagens", L"图片"}},
    {L"commands.explorer.downloads", L"downloads", 3, 103, 0xe896, L"folder:374DE290-123F-4565-9164-39C4925E467B", L"windows.storage.dll,-21798",
     {L"Downloads", L"Загрузки", L"Descargas", L"Downloads", L"Downloads", L"下载"}},
    {L"commands.explorer.recycleBin", L"recycle_bin", 3, 103, 0xe74d, L"folder:B7534046-3ECB-4C18-BE4E-64CD4CB7D6AC", L"shell32.dll,-8964",
     {L"Recycle Bin", L"Корзина", L"Papelera de reciclaje", L"Papierkorb", L"Lixeira", L"回收站"}},
    {L"commands.find", L"search", 3, -1, 0xe721, L"native:10924", L"",
     {L"Search", L"Найти", L"Buscar", L"Suchen", L"Pesquisar", L"搜索"}},
    {L"commands.desktop", L"desktop", 3, -1, 0xe7fb, L"native:10926", L"",
     {L"Desktop", L"Рабочий стол", L"Escritorio", L"Desktop", L"Área de Trabalho", L"桌面"}},
    {L"commands.powerVisible", L"", 3, -1, 0xe7e8, L"power:menu", L"",
     {L"Shut down or sign out", L"Завершение работы или выход из системы", L"Apagar o cerrar sesión", L"Herunterfahren oder abmelden", L"Desligar ou sair", L"关机或注销"}},
    {L"commands.power.lock", L"", 3, 113, 0xe72e, L"lock:session", L"pri:windows.ui.logon/resources/Lock/Text",
     {L"Lock", L"Заблокировать", L"Bloquear", L"Sperren", L"Bloquear", L"锁定"}},
    {L"commands.power.signOut", L"", 3, 113, 0xf3b1, L"power:signOut", L"shell32.dll,-51523",
     {L"Sign out", L"Выход", L"Cerrar sesión", L"Abmelden", L"Sair", L"注销"}},
    {L"commands.power.sleep", L"", 3, 113, 0xe708, L"power:sleep", L"authui.dll,-3019",
     {L"Sleep", L"Спящий режим", L"Suspender", L"Energie sparen", L"Suspender", L"睡眠"}},
    {L"commands.power.hibernate", L"", 3, 113, 0xe823, L"power:hibernate", L"authui.dll,-3022",
     {L"Hibernate", L"Гибернация", L"Hibernar", L"Ruhezustand", L"Hibernar", L"休眠"}},
    {L"commands.power.shutdown", L"", 3, 113, 0xe7e8, L"power:shutdown", L"authui.dll,-3013",
     {L"Shut down", L"Завершение работы", L"Apagar", L"Herunterfahren", L"Desligar", L"关机"}, {3026, 3150}},
    {L"commands.power.restart", L"", 3, 113, 0xe777, L"power:restart", L"authui.dll,-3016",
     {L"Restart", L"Перезагрузка", L"Reiniciar", L"Neu starten", L"Reiniciar", L"重启"}, {3030, 3152}},
};

// The estimated-duration resources use unsigned integers in otherwise exact captions.
bool MatchesPowerCaption(std::wstring_view caption, std::wstring_view pattern) {
    if (pattern.empty()) return false;
    for (auto slot = pattern.find(L"%u"); slot != pattern.npos; slot = pattern.find(L"%u")) {
        if (!caption.starts_with(pattern.substr(0, slot))) return false;
        caption.remove_prefix(slot);
        const auto digits = caption.find_first_not_of(L"0123456789");
        if (digits == 0) return false;
        caption.remove_prefix(digits == caption.npos ? caption.size() : digits);
        pattern.remove_prefix(slot + 2);
    }
    return caption == pattern;
}

enum class PowerPlacement { Hidden, Main, Submenu };

constexpr PowerPlacement PlacePowerAction(bool withUpdate, bool primary, bool enabled) {
    if (primary && !withUpdate) return PowerPlacement::Main;
    return enabled ? PowerPlacement::Submenu : PowerPlacement::Hidden;
}
class ModuleWorkQueue {
public:
    bool Start() {
        const std::lock_guard guard(lock_);
        group_ = CreateThreadpoolCleanupGroup();
        if (!group_) return false;
        InitializeThreadpoolEnvironment(&environment_);
        SetThreadpoolCallbackCleanupGroup(&environment_, group_, nullptr);
        return true;
    }

    bool Submit(PTP_SIMPLE_CALLBACK callback, void* context = nullptr) {
        const std::lock_guard guard(lock_);
        return group_ && TrySubmitThreadpoolCallback(callback, context, &environment_);
    }

    DWORD StartThread(LPTHREAD_START_ROUTINE run, void* context) {
        const std::lock_guard guard(lock_);
        if (!group_) return ERROR_CANCELLED;
        std::erase_if(threads_, [](HANDLE thread) {
            if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0) return false;
            CloseHandle(thread);
            return true;
        });

        // Allocate the slot before starting the thread so Stop cannot miss it.
        auto& thread = threads_.emplace_back();
        thread = CreateThread(nullptr, 0, run, context, 0, nullptr);
        if (thread) return ERROR_SUCCESS;
        const auto error = GetLastError();
        threads_.pop_back();
        return error;
    }

    void Stop() {
        std::vector<HANDLE> threads;
        PTP_CLEANUP_GROUP group;
        {
            const std::lock_guard guard(lock_);
            group = std::exchange(group_, nullptr);
            threads.swap(threads_);
        }
        if (!group) return;
        // Run queued callbacks so they can release their own context.
        CloseThreadpoolCleanupGroupMembers(group, FALSE, nullptr);
        CloseThreadpoolCleanupGroup(group);
        DestroyThreadpoolEnvironment(&environment_);
        for (HANDLE thread : threads) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
        }
    }

private:
    std::mutex lock_;
    std::vector<HANDLE> threads_;
    PTP_CLEANUP_GROUP group_{};
    TP_CALLBACK_ENVIRON environment_{};
};
enum class QuickKeyMode { Off, Visible, All };
enum class QuickKeyAction { Ignore, Launch, Focus, Expand };

struct QuickKeyTarget {
    wchar_t key{};
    bool visible{};
    bool nested{};
    bool opener{};
    bool excluded{};
};

struct QuickKeyDecision {
    QuickKeyAction action{QuickKeyAction::Ignore};
    size_t index{};
    bool operator==(QuickKeyDecision const&) const = default;
};

struct QuickKeyCycle {
    wchar_t key{};
    size_t index{};
    QuickKeyAction last{QuickKeyAction::Ignore};
};

QuickKeyDecision ChooseQuickKey(std::span<QuickKeyTarget const> rows, QuickKeyMode mode,
                               wchar_t key, QuickKeyCycle& cycle) {
    if (mode == QuickKeyMode::Off || !key) {
        cycle = {};
        return {};
    }
    const bool repeating = cycle.key == key;
    size_t count{};
    size_t first = rows.size();
    size_t firstMatch = rows.size();
    size_t next = rows.size();
    int firstPriority = -1;
    for (size_t index = 0; index < rows.size(); ++index) {
        const auto& row = rows[index];
        if (row.key != key || row.excluded || (mode == QuickKeyMode::Visible && !row.visible)) continue;
        if (!count++) firstMatch = index;
        const int priority = row.visible ? (row.nested ? 2 : 1) : 0;
        if (priority > firstPriority) {
            first = index;
            firstPriority = priority;
        }
        if (repeating && index > cycle.index && next == rows.size()) next = index;
    }
    if (!count) {
        cycle = {};
        return {};
    }

    // Wrap in menu order, independent of which submenu the cycle opened.
    const size_t selected = repeating && count > 1 ?
        (next == rows.size() ? firstMatch : next) : first;
    const auto& row = rows[selected];
    if (row.opener && row.visible) {
        cycle = {key, selected, QuickKeyAction::Expand};
        return {QuickKeyAction::Expand, selected};
    }
    if (count == 1 && row.visible &&
        (!repeating || (cycle.last == QuickKeyAction::Focus && cycle.index == selected))) {
        cycle = {};
        return {QuickKeyAction::Launch, selected};
    }
    cycle = {key, selected, QuickKeyAction::Focus};
    return {QuickKeyAction::Focus, selected};
}

struct QuickKeyMark {
    std::wstring caption;
    size_t index{};
    bool operator==(QuickKeyMark const&) const = default;
};

template<typename Fold>
QuickKeyMark MarkQuickKey(std::wstring_view resource, std::wstring_view caption, wchar_t key, Fold fold) {
    std::wstring plain;
    auto nativeIndex = std::wstring::npos;
    for (size_t index = 0; index < resource.size(); ++index) {
        const auto ch = resource[index];
        if (ch == L'&' && index + 1 < resource.size()) {
            const auto next = resource[++index];
            if (next != L'&' && fold(next) == fold(key) && nativeIndex == std::wstring::npos)
                nativeIndex = plain.size();
            plain += next;
        } else {
            plain += ch;
        }
    }
    if (plain == caption && nativeIndex != std::wstring::npos) return {std::move(plain), nativeIndex};
    for (size_t index = 0; index < caption.size(); ++index) {
        if (fold(caption[index]) == fold(key)) return {std::wstring(caption), index};
    }
    auto marked = std::wstring(caption) + L" (";
    const auto index = marked.size();
    marked += key;
    marked += L')';
    return {std::move(marked), index};
}

struct DisplayName {
    std::wstring text;
    size_t mnemonic{std::wstring::npos};
};

template<typename IsKey>
DisplayName ParseDisplayName(std::wstring_view value, IsKey isKey) {
    DisplayName result;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == L'&' && i + 1 < value.size()) {
            if (value[i + 1] == L'&') ++i;
            else if (result.mnemonic == std::wstring::npos && isKey(value[i + 1])) {
                result.mnemonic = result.text.size();
                continue;
            }
        }
        result.text += value[i];
    }
    return result;
}
// A sibling depends on its anchor's final parent, not its original parent.
// Fixed catalog positions form a valid forest and are the last fallback.
namespace Layout {
enum class Position { Default, Before, After, FirstChild, LastChild };
enum class Source { Builtin, Custom };

struct Id {
    std::wstring_view value;
    Source source{Source::Builtin};
    bool operator==(const Id&) const = default;
};

struct Item {
    Id id;
    int parent;
    int group;
};

struct Rule {
    Id item;
    Position position;
    Id anchor;
    std::wstring name;
    bool separator{};
};

struct Node {
    std::vector<int> children;
    std::wstring name;
    int group{};
    bool moved{};
    bool separator{};
};

struct Tree {
    std::vector<int> roots;
    std::vector<Node> nodes;
};

struct Link {
    Position position;
    int anchor;
    size_t priority;
    bool customPlacement;
};

template<typename Reject>
Tree Arrange(std::span<const Item> items, std::span<const Rule> initial,
             std::span<const Rule> overrides, Reject reject) {
    const int count = static_cast<int>(items.size());
    Tree tree;
    tree.nodes.resize(count);
    std::vector<std::vector<Link>> links(count);
    for (int i = 0; i < count; ++i)
        links[i].push_back({Position::Default, items[i].parent, 0, false});
    const auto find = [&](Id id) -> int {
        if (id.value.empty()) return -1;
        const auto it = std::ranges::find(items, id, &Item::id);
        return it == items.end() ? -1 : static_cast<int>(it - items.begin());
    };
    size_t priority = 0;
    const auto apply = [&](std::span<const Rule> rules, bool explicitRule) {
        for (auto const& rule : rules) {
            ++priority;
            const auto index = find(rule.item);
            if (index < 0) continue;
            auto& node = tree.nodes[index];
            if (!rule.name.empty()) node.name = rule.name;
            node.separator |= rule.separator;
            if (rule.position == Position::Default) continue;
            const auto anchor = find(rule.anchor);
            if (anchor < 0 || anchor == index) {
                reject(index, anchor < 0 ? L"unknown anchor" : L"self reference");
                continue;
            }
            links[index].push_back({rule.position, anchor, priority, explicitRule});
        }
    };
    apply(initial, false);
    apply(overrides, true);

    // Anchor references are not necessarily ordering constraints in the
    // same direction. A ring of sibling links with both directions has a
    // valid linear order. Emit it as one block at a member's catalog slot.
    std::vector<std::vector<int>> blocks(count);
    std::vector<Link> selected(count);
    std::vector<bool> inBlock(count);
    std::vector<size_t> choice(count);
    for (int i = 0; i < count; ++i) choice[i] = links[i].size() - 1;
    enum class RingResult { Resolved, Conflict, Pending };
    const auto orderRing = [&](std::span<const int> ring, bool allowFallback) {
        // Include all direct siblings targeting a ring member. Otherwise
        // emitting that member first can invert two "after" rules.
        std::vector<int> degree(count, -1), members(ring.begin(), ring.end());
        for (int i : ring) {
            if (selected[i].position != Position::Before && selected[i].position != Position::After)
                return RingResult::Conflict;
            degree[i] = 0;
        }
        for (int i = 0; i < count; ++i) {
            const auto& link = selected[i];
            if (degree[i] < 0 && (link.position == Position::Before || link.position == Position::After) &&
                degree[link.anchor] == 0) members.push_back(i);
        }
        std::ranges::sort(members, [&](int a, int b) { return selected[a].priority < selected[b].priority; });
        for (int i : members) degree[i] = 0;
        std::vector<std::vector<int>> successors(count);
        std::vector<int> before(count, -1), after(count, -1);
        const auto precedes = [&](int a, int b) {
            successors[a].push_back(b);
            ++degree[b];
        };
        for (int i : members) {
            const auto& link = selected[i];
            const bool left = link.position == Position::Before;
            int& previous = (left ? before : after)[link.anchor];
            if (previous >= 0) precedes(previous, i);
            previous = i;
            if (left) precedes(i, link.anchor);
            else precedes(link.anchor, i);
        }
        std::vector<int> sorted;
        while (sorted.size() < members.size()) {
            const auto ready = std::ranges::find(degree, 0);
            if (ready == degree.end()) return RingResult::Conflict;
            const int i = static_cast<int>(ready - degree.begin());
            sorted.push_back(i);
            degree[i] = -1;
            for (int j : successors[i]) --degree[j];
        }
        // The reference cycle itself has no external anchor. Prefer the
        // earliest catalog slot whose parent does not depend on this ring.
        int slot = count;
        for (int i : ring) {
            int parent = items[i].parent;
            // A path back to our own ring permanently rules out this
            // slot. A path into a different unresolved ring merely has
            // to wait, even if a later root slot is already available.
            int n = 0;
            while (parent >= 0 && n < count && !std::ranges::binary_search(ring, parent)) {
                parent = selected[parent].anchor;
                ++n;
            }
            if (parent < 0) {
                slot = i;
                break;
            }
            if (n == count && !allowFallback) return RingResult::Pending;
        }
        if (slot == count) return RingResult::Pending;
        blocks[slot] = std::move(sorted);
        for (int i : members) {
            inBlock[i] = i != slot;
            selected[i].anchor = i == slot ? items[i].parent : slot;
            selected[i].position = Position::Default;
            selected[i].priority = 0;
        }
        return RingResult::Resolved;
    };

    // Resolve all moves together so a descendant can first leave its
    // original branch. Only retry a weaker alternative on an actual cycle.
    std::vector<int> path, seen(count);
    const auto conflict = [&]() -> int {
        for (int i = 0; i < count; ++i) {
            selected[i] = links[i][choice[i]];
            blocks[i].clear();
            inBlock[i] = false;
        }
        const auto weakest = [&](std::span<const int> ring) {
            int candidate = -1;
            for (int i : ring) {
                if (choice[i] && (candidate < 0 || selected[i].priority < selected[candidate].priority))
                    candidate = i;
            }
            return candidate;
        };
        std::vector<std::vector<int>> pending;
        std::ranges::fill(seen, -1);
        for (int start = 0; start < count; ++start) {
            path.clear();
            int current = start;
            while (current >= 0 && seen[current] == -1) {
                seen[current] = static_cast<int>(path.size());
                path.push_back(current);
                current = selected[current].anchor;
            }
            if (current >= 0 && seen[current] >= 0) {
                auto ring = std::span(path).subspan(seen[current]);
                pending.emplace_back(ring.begin(), ring.end());
                std::ranges::sort(pending.back());
            }
            for (int i : path) seen[i] = -2;
        }
        // Prefer the first catalog slot independently of traversal order.
        // Only take a later slot if no preferred slot can be resolved.
        std::ranges::sort(pending, {}, [](const auto& ring) { return ring.front(); });
        bool allowFallback = false;
        while (!pending.empty()) {
            bool resolved = false;
            for (auto it = pending.begin(); it != pending.end(); ++it) {
                const auto result = orderRing(*it, allowFallback);
                if (result == RingResult::Conflict) return weakest(*it);
                if (result == RingResult::Pending) continue;
                pending.erase(it);
                resolved = true;
                break;
            }
            if (!resolved && allowFallback) return weakest(pending.front());
            allowFallback = !resolved;
        }
        return -1;
    };
    // A cycle can force several commands back to their original parent.
    // Reconsider rules in descending priority. A stronger rule may need
    // a weaker one to use an earlier anchor, not just its original slot.
    if (conflict() >= 0) {
        std::vector<std::pair<int, size_t>> rules;
        for (int i = 0; i < count; ++i)
            for (size_t j = 1; j < links[i].size(); ++j) rules.emplace_back(i, j);
        std::ranges::sort(rules, [&](auto a, auto b) {
            return links[a.first][a.second].priority > links[b.first][b.second].priority;
        });

        // Start with a valid forest, keeping compatible sibling rings.
        for (int i = conflict(); i >= 0; i = conflict()) --choice[i];
        for (auto [i, candidate] : rules) {
            if (candidate <= choice[i]) continue;
            auto previous = choice;
            choice[i] = candidate;
            const auto limit = links[i][candidate].priority;
            int blocked = conflict();
            while (blocked >= 0 && links[blocked][choice[blocked]].priority < limit) {
                --choice[blocked];
                blocked = conflict();
            }
            if (blocked < 0) continue;

            // A catalog fallback itself can point into the cycle. Search
            // for an escape to a root through still undecided alternatives.
            // Never replace a previously accepted, higher-priority rule.
            choice = previous;
            choice[i] = candidate;
            std::vector<int> queue{i}, from(count, -1);
            std::vector<size_t> via(count);
            from[i] = i;
            bool escaped = false;
            for (size_t q = 0; q < queue.size() && !escaped; ++q) {
                const int v = queue[q];
                const bool fixed = links[v][choice[v]].priority >= limit;
                for (size_t n = fixed ? choice[v] + 1 : links[v].size(); n > 0; --n) {
                    const auto& edge = links[v][n - 1];
                    if (!fixed && edge.priority >= limit) continue;
                    if (edge.anchor < 0) {
                        choice[v] = n - 1;
                        for (int k = v; k != i; k = from[k]) choice[from[k]] = via[k];
                        escaped = true;
                        break;
                    }
                    if (from[edge.anchor] < 0) {
                        from[edge.anchor] = v;
                        via[edge.anchor] = n - 1;
                        queue.push_back(edge.anchor);
                    }
                    if (fixed) break;
                }
            }
            if (!escaped || conflict() >= 0) choice = std::move(previous);
        }
        for (auto [i, candidate] : rules)
            if (candidate > choice[i]) reject(i, L"circular placement");
        conflict();
    }

    struct Attachments {
        std::vector<int> before, after, first, children, last;
    };
    std::vector<Attachments> attached(count);
    std::vector<int> order;
    for (int i = 0; i < count; ++i) order.push_back(i);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return selected[a].priority < selected[b].priority;
    });
    std::vector<int> roots;
    for (int i : order) {
        const auto& link = selected[i];
        tree.nodes[i].moved = link.customPlacement;
        if (inBlock[i]) continue; // Emitted by the ring's catalog slot.
        if (link.anchor < 0) roots.push_back(i);
        else {
            auto& anchor = attached[link.anchor];
            switch (link.position) {
            case Position::Before: anchor.before.push_back(i); break;
            case Position::After: anchor.after.push_back(i); break;
            case Position::FirstChild: anchor.first.push_back(i); break;
            case Position::Default: anchor.children.push_back(i); break;
            case Position::LastChild: anchor.last.push_back(i); break;
            }
        }
    }
    const auto emitItem = [&](auto&& self, int i, int group, std::vector<int>& list) {
        auto& node = tree.nodes[i];
        node.group = group;
        for (int child : attached[i].before) self(self, child, group, list);
        list.push_back(i);
        for (int child : attached[i].first) self(self, child, group, node.children);
        for (int child : attached[i].children) self(self, child, group, node.children);
        for (int child : attached[i].last) self(self, child, group, node.children);
        for (int child : attached[i].after) self(self, child, group, list);
    };
    const auto emit = [&](auto&& self, int i, int group, std::vector<int>& list) -> void {
        if (blocks[i].empty()) emitItem(self, i, group, list);
        else for (int member : blocks[i]) emitItem(self, member, group, list);
    };
    for (int root : roots) emit(emit, root, items[root].group, tree.roots);
    return tree;
}

bool ActionEnabled(const Node& node, bool inherited, bool enabled) {
    return enabled && (inherited || node.moved);
}

bool NeedsSeparator(int previousGroup, const Node& node) {
    return previousGroup >= 0 && (node.separator || previousGroup != node.group);
}
} // namespace Layout
namespace Additional {
std::wstring Trim(std::wstring_view value) {
    constexpr auto spaces = L" \t\r\n\v\f\u00A0\u1680\u2000\u2001\u2002\u2003\u2004\u2005\u2006\u2007\u2008\u2009\u200A\u2028\u2029\u202F\u205F\u3000";
    const auto start = value.find_first_not_of(spaces);
    if (start == value.npos) return {};
    return std::wstring(value.substr(start, value.find_last_not_of(spaces) - start + 1));
}

bool Equal(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() && (a.empty() ||
           CompareStringOrdinal(a.data(), static_cast<int>(a.size()), b.data(), static_cast<int>(b.size()), TRUE) == CSTR_EQUAL);
}

std::wstring Expand(std::wstring value) {
    value = Trim(value);
    if (value.size() >= 2 && value.front() == L'"' && value.back() == L'"')
        value = value.substr(1, value.size() - 2);
    if (value.find(L'%') == value.npos || value.find(L"://") != value.npos) return value;
    const DWORD length = ExpandEnvironmentStringsW(value.c_str(), nullptr, 0);
    if (!length) return value;
    std::wstring buffer(length, 0);
    const auto used = ExpandEnvironmentStringsW(value.c_str(), buffer.data(), length);
    if (!used || used > length) return value;
    buffer.resize(used - 1);
    return buffer;
}

std::wstring_view Scheme(std::wstring_view path) {
    const auto end = path.find(L':');
    if (end == path.npos || end < 2) return {};
    const auto name = path.substr(0, end);
    if (!std::ranges::all_of(name, [](wchar_t c) {
            return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
                   (c >= L'0' && c <= L'9') || c == L'+' || c == L'-' || c == L'.';
        })) return {};
    return name;
}

std::wstring Host(std::wstring_view path) {
    const auto scheme = Scheme(path);
    if (!Equal(scheme, L"http") && !Equal(scheme, L"https")) return {};
    path.remove_prefix(scheme.size() + 1);
    if (!path.starts_with(L"//")) return {};
    path.remove_prefix(2);
    path = path.substr(0, path.find_first_of(L"/?#"));
    path.remove_prefix(path.rfind(L'@') + 1);
    if (Equal(path.substr(0, 4), L"www.")) path.remove_prefix(4);
    return std::wstring(path);
}

std::wstring Fallback(std::wstring_view path, std::wstring_view id) {
    if (auto name = Host(path); !name.empty()) return name;
    if (!id.empty()) return std::wstring(id);
    if (auto scheme = Scheme(path); !scheme.empty()) {
        if (Equal(scheme, L"ms-settings") && path.size() > scheme.size() + 1)
            return std::wstring(path.substr(scheme.size() + 1));
        return std::wstring(scheme);
    }
    while (path.size() > 3 && (path.back() == L'\\' || path.back() == L'/')) path.remove_suffix(1);
    const auto file = path.substr(path.find_last_of(L"\\/") + 1);
    if (file.empty()) return std::wstring(path);
    const auto dot = file.rfind(L'.');
    if (dot != file.npos && dot && (Equal(file.substr(dot), L".exe") || Equal(file.substr(dot), L".msc"))) return std::wstring(file.substr(0, dot));
    return std::wstring(file);
}

struct Command {
    std::wstring id, name, path, arguments, directory, icon;
    std::mutex lock;
    std::wstring caption;
};

using List = std::vector<std::shared_ptr<Command>>;

const Command* Find(const List& commands, std::wstring_view id) {
    if (id.empty()) return nullptr;
    for (const auto& command : commands)
        if (Equal(command->id, id)) return command.get();
    return nullptr;
}

std::wstring FileTitle(PCWSTR file) {
    DWORD unused{};
    const auto size = GetFileVersionInfoSizeW(file, &unused);
    if (!size || size > 4 * 1024 * 1024) return {};
    std::vector<BYTE> data(size);
    if (!GetFileVersionInfoW(file, 0, size, data.data())) return {};
    struct Translation { WORD language, page; };
    Translation* table{};
    UINT bytes{};
    if (!VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", reinterpret_cast<void**>(&table), &bytes))
        return {};
    for (const auto field : {L"FileDescription", L"ProductName"}) {
        for (UINT i = 0; i < bytes / sizeof(Translation); ++i) {
            wchar_t key[128]{};
            swprintf_s(key, L"\\StringFileInfo\\%04x%04x\\%s", table[i].language, table[i].page, field);
            PWSTR value{};
            UINT chars{};
            if (VerQueryValueW(data.data(), key, reinterpret_cast<void**>(&value), &chars) && chars > 1)
                return std::wstring(value, chars - 1);
        }
    }
    return {};
}

std::wstring ApplicationName(PCWSTR target, ASSOCF flags) {
    wchar_t name[1024]{};
    DWORD length = ARRAYSIZE(name);
    if (AssocQueryStringW(flags, ASSOCSTR_FRIENDLYAPPNAME, target, nullptr, name, &length) == S_OK)
        return name;
    return {};
}
} // namespace Additional
namespace Icons {
using Additional::Equal;
using Additional::Trim;

wchar_t Automatic(const std::wstring& path, bool folder = false) {
    if (path.empty()) return 0xe8fd;
    const auto scheme = Additional::Scheme(path);
    if (Equal(scheme, L"ms-settings")) return 0xe713;
    if (Equal(scheme, L"http") || Equal(scheme, L"https")) return 0xe774;
    if (Equal(scheme, L"shell")) return 0xe8b7;
    if (!scheme.empty()) return 0xe71b;
    if (path.size() <= 3 && path.size() >= 2 && path[1] == L':' &&
        (path.size() == 2 || path[2] == L'\\' || path[2] == L'/')) return 0xeda2;
    if (folder || path.back() == L'\\' || path.back() == L'/') return 0xe8b7;
    const auto file = PathFindFileNameW(path.c_str());
    const auto ext = PathFindExtensionW(file);
    const auto matches = [](PCWSTR value, std::wstring_view list) {
        while (!list.empty()) {
            const auto end = list.find(L' ');
            if (Equal(value, list.substr(0, end))) return true;
            if (end == list.npos) break;
            list.remove_prefix(end + 1);
        }
        return false;
    };
    if (matches(file, L"cmd.exe pwsh.exe powershell.exe wt.exe conhost.exe wsl.exe cmd pwsh powershell wt wsl")) return 0xe756;
    if (matches(file, L"control.exe control") || Equal(ext,L".cpl")) return 0xe912;
    if (matches(file, L"setup.exe install.exe") || matches(ext,L".msi .msp .msix .appx .appxbundle .msixbundle")) return 0xe7b8;
    if (matches(ext,L".exe .com") || (!*ext && PathIsFileSpecW(path.c_str()))) return 0xecaa;
    if (matches(ext,L".cmd .bat .ps1 .vbs .vbe .js .wsf .py .sh")) return 0xe943;
    if (Equal(ext,L".lnk")) return 0xe8e5;
    if (Equal(ext,L".url")) return 0xeb41;
    if (Equal(ext,L".msc")) return 0xe90f;
    if (matches(ext,L".txt .rtf .pdf .doc .docx .ppt .pptx .xls .xlsx .odt .ods .odp .md .csv .htm .html")) return 0xf106;
    if (matches(ext,L".zip .7z .rar .cab .tar .gz .bz2 .xz .iso")) return 0xf012;
    if (matches(ext,L".png .jpg .jpeg .gif .bmp .tif .tiff .ico .webp .heic .svg .avif")) return 0xe91b;
    if (matches(ext,L".mp3 .wav .flac .aac .ogg .wma .m4a .opus")) return 0xe8d6;
    if (matches(ext,L".mp4 .mkv .avi .wmv .webm .mov .m4v .mpeg")) return 0xe8b2;
    return 0xe7c3;
}

enum class Kind { Automatic, None, Glyph, Explorer, File };
struct Source {
    Kind kind{};
    wchar_t glyph{};
    std::wstring path;
    int index{};
};

Source Parse(std::wstring value) {
    value = Trim(value);
    if (value.empty() || Equal(value, L"auto")) return {};
    if (Equal(value, L"none")) return {Kind::None};
    if (Equal(value, L"explorer")) return {Kind::Explorer};
    static constexpr struct { PCWSTR name; wchar_t code; } symbols[] = {
        {L"AppIconDefault", 0xecaa},
        {L"Apps", 0xed35},
        {L"OpenInNewWindow", 0xe8a7},
        {L"Package", 0xe7b8},
        {L"ProvisioningPackage", 0xe835},
        {L"Download", 0xe896},
        {L"CommandPrompt", 0xe756},
        {L"Code", 0xe943},
        {L"Go", 0xe8ad},
        {L"DeveloperTools", 0xec7a},
        {L"BulletedList", 0xe8fd},
        {L"ViewAll", 0xe8a9},
        {L"GlobalNavButton", 0xe700},
        {L"Folder", 0xe8b7},
        {L"FolderOpen", 0xe838},
        {L"FileExplorer", 0xec50},
        {L"HardDrive", 0xeda2},
        {L"ThisPC", 0xec4e},
        {L"TVMonitor", 0xe7f4},
        {L"OpenFile", 0xe8e5},
        {L"Globe", 0xe774},
        {L"Link", 0xe71b},
        {L"World", 0xe909},
        {L"Settings", 0xe713},
        {L"Processing", 0xe9f5},
        {L"Manage", 0xe912},
        {L"Repair", 0xe90f},
        {L"System", 0xe770},
        {L"Document", 0xe8a5},
        {L"Page", 0xe7c3},
        {L"PageList", 0xf106},
        {L"ZipFolder", 0xf012},
        {L"Library", 0xe8f1},
        {L"Photo", 0xe91b},
        {L"Picture", 0xe8b9},
        {L"Camera", 0xe722},
        {L"Audio", 0xe8d6},
        {L"MusicNote", 0xec4f},
        {L"MusicAlbum", 0xe93c},
        {L"Movies", 0xe8b2},
        {L"Slideshow", 0xe786},
        {L"Video", 0xe714},
        {L"Unknown", 0xe9ce},
        {L"AllApps", 0xe71d},
        {L"Work", 0xe821},
        {L"OpenLocal", 0xe8da},
        {L"PreviewLink", 0xe8a1},
        {L"FolderList", 0xf2ce},
        {L"PhotoCollection", 0xe7aa},
        {L"Headphone", 0xe7f6},
        {L"Play", 0xe768},
        {L"SwitchApps", 0xe8f9},
        {L"Admin", 0xe7ef},
        {L"Diagnostic", 0xe9d9},
        {L"PC1", 0xe977},
        {L"Website", 0xeb41},
        {L"FolderFill", 0xe8d5},
        {L"GridViewSmall", 0xf232},
    };
    for (auto [name, glyph] : symbols)
        if (Equal(name, value)) return {Kind::Glyph, glyph};
    if (value.size() == 4 && value.find_first_not_of(L"0123456789ABCDEFabcdef") == value.npos) {
        const auto code = wcstoul(value.c_str(), nullptr, 16);
        if (code >= 0xe000 && code <= 0xf8ff) return {Kind::Glyph, static_cast<wchar_t>(code)};
    }
    int index{};
    if (const auto comma = value.rfind(L','); comma != value.npos) {
        const auto suffix = Trim(value.substr(comma + 1));
        wchar_t* end{};
        const auto number = wcstoll(suffix.c_str(), &end, 10);
        if (!suffix.empty() && !*end && number >= INT_MIN && number <= INT_MAX) {
            index = static_cast<int>(number);
            value.resize(comma);
        }
    }
    value = Additional::Expand(value);
    if (value.empty() || !*PathFindExtensionW(value.c_str())) return {};
    return {Kind::File, 0, std::move(value), index};
}

// Do not resolve network resources during menu warm-up. In particular, never
// probe the target to determine if it is a directory on a disconnected share.
template<class IsMapped>
bool NetworkPath(std::wstring_view path, IsMapped mapped) {
    if (path.empty()) return false;
    const auto slash = [](wchar_t c) { return c == L'\\' || c == L'/'; };
    // File URIs may name remote shares, including escaped forms.
    if (Equal(Additional::Scheme(path), L"file")) return true;
    if (path.size() >= 2 && slash(path[0]) && slash(path[1])) {
        // Keep extended local drive paths. Other device and UNC paths use auto.
        if (path.size() < 6 || path[2] != L'?' || !slash(path[3]) || path[5] != L':') return true;
        path.remove_prefix(4);
    }
    return path.size() >= 2 && path[1] == L':' && mapped(path[0]);
}

bool NetworkPath(std::wstring_view path) {
    return NetworkPath(path, [](wchar_t drive) {
        const wchar_t root[] = {drive, L':', L'\\', 0};
        return PathIsNetworkPathW(root) || GetDriveTypeW(root) == DRIVE_REMOTE;
    });
}

bool CanLoadPixels(const Source& spec, bool networkTarget) {
    if (spec.kind == Kind::Explorer) return !networkTarget;
    return spec.kind == Kind::File && !NetworkPath(spec.path);
}

struct Pair {
    Source light;
    std::optional<Source> dark;
    explicit Pair(std::wstring const& value) {
        const auto bar = value.find(L'|');
        light = Parse(value.substr(0, bar));
        if (bar != value.npos) dark = Parse(value.substr(bar + 1));
    }
};
} // namespace Icons
namespace Elevation {
bool Supported(const std::wstring& path) {
    if (path.empty() || !Additional::Scheme(path).empty() || path.starts_with(L"::")) return false;
    const auto ext = PathFindExtensionW(path.c_str());
    for (auto type : {L".exe", L".com", L".cmd", L".bat", L".msc", L".lnk", L".cpl"})
        if (Additional::Equal(ext, type)) return true;
    return !*ext && PathIsFileSpecW(path.c_str());
}

bool CanRetry(DWORD error) {
    switch (error) {
    case ERROR_ACCESS_DENIED:
    case ERROR_PRIVILEGE_NOT_HELD:
    case ERROR_ELEVATION_REQUIRED:
    case ERROR_NO_ASSOCIATION:
    case ERROR_NOT_SUPPORTED:
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND:
    case ERROR_BAD_EXE_FORMAT:
    case ERROR_INVALID_FUNCTION:
    case ERROR_SERVICE_DISABLED:
    case ERROR_ACCESS_DISABLED_BY_POLICY:
        return true;
    default:
        return false;
    }
}

template<class Translate>
wchar_t InputKey(bool shift, Translate translate) {
    const wchar_t actual = translate(false);
    return actual || !shift ? actual : translate(true);
}

// A successful start or a declined consent prompt is final. Only retry
// when the shell reported that it couldn't start the elevated action.
template<class Elevated, class Normal>
DWORD Run(bool request, Elevated elevated, Normal normal) {
    if (request) {
        const DWORD error = elevated();
        if (!CanRetry(error)) return error;
    }
    return normal();
}
} // namespace Elevation

constexpr UINT iconSize = 32;
using Pixels = std::array<BYTE, iconSize * iconSize * 4>;
struct IconValue {
    wchar_t glyph{};
    std::shared_ptr<const Pixels> pixels;
};
struct IconEntry {
    std::wstring text;
    std::mutex lock;
    IconValue light, dark;
    IconEntry(std::wstring value, wchar_t fallback) : text(std::move(value)) {
        Icons::Pair pair(text);
        light.glyph = pair.light.kind == Icons::Kind::None ? 0 : fallback;
        dark.glyph = !pair.dark ? light.glyph : pair.dark->kind == Icons::Kind::None ? 0 : fallback;
    }
};

enum class HoverMode { Immediate, Delayed, Arrow, ArrowClick };
enum class HoverZone { Outside, Body, Arrow };

struct Settings {
    HoverMode mode{};
    QuickKeyMode quickKeys{};
    bool shiftAsAdmin{};
    bool hideAdminCommands{};
    bool showHandCursor{};
    bool terminalAsAdmin{};
    std::shared_ptr<const Layout::Tree> layout;
    Additional::List additional;
    std::vector<std::shared_ptr<IconEntry>> icons;
    std::wstring primaryPowerAction;
    std::array<bool, std::size(sectionEnabledKeys)> enabledSections{};
    std::array<bool, std::size(catalog)> enabled{};
};

struct MenuSession;

struct Destination {
    CatalogItem const* item{};
    C::MenuFlyoutItem original{nullptr};
    unsigned powerKeyCaption{};
    std::shared_ptr<Additional::Command> custom;

    bool HasAction() const { return item || (custom && !custom->path.empty()); }
};

struct MenuKeyRow {
    C::MenuFlyoutItemBase element{nullptr};
    C::MenuFlyoutSubItem parent{nullptr};
    Destination destination;
    wchar_t key{};
    std::optional<QuickKeyMark> mark;
    X::FrameworkElement::Loaded_revoker loaded;
};

struct MenuKeyPresenter {
    C::MenuFlyoutPresenter element{nullptr};
    X::UIElement::PreviewKeyDown_revoker keyDown;
};

struct RowInteraction {
    MenuSession* owner{};
    Destination destination;
    C::MenuFlyoutSubItem split{nullptr};
    HoverMode mode{};
    C::Grid layout{nullptr};
    X::FrameworkElement chevron{nullptr};
    C::Canvas arrowLayer{nullptr};
    C::Border arrowBackground{nullptr};
    X::VisualStateGroup commonStates{nullptr};
    AV::IExpandCollapseProvider expand{nullptr};
    X::DispatcherTimer hoverUpdate{nullptr};
    HoverZone zone{HoverZone::Outside};
    bool openOnUpdate{};
    std::optional<uint32_t> pressedPointer;
    HoverZone pressedZone{HoverZone::Outside};
    winrt::Windows::Foundation::IInspectable forwardEnter{nullptr};
    ~RowInteraction() {
        if (forwardEnter) {
            try { split.RemoveHandler(X::UIElement::PointerEnteredEvent(), forwardEnter); }
            catch (...) { Wh_Log(L"Could not detach submenu enter handler"); }
        }
    }
    X::UIElement::PointerPressed_revoker pointerPressed;
    X::UIElement::PointerReleased_revoker pointerReleased;
    X::UIElement::PointerMoved_revoker pointerMoved;
    X::UIElement::PointerEntered_revoker pointerEntered;
    X::UIElement::PointerExited_revoker pointerExited;
    X::UIElement::PointerCanceled_revoker pointerCanceled;
    X::VisualStateGroup::CurrentStateChanged_revoker visualStateChanged;
    X::DispatcherTimer::Tick_revoker tick;
};

struct CursorEvents {
    X::UIElement::PointerEntered_revoker entered;
    X::UIElement::PointerMoved_revoker moved;
    X::UIElement::PointerExited_revoker exited;
};

struct SubmenuCleanup {
    std::vector<X::XamlRoot> roots;
    std::vector<C::MenuFlyoutItemBase> items;
    ULONGLONG retryUntil{};
};

struct MenuSession {
    C::MenuFlyout menu{nullptr};
    std::vector<C::MenuFlyoutItemBase> original;
    bool menuChanged{};
    bool closing{};
    HCURSOR commandCursor{};
    HCURSOR previousCursor{};
    X::UIElement cursorElement{nullptr};
    std::vector<std::unique_ptr<RowInteraction>> rows;
    SubmenuCleanup submenus;
    std::vector<C::MenuFlyoutItem::Click_revoker> clicks;
    std::vector<CursorEvents> cursorEvents;
    QuickKeyMode quickKeys{};
    bool shiftAsAdmin{};
    C::MenuFlyoutItem adminTerminal{nullptr};
    QuickKeyCycle keyCycle;
    std::vector<MenuKeyRow> keyRows;
    std::vector<MenuKeyPresenter> keyPresenters;
    C::MenuFlyoutItemBase focusWhenLoaded{nullptr};
    X::DispatcherTimer keyLaunch{nullptr};
    X::DispatcherTimer::Tick_revoker keyLaunchTick;
    P::FlyoutBase::Opened_revoker opened;
    P::FlyoutBase::Closing_revoker closingEvent;
    P::FlyoutBase::Closed_revoker closed;
};

[[clang::no_destroy]] std::unique_ptr<MenuSession> session;
// Holds XAML references that must be released on the taskbar thread.
[[clang::no_destroy]] std::optional<std::vector<SubmenuCleanup>> pendingSubmenuCleanups;
std::mutex captionLock;
std::array<std::wstring, std::size(catalog)> systemCaptionCache;
std::mutex settingsLock;
Settings settings;
std::atomic<bool> unloading;
ModuleWorkQueue moduleWorkQueue;
std::atomic<unsigned> settingsNavigationGeneration;
HWND trayWindow;
HWND subclassRetryWindow;
std::atomic<DWORD> trayThread;
UINT setupMessage;
constexpr WPARAM sweepClosedSubmenus = 2;
constexpr WPARAM resetNativeAccessKeys = 3;
constexpr WPARAM updateStartButton = 4;
bool subclassPresent;
constexpr DWORD taskbarRetryInterval = 250;
constexpr DWORD taskbarSlowRetryInterval = 2'000;
constexpr ULONGLONG taskbarFastRetryDuration = 60'000;
PTP_TIMER taskbarStartupTimer;
ULONGLONG taskbarFastRetryDeadline;
SRWLOCK taskbarStartupLock = SRWLOCK_INIT;

using ShowAt = HRESULT(WINAPI*)(void*, void*);
using ShowAtOptions = HRESULT(WINAPI*)(void*, void*, void*);
ShowAt originalShowAt;
ShowAtOptions originalShowAtOptions;

template<typename Function>
void OnRow(RowInteraction* row, Function&& function) noexcept {
    if (unloading || !session || session.get() != row->owner) return;
    try {
        function(*row);
    } catch (...) {
        Wh_Log(L"Menu input handler failed");
    }
}

// Windhawk has no list length. A new row can contain only the fields edited
// by the user. Check all fields before counting a gap, including the first row.
template<class ReadRow>
void ScanCommandRows(ReadRow readRow) {
    constexpr int maxGap = 64;
    int empty = 0;
    for (int i = 0; empty <= maxGap && i < INT_MAX; ++i) {
        bool present = false;
        const auto read = [&](PCWSTR key) {
            const auto field = WindhawkUtils::StringSetting::make(key, i);
            if (*field.get()) present = true;
            return std::wstring(field.get());
        };
        const auto flag = [&](PCWSTR key) {
            const bool value = Wh_GetIntSetting(key, i) != 0;
            if (value) present = true;
            return value;
        };
        readRow(i, read, flag);
        empty = present ? 0 : empty + 1;
    }
}

Additional::List ReadAdditional() {
    Additional::List commands;
    if (!Wh_GetIntSetting(L"additionalEnabled")) return commands;
    ScanCommandRows([&](int i, auto read, auto) {
        auto id = Additional::Trim(read(L"additional[%d].id"));
        auto name = read(L"additional[%d].name");
        auto icon = read(L"additional[%d].icon");
        auto path = Additional::Expand(read(L"additional[%d].command.path"));
        auto arguments = read(L"additional[%d].command.arguments");
        auto directory = Additional::Expand(read(L"additional[%d].command.directory"));
        if (id.empty() && name.empty() && path.empty()) return;
        auto command = std::make_shared<Additional::Command>();
        command->id = std::move(id);
        command->name = std::move(name);
        command->icon = std::move(icon);
        command->path = std::move(path);
        command->arguments = std::move(arguments);
        command->directory = std::move(directory);
        if (Additional::Find(commands, command->id)) {
            Wh_Log(L"Duplicate additional command identifier at row %d. Keeping the first entry", i + 1);
            command->id.clear();
        }
        command->caption = Additional::Fallback(command->path, command->id);
        commands.push_back(std::move(command));
    });
    return commands;
}

Layout::Tree ReadLayout(Settings& next) {
    auto const& additional = next.additional;
    using namespace Layout;
    std::vector<Item> items;
    for (const auto& entry : catalog) items.push_back({{entry.uid}, entry.parent, entry.group});
    for (auto const& command : additional)
        items.push_back({{command->id, Source::Custom}, -1, static_cast<int>(std::size(sectionEnabledKeys))});
    const auto lookup = [&](std::wstring_view value) -> Id {
        for (auto const& item : items) if (item.id.source == Source::Builtin && item.id.value == value) return item.id;
        return {};
    };
    std::vector<Rule> rules;
    if (Wh_GetIntSetting(L"commandOverridesEnabled")) {
        ScanCommandRows([&](int, auto read, auto) {
            const auto id = lookup(read(L"commandOverrides[%d].item"));
            const auto name = read(L"commandOverrides[%d].name");
            const auto text = Additional::Trim(read(L"commandOverrides[%d].icon"));
            if (id.value.empty()) return;
            if (!text.empty()) {
                const auto found = std::ranges::find(catalog, id.value, &CatalogItem::uid);
                if (found != std::end(catalog))
                    next.icons[found - catalog] = std::make_shared<IconEntry>(text, found->glyph);
            }
            if (!name.empty()) rules.push_back({id, Position::Default, {}, name});
        });
    }
    if (Wh_GetIntSetting(L"placementEnabled")) {
        const auto resolve = [&](std::wstring_view builtIn, std::wstring_view identifier, int row) -> Id {
            const auto value = Additional::Trim(identifier);
            if (value.empty()) return lookup(builtIn);
            if (const auto* found = Additional::Find(additional, value)) return {found->id, Source::Custom};
            Wh_Log(L"Unresolved additional command in placement row %d", row + 1);
            return {};
        };
        ScanCommandRows([&](int i, auto read, auto flag) {
            const auto selected = read(L"placement[%d].item");
            const auto custom = read(L"placement[%d].custom");
            const auto value = read(L"placement[%d].position");
            const auto anchor = read(L"placement[%d].related.item");
            const auto related = read(L"placement[%d].related.custom");
            const bool separator = flag(L"placement[%d].separator");
            const auto id = resolve(selected, custom, i);
            if (id.value.empty()) return;
            const auto mode = value == L"first" ? Position::FirstChild :
                              value == L"last" ? Position::LastChild :
                              value == L"after" ? Position::After :
                              value == L"before" ? Position::Before : Position::Default;
            Id target{};
            if (mode != Position::Default) {
                target = resolve(anchor, related, i);
                if (target.value.empty() && !Additional::Trim(related).empty()) return;
            }
            rules.push_back({id, mode, target, {}, separator});
        });
    }
    return Arrange(items, {}, rules, [](int index, PCWSTR reason) {
        Wh_Log(L"Skipped placement of command %d: %s", index + 1, reason);
    });
}

namespace StartButton {

enum class Icon { Default, Cutouts, Rotation };

constexpr Icon ParseIcon(std::wstring_view name) {
    return name == L"cutouts" ? Icon::Cutouts :
           name == L"rotation" ? Icon::Rotation : Icon::Default;
}

struct Options {
    bool leftClick{};
    Icon icon{};
    bool Active() const { return leftClick || icon != Icon::Default; }
    bool operator==(Options const&) const = default;
};

// XAML coordinates are in DIPs relative to the island. Pointer messages
// carry physical screen coordinates, also on monitors above or left of it.
struct Bounds {
    float x, y, width, height;

    Bounds OnScreen(long originX, long originY, float scale) const {
        return {originX + x * scale, originY + y * scale, width * scale, height * scale};
    }

    bool Contains(long px, long py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }
};

enum class Action { Pass, Consume, QuickLink, Start };

// The taskbar has one mouse cursor. Pair only presses begun on Start with
// a matching release on the same button.
struct Gesture {
    unsigned button{};

    Action Down(unsigned which, bool overStart) {
        button = 0;
        if (!overStart || (which != 1 && which != 2)) return Action::Pass;
        button = which;
        return Action::Consume;
    }

    Action Up(unsigned which, bool overStart) {
        const unsigned pressed = std::exchange(button, 0u);
        if (!pressed || which != pressed) return Action::Pass;
        if (!overStart) return Action::Consume;
        return pressed == 1 ? Action::QuickLink : Action::Start;
    }
};

struct Point { float x, y; };
struct Curve { Point from, a, b, to; };

// Centered 23 px mark, 1.5 px gutter, 3 px cuts. Only the top left
// tile is needed. Windows orients the other three in their own layers.
constexpr Curve cutouts[] = {
    {{-11.5000f, -9.2500f}, {-11.5000f, -10.4926f}, {-10.4926f, -11.5000f}, {-9.2500f, -11.5000f}},
    {{-4.1642f, -11.5000f}, {-3.8990f, -11.5000f}, {-3.6446f, -11.3946f}, {-3.4571f, -11.2071f}},
    {{-1.0429f, -8.7929f}, {-0.8554f, -8.6054f}, {-0.7500f, -8.3510f}, {-0.7500f, -8.0858f}},
    {{-0.7500f, -1.2500f}, {-0.7500f, -0.9739f}, {-0.9739f, -0.7500f}, {-1.2500f, -0.7500f}},
    {{-8.0858f, -0.7500f}, {-8.3510f, -0.7500f}, {-8.6054f, -0.8554f}, {-8.7929f, -1.0429f}},
    {{-11.2071f, -3.4571f}, {-11.3946f, -3.6446f}, {-11.5000f, -3.8990f}, {-11.5000f, -4.1642f}},
};

// The upper tile of the rotated design, before fitting 25 units to 24 px.
constexpr Curve rotation[] = {
    {{-1.5910f, -11.8410f}, {-1.1690f, -12.2629f}, {-0.5967f, -12.5000f}, {0.0000f, -12.5000f}},
    {{0.0000f, -12.5000f}, {0.5967f, -12.5000f}, {1.1690f, -12.2629f}, {1.5910f, -11.8410f}},
    {{5.4786f, -7.9534f}, {5.8691f, -7.5629f}, {5.8691f, -6.9297f}, {5.4786f, -6.5392f}},
    {{0.3536f, -1.4142f}, {0.1583f, -1.2190f}, {-0.1583f, -1.2190f}, {-0.3536f, -1.4142f}},
    {{-5.4786f, -6.5392f}, {-5.8691f, -6.9297f}, {-5.8691f, -7.5629f}, {-5.4786f, -7.9534f}},
};

struct Tile {
    float m11, m12, m21, m22, x, y;

    int Quadrant() const {
        // Taskbar's path is drawn in negative local coordinates. Reject
        // unknown transforms rather than changing an unrelated visual.
        constexpr Tile expected[] = {
            {1, 0, 0, 1, 12, 13}, {0, 1, -1, 0, 11, 13},
            {0, -1, 1, 0, 12, 12.063f}, {-1, 0, 0, -1, 11, 12},
        };
        for (int i = 0; i < 4; ++i) {
            const auto t = expected[i];
            if (std::abs(m11 - t.m11) < .001f && std::abs(m12 - t.m12) < .001f &&
                std::abs(m21 - t.m21) < .001f && std::abs(m22 - t.m22) < .001f &&
                std::abs(x - t.x) < .1f && std::abs(y - t.y) < .1f) return i;
        }
        return -1;
    }

    Point Local(Point point, Icon style) const {
        // Invert the layer's orthonormal transform for the center only.
        // The shape itself is already in tile coordinates.
        const bool rotated = style == Icon::Rotation;
        const float dx = (rotated ? 12.f : 11.5f) - x;
        const float dy = (rotated ? 12.f : 12.5f) - y;
        const float scale = rotated ? 24.f / 25.f : 1.f;
        return {m11 * dx + m12 * dy + point.x * scale,
                m21 * dx + m22 * dy + point.y * scale};
    }

    Point GradientShift() const {
        const auto target = Local({0.f, -6.75f}, Icon::Rotation);
        return {target.x + 6.5f, target.y + 6.5f};
    }
};

// Windows may add animation states or decoration. Only the four pane
// positions are required, not the number or order of their layers.
struct LogoLayout {
    std::array<bool, 4> present{};

    bool Include(const Tile& tile, bool filledPath) {
        if (!filledPath) return false;
        const int pane = tile.Quadrant();
        if (pane < 0) return false;
        present[pane] = true;
        return true;
    }

    bool Complete() const {
        return present[0] && present[1] && present[2] && present[3];
    }
};

}  // namespace StartButton

namespace StartButton {
namespace Composition = winrt::Windows::UI::Composition;
using Brush = Composition::CompositionLinearGradientBrush;
using Shape = Composition::CompositionSpriteShape;
using Visual = Composition::Visual;
using Element = X::FrameworkElement;
using D2DPath = winrt::com_ptr<ID2D1PathGeometry>;
using Vector = winrt::Windows::Foundation::Numerics::float2;

Options options;
std::atomic<bool> resolved;

// Resolve the taskbar host only for the two opt-in features. Nothing here
// is hooked: the two getters return MSVC shared_ptr<TaskbarHost> by value.
struct Host {
    using Getter = void* (WINAPI*)(void*, void**);
    void* primarySite{};
    void* secondarySite{};
    Getter primary{};
    Getter secondary{};
    void (WINAPI* release)(void*){};
    void* height{};
    unsigned elementOffset{};

    bool Resolve() {
        const auto module = GetModuleHandleW(L"taskbar.dll");
        if (!module) return false;
        // taskbar.dll
        WindhawkUtils::SYMBOL_HOOK symbols[] = {
            {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &primarySite},
            {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &primary},
            {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &secondarySite, nullptr, true},
            {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"}, &secondary, nullptr, true},
            {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &release},
            {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &height},
        };
        if (!WindhawkUtils::HookSymbols(module, symbols, std::size(symbols))) return false;
        // FrameHeight accesses the XAML frame. Accept only known instructions
        // that encode its field offset, never guess an offset on a new build.
#if defined(_M_X64)
        const auto p = static_cast<const BYTE*>(height);
        if (p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xec &&
            p[4] == 0x48 && p[5] == 0x83 && p[6] == 0xc1) elementOffset = p[7];
#elif defined(_M_ARM64)
        const auto p = static_cast<const DWORD*>(height);
        if (p[0] == 0xd503237f && (p[1] & 0xffc07fff) == 0xa9807bfd &&
            p[2] == 0x910003fd && (p[3] & 0xfff00fe0) == 0xf8400c00)
            elementOffset = (p[3] >> 12) & 511;
#endif
        return elementOffset && elementOffset < 128 && elementOffset % sizeof(void*) == 0;
    }

    Element Frame(HWND bar, bool second) const {
        const auto get = second ? secondary : primary;
        const auto site = second ? secondarySite : primarySite;
        const auto band = second ? FindWindowExW(bar, nullptr, L"WorkerW", nullptr) :
                                 static_cast<HWND>(GetPropW(bar, L"TaskbandHWND"));
        if (!get || !site || !band || GetWindowThreadProcessId(band, nullptr) != GetCurrentThreadId())
            return nullptr;
        auto ptr = reinterpret_cast<void**>(GetWindowLongPtrW(band, 0));
        if (!ptr) return nullptr;
        MEMORY_BASIC_INFORMATION mem{};
        if (!VirtualQuery(ptr, &mem, sizeof(mem)) || mem.State != MEM_COMMIT ||
            (mem.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return nullptr;
        const auto remaining = mem.RegionSize - (reinterpret_cast<uintptr_t>(ptr) -
                                                  reinterpret_cast<uintptr_t>(mem.BaseAddress));
        const auto end = ptr + std::min<size_t>(20, remaining / sizeof(void*));
        auto self = std::find(ptr, end, site);
        if (self == end) return nullptr;
        void* shared[2]{};
        get(self, shared);
        Element frame{nullptr};
        if (shared[0] && shared[1]) {
            const auto object = *reinterpret_cast<IUnknown**>(static_cast<BYTE*>(shared[0]) + elementOffset);
            if (object) object->QueryInterface(winrt::guid_of<Element>(), winrt::put_abi(frame));
        }
        if (shared[1]) release(shared[1]);
        return frame;
    }
} host;

Element Find(X::DependencyObject const& parent, bool icon) {
    using Tree = X::Media::VisualTreeHelper;
    const int count = Tree::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        const auto child = Tree::GetChild(parent, i);
        if (auto element = child.try_as<Element>()) {
            if (icon ? element.Name() == L"Icon" :
                (winrt::get_class_name(element) == L"Taskbar.ExperienceToggleButton" &&
                 X::Automation::AutomationProperties::GetAutomationId(element) == L"StartButton")) return element;
        }
        if (auto found = Find(child, icon)) return found;
    }
    return nullptr;
}

// Apartment-bound adapter used synchronously by CompositionPath. Never
// attach a path to Explorer if it retains a reference to our COM object.
struct GeometrySource : winrt::implements<GeometrySource, winrt::non_agile,
        winrt::no_weak_ref, winrt::Windows::Graphics::IGeometrySource2D, IQuickLinkGeometryInterop> {
    D2DPath path;
    explicit GeometrySource(D2DPath value) : path(std::move(value)) {}
    HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** result) noexcept override {
        if (!result) return E_POINTER;
        *result = path.get();
        path->AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry** result) noexcept override {
        if (!result) return E_POINTER;
        *result = nullptr;
        return E_NOTIMPL;
    }
};

Composition::CompositionPath MakePath(ID2D1Factory& factory, Tile tile, Icon style) {
    D2DPath path;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    winrt::check_hresult(factory.CreatePathGeometry(path.put()));
    winrt::check_hresult(path->Open(sink.put()));
    const auto point = [&](Point pt) {
        const auto p = tile.Local(pt, style);
        return D2D1_POINT_2F{p.x, p.y};
    };
    const std::span<const Curve> curves = style == Icon::Rotation ?
        std::span<const Curve>(rotation) : std::span<const Curve>(cutouts);
    sink->BeginFigure(point(curves.front().from), D2D1_FIGURE_BEGIN_FILLED);
    for (const auto& curve : curves) {
        if (&curve != curves.data()) sink->AddLine(point(curve.from));
        const D2D1_BEZIER_SEGMENT segment{point(curve.a), point(curve.b), point(curve.to)};
        sink->AddBezier(&segment);
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    winrt::check_hresult(sink->Close());
    // Keep the adapter until after destruction of any rejected CompositionPath,
    // including a failed constructor. Windows normally copies the D2D geometry.
    struct LocalSource {
        winrt::com_ptr<GeometrySource> value;
        bool SoleOwner() const noexcept {
            value->AddRef();
            return value->Release() == 1;
        }
        ~LocalSource() {
            if (SoleOwner()) return;
            // An unsupported compositor retained the adapter independently.
            // Its eventual Release must still have valid code, even if the
            // mod is disabled. Never block Explorer waiting for that call.
            HMODULE module{};
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                               reinterpret_cast<LPCWSTR>(&host), &module);
            Wh_Log(L"Unexpected retained geometry source, keeping its module mapped");
        }
    } source{winrt::make_self<GeometrySource>(std::move(path))};
    Composition::CompositionPath result(source.value.as<winrt::Windows::Graphics::IGeometrySource2D>());
    if (!source.SoleOwner()) return nullptr;
    return result;
}

struct Layer {
    Shape shape;
    Composition::CompositionGeometry original;
    Composition::CompositionGeometry replacement;
    Brush brush;
    Vector offset;
    Vector shifted;

    void Restore() const noexcept {
        try {
            if (shape.Geometry() == replacement) shape.Geometry(original);
            if (brush && brush.Offset() == shifted) brush.Offset(offset);
        } catch (...) { Wh_Log(L"Start button layer was disconnected"); }
    }
};

void Collect(Composition::CompositionShape const& node, std::vector<Shape>& shapes) {
    if (auto group = node.try_as<Composition::CompositionContainerShape>()) {
        for (auto child : group.Shapes()) Collect(child, shapes);
    } else if (auto shape = node.try_as<Shape>()) {
        shapes.push_back(shape);
    }
}

void Collect(Visual const& visual, std::vector<Shape>& shapes) {
    if (auto canvas = visual.try_as<Composition::ShapeVisual>())
        for (auto node : canvas.Shapes()) Collect(node, shapes);
    if (auto container = visual.try_as<Composition::ContainerVisual>())
        for (auto child : container.Children()) Collect(child, shapes);
}

struct Pane {
    Shape shape;
    Composition::CompositionGeometry geometry;
    Tile tile;
    Brush gradient;
};

// An animated player may build its children in stages, or replace them
// inside the same root. Discovery is read-only and needs no D2D resources.
std::vector<Pane> FindPanes(Visual const& root) {
    if (!root || root.Size() != Vector{24, 24}) return {};
    std::vector<Shape> shapes;
    Collect(root, shapes);
    LogoLayout layout;
    std::vector<Pane> panes;
    panes.reserve(shapes.size());
    for (const auto& shape : shapes) {
        const auto m = shape.TransformMatrix();
        const Tile tile{m.m11, m.m12, m.m21, m.m22, m.m31, m.m32};
        const auto old = shape.Geometry();
        const auto fill = shape.FillBrush();
        auto brush = fill ? fill.try_as<Brush>() : nullptr;
        const bool filledPath = old && old.try_as<Composition::CompositionPathGeometry>() &&
                                !shape.StrokeBrush() && fill &&
                                (brush || fill.try_as<Composition::CompositionColorBrush>());
        if (layout.Include(tile, filledPath)) panes.push_back({shape, old, tile, brush});
    }
    if (!layout.Complete()) panes.clear();
    return panes;
}

// Prepare all animation states before touching the live tree.
bool Customize(Visual const& root, Icon style, const std::vector<Pane>& panes,
               std::vector<Layer>& layers) {
    if (panes.empty()) return false;
    winrt::com_ptr<ID2D1Factory> factory;
    winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, factory.put()));
    std::vector<Layer> batch;
    batch.reserve(panes.size());
    for (const auto& [shape, observed, tile, gradient] : panes) {
        // Refresh may just have restored our previous replacement.
        const auto old = shape.Geometry();
        const auto brush = style == Icon::Rotation ? gradient : nullptr;
        const auto offset = brush ? brush.Offset() : Vector{};
        const auto delta = tile.GradientShift();
        auto path = MakePath(*factory.get(), tile, style);
        if (!path) return false;
        const auto geometry = root.Compositor().CreatePathGeometry(path);
        batch.push_back({shape, old, geometry, brush, offset, {offset.x + delta.x, offset.y + delta.y}});
    }
    layers.swap(batch);
    try {
        for (const auto& layer : layers) {
            layer.shape.Geometry(layer.replacement);
            if (layer.brush) layer.brush.Offset(layer.shifted);
        }
    } catch (...) {
        for (const auto& layer : layers) layer.Restore();
        layers.clear();
        throw;
    }
    return true;
}

// InputHost owns its window procedure and rejects subclassing. Filter only
// the taskbar thread's queued mouse messages, while the swap is enabled.
struct Binding {
    HWND taskbar{};
    bool secondary{};
    Element button{nullptr};
    HWND input{};
    Gesture gesture;
    AP::AutomationPeer peer{nullptr};
    AV::IToggleProvider toggle{nullptr};
    bool routingFailed{};
    Element icon{nullptr};
    Visual root{nullptr};
    X::ElementTheme appliedTheme{};
    std::vector<Layer> layers;

    void ClearIcon() noexcept {
        for (const auto& layer : layers) layer.Restore();
        layers.clear();
        root = nullptr;
        icon = nullptr;
    }

    void UpdateVisual(Visual const& next, X::ElementTheme theme) {
        const auto panes = FindPanes(next);
        if (next == root && theme == appliedTheme &&
            std::ranges::equal(panes, layers, [](const Pane& pane, const Layer& layer) {
                return pane.shape == layer.shape && pane.geometry == layer.replacement &&
                       (options.icon != Icon::Rotation || pane.gradient == layer.brush);
            })) return;
        for (const auto& layer : layers) layer.Restore();
        layers.clear();
        root = nullptr;
        if (!next) return;
        const bool changed = Customize(next, options.icon, panes, layers);
        root = next;
        appliedTheme = theme;
        if (!changed) Wh_Log(L"Unrecognized Windows Start animation, keeping the original icon");
    }

    void RefreshIcon() {
        if (!icon || !icon.IsLoaded()) icon = Find(button, true);
        const auto next = icon ? X::Hosting::ElementCompositionPreview::GetElementChildVisual(icon) : nullptr;
        UpdateVisual(next, button.ActualTheme());
    }

    Bounds ScreenBounds(Element const& element) const {
        POINT origin{};
        if (!ClientToScreen(taskbar, &origin)) return {};
        const auto root = element.XamlRoot();
        if (!root) return {};
        const auto transform = element.TransformToVisual(nullptr);
        if (!transform) return {};
        const auto rect = transform.TransformBounds({0, 0, static_cast<float>(element.ActualWidth()),
                                                    static_cast<float>(element.ActualHeight())});
        return Bounds{rect.X, rect.Y, rect.Width, rect.Height}.OnScreen(
            origin.x, origin.y, static_cast<float>(root.RasterizationScale()));
    }

    bool Contains(POINT pt) const {
        const auto element = button;
        const auto candidate = peer;
        if (!element || !element.IsLoaded() || !element.IsHitTestVisible() ||
            element.Visibility() != X::Visibility::Visible || !candidate || !toggle ||
            !candidate.IsEnabled() || candidate.IsOffscreen()) return false;
        return ScreenBounds(element).Contains(pt.x, pt.y);
    }

    bool Handle(HWND window, POINT point, unsigned which, bool down) {
        if (routingFailed || !input || input != window || (!down && !gesture.button)) return false;
        const auto context = peer;
        const auto start = toggle;
        if (!context || !start) return false;
        const bool inside = Contains(point);
        const auto action = down ? gesture.Down(which, inside) : gesture.Up(which, inside);
        if (input != window || peer != context || unloading || action == Action::Pass)
            return false;
        if (action == Action::Consume) return true;
        try {
            if (action == Action::Start) start.Toggle();
            else context.ShowContextMenu();
        } catch (...) {
            // The down was consumed. Run the original action once and
            // stop intercepting this unsupported button.
            if (unloading || input != window || peer != context) return true;
            routingFailed = true;
            Wh_Log(L"Start button routing unavailable, reverting to Windows");
            if (action == Action::Start) context.ShowContextMenu();
            else start.Toggle();
        }
        return true;
    }

    void ClearInput() noexcept {
        input = nullptr;
        gesture = {};
        peer = nullptr;
        toggle = nullptr;
        routingFailed = false;
    }

    void RefreshInput() {
        if (input && GetWindowThreadProcessId(input, nullptr) == GetCurrentThreadId()) return;
        ClearInput();
        auto candidate = AP::FrameworkElementAutomationPeer::CreatePeerForElement(button);
        if (!candidate || !candidate.try_as<AP::IAutomationPeer3>()) return;
        auto pattern = candidate.GetPattern(AP::PatternInterface::Toggle);
        auto provider = pattern ? pattern.try_as<AV::IToggleProvider>() : nullptr;
        if (!provider) return;
        const auto rect = ScreenBounds(button);
        if (rect.width <= 0 || rect.height <= 0) return;
        struct Hit { POINT center; HWND found; };
        Hit hit{{static_cast<LONG>(rect.x + rect.width / 2),
                 static_cast<LONG>(rect.y + rect.height / 2)}, nullptr};
        EnumChildWindows(taskbar, [](HWND child, LPARAM context) -> BOOL {
            auto& target = *reinterpret_cast<Hit*>(context);
            wchar_t name[80]{};
            RECT bounds{};
            if (GetWindowThreadProcessId(child, nullptr) != GetCurrentThreadId() ||
                !GetClassNameW(child, name, ARRAYSIZE(name)) ||
                wcscmp(name, L"Windows.UI.Input.InputSite.WindowClass") != 0 ||
                !GetWindowRect(child, &bounds)) return TRUE;
            // On Windows 11 the InputSite may have no surface of its own.
            // Its containing XAML bridge covers the taskbar in screen pixels.
            if (IsRectEmpty(&bounds)) {
                const auto bridge = GetParent(child);
                if (!bridge || !GetClassNameW(bridge, name, ARRAYSIZE(name)) ||
                    wcscmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge") != 0 ||
                    !GetWindowRect(bridge, &bounds)) return TRUE;
            }
            if (!PtInRect(&bounds, target.center)) return TRUE;
            target.found = child;
            return FALSE;
        }, reinterpret_cast<LPARAM>(&hit));
        if (hit.found) {
            input = hit.found;
            peer = candidate;
            toggle = provider;
        }
    }

    void Refresh() {
        if (!button || !button.IsLoaded()) {
            ClearInput();
            ClearIcon();
            auto frame = host.Frame(taskbar, secondary);
            if (!frame) return;
            auto xaml = frame.XamlRoot();
            if (!xaml || !xaml.Content()) return;
            button = Find(xaml.Content(), false);
            if (!button) return;
        }
        if (options.leftClick) {
            try { RefreshInput(); }
            catch (...) { Wh_Log(L"Could not attach Start mouse handler"); }
        }
        if (options.icon != Icon::Default) RefreshIcon();
    }

    ~Binding() { ClearInput(); ClearIcon(); }
};

[[clang::no_destroy]] std::vector<std::shared_ptr<Binding>> bindings;
UINT_PTR Timer() { return reinterpret_cast<UINT_PTR>(&bindings); }
HHOOK inputHook{};
std::atomic_uint mouseCalls{};

// Unhooking inside a nested UI Automation call does not unwind its caller.
struct MouseCall {
    MouseCall() { ++mouseCalls; }
    ~MouseCall() { --mouseCalls; }
};

void CancelGestures() noexcept {
    for (const auto& binding : bindings) binding->gesture = {};
}

LRESULT CALLBACK OnMouse(int code, WPARAM message, LPARAM data) noexcept {
    MouseCall call;
    const auto pass = [&] { return CallNextHookEx(nullptr, code, message, data); };
    if (code != HC_ACTION || unloading || !options.leftClick) return pass();
    const bool left = message == WM_LBUTTONDOWN || message == WM_LBUTTONDBLCLK || message == WM_LBUTTONUP;
    const bool right = message == WM_RBUTTONDOWN || message == WM_RBUTTONDBLCLK || message == WM_RBUTTONUP;
    if (!left && !right) return pass();
    const auto& mouse = *reinterpret_cast<const MOUSEHOOKSTRUCT*>(data);
    // Leave mouse messages promoted from touch or pen to XAML.
    if ((mouse.dwExtraInfo & 0xffffff00u) == 0xff515700u) return pass();
    INPUT_MESSAGE_SOURCE source{};
    if (GetCurrentInputMessageSource(&source) &&
        (source.deviceType == IMDT_PEN || source.deviceType == IMDT_TOUCH)) return pass();

    const bool down = message != WM_LBUTTONUP && message != WM_RBUTTONUP;
    std::shared_ptr<Binding> target;
    for (const auto& binding : bindings) {
        if (binding->input && binding->input == mouse.hwnd) target = binding;
        else binding->gesture = {};
    }
    // UI Automation may pump a nested settings change or tray teardown.
    try {
        if (target && target->Handle(mouse.hwnd, mouse.pt, left ? 1 : 2, down)) return 1;
    } catch (...) { Wh_Log(L"Could not route Start mouse input"); }
    return pass();
}

void RemoveInputHook() noexcept {
    if (!inputHook) return;
    if (UnhookWindowsHookEx(inputHook) || GetLastError() == ERROR_INVALID_HOOK_HANDLE) {
        inputHook = nullptr;
    } else {
        Wh_Log(L"Cannot remove Start mouse hook (%lu)", GetLastError());
    }
}

// Never wait for our own stack or for a hook that is still installed.
void WaitForMouse(DWORD thread) noexcept {
    if (!mouseCalls || GetCurrentThreadId() == thread || inputHook) return;
    // A blocked hook must not stall Windhawk indefinitely. Uninit keeps
    // the DLL mapped if a callback is still on the stack.
    const auto deadline = GetTickCount64() + 1000;
    while (mouseCalls && GetTickCount64() < deadline) Sleep(1);
}

void Refresh() noexcept {
    if (!options.Active() || unloading) return;
    std::erase_if(bindings, [](auto const& b) {
        return GetWindowThreadProcessId(b->taskbar, nullptr) != GetCurrentThreadId();
    });
    EnumThreadWindows(GetCurrentThreadId(), [](HWND window, LPARAM) -> BOOL {
        wchar_t name[48]{};
        if (!GetClassNameW(window, name, ARRAYSIZE(name))) return TRUE;
        const bool secondary = !_wcsicmp(name, L"Shell_SecondaryTrayWnd");
        if (!secondary && _wcsicmp(name, L"Shell_TrayWnd")) return TRUE;
        try {
            auto it = std::ranges::find_if(bindings, [=](auto const& p) { return p->taskbar == window; });
            if (it == bindings.end()) {
                auto& entry = bindings.emplace_back(std::make_shared<Binding>());
                entry->taskbar = window;
                entry->secondary = secondary;
                it = std::prev(bindings.end());
            }
            auto binding = *it;
            binding->Refresh();
        } catch (...) { Wh_Log(L"Could not refresh Start button"); }
        return TRUE;
    }, 0);
}

void Configure(HWND window, Options next) noexcept {
    if (!next.leftClick) RemoveInputHook();
    if (options == next) return;
    if (next.leftClick && !inputHook) {
        inputHook = SetWindowsHookExW(WH_MOUSE, OnMouse, nullptr, GetCurrentThreadId());
        if (!inputHook) {
            Wh_Log(L"Could not observe taskbar input");
            next.leftClick = false;
        }
    }
    if (!next.Active()) {
        KillTimer(window, Timer());
        for (const auto& item : bindings) {
            item->ClearInput();
            item->ClearIcon();
        }
        bindings.clear();
    } else {
        for (const auto& item : bindings) {
            if (!next.leftClick && options.leftClick) item->ClearInput();
            if (options.icon != next.icon && options.icon != Icon::Default) item->ClearIcon();
        }
        // A theme, DPI, or display change can replace the animated visual
        // without recreating the primary tray window.
        if (!options.Active()) SetTimer(window, Timer(), 1000, nullptr);
    }
    options = next;
    if (next.Active()) Refresh();
}
}  // namespace StartButton

StartButton::Options startOptions;

StartButton::Options ReadStartOptions() {
    std::lock_guard guard(settingsLock);
    return startOptions;
}

void LoadSettings() {

    Settings next;
    next.additional = ReadAdditional();
    next.icons.resize(std::size(catalog));
    for (auto const& row : next.additional)
        next.icons.push_back(std::make_shared<IconEntry>(row->icon, Icons::Automatic(row->path)));
    next.layout = std::make_shared<const Layout::Tree>(ReadLayout(next));
    const auto value = WindhawkUtils::StringSetting::make(L"general.submenuHover");
    const std::wstring_view option = value.get();
    next.mode = option == L"delayed" ? HoverMode::Delayed :
                option == L"arrow" ? HoverMode::Arrow :
                option == L"click" ? HoverMode::ArrowClick : HoverMode::Immediate;
    const auto quickKeys = WindhawkUtils::StringSetting::make(L"general.quickLaunchKeys");
    const std::wstring_view keyMode = quickKeys.get();
    next.quickKeys = keyMode == L"visible" ? QuickKeyMode::Visible :
                     keyMode == L"all" ? QuickKeyMode::All : QuickKeyMode::Off;
    next.shiftAsAdmin = Wh_GetIntSetting(L"general.shiftAsAdmin") != 0;
    next.hideAdminCommands = Wh_GetIntSetting(L"general.hideAdminCommands") != 0;
    next.showHandCursor = Wh_GetIntSetting(L"general.showHandCursor") != 0;
    next.terminalAsAdmin = Wh_GetIntSetting(L"commandOptions.terminalAsAdmin") != 0;
    const auto icon = WindhawkUtils::StringSetting::make(L"startButton.icon");
    const StartButton::Options start{Wh_GetIntSetting(L"startButton.leftClick") != 0,
                                     StartButton::ParseIcon(icon.get())};
    const auto power = WindhawkUtils::StringSetting::make(L"commandOptions.primaryPowerAction");
    const std::wstring_view action = power.get();
    if (action == L"lock") next.primaryPowerAction = L"lock:session";
    else if (!action.empty() && action != L"none") next.primaryPowerAction = L"power:" + std::wstring(action);
    for (size_t group = 0; group < std::size(sectionEnabledKeys); ++group)
        next.enabledSections[group] = Wh_GetIntSetting(sectionEnabledKeys[group]) != 0;
    for (size_t i = 0; i < std::size(catalog); ++i)
        next.enabled[i] = Wh_GetIntSetting(catalog[i].key) != 0;
    std::lock_guard guard(settingsLock);
    startOptions = start;
    settings = std::move(next);
}

Settings ReadSettings() {
    std::lock_guard guard(settingsLock);
    return settings;
}

std::wstring MenuCaption(std::wstring_view text) {
    // Chinese Win+X resources put the access key at the end, for example (&R).
    auto suffix = text.rfind(L'(');
    if (suffix != text.npos && text.ends_with(L')')) {
        auto key = text.substr(suffix + 1, text.size() - suffix - 2);
        if (key.starts_with(L'&')) key.remove_prefix(1);
        if (key.size() == 1 && key.front() >= L'A' && key.front() <= L'Z') {
            while (suffix && text[suffix - 1] == L' ') --suffix;
            text = text.substr(0, suffix);
        }
    }
    std::wstring caption(text);
    std::erase(caption, L'&');
    return caption;
}

std::wstring Normalize(std::wstring_view text) {
    auto normalized = MenuCaption(text);
    std::erase_if(normalized, [](wchar_t ch) { return ch == L'\u200e' || ch == L'\u200f'; });
    CharLowerBuffW(normalized.data(), static_cast<DWORD>(normalized.size()));
    return normalized;
}

std::wstring SystemPath(std::wstring_view name, bool windowsRoot = false) {
    wchar_t directory[MAX_PATH]{};
    const auto size = windowsRoot ? GetWindowsDirectoryW(directory, ARRAYSIZE(directory)) :
                                    GetSystemDirectoryW(directory, ARRAYSIZE(directory));
    if (!size || size >= ARRAYSIZE(directory)) return {};
    auto path = std::wstring(directory) + L'\\' + std::wstring(name);
    std::replace(path.begin(), path.end(), L'/', L'\\');
    return path;
}

std::wstring Indirect(PCWSTR token, HRESULT* resultCode = nullptr) {
    wchar_t result[512]{};
    const auto status = SHLoadIndirectString(token, result, ARRAYSIZE(result), nullptr);
    if (resultCode) *resultCode = status;
    if (FAILED(status)) return {};
    return result;
}

std::wstring RawSystemString(std::wstring_view reference) {
    const auto token = L"@%SystemRoot%\\System32\\" + std::wstring(reference);
    return Indirect(token.c_str());
}

std::wstring SystemString(std::wstring_view reference) {
    auto result = RawSystemString(reference);
    if (reference.starts_with(L"twinui.pcshell.dll,")) return MenuCaption(result);
    return result;
}

std::wstring Twinui(std::wstring_view id) {
    return SystemString(L"twinui.pcshell.dll,-" + std::wstring(id));
}

size_t DisplayLanguage() {
    wchar_t locale[LOCALE_NAME_MAX_LENGTH]{};
    if (!LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT), locale, ARRAYSIZE(locale), 0))
        return 0;
    const std::wstring_view code(locale);
    constexpr std::array<std::wstring_view, 6> languages = {L"en", L"ru", L"es", L"de", L"pt", L"zh"};
    for (size_t i = 0; i < languages.size(); ++i)
        if (code.starts_with(languages[i])) return i;
    return 0;
}

struct CoTaskMemory {
    void operator()(void* pointer) const noexcept { CoTaskMemFree(pointer); }
};

using Pidl = std::unique_ptr<ITEMIDLIST, CoTaskMemory>;

Pidl FolderId(std::wstring_view guid) {
    GUID id{};
    const auto literal = L"{" + std::wstring(guid) + L"}";
    if (FAILED(CLSIDFromString(literal.c_str(), &id))) return {};
    PIDLIST_ABSOLUTE result{};
    if (FAILED(SHGetKnownFolderIDList(id, KF_FLAG_DONT_VERIFY, nullptr, &result))) return {};
    return Pidl(result);
}

Pidl ShellId(std::wstring_view name) {
    PIDLIST_ABSOLUTE id{};
    if (FAILED(SHParseDisplayName(std::wstring(name).c_str(), nullptr, &id, 0, nullptr))) return {};
    return Pidl(id);
}

std::wstring ShellName(Pidl const& pidl) {
    PWSTR result{};
    if (!pidl || FAILED(SHGetNameFromIDList(pidl.get(), SIGDN_NORMALDISPLAY, &result))) return {};
    std::unique_ptr<wchar_t, CoTaskMemory> text(result);
    return text.get();
}

std::wstring ControlPath(std::wstring_view category) {
    return L"::{26EE0668-A00A-44D7-9371-BEB064C98683}\\" + std::wstring(category);
}

std::wstring ProgramPath(std::wstring_view program) {
    return SystemPath(program, program == L"regedit.exe");
}

std::pair<std::wstring_view, std::wstring_view> Split(std::wstring_view value, wchar_t divider) {
    const size_t pos = value.find(divider);
    return {value.substr(0, pos), pos == value.npos ? std::wstring_view{} : value.substr(pos + 1)};
}

std::wstring RegistryShellName(std::wstring_view guid) {
    const auto key = L"CLSID\\" + std::wstring(guid);
    wchar_t value[512]{};
    DWORD bytes = sizeof(value);
    if (RegGetValueW(HKEY_CLASSES_ROOT, key.c_str(), L"LocalizedString", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                     nullptr, value, &bytes) == ERROR_SUCCESS) {
        if (auto name = Indirect(value); !name.empty()) return name;
    }
    return ShellName(ShellId(ControlPath(L"0") + L"\\::" + std::wstring(guid)));
}

std::wstring ToolsName(std::wstring_view shortcut) {
    PWSTR result{};
    if (FAILED(SHGetKnownFolderPath(FOLDERID_CommonAdminTools, KF_FLAG_DONT_VERIFY, nullptr, &result))) return {};
    std::unique_ptr<wchar_t, CoTaskMemory> root(result);
    const auto directory = std::wstring(root.get()) + L"\\";
    const auto fileName = std::wstring(shortcut) + L".lnk";
    const auto ini = directory + L"desktop.ini";
    wchar_t resource[512]{};
    if (GetPrivateProfileStringW(L"LocalizedFileNames", fileName.c_str(), L"", resource,
                                 ARRAYSIZE(resource), ini.c_str())) {
        if (auto title = Indirect(resource); !title.empty()) return title;
    }
    return ShellName(ShellId(directory + fileName));
}

constexpr bool PreferLegacyDeveloperTitle(DWORD build, std::optional<DWORD> revision);
DWORD ReadWindowsBuild();
std::optional<DWORD> ReadWindowsRevision();

std::wstring SettingsResource(std::wstring_view page, std::wstring_view field, HRESULT* resultCode = nullptr) {
    const auto token = L"@{windows?ms-resource://Windows.UI.SettingsAppThreshold/SystemSettings/Resources/" +
                       std::wstring(page) + L"/" + std::wstring(field) + L"}";
    return Indirect(token.c_str(), resultCode);
}

HRESULT ReadDeviceKeyboardResourceStatus() {
    HRESULT status;
    SettingsResource(L"SettingsPageDevicesKeyboard", L"DisplayName", &status);
    return status;
}

std::wstring SettingsCaption(std::wstring_view id) {
    // Windows uses the short title on systems without a battery.
    if (id == L"SettingsPagePowerAndBattery") {
        SYSTEM_POWER_STATUS status{};
        if (GetSystemPowerStatus(&status) && status.BatteryFlag == 128) {
            if (auto title = SettingsResource(id, L"AlternateDisplayName"); !title.empty()) return title;
        }
    }
    if (id == L"SettingsPageAdvancedSystemSettings") {
        constexpr std::wstring_view legacyId = L"SettingsPageRestoreDeveloperOptions";
        const auto build = ReadWindowsBuild();
        const auto revision = build == 26100 ? ReadWindowsRevision() : std::nullopt;
        if (PreferLegacyDeveloperTitle(build, revision)) {
            if (auto title = SettingsResource(legacyId, L"DisplayName"); !title.empty()) return title;
        }
        if (auto title = SettingsResource(id, L"DisplayName"); !title.empty()) return title;
        return SettingsResource(legacyId, L"DisplayName");
    }
    return SettingsResource(id, L"DisplayName");
}

std::wstring SystemCaption(CatalogItem const& item) {
    const auto [kind, target] = Split(item.action, L':');
    const auto [resourceKind, resource] = Split(item.resource, L':');
    if (resourceKind == L"shell") return RegistryShellName(resource);
    if (resourceKind == L"app") return ShellName(ShellId(L"shell:AppsFolder\\" + std::wstring(resource)));
    if (resourceKind == L"tools") {
        if (resource == L"Windows Tools") return RegistryShellName(L"{D20EA4E1-3957-11D2-A40B-0C5020524153}");
        return ToolsName(resource);
    }
    if (resourceKind == L"settings") return SettingsCaption(resource);
    if (resourceKind == L"pri") {
        return Indirect((L"@{windows?ms-resource://" + std::wstring(resource) + L"}").c_str());
    }
    if (*item.resource) return SystemString(item.resource);
    if (kind == L"folder") return ShellName(FolderId(target));
    if (kind == L"native") return Twinui(target);
    return {};
}

std::wstring Caption(Destination const& destination) {
    if (destination.original) return MenuCaption(destination.original.Text());
    const auto& item = *destination.item;
    {
        const std::lock_guard guard(captionLock);
        const auto& cached = systemCaptionCache[&item - catalog];
        if (!cached.empty()) return cached;
    }
    return item.names[DisplayLanguage()];
}

std::wstring_view NativeFile(std::wstring_view id) {
    if (id == L"10918") return L"compmgmt.msc";
    if (id == L"10917") return L"diskmgmt.msc";
    if (id == L"10914") return L"eventvwr.msc";
    if (id == L"10921") return L"taskmgr.exe";
    if (id == L"10923") return L"explorer.exe";
    return {};
}

constexpr PCWSTR terminalShellPath = L"shell:AppsFolder\\Microsoft.WindowsTerminal_8wekyb3d8bbwe!App";

const CatalogItem* KnownTarget(std::wstring const& path) {
    using Additional::Equal;
    if (path.empty()) return nullptr;
    const auto scheme = Additional::Scheme(path);
    const auto resource = path.substr(scheme.size() + (scheme.empty() ? 0 : 1));
    const bool shell = Equal(scheme, L"shell") || path.starts_with(L"::");
    const bool localPath = scheme.empty() && !PathIsFileSpecW(path.c_str());
    const auto pidl = shell || (localPath && PathIsDirectoryW(path.c_str())) ? ShellId(path) : Pidl{};
    for (const auto& item : catalog) {
        const auto [kind, target] = Split(item.action, L':');
        if (kind == L"uri" && Equal(scheme, L"ms-settings") && Equal(target, resource)) return &item;
        if (kind == L"folder" && pidl) {
            const auto folder = FolderId(target);
            if (folder && ILIsEqual(pidl.get(), folder.get())) return &item;
        }
        if (shell) {
            const auto [source, id] = Split(item.resource, L':');
            if (source == L"shell" && (Equal(path, L"::" + std::wstring(id)) ||
                                       Equal(resource, L"::" + std::wstring(id)))) return &item;
            if (kind == L"panel" && (Equal(path, ControlPath(target)) || Equal(resource, ControlPath(target)))) return &item;
        }
        if (kind == L"native") {
            if (target == L"10960" && (Equal(path, terminalShellPath) || Equal(path,L"wt.exe"))) return &item;
            auto file = NativeFile(target);
            if (!file.empty() && (Equal(path, file) || Equal(path, SystemPath(file, target == L"10923")))) return &item;
        }
        if (kind != L"exe" || !scheme.empty()) continue;
        const auto [program, arg] = Split(target, L';');
        const auto file = arg.empty() ? program : arg;
        if (!arg.empty() && !arg.ends_with(L".msc")) continue;
        if (Equal(path, file) || Equal(path, ProgramPath(file))) return &item;
    }
    return nullptr;
}

std::wstring AdditionalTitle(std::wstring const& path) {
    using Additional::Equal;
    if (auto host = Additional::Host(path); !host.empty()) return host;
    if (auto item = KnownTarget(path)) return Caption({item});
    const auto scheme = Additional::Scheme(path);
    if (Equal(scheme, L"shell") || path.starts_with(L"::")) return ShellName(ShellId(path));
    if (!scheme.empty()) {
        if (Equal(scheme, L"ms-settings")) return {};
        return Additional::ApplicationName(std::wstring(scheme).c_str(), ASSOCF_IS_PROTOCOL);
    }
    const auto ext = PathFindExtensionW(path.c_str());
    if (Equal(ext, L".exe") || Equal(ext, L".msc")) {
        std::wstring file = path;
        if (PathIsFileSpecW(path.c_str())) {
            const auto system = SystemPath(path);
            if (GetFileAttributesW(system.c_str()) != INVALID_FILE_ATTRIBUTES) file = system;
        }
        if (Equal(path, L"cmd.exe") || Equal(path, SystemPath(L"cmd.exe"))) {
            constexpr PCWSTR titles[] = {L"Command Prompt", L"Командная строка", L"Símbolo del sistema",
                                         L"Eingabeaufforderung", L"Prompt de Comando", L"命令提示符"};
            return titles[DisplayLanguage()];
        }
        if (Equal(ext, L".exe")) {
            if (auto name = Additional::ApplicationName(PathFindFileNameW(file.c_str()), ASSOCF_INIT_BYEXENAME);
                !name.empty() && !Equal(name, PathFindFileNameW(file.c_str()))) return name;
        }
        return Additional::FileTitle(file.c_str());
    }
    return ShellName(ShellId(path));
}

bool IconFontHasGlyph(wchar_t glyph) noexcept;

HICON ExplorerIcon(CatalogItem const* item, std::wstring path) {
    Pidl pidl;
    if (item) {
        const auto [kind, target] = Split(item->action, L':');
        const auto [resource, id] = Split(item->resource, L':');
        if (kind == L"folder") pidl = FolderId(target);
        else if (kind == L"panel") pidl = ShellId(ControlPath(target));
        else if (resource == L"shell") pidl = ShellId(L"::" + std::wstring(id));
        else if (kind == L"exe") {
            const auto [exe, args] = Split(target, L';');
            path = ProgramPath(args.ends_with(L".msc") ? args : exe);
        } else if (kind == L"uri" || kind == L"category") path = L"ms-settings:" + std::wstring(Split(target,L';').first);
        else if (auto file = NativeFile(target); !file.empty()) path = SystemPath(file, target == L"10923");
        else if (target == L"10960" || target == L"10961") pidl = ShellId(terminalShellPath);
        else if (target == L"10926") pidl = ShellId(L"shell:Desktop");
    }
    if (!pidl && !path.empty()) {
        if (PathIsFileSpecW(path.c_str()) && Additional::Scheme(path).empty()) {
            if (Additional::Equal(path, L"wt.exe")) pidl = ShellId(terminalShellPath);
            else path = Additional::Equal(path, L"explorer.exe") ? SystemPath(path, true) : ProgramPath(path);
        }
        if (!Additional::Scheme(path).empty() || path.starts_with(L"::")) pidl = ShellId(path);
    }
    if (!pidl && path.empty()) return nullptr;
    SHFILEINFOW info{};
    SHGetFileInfoW(pidl ? reinterpret_cast<PCWSTR>(pidl.get()) : path.c_str(), 0, &info, sizeof(info),
                   SHGFI_ICON | (pidl ? SHGFI_PIDL : 0));
    return info.hIcon;
}

std::shared_ptr<const Pixels> ReadPixels(Icons::Source const& spec, CatalogItem const* item,
                                         std::wstring const& target) {
    auto factory = winrt::create_instance<IWICImagingFactory>(CLSID_WICImagingFactory);
    winrt::com_ptr<IWICBitmapSource> source;
    const auto ext = PathFindExtensionW(spec.path.c_str());
    if (spec.kind == Icons::Kind::File && Additional::Equal(ext, L".png")) {
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        winrt::check_hresult(factory->CreateDecoderFromFilename(spec.path.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnDemand, decoder.put()));
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        winrt::check_hresult(decoder->GetFrame(0, frame.put()));
        source = frame;
    } else {
        HICON icon{};
        if (spec.kind == Icons::Kind::Explorer) icon = ExplorerIcon(item, target);
        else {
            auto path = spec.path;
            if (PathIsFileSpecW(path.c_str())) path = SystemPath(path);
            ExtractIconExW(path.c_str(), spec.index, &icon, nullptr, 1);
        }
        if (!icon) return {};
        winrt::com_ptr<IWICBitmap> bitmap;
        const auto result = factory->CreateBitmapFromHICON(icon, bitmap.put());
        DestroyIcon(icon);
        winrt::check_hresult(result);
        source = bitmap;
    }
    winrt::com_ptr<IWICBitmapScaler> scaled;
    winrt::check_hresult(factory->CreateBitmapScaler(scaled.put()));
    winrt::check_hresult(scaled->Initialize(source.get(), iconSize, iconSize, WICBitmapInterpolationModeFant));
    winrt::com_ptr<IWICFormatConverter> converter;
    winrt::check_hresult(factory->CreateFormatConverter(converter.put()));
    winrt::check_hresult(converter->Initialize(scaled.get(), GUID_WICPixelFormat32bppPBGRA,
        WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
    auto pixels = std::make_shared<Pixels>();
    winrt::check_hresult(converter->CopyPixels(nullptr, iconSize * 4, pixels->size(), pixels->data()));
    return pixels;
}

void WarmIcon(IconEntry& entry, const CatalogItem* item, const Additional::Command* row) {
    const std::wstring path = row ? row->path : L"";
    wchar_t fallback = item ? item->glyph : Icons::Automatic(path);
    const bool networkTarget = Icons::NetworkPath(path);
    if (row && !path.empty() && !networkTarget) {
        if (const auto* known = KnownTarget(path)) fallback = known->glyph;
        else if (Additional::Scheme(path).empty() && !PathIsFileSpecW(path.c_str()) &&
                 PathIsDirectoryW(path.c_str()))
            fallback = Icons::Automatic(path, true);
    }
    const auto load = [&](Icons::Source const& spec) -> IconValue {
        if (spec.kind == Icons::Kind::None) return {};
        if (spec.kind == Icons::Kind::Glyph && IconFontHasGlyph(spec.glyph)) return {spec.glyph};
        if (Icons::CanLoadPixels(spec, networkTarget)) {
            try { return {fallback, ReadPixels(spec, item, path)}; }
            catch (...) { /* Keep the command usable with its automatic glyph. */ }
        }
        return {fallback};
    };
    const Icons::Pair pair(entry.text);
    auto light = load(pair.light);
    auto dark = pair.dark ? load(*pair.dark) : light;
    const std::lock_guard guard(entry.lock);
    entry.light = std::move(light);
    entry.dark = std::move(dark);
}

struct IconJob {
    std::shared_ptr<IconEntry> entry;
    CatalogItem const* item;
    std::shared_ptr<Additional::Command> row;
};

void WarmIcons() {
    const auto snapshot = ReadSettings();
    for (size_t i = 0; !unloading && i < snapshot.icons.size(); ++i) {
        auto const& entry = snapshot.icons[i];
        if (!entry) continue;
        const bool builtin = i < std::size(catalog);
        auto job = std::make_unique<IconJob>(entry, builtin ? &catalog[i] : nullptr,
            builtin ? nullptr : snapshot.additional[i - std::size(catalog)]);
        auto* context = job.release();
        if (!moduleWorkQueue.Submit([](PTP_CALLBACK_INSTANCE, PVOID context) noexcept {
            std::unique_ptr<IconJob> job(static_cast<IconJob*>(context));
            if (unloading || FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
            try { WarmIcon(*job->entry, job->item, job->row.get()); }
            catch (...) { Wh_Log(L"Unable to prepare command icon"); }
            CoUninitialize();
        }, context)) delete context;
    }
}

void WarmAdditionalTitles() {
    WarmIcons();
    auto commands = ReadSettings().additional;
    if (commands.empty()) return;
    auto work = std::make_unique<Additional::List>(std::move(commands));
    auto* context = work.release();
    if (!moduleWorkQueue.Submit([](PTP_CALLBACK_INSTANCE, PVOID value) noexcept {
        std::unique_ptr<Additional::List> rows(static_cast<Additional::List*>(value));
        if (unloading || FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
        for (auto const& row : *rows) {
            if (unloading) break;
            if (!row->name.empty() || row->path.empty() || Icons::NetworkPath(row->path)) continue;
            try {
                auto title = AdditionalTitle(row->path);
                if (!title.empty()) {
                    const std::lock_guard guard(row->lock);
                    row->caption = std::move(title);
                }
            } catch (...) { /* Keep the local fallback. */ }
        }
        CoUninitialize();
    }, context)) delete context;
}

void CALLBACK WarmSystemCaptions(PTP_CALLBACK_INSTANCE, PVOID) noexcept {
    if (unloading) return;
    const auto initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(initialized)) return;
    for (size_t index = 0; index < std::size(catalog) && !unloading; ++index) {
        try {
            auto caption = SystemCaption(catalog[index]);
            if (!caption.empty() && !unloading) {
                const std::lock_guard guard(captionLock);
                systemCaptionCache[index] = std::move(caption);
            }
        } catch (...) {
            // The catalog caption remains available.
        }
    }
    CoUninitialize();
}

template<typename Provider>
Provider GetProvider(X::UIElement const& item, AP::PatternInterface pattern) {
    auto peer = AP::FrameworkElementAutomationPeer::CreatePeerForElement(item);
    return peer ? peer.GetPattern(pattern).try_as<Provider>() : nullptr;
}

DWORD LaunchWithShell(SHELLEXECUTEINFOW& info) {
    info.cbSize = sizeof(info);
    info.nShow = SW_SHOWNORMAL;
    if (ShellExecuteExW(&info)) return ERROR_SUCCESS;
    const auto error = GetLastError();
    return error ? error : ERROR_GEN_FAILURE;
}

DWORD LaunchElevated(SHELLEXECUTEINFOW info) {
    info.fMask |= SEE_MASK_FLAG_NO_UI;
    info.lpVerb = L"runas";
    return LaunchWithShell(info);
}

// Shell handlers can block. Each launch runs in a dedicated STA and owns no XAML objects.
struct ShellLaunch {
    std::wstring file, arguments;
    bool elevate;
    std::shared_ptr<const Additional::Command> custom;

    bool Current() const {
        const std::lock_guard guard(settingsLock);
        return !unloading &&
               (!custom || std::ranges::find(settings.additional, custom) != settings.additional.end());
    }

    DWORD Execute() const {
        SHELLEXECUTEINFOW info{};
        info.fMask = SEE_MASK_NOASYNC; // The worker has no message loop.
        info.lpVerb = custom ? nullptr : L"open";
        info.lpFile = custom ? custom->path.c_str() : file.c_str();
        const auto& args = custom ? custom->arguments : arguments;
        if (!args.empty()) info.lpParameters = args.c_str();
        if (custom && !custom->directory.empty()) info.lpDirectory = custom->directory.c_str();
        return Elevation::Run(elevate,
            [&]() -> DWORD { return Current() ? LaunchElevated(info) : ERROR_CANCELLED; },
            [&]() -> DWORD { return Current() ? LaunchWithShell(info) : ERROR_CANCELLED; });
    }
};

DWORD WINAPI LaunchThread(void* context) noexcept {
    std::unique_ptr<ShellLaunch> launch(static_cast<ShellLaunch*>(context));
    const auto hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    DWORD error = static_cast<DWORD>(hr);
    if (SUCCEEDED(hr)) {
        try { error = launch->Execute(); }
        catch (...) { error = ERROR_GEN_FAILURE; }
        CoUninitialize();
    }
    if (error && error != ERROR_CANCELLED && !unloading)
        Wh_Log(L"Win+X launch failed (error 0x%08lX)", error);
    return error;
}

DWORD QueueLaunch(ShellLaunch request) {
    if (!request.Current()) return ERROR_CANCELLED;
    auto launch = std::make_unique<ShellLaunch>(std::move(request));
    const DWORD error = moduleWorkQueue.StartThread(LaunchThread, launch.get());
    if (!error) launch.release();
    return error;
}

DWORD LaunchSettings(PCWSTR target) {
    SHELLEXECUTEINFOW info{};
    info.lpVerb = L"open";
    info.lpFile = target;
    return LaunchWithShell(info);
}

DWORD LaunchPidl(Pidl const& target) {
    if (!target) return ERROR_FILE_NOT_FOUND;
    SHELLEXECUTEINFOW info{};
    info.fMask = SEE_MASK_IDLIST;
    info.lpIDList = target.get();
    return LaunchWithShell(info);
}

struct SettingsRoute {
    unsigned generation;
    std::wstring pageElementId;
    std::wstring appName;
};

winrt::com_ptr<IUIAutomationCondition> TextCondition(IUIAutomation& automation, PROPERTYID property, PCWSTR text) {
    VARIANT value{};
    value.vt = VT_BSTR;
    value.bstrVal = SysAllocString(text);
    winrt::com_ptr<IUIAutomationCondition> condition;
    if (value.bstrVal) automation.CreatePropertyCondition(property, value, condition.put());
    VariantClear(&value);
    return condition;
}

winrt::com_ptr<IUIAutomationInvokePattern> ParentBreadcrumb(IUIAutomationElement& bar,
                                                           IUIAutomationCondition& crumbType,
                                                           IUIAutomationCacheRequest& cache) {
    winrt::com_ptr<IUIAutomationElementArray> crumbs;
    if (FAILED(bar.FindAllBuildCache(TreeScope_Descendants, &crumbType, &cache, crumbs.put()))) {
        crumbs = nullptr;
        if (FAILED(bar.FindAll(TreeScope_Descendants, &crumbType, crumbs.put()))) return {};
    }
    int count{};
    winrt::com_ptr<IUIAutomationElement> parent;
    if (!crumbs || FAILED(crumbs->get_Length(&count)) || count != 2 ||
        FAILED(crumbs->GetElement(0, parent.put())) || !parent) return {};

    winrt::com_ptr<IUIAutomationInvokePattern> invoke;
    if (FAILED(parent->GetCachedPatternAs(UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                                          invoke.put_void())) || !invoke) {
        invoke = nullptr;
        if (FAILED(parent->GetCurrentPatternAs(UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                                               invoke.put_void()))) return {};
    }
    return invoke;
}

void CALLBACK SelectSettingsCategory(PTP_CALLBACK_INSTANCE, PVOID data) noexcept {
    std::unique_ptr<SettingsRoute> route(static_cast<SettingsRoute*>(data));
    if (unloading || settingsNavigationGeneration != route->generation) return;
    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(initialized)) return;
    struct Apartment {
        ~Apartment() { CoUninitialize(); }
    } apartment;
    try {
        winrt::com_ptr<IUIAutomation2> automation;
        winrt::check_hresult(CoCreateInstance(__uuidof(CUIAutomation8), nullptr, CLSCTX_INPROC_SERVER,
                                             __uuidof(IUIAutomation2), automation.put_void()));
        winrt::check_hresult(automation->put_ConnectionTimeout(400));
        winrt::check_hresult(automation->put_TransactionTimeout(400));
        const auto pageId = TextCondition(*automation, UIA_AutomationIdPropertyId, route->pageElementId.c_str());
        const auto barId = TextCondition(*automation, UIA_AutomationIdPropertyId, L"PermanentNavigationViewBreadcrumbBar");
        const auto crumbType = TextCondition(*automation, UIA_ClassNamePropertyId,
                                            L"Microsoft.UI.Xaml.Controls.BreadcrumbBarItem");
        if (!pageId || !barId || !crumbType) return;
        winrt::com_ptr<IUIAutomationCacheRequest> crumbCache;
        winrt::check_hresult(automation->CreateCacheRequest(crumbCache.put()));
        winrt::check_hresult(crumbCache->AddPattern(UIA_InvokePatternId));

        // Wait for the URI's landing page, then invoke its parent breadcrumb.
        // Automation identifiers are independent of the Windows display language.
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(4);
        DWORD retryDelay = 75;
        while (!unloading && settingsNavigationGeneration == route->generation && std::chrono::steady_clock::now() < deadline) {
            const HWND hwnd = FindWindowW(L"ApplicationFrameWindow", route->appName.c_str());
            winrt::com_ptr<IUIAutomationElement> window, page, bar;
            if (hwnd && SUCCEEDED(automation->ElementFromHandle(hwnd, window.put())) && window &&
                SUCCEEDED(window->FindFirst(TreeScope_Descendants, pageId.get(), page.put())) && page &&
                SUCCEEDED(window->FindFirst(TreeScope_Descendants, barId.get(), bar.put())) && bar) {
                if (const auto invoke = ParentBreadcrumb(*bar, *crumbType, *crumbCache);
                    invoke && settingsNavigationGeneration == route->generation && !unloading &&
                    std::chrono::steady_clock::now() < deadline && SUCCEEDED(invoke->Invoke())) return;
            }
            if (unloading || settingsNavigationGeneration != route->generation) return;
            Sleep(retryDelay);
            retryDelay = std::min<DWORD>(retryDelay * 2, 200);
        }
    } catch (...) {
    }
}

bool ShiftRequested(MenuSession const& active) {
    return active.shiftAsAdmin && (GetKeyState(VK_SHIFT) & 0x8000);
}

bool RequiresAdministrator(std::wstring_view kind, std::wstring_view target);

void RunDestination(MenuSession& active, Destination destination, bool elevate) {
    if (unloading) return;
    const auto navigationGeneration = ++settingsNavigationGeneration;
    if (destination.custom) {
        if (destination.custom->path.empty()) return;
        auto menu = active.menu;
        menu.Hide();
        const bool asAdmin = elevate && Elevation::Supported(destination.custom->path);
        const DWORD error = QueueLaunch({{}, {}, asAdmin, destination.custom});
        if (error && error != ERROR_CANCELLED) Wh_Log(L"Additional command failed (Win32 error %lu)", error);
        return;
    }
    if (destination.original) {
        auto menu = active.menu;
        const auto [kind, id] = Split(destination.item->action, L':');
        if (elevate && kind == L"native") {
            if (id == L"10960" && active.adminTerminal && active.adminTerminal.IsEnabled()) {
                destination.original = active.adminTerminal;
            } else if (auto file = NativeFile(id); !file.empty() && id != L"10923") {
                const auto program = SystemPath(file.ends_with(L".msc") ? L"mmc.exe" : file);
                const auto args = file.ends_with(L".msc") ? L"\"" + SystemPath(file) + L"\"" : L"";
                menu.Hide();
                const DWORD error = QueueLaunch({program, args, true, {}});
                if (error && error != ERROR_CANCELLED)
                    Wh_Log(L"Could not schedule Win+X launch (Win32 error %lu)", error);
                return;
            }
        }
        if (auto invoke = GetProvider<AV::IInvokeProvider>(destination.original, AP::PatternInterface::Invoke)) {
            invoke.Invoke();
            menu.Hide();
        } else Wh_Log(L"Could not invoke the original Win+X command %s", destination.item->key);
        return;
    }

    const auto& item = *destination.item;
    const auto [kind, target] = Split(item.action, L':');
    auto menu = active.menu;
    menu.Hide();
    DWORD error = ERROR_NOT_SUPPORTED;
    if (kind == L"uri" || kind == L"category") {
        const auto [page, pageElementId] = Split(target, L';');
        const auto address = L"ms-settings:" + std::wstring(page);
        error = LaunchSettings(address.c_str());
        if (error == ERROR_SUCCESS && kind == L"category") {
            auto route = std::make_unique<SettingsRoute>();
            route->generation = navigationGeneration;
            route->pageElementId = pageElementId;
            route->appName = Twinui(L"10922");
            if (route->appName.empty()) route->appName = L"Settings";
            auto* context = route.release();
            if (!moduleWorkQueue.Submit(SelectSettingsCategory, context)) {
                delete context;
                Wh_Log(L"Could not schedule Settings category navigation for %s", item.key);
            }
        }
    } else if (kind == L"folder") {
        error = LaunchPidl(FolderId(target));
    } else if (kind == L"panel") {
        error = LaunchPidl(ShellId(ControlPath(target)));
    } else if (kind == L"lock") {
        error = LockWorkStation() ? ERROR_SUCCESS : ERROR_GEN_FAILURE;
    } else if (kind == L"control") {
        const auto command = target.starts_with(L"Microsoft.") ? L"/name " + std::wstring(target) :
                                                                  std::wstring(target);
        error = QueueLaunch({SystemPath(L"control.exe"), command, elevate, {}});
    } else if (kind == L"exe") {
        const auto [program, argument] = Split(target, L';');
        const auto path = ProgramPath(program);
        auto parameters = std::wstring(argument);
        if (argument.ends_with(L".msc")) parameters = L"\"" + SystemPath(argument) + L"\"";
        if (program.ends_with(L".cpl")) {
            parameters = L"\"" + path + L"\"";
            error = QueueLaunch({SystemPath(L"control.exe"), std::move(parameters), elevate, {}});
        } else {
            error = QueueLaunch({path, std::move(parameters), elevate && !RequiresAdministrator(kind, target), {}});
        }
    }
    if (error != ERROR_SUCCESS && error != ERROR_CANCELLED)
        Wh_Log(L"Could not open Win+X command %s (Win32 error %lu)", item.key, error);
}

X::FrameworkElement FindNamed(X::DependencyObject const& node, std::wstring_view name) {
    auto element = node.try_as<X::FrameworkElement>();
    if (element && element.Name() == name) return element;
    for (int index = 0; index < X::Media::VisualTreeHelper::GetChildrenCount(node); ++index) {
        if (auto child = FindNamed(X::Media::VisualTreeHelper::GetChild(node, index), name)) return child;
    }
    return nullptr;
}

constexpr double arrowHitWidth = 32;

winrt::Windows::Foundation::Point ChevronCenter(RowInteraction const& active, X::UIElement const& relativeTo) {
    return active.chevron.TransformToVisual(relativeTo).TransformPoint({
        static_cast<float>(active.chevron.ActualWidth() / 2.0),
        static_cast<float>(active.chevron.ActualHeight() / 2.0),
    });
}

HoverZone PointerZone(RowInteraction const& active, I::PointerRoutedEventArgs const& args) {
    const auto x = args.GetCurrentPoint(active.layout).Position().X;
    return std::abs(x - ChevronCenter(active, active.layout).X) <= arrowHitWidth / 2.0 ?
        HoverZone::Arrow : HoverZone::Body;
}

void ClearCommandCursor(MenuSession& active) {
    if (!active.cursorElement) return;
    active.cursorElement = nullptr;
    if (GetCursor() == active.commandCursor) SetCursor(active.previousCursor);
}

void UpdateCommandCursor(MenuSession& active, X::UIElement const& element, bool command) {
    if (!active.commandCursor) return;
    if (!command) {
        if (active.cursorElement == element) ClearCommandCursor(active);
        return;
    }
    if (!active.cursorElement) active.previousCursor = GetCursor();
    active.cursorElement = element;
    if (GetCursor() != active.commandCursor) SetCursor(active.commandCursor);
}

void UpdateHoverVisual(RowInteraction const& active) {
    if (!active.arrowBackground) return;
    if (active.zone != HoverZone::Arrow) {
        active.arrowBackground.Opacity(0);
        if (active.zone == HoverZone::Body)
            X::VisualStateManager::GoToState(active.split, L"PointerOver", false);
        return;
    }

    if (!active.arrowBackground.Background()) {
        X::VisualStateManager::GoToState(active.split, L"PointerOver", false);
        active.arrowBackground.Background(active.layout.Background());
    }
    const auto row = active.layout.TransformToVisual(active.arrowLayer).TransformBounds({
        0, 0, static_cast<float>(active.layout.ActualWidth()), static_cast<float>(active.layout.ActualHeight()),
    });
    const double center = ChevronCenter(active, active.arrowLayer).X;
    const double width = (std::min)({static_cast<double>(row.Height),
                                    2 * (center - row.X), 2 * (row.X + row.Width - center)});
    if (width <= 0 || !active.arrowBackground.Background()) return;

    active.arrowBackground.Width(width);
    active.arrowBackground.Height(row.Height);
    C::Canvas::SetLeft(active.arrowBackground, center - width / 2);
    C::Canvas::SetTop(active.arrowBackground, row.Y);
    // Only CommonStates changes here. The native focus visuals stay active.
    X::VisualStateManager::GoToState(active.split, L"Normal", false);
    active.arrowBackground.Opacity(1);
}

void SetHoverZone(RowInteraction& active, HoverZone zone) {
    if (active.owner->closing) return;
    if (std::exchange(active.zone, zone) == zone) return;
    active.openOnUpdate = active.expand &&
        ((active.mode == HoverMode::Immediate && zone != HoverZone::Outside) ||
         (active.mode == HoverMode::Arrow && zone == HoverZone::Arrow));
    UpdateHoverVisual(active);
    if (active.openOnUpdate) active.hoverUpdate.Start();
}

void UpdatePointerZone(RowInteraction& active, I::PointerRoutedEventArgs const& args) {
    active.owner->focusWhenLoaded = nullptr;
    const auto zone = PointerZone(active, args);
    if (args.Pointer().PointerDeviceType() == PointerType::Mouse)
        UpdateCommandCursor(*active.owner, active.split, active.destination.HasAction() && zone == HoverZone::Body);
    SetHoverZone(active, zone);
}

void AddArrowBackground(RowInteraction& active) {
    auto states = X::VisualStateManager::GetVisualStateGroups(active.layout);
    for (const auto& group : states) {
        if (group.Name() == L"CommonStates") {
            active.commonStates = group;
            break;
        }
    }
    if (!active.commonStates) return;

    // An absolutely positioned child of Canvas cannot grow the menu's grid.
    C::Canvas overlay;
    overlay.IsHitTestVisible(false);
    C::Grid::SetColumnSpan(overlay, (std::max)(1u, active.layout.ColumnDefinitions().Size()));
    C::Grid::SetRowSpan(overlay, (std::max)(1u, active.layout.RowDefinitions().Size()));
    C::Canvas::SetZIndex(overlay, -1);
    C::Border background;
    background.CornerRadius(active.layout.CornerRadius());
    background.Opacity(0);
    overlay.Children().Append(background);
    active.layout.Children().Append(overlay);
    active.arrowLayer = overlay;
    active.arrowBackground = background;
    active.visualStateChanged = active.commonStates.CurrentStateChanged(winrt::auto_revoke,
        [row = &active](auto const&, X::VisualStateChangedEventArgs const& args) {
            OnRow(row, [&](auto& active) {
                if (!active.owner->closing && active.zone == HoverZone::Arrow && args.NewState() &&
                    args.NewState().Name() != L"Normal")
                    active.hoverUpdate.Start();
            });
        });
}

bool AttachPointerEvents(RowInteraction& active) {
    active.split.ApplyTemplate();
    active.layout = FindNamed(active.split, L"LayoutRoot").try_as<C::Grid>();
    active.chevron = FindNamed(active.split, L"SubItemChevron");
    if (!active.layout || !active.chevron) return false;
    active.expand = GetProvider<AV::IExpandCollapseProvider>(active.split, AP::PatternInterface::ExpandCollapse);
    if (active.mode == HoverMode::ArrowClick && !active.expand) return false;
    if (active.mode != HoverMode::Delayed && active.expand) {
        // Let XAML finish routing the enter event before opening its submenu.
        active.hoverUpdate = X::DispatcherTimer();
        active.hoverUpdate.Interval(std::chrono::milliseconds(1));
        active.tick = active.hoverUpdate.Tick(winrt::auto_revoke, [row = &active](auto const&, auto const&) {
            OnRow(row, [](auto& active) {
                active.hoverUpdate.Stop();
                if (active.owner->closing) return;
                const bool open = std::exchange(active.openOnUpdate, false);
                const auto provider = active.expand;
                const auto owner = active.owner;
                UpdateHoverVisual(active);
                if (open && session.get() == owner && !owner->closing && owner->menu.IsOpen() &&
                    provider.ExpandCollapseState() == X::Automation::ExpandCollapseState::Collapsed)
                    provider.Expand();
            });
        });
        if (active.mode == HoverMode::Arrow || active.mode == HoverMode::ArrowClick) AddArrowBackground(active);
    }

    if (active.arrowLayer && std::ranges::find(active.owner->submenus.items, active.split) !=
                                 active.owner->submenus.items.end()) {
        // Skip the subitem's native hover timer but let its presenter cancel
        // the parent flyout's pending close when entering this nested row.
        active.forwardEnter = winrt::box_value(I::PointerEventHandler([](auto const&, I::PointerRoutedEventArgs const& args) {
            args.Handled(false);
        }));
        active.split.AddHandler(X::UIElement::PointerEnteredEvent(), active.forwardEnter, true);
    }

    active.pointerEntered = active.layout.PointerEntered(winrt::auto_revoke,
        [row = &active](auto const&, I::PointerRoutedEventArgs const& args) {
            OnRow(row, [&](auto& active) {
                // In arrow-only mode we drive the native PointerOver state explicitly
                // because the XAML handler pairs it with starting the submenu timer.
                if (active.mode == HoverMode::ArrowClick || (active.mode == HoverMode::Arrow && active.expand))
                    args.Handled(true);
                if (args.Pointer().PointerDeviceType() == PointerType::Touch) return;
                UpdatePointerZone(active, args);
            });
        });
    active.pointerMoved = active.layout.PointerMoved(winrt::auto_revoke,
        [row = &active](auto const&, I::PointerRoutedEventArgs const& args) {
            OnRow(row, [&](auto& active) {
                if (args.Pointer().PointerDeviceType() != PointerType::Touch)
                    UpdatePointerZone(active, args);
            });
        });
    active.pointerExited = active.layout.PointerExited(winrt::auto_revoke,
        [row = &active](auto const&, auto const&) {
            OnRow(row, [](auto& active) {
                active.pressedPointer.reset();
                UpdateCommandCursor(*active.owner, active.split, false);
                SetHoverZone(active, HoverZone::Outside);
            });
        });
    if (!active.destination.HasAction() && active.mode != HoverMode::ArrowClick) return true;

    active.pointerPressed = active.layout.PointerPressed(winrt::auto_revoke,
        [row = &active](auto const&, I::PointerRoutedEventArgs const& args) {
            OnRow(row, [&](auto& active) {
                const auto zone = PointerZone(active, args);
                if ((zone == HoverZone::Body ||
                     (zone == HoverZone::Arrow && active.mode == HoverMode::ArrowClick)) &&
                    (args.Pointer().PointerDeviceType() == PointerType::Touch ||
                     args.GetCurrentPoint(active.layout).Properties().IsLeftButtonPressed())) {
                    active.pressedPointer = args.Pointer().PointerId();
                    active.pressedZone = zone;
                    args.Handled(true);
                }
            });
        });
    active.pointerReleased = active.layout.PointerReleased(winrt::auto_revoke,
        [row = &active](auto const&, I::PointerRoutedEventArgs const& args) {
            OnRow(row, [&](auto& active) {
                const bool pressedHere = std::exchange(active.pressedPointer, std::nullopt) == args.Pointer().PointerId();
                const auto zone = PointerZone(active, args);
                const bool clickOnly = active.mode == HoverMode::ArrowClick;
                if (pressedHere || (!clickOnly && zone == HoverZone::Body)) args.Handled(true);
                if (!pressedHere || active.owner->closing || active.pressedZone != zone) return;
                if (clickOnly && (zone == HoverZone::Arrow ||
                                  (zone == HoverZone::Body && !active.destination.HasAction()))) {
                    auto provider = active.expand;
                    if (provider.ExpandCollapseState() == X::Automation::ExpandCollapseState::Collapsed)
                        provider.Expand();
                } else if (zone == HoverZone::Body && active.destination.HasAction()) {
                    using Modifiers = winrt::Windows::System::VirtualKeyModifiers;
                    const bool elevate = active.owner->shiftAsAdmin &&
                        (args.KeyModifiers() & Modifiers::Shift) == Modifiers::Shift;
                    RunDestination(*active.owner, active.destination, elevate);
                }
            });
        });
    active.pointerCanceled = active.layout.PointerCanceled(winrt::auto_revoke,
        [row = &active](auto const&, auto const&) {
            OnRow(row, [](auto& active) {
                active.pressedPointer.reset();
                UpdateCommandCursor(*active.owner, active.split, false);
            });
        });
    return true;
}

constexpr wchar_t iconFont[] = L"Segoe Fluent Icons";
constexpr wchar_t shieldTaskGlyph = L'\uf760';

bool IconFontHasGlyph(wchar_t glyph) noexcept {
    winrt::com_ptr<IDWriteFactory> factory;
    winrt::com_ptr<IDWriteFontCollection> fonts;
    winrt::com_ptr<IDWriteFontFamily> family;
    winrt::com_ptr<IDWriteFont> font;
    UINT32 index{};
    BOOL found{}, hasGlyph{};
    return SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                         reinterpret_cast<IUnknown**>(factory.put()))) &&
           SUCCEEDED(factory->GetSystemFontCollection(fonts.put(), FALSE)) &&
           SUCCEEDED(fonts->FindFamilyName(iconFont, &index, &found)) && found &&
           SUCCEEDED(fonts->GetFontFamily(index, family.put())) &&
           SUCCEEDED(family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                                  DWRITE_FONT_STYLE_NORMAL, font.put())) &&
           SUCCEEDED(font->HasCharacter(glyph, &hasGlyph)) && hasGlyph;
}

C::FontIcon MakeIcon(wchar_t glyph) {
    if (glyph == shieldTaskGlyph) {
        static const bool hasShieldTask = IconFontHasGlyph(shieldTaskGlyph);
        if (!hasShieldTask) glyph = L'\uea18';
    }
    C::FontIcon icon;
    icon.FontFamily(X::Media::FontFamily(iconFont));
    icon.FontSize(16);
    icon.Glyph(winrt::hstring(std::wstring_view(&glyph, 1)));
    return icon;
}

bool DarkMenu(C::MenuFlyout const& menu) {
    try {
        if (auto root = menu.XamlRoot()) {
            if (auto content = root.Content().try_as<X::FrameworkElement>())
                return content.ActualTheme() == X::ElementTheme::Dark;
        }
        namespace V = winrt::Windows::UI::ViewManagement;
        const auto bg = V::UISettings().GetColorValue(V::UIColorType::Background);
        return bg.R + bg.G + bg.B < 384;
    } catch (...) { return false; }
}

C::IconElement RowIcon(const std::shared_ptr<IconEntry>& entry, wchar_t glyph, bool dark) {
    IconValue icon{glyph};
    if (entry) {
        const std::lock_guard guard(entry->lock);
        icon = dark ? entry->dark : entry->light;
    }
    if (icon.pixels) {
        try {
            X::Media::Imaging::WriteableBitmap bitmap(iconSize, iconSize);
            auto buffer = bitmap.PixelBuffer();
            if (buffer.Capacity() < icon.pixels->size()) throw winrt::hresult_error(E_FAIL);
            std::copy(icon.pixels->begin(), icon.pixels->end(), buffer.data());
            bitmap.Invalidate();
            X::Media::ImageBrush brush;
            brush.ImageSource(bitmap);
            X::Media::RectangleGeometry bounds;
            bounds.Rect({0, 0, 16, 16});
            C::PathIcon image;
            image.Data(bounds);
            image.Foreground(brush);
            image.Width(16);
            image.Height(16);
            return image;
        } catch (...) { /* Use the font fallback. */ }
    }
    if (icon.glyph) return MakeIcon(icon.glyph);
    return nullptr;
}

struct StockPowerAction {
    Destination destination;
    bool withUpdate;
};

struct StockMenu {
    std::vector<C::MenuFlyoutItemBase> rows;
    C::MenuFlyoutSubItem power{nullptr};
    std::vector<StockPowerAction> powerActions;
};

C::MenuFlyoutItem StockAction(StockMenu const& stock, std::wstring_view id) {
    const auto matches = [&](std::wstring_view candidate) -> C::MenuFlyoutItem {
        const auto title = Normalize(Twinui(candidate));
        if (title.empty()) return nullptr;
        for (auto const& item : stock.rows)
            if (auto command = item.try_as<C::MenuFlyoutItem>(); command && Normalize(command.Text()) == title)
                return command;
        return nullptr;
    };
    if (auto action = matches(id)) return action;
    if (id == L"10960") return matches(L"10944");
    if (id == L"10961") return matches(L"10945");
    return nullptr;
}

struct StockPowerCaption {
    CatalogItem const* item;
    std::wstring caption;
    unsigned keyCaption;
};

unsigned PowerKeyCaption(std::wstring_view action) {
    if (action == L"power:signOut") return 3041;
    if (action == L"power:sleep") return 3020;
    if (action == L"power:hibernate") return 3023;
    if (action == L"power:shutdown") return 3014;
    if (action == L"power:restart") return 3017;
    return 0;
}

std::vector<StockPowerCaption> ReadPowerCaptions(bool withUpdate) {
    std::vector<StockPowerCaption> captions;
    const auto add = [&](CatalogItem const& item, std::wstring_view caption, unsigned keyCaption) {
        if (!caption.empty()) captions.push_back({&item, Normalize(caption), keyCaption});
    };
    for (auto const& item : catalog) {
        if (!std::wstring_view(item.action).starts_with(L"power:") || !*item.resource) continue;
        if (!withUpdate) {
            const auto keyCaption = PowerKeyCaption(item.action);
            add(item, SystemString(item.resource), keyCaption);
            // Some stock captions differ from the system resource, for example Russian Sign out.
            add(item, item.names[DisplayLanguage()], keyCaption);
            continue;
        }
        const auto [plainId, estimatedId] = item.updateCaptions;
        if (!plainId) continue;
        const auto addResource = [&](unsigned id) {
            add(item, SystemString(L"shutdownux.dll,-" + std::to_wstring(id)), id + 1);
        };
        addResource(plainId);
        // Each of the eight estimates has an access-key resource next to it.
        // Shut down and restart share the block, with four IDs per estimate.
        for (unsigned offset = 0; offset < 32; offset += 4) addResource(estimatedId + offset);
    }
    return captions;
}

bool ReadStockPowerActions(StockMenu& stock) {
    static const auto regular = ReadPowerCaptions(false);
    for (auto const& row : stock.power.Items()) {
        if (row.try_as<C::MenuFlyoutSeparator>()) continue;
        const auto command = row.try_as<C::MenuFlyoutItem>();
        if (!command) return false;
        const auto caption = Normalize(command.Text());
        if (caption.empty()) return false;

        const auto matches = [&](StockPowerCaption const& entry) { return MatchesPowerCaption(caption, entry.caption); };
        auto const* candidates = &regular;
        auto found = std::ranges::find_if(*candidates, matches);
        const bool withUpdate = found == candidates->end();
        if (withUpdate) {
            static const auto updates = ReadPowerCaptions(true);
            candidates = &updates;
            found = std::ranges::find_if(*candidates, matches);
        }
        if (found == candidates->end()) return false;
        const auto* item = found->item;
        if (std::any_of(found + 1, candidates->end(), [&](StockPowerCaption const& entry) {
                return entry.item != item && matches(entry);
            }) || std::ranges::any_of(stock.powerActions, [&](StockPowerAction const& entry) {
                return entry.destination.item == item && entry.withUpdate == withUpdate;
            })) {
            return false;
        }
        stock.powerActions.push_back({{item, command, found->keyCaption}, withUpdate});
    }
    return !stock.powerActions.empty();
}

bool ExplorerStartsOnThisPc() {
    DWORD destination{};
    DWORD bytes = sizeof(destination);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                        L"LaunchTo", RRF_RT_REG_DWORD, nullptr, &destination, &bytes) == ERROR_SUCCESS &&
           destination == 1;
}

bool IsHomeEdition() {
    DWORD edition{};
    if (!GetProductInfo(10, 0, 0, 0, &edition)) return false;
    return edition == PRODUCT_CORE || edition == PRODUCT_CORE_N ||
           edition == PRODUCT_CORE_SINGLELANGUAGE || edition == PRODUCT_CORE_COUNTRYSPECIFIC;
}

// Shift and swapping use the stock action, independently of the optional menu row.
// The resolver still checks Windows availability and the user's credentials filter.
template<class ResolveAction>
auto ResolveAdminTerminal(bool swap, bool shift, ResolveAction resolve)
    -> decltype(resolve(catalog[0])) {
    if (swap || shift) {
        for (auto const& item : catalog)
            if (std::wstring_view(item.action) == L"native:10961") return resolve(item);
    }
    return std::nullopt;
}

struct AvailabilitySnapshot {
    std::array<bool, std::size(catalog)> unavailable{};
    std::array<bool, std::size(catalog)> credentialsRequired{};
};

constexpr PCWSTR uacPolicyKey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System";
constexpr PCWSTR settingsPolicyKey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer";

constexpr bool ConfirmedMissingError(LSTATUS status) {
    return status == ERROR_FILE_NOT_FOUND || status == ERROR_PATH_NOT_FOUND;
}

bool MissingFile(std::wstring const& path) {
    if (path.empty()) return false;
    const auto attributes = GetFileAttributesW(path.c_str());
    return attributes == INVALID_FILE_ATTRIBUTES ? ConfirmedMissingError(GetLastError()) :
                                                   (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

bool MissingControlRegistration(std::wstring_view resource) {
    const auto [kind, guid] = Split(resource, L':');
    if (kind != L"shell") return false;
    const auto key = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\ControlPanel\\NameSpace\\" +
                     std::wstring(guid);
    HKEY handle{};
    const auto status = RegOpenKeyExW(HKEY_LOCAL_MACHINE, key.c_str(), 0, KEY_QUERY_VALUE, &handle);
    if (status == ERROR_SUCCESS) RegCloseKey(handle);
    return ConfirmedMissingError(status);
}

std::optional<DWORD> ReadMachineDword(PCWSTR key, PCWSTR name) {
    DWORD value{};
    DWORD bytes = sizeof(value);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, name, RRF_RT_REG_DWORD, nullptr, &value, &bytes) != ERROR_SUCCESS)
        return {};
    return value;
}

enum class SettingsPolicyMode { None, Hide, ShowOnly, Unknown };

struct SettingsPolicy {
    SettingsPolicyMode mode;
    std::vector<std::wstring> pages;
};

SettingsPolicy ParseSettingsPolicy(std::wstring value) {
    for (auto& ch : value) {
        if (ch >= L'A' && ch <= L'Z') ch += L'a' - L'A';
    }
    auto [prefix, list] = Split(value, L':');
    SettingsPolicy policy{SettingsPolicyMode::Unknown, {}};
    if (prefix == L"hide") policy.mode = SettingsPolicyMode::Hide;
    else if (prefix == L"showonly") policy.mode = SettingsPolicyMode::ShowOnly;
    else return policy;

    do {
        const auto [page, rest] = Split(list, L';');
        if (page.empty() || !std::all_of(page.begin(), page.end(), [](wchar_t ch) {
                return (ch >= L'a' && ch <= L'z') || (ch >= L'0' && ch <= L'9') || ch == L'-' || ch == L'_';
            })) return {SettingsPolicyMode::Unknown, {}};
        policy.pages.emplace_back(page);
        if (page.size() == list.size()) return policy;
        list = rest;
    } while (true);
}

SettingsPolicy ReadSettingsPolicy(HKEY hive, PCWSTR key, PCWSTR name) {
    DWORD bytes{};
    auto status = RegGetValueW(hive, key, name, RRF_RT_REG_SZ, nullptr, nullptr, &bytes);
    if (ConfirmedMissingError(status)) return {SettingsPolicyMode::None, {}};
    if (status != ERROR_SUCCESS || bytes < sizeof(wchar_t) || bytes > 32768 || bytes % sizeof(wchar_t))
        return {SettingsPolicyMode::Unknown, {}};

    std::wstring value(bytes / sizeof(wchar_t), L'\0');
    status = RegGetValueW(hive, key, name, RRF_RT_REG_SZ, nullptr, value.data(), &bytes);
    if (status != ERROR_SUCCESS || bytes < sizeof(wchar_t) || bytes % sizeof(wchar_t))
        return {SettingsPolicyMode::Unknown, {}};
    value.resize(bytes / sizeof(wchar_t) - 1);
    if (value.empty()) return {SettingsPolicyMode::None, {}};
    return ParseSettingsPolicy(std::move(value));
}

std::optional<bool> SettingsPolicyHides(SettingsPolicy const& policy, std::wstring_view page,
                                        bool categoryRoot) {
    if (policy.mode == SettingsPolicyMode::None || policy.mode == SettingsPolicyMode::Unknown)
        return {};
    const bool listed = std::find(policy.pages.begin(), policy.pages.end(), page) != policy.pages.end();
    if (policy.mode == SettingsPolicyMode::Hide) return listed;
    // A category can still be present through pages outside the mod's catalog.
    return !categoryRoot && !listed;
}

bool HiddenBySettingsPolicy(std::wstring_view page, bool categoryRoot,
                            std::array<SettingsPolicy, 2> const& policies) {
    bool hidden = false;
    for (auto const& policy : policies) {
        if (policy.mode == SettingsPolicyMode::None) continue;
        // When both scopes are configured, hide only if both confirm it.
        if (!SettingsPolicyHides(policy, page, categoryRoot).value_or(false)) return false;
        hidden = true;
    }
    return hidden;
}

constexpr bool SavedPasskeysAbsent(DWORD build, std::optional<DWORD> revision) {
    // The public Windows 11 rollout began with KB5030310 (22621.2361).
    return build < 22621 || (build == 22621 && revision && *revision < 2361);
}

DWORD ReadWindowsBuild() {
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    const auto module = GetModuleHandleW(L"ntdll.dll");
    if (!module) return 0;
    const auto getVersion = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(module, "RtlGetVersion"));
    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    return getVersion && getVersion(&version) == 0 ? version.dwBuildNumber : 0;
}

std::optional<DWORD> ReadWindowsRevision() {
    return ReadMachineDword(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"UBR");
}

constexpr bool PreferLegacyDeveloperTitle(DWORD build, std::optional<DWORD> revision) {
    // The Advanced page began rolling out with KB5065789 (26100.6725).
    return build && (build < 26100 || (build == 26100 && revision && *revision < 6725));
}

struct NetworkInterfaces {
    bool ethernet{};
    bool wifi{};
    bool cellular{};
};

bool IsActiveSoftwareEthernet(MIB_IF_ROW2 const& row) {
    const auto& flags = row.InterfaceAndOperStatusFlags;
    return row.Type == IF_TYPE_ETHERNET_CSMACD && row.OperStatus == IfOperStatusUp &&
           !flags.HardwareInterface && !flags.FilterInterface;
}

bool IsAddressedSoftwareEthernet(MIB_IF_ROW2 const& row, MIB_UNICASTIPADDRESS_TABLE const& addresses) {
    return IsActiveSoftwareEthernet(row) &&
           std::any_of(addresses.Table, addresses.Table + addresses.NumEntries, [&](auto const& address) {
               return address.InterfaceLuid.Value == row.InterfaceLuid.Value;
           });
}

NetworkInterfaces ReadNetworkInterfaces() {
    MIB_IF_TABLE2* table{};
    if (GetIfTable2(&table) != NO_ERROR) return {true, true, true};
    NetworkInterfaces interfaces;
    for (DWORD i = 0; i < table->NumEntries; ++i) {
        auto const& entry = table->Table[i];
        interfaces.ethernet |= entry.Type == IF_TYPE_ETHERNET_CSMACD &&
                               entry.InterfaceAndOperStatusFlags.HardwareInterface;
        interfaces.wifi |= entry.Type == IF_TYPE_IEEE80211;
        interfaces.cellular |= entry.Type == IF_TYPE_WWANPP || entry.Type == IF_TYPE_WWANPP2;
    }
    const auto first = table->Table;
    const auto last = first + table->NumEntries;
    if (!interfaces.ethernet && std::any_of(first, last, IsActiveSoftwareEthernet)) {
        // Adapter tables also report Ethernet filters and software interfaces with no IP binding.
        MIB_UNICASTIPADDRESS_TABLE* addresses{};
        if (GetUnicastIpAddressTable(AF_UNSPEC, &addresses) != NO_ERROR) {
            interfaces.ethernet = true;
        } else {
            interfaces.ethernet = std::any_of(first, last, [&](auto const& entry) {
                return IsAddressedSoftwareEthernet(entry, *addresses);
            });
            FreeMibTable(addresses);
        }
    }
    FreeMibTable(table);
    return interfaces;
}

constexpr bool KeyboardPageKnownMissing(DWORD build, HRESULT resourceStatus) {
    return build == 26100 && resourceStatus == HRESULT_FROM_WIN32(ERROR_MRM_NAMED_RESOURCE_NOT_FOUND);
}

constexpr bool MissingDeviceSettingsPage(std::wstring_view page, NetworkInterfaces interfaces,
                                         bool keyboardPageMissing) {
    if (page == L"devices-keyboard") return keyboardPageMissing;
    if (page == L"network-ethernet") return !interfaces.ethernet;
    if (page == L"network-wifi") return !interfaces.wifi;
    if (page == L"network-mobilehotspot") return !interfaces.ethernet && !interfaces.wifi && !interfaces.cellular;
    return false;
}

std::optional<bool> TokenHasEnabledAdministrators(HANDLE token) {
    BYTE sid[SECURITY_MAX_SID_SIZE]{};
    DWORD sidSize = sizeof(sid);
    if (!CreateWellKnownSid(WinBuiltinAdministratorsSid, nullptr, sid, &sidSize)) return {};

    DWORD bytes{};
    if (GetTokenInformation(token, TokenGroups, nullptr, 0, &bytes) ||
        GetLastError() != ERROR_INSUFFICIENT_BUFFER || bytes < sizeof(TOKEN_GROUPS)) return {};
    std::vector<BYTE> buffer(bytes);
    if (!GetTokenInformation(token, TokenGroups, buffer.data(), bytes, &bytes)) return {};
    const auto groups = reinterpret_cast<TOKEN_GROUPS const*>(buffer.data());
    for (DWORD i = 0; i < groups->GroupCount; ++i) {
        auto const& group = groups->Groups[i];
        if ((group.Attributes & SE_GROUP_ENABLED) && EqualSid(group.Sid, sid)) return true;
    }
    return false;
}

constexpr bool CredentialsNeeded(TOKEN_ELEVATION_TYPE type, std::optional<bool> administrator,
                                 std::optional<DWORD> adminPrompt) {
    if (type == TokenElevationTypeFull || !administrator) return false;
    if (!*administrator) return type == TokenElevationTypeDefault || type == TokenElevationTypeLimited;
    return type == TokenElevationTypeLimited && adminPrompt && (*adminPrompt == 1 || *adminPrompt == 3);
}

constexpr bool LegacyAdminApprovalMode(LSTATUS status, DWORD mode) {
    return ConfirmedMissingError(status) || (status == ERROR_SUCCESS && mode == 1);
}

bool CredentialsNeeded() {
    HANDLE rawToken{};
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &rawToken)) return false;
    const std::unique_ptr<void, decltype(&CloseHandle)> token(rawToken, CloseHandle);
    TOKEN_ELEVATION_TYPE type{};
    DWORD bytes{};
    if (!GetTokenInformation(token.get(), TokenElevationType, &type, sizeof(type), &bytes)) return false;

    // Administrator protection uses a separate on-demand token and prompt policy.
    // The legacy token and policy checks cannot classify that mode reliably.
    DWORD mode{};
    bytes = sizeof(mode);
    const auto status = RegGetValueW(HKEY_LOCAL_MACHINE, uacPolicyKey, L"TypeOfAdminApprovalMode",
                                     RRF_RT_REG_DWORD, nullptr, &mode, &bytes);
    if (!LegacyAdminApprovalMode(status, mode)) return false;

    if (type == TokenElevationTypeDefault) {
        // With UAC off, administrators can get an unlinked token with full access.
        return CredentialsNeeded(type, TokenHasEnabledAdministrators(token.get()), {});
    }
    if (type != TokenElevationTypeLimited) return false;

    TOKEN_LINKED_TOKEN linked{};
    if (!GetTokenInformation(token.get(), TokenLinkedToken, &linked, sizeof(linked), &bytes)) return false;
    const std::unique_ptr<void, decltype(&CloseHandle)> fullToken(linked.LinkedToken, CloseHandle);
    return CredentialsNeeded(type, TokenHasEnabledAdministrators(fullToken.get()),
                             ReadMachineDword(uacPolicyKey, L"ConsentPromptBehaviorAdmin"));
}

bool RequiresAdministrator(std::wstring_view kind, std::wstring_view target) {
    // These Windows executables use requireAdministrator. Ordinary MMC routes
    // and tools that can also open with standard rights are kept visible.
    if (kind == L"exe") {
        const auto name = Split(target, L';').first;
        return name == L"OptionalFeatures.exe" || name == L"RecoveryDrive.exe" || name == L"MdSched.exe";
    }
    return kind == L"native" && target == L"10961";
}

AvailabilitySnapshot BuildAvailability() {
    AvailabilitySnapshot result;
    const bool home = IsHomeEdition();
    const auto interfaces = ReadNetworkInterfaces();
    const auto build = ReadWindowsBuild();
    const bool keyboardPageMissing = build == 26100 && KeyboardPageKnownMissing(build, ReadDeviceKeyboardResourceStatus());
    const bool startsOnThisPc = ExplorerStartsOnThisPc();
    const bool noPasskeys = build && SavedPasskeysAbsent(build, build == 22621 ? ReadWindowsRevision() : std::nullopt);
    const bool credentials = CredentialsNeeded();
    const bool missingControlHost = MissingFile(SystemPath(L"control.exe"));
    constexpr PCWSTR policyName = L"SettingsPageVisibility";
    const std::array policies{ReadSettingsPolicy(HKEY_LOCAL_MACHINE, settingsPolicyKey, policyName),
                              ReadSettingsPolicy(HKEY_CURRENT_USER, settingsPolicyKey, policyName)};

    for (size_t i = 0; i < std::size(catalog) && !unloading; ++i) {
        auto const& item = catalog[i];
        const auto [kind, target] = Split(item.action, L':');
        result.credentialsRequired[i] = credentials && RequiresAdministrator(kind, target);
        if (kind == L"exe") {
            const auto [program, args] = Split(target, L';');
            result.unavailable[i] = MissingFile(ProgramPath(program)) ||
                (program.ends_with(L".cpl") && missingControlHost) ||
                (args.ends_with(L".msc") && MissingFile(SystemPath(args))) ||
                (home && (args == L"gpedit.msc" || args == L"secpol.msc" || args == L"lusrmgr.msc"));
        } else if (kind == L"control") {
            result.unavailable[i] = missingControlHost || MissingControlRegistration(item.resource) ||
                                     (home && target == L"Microsoft.BitLockerDriveEncryption");
        } else if (kind == L"folder") {
            result.unavailable[i] = startsOnThisPc && target == L"0AC0837C-BBF8-452A-850D-79D08E667CA7";
        } else if (kind == L"uri" || kind == L"category") {
            const auto page = Split(target, L';').first;
            const bool categoryRoot = kind == L"uri" && item.parent < 0 && page != L"windowsupdate";
            result.unavailable[i] = MissingDeviceSettingsPage(page, interfaces, keyboardPageMissing) ||
                                     (page == L"savedpasskeys" && noPasskeys) ||
                                     (!home && HiddenBySettingsPolicy(page, categoryRoot, policies));
        }
    }
    return result;
}

// Coalesce rapid reopenings without keeping hardware and policy changes stale for 20 seconds.
constexpr ULONGLONG availabilityRefreshInterval = 1000;
SRWLOCK availabilityLock = SRWLOCK_INIT;
AvailabilitySnapshot availability;
std::atomic<bool> availabilityRefreshing{};
std::atomic<ULONGLONG> availabilityLastRefresh{};

AvailabilitySnapshot ReadAvailability() {
    AcquireSRWLockShared(&availabilityLock);
    const auto result = availability;
    ReleaseSRWLockShared(&availabilityLock);
    return result;
}

void CALLBACK RefreshAvailabilityWorker(PTP_CALLBACK_INSTANCE, PVOID) noexcept {
    try {
        if (!unloading) {
            const auto next = BuildAvailability();
            if (!unloading) {
                AcquireSRWLockExclusive(&availabilityLock);
                availability = next;
                ReleaseSRWLockExclusive(&availabilityLock);
            }
        }
    } catch (...) {
        // Keep the most recent complete snapshot when a refresh cannot finish.
    }
    availabilityLastRefresh = GetTickCount64();
    availabilityRefreshing = false;
}

void RefreshAvailability(bool force = false) {
    const auto isFresh = [] {
        const auto refreshedAt = availabilityLastRefresh.load();
        return refreshedAt && GetTickCount64() - refreshedAt < availabilityRefreshInterval;
    };
    if (unloading || (!force && isFresh()) || availabilityRefreshing.exchange(true)) return;
    if (unloading || (!force && isFresh())) {
        availabilityRefreshing = false;
        return;
    }

    if (moduleWorkQueue.Submit(RefreshAvailabilityWorker)) return;
    availabilityLastRefresh = GetTickCount64();
    availabilityRefreshing = false;
}

std::optional<Destination> Resolve(CatalogItem const& item, StockMenu const& stock,
                                   AvailabilitySnapshot const& availability, bool hideAdminCommands) {
    const auto index = &item - catalog;
    if (availability.unavailable[index] || (hideAdminCommands && availability.credentialsRequired[index]))
        return std::nullopt;
    auto [kind, target] = Split(item.action, L':');
    Destination destination{&item};
    if (kind == L"native") {
        destination.original = StockAction(stock, target);
        if (!destination.original || !destination.original.IsEnabled()) return std::nullopt;
    }
    return destination;
}

wchar_t FoldQuickKey(wchar_t key) {
    wchar_t upper{};
    return LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_UPPERCASE, &key, 1, &upper, 1,
                         nullptr, nullptr, 0) ? upper : key;
}

bool IsQuickKey(wchar_t key) {
    WORD type{};
    return key && GetStringTypeW(CT_CTYPE1, &key, 1, &type) && (type & (C1_ALPHA | C1_DIGIT));
}

std::wstring_view StockQuickKeyId(CatalogItem const& item) {
    const auto [kind, target] = Split(item.action, L':');
    if (kind == L"native") return target;
    if (target == L"network-status") return L"10912";
    if (target == L"about") return L"10915";
    if (target == L"powersleep") return L"10913";
    if (target == L"installed-apps") return L"10946";
    if (target == L"mmc.exe;devmgmt.msc") return L"10916";
    return {};
}

std::wstring_view FindStockQuickKeyVariant(C::MenuFlyoutItem const& original, std::wstring_view id) {
    if (!original) return id;
    const auto title = Normalize(original.Text());
    if (id == L"10960" && title != Normalize(Twinui(id))) return L"10944";
    if (id == L"10961" && title != Normalize(Twinui(id))) return L"10945";
    return id;
}

std::optional<QuickKeyMark> MenuQuickKey(StockMenu const& stock, Destination const& destination,
                                       bool powerOpener, std::wstring_view caption, wchar_t& key) {
    X::UIElement source{nullptr};
    std::wstring resource;
    if (powerOpener) {
        source = stock.power;
        resource = L"twinui.pcshell.dll,-10930";
    } else if (destination.item) {
        auto id = StockQuickKeyId(*destination.item);
        auto original = destination.original;
        if (!original && !id.empty()) {
            original = StockAction(stock, id);
            if (!original && id == L"10946") {
                id = L"10911";
                original = StockAction(stock, id);
            }
        }
        if (!original) return std::nullopt;
        source = original;
        if (destination.powerKeyCaption) {
            resource = L"shutdownux.dll,-" + std::to_wstring(destination.powerKeyCaption);
        } else if (!id.empty()) {
            resource = L"twinui.pcshell.dll,-" + std::wstring(FindStockQuickKeyVariant(original, id));
        }
    }
    if (!source) return std::nullopt;
    const auto access = source.AccessKey();
    if (access.size() != 1 || !IsQuickKey(access[0])) return std::nullopt;
    key = FoldQuickKey(access[0]);
    const auto raw = resource.empty() ? std::wstring{} : RawSystemString(resource);
    return MarkQuickKey(raw, caption, key, FoldQuickKey);
}

bool MenuInputCurrent(MenuSession const* owner) {
    return owner && !unloading && session.get() == owner && !owner->closing;
}

bool MenuInputActive(MenuSession const* owner) {
    return MenuInputCurrent(owner) && owner->menu.IsOpen();
}

AV::IExpandCollapseProvider QuickKeyExpander(MenuSession const& active,
                                            C::MenuFlyoutSubItem const& submenu) {
    const auto found = std::ranges::find_if(active.rows, [&](auto const& row) { return row->split == submenu; });
    return found == active.rows.end() ? nullptr : (*found)->expand;
}

bool QuickKeySubmenuOpen(MenuSession const& active, C::MenuFlyoutSubItem const& submenu) {
    const auto provider = QuickKeyExpander(active, submenu);
    return provider && provider.ExpandCollapseState() == X::Automation::ExpandCollapseState::Expanded;
}

std::vector<C::MenuFlyoutSubItem> Ancestors(MenuSession const& active, C::MenuFlyoutItemBase element) {
    std::vector<C::MenuFlyoutSubItem> path;
    while (element) {
        auto it = std::ranges::find(active.keyRows, element, &MenuKeyRow::element);
        if (it == active.keyRows.end() || !it->parent) break;
        path.push_back(it->parent);
        element = it->parent;
    }
    std::ranges::reverse(path);
    return path;
}

void ExpandForQuickKey(MenuSession& active, C::MenuFlyoutSubItem const& submenu) {
    const auto keep = Ancestors(active, submenu);
    const auto provider = QuickKeyExpander(active, submenu);
    if (!provider) return;
    // XAML providers can dispatch menu events. Hold providers independently of the session.
    std::vector<AV::IExpandCollapseProvider> otherMenus;
    for (auto const& row : active.rows) {
        row->openOnUpdate = false;
        if (row->hoverUpdate) row->hoverUpdate.Stop();
        if (row->split != submenu && std::ranges::find(keep, row->split) == keep.end() && row->expand &&
            row->expand.ExpandCollapseState() == X::Automation::ExpandCollapseState::Expanded)
            otherMenus.push_back(row->expand);
    }
    auto owner = &active;
    for (auto const& other : otherMenus) {
        other.Collapse();
        if (!MenuInputActive(owner)) return;
    }
    if (provider.ExpandCollapseState() == X::Automation::ExpandCollapseState::Collapsed)
        provider.Expand();
}

void FocusQuickKeyRow(MenuSession& active, C::MenuFlyoutItemBase const& row) {
    if (!row.XamlRoot() || !row.Focus(X::FocusState::Keyboard)) return;
    if (!MenuInputActive(&active)) return;
    active.focusWhenLoaded = nullptr;
    X::BringIntoViewOptions options;
    options.AnimationDesired(false);
    row.StartBringIntoView(options);
}

void ContinueQuickKey(MenuSession& active) {
    auto target = active.focusWhenLoaded;
    if (!target || !MenuInputActive(&active)) return;
    for (auto const& parent : Ancestors(active, target)) {
        if (!parent.IsLoaded()) return;
        if (!QuickKeySubmenuOpen(active, parent)) {
            ExpandForQuickKey(active, parent);
            // Loaded on the next ancestor or the target resumes the walk.
            return;
        }
    }
    if (target.IsLoaded()) FocusQuickKeyRow(active, target);
}

void LaunchKeyboardCommand(MenuSession& active, MenuKeyRow const& row) {
    if (active.keyLaunch && active.keyLaunch.IsEnabled()) return;
    const auto destination = row.destination;
    const bool elevate = ShiftRequested(active);
    X::VisualStateManager::GoToState(row.element, L"PointerOver", false);
    // The command may close the window synchronously. Leave time for the
    // compositor to display the same visual state as a pointer launch.
    active.keyLaunch = X::DispatcherTimer();
    active.keyLaunch.Interval(std::chrono::milliseconds(60));
    active.keyLaunchTick = active.keyLaunch.Tick(winrt::auto_revoke,
        [owner = &active, destination, elevate](auto const& sender, auto const&) {
            sender.template as<X::DispatcherTimer>().Stop();
            if (!MenuInputActive(owner)) return;
            try { RunDestination(*owner, destination, elevate); }
            catch (...) { Wh_Log(L"Win+X keyboard command failed"); }
        });
    active.keyLaunch.Start();
}

wchar_t QuickKeyFromInput(I::KeyRoutedEventArgs const& args, bool useShiftForElevation) {
    BYTE keyboard[256]{};
    if (!GetKeyboardState(keyboard) || (keyboard[VK_CONTROL] & 0x80) || (keyboard[VK_MENU] & 0x80))
        return {};
    // Some layouts need Shift to type a digit. Prefer the actual character.
    return Elevation::InputKey(useShiftForElevation && (keyboard[VK_SHIFT] & 0x80), [&](bool plain) {
        if (plain) keyboard[VK_SHIFT] = keyboard[VK_LSHIFT] = keyboard[VK_RSHIFT] = 0;
        wchar_t text[8]{};
        // Leave the keyboard layout's dead-key state unchanged.
        const auto length = ToUnicodeEx(static_cast<UINT>(args.OriginalKey()), args.KeyStatus().ScanCode,
                                        keyboard, text, ARRAYSIZE(text), 4, GetKeyboardLayout(0));
        return length == 1 && IsQuickKey(text[0]) ? FoldQuickKey(text[0]) : wchar_t{};
    });
}

void OnQuickKey(MenuSession& active, I::KeyRoutedEventArgs const& args) {
    const wchar_t key = QuickKeyFromInput(args, active.shiftAsAdmin);
    if (!key) {
        active.focusWhenLoaded = nullptr;
        active.keyCycle = {};
        return;
    }
    // Consume an auto-repeat before it changes the cycle or launches an action.
    if (args.KeyStatus().WasKeyDown) {
        if (active.keyCycle.key == key ||
            std::ranges::find(active.keyRows, key, &MenuKeyRow::key) != active.keyRows.end())
            args.Handled(true);
        return;
    }
    std::vector<QuickKeyTarget> targets;
    targets.reserve(active.keyRows.size());
    for (auto const& row : active.keyRows) {
        if (row.key != key) {
            targets.emplace_back();
            continue;
        }
        const bool opener = !row.destination.HasAction();
        const bool visible = std::ranges::all_of(Ancestors(active, row.element),
            [&](auto const& parent) { return QuickKeySubmenuOpen(active, parent); });
        targets.push_back({row.key, visible,
                           static_cast<bool>(row.parent), opener,
                           opener && QuickKeySubmenuOpen(active, row.element.as<C::MenuFlyoutSubItem>())});
    }
    const auto decision = ChooseQuickKey(targets, active.quickKeys, key, active.keyCycle);
    if (decision.action == QuickKeyAction::Ignore) return;
    args.Handled(true);
    if (active.keyLaunch && active.keyLaunch.IsEnabled()) return;
    active.focusWhenLoaded = nullptr;
    const auto& target = active.keyRows[decision.index];
    switch (decision.action) {
    case QuickKeyAction::Expand:
        active.focusWhenLoaded = nullptr;
        ExpandForQuickKey(active, target.element.as<C::MenuFlyoutSubItem>());
        break;
    case QuickKeyAction::Focus: {
        auto element = target.element;
        active.focusWhenLoaded = element;
        ContinueQuickKey(active);
        break;
    }
    case QuickKeyAction::Launch:
        LaunchKeyboardCommand(active, target);
        break;
    case QuickKeyAction::Ignore:
        break;
    }
}

void OnMenuPreviewKey(MenuSession& active, I::KeyRoutedEventArgs const& args) {
    switch (args.Key()) {
    case Key::Shift: case Key::LeftShift: case Key::RightShift:
    case Key::Control: case Key::LeftControl: case Key::RightControl:
    case Key::Menu: case Key::LeftMenu: case Key::RightMenu:
        return; // A modifier alone does not cancel a pending focus change.
    case Key::Up: case Key::Down: case Key::Left: case Key::Right:
    case Key::Home: case Key::End: case Key::PageUp: case Key::PageDown:
    case Key::Tab: case Key::Escape:
        active.keyCycle = {};
        active.focusWhenLoaded = nullptr;
        return;
    case Key::Enter: case Key::Space:
        break;
    default:
        if (active.quickKeys != QuickKeyMode::Off) OnQuickKey(active, args);
        return;
    }
    active.keyCycle = {};
    active.focusWhenLoaded = nullptr;
    for (auto node = args.OriginalSource().try_as<X::DependencyObject>(); node;
         node = X::Media::VisualTreeHelper::GetParent(node)) {
        auto element = node.try_as<C::MenuFlyoutItemBase>();
        if (!element) continue;
        const auto row = std::ranges::find(active.keyRows, element, &MenuKeyRow::element);
        if (row != active.keyRows.end() && row->destination.HasAction() &&
            (args.Key() == Key::Enter || element.try_as<C::MenuFlyoutItem>())) {
            args.Handled(true);
            if (!args.KeyStatus().WasKeyDown) LaunchKeyboardCommand(active, *row);
        }
        break;
    }
}

C::TextBlock FindCaptionBlock(X::DependencyObject const& node, std::wstring_view title,
                              std::wstring_view marked) {
    if (auto block = node.try_as<C::TextBlock>(); block && (block.Text() == title || block.Text() == marked))
        return block;
    for (int index = 0; index < X::Media::VisualTreeHelper::GetChildrenCount(node); ++index) {
        auto child = FindCaptionBlock(X::Media::VisualTreeHelper::GetChild(node, index), title, marked);
        if (child) return child;
    }
    return nullptr;
}

void ApplyQuickKeyMark(MenuKeyRow const& row) {
    if (!row.mark) return;
    const auto leaf = row.element.try_as<C::MenuFlyoutItem>();
    const auto caption = leaf ? leaf.Text() : row.element.as<C::MenuFlyoutSubItem>().Text();
    auto block = FindCaptionBlock(row.element, caption, row.mark->caption);
    if (!block) return;
    auto inlines = block.Inlines();
    inlines.Clear();
    const std::wstring_view text = row.mark->caption;
    const auto addRun = [&](std::wstring_view value, bool underline) {
        if (value.empty()) return;
        X::Documents::Run run;
        run.Text(winrt::hstring(value));
        if (underline) {
            X::Documents::Underline line;
            line.Inlines().Append(run);
            inlines.Append(line);
        } else {
            inlines.Append(run);
        }
    };
    addRun(text.substr(0, row.mark->index), false);
    addRun(text.substr(row.mark->index, 1), true);
    addRun(text.substr(row.mark->index + 1), false);
}

void BindMenuKeyPresenter(MenuSession& active, C::MenuFlyoutItemBase const& item) {
    for (auto node = X::Media::VisualTreeHelper::GetParent(item); node;
         node = X::Media::VisualTreeHelper::GetParent(node)) {
        auto presenter = node.try_as<C::MenuFlyoutPresenter>();
        if (!presenter) continue;
        if (std::ranges::find(active.keyPresenters, presenter, &MenuKeyPresenter::element) !=
            active.keyPresenters.end()) return;
        MenuKeyPresenter handlers;
        handlers.element = presenter;
        handlers.keyDown = presenter.PreviewKeyDown(winrt::auto_revoke,
            [owner = &active](auto const&, I::KeyRoutedEventArgs const& args) {
                if (!MenuInputActive(owner)) return;
                try { OnMenuPreviewKey(*owner, args); }
                catch (...) { Wh_Log(L"Could not process Win+X navigation key"); }
            });
        active.keyPresenters.push_back(std::move(handlers));
        return;
    }
}

void RememberSubmenuRoot(SubmenuCleanup& cleanup, X::XamlRoot const& root);
void Restore() noexcept;

void AddMenuKeyRow(MenuSession& active, C::MenuFlyoutItemBase const& element,
                   Destination const& destination, C::MenuFlyoutSubItem const& parent,
                   StockMenu const& stock, bool allowLetter, bool powerOpener, size_t mnemonic,
                   CatalogItem const* keySource) {
    MenuKeyRow row;
    row.element = element;
    row.parent = parent;
    row.destination = destination;
    if (active.quickKeys != QuickKeyMode::Off && allowLetter) {
        const auto leaf = element.try_as<C::MenuFlyoutItem>();
        const auto caption = leaf ? leaf.Text() : element.as<C::MenuFlyoutSubItem>().Text();
        if (mnemonic < caption.size()) {
            row.key = FoldQuickKey(caption[mnemonic]);
            row.mark = QuickKeyMark{std::wstring(caption), mnemonic};
        } else {
            // A disabled ancestor can still open a submenu. Its stock
            // access key belongs to the label, not to a runnable action.
            const auto& source = destination.item ? destination : Destination{keySource};
            row.mark = MenuQuickKey(stock, source, powerOpener, caption, row.key);
        }
        if (row.key) {
            X::Automation::AutomationProperties::SetAccessKey(
                element, winrt::hstring(std::wstring_view(&row.key, 1)));
        }
    }
    row.loaded = element.Loaded(winrt::auto_revoke,
        [owner = &active, index = active.keyRows.size()](auto const&, auto const&) {
            if (!MenuInputCurrent(owner)) return;
            try {
                auto const& row = owner->keyRows[index];
                if (row.parent) {
                    RememberSubmenuRoot(owner->submenus, row.element.XamlRoot());
                    // Opening a XAML popup can reset the stationary pointer to an arrow.
                    // Only restore a cursor still owned by this submenu's active label.
                    if (owner->cursorElement == row.parent && GetCursor() != owner->commandCursor)
                        SetCursor(owner->commandCursor);
                    for (auto const& sub : owner->rows) {
                        if (sub->split == row.element && !sub->layout && !AttachPointerEvents(*sub)) {
                            Wh_Log(L"Incompatible nested Win+X template");
                            Restore();
                            return;
                        }
                    }
                }
                BindMenuKeyPresenter(*owner, row.element);
                ApplyQuickKeyMark(row);
                if (owner->focusWhenLoaded) {
                    const auto path = Ancestors(*owner, owner->focusWhenLoaded);
                    if (row.element == owner->focusWhenLoaded ||
                        std::ranges::any_of(path, [&](auto const& sub) { return sub == row.element; }))
                        ContinueQuickKey(*owner);
                }
            } catch (...) { Wh_Log(L"Could not initialize Win+X keyboard controls"); }
        });
    active.keyRows.push_back(std::move(row));
}

void LeaveNativeAccessKeyMode() {
    // The shell enters native access-key mode when opening Win+X. That mode can
    // consume a letter before PreviewKeyDown, even if the cloned rows lack keys.
    // The tray message completes after the shell has shown the menu and cannot
    // call into the mod after its subclass is removed during unload.
    if (!trayWindow || !PostMessageW(trayWindow, setupMessage, resetNativeAccessKeys, 0))
        I::AccessKeyManager::ExitDisplayMode();
}

void RememberSubmenuRoot(SubmenuCleanup& cleanup, X::XamlRoot const& root) {
    if (root && std::ranges::find(cleanup.roots, root) == cleanup.roots.end()) cleanup.roots.push_back(root);
}

bool ContainsOwnedSubmenu(X::DependencyObject const& child, SubmenuCleanup const& cleanup) {
    if (!child) return false;
    if (const auto presenter = child.try_as<C::MenuFlyoutPresenter>()) {
        // Match cloned submenu entries by identity. An outer menu presenter
        // and an unrelated submenu with the same captions must stay untouched.
        for (auto const& item : presenter.Items()) {
            if (std::ranges::find(cleanup.items, item) != cleanup.items.end()) return true;
        }
        return false;
    }
    for (int index = 0; index < X::Media::VisualTreeHelper::GetChildrenCount(child); ++index) {
        if (ContainsOwnedSubmenu(X::Media::VisualTreeHelper::GetChild(child, index), cleanup)) return true;
    }
    return false;
}

std::vector<P::Popup> FindSubmenuPopups(SubmenuCleanup& cleanup) {
    std::vector<P::Popup> owned;
    if (cleanup.items.empty()) return owned;
    for (auto const& item : cleanup.items) RememberSubmenuRoot(cleanup, item.XamlRoot());
    for (auto const& root : cleanup.roots) {
        for (auto const& popup : X::Media::VisualTreeHelper::GetOpenPopupsForXamlRoot(root)) {
            if (std::ranges::find(owned, popup) == owned.end() && ContainsOwnedSubmenu(popup.Child(), cleanup))
                owned.push_back(popup);
        }
    }
    return owned;
}

void ClosePopupWindows(std::vector<P::Popup> const& popups) noexcept {
    for (auto const& popup : popups) {
        try { if (popup.IsOpen()) popup.IsOpen(false); }
        catch (...) { Wh_Log(L"Could not close the Win+X submenu popup"); }
    }
}

constexpr UINT submenuSweepInterval = 100;
constexpr ULONGLONG submenuCleanupWindow = 750;

UINT_PTR SubmenuCleanupTimerId() noexcept {
    return reinterpret_cast<UINT_PTR>(&pendingSubmenuCleanups);
}

void ClosePendingSubmenuPopups(bool retry = true) noexcept {
    if (!pendingSubmenuCleanups) return;
    // Closing a XAML popup may dispatch another flyout event.
    auto pending = std::exchange(*pendingSubmenuCleanups, {});
    for (auto& cleanup : pending) {
        try { ClosePopupWindows(FindSubmenuPopups(cleanup)); }
        catch (...) { Wh_Log(L"Could not identify the detached Win+X submenu popups"); }

        // XAML can publish the popup after this message has already run.
        if (pendingSubmenuCleanups && retry && !unloading && GetTickCount64() < cleanup.retryUntil) {
            try { pendingSubmenuCleanups->push_back(std::move(cleanup)); }
            catch (...) { Wh_Log(L"Could not retain the detached Win+X submenu cleanup"); }
        }
    }
    if (pendingSubmenuCleanups && pendingSubmenuCleanups->empty() && trayWindow)
        KillTimer(trayWindow, SubmenuCleanupTimerId());
}

void QueueSubmenuCleanup(SubmenuCleanup&& cleanup) noexcept {
    if (!pendingSubmenuCleanups || cleanup.items.empty()) return;
    try {
        const bool first = pendingSubmenuCleanups->empty();
        cleanup.retryUntil = GetTickCount64() + submenuCleanupWindow;
        pendingSubmenuCleanups->push_back(std::move(cleanup));
        if (unloading || !trayWindow ||
            (first && !SetTimer(trayWindow, SubmenuCleanupTimerId(), submenuSweepInterval, nullptr))) {
            ClosePendingSubmenuPopups(false);
        } else if (first && !PostMessageW(trayWindow, setupMessage, sweepClosedSubmenus, 0)) {
            ClosePendingSubmenuPopups();
        }
    } catch (...) {
        Wh_Log(L"Could not schedule closing the detached Win+X submenus");
    }
}

void CloseSubmenus(MenuSession& active) noexcept {
    const bool firstClose = !std::exchange(active.closing, true);
    std::vector<P::Popup> popups;
    try { popups = FindSubmenuPopups(active.submenus); }
    catch (...) { Wh_Log(L"Could not identify the open Win+X submenu popups"); }

    std::vector<AV::IExpandCollapseProvider> expanded;
    if (firstClose) {
        active.focusWhenLoaded = nullptr;
        for (auto const& row : active.rows) {
            row->openOnUpdate = false;
            try {
                if (row->hoverUpdate) row->hoverUpdate.Stop();
                if (row->expand && row->expand.ExpandCollapseState() == X::Automation::ExpandCollapseState::Expanded)
                    expanded.push_back(row->expand);
            } catch (...) {
                Wh_Log(L"Could not prepare the Win+X submenu to close");
            }
        }
    }
    // Closing can synchronously raise Closed on the parent. Use the references
    // captured above once XAML can dispatch events.
    for (auto const& provider : expanded) {
        try { provider.Collapse(); }
        catch (...) { Wh_Log(L"Could not close the Win+X submenu"); }
    }
    // XAML can hide the submenu HWND and report Collapsed while its Popup is
    // still open. Close that popup before restoring the original menu rows.
    ClosePopupWindows(popups);
}

void RemoveRowVisual(RowInteraction& row) {
    if (row.arrowLayer && row.layout) {
        uint32_t index{};
        auto children = row.layout.Children();
        if (children.IndexOf(row.arrowLayer, index)) children.RemoveAt(index);
    }
}

void Restore() noexcept {
    auto old = std::move(session);
    if (!old) return;
    CloseSubmenus(*old);
    ClearCommandCursor(*old);
    for (auto const& row : old->rows) {
        try { RemoveRowVisual(*row); } catch (...) {}
    }
    try { if (old->keyLaunch) old->keyLaunch.Stop(); }
    catch (...) { Wh_Log(L"Could not cancel the pending Win+X keyboard command"); }
    try {
        if (old->menuChanged) old->menu.Items().ReplaceAll(old->original);
    } catch (...) {
        Wh_Log(L"Could not restore the original Win+X menu");
    }
    // Keep tracking these exact items while XAML settles the closed menu.
    QueueSubmenuCleanup(std::move(old->submenus));
}

C::MenuFlyoutItem CreateLeaf(MenuSession& pending, Destination const& destination,
                             std::wstring caption = {}, C::IconElement icon = nullptr) {
    if (caption.empty()) caption = Caption(destination);
    if (caption.empty()) return nullptr;
    C::MenuFlyoutItem leaf;
    leaf.Text(caption);
    if (icon) leaf.Icon(icon);
    auto owner = &pending;
    pending.clicks.push_back(leaf.Click(winrt::auto_revoke, [owner, destination](auto const&, auto const&) {
        if (unloading || session.get() != owner) return;
        try { RunDestination(*owner, destination, ShiftRequested(*owner)); } catch (...) { Wh_Log(L"Win+X command failed"); }
    }));
    if (pending.commandCursor) {
        const auto enterOrMove = [owner](auto const& sender, I::PointerRoutedEventArgs const& args) {
            if (unloading || session.get() != owner) return;
            try {
                if (args.Pointer().PointerDeviceType() == PointerType::Mouse)
                    UpdateCommandCursor(*owner, sender.template as<X::UIElement>(), true);
            } catch (...) {
                Wh_Log(L"Could not update the Win+X command cursor");
            }
        };
        pending.cursorEvents.push_back({
            leaf.PointerEntered(winrt::auto_revoke, enterOrMove),
            leaf.PointerMoved(winrt::auto_revoke, enterOrMove),
            leaf.PointerExited(winrt::auto_revoke, [owner](auto const& sender, auto const&) {
                if (unloading || session.get() != owner) return;
                UpdateCommandCursor(*owner, sender.template try_as<X::UIElement>(), false);
            }),
        });
    }
    return leaf;
}

void AddInteraction(MenuSession& pending, C::MenuFlyoutSubItem const& split,
                    Destination const& destination, HoverMode mode) {
    auto row = std::make_unique<RowInteraction>();
    row->owner = &pending;
    row->split = split;
    row->destination = destination;
    row->mode = mode;
    pending.rows.push_back(std::move(row));
}

std::optional<StockMenu> ReadStockMenu(C::MenuFlyout const& menu) {
    const auto items = menu.Items();
    if (items.Size() < 10) return std::nullopt;

    StockMenu stock;
    const auto powerTitle = Normalize(Twinui(L"10930"));
    if (powerTitle.empty()) return std::nullopt;
    for (auto const& item : items) {
        stock.rows.push_back(item);
        if (auto sub = item.try_as<C::MenuFlyoutSubItem>(); sub && Normalize(sub.Text()) == powerTitle)
            stock.power = sub;
    }
    if (!stock.power || !StockAction(stock, L"10921") || !StockAction(stock, L"10923") ||
        !StockAction(stock, L"10925")) return std::nullopt;
    return stock;
}

struct RenderedRow {
    C::MenuFlyoutItemBase element{nullptr};
    Destination destination;
    DisplayName name;
    bool separator{};
    bool power{};
    bool opener{};
    std::vector<RenderedRow> children;
    CatalogItem const* keySource{};
};

struct MenuBuilder {
    MenuSession& pending;
    Settings const& settings;
    StockMenu const& stock;
    AvailabilitySnapshot const& availability;
    bool recognizedPowerMenu;
    bool dark;
    bool swapTerminals;

    void PopulatePower(RenderedRow& row, Layout::Node const& node) const {
        if (!recognizedPowerMenu) {
            row.element = stock.power;
            return;
        }
        const auto add = [&](Destination const& action) {
            if (auto leaf = CreateLeaf(pending, action, {}, RowIcon(nullptr, action.item->glyph, dark)))
                row.children.push_back({leaf, action});
        };
        for (int child : node.children) {
            const auto& item = catalog[child];
            if (std::wstring_view(item.action).starts_with(L"power:")) continue;
            const bool primary = settings.primaryPowerAction == item.action;
            if (!settings.enabled[child] && !primary) continue;
            auto action = Resolve(item, stock, availability, settings.hideAdminCommands);
            if (!action) continue;
            if (primary) row.destination = *action;
            else add(*action);
        }
        for (auto const& command : stock.powerActions) {
            const auto& native = command.destination;
            if (!native.original.IsEnabled()) continue;
            const auto placement = PlacePowerAction(command.withUpdate,
                settings.primaryPowerAction == native.item->action, settings.enabled[native.item - catalog]);
            if (placement == PowerPlacement::Main) row.destination = native;
            if (placement == PowerPlacement::Submenu) add(native);
        }
        row.opener = !row.destination.item;
    }

    int ActionIndex(int index) const {
        if (!swapTerminals) return index;
        const std::wstring_view action = catalog[index].action;
        if (action != L"native:10960" && action != L"native:10961") return index;
        const auto other = action == L"native:10960" ? L"native:10961" : L"native:10960";
        const auto match = std::ranges::find(catalog, std::wstring_view(other), &CatalogItem::action);
        return match == std::end(catalog) ? index : static_cast<int>(match - catalog);
    }

    RenderedRow Build(int index, bool inherited) const {
        const auto& node = settings.layout->nodes[index];
        const auto custom = index >= static_cast<int>(std::size(catalog)) ?
            settings.additional[index - std::size(catalog)] : nullptr;
        const bool enabled = Layout::ActionEnabled(node, inherited, custom || settings.enabled[index]);
        RenderedRow row;
        row.power = !custom && std::wstring_view(catalog[index].action) == L"power:menu";
        const int action = custom ? index : ActionIndex(index);
        const auto* item = custom ? nullptr : &catalog[action];
        row.keySource = item;
        if (row.power) {
            if (!enabled) return {};
            PopulatePower(row, node);
            if (row.element) return row;
        } else {
            if (custom) {
                if (enabled) row.destination.custom = custom;
                row.name = ParseDisplayName(custom->name, IsQuickKey);
                if (row.name.text.empty()) {
                    const std::lock_guard guard(custom->lock);
                    row.name.text = custom->caption;
                }
            } else {
                if (enabled) {
                    if (auto dest = Resolve(*item, stock, availability, settings.hideAdminCommands))
                        row.destination = *dest;
                }
                row.name = ParseDisplayName(settings.layout->nodes[action].name, IsQuickKey);
            }
            for (int child : node.children) {
                auto result = Build(child, enabled);
                if (!result.element) continue;
                result.separator = Layout::NeedsSeparator(row.children.empty() ? -1 : node.group,
                                                          settings.layout->nodes[child]);
                row.children.push_back(std::move(result));
            }
        }
        if (!row.destination.HasAction() && row.children.empty()) return {};
        if (custom && row.name.text.empty()) return {};
        if (row.name.text.empty()) {
            row.name.text = row.opener ? MenuCaption(stock.power.Text()) :
                Caption(row.destination.item ? row.destination : Destination{item});
        }
        if (row.name.text.empty()) return {};
        const auto glyph = row.destination.item ? row.destination.item->glyph : (item ? item->glyph : 0);
        auto icon = RowIcon(settings.icons[action], glyph, dark);
        if (row.children.empty()) {
            row.element = CreateLeaf(pending, row.destination, row.name.text, icon);
            return row;
        }
        C::MenuFlyoutSubItem split;
        split.Text(row.name.text);
        if (icon) split.Icon(icon);
        for (auto const& child : row.children) {
            if (child.separator) split.Items().Append(C::MenuFlyoutSeparator());
            split.Items().Append(child.element);
        }
        AddInteraction(pending, split, row.destination, settings.mode);
        row.element = split;
        return row;
    }

    void Register(RenderedRow const& row, C::MenuFlyoutSubItem const& parent) const {
        if (parent) pending.submenus.items.push_back(row.element);
        AddMenuKeyRow(pending, row.element, row.destination, parent, stock,
                      !row.power || row.opener, row.opener, row.name.mnemonic, row.keySource);
        if (!row.children.empty()) {
            const auto split = row.element.as<C::MenuFlyoutSubItem>();
            for (auto const& child : row.children) Register(child, split);
        }
    }
};

void TryPatchMenu(C::MenuFlyout const& menu) {
    auto nativeMenu = ReadStockMenu(menu);
    if (!nativeMenu) return;
    const bool recognizedPowerMenu = ReadStockPowerActions(*nativeMenu);
    const auto& stock = *nativeMenu;
    const auto items = menu.Items();
    const auto snapshot = ReadSettings();

    RefreshAvailability();
    const auto availability = ReadAvailability();

    auto pending = std::make_unique<MenuSession>();
    pending->menu = menu;
    pending->original = stock.rows;
    pending->quickKeys = snapshot.quickKeys;
    pending->shiftAsAdmin = snapshot.shiftAsAdmin;
    if (snapshot.showHandCursor) pending->commandCursor = LoadCursorW(nullptr, IDC_HAND);

    const auto adminTerminal = ResolveAdminTerminal(
        snapshot.terminalAsAdmin, snapshot.shiftAsAdmin, [&](const CatalogItem& item) {
            return Resolve(item, stock, availability, snapshot.hideAdminCommands);
        });
    if (snapshot.shiftAsAdmin && adminTerminal) pending->adminTerminal = adminTerminal->original;
    const bool swapTerminals = snapshot.terminalAsAdmin && adminTerminal.has_value();
    const MenuBuilder builder{*pending, snapshot, stock, availability, recognizedPowerMenu,
                              DarkMenu(menu), swapTerminals};
    std::vector<C::MenuFlyoutItemBase> visible;
    int previousGroup = -1;
    for (int index : snapshot.layout->roots) {
        const auto& node = snapshot.layout->nodes[index];
        auto row = builder.Build(index, node.group == static_cast<int>(snapshot.enabledSections.size()) ||
                                       snapshot.enabledSections[node.group]);
        if (!row.element) continue;
        builder.Register(row, nullptr);
        if (Layout::NeedsSeparator(previousGroup, node)) visible.push_back(C::MenuFlyoutSeparator());
        visible.push_back(row.element);
        previousGroup = node.group;
    }
    if (visible.empty()) return;

    pending->opened = menu.Opened(winrt::auto_revoke, [owner = pending.get()](auto const&, auto const&) {
        if (unloading || session.get() != owner) return;
        try {
            for (auto const& row : owner->rows) {
                // Nested templates do not exist until their parent opens.
                if (std::ranges::find(owner->submenus.items, row->split) != owner->submenus.items.end()) continue;
                RememberSubmenuRoot(owner->submenus, row->split.XamlRoot());
                if (!AttachPointerEvents(*row)) {
                    Wh_Log(L"Incompatible Win+X submenu template; restoring the Windows menu");
                    Restore();
                    return;
                }
            }
            for (auto const& item : owner->keyRows) {
                if (!item.parent) {
                    BindMenuKeyPresenter(*owner, item.element);
                    ApplyQuickKeyMark(item);
                }
            }
            LeaveNativeAccessKeyMode();
        } catch (...) {
            Wh_Log(L"Could not initialize Win+X submenu interactions; restoring the Windows menu");
            Restore();
        }
    });
    pending->closingEvent = menu.Closing(winrt::auto_revoke, [owner = pending.get()](auto const&, auto const&) {
        if (session.get() == owner && !owner->closing) CloseSubmenus(*owner);
    });
    pending->closed = menu.Closed(winrt::auto_revoke, [owner = pending.get()](auto const&, auto const&) {
        if (session.get() == owner) Restore();
    });
    session = std::move(pending);
    session->menuChanged = true;
    items.ReplaceAll(visible);
}

winrt::weak_ref<C::MenuFlyout> observedMenu;
[[clang::no_destroy]] P::FlyoutBase::Opening_revoker openingHandler;

template<typename Interface>
C::MenuFlyout Inspect(void* abi) noexcept {
    if (unloading || GetCurrentThreadId() != trayThread) return nullptr;
    C::MenuFlyout menu{nullptr};
    try {
        Interface flyout{nullptr};
        winrt::copy_from_abi(flyout, abi);
        menu = flyout.template try_as<C::MenuFlyout>();
        if (!menu || menu == observedMenu.get() || (session && menu == session->menu) ||
            menu.IsOpen() || !ReadStockMenu(menu)) return menu;

        // A new Win+X flyout can be shown before the old one has raised Closed.
        // Observe the new flyout's Opening independently of the closing session.
        auto weak = winrt::make_weak(menu);
        openingHandler = menu.Opening(winrt::auto_revoke, [weak](auto const&, auto const&) {
            if (unloading) return;
            C::MenuFlyout menu{nullptr};
            try {
                menu = weak.get();
                if (!menu) return;
                if (session && session->closing) Restore();
                if (!session) TryPatchMenu(menu);
            } catch (...) {
                if (menu && session && session->menu == menu) Restore();
                Wh_Log(L"Could not customize the Quick Link menu");
            }
        });
        observedMenu = std::move(weak);
    } catch (...) {
        Wh_Log(L"Could not observe the Quick Link menu");
    }
    return menu;
}

HRESULT WINAPI HookShowAt(void* self, void* target) {
    const auto menu = Inspect<P::IFlyoutBase>(self);
    const auto result = originalShowAt(self, target);
    if (FAILED(result) && menu && session && session->menu == menu) Restore();
    return result;
}

HRESULT WINAPI HookShowAtOptions(void* self, void* target, void* options) {
    const auto menu = Inspect<P::IFlyoutBase5>(self);
    const auto result = originalShowAtOptions(self, target, options);
    if (FAILED(result) && menu && session && session->menu == menu) Restore();
    return result;
}

enum class TaskbarSetup : LRESULT { Unanswered, Failed, Ready, WaitForXaml };

TaskbarSetup InstallHooks() {
    void* show;
    void* showOptions;
    try {
        C::MenuFlyout sample;
        const auto base = sample.as<P::IFlyoutBase>();
        const auto options = sample.as<P::IFlyoutBase5>();
        // The slots are the two ShowAt signatures in the Windows Runtime interfaces.
        show = (*reinterpret_cast<void***>(winrt::get_abi(base)))[14];
        showOptions = (*reinterpret_cast<void***>(winrt::get_abi(options)))[12];
    } catch (winrt::hresult_error const& error) {
        if (error.code() == RPC_E_WRONG_THREAD || error.code() == CO_E_NOTINITIALIZED)
            return TaskbarSetup::WaitForXaml;
        throw;
    }

    if (show == showOptions) {
        Wh_Log(L"Quick Link Menu hook targets unexpectedly share the same address");
        return TaskbarSetup::Failed;
    }
    if (!WindhawkUtils::SetFunctionHook(reinterpret_cast<ShowAt>(show), HookShowAt, &originalShowAt)) {
        Wh_Log(L"Could not register the Quick Link Menu ShowAt hook");
        return TaskbarSetup::Failed;
    }
    const bool optionsHook = WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ShowAtOptions>(showOptions), HookShowAtOptions, &originalShowAtOptions);
    if (optionsHook && Wh_ApplyHookOperations()) {
        pendingSubmenuCleanups.emplace();
        return TaskbarSetup::Ready;
    }

    Wh_Log(L"Quick Link Menu hook setup failed during %ls",
           optionsHook ? L"hook application" : L"ShowAt with options registration");
    const bool removedOptions = !optionsHook || Wh_RemoveFunctionHook(showOptions);
    const bool removedShow = Wh_RemoveFunctionHook(show);
    const bool appliedRemoval = Wh_ApplyHookOperations();
    if (!removedOptions || !removedShow || !appliedRemoval) Wh_Log(L"Could not roll back the Quick Link Menu hooks");
    return TaskbarSetup::Failed;
}

LRESULT CALLBACK TraySubclass(HWND window, UINT message, WPARAM action, LPARAM data, DWORD_PTR) {
    if (message == setupMessage) {
        if (action == updateStartButton) {
            if (!unloading && StartButton::resolved) StartButton::Configure(window, ReadStartOptions());
            return 0;
        }
        if (action == sweepClosedSubmenus) {
            ClosePendingSubmenuPopups();
            return 0;
        }
        if (action == resetNativeAccessKeys) {
            try {
                if (MenuInputActive(session.get())) I::AccessKeyManager::ExitDisplayMode();
            } catch (...) { Wh_Log(L"Could not leave native Win+X access-key mode"); }
            return 0;
        }
        if (action) {
            try {
                return static_cast<LRESULT>(unloading ? TaskbarSetup::Failed : InstallHooks());
            } catch (winrt::hresult_error const& error) {
                Wh_Log(L"Quick Link Menu XAML hook setup failed (HRESULT 0x%08lX)",
                       static_cast<unsigned long>(error.code().value));
            } catch (...) {
                Wh_Log(L"Quick Link Menu hook setup failed with an unexpected exception");
            }
            return static_cast<LRESULT>(TaskbarSetup::Failed);
        }

        try {
            StartButton::Configure(window, {});
            openingHandler.revoke();
            observedMenu = {};
            if (session) {
                auto menu = session->menu;
                menu.Hide();
            }
        } catch (...) {
            Wh_Log(L"Quick Link Menu taskbar cleanup failed");
        }
        Restore();
        ClosePendingSubmenuPopups(false);
        pendingSubmenuCleanups.reset();
        // Detach here. A nested UIA call may stop pumping after this message.
        if (unloading) WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TraySubclass);
        return 0;
    }
    if (window == trayWindow) {
        if (message == WM_CANCELMODE && StartButton::options.leftClick)
            StartButton::CancelGestures();
        if (message == WM_TIMER && action == StartButton::Timer() && StartButton::options.Active()) {
            StartButton::Refresh();
            return 0;
        }
        if (message == WM_TIMER && action == SubmenuCleanupTimerId()) {
            ClosePendingSubmenuPopups();
            return 0;
        }
        if (message == WM_NCDESTROY) {
            StartButton::Configure(window, {});
            KillTimer(window, SubmenuCleanupTimerId());
            pendingSubmenuCleanups.reset();
        }
    }
    return DefSubclassProc(window, message, action, data);
}

bool FinishTaskbarStartup() noexcept {
    const HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    const DWORD thread = window ? GetWindowThreadProcessId(window, &pid) : 0;
    if (!thread) {
        subclassRetryWindow = nullptr;
        return false;
    }
    // A separate Explorer window process has no Win+X menu to customize.
    if (pid != GetCurrentProcessId() || unloading) return true;
    if (!GetModuleHandleW(L"Windows.UI.Xaml.dll")) return false;

    subclassPresent = WindhawkUtils::SetWindowSubclassFromAnyThread(window, TraySubclass, 0);
    if (!subclassPresent) {
        if (FindWindowW(L"Shell_TrayWnd", nullptr) != window) {
            subclassRetryWindow = nullptr;
            return false;
        }
        // A stable taskbar window gets one retry after a subclass failure.
        if (std::exchange(subclassRetryWindow, window) != window) return false;
        Wh_Log(L"Could not attach Quick Link Menu to the taskbar after retrying");
        return true;
    }
    subclassRetryWindow = nullptr;

    const auto result = static_cast<TaskbarSetup>(SendMessageW(window, setupMessage, 1, 0));
    if (result == TaskbarSetup::Ready) {
        trayWindow = window;
        trayThread = thread;
        if (ReadStartOptions().Active()) {
            StartButton::resolved = StartButton::host.Resolve();
            if (StartButton::resolved) SendMessageW(window, setupMessage, updateStartButton, 0);
            else Wh_Log(L"Start button features unavailable on this taskbar");
        }
        RefreshAvailability();
        WarmAdditionalTitles();
        if (!moduleWorkQueue.Submit(WarmSystemCaptions)) Wh_Log(L"Could not schedule Quick Link menu caption resolution");
        return true;
    }
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TraySubclass);
    subclassPresent = false;
    if (result == TaskbarSetup::WaitForXaml) return false;
    if (result != TaskbarSetup::Failed) {
        if (FindWindowW(L"Shell_TrayWnd", nullptr) != window) return false;
        Wh_Log(L"Quick Link Menu setup message returned an unexpected result (%lld)", static_cast<long long>(result));
    }
    return true;
}

void ArmTaskbarTimer(PTP_TIMER timer, DWORD interval) {
    LARGE_INTEGER delay;
    delay.QuadPart = -static_cast<LONGLONG>(interval) * 10'000;
    FILETIME due{delay.LowPart, static_cast<DWORD>(delay.HighPart)};
    SetThreadpoolTimer(timer, &due, interval, 50);
}

void CALLBACK WaitForTaskbar(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER timer) noexcept {
    if (!TryAcquireSRWLockExclusive(&taskbarStartupLock)) return;
    if (!unloading && IsThreadpoolTimerSet(timer)) {
        if (FinishTaskbarStartup()) {
            SetThreadpoolTimer(timer, nullptr, 0, 0);
        } else if (taskbarFastRetryDeadline && GetTickCount64() >= taskbarFastRetryDeadline) {
            taskbarFastRetryDeadline = 0;
            Wh_Log(L"Quick Link menu initialization is still pending; retrying every two seconds");
            ArmTaskbarTimer(timer, taskbarSlowRetryInterval);
        }
    }
    ReleaseSRWLockExclusive(&taskbarStartupLock);
}

}  // namespace

BOOL Wh_ModInit() {
    const HWND window = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    if (window && GetWindowThreadProcessId(window, &pid) && pid != GetCurrentProcessId()) return FALSE;
    setupMessage = RegisterWindowMessageW(L"Windhawk.QuickLinkMenu.Setup");
    if (!setupMessage) return FALSE;
    // Windhawk can reinitialize the same mapped image after a retained
    // geometry source. Do not reuse its previous shell or symbol bindings.
    unloading = false;
    trayWindow = nullptr;
    trayThread = 0;
    subclassPresent = false;
    subclassRetryWindow = nullptr;
    StartButton::resolved = false;
    StartButton::host = {};
    LoadSettings();
    return moduleWorkQueue.Start();
}

void Wh_ModAfterInit() {
    if (FinishTaskbarStartup()) return;

    // At sign-in Windhawk can initialize this mod before Explorer creates the taskbar.
    taskbarStartupTimer = CreateThreadpoolTimer(WaitForTaskbar, nullptr, nullptr);
    if (!taskbarStartupTimer) {
        Wh_Log(L"Could not schedule Quick Link menu initialization");
        return;
    }
    taskbarFastRetryDeadline = GetTickCount64() + taskbarFastRetryDuration;
    ArmTaskbarTimer(taskbarStartupTimer, taskbarRetryInterval);
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    LoadSettings();
    if (ReadStartOptions().Active() && !StartButton::resolved) {
        // Resolve the optional taskbar symbols during startup, off the UI thread.
        *reload = TRUE;
        return TRUE;
    }
    if (trayThread && trayWindow && StartButton::resolved)
        SendMessageW(trayWindow, setupMessage, updateStartButton, 0);
    WarmAdditionalTitles();
    RefreshAvailability(true);
    return TRUE;
}

void Wh_ModBeforeUninit() {
    unloading = true;
    if (taskbarStartupTimer) {
        AcquireSRWLockExclusive(&taskbarStartupLock);
        SetThreadpoolTimer(taskbarStartupTimer, nullptr, 0, 0);
        ReleaseSRWLockExclusive(&taskbarStartupLock);
        WaitForThreadpoolTimerCallbacks(taskbarStartupTimer, TRUE);
        CloseThreadpoolTimer(taskbarStartupTimer);
        taskbarStartupTimer = nullptr;
    }
    if (subclassPresent && IsWindow(trayWindow)) {
        SendMessageW(trayWindow, setupMessage, 0, 0);
        StartButton::WaitForMouse(trayThread);
    }
}

void Wh_ModUninit() {
    // Retry a failed UI-thread removal before allowing Windhawk to unmap us.
    StartButton::RemoveInputHook();
    if (StartButton::inputHook || StartButton::mouseCalls) {
        HMODULE module{};
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                           reinterpret_cast<LPCWSTR>(&StartButton::inputHook), &module);
    }
    moduleWorkQueue.Stop();
}
