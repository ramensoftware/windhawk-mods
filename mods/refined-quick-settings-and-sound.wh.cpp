// ==WindhawkMod==
// @id refined-quick-settings-and-sound
// @name Refined Quick Settings, Sound & Separate Tray Icons
// @description Customize Quick Settings and the volume mixer. Open Sound, Bluetooth and networks from separate, reorderable tray icons.
// @description:ru-RU Открывайте «Звук», Bluetooth и список сетей отдельными кнопками в трее. Меняйте их порядок, вид быстрых настроек и микшера громкости.
// @description:es-ES Personaliza la configuración rápida y el mezclador de volumen. Abre Sonido, Bluetooth y las redes desde iconos independientes que puedes reordenar.
// @description:de-DE Passe Schnelleinstellungen und Lautstärkemixer an. Öffne Sound, Bluetooth und Netzwerke über separate, frei anordenbare Symbole im Infobereich.
// @description:pt-BR Personalize as configurações rápidas e o mixer de volume. Abra Som, Bluetooth e redes pelos ícones separados que você pode reorganizar na bandeja do sistema.
// @description:zh-CN 自定义快速设置和音量混合器。通过独立的系统托盘图标打开声音、蓝牙和网络列表，拖动图标即可调整顺序。
// @version 1.0.0
// @author HeyOkay
// @github https://github.com/HeyOkay
// @homepage https://github.com/HeyOkay/Refined-Quick-Settings-and-Sound
// @include explorer.exe
// @include ShellHost.exe
// @architecture x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lcomctl32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -liphlpapi -lshlwapi -lshell32 -lpowrprof -luuid
// @license GPL-3.0-only
// ==/WindhawkMod==
// Build: 196
// Modified by Constantine Travkin on 2026-11-14.
// Updated by HeyOkay on 2026-12-03.
// Based on HeyOkay's v0.1.154 (source blob 7229ac098ad0e8732905b831259d2aa99984bb31).
// Upstream: https://github.com/HeyOkay/Refined-Quick-Settings-and-Sound
// ==WindhawkModReadme==
/*
# Refined Quick Settings, Sound & Separate Tray Icons

![Quick Settings, the Sound mixer and drag-and-drop tray icons](https://raw.githubusercontent.com/HeyOkay/Refined-Quick-Settings-and-Sound/main/docs/assets/preview-1.0.0-hq.webp)

Choose how Quick Settings and the volume mixer look in Windows 11.
Open Sound, Bluetooth devices or available networks with one click,
then drag the tray icons into the order you want.

The mod uses the native Windows panels and taskbar,
keeps your theme and Acrylic effects,
and restores the original layout when disabled.

## Features

**Quick Settings**

- Choose up to four **Additional shortcuts** to the right of **Settings**. Empty slots and duplicates are skipped. **Display settings** appears here automatically when the brightness row has no Display button.
- **Display brightness** uses the Windows slider in the default **Auto** mode and falls back to DDC/CI on compatible monitors with DDC/CI enabled. **Disable** hides the brightness row.
- The mod places Night light and Display settings beside the brightness slider. If the native slider cannot be moved, Windows keeps its original row. Night light uses the native quick action when available and opens Night light settings otherwise.
- On devices with a battery, the battery button moves into the **Settings** row.
- In HDR mode on an external monitor, the added brightness slider adjusts Windows SDR-content brightness (80–480 nits). It does not change HDR peak brightness. The native built-in-display slider remains preferred when available.
- **Hide the media widget** is on by default. Turn it off to show the playback card above Quick Settings. Playback continues either way.
- **Rows of tiles** lets you choose 1–4 rows per page. The default is three. Windows keeps its own row count on unsupported layouts.
- **Tile shape** defaults to **Pills**, with rounded outer edges. Choose **Standard** for the Windows shape.

**Sound**

- The "Sound output" page is now simply "Sound".
- Change the output and input devices and the spatial sound provider from
  dropdown lists.
- The app volume mixer starts collapsed the first time you open Sound on each ShellHost UI thread. It remembers its state on subsequent openings.
- **Microphone volume** defaults to **Auto**. A slider appears above system volume when the selected microphone has an adjustable level. The button on the left mutes and unmutes the microphone without changing its level.
- **Microphone settings shortcut** shows the volume percentage by default. **Device settings** replaces it with a button for the selected microphone's Windows settings.
- **Sound settings shortcut** puts the Windows Sound settings button beside system volume by default. **None (Percentage)** shows the volume percentage. **Device settings** opens the selected output device's settings. Both modes move the Sound settings button to the header.
- Turn off **Spatial sound** to hide the mode selector.
- **Sound field shape** defaults to **Pills** for the closed output, input and spatial sound selectors. The menus keep their Windows shape.
- Volume sliders show the new value when dragged or scrolled. The default wheel step is 2 percentage points.
- Slider value tooltips use compact native controls with Windows themes and animations.
- Press a volume number to set that slider to 100. The app icon mutes or restores the app.
- **Hide from the volume mixer** takes app names or executable names, one per row. The list is empty by default. Hidden apps keep playing audio.

**Taskbar**

- **Separate tray buttons** is on by default. Click a button to open Sound, Bluetooth devices, available networks or Quick Settings. Click it again to close the panel. On devices with a battery, its button opens power settings. Drag to reorder the buttons, release to save or press Esc to cancel. Turn this option off to restore the combined Windows button.
- **Quick access to Sound** opens Sound with a click on the taskbar volume icon.
- **Middle-click to mute** is on by default. Middle-click the volume icon to mute or restore sound at the same level.
- **More sound settings** in the volume icon menu opens the classic Sound Control Panel.
- Device Manager is available in the network and battery icon menus.
- **Alternative icons** lets you choose icons for each location. Ethernet uses its Windows icon by default. The other alternative icons are enabled.

**Compatibility.** Keep [Separate System Tray Icons](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/separate-system-tray-icons.wh.cpp) disabled while using Refined’s separate buttons. Both replace the same Windows tray group. Refined uses the Windows button template, supports dragging buttons directly on the taskbar and keeps the active button in sync with Quick Settings and the redesigned Sound page.

If HaloBattery is running, Refined recognizes its rings to coordinate tooltips and dismiss the current panel when you click a ring. HaloBattery is optional.

The interface is available in English, Russian, Spanish, German, Brazilian Portuguese and Simplified Chinese.

## Screenshots

![Quick Settings](https://raw.githubusercontent.com/HeyOkay/Refined-Quick-Settings-and-Sound/04d3fa2d26a3f84c39216328afc8a73ec8d46dc0/docs/assets/quick-settings.png)

![Sound](https://raw.githubusercontent.com/HeyOkay/Refined-Quick-Settings-and-Sound/04d3fa2d26a3f84c39216328afc8a73ec8d46dc0/docs/assets/sound.png)

## Platforms

Requires Windows 11 24H2 or later (x64 or ARM64). ARM64 has not been tested; **Rows of tiles** keeps Windows' native row count there.

Instant slider-value tooltips use the native pointer-handler vtable and do not require Windows.UI.Xaml.dll symbols. If the required native handlers are unavailable, Windows' normal hover delay is retained.

## Usage

Open Quick Settings with Win+A and Sound with Win+Ctrl+V. When **Quick access to Sound** is enabled, the taskbar volume icon opens Sound as well. Adjust the mod's options on its **Settings** tab in Windhawk.

Disable other mods or styles that change the same controls. If the panels do not update after enabling the mod, close and reopen them. If needed, restart ShellHost and check the Windhawk log.

## Licenses

Contributions by [CTravkin](https://github.com/CTravkin).

[GPL-3.0-only](https://github.com/HeyOkay/Refined-Quick-Settings-and-Sound/blob/main/LICENSE). The UI-thread dispatch technique follows
[m417z's Notification Center Styler](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-11-notification-center-styler.wh.cpp)
(GPL-3.0). ControlCenter.dll discovery uses the COM produce-interface pattern
documented by [Per-monitor brightness](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/per-monitor-brightness.wh.cpp).
The hidden-applications parser is adapted from the local
Sound Output Direct and Taller mod (GPL-3.0-only).
The sliders-horizontal and ethernet-port icons are from
[Lucide](https://lucide.dev/) (ISC); the license notice is included below
in this source file.

## Links

- [Refined Quick Settings, Sound & Separate Tray Icons on GitHub](https://github.com/HeyOkay/Refined-Quick-Settings-and-Sound)
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- taskbar:
  - separateButtons: true
    $name: Separate tray buttons
    $name:ru-RU: Раздельные кнопки в трее
    $name:es-ES: Botones separados en la bandeja del sistema
    $name:de-DE: Separate Schaltflächen im Infobereich
    $name:pt-BR: Botões separados na bandeja do sistema
    $name:zh-CN: 分离系统托盘按钮
    $description: "Sound, Bluetooth, network, battery (when available) and Quick Settings"
    $description:ru-RU: "Звук, Bluetooth, сеть, батарея (при наличии) и быстрые настройки"
    $description:es-ES: "Sonido, Bluetooth, red, batería (si está disponible) y configuración rápida"
    $description:de-DE: "Sound, Bluetooth, Netzwerk, Akku (falls vorhanden) und Schnelleinstellungen"
    $description:pt-BR: "Som, Bluetooth, rede, bateria (quando disponível) e configurações rápidas"
    $description:zh-CN: "声音、蓝牙、网络、电池（如果有）和快速设置"
  - openSoundFromVolumeIcon: true
    $name: "Quick access to Sound"
    $name:ru-RU: "Быстрый доступ к настройкам звука"
    $name:es-ES: "Acceso rápido al sonido"
    $name:de-DE: "Schnellzugriff auf Sound"
    $name:pt-BR: "Acesso rápido ao som"
    $name:zh-CN: "快速访问声音设置"
    $description: "Opens the Sound panel from the taskbar volume icon"
    $description:ru-RU: "Панель «Звук» открывается по нажатию на значок громкости"
    $description:es-ES: "Abre el panel Sonido desde el icono de volumen de la barra de tareas"
    $description:de-DE: "Öffnet das Soundfenster über das Lautstärkesymbol in der Taskleiste"
    $description:pt-BR: "Abre o painel Som pelo ícone de volume da barra de tarefas"
    $description:zh-CN: "单击任务栏上的音量图标可直接打开“声音”面板"
  - middleClickMute: true
    $name: "Middle-click to mute"
    $name:ru-RU: "Выключение звука средним кликом"
    $name:es-ES: "Silenciar con el botón central"
    $name:de-DE: "Ton per Mittelklick stummschalten"
    $name:pt-BR: "Silenciar com o botão do meio"
    $name:zh-CN: "单击鼠标中键静音"
    $description: "Middle-click the taskbar volume icon to mute or unmute"
    $description:ru-RU: "Клик средней кнопкой мыши по значку громкости на панели задач выключает или включает звук"
    $description:es-ES: "El botón central sobre el icono de volumen de la barra de tareas silencia o reactiva el sonido"
    $description:de-DE: "Ein Mittelklick auf das Lautstärkesymbol in der Taskleiste schaltet den Ton aus oder wieder ein"
    $description:pt-BR: "O botão do meio no ícone de volume da barra de tarefas ativa ou desativa o som"
    $description:zh-CN: "在任务栏的音量图标上单击鼠标中键可静音或取消静音"
  $name: Taskbar
  $name:ru-RU: Панель задач
  $name:es-ES: Barra de tareas
  $name:de-DE: Taskleiste
  $name:pt-BR: Barra de tarefas
  $name:zh-CN: 任务栏
- sound:
  - volumeWheelStep: 2
    $name: Volume step
    $name:ru-RU: Шаг громкости
    $name:es-ES: Paso del volumen
    $name:de-DE: Lautstärkeschritt
    $name:pt-BR: Passo do volume
    $name:zh-CN: 音量步长
    $description: Volume change per mouse wheel notch, from 1 to 100 percentage points
    $description:ru-RU: Изменение громкости за деление прокрутки колеса, от 1 до 100 процентных пунктов
    $description:es-ES: Cambio de volumen por cada paso de la rueda del ratón, de 1 a 100 puntos porcentuales
    $description:de-DE: Lautstärkeänderung pro Mausradraste, von 1 bis 100 Prozentpunkten
    $description:pt-BR: Variação do volume por passo da roda do mouse, de 1 a 100 pontos percentuais
    $description:zh-CN: 鼠标滚轮每滚动一格时的音量变化，范围为 1 到 100 个百分点
  - microphoneVolumeMode: auto
    $name: Microphone volume
    $name:ru-RU: Громкость микрофона
    $name:es-ES: Volumen del micrófono
    $name:de-DE: Mikrofonlautstärke
    $name:pt-BR: Volume do microfone
    $name:zh-CN: 麦克风音量
    $description: Shows a slider for the selected microphone above the system volume
    $description:ru-RU: Показывает ползунок громкости выбранного микрофона над общей громкостью
    $description:es-ES: Muestra un control para el micrófono seleccionado encima del volumen del sistema
    $description:de-DE: Zeigt über der Systemlautstärke einen Regler für das ausgewählte Mikrofon an
    $description:pt-BR: Mostra um controle para o microfone selecionado acima do volume do sistema
    $description:zh-CN: 在系统音量上方显示所选麦克风的音量滑块
    $options:
    - auto: Auto
    - disabled: Off
    $options:ru-RU:
    - auto: Авто
    - disabled: Выключено
    $options:es-ES:
    - auto: Automático
    - disabled: Desactivado
    $options:de-DE:
    - auto: Automatisch
    - disabled: Aus
    $options:pt-BR:
    - auto: Automático
    - disabled: Desativado
    $options:zh-CN:
    - auto: 自动
    - disabled: 关闭
  - microphoneVolumeRight: percentage
    $name: Microphone settings shortcut
    $name:ru-RU: Переход к настройкам микрофона
    $name:es-ES: Acceso a la configuración del micrófono
    $name:de-DE: Verknüpfung zu den Mikrofoneinstellungen
    $name:pt-BR: Atalho para as configurações do microfone
    $name:zh-CN: 麦克风设置快捷方式
    $description: Shows a button for the selected input device’s settings in place of the volume percentage
    $description:ru-RU: Отображение кнопки для перехода к настройкам выбранного устройства ввода вместо процента громкости
    $description:es-ES: Muestra un botón para abrir la configuración del dispositivo de entrada seleccionado en lugar del porcentaje de volumen
    $description:de-DE: Zeigt statt der Lautstärke in Prozent eine Schaltfläche für die Einstellungen des ausgewählten Eingabegeräts an
    $description:pt-BR: Exibe um botão para abrir as configurações do dispositivo de entrada selecionado no lugar da porcentagem do volume
    $description:zh-CN: 显示所选输入设备的设置快捷按钮，替代音量百分比
    $options:
    - percentage: None (Percentage)
    - deviceSettings: Device settings
    $options:ru-RU:
    - percentage: Нет (Проценты)
    - deviceSettings: Параметры устройства
    $options:es-ES:
    - percentage: Ninguno (Porcentaje)
    - deviceSettings: Configuración del dispositivo
    $options:de-DE:
    - percentage: Keine (Prozent)
    - deviceSettings: Geräteeinstellungen
    $options:pt-BR:
    - percentage: Nenhum (Porcentagem)
    - deviceSettings: Configurações do dispositivo
    $options:zh-CN:
    - percentage: 无（百分比）
    - deviceSettings: 设备设置
  - systemVolumeRight: soundSettings
    $name: Sound settings shortcut
    $name:ru-RU: Переход к настройкам звука
    $name:es-ES: Acceso a la configuración de sonido
    $name:de-DE: Verknüpfung zu den Soundeinstellungen
    $name:pt-BR: Atalho para as configurações de som
    $name:zh-CN: 声音设置快捷方式
    $description: Shows a shortcut to Sound settings, a shortcut to the selected output device’s settings, or the system volume percentage
    $description:ru-RU: Отображение перехода к настройкам звука, параметрам выбранного устройства вывода или процента общей громкости
    $description:es-ES: Muestra un acceso a la configuración de sonido, un acceso a la configuración del dispositivo de salida seleccionado o el porcentaje del volumen del sistema
    $description:de-DE: Zeigt eine Schaltfläche für die Soundeinstellungen, eine für die Einstellungen des ausgewählten Ausgabegeräts oder die Systemlautstärke in Prozent an
    $description:pt-BR: Exibe um atalho para as configurações de som, um atalho para as configurações do dispositivo de saída selecionado ou a porcentagem do volume do sistema
    $description:zh-CN: 显示声音设置快捷按钮、所选输出设备的设置快捷按钮或系统音量百分比
    $options:
    - soundSettings: Sound settings
    - percentage: None (Percentage)
    - deviceSettings: Device settings
    $options:ru-RU:
    - soundSettings: Параметры звука
    - percentage: Нет (Проценты)
    - deviceSettings: Параметры устройства
    $options:es-ES:
    - soundSettings: Configuración de sonido
    - percentage: Ninguno (Porcentaje)
    - deviceSettings: Configuración del dispositivo
    $options:de-DE:
    - soundSettings: Soundeinstellungen
    - percentage: Keine (Prozent)
    - deviceSettings: Geräteeinstellungen
    $options:pt-BR:
    - soundSettings: Configurações de som
    - percentage: Nenhum (Porcentagem)
    - deviceSettings: Configurações do dispositivo
    $options:zh-CN:
    - soundSettings: 声音设置
    - percentage: 无（百分比）
    - deviceSettings: 设备设置
  - spatialSoundMenu: enabled
    $name: Spatial sound
    $name:ru-RU: Пространственный звук
    $name:es-ES: Sonido espacial
    $name:de-DE: Raumklang
    $name:pt-BR: Som espacial
    $name:zh-CN: 空间音效
    $description: Menu for selecting a spatial audio mode
    $description:ru-RU: Меню выбора режима пространственного аудио
    $description:es-ES: Menú para elegir un modo de audio espacial
    $description:de-DE: Menü zur Auswahl des Raumklangmodus
    $description:pt-BR: Menu para escolher um modo de áudio espacial
    $description:zh-CN: 用于选择空间音频模式的菜单
    $options:
    - enabled: On
    - disabled: Off
    $options:ru-RU:
    - enabled: Включено
    - disabled: Выключено
    $options:es-ES:
    - enabled: Activado
    - disabled: Desactivado
    $options:de-DE:
    - enabled: Ein
    - disabled: Aus
    $options:pt-BR:
    - enabled: Ativado
    - disabled: Desativado
    $options:zh-CN:
    - enabled: 开启
    - disabled: 关闭
  - selectorShape: pills
    $name: Sound field shape
    $name:ru-RU: Форма полей устройств
    $name:es-ES: Forma de los selectores
    $name:de-DE: Form der Soundfelder
    $name:pt-BR: Forma dos seletores
    $name:zh-CN: 声音选框形状
    $description: Pills mode rounds the closed selectors for output, input and spatial sound on the Sound page
    $description:ru-RU: В режиме «Капсулы» скругляются закрытые поля выбора вывода, ввода и пространственного звука
    $description:es-ES: En el modo Cápsulas se redondean los selectores cerrados de salida, entrada y sonido espacial en el panel Sonido
    $description:de-DE: Die Kapselform rundet die geschlossenen Auswahlfelder für Ausgabe, Eingabe und Raumklang auf der Soundseite ab
    $description:pt-BR: No modo Cápsulas, os seletores fechados de saída, entrada e som espacial ficam arredondados no painel Som
    $description:zh-CN: 选择胶囊形后，声音面板中的输出、输入和空间音效选择框在关闭时呈胶囊形
    $options:
    - default: Standard
    - pills: Pills
    $options:ru-RU:
    - default: Стандартная
    - pills: Капсулы
    $options:es-ES:
    - default: Estándar
    - pills: Cápsulas
    $options:de-DE:
    - default: Standard
    - pills: Kapselform
    $options:pt-BR:
    - default: Padrão
    - pills: Cápsulas
    $options:zh-CN:
    - default: 标准
    - pills: 胶囊形
  - hiddenApplications: [""]
    $name: "Hide from the volume mixer"
    $name:ru-RU: "Скрыть в микшере громкости"
    $name:es-ES: "Ocultar en el mezclador de volumen"
    $name:de-DE: "Im Lautstärkemixer ausblenden"
    $name:pt-BR: "Ocultar no mixer de volume"
    $name:zh-CN: "在音量合成器中隐藏"
    $description: "One app per row, by name or executable, for example iCloud or iCloudHome.exe"
    $description:ru-RU: "По одному названию или имени файла на строку, например iCloud или iCloudHome.exe"
    $description:es-ES: "Una aplicación por fila, por nombre o archivo ejecutable, por ejemplo, iCloud o iCloudHome.exe"
    $description:de-DE: "Eine App pro Zeile anhand ihres Namens oder ihrer ausführbaren Datei, etwa iCloud oder iCloudHome.exe"
    $description:pt-BR: "Um aplicativo por linha, pelo nome ou executável, como iCloud ou iCloudHome.exe"
    $description:zh-CN: "每行填写一个应用名称或可执行文件名，例如 iCloud 或 iCloudHome.exe"
  $name: Sound
  $name:ru-RU: Звук
  $name:es-ES: Sonido
  $name:de-DE: Sound
  $name:pt-BR: Som
  $name:zh-CN: 声音
- quickSettings:
  - brightnessMode: auto
    $name: Display brightness
    $name:ru-RU: Яркость дисплея
    $name:es-ES: Brillo de la pantalla
    $name:de-DE: Anzeigehelligkeit
    $name:pt-BR: Brilho da tela
    $name:zh-CN: 显示亮度
    $description: In Auto mode, the slider appears when brightness can be adjusted
    $description:ru-RU: В режиме «Авто» ползунок виден, если яркость можно регулировать
    $description:es-ES: En modo automático, el control se muestra si el brillo se puede ajustar
    $description:de-DE: Im Modus Automatisch erscheint der Regler, wenn die Helligkeit einstellbar ist
    $description:pt-BR: No modo automático, o controle aparece quando é possível ajustar o brilho
    $description:zh-CN: 自动模式下，可调节亮度时显示滑块
    $options:
    - auto: Auto
    - disabled: Disable
    $options:ru-RU:
    - auto: Авто
    - disabled: Отключить
    $options:es-ES:
    - auto: Automático
    - disabled: Desactivar
    $options:de-DE:
    - auto: Automatisch
    - disabled: Deaktivieren
    $options:pt-BR:
    - auto: Automático
    - disabled: Desativar
    $options:zh-CN:
    - auto: 自动
    - disabled: 禁用
  - hideMediaWidget: true
    $name: Hide the media widget
    $name:ru-RU: Скрывать медиавиджет
    $name:es-ES: Ocultar el widget multimedia
    $name:de-DE: Medienwidget ausblenden
    $name:pt-BR: Ocultar o widget de mídia
    $name:zh-CN: 隐藏媒体小组件
  - tileRows: "3"
    $name: Rows of tiles
    $name:ru-RU: Строки плиток
    $name:es-ES: Filas de mosaicos
    $name:de-DE: Kachelzeilen in den Schnelleinstellungen
    $name:pt-BR: Linhas de blocos nas configurações rápidas
    $name:zh-CN: 快速设置磁贴行数
    $description: How many rows fit on each Quick Settings page
    $description:ru-RU: Сколько строк помещается на одной странице быстрых настроек
    $description:es-ES: Número de filas de mosaicos por página de Configuración rápida
    $description:de-DE: Anzahl der Kachelzeilen pro Seite der Schnelleinstellungen
    $description:pt-BR: Número de linhas por página das Configurações rápidas
    $description:zh-CN: 每页快速设置显示的磁贴行数
    $options:
    - "1": "1"
    - "2": "2"
    - "3": "3"
    - "4": "4"
  - tileShape: pills
    $name: Tile shape
    $name:ru-RU: Форма плиток
    $name:es-ES: Forma de los mosaicos
    $name:de-DE: Kachelform
    $name:pt-BR: Forma dos blocos
    $name:zh-CN: 磁贴形状
    $description: In Pills mode, Quick Settings tiles have rounded outer edges
    $description:ru-RU: В режиме «Капсулы» скругляются внешние края плиток быстрых настроек
    $description:es-ES: En el modo Cápsulas se redondean los bordes exteriores de los mosaicos de Configuración rápida
    $description:de-DE: Die Kapselform rundet die Außenkanten der Schnelleinstellungskacheln ab
    $description:pt-BR: No modo Cápsulas, as bordas externas dos blocos das Configurações rápidas ficam arredondadas
    $description:zh-CN: 选择胶囊形后，快速设置磁贴的外侧边缘会变圆
    $options:
    - default: Standard
    - pills: Pills
    $options:ru-RU:
    - default: Стандартная
    - pills: Капсулы
    $options:es-ES:
    - default: Estándar
    - pills: Cápsulas
    $options:de-DE:
    - default: Standard
    - pills: Kapselform
    $options:pt-BR:
    - default: Padrão
    - pills: Cápsulas
    $options:zh-CN:
    - default: 标准
    - pills: 胶囊形
  - additionalShortcuts:
    - shortcut2: none
      $name: "Shortcut 1"
      $name:ru-RU: "Переход 1"
      $name:es-ES: "Acceso directo 1"
      $name:de-DE: "Verknüpfung 1"
      $name:pt-BR: "Atalho 1"
      $name:zh-CN: "快捷方式 1"
      $options:
      - none: "None"
      - graphics: "Graphics"
      - notifications: "Notifications"
      - power: "Power"
      - bluetooth: "Bluetooth & devices"
      - network: "Network & internet"
      - networkSettings: "Advanced network settings"
      - apps: "Installed apps"
      - update: "Windows Update"
      $options:ru-RU:
      - none: "Нет"
      - graphics: "Графика"
      - notifications: "Уведомления"
      - power: "Питание"
      - bluetooth: "Bluetooth и устройства"
      - network: "Сеть и Интернет"
      - networkSettings: "Сетевые параметры"
      - apps: "Установленные приложения"
      - update: "Центр обновления"
      $options:es-ES:
      - none: "Ninguno"
      - graphics: "Gráficos"
      - notifications: "Notificaciones"
      - power: "Energía"
      - bluetooth: "Bluetooth y dispositivos"
      - network: "Red e Internet"
      - networkSettings: "Configuración de red avanzada"
      - apps: "Aplicaciones instaladas"
      - update: "Windows Update"
      $options:de-DE:
      - none: "Keine"
      - graphics: "Grafik"
      - notifications: "Benachrichtigungen"
      - power: "Strom"
      - bluetooth: "Bluetooth und Geräte"
      - network: "Netzwerk und Internet"
      - networkSettings: "Erweiterte Netzwerkeinstellungen"
      - apps: "Installierte Apps"
      - update: "Windows Update"
      $options:pt-BR:
      - none: "Nenhum"
      - graphics: "Elementos gráficos"
      - notifications: "Notificações"
      - power: "Energia"
      - bluetooth: "Bluetooth e dispositivos"
      - network: "Rede e Internet"
      - networkSettings: "Configurações avançadas de rede"
      - apps: "Aplicativos instalados"
      - update: "Windows Update"
      $options:zh-CN:
      - none: "无"
      - graphics: "图形"
      - notifications: "通知"
      - power: "电源"
      - bluetooth: "蓝牙和设备"
      - network: "网络和 Internet"
      - networkSettings: "高级网络设置"
      - apps: "已安装的应用"
      - update: "Windows 更新"
    - shortcut3: none
      $name: "Shortcut 2"
      $name:ru-RU: "Переход 2"
      $name:es-ES: "Acceso directo 2"
      $name:de-DE: "Verknüpfung 2"
      $name:pt-BR: "Atalho 2"
      $name:zh-CN: "快捷方式 2"
      $options:
      - none: "None"
      - graphics: "Graphics"
      - notifications: "Notifications"
      - power: "Power"
      - bluetooth: "Bluetooth & devices"
      - network: "Network & internet"
      - networkSettings: "Advanced network settings"
      - apps: "Installed apps"
      - update: "Windows Update"
      $options:ru-RU:
      - none: "Нет"
      - graphics: "Графика"
      - notifications: "Уведомления"
      - power: "Питание"
      - bluetooth: "Bluetooth и устройства"
      - network: "Сеть и Интернет"
      - networkSettings: "Сетевые параметры"
      - apps: "Установленные приложения"
      - update: "Центр обновления"
      $options:es-ES:
      - none: "Ninguno"
      - graphics: "Gráficos"
      - notifications: "Notificaciones"
      - power: "Energía"
      - bluetooth: "Bluetooth y dispositivos"
      - network: "Red e Internet"
      - networkSettings: "Configuración de red avanzada"
      - apps: "Aplicaciones instaladas"
      - update: "Windows Update"
      $options:de-DE:
      - none: "Keine"
      - graphics: "Grafik"
      - notifications: "Benachrichtigungen"
      - power: "Strom"
      - bluetooth: "Bluetooth und Geräte"
      - network: "Netzwerk und Internet"
      - networkSettings: "Erweiterte Netzwerkeinstellungen"
      - apps: "Installierte Apps"
      - update: "Windows Update"
      $options:pt-BR:
      - none: "Nenhum"
      - graphics: "Elementos gráficos"
      - notifications: "Notificações"
      - power: "Energia"
      - bluetooth: "Bluetooth e dispositivos"
      - network: "Rede e Internet"
      - networkSettings: "Configurações avançadas de rede"
      - apps: "Aplicativos instalados"
      - update: "Windows Update"
      $options:zh-CN:
      - none: "无"
      - graphics: "图形"
      - notifications: "通知"
      - power: "电源"
      - bluetooth: "蓝牙和设备"
      - network: "网络和 Internet"
      - networkSettings: "高级网络设置"
      - apps: "已安装的应用"
      - update: "Windows 更新"
    - shortcut4: none
      $name: "Shortcut 3"
      $name:ru-RU: "Переход 3"
      $name:es-ES: "Acceso directo 3"
      $name:de-DE: "Verknüpfung 3"
      $name:pt-BR: "Atalho 3"
      $name:zh-CN: "快捷方式 3"
      $options:
      - none: "None"
      - graphics: "Graphics"
      - notifications: "Notifications"
      - power: "Power"
      - bluetooth: "Bluetooth & devices"
      - network: "Network & internet"
      - networkSettings: "Advanced network settings"
      - apps: "Installed apps"
      - update: "Windows Update"
      $options:ru-RU:
      - none: "Нет"
      - graphics: "Графика"
      - notifications: "Уведомления"
      - power: "Питание"
      - bluetooth: "Bluetooth и устройства"
      - network: "Сеть и Интернет"
      - networkSettings: "Сетевые параметры"
      - apps: "Установленные приложения"
      - update: "Центр обновления"
      $options:es-ES:
      - none: "Ninguno"
      - graphics: "Gráficos"
      - notifications: "Notificaciones"
      - power: "Energía"
      - bluetooth: "Bluetooth y dispositivos"
      - network: "Red e Internet"
      - networkSettings: "Configuración de red avanzada"
      - apps: "Aplicaciones instaladas"
      - update: "Windows Update"
      $options:de-DE:
      - none: "Keine"
      - graphics: "Grafik"
      - notifications: "Benachrichtigungen"
      - power: "Strom"
      - bluetooth: "Bluetooth und Geräte"
      - network: "Netzwerk und Internet"
      - networkSettings: "Erweiterte Netzwerkeinstellungen"
      - apps: "Installierte Apps"
      - update: "Windows Update"
      $options:pt-BR:
      - none: "Nenhum"
      - graphics: "Elementos gráficos"
      - notifications: "Notificações"
      - power: "Energia"
      - bluetooth: "Bluetooth e dispositivos"
      - network: "Rede e Internet"
      - networkSettings: "Configurações avançadas de rede"
      - apps: "Aplicativos instalados"
      - update: "Windows Update"
      $options:zh-CN:
      - none: "无"
      - graphics: "图形"
      - notifications: "通知"
      - power: "电源"
      - bluetooth: "蓝牙和设备"
      - network: "网络和 Internet"
      - networkSettings: "高级网络设置"
      - apps: "已安装的应用"
      - update: "Windows 更新"
    - shortcut5: none
      $name: "Shortcut 4"
      $name:ru-RU: "Переход 4"
      $name:es-ES: "Acceso directo 4"
      $name:de-DE: "Verknüpfung 4"
      $name:pt-BR: "Atalho 4"
      $name:zh-CN: "快捷方式 4"
      $options:
      - none: "None"
      - graphics: "Graphics"
      - notifications: "Notifications"
      - power: "Power"
      - bluetooth: "Bluetooth & devices"
      - network: "Network & internet"
      - networkSettings: "Advanced network settings"
      - apps: "Installed apps"
      - update: "Windows Update"
      $options:ru-RU:
      - none: "Нет"
      - graphics: "Графика"
      - notifications: "Уведомления"
      - power: "Питание"
      - bluetooth: "Bluetooth и устройства"
      - network: "Сеть и Интернет"
      - networkSettings: "Сетевые параметры"
      - apps: "Установленные приложения"
      - update: "Центр обновления"
      $options:es-ES:
      - none: "Ninguno"
      - graphics: "Gráficos"
      - notifications: "Notificaciones"
      - power: "Energía"
      - bluetooth: "Bluetooth y dispositivos"
      - network: "Red e Internet"
      - networkSettings: "Configuración de red avanzada"
      - apps: "Aplicaciones instaladas"
      - update: "Windows Update"
      $options:de-DE:
      - none: "Keine"
      - graphics: "Grafik"
      - notifications: "Benachrichtigungen"
      - power: "Strom"
      - bluetooth: "Bluetooth und Geräte"
      - network: "Netzwerk und Internet"
      - networkSettings: "Erweiterte Netzwerkeinstellungen"
      - apps: "Installierte Apps"
      - update: "Windows Update"
      $options:pt-BR:
      - none: "Nenhum"
      - graphics: "Elementos gráficos"
      - notifications: "Notificações"
      - power: "Energia"
      - bluetooth: "Bluetooth e dispositivos"
      - network: "Rede e Internet"
      - networkSettings: "Configurações avançadas de rede"
      - apps: "Aplicativos instalados"
      - update: "Windows Update"
      $options:zh-CN:
      - none: "无"
      - graphics: "图形"
      - notifications: "通知"
      - power: "电源"
      - bluetooth: "蓝牙和设备"
      - network: "网络和 Internet"
      - networkSettings: "高级网络设置"
      - apps: "已安装的应用"
      - update: "Windows 更新"
    $name: "Additional shortcuts"
    $name:ru-RU: "Дополнительные переходы"
    $name:es-ES: "Accesos directos adicionales"
    $name:de-DE: "Weitere Verknüpfungen"
    $name:pt-BR: "Atalhos adicionais"
    $name:zh-CN: "其他快捷方式"
    $description: Shortcuts to the right of Settings, in the selected order, skipping empty slots and duplicates
    $description:ru-RU: Порядок кнопок справа от «Настроек», пустые позиции и повторы пропускаются
    $description:es-ES: Accesos a la derecha de Configuración, en el orden elegido y sin huecos ni duplicados
    $description:de-DE: Verknüpfungen rechts neben Einstellungen in der gewählten Reihenfolge, ohne Lücken oder Duplikate
    $description:pt-BR: Atalhos à direita de Configurações, na ordem escolhida, sem lacunas nem duplicatas
    $description:zh-CN: 快捷方式按所选顺序显示在“设置”右侧，跳过空位及重复项
  $name: Quick Settings
  $name:ru-RU: Быстрые настройки
  $name:es-ES: Configuración rápida
  $name:de-DE: Schnelleinstellungen
  $name:pt-BR: Configurações rápidas
  $name:zh-CN: 快速设置
- alternativeIcons:
  - mixer:
    - quick: true
      $name: "Quick Settings"
      $name:ru-RU: "Быстрые настройки"
      $name:es-ES: "Configuración rápida"
      $name:de-DE: "Schnelleinstellungen"
      $name:pt-BR: "Configurações rápidas"
      $name:zh-CN: "快速设置"
    - sound: true
      $name: "Sound panel"
      $name:ru-RU: "Панель «Звук»"
      $name:es-ES: "Panel Sonido"
      $name:de-DE: "Soundbereich"
      $name:pt-BR: "Painel Som"
      $name:zh-CN: "“声音”面板"
    $name: "Volume mixer"
    $name:ru-RU: "Микшер громкости"
    $name:es-ES: "Mezclador de volumen"
    $name:de-DE: "Lautstärkemixer"
    $name:pt-BR: "Mixer de volume"
    $name:zh-CN: "音量合成器"
  - volume:
    - taskbar: true
      $name: "Taskbar"
      $name:ru-RU: "Панель задач"
      $name:es-ES: "Barra de tareas"
      $name:de-DE: "Taskleiste"
      $name:pt-BR: "Barra de tarefas"
      $name:zh-CN: "任务栏"
    - quick: true
      $name: "Quick Settings slider"
      $name:ru-RU: "Ползунок в быстрых настройках"
      $name:es-ES: "Control de Configuración rápida"
      $name:de-DE: "Regler in den Schnelleinstellungen"
      $name:pt-BR: "Controle das Configurações rápidas"
      $name:zh-CN: "快速设置音量滑块"
    - sound: true
      $name: "Sound panel slider"
      $name:ru-RU: "Ползунок на панели «Звук»"
      $name:es-ES: "Control del panel Sonido"
      $name:de-DE: "Regler im Soundbereich"
      $name:pt-BR: "Controle do painel Som"
      $name:zh-CN: "“声音”面板的音量滑块"
    - apps: true
      $name: "Muted apps in the mixer"
      $name:ru-RU: "Приложения без звука в микшере"
      $name:es-ES: "Aplicaciones silenciadas en el mezclador"
      $name:de-DE: "Stummgeschaltete Apps im Mixer"
      $name:pt-BR: "Aplicativos silenciados no mixer"
      $name:zh-CN: "合成器中已静音的应用"
    $name: "Speaker"
    $name:ru-RU: "Динамик"
    $name:es-ES: "Altavoz"
    $name:de-DE: "Lautsprecher"
    $name:pt-BR: "Alto-falante"
    $name:zh-CN: "扬声器"
  - ethernet:
    - taskbar: false
      $name: "Taskbar"
      $name:ru-RU: "Панель задач"
      $name:es-ES: "Barra de tareas"
      $name:de-DE: "Taskleiste"
      $name:pt-BR: "Barra de tarefas"
      $name:zh-CN: "任务栏"
    $name: "Ethernet"
    $name:ru-RU: "Ethernet"
    $name:es-ES: "Ethernet"
    $name:de-DE: "Ethernet"
    $name:pt-BR: "Ethernet"
    $name:zh-CN: "以太网"
  - gear:
    - sound: true
      $name: "Sound panel"
      $name:ru-RU: "Панель «Звук»"
      $name:es-ES: "Panel Sonido"
      $name:de-DE: "Soundbereich"
      $name:pt-BR: "Painel Som"
      $name:zh-CN: "“声音”面板"
    $name: "Settings gear"
    $name:ru-RU: "Шестеренка настроек"
    $name:es-ES: "Engranaje de configuración"
    $name:de-DE: "Einstellungszahnrad"
    $name:pt-BR: "Engrenagem de configurações"
    $name:zh-CN: "设置齿轮"
  $name: "Alternative icons"
  $name:ru-RU: "Альтернативные иконки"
  $name:es-ES: "Iconos alternativos"
  $name:de-DE: "Alternative Symbole"
  $name:pt-BR: "Ícones alternativos"
  $name:zh-CN: "替代图标"
  $description: "Turn off a switch to use the Windows icon in that location"
  $description:ru-RU: "Выключенный переключатель возвращает иконку Windows"
  $description:es-ES: "Al desactivar un interruptor, se usa el icono de Windows en esa ubicación"
  $description:de-DE: "Ein ausgeschalteter Schalter verwendet dort das Windows-Symbol"
  $description:pt-BR: "Ao desativar uma opção, o ícone do Windows aparece nesse local"
  $description:zh-CN: "关闭开关后，相应位置将使用 Windows 图标"
*/
// ==/WindhawkModSettings==




#ifndef WH_WINRT_WINUI2
#define WH_WINRT_WINUI2
#endif
#include <winsock2.h>
#include <windows.h>
#include <shellapi.h>
#include <windhawk_utils.h>
#include <unknwn.h>
#include <mutex>
#include <set>
#include <map>
#include <memory>
#include <functional>
#include <atomic>
#include <optional>
#include <string_view>
#include <utility>
#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.ViewManagement.h>

#include <mmdeviceapi.h>
#include <mmreg.h> // WAVEFORMATEX for the endpoint policy interface
#include <powrprof.h>
#include <powersetting.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <propsys.h>
#include <shlwapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <condition_variable>
#include <deque>
#include <thread>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cwctype>
#include <cstdint>
#include <string>
#include <vector>
namespace sound {
inline PCWSTR Text(PCWSTR english, PCWSTR russian, PCWSTR spanish, PCWSTR german,
                   PCWSTR portuguese, PCWSTR chinese) {
  switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
  case LANG_RUSSIAN: return russian;
  case LANG_SPANISH: return spanish;
  case LANG_GERMAN: return german;
  case LANG_PORTUGUESE: return portuguese;
  case LANG_CHINESE: return chinese;
  default: return english;
  }
}

enum class QuickShortcut {
  None, Display, Network, Bluetooth, Apps, Notifications, Graphics, NetworkSettings, Power, Update
};
using QuickShortcutSlots = std::array<QuickShortcut, 4>;
inline QuickShortcut ParseQuickShortcut(std::wstring_view value) {
  if (value == L"network") return QuickShortcut::Network;
  if (value == L"bluetooth") return QuickShortcut::Bluetooth;
  if (value == L"apps") return QuickShortcut::Apps;
  if (value == L"notifications") return QuickShortcut::Notifications;
  if (value == L"graphics") return QuickShortcut::Graphics;
  if (value == L"networkSettings") return QuickShortcut::NetworkSettings;
  if (value == L"power") return QuickShortcut::Power;
  if (value == L"update") return QuickShortcut::Update;
  return QuickShortcut::None;
}
inline std::vector<QuickShortcut> QuickShortcuts(QuickShortcutSlots const &slots,
                                                bool displayBelow) {
  std::vector<QuickShortcut> result;
  // Display is built in. Keep it in the header only if the brightness row
  // doesn't already provide it.
  if (!displayBelow)
    result.push_back(QuickShortcut::Display);
  for (auto action : slots)
    if (action != QuickShortcut::None && action != QuickShortcut::Display &&
        std::find(result.begin(), result.end(), action) == result.end())
      result.push_back(action);
  return result;
}

// Adapted from the hidden-applications parser of the Sound Output Direct and
// Taller Windhawk mod; the only code taken from it.
// Matching happens before a row is created, so hidden apps occupy no space.
inline std::wstring Lower(std::wstring value) {
  if (!value.empty())
    CharLowerBuffW(value.data(), static_cast<DWORD>(value.size()));
  return value;
}
inline void AddHiddenApp(std::vector<std::wstring> &apps, std::wstring_view name) {
  auto first = name.find_first_not_of(L" \t\r\n");
  if (first != name.npos)
    apps.push_back(Lower(std::wstring(name.substr(first, name.find_last_not_of(L" \t\r\n") - first + 1))));
}
inline int VolumeWheelStep(int value) {
  return value >= 1 && value <= 100 ? value : 2;
}
struct WheelVolume {
  int64_t remainder = 0;
  double Next(double current, double minimum, double maximum, int delta, int step) {
    auto movement = remainder + int64_t(delta) * step;
    auto target = current + double(movement / WHEEL_DELTA);
    remainder = movement % WHEEL_DELTA;
    if ((target <= minimum && remainder < 0) || (target >= maximum && remainder > 0))
      remainder = 0;
    return std::clamp(target, minimum, maximum);
  }
};
inline bool Hidden(std::vector<std::wstring> const &patterns, std::wstring const &name,
                   std::wstring const &path) {
  auto text = Lower(name + L" " + path);
  return std::any_of(patterns.begin(), patterns.end(),
                     [&](auto const &p) { return text.find(p) != text.npos; });
}
// Only glyphs fitted by the mod use the compact size; native arrow and
// animation sizes remain unchanged. Always derive from DPI, never prior size.
inline double FittedGlyphSize(double scale) {
  return std::isfinite(scale) && scale >= 1.25 ? 13.6 : 16.;
}
// QA_Volume anchors the speaker on the left of its 16 DIP canvas. Center
// the visible silhouette as the waves change in Quick Settings, Sound and the tray.
inline double SpeakerOffset(std::wstring_view marker, double scale) {
  double offset = marker == L"Volume_00" ? 4.2
                  : marker == L"Volume_01" ? 2.8
                  : marker == L"Volume_33" ? 1.2
                  : marker == L"Mute"      ? .4
                                          : 0.;
  return scale > 0 && std::isfinite(scale) ? std::round(offset * scale) / scale : offset;
}
// A LeftFooter is shared by quick-action pages; only battery commands may
// move into our header. Unknown and Wi-Fi commands retain their native owner.
inline bool BatteryFooterAction(std::wstring_view id, std::wstring_view uri, bool batteryIcon) {
  if (!id.empty())
    return id == L"Microsoft.QuickAction.PowerBattery";
  return uri == L"ms-settings:powersleep" || uri == L"ms-settings:batterysaver" ||
         uri == L"ms-settings:batterysaver-settings" || batteryIcon;
}
// Snap the final baseline, not just its correction: centred line boxes can
// start between physical pixels at fractional display scales.
inline double BaselineCorrection(double top, double baseline, double target, double scale) {
  return std::round((top + target) * scale) / scale - top - baseline;
}
inline float Clamp(float value) { return std::clamp(value, 0.f, 1.f); }
inline double EndpointVolumePercent(float value, bool muted) {
  return muted ? 0 : std::round(Clamp(value) * 100);
}
inline int VolumeIcon(float value, bool mute) {
  return mute ? -1 : value <= 0 ? 0 : value <= .33f ? 1 : value <= .66f ? 2 : 3;
}
inline PCWSTR VolumeState(float value, bool muted) {
  constexpr PCWSTR names[] = {L"Mute", L"Volume_00", L"Volume_01", L"Volume_33", L"Volume_66"};
  return names[VolumeIcon(value, muted) + 1];
}
struct SavedVolume {
  float last = .5f;
  void Observe(float value, bool) {
    if (value > 0)
      last = Clamp(value);
  }
  float Toggle(float current, bool muted) {
    Observe(current, muted);
    return !muted && current > 0 ? 0 : last;
  }
};
struct Device {
  std::wstring id, name;
  bool current = false;
};
struct Snapshot {
  std::vector<Device> output, input;
  std::wstring outputId, inputId;
  float master = 0;
  bool muted = false, masterAvailable = false;
  float inputVolume = 0;
  bool inputVolumeAvailable = false, inputMuteAvailable = false, inputMuted = false;
  unsigned long long revision = 0;
  unsigned long long applied = 0;
};
enum class InputVolumeProbe { Idle, Poll, Failed };
inline bool UnsupportedInputVolume(HRESULT result) {
  return result == E_NOINTERFACE || result == E_NOTIMPL ||
         result == HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
}
class InputVolumeRetry {
  unsigned failures_ = 0;

public:
  std::chrono::seconds Delay(InputVolumeProbe probe) {
    if (probe == InputVolumeProbe::Failed) {
      auto delay = std::chrono::seconds{1 << failures_};
      failures_ = std::min(failures_ + 1, 3u);
      return delay;
    }
    failures_ = 0;
    return std::chrono::seconds{probe == InputVolumeProbe::Poll ? 1 : 0};
  }
};
enum class SystemVolumeRight { SoundSettings, Percentage, DeviceSettings };
struct SoundOptions {
  bool microphoneAuto = true, microphoneDeviceSettings = false, spatialSound = true;
  SystemVolumeRight systemVolumeRight = SystemVolumeRight::SoundSettings;
  bool SettingsInHeader() const { return systemVolumeRight != SystemVolumeRight::SoundSettings; }
  bool operator==(SoundOptions const &) const = default;
};
inline SoundOptions ParseSoundOptions(std::wstring_view microphone, std::wstring_view microphoneRight,
                                      std::wstring_view systemRight, std::wstring_view spatial) {
  SoundOptions options;
  options.microphoneAuto = microphone.empty() || microphone == L"auto";
  options.microphoneDeviceSettings = microphoneRight == L"deviceSettings";
  options.spatialSound = spatial != L"disabled";
  if (systemRight == L"percentage")
    options.systemVolumeRight = SystemVolumeRight::Percentage;
  else if (systemRight == L"deviceSettings")
    options.systemVolumeRight = SystemVolumeRight::DeviceSettings;
  return options;
}
inline bool ShowMicrophoneRow(SoundOptions options, Snapshot const &state) {
  return options.microphoneAuto && !state.inputId.empty() && state.inputVolumeAvailable;
}
inline bool CanResetVolume(double value, bool showMuteAtZero = false) {
  return value >= 0 && value < 100 && (value > 0 || !showMuteAtZero);
}
inline std::wstring AudioDevicePropertiesUri(std::wstring_view id) {
  if (id.empty())
    return {};
  return std::wstring(L"ms-settings:sound-properties?endpointId=").append(id);
}
enum class Action {
  MasterVolume, MasterMute, ToggleEndpointMute, Input, InputVolume, InputMute, Refresh
};
struct Command {
  Action action = Action::Refresh;
  std::wstring id;
  float value = 0;
  unsigned long long serial = 0;
};
} // namespace sound

namespace sound {
// Display-on and resume-from-sleep notifications (power callbacks on a system
// thread). DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS and DEVICE_NOTIFY_CALLBACK (2) are
// declared here: the mod's MinGW headers lack them.
class PowerWake {
  struct Subscribe {
    ULONG(CALLBACK *Callback)(PVOID, ULONG, PVOID);
    PVOID Context;
  };
  static constexpr DWORD notifyCallback = 2;
  static constexpr GUID displayState = {
      0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};
  std::function<void()> on_;
  Subscribe params_{};
  HPOWERNOTIFY display_ = nullptr, resume_ = nullptr;
  static ULONG CALLBACK Changed(PVOID context, ULONG type, PVOID setting) {
    bool wake = type == PBT_APMRESUMEAUTOMATIC;
    if (type == PBT_POWERSETTINGCHANGE && setting) {
      auto s = static_cast<POWERBROADCAST_SETTING *>(setting);
      wake = IsEqualGUID(s->PowerSetting, displayState) && s->DataLength >= sizeof(DWORD) &&
             *reinterpret_cast<DWORD const *>(s->Data) == 1;
    }
    if (wake && context)
      try {
        static_cast<PowerWake *>(context)->on_();
      } catch (...) {
      }
    return 0;
  }

public:
  explicit PowerWake(std::function<void()> on) : on_(std::move(on)) {
    params_.Callback = Changed;
    params_.Context = this;
    if (PowerSettingRegisterNotification(&displayState, notifyCallback, &params_, &display_) !=
        ERROR_SUCCESS)
      display_ = nullptr;
    if (PowerRegisterSuspendResumeNotification(notifyCallback, &params_, &resume_) !=
        ERROR_SUCCESS)
      resume_ = nullptr;
  }
  PowerWake(PowerWake const &) = delete;
  PowerWake &operator=(PowerWake const &) = delete;
  ~PowerWake() {
    if (display_)
      PowerSettingUnregisterNotification(display_);
    if (resume_)
      PowerUnregisterSuspendResumeNotification(resume_);
  }
};
// All COM audio objects belong to one MTA thread. The UI exchanges plain data.
class Audio final {
  struct VolumeFeed {
    std::mutex mutex;
    std::wstring id;
    float value = 0;
    bool muted = false, available = false, active = true;
    uint64_t revision = 0;
    std::function<void()> publish;
  };
  struct VolumeNotify : winrt::implements<VolumeNotify, IAudioEndpointVolumeCallback> {
    std::shared_ptr<VolumeFeed> feed;
    std::wstring id;
    VolumeNotify(std::shared_ptr<VolumeFeed> value, std::wstring endpoint)
        : feed(std::move(value)), id(std::move(endpoint)) {}
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) noexcept override {
      if (!data)
        return E_POINTER;
      try {
        std::function<void()> publish;
        {
          std::lock_guard lock(feed->mutex);
          if (!feed->active || feed->id != id)
            return S_OK;
          feed->value = data->fMasterVolume;
          feed->muted = data->bMuted;
          feed->available = true;
          feed->revision++;
          publish = feed->publish;
        }
        if (publish)
          publish();
        return S_OK;
      } catch (...) {
        return winrt::to_hresult();
      }
    }
  };
  struct Wake {
    std::mutex mutex;
    std::condition_variable cv;
    bool changed = true;
    void Signal() {
      std::lock_guard lock(mutex);
      changed = true;
      cv.notify_one();
    }
  };
  struct InputVolumeNotify : winrt::implements<InputVolumeNotify, IAudioEndpointVolumeCallback> {
    std::shared_ptr<Wake> wake;
    explicit InputVolumeNotify(std::shared_ptr<Wake> value) : wake(std::move(value)) {}
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) noexcept override {
      wake->Signal();
      return S_OK;
    }
  };
  struct Notify : winrt::implements<Notify, IMMNotificationClient> {
    std::shared_ptr<Wake> wake;
    explicit Notify(std::shared_ptr<Wake> value) : wake(std::move(value)) {}
    void Signal() {
      wake->Signal();
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow, ERole, LPCWSTR) override {
      Signal();
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override {
      Signal();
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
      Signal();
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
      Signal();
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
      Signal();
      return S_OK;
    }
  };
  // Undocumented endpoint policy ABI, limited to the known interface and checked HRESULTs.
  struct Policy : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(LPCWSTR, WAVEFORMATEX **) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(LPCWSTR, BOOL, WAVEFORMATEX **) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(LPCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(LPCWSTR, WAVEFORMATEX *) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(LPCWSTR, BOOL, PINT64, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(LPCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(LPCWSTR, void *) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(LPCWSTR, void *) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(LPCWSTR, const PROPERTYKEY *,
                                                       PROPVARIANT *) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(LPCWSTR, const PROPERTYKEY *,
                                                       PROPVARIANT *) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(LPCWSTR, ERole) = 0;
  };
  std::shared_ptr<Wake> wake_ = std::make_shared<Wake>();
  std::thread worker_;
  std::atomic<bool> stop_{false};
  std::mutex mutex_;
  std::deque<Command> commands_;
  Snapshot snapshot_;
  std::function<void()> publish_;
  winrt::com_ptr<IMMDeviceEnumerator> enumerator_;
  winrt::com_ptr<IAudioEndpointVolume> master_;
  winrt::com_ptr<IAudioEndpointVolume> inputVolume_;
  winrt::com_ptr<InputVolumeNotify> inputVolumeObserver_;
  std::atomic<bool> inputVolumeEnabled_{false};
  std::wstring inputVolumeId_;
  bool inputVolumeRejected_ = false;
  InputVolumeRetry inputVolumeRetry_;
  std::shared_ptr<VolumeFeed> volumeFeed_ = std::make_shared<VolumeFeed>();
  winrt::com_ptr<VolumeNotify> volumeObserver_;
  std::map<std::wstring, SavedVolume> masters_;
  std::wstring masterId_;
  unsigned long long revision_ = 0, applied_ = 0;
  std::atomic<unsigned long long> next_{0};
  static std::wstring Id(IMMDevice *device) {
    LPWSTR raw = nullptr;
    if (!device || FAILED(device->GetId(&raw)))
      return {};
    std::wstring result(raw);
    CoTaskMemFree(raw);
    return result;
  }
  static std::wstring Friendly(IMMDevice *device) {
    winrt::com_ptr<IPropertyStore> props;
    PROPVARIANT value{};
    std::wstring name = Text(L"Audio device", L"Аудиоустройство", L"Dispositivo de audio", L"Audiogerät", L"Dispositivo de áudio", L"音频设备");
    constexpr PROPERTYKEY friendlyKey = {
        {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
    if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, props.put())) &&
        SUCCEEDED(props->GetValue(friendlyKey, &value))) {
      if (value.vt == VT_LPWSTR)
        name = value.pwszVal;
      PropVariantClear(&value);
    }
    return name;
  }
  std::wstring DefaultDevice(EDataFlow flow) {
    winrt::com_ptr<IMMDevice> current;
    auto result = enumerator_->GetDefaultAudioEndpoint(flow, eMultimedia, current.put());
    if (result == HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
      return {};
    winrt::check_hresult(result);
    return Id(current.get());
  }
  std::vector<Device> Devices(EDataFlow flow, std::wstring const &defaultId) {
    std::vector<Device> result;
    winrt::com_ptr<IMMDeviceCollection> devices;
    winrt::check_hresult(enumerator_->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, devices.put()));
    UINT count = 0;
    winrt::check_hresult(devices->GetCount(&count));
    for (UINT i = 0; i < count; i++) {
      winrt::com_ptr<IMMDevice> device;
      if (FAILED(devices->Item(i, device.put())))
        continue;
      auto id = Id(device.get());
      result.push_back({id, Friendly(device.get()), id == defaultId});
    }
    return result;
  }
  void BindMaster(std::wstring const &id) {
    if (id == masterId_ && master_)
      return;
    if (master_ && volumeObserver_)
      master_->UnregisterControlChangeNotify(volumeObserver_.get());
    volumeObserver_ = nullptr;
    master_ = nullptr;
    masterId_ = id;
    {
      std::lock_guard lock(volumeFeed_->mutex);
      volumeFeed_->id = id;
      volumeFeed_->available = false;
      volumeFeed_->revision++;
    }
    if (id.empty())
      return;
    winrt::com_ptr<IMMDevice> device;
    if (SUCCEEDED(enumerator_->GetDevice(id.c_str(), device.put())))
      device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
                       master_.put_void());
    if (master_) {
      volumeObserver_ = winrt::make_self<VolumeNotify>(volumeFeed_, id);
      if (FAILED(master_->RegisterControlChangeNotify(volumeObserver_.get())))
        volumeObserver_ = nullptr;
      uint64_t revision;
      {
        std::lock_guard lock(volumeFeed_->mutex);
        revision = volumeFeed_->revision;
      }
      float value = 0;
      BOOL muted = FALSE;
      if (SUCCEEDED(master_->GetMasterVolumeLevelScalar(&value)) &&
          SUCCEEDED(master_->GetMute(&muted))) {
        std::lock_guard lock(volumeFeed_->mutex);
        if (volumeFeed_->revision == revision) {
          volumeFeed_->value = value;
          volumeFeed_->muted = muted;
          volumeFeed_->available = bool(volumeObserver_);
        }
      }
    }
  }
  void SetDefault(std::wstring const &id) {
    const CLSID clsid = {
        0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
    const IID iid = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
    winrt::com_ptr<Policy> policy;
    winrt::check_hresult(
        CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER, iid, policy.put_void()));
    winrt::com_ptr<IMMDevice> selected;
    winrt::check_hresult(enumerator_->GetDevice(id.c_str(), selected.put()));
    EDataFlow flow;
    winrt::check_hresult(selected.as<IMMEndpoint>()->GetDataFlow(&flow));
    std::vector<std::pair<ERole, std::wstring>> before;
    for (auto role : {eConsole, eMultimedia, eCommunications}) {
      winrt::com_ptr<IMMDevice> device;
      enumerator_->GetDefaultAudioEndpoint(flow, role, device.put());
      before.emplace_back(role, Id(device.get()));
    }
    size_t completed = 0;
    for (auto const &[role, previous] : before) {
      auto result = policy->SetDefaultEndpoint(id.c_str(), role);
      if (FAILED(result)) {
        for (size_t i = 0; i < completed; i++)
          if (!before[i].second.empty())
            policy->SetDefaultEndpoint(before[i].second.c_str(), before[i].first);
        winrt::check_hresult(result);
      }
      ++completed;
    }
  }
  void UnbindInputVolume() {
    if (inputVolume_ && inputVolumeObserver_)
      inputVolume_->UnregisterControlChangeNotify(inputVolumeObserver_.get());
    inputVolumeObserver_ = nullptr;
    inputVolume_ = nullptr;
  }
  InputVolumeProbe FailedInputVolumeRead(HRESULT result) {
    UnbindInputVolume();
    inputVolumeRejected_ = UnsupportedInputVolume(result);
    return inputVolumeRejected_ ? InputVolumeProbe::Idle : InputVolumeProbe::Failed;
  }
  InputVolumeProbe ReadInputVolume(Snapshot &state) {
    auto id = inputVolumeEnabled_ ? state.inputId : std::wstring{};
    if (id != inputVolumeId_) {
      UnbindInputVolume();
      inputVolumeId_ = id;
      inputVolumeRejected_ = false;
      inputVolumeRetry_ = {};
    }
    if (id.empty() || inputVolumeRejected_) {
      UnbindInputVolume();
      return InputVolumeProbe::Idle;
    }
    if (!inputVolume_) {
      winrt::com_ptr<IMMDevice> device;
      if (FAILED(enumerator_->GetDevice(id.c_str(), device.put())) || !device)
        return InputVolumeProbe::Failed;
      auto result = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
                                     inputVolume_.put_void());
      if (FAILED(result))
        return FailedInputVolumeRead(result);
      if (!inputVolume_)
        return InputVolumeProbe::Failed;
      inputVolumeObserver_ = winrt::make_self<InputVolumeNotify>(wake_);
      if (FAILED(inputVolume_->RegisterControlChangeNotify(inputVolumeObserver_.get())))
        inputVolumeObserver_ = nullptr;
    }
    auto result = inputVolume_->GetMasterVolumeLevelScalar(&state.inputVolume);
    if (FAILED(result) || !std::isfinite(state.inputVolume))
      return FailedInputVolumeRead(result);
    float low, high, step;
    // Software endpoint volume also works for virtual devices. A fixed range
    // means the device offers no adjustment, regardless of its form factor.
    state.inputVolumeAvailable =
        FAILED(inputVolume_->GetVolumeRange(&low, &high, &step)) || high > low;
    BOOL muted = FALSE;
    state.inputMuteAvailable = SUCCEEDED(inputVolume_->GetMute(&muted));
    state.inputMuted = muted;
    return state.inputVolumeAvailable && !inputVolumeObserver_ ? InputVolumeProbe::Poll
                                                              : InputVolumeProbe::Idle;
  }
  void SetInputVolume(Command const &cmd, float value) {
    // A queued drag or click can outlive a default device change. Keep both
    // operations tied to the endpoint that was visible when the event fired.
    if (!inputVolumeEnabled_ || !inputVolume_ || cmd.id != inputVolumeId_ ||
        cmd.id != DefaultDevice(eCapture))
      return;
    BOOL muted = FALSE;
    if (cmd.action == Action::InputMute) {
      winrt::check_hresult(inputVolume_->GetMute(&muted));
      winrt::check_hresult(inputVolume_->SetMute(!muted, nullptr));
      return;
    }
    bool canMute = SUCCEEDED(inputVolume_->GetMute(&muted));
    // Keep the last gain when muting at zero, if the endpoint supports mute.
    if (value <= 0 && canMute && SUCCEEDED(inputVolume_->SetMute(TRUE, nullptr)))
      return;
    auto result = inputVolume_->SetMasterVolumeLevelScalar(value, nullptr);
    if (UnsupportedInputVolume(result))
      inputVolumeRejected_ = true;
    winrt::check_hresult(result);
    if (value > 0 && canMute && muted)
      winrt::check_hresult(inputVolume_->SetMute(FALSE, nullptr));
  }
  void Execute(Command const &cmd) {
    auto value = Clamp(cmd.value);
    if (cmd.action == Action::ToggleEndpointMute) {
      if (!master_)
        throw winrt::hresult_error(E_NOTFOUND, L"Output device unavailable");
      BOOL muted = FALSE;
      winrt::check_hresult(master_->GetMute(&muted));
      winrt::check_hresult(master_->SetMute(!muted, nullptr));
    } else if (cmd.action == Action::MasterVolume || cmd.action == Action::MasterMute) {
      if (!master_)
        throw winrt::hresult_error(E_NOTFOUND, L"Output device unavailable");
      float before = 0;
      BOOL muted = FALSE;
      winrt::check_hresult(master_->GetMasterVolumeLevelScalar(&before));
      winrt::check_hresult(master_->GetMute(&muted));
      auto &saved = masters_[masterId_];
      saved.Observe(before, muted);
      if (cmd.action == Action::MasterMute)
        value = saved.Toggle(before, muted);
      winrt::check_hresult(master_->SetMasterVolumeLevelScalar(value, nullptr));
      winrt::check_hresult(master_->SetMute(value <= 0, nullptr));
    } else if (cmd.action == Action::InputVolume || cmd.action == Action::InputMute) {
      SetInputVolume(cmd, value);
    } else if (cmd.action == Action::Input) {
      winrt::com_ptr<IMMDevice> target;
      winrt::check_hresult(enumerator_->GetDevice(cmd.id.c_str(), target.put()));
      DWORD status = 0;
      winrt::check_hresult(target->GetState(&status));
      if (!(status & DEVICE_STATE_ACTIVE))
        throw winrt::hresult_error(E_NOTFOUND, L"Device disconnected");
      auto endpoint = target.as<IMMEndpoint>();
      EDataFlow flow;
      winrt::check_hresult(endpoint->GetDataFlow(&flow));
      if (flow != eCapture)
        throw winrt::hresult_error(E_INVALIDARG);
      SetDefault(cmd.id);
    }
  }
  std::chrono::seconds Read() {
    Snapshot state;
    state.revision = ++revision_;
    state.applied = applied_;
    state.outputId = DefaultDevice(eRender);
    BindMaster(state.outputId);
    if (master_) {
      BOOL mute = FALSE;
      state.masterAvailable = SUCCEEDED(master_->GetMasterVolumeLevelScalar(&state.master)) &&
                              SUCCEEDED(master_->GetMute(&mute));
      state.muted = mute;
      masters_[masterId_].Observe(state.master, state.muted);
      // An invalidated endpoint keeps failing: it is opened again on the next
      // read (the next notification).
      if (!state.masterAvailable) {
        if (volumeObserver_)
          master_->UnregisterControlChangeNotify(volumeObserver_.get());
        volumeObserver_ = nullptr;
        master_ = nullptr;
        std::lock_guard lock(volumeFeed_->mutex);
        volumeFeed_->available = false;
      }
    }
    bool retry = !state.outputId.empty() && !state.masterAvailable;
    // The input list and the endpoint volume have independent failure modes.
    // Publish the current volume even if an endpoint collection is unavailable.
    bool inputIdKnown = false;
    for (auto flow : {eRender, eCapture})
      try {
        if (flow == eRender)
          state.output = Devices(flow, state.outputId);
        else {
          state.inputId = DefaultDevice(flow);
          inputIdKnown = true;
          state.input = Devices(flow, state.inputId);
        }
      } catch (winrt::hresult_error const &) {
        retry = true;
        std::lock_guard lock(mutex_);
        if (flow == eRender && snapshot_.outputId == state.outputId)
          state.output = snapshot_.output;
        else if (flow == eCapture) {
          if (!inputIdKnown)
            state.inputId = snapshot_.inputId;
          if (snapshot_.inputId == state.inputId)
            state.input = snapshot_.input;
        }
      }
    auto inputProbe = inputIdKnown || !inputVolumeEnabled_ ? ReadInputVolume(state)
                                                         : InputVolumeProbe::Idle;
    auto inputDelay = inputVolumeRetry_.Delay(inputProbe);
    // The shell's own lists serve output devices, application sessions and
    // spatial sound; this worker serves the added input selector, the master
    // volume and the tray.
    {
      std::lock_guard lock(mutex_);
      snapshot_ = std::move(state);
    }
    if (publish_)
      publish_();
    return retry ? std::chrono::seconds{1} : inputDelay;
  }
  void Run() noexcept {
    bool apartment = false;
    try {
      winrt::init_apartment(winrt::apartment_type::multi_threaded);
      apartment = true;
      winrt::check_hresult(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                            CLSCTX_INPROC_SERVER, __uuidof(IMMDeviceEnumerator),
                                            enumerator_.put_void()));
      auto observer = winrt::make_self<Notify>(wake_);
      winrt::check_hresult(enumerator_->RegisterEndpointNotificationCallback(observer.get()));
      bool readFailed = false;
      while (!stop_) {
        std::deque<Command> pending;
        {
          std::lock_guard lock(mutex_);
          pending.swap(commands_);
        }
        for (auto const &cmd : pending) {
          try {
            Execute(cmd);
          } catch (winrt::hresult_error const &ex) {
            Wh_Log(L"Audio command failed (%d): %08X", int(cmd.action), unsigned(ex.code().value));
          }
          applied_ = cmd.serial;
        }
        auto retryAfter = std::chrono::seconds{1};
        try {
          retryAfter = Read();
          readFailed = false;
        } catch (winrt::hresult_error const &ex) {
          if (!readFailed)
            Wh_Log(L"Audio refresh failed: %08X", unsigned(ex.code().value));
          readFailed = true;
          {
            std::lock_guard lock(mutex_);
            snapshot_.applied = applied_;
          }
          if (publish_)
            publish_();
        }
        std::unique_lock lock(wake_->mutex);
        auto signalled = [&] { return stop_ || wake_->changed; };
        // Failed reads and endpoint activation may have no notification to
        // wake the worker again. Retry only until the audio state recovers.
        if (retryAfter.count())
          wake_->cv.wait_for(lock, retryAfter, signalled);
        else
          wake_->cv.wait(lock, signalled);
        wake_->changed = false;
      }
      enumerator_->UnregisterEndpointNotificationCallback(observer.get());
      observer = nullptr;
    } catch (winrt::hresult_error const &ex) {
      Wh_Log(L"Core Audio worker failed: %08X", unsigned(ex.code().value));
      if (publish_)
        publish_();
    } catch (...) {
      Wh_Log(L"Core Audio worker stopped unexpectedly");
      if (publish_)
        publish_();
    }
    if (master_ && volumeObserver_)
      master_->UnregisterControlChangeNotify(volumeObserver_.get());
    volumeObserver_ = nullptr;
    master_ = nullptr;
    UnbindInputVolume();
    inputVolumeId_.clear();
    enumerator_ = nullptr;
    if (apartment)
      winrt::uninit_apartment();
  }

public:
  Audio() = default;
  Audio(Audio const &) = delete;
  Audio &operator=(Audio const &) = delete;
  ~Audio() { Stop(); }
  void Start(std::function<void()> publish, bool inputVolumeEnabled = false) {
    publish_ = std::move(publish);
    {
      std::lock_guard lock(volumeFeed_->mutex);
      volumeFeed_->publish = publish_;
      volumeFeed_->active = true;
    }
    stop_ = false;
    inputVolumeEnabled_ = inputVolumeEnabled;
    worker_ = std::thread([this] { Run(); });
  }
  void Stop() {
    {
      std::lock_guard lock(volumeFeed_->mutex);
      volumeFeed_->active = false;
      volumeFeed_->publish = {};
    }
    {
      // Under the wake mutex, so the worker cannot miss it between its check
      // and its wait.
      std::lock_guard lock(wake_->mutex);
      stop_ = true;
    }
    wake_->cv.notify_one();
    if (worker_.joinable())
      worker_.join();
    publish_ = {};
  }
  unsigned long long Send(Command command) {
    command.serial = ++next_;
    auto serial = command.serial;
    {
      std::lock_guard lock(mutex_);
      commands_.push_back(std::move(command));
    }
    wake_->Signal();
    return serial;
  }
  void EnableInputVolume(bool enabled) {
    inputVolumeEnabled_ = enabled;
    wake_->Signal();
  }
  Snapshot Get() {
    Snapshot state;
    {
      std::lock_guard lock(mutex_);
      state = snapshot_;
    }
    {
      std::lock_guard lock(volumeFeed_->mutex);
      if (volumeFeed_->available && volumeFeed_->id == state.outputId) {
        state.master = volumeFeed_->value;
        state.muted = volumeFeed_->muted;
        state.masterAvailable = true;
      }
    }
    return state;
  }
};
} // namespace sound


// Lucide ISC assets are used for the mixer and the taskbar Ethernet icon.
// The two vertical sliders are shared by the Sound device settings buttons.
namespace sound {
inline PCWSTR IconMarkup(std::wstring_view name) {
  // Two switches distinguish Quick Settings from the Sound mixer.
  if (name == L"quick-settings")
    return LR"icon(
<Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2"
      Data="M6 3.5H18 A3.5 3.5 0 0 1 18 10.5H6 A3.5 3.5 0 0 1 6 3.5Z
            M6 13.5H18 A3.5 3.5 0 0 1 18 20.5H6 A3.5 3.5 0 0 1 6 13.5Z"/>
<Ellipse Canvas.Left="16.25" Canvas.Top="5.25" Width="3.5" Height="3.5"
         Fill="{ThemeResource SystemControlForegroundBaseHighBrush}"/>
<Ellipse Canvas.Left="4.25" Canvas.Top="15.25" Width="3.5" Height="3.5"
         Fill="{ThemeResource SystemControlForegroundBaseHighBrush}"/>
)icon";
  if (name == L"device-settings")
    return LR"icon(
<Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2"
      StrokeStartLineCap="Round" StrokeEndLineCap="Round"
      Data="M7 3V5 M7 11V21 M17 3V13 M17 19V21
            M7 6 A2 2 0 1 1 7 10 A2 2 0 1 1 7 6 Z
            M17 14 A2 2 0 1 1 17 18 A2 2 0 1 1 17 14 Z"/>
)icon";
  if (name == L"sliders-horizontal")
    return LR"icon(<Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M10 5H3"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M12 19H3"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M14 3v4"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M16 17v4"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M21 12h-9"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M21 19h-5"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M21 5h-7"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M8 10v4"/><Path Stroke="{ThemeResource SystemControlForegroundBaseHighBrush}" StrokeThickness="2" StrokeStartLineCap="Round" StrokeEndLineCap="Round" StrokeLineJoin="Round" Data="M8 12H3"/>)icon";
  return L"";
}
// Lucide ethernet-port (ISC), 24x24 grid, for the taskbar network icon.
// Polylines generated from the Lucide path; the "cut" variants leave a gap in
// the outline where the status badge sits (XAML has no masks), the badges are
// filled with EvenOdd holes. Stroke 1.5 on the 24 grid = 1 DIP at 16 DIP.
inline constexpr PCWSTR ethernetPort =
    L"M10,8 L10,9 M14,8 L14,9 M18,8 L18,9 M6,8 L6,9 M19,17 L18.7,17.02 18.31,17.12 17.95,17.29 "
    L"17.71,17.47 17.5,17.68 17.32,17.92 16.75,18.98 16.52,19.3 16.31,19.52 16.06,19.69 "
    L"15.89,19.79 15.61,19.9 15.32,19.97 15.02,20 8.92,20 8.53,19.94 8.24,19.85 7.97,19.72 "
    L"7.65,19.48 7.51,19.34 7.33,19.1 6.76,18.04 6.59,17.79 6.32,17.5 6,17.27 5.63,17.1 5.24,17.01 "
    L"5.04,17 3.94,17 3.65,16.97 3.45,16.92 3.17,16.82 2.82,16.62 2.53,16.35 2.4,16.2 2.24,15.95 "
    L"2.12,15.67 2.06,15.48 2,15.08 2,5.88 2.04,5.59 2.13,5.3 2.21,5.11 2.36,4.86 2.55,4.62 "
    L"2.69,4.49 2.85,4.36 3.11,4.21 3.39,4.1 3.58,4.04 3.98,4 20.08,4 20.38,4.04 20.67,4.11 "
    L"20.94,4.24 21.19,4.4 21.49,4.67 21.72,4.99 21.82,5.17 21.92,5.45 21.99,5.84 22,14.94 "
    L"21.97,15.34 21.9,15.63 21.83,15.82 21.63,16.16 21.36,16.46 21.13,16.65 20.96,16.75 "
    L"20.59,16.91 20.2,16.99 19,17 Z";
inline constexpr PCWSTR ethernetPortCutX =
    L"M10,8 L10,9 M14,8 L14,9 M18,8 L18,9 M6,8 L6,9 M11.32,20 L8.92,20 8.53,19.94 8.15,19.81 "
    L"7.97,19.72 7.73,19.54 7.45,19.26 7.28,19.01 6.65,17.87 6.4,17.57 6.08,17.32 5.73,17.14 "
    L"5.34,17.03 5.04,17 3.84,16.99 3.55,16.95 3.36,16.89 2.99,16.73 2.74,16.56 2.46,16.28 "
    L"2.24,15.95 2.12,15.67 2.06,15.48 2,15.08 2,5.88 2.04,5.59 2.09,5.39 2.25,5.03 2.42,4.78 "
    L"2.55,4.62 2.85,4.36 3.11,4.21 3.39,4.1 3.68,4.03 3.98,4 19.98,4 20.38,4.04 20.76,4.15 "
    L"20.94,4.24 21.19,4.4 21.35,4.52 21.55,4.74 21.72,4.99 21.82,5.17 21.92,5.45 21.98,5.74 "
    L"22,6.04 22,12.14";
inline constexpr PCWSTR ethernetPortCutWarn =
    L"M10,8 L10,9 M14,8 L14,9 M18,8 L18,9 M6,8 L6,9 M11.82,20 L8.92,20 8.53,19.94 8.24,19.85 "
    L"7.97,19.72 7.81,19.6 7.58,19.41 7.45,19.26 7.28,19.01 6.65,17.87 6.4,17.57 6.08,17.32 "
    L"5.73,17.14 5.34,17.03 5.04,17 3.84,16.99 3.55,16.95 3.36,16.89 2.99,16.73 2.74,16.56 "
    L"2.46,16.28 2.24,15.95 2.12,15.67 2.06,15.48 2,15.08 2,5.88 2.04,5.59 2.09,5.39 2.16,5.2 "
    L"2.3,4.94 2.42,4.78 2.62,4.55 2.85,4.36 3.02,4.26 3.2,4.17 3.48,4.07 3.78,4.01 4.08,4 19.98,4 "
    L"20.28,4.02 20.48,4.06 20.76,4.15 20.94,4.24 21.19,4.4 21.35,4.52 21.55,4.74 21.67,4.9 "
    L"21.82,5.17 21.89,5.35 21.97,5.64 21.99,5.84 22,14.34";
inline constexpr PCWSTR ethernetBadgeX =
    L"F0 M13.5,18.5 A5,5 0 1 1 23.5,18.5 A5,5 0 1 1 13.5,18.5 Z M19.42,16.45 L20.55,17.58 "
    L"L19.63,18.5 L20.55,19.42 L19.42,20.55 L18.5,19.63 L17.58,20.55 L16.45,19.42 L17.37,18.5 "
    L"L16.45,17.58 L17.58,16.45 L18.5,17.37 Z";
inline constexpr PCWSTR ethernetBadgeWarn =
    L"F0 M18.5,12.7 L24.1,22.8 L12.9,22.8 Z M17.8,16.1 L19.2,16.1 L19.05,19.6 L17.95,19.6 Z "
    L"M17.65,21.25 A0.85,0.85 0 1 1 19.35,21.25 A0.85,0.85 0 1 1 17.65,21.25 Z";
} // namespace sound

namespace native {
namespace X = winrt::Windows::UI::Xaml;
namespace C = X::Controls;
namespace P = C::Primitives;
namespace M = X::Media;
namespace D = X::Data;
using winrt::Windows::Foundation::IInspectable;
inline std::atomic<bool> stopping = false;
inline HMODULE module = nullptr;
struct ModSettings {
  std::vector<std::wstring> hidden;
  sound::SoundOptions sound;
  bool brightnessEnabled = true;
  bool hideMediaWidget = true;
  bool pillQuickTiles = true, pillSoundPickers = true;
  int quickActionRows = 3;
  sound::QuickShortcutSlots quickShortcuts{};
  bool quickSoundAccess = true, trayMiddleClickMute = true;
  bool separateTrayButtons = true;
  int volumeWheelStep = 2;
  bool altQuickMixer = true, altSoundMixer = true, altTrayVolume = true,
       altTrayEthernet = false, altQuickVolume = true, altSoundVolume = true,
       altAppUnmute = true, altSoundGear = true;
  bool operator==(ModSettings const &) const = default;
};
inline void ReadAlternativeIcons(ModSettings &settings, auto readInt) {
  settings.altQuickMixer = readInt(L"alternativeIcons.mixer.quick") != 0;
  settings.altSoundMixer = readInt(L"alternativeIcons.mixer.sound") != 0;
  settings.altTrayVolume = readInt(L"alternativeIcons.volume.taskbar") != 0;
  settings.altQuickVolume = readInt(L"alternativeIcons.volume.quick") != 0;
  settings.altSoundVolume = readInt(L"alternativeIcons.volume.sound") != 0;
  settings.altAppUnmute = readInt(L"alternativeIcons.volume.apps") != 0;
  settings.altTrayEthernet = readInt(L"alternativeIcons.ethernet.taskbar") != 0;
  settings.altSoundGear = readInt(L"alternativeIcons.gear.sound") != 0;
}
inline std::mutex settingsMutex;
inline ModSettings modSettings;
inline ModSettings SettingsSnapshot() {
  std::lock_guard lock(settingsMutex);
  return modSettings;
}
inline UINT volumePulseMessage = RegisterWindowMessageW(L"Windhawk.NativeSound.VolumePulse.1");
inline UINT soundShownMessage = RegisterWindowMessageW(L"Windhawk.NativeSound.SoundShown.1");
inline UINT soundDismissMessage = RegisterWindowMessageW(L"Windhawk.Refined.DismissSound.1");
inline UINT trayPageMessage = RegisterWindowMessageW(L"Windhawk.Refined.TrayPage.1");
inline constexpr WCHAR trayPageProperty[] = L"Windhawk.Refined.TrayPage.1";
inline constexpr WCHAR traySoundBounds[] = L"Windhawk.Refined.SoundHit.1";
inline constexpr WCHAR soundRequestProperty[] = L"Windhawk.NativeSound.SoundRequest.1";
inline constexpr WCHAR soundPageProperty[] = L"Windhawk.NativeSound.SoundPage.1";
inline constexpr UINT_PTR SoundRequestToken(ULONGLONG now, UINT_PTR sequence) {
  return static_cast<UINT_PTR>(now << 16) | (sequence & 0xffff);
}
inline constexpr bool SoundEventMatchesRequest(UINT_PTR token, DWORD shownAt) {
  // WinEvent timestamps wrap at 32 bits. A request only lives for 1.2 seconds.
  return static_cast<LONG>(shownAt - static_cast<DWORD>(token >> 16)) >= 0;
}
// Used only while unloading. Wait for the asynchronous operation itself,
// not an event set inside its delegate: the DLL must outlive the delegate's return.
inline bool DispatchCleanup(winrt::Windows::UI::Core::CoreDispatcher const &dispatcher,
                            std::function<void()> action) {
  if (!dispatcher)
    return false;
  try {
    if (dispatcher.HasThreadAccess()) {
      action();
      return true;
    }
    auto cleaned = std::make_shared<std::atomic<bool>>(false);
    auto operation = dispatcher.RunAsync(
        winrt::Windows::UI::Core::CoreDispatcherPriority::High,
        [action = std::move(action), cleaned] {
          try {
            action();
            *cleaned = true;
          } catch (...) {
            Wh_Log(L"UI shutdown cleanup: %08X", winrt::to_hresult());
          }
        });
    while (operation.Status() == winrt::Windows::Foundation::AsyncStatus::Started)
      Sleep(1);
    return operation.Status() == winrt::Windows::Foundation::AsyncStatus::Completed &&
           cleaned->load();
  } catch (...) {
    Wh_Log(L"UI shutdown dispatcher: %08X", winrt::to_hresult());
    return false;
  }
}
// Post only an integer message, never a callback or object pointer. Removing
// the subclass on unload makes any remaining queued notifications harmless.
struct VolumePulse {
  HWND window = nullptr;
  std::atomic<bool> active{true}, queued{false};
  explicit VolumePulse(HWND value) : window(value) {}
  void Post() {
    if (active && !queued.exchange(true))
      if (!window || !PostMessageW(window, volumePulseMessage, 0, 0))
        queued = false;
  }
};
inline X::FrameworkElement Icon(PCWSTR name, double size = 17, double stroke = 1.6) {
  std::wstring geometry = sound::IconMarkup(name);
  for (size_t at = 0; (at = geometry.find(L"StrokeThickness=\"2\"", at)) != geometry.npos;) {
    auto value = L"StrokeThickness=\"" + std::to_wstring(stroke) + L"\"";
    geometry.replace(at, 19, value);
    at += value.size();
  }
  auto icon =
      X::Markup::XamlReader::Load(
          L"<Viewbox xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' Width='" +
          std::to_wstring(size) + L"' Height='" + std::to_wstring(size) +
          L"' HorizontalAlignment='Center' VerticalAlignment='Center' "
          L"UseLayoutRounding='True'><Canvas Width='24' Height='24'>" +
          geometry + L"</Canvas></Viewbox>")
          .as<X::FrameworkElement>();
  return icon;
}
template <class F> X::FrameworkElement Find(X::DependencyObject const &root, F const &match) {
  if (!root)
    return nullptr;
  if (auto e = root.try_as<X::FrameworkElement>(); e && match(e))
    return e;
  for (int i = 0; i < M::VisualTreeHelper::GetChildrenCount(root); i++)
    if (auto e = Find(M::VisualTreeHelper::GetChild(root, i), match))
      return e;
  return nullptr;
}
inline X::FrameworkElement Named(X::DependencyObject const &root, PCWSTR name) {
  return Find(root, [&](auto const &e) { return e.Name() == name; });
}
inline X::FrameworkElement Parent(X::DependencyObject const &e) {
  return M::VisualTreeHelper::GetParent(e).try_as<X::FrameworkElement>();
}
inline std::wstring Class(IInspectable const &e) {
  return e ? std::wstring(winrt::get_class_name(e)) : L"";
}
inline IInspectable VolumeModel(C::Slider const &slider) {
  if (auto expression = slider.GetBindingExpression(P::RangeBase::ValueProperty())) {
    if (auto data = expression.DataItem())
      return data;
    if (auto source = expression.ParentBinding().Source())
      return source;
  }
  return slider.DataContext();
}
inline IInspectable Resource(X::FrameworkElement root, PCWSTR name) {
  auto key = winrt::box_value(name);
  for (auto e = root; e; e = Parent(e))
    if (e.Resources().HasKey(key))
      return e.Resources().Lookup(key);
  auto app = X::Application::Current();
  if (app && app.Resources().HasKey(key))
    return app.Resources().Lookup(key);
  return nullptr;
}
inline double FittedGlyphSize(X::FrameworkElement const &owner) {
  auto root = owner ? owner.XamlRoot() : nullptr;
  return sound::FittedGlyphSize(root ? root.RasterizationScale() : 1.);
}
// Use the shell's symbol font, with the same volume glyphs it uses in the tray.
// No SVG substitute or suppression of the native taskbar glyph is needed.
inline C::FontIcon SymbolGlyph(X::FrameworkElement const &owner, wchar_t code, double size = 16) {
  C::FontIcon icon;
  if (auto font = Resource(owner, L"SymbolThemeFontFamily").try_as<M::FontFamily>())
    icon.FontFamily(font);
  icon.Glyph(winrt::hstring(std::wstring(1, code)));
  icon.FontSize(size);
  icon.Width(size);
  icon.Height(size);
  icon.HorizontalAlignment(X::HorizontalAlignment::Center);
  icon.VerticalAlignment(X::VerticalAlignment::Center);
  icon.IsHitTestVisible(false);
  return icon;
}
// The microphone fills more of the symbol em box than the speaker. Match its
// visible size to the other row glyphs while preserving the native symbol font.
inline C::FontIcon MicrophoneGlyph(X::FrameworkElement const &owner, bool muted = false) {
  return SymbolGlyph(owner, muted ? 0xec54 : 0xe720, FittedGlyphSize(owner));
}
inline X::UIElement VolumeGlyph(X::FrameworkElement const &owner, int level, double size = 16) {
  auto active = SymbolGlyph(owner, level < 0 ? 0xe74f : 0xe992 + level, size);
  if (level < 0 || level == 3)
    return active;
  // The Windows symbol font provides the waves separately as VolumeBars.
  auto waves = SymbolGlyph(owner, 0xebc5, size);
  waves.Opacity(.35);
  C::Grid icon;
  icon.IsHitTestVisible(false);
  icon.Children().Append(waves);
  icon.Children().Append(active);
  return icon;
}
// Built in code: XamlReader::Load ran several times per Sound opening (pickers,
// input rows, master row), and parsed XAML stays registered with XAML Diagnostics.
inline C::Grid Grid(PCWSTR columns) {
  C::Grid grid;
  std::wstring s(columns);
  for (size_t a = 0; a < s.size();) {
    auto b = s.find(',', a);
    if (b == s.npos)
      b = s.size();
    auto part = s.substr(a, b - a);
    C::ColumnDefinition column;
    if (part == L"*")
      column.Width(X::GridLengthHelper::FromValueAndType(1, X::GridUnitType::Star));
    else if (part == L"Auto")
      column.Width(X::GridLengthHelper::Auto());
    else
      column.Width(X::GridLengthHelper::FromValueAndType(std::stod(part), X::GridUnitType::Pixel));
    grid.ColumnDefinitions().Append(column);
    a = b + 1;
  }
  return grid;
}
inline C::Button Button(X::FrameworkElement const &owner, PCWSTR name, PCWSTR glyph = nullptr) {
  C::Button b;
  b.Width(32);
  b.Height(32);
  b.MinWidth(0);
  b.MinHeight(0);
  b.Padding({0, 0, 0, 0});
  if (auto style = Resource(owner, L"IconButtonStyle").try_as<X::Style>())
    b.Style(style);
  X::Automation::AutomationProperties::SetName(b, name);
  C::ToolTipService::SetToolTip(b, winrt::box_value(name));
  if (glyph)
    b.Content(Icon(glyph));
  return b;
}
// Block divider colour: the Quick Settings tiles Border, whose bottom edge
// divides the tiles from the All settings block. Set by QuickPage, read by the
// Sound page; a binding follows theme changes.
inline winrt::weak_ref<C::Border> quickDivider;
inline C::Border QuickDivider() {
  auto b = quickDivider.get();
  if (!b)
    return nullptr;
  auto t = b.BorderThickness();
  return t.Bottom > 0 || t.Top > 0 ? b : nullptr;
}
inline D::Binding DividerBinding(C::Border const &source) {
  D::Binding binding;
  binding.Source(source);
  binding.Path(X::PropertyPath(L"BorderBrush"));
  binding.Mode(D::BindingMode::OneWay);
  return binding;
}
// Dark theme: every divider and slider rail looks like the line above All
// settings. An opaque grey would look wrong over a tinted wallpaper.
// Shown and not cloaked by DWM (the shell hides its panel windows by cloaking).
inline bool WindowShown(HWND window) {
  if (!window || !IsWindowVisible(window))
    return false;
  using Dwm = HRESULT(WINAPI *)(HWND, DWORD, void *, DWORD);
  static auto get = [] {
    auto dll = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    return dll ? reinterpret_cast<Dwm>(GetProcAddress(dll, "DwmGetWindowAttribute")) : nullptr;
  }();
  DWORD cloaked = 0;
  return !(get && SUCCEEDED(get(window, 14 /*DWMWA_CLOAKED*/, &cloaked, sizeof(cloaked))) &&
           cloaked);
}
inline bool DarkTheme(X::FrameworkElement const &e) {
  return e && e.ActualTheme() == X::ElementTheme::Dark;
}
// That line is the system DividerStrokeColorDefault (#15FFFFFF, white at 8.3%)
// over the tiles layer (#09FFFFFF).
inline M::Brush DarkDivider() {
  return M::SolidColorBrush(winrt::Windows::UI::Color{0x15, 0xFF, 0xFF, 0xFF});
}
// Lines drawn directly on the base acrylic (Quick Settings dark block, Sound
// footer: SV divider and rails) have no layer under them, so they use the
// composition of both: 1-(1-0.035)(1-0.082) = 0.114 (#1DFFFFFF).
inline M::Brush DarkBaseDivider() {
  return M::SolidColorBrush(winrt::Windows::UI::Color{0x1D, 0xFF, 0xFF, 0xFF});
}
// Light theme: the Quick Settings Border's stroke, or the system divider
// stroke before that Border is known.
inline void PaintDivider(X::Shapes::Shape const &shape, X::FrameworkElement const &owner,
                         bool onBase = true) {
  if (DarkTheme(owner)) {
    shape.Fill(onBase ? DarkBaseDivider() : DarkDivider());
    return;
  }
  if (auto source = QuickDivider()) {
    shape.SetBinding(X::Shapes::Shape::FillProperty(), DividerBinding(source));
    return;
  }
  if (auto brush = Resource(owner, L"DividerStrokeColorDefaultBrush").try_as<M::Brush>())
    shape.Fill(brush);
}
inline void PaintDivider(C::Border const &border, X::FrameworkElement const &owner) {
  if (DarkTheme(owner)) {
    border.BorderBrush(DarkDivider());
    return;
  }
  if (auto source = QuickDivider()) {
    border.SetBinding(C::Border::BorderBrushProperty(), DividerBinding(source));
    return;
  }
  if (auto brush = Resource(owner, L"DividerStrokeColorDefaultBrush").try_as<M::Brush>())
    border.BorderBrush(brush);
}
inline void PaintDivider(C::StackPanel const &panel, X::FrameworkElement const &owner) {
  if (DarkTheme(owner)) {
    panel.BorderBrush(DarkDivider());
    return;
  }
  if (auto brush = Resource(owner, L"DividerStrokeColorDefaultBrush").try_as<M::Brush>())
    panel.BorderBrush(brush);
}
// The 38 DIP row step in whole pixels for the current scale (100%: 38,
// 125%: 48, 150%: 57). Fixed DIP values tuned for one scale land on different
// pixel steps at another.
inline double StepPx(double scale) { return std::ceil(38 * scale - 1e-6); }
// Restores the binding, not just the value it happened to produce.
struct Journal {
  std::vector<std::function<void()>> undo;
  std::set<std::pair<void *, void *>> saved;
  void Save(X::DependencyObject const &object, X::DependencyProperty const &property) {
    auto key = std::make_pair(winrt::get_abi(object), winrt::get_abi(property));
    if (!saved.insert(key).second)
      return;
    auto value = object.ReadLocalValue(property);
    D::BindingBase binding{nullptr};
    if (auto e = object.try_as<X::FrameworkElement>())
      if (auto expression = e.GetBindingExpression(property))
        binding = expression.ParentBinding();
    undo.push_back([object, property, value, binding] {
      if (binding)
        D::BindingOperations::SetBinding(object, property, binding);
      else if (value == X::DependencyProperty::UnsetValue())
        object.ClearValue(property);
      else
        object.SetValue(property, value);
    });
  }
  void Restore() {
    for (auto it = undo.rbegin(); it != undo.rend(); ++it)
      try {
        (*it)();
      } catch (...) {
        Wh_Log(L"Native restoration: 0x%08X", winrt::to_hresult());
      }
    undo.clear();
    saved.clear();
  }
  ~Journal() { Restore(); }
};
// Members are looked up once per (type, name): the shell's metadata provider was
// asked for the type and member on every read, hundreds of times per opening.
[[clang::no_destroy]] inline thread_local
    std::optional<std::map<std::wstring, X::Markup::IXamlMember>> modelMembers;
inline X::Markup::IXamlMember ModelMember(IInspectable const &model, PCWSTR name) {
  try {
    if (!model)
      return nullptr;
    auto key = Class(model) + L"|" + name;
    auto &members = modelMembers ? *modelMembers : modelMembers.emplace();
    if (auto it = members.find(key); it != members.end())
      return it->second;
    X::Markup::IXamlMember member{nullptr};
    if (auto provider = X::Application::Current().try_as<X::Markup::IXamlMetadataProvider>())
      if (auto type = provider.GetXamlType(winrt::hstring(Class(model))))
        member = type.GetMember(name);
    members[key] = member;
    return member;
  } catch (...) {
  }
  return nullptr;
}
inline IInspectable ModelValue(IInspectable const &model, PCWSTR name) {
  if (!model)
    return nullptr;
  try {
    if (auto p = model.try_as<D::ICustomPropertyProvider>())
      if (auto v = p.GetCustomProperty(name); v && v.CanRead())
        return v.GetValue(model);
    if (auto member = ModelMember(model, name))
      return member.GetValue(model);
  } catch (...) {
  }
  return nullptr;
}
inline IInspectable NumberLike(IInspectable const &current, double number) {
  auto value = current.try_as<winrt::Windows::Foundation::IPropertyValue>();
  if (!value)
    return nullptr;
  using T = winrt::Windows::Foundation::PropertyType;
  switch (value.Type()) {
  case T::Int32:
    return winrt::box_value(int32_t(std::round(number)));
  case T::UInt32:
    return winrt::box_value(uint32_t(std::round(number)));
  case T::Single:
    return winrt::box_value(float(number));
  case T::Double:
    return winrt::box_value(number);
  default:
    return nullptr;
  }
}
inline bool SetNumber(IInspectable const &model, PCWSTR name, double number) {
  auto next = NumberLike(ModelValue(model, name), number);
  if (!next)
    return false;
  if (auto provider = model.try_as<D::ICustomPropertyProvider>())
    if (auto member = provider.GetCustomProperty(name); member && member.CanWrite()) {
      member.SetValue(model, next);
      return true;
    }
  if (auto member = ModelMember(model, name); member && !member.IsReadOnly()) {
    member.SetValue(model, next);
    return true;
  }
  return false;
}
// Let the shell's binding resolver access its model, including private XAML
// property adapters. The displayed Slider and its Binding are never assigned.
struct NumberRelay : winrt::implements<NumberRelay, D::IValueConverter> {
  double wanted;
  bool read = false, wrote = false;
  IInspectable original{nullptr};
  D::IValueConverter converter{nullptr};
  IInspectable parameter{nullptr};
  winrt::hstring language;
  NumberRelay(double value, D::Binding const &binding)
      : wanted(value), converter(binding.Converter()), parameter(binding.ConverterParameter()),
        language(binding.ConverterLanguage()) {}
  IInspectable Convert(IInspectable const &value, X::Interop::TypeName const &,
                       IInspectable const &, winrt::hstring const &) {
    original = value;
    read = true;
    return winrt::box_value(wanted);
  }
  IInspectable ConvertBack(IInspectable const &, X::Interop::TypeName const &type,
                           IInspectable const &, winrt::hstring const &lang) {
    auto value = converter ? converter.ConvertBack(winrt::box_value(wanted), type, parameter,
                                                   language.empty() ? lang : language)
                           : NumberLike(original, wanted);
    wrote = bool(value);
    return value;
  }
};
inline bool SendBoundNumber(C::Slider const &target, IInspectable const &model, double number) {
  auto original = target.GetBindingExpression(P::RangeBase::ValueProperty());
  if (!original || !model)
    return false;
  auto parent = original.ParentBinding();
  if (parent.Mode() != D::BindingMode::TwoWay)
    return false;
  C::Slider proxy;
  proxy.Minimum(target.Minimum());
  proxy.Maximum(target.Maximum());
  auto relay = winrt::make_self<NumberRelay>(number, parent);
  D::Binding binding;
  binding.Source(model);
  binding.Path(parent.Path());
  binding.Mode(D::BindingMode::TwoWay);
  binding.UpdateSourceTrigger(D::UpdateSourceTrigger::Explicit);
  binding.Converter(*relay);
  proxy.SetBinding(P::RangeBase::ValueProperty(), binding);
  try {
    if (relay->read && (relay->converter || NumberLike(relay->original, number)))
      if (auto expression = proxy.GetBindingExpression(P::RangeBase::ValueProperty()))
        expression.UpdateSource();
  } catch (...) {
    proxy.ClearValue(P::RangeBase::ValueProperty());
    throw;
  }
  proxy.ClearValue(P::RangeBase::ValueProperty());
  return relay->wrote && target.GetBindingExpression(P::RangeBase::ValueProperty()) == original;
}
inline std::wstring String(IInspectable const &value) {
  if (!value)
    return {};
  if (auto p = value.try_as<winrt::Windows::Foundation::IPropertyValue>();
      p && p.Type() == winrt::Windows::Foundation::PropertyType::String)
    return std::wstring(p.GetString());
  return {};
}
} // namespace native



#include <winrt/Microsoft.UI.Xaml.Controls.h>
namespace native {
namespace U = winrt::Microsoft::UI::Xaml::Controls;
// Exact system Lottie asset: no SVG replacement or authored volume animation.
inline winrt::Windows::Foundation::IActivationFactory NativeFactory(PCWSTR type, HMODULE module) {
  using Get = HRESULT(WINAPI *)(void *, void **);
  auto get = reinterpret_cast<Get>(GetProcAddress(module, "DllGetActivationFactory"));
  if (!get)
    throw winrt::hresult_error(E_NOINTERFACE);
  winrt::Windows::Foundation::IActivationFactory factory{nullptr};
  winrt::hstring name(type);
  winrt::check_hresult(get(winrt::get_abi(name), winrt::put_abi(factory)));
  return factory;
}
inline U::IAnimatedVisualSource2 NativeSource(PCWSTR type) {
  auto module = GetModuleHandleW(L"ControlCenter.dll");
  // One process-lifetime system resource load, reused on later mod reloads.
  // Composition can retain the native visual after its XAML owner is removed.
  if (!module)
    module = LoadLibraryExW(L"ControlCenter.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!module)
    winrt::throw_last_error();
  return NativeFactory(type, module)
      .ActivateInstance<IInspectable>()
      .as<U::IAnimatedVisualSource2>();
}
inline U::IAnimatedVisualSource2 NativeVolumeSource() {
  return NativeSource(L"ControlCenter.QA_Volume");
}
inline winrt::Windows::Foundation::IActivationFactory NativeAnimatedFactory() {
  try {
    return winrt::get_activation_factory<U::AnimatedIcon>();
  } catch (...) {
    auto module = GetModuleHandleW(L"Microsoft.UI.Xaml.dll");
    if (!module)
      throw;
    return NativeFactory(L"Microsoft.UI.Xaml.Controls.AnimatedIcon", module);
  }
}
// The same 16 DIP QA_Volume is used in the panels and the separate tray
// button. Use the owner's DPI even before the icon enters the visual tree.
// Translate only the drawing, leaving layout and the hit target unchanged.
inline void CenterSpeaker(X::FrameworkElement const &visual, X::FrameworkElement const &owner,
                          std::wstring_view marker) {
  namespace A = X::Media::Animation;
  auto root = owner.XamlRoot();
  double offset = sound::SpeakerOffset(marker, root ? root.RasterizationScale() : 1.);
  auto shift = visual.RenderTransform().try_as<M::TranslateTransform>();
  if (!shift) {
    shift = M::TranslateTransform();
    shift.X(offset);
    visual.RenderTransform(shift);
    return;
  }
  auto from = shift.X();
  if (from == offset)
    return;
  shift.X(offset);
  if (!visual.IsLoaded() || !winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled())
    return;
  A::DoubleAnimation move;
  move.From(from);
  move.To(offset);
  move.Duration(X::DurationHelper::FromTimeSpan(std::chrono::milliseconds(160)));
  move.FillBehavior(A::FillBehavior::Stop);
  A::QuadraticEase ease;
  ease.EasingMode(A::EasingMode::EaseOut);
  move.EasingFunction(ease);
  A::Storyboard::SetTarget(move, visual);
  A::Storyboard::SetTargetProperty(move, L"(UIElement.RenderTransform).(TranslateTransform.X)");
  A::Storyboard animation;
  animation.Children().Append(move);
  animation.Begin();
}

// AnimatedIcon queues a state change that arrives during a transition and
// plays it after the current one, so quick presses of a volume button played
// the earlier animations in turn. A change during a transition starts fresh: a
// new AnimatedIcon (same system QA_Volume asset) is put into the host showing
// the previous target state, and on load it gets the new state, so only the
// latest transition plays; the old icon is removed then.
class AnimatedVolume {
  U::AnimatedIcon icon_{nullptr};
  C::Grid host_{nullptr};
  U::IAnimatedIconStatics statics_{nullptr};
  winrt::Windows::Foundation::IActivationFactory factory_{nullptr};
  std::wstring state_;
  int64_t stateToken_ = 0;
  bool reapplying_ = false;
  ULONGLONG changedAt_ = 0;
  winrt::event_token loadedToken_{}, lostToken_{};
  U::AnimatedIcon loading_{nullptr};
  double glyphSize_ = 16;
  static constexpr ULONGLONG transitionMs = 700; // QA_Volume transitions are shorter
  U::AnimatedIcon Make() {
    auto source = NativeVolumeSource();
    IInspectable inner{nullptr};
    auto icon = factory_.as<U::IAnimatedIconFactory>().CreateInstance(nullptr, inner);
    // Keep the requested geometry when rebuilding the native animation.
    icon.Source(source);
    icon.Width(glyphSize_);
    icon.Height(glyphSize_);
    icon.MirroredWhenRightToLeft(false);
    icon.HorizontalAlignment(X::HorizontalAlignment::Center);
    icon.VerticalAlignment(X::VerticalAlignment::Center);
    icon.IsHitTestVisible(false);
    if (!source.Markers().HasKey(L"MuteToVolume_01_End"))
      throw winrt::hresult_error(E_NOTIMPL, L"Unknown native volume markers");
    return icon;
  }
  // Hovering the SV button still switched the glyph to Mute with the Grid
  // isolation: whoever writes AnimatedIcon.State on the icon (QA_Volume has
  // no PointerOver/Normal states), the volume state set by Update() wins.
  void Watch() {
    if (icon_)
      stateToken_ = icon_.RegisterPropertyChangedCallback(
          statics_.StateProperty(),
          [this](X::DependencyObject const &, X::DependencyProperty const &) { Reapply(); });
  }
  void Unwatch() {
    if (icon_ && stateToken_)
      try {
        icon_.UnregisterPropertyChangedCallback(statics_.StateProperty(), stateToken_);
      } catch (...) {
      }
    stateToken_ = 0;
  }
  void SetOn(U::AnimatedIcon const &icon, std::wstring const &state) {
    reapplying_ = true;
    try {
      statics_.SetState(icon, state);
    } catch (...) {
      reapplying_ = false;
      throw;
    }
    reapplying_ = false;
  }
  void Fresh(std::wstring const &from) {
    auto next = Make();
    SetOn(next, from);
    if (loading_) {
      try {
        loading_.Loaded(loadedToken_);
      } catch (...) {
      }
    }
    Unwatch();
    icon_ = next;
    Watch();
    // The previous icon stays until the new one is loaded, so no frame is empty.
    auto weakHost = winrt::make_weak(host_);
    loading_ = next;
    loadedToken_ = next.Loaded([this, weakHost](IInspectable const &sender, auto &&) {
      try {
        auto icon = sender.as<U::AnimatedIcon>();
        icon.Loaded(loadedToken_);
        if (loading_ == icon)
          loading_ = nullptr;
        if (icon == icon_ && !state_.empty())
          SetOn(icon, state_);
        if (auto h = weakHost.get())
          for (int32_t k = int32_t(h.Children().Size()) - 1; k >= 0; k--) {
            auto child = h.Children().GetAt(uint32_t(k)).try_as<U::AnimatedIcon>();
            if (!child || child != icon_)
              h.Children().RemoveAt(uint32_t(k));
          }
      } catch (...) {
      }
    });
    host_.Children().Append(next);
  }

public:
  explicit AnimatedVolume(double glyphSize = 16) : glyphSize_(glyphSize) {
    factory_ = NativeAnimatedFactory();
    statics_ = factory_.as<U::IAnimatedIconStatics>();
    icon_ = Make();
    Watch();
    // AnimatedIcon also follows AnimatedIcon.State set on its parent: a button
    // template sets "PointerOver"/"Pressed" there. QA_Volume has no such states,
    // so hovering the SV button left the glyph in its Mute frame. A plain Grid as
    // the direct parent keeps the state set only by Update().
    host_ = C::Grid();
    host_.IsHitTestVisible(false);
    host_.HorizontalAlignment(X::HorizontalAlignment::Center);
    host_.VerticalAlignment(X::VerticalAlignment::Center);
    host_.Children().Append(icon_);
    // After the graphics device was lost (display off and on, sleep) the
    // Lottie picture comes back on its first frame (the Mute pose) while
    // State keeps its value, so the icon is rebuilt at its current state.
    try {
      lostToken_ = M::CompositionTarget::SurfaceContentsLost([this](auto &&, auto &&) { Redraw(); });
    } catch (...) {
    }
  }
  AnimatedVolume(AnimatedVolume const &) = delete;
  AnimatedVolume &operator=(AnimatedVolume const &) = delete;
  ~AnimatedVolume() {
    if (lostToken_)
      try {
        M::CompositionTarget::SurfaceContentsLost(lostToken_);
      } catch (...) {
      }
    Unwatch();
    if (loading_)
      try {
        loading_.Loaded(loadedToken_);
      } catch (...) {
      }
  }
  void Reapply() {
    if (reapplying_ || state_.empty() || !icon_)
      return;
    try {
      auto now = std::wstring(statics_.GetState(icon_));
      if (now == state_)
        return;
      SetOn(icon_, state_);
    } catch (...) {
    }
  }
  // A fresh icon showing the current state, without a transition.
  void Redraw() {
    if (state_.empty() || !host_ || !host_.IsLoaded())
      return;
    try {
      Fresh(state_);
    } catch (...) {
      Wh_Log(L"VolumeIconRedrawError %08X", winrt::to_hresult());
    }
  }
  void SetSize(double size) {
    if (glyphSize_ == size)
      return;
    glyphSize_ = size;
    // Fresh can keep the previous icon until its replacement has loaded.
    for (auto const &child : host_.Children())
      if (auto icon = child.try_as<U::AnimatedIcon>()) {
        icon.Width(size);
        icon.Height(size);
      }
  }
  // Always the isolating Grid (the icon inside it is replaced).
  X::FrameworkElement Isolated() { return host_; }
  void Update(float value, bool muted, X::FrameworkElement const &centerIn = nullptr,
              bool presenting = false) {
    std::wstring state = sound::VolumeState(value, muted);
    if (!presenting && state_ == state)
      return;
    if (centerIn) {
      try {
        CenterSpeaker(host_, centerIn, state);
      } catch (...) {
        Wh_Log(L"Volume glyph centering: %08X", winrt::to_hresult());
      }
    }
    auto previous = state_;
    state_ = state;
    // The QS toggle can keep its state while the recycled visual returns
    // to the first (muted) frame. Restore the current pose without replaying
    // a transition from the previous opening. Keep the button and host intact.
    if (presenting && !previous.empty() && host_.IsLoaded()) {
      if (!loading_)
        Redraw();
      return;
    }
    auto now = GetTickCount64();
    bool playing = !previous.empty() && now - changedAt_ < transitionMs;
    changedAt_ = now;
    if (playing && host_ && host_.IsLoaded()) {
      try {
        Fresh(previous);
        return;
      } catch (...) {
        Wh_Log(L"VolumeIconFreshError %08X", winrt::to_hresult());
      }
    }
    if (loading_)
      return; // the loading icon takes state_ when it is loaded
    SetOn(icon_, state);
  }
};
} // namespace native



namespace native {
namespace slider_tooltip {
inline std::mutex ownersMutex;
inline std::map<void *, size_t> owners;
// Keys are IPointerEventHandler interface pointers, not IInspectable pointers.
// Each helper pins the original Windows delegate until its entry is removed.
inline std::map<void *, size_t> enteredHandlers;
inline thread_local bool immediate = false;
using AddEntered = HRESULT(WINAPI *)(void *, void *, winrt::event_token *);
using InvokeEntered = HRESULT(WINAPI *)(void *, void *, void *);
using Parameters = decltype(&SystemParametersInfoW);
inline AddEntered originalAdd = nullptr;
inline InvokeEntered originalInvoke = nullptr;
inline Parameters originalParameters = nullptr;
inline void *addTarget = nullptr, *invokeTarget = nullptr;
inline std::mutex installMutex;
inline bool baseAttempted = false, baseReady = false, invokeReady = false;
struct ImmediateScope {
  bool previous = immediate;
  explicit ImmediateScope(bool enabled) { immediate = enabled; }
  ~ImmediateScope() { immediate = previous; }
};
struct Capture {
  void *owner;
  X::Input::PointerEventHandler handler{nullptr};
};
inline thread_local Capture *capture = nullptr;
inline bool WindowsTarget(void *address) {
  HMODULE module = nullptr;
  return address && GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                      reinterpret_cast<LPCWSTR>(address), &module) &&
         module == GetModuleHandleW(L"Windows.UI.Xaml.dll");
}
inline bool Owns(void *owner) noexcept {
  if (!owner || stopping)
    return false;
  try {
    winrt::com_ptr<::IUnknown> identity;
    if (FAILED(static_cast<::IUnknown *>(owner)->QueryInterface(IID_IUnknown, identity.put_void())))
      return false;
    std::lock_guard lock(ownersMutex);
    return owners.contains(identity.get());
  } catch (...) {
    return false;
  }
}
inline BOOL WINAPI ParametersInfo(UINT action, UINT value, PVOID output, UINT flags) {
  auto result = originalParameters(action, value, output, flags);
  // Change only this query's result, never the system hover-time setting.
  if (result && action == SPI_GETMOUSEHOVERTIME && output && immediate && !stopping)
    *static_cast<UINT *>(output) = 0;
  return result;
}
inline HRESULT WINAPI AddPointerEntered(void *self, void *handler, winrt::event_token *token) {
  auto result = originalAdd(self, handler, token);
  // Observe the native registration unchanged. Windows never receives a
  // replacement COM delegate implemented in this mod.
  if (SUCCEEDED(result) && capture && handler && !stopping)
    try {
      winrt::com_ptr<::IUnknown> identity;
      if (SUCCEEDED(static_cast<::IUnknown *>(self)->QueryInterface(IID_IUnknown, identity.put_void())) &&
          identity.get() == capture->owner && WindowsTarget((*static_cast<void ***>(handler))[3]))
        winrt::copy_from_abi(capture->handler, handler);
    } catch (...) {
      // Registration already succeeded. Cosmetic capture failure is harmless.
    }
  return result;
}
inline HRESULT WINAPI InvokeNativeEntered(void *self, void *sender, void *args) {
  bool registered = false, mouse = false;
  {
    std::lock_guard lock(ownersMutex);
    registered = enteredHandlers.contains(self);
  }
  if (registered && Owns(sender) && args)
    try {
      auto const &event = *reinterpret_cast<X::Input::PointerRoutedEventArgs const *>(&args);
      auto pointer = event.Pointer();
      mouse = pointer && pointer.PointerDeviceType() ==
                             winrt::Windows::Devices::Input::PointerDeviceType::Mouse;
    } catch (...) {
    }
  // The target may be shared by other native static pointer handlers. Nested
  // foreign handlers must replace the scope with false, not inherit true.
  ImmediateScope scope(mouse);
  return originalInvoke(self, sender, args);
}
inline bool EnsureBaseHooks(X::FrameworkElement const &thumb) {
  auto element = thumb.as<X::IUIElement>();
  // Stable IUIElement WinRT ABI, including IUnknown and IInspectable methods.
  auto target = (*reinterpret_cast<void ***>(winrt::get_abi(element)))[63];
  std::lock_guard lock(installMutex);
  if (stopping)
    return false;
  if (baseAttempted)
    return baseReady && target == addTarget;
  baseAttempted = true;
  if (!WindowsTarget(target))
    return false;
  auto parameters = reinterpret_cast<Parameters>(
      GetProcAddress(GetModuleHandleW(L"user32.dll"), "SystemParametersInfoW"));
  if (!parameters)
    return false;
  addTarget = target;
  baseReady = WindhawkUtils::SetFunctionHook(parameters, ParametersInfo, &originalParameters) &&
              WindhawkUtils::SetFunctionHook(reinterpret_cast<AddEntered>(target),
                                             AddPointerEntered, &originalAdd) &&
              Wh_ApplyHookOperations();
  return baseReady;
}
inline bool EnsureInvokeHook(X::Input::PointerEventHandler const &handler) {
  auto target = (*reinterpret_cast<void ***>(winrt::get_abi(handler)))[3];
  std::lock_guard lock(installMutex);
  if (stopping || !baseReady)
    return false;
  if (invokeTarget)
    return invokeReady && target == invokeTarget;
  if (!WindowsTarget(target))
    return false;
  invokeTarget = target;
  invokeReady = WindhawkUtils::SetFunctionHook(reinterpret_cast<InvokeEntered>(target),
                                             InvokeNativeEntered, &originalInvoke) &&
                Wh_ApplyHookOperations();
  if (invokeReady)
    Wh_Log(L"Native slider tooltip vtable hooks ready");
  return invokeReady;
}
inline X::Input::PointerEventHandler CaptureRegisteredEntered(X::FrameworkElement const &thumb) {
  auto identity = thumb.as<::IUnknown>();
  auto original = C::ToolTipService::GetToolTip(thumb);
  Capture current{identity.get()};
  struct Scope {
    Capture *previous = capture;
    explicit Scope(Capture &value) { capture = &value; }
    ~Scope() { capture = previous; }
  };
  {
    Scope scope(current);
    Journal attached;
    auto property = C::ToolTipService::ToolTipProperty();
    attached.Save(thumb, property);
    // Restore the exact local value or binding, not merely its current value.
    // This re-registers the same Windows-owned tooltip and native callbacks.
    C::ToolTipService::SetToolTip(thumb, nullptr);
    attached.Restore();
  }
  if (C::ToolTipService::GetToolTip(thumb) != original)
    return nullptr;
  return current.handler;
}
inline X::Input::PointerEventHandler CaptureNativeEntered(X::FrameworkElement const &thumb) {
  if (!EnsureBaseHooks(thumb))
    return nullptr;
  auto handler = CaptureRegisteredEntered(thumb);
  return handler && EnsureInvokeHook(handler) ? handler : nullptr;
}
} // namespace slider_tooltip

// Keep the tooltip owned by the native thumb: its template, value binding and
// opening/closing animations remain under Windows control.
struct NativeSliderToolTip : std::enable_shared_from_this<NativeSliderToolTip> {
  winrt::weak_ref<C::Slider> slider;
  C::ToolTip tip{nullptr};
  winrt::weak_ref<X::FrameworkElement> thumbElement;
  winrt::com_ptr<::IUnknown> thumbIdentity;
  X::Input::PointerEventHandler nativeEntered{nullptr};
  Journal properties;
  Journal background;
  X::FrameworkElement::Loaded_revoker loaded;
  X::FrameworkElement::LayoutUpdated_revoker layout;
  C::ToolTip::Opened_revoker opened;
  X::FrameworkElement::ActualThemeChanged_revoker themeChanged;
  bool stopped = false, refreshing = false;
  explicit NativeSliderToolTip(C::Slider const &owner) : slider(winrt::make_weak(owner)) {}
  void Material() {
    if (stopped || !tip)
      return;
    // Resolve the original theme value again, including high-contrast brushes.
    background.Restore();
    auto source = tip.Background().try_as<M::AcrylicBrush>();
    if (!source)
      return;
    // Theme brushes can be shared across islands/popups. Each tooltip owns its
    // copy; change only the backdrop source and keep Windows' tint/fallback.
    M::AcrylicBrush brush;
    brush.TintColor(source.TintColor());
    brush.TintOpacity(source.TintOpacity());
    brush.TintLuminosityOpacity(source.TintLuminosityOpacity());
    brush.FallbackColor(source.FallbackColor());
    brush.AlwaysUseFallback(source.AlwaysUseFallback());
    brush.Opacity(source.Opacity());
    brush.BackgroundSource(M::AcrylicBackgroundSource::HostBackdrop);
    background.Save(tip, C::Control::BackgroundProperty());
    tip.Background(brush);
  }
  void Fit() {
    if (stopped || !tip)
      return;
    properties.Save(tip, C::Control::FontSizeProperty());
    properties.Save(tip, C::Control::PaddingProperty());
    properties.Save(tip, C::ToolTip::VerticalOffsetProperty());
    tip.FontSize(12);
    tip.Padding({6, 2, 6, 2});
    // A non-local offset is replaced by the larger mouse/touch default.
    // Keep a small gap above the thumb, below the larger system default.
    tip.VerticalOffset(4);
    // Slider supplies its own TextBlock with a local font size, so changing
    // ToolTip.FontSize alone does not resize the displayed value.
    if (auto text = tip.Content().try_as<C::TextBlock>()) {
      properties.Save(text, C::TextBlock::FontSizeProperty());
      text.FontSize(12);
    }
    Material();
  }
  void Detach() {
    opened.revoke();
    themeChanged.revoke();
    if (nativeEntered) {
      {
        std::lock_guard lock(slider_tooltip::ownersMutex);
        auto it = slider_tooltip::enteredHandlers.find(winrt::get_abi(nativeEntered));
        if (it != slider_tooltip::enteredHandlers.end() && --it->second == 0)
          slider_tooltip::enteredHandlers.erase(it);
      }
      nativeEntered = nullptr;
    }
    if (thumbIdentity) {
      {
        std::lock_guard lock(slider_tooltip::ownersMutex);
        auto it = slider_tooltip::owners.find(thumbIdentity.get());
        if (it != slider_tooltip::owners.end() && --it->second == 0)
          slider_tooltip::owners.erase(it);
      }
      thumbIdentity = nullptr;
    }
    background.Restore();
    properties.Restore();
    tip = nullptr;
    thumbElement = {};
  }
  void CheckTemplate() {
    if (stopped)
      return;
    auto owner = slider.get();
    if (!owner || !owner.IsLoaded())
      return;
    auto thumb = thumbElement.get();
    if (!thumb || !thumb.IsLoaded() || C::ToolTipService::GetToolTip(thumb) != tip)
      Refresh();
  }
  void Refresh() {
    if (stopped || refreshing)
      return;
    refreshing = true;
    struct Reset {
      bool &value;
      ~Reset() { value = false; }
    } reset{refreshing};
    auto owner = slider.get();
    if (!owner)
      return;
    auto thumb = Named(owner, L"HorizontalThumb");
    auto next = thumb ? C::ToolTipService::GetToolTip(thumb).try_as<C::ToolTip>() : nullptr;
    winrt::com_ptr<::IUnknown> nextIdentity;
    if (next)
      nextIdentity = thumb.as<::IUnknown>();
    if (tip != next || thumbIdentity != nextIdentity) {
      Detach();
      tip = next;
      if (tip) {
        thumbIdentity = std::move(nextIdentity);
        {
          std::lock_guard lock(slider_tooltip::ownersMutex);
          ++slider_tooltip::owners[thumbIdentity.get()];
        }
        try {
          nativeEntered = slider_tooltip::CaptureNativeEntered(thumb);
        } catch (...) {
          Wh_Log(L"Native slider tooltip hover setup: %08X", winrt::to_hresult());
        }
        if (stopped)
          return;
        if (nativeEntered) {
          std::lock_guard lock(slider_tooltip::ownersMutex);
          ++slider_tooltip::enteredHandlers[winrt::get_abi(nativeEntered)];
        }
        auto weak = weak_from_this();
        opened = tip.Opened(winrt::auto_revoke, [weak](auto &&, auto &&) {
          try {
            if (auto self = weak.lock())
              self->Fit();
          } catch (...) {
            Wh_Log(L"Native slider tooltip: %08X", winrt::to_hresult());
          }
        });
        themeChanged = tip.ActualThemeChanged(winrt::auto_revoke, [weak](auto &&, auto &&) {
          try {
            if (auto self = weak.lock())
              self->Material();
          } catch (...) {
            Wh_Log(L"Native slider tooltip theme: %08X", winrt::to_hresult());
          }
        });
      }
    }
    thumbElement = winrt::make_weak(thumb);
    Fit();
  }
  void Stop() {
    if (stopped)
      return;
    stopped = true;
    layout.revoke();
    loaded.revoke();
    Detach();
    slider = {};
  }
  ~NativeSliderToolTip() { Stop(); }
};

// Keep this handle with the page's event revokers, independently of its
// property journal: Abandon discards property undo but must stop callbacks.
[[nodiscard]] inline std::shared_ptr<NativeSliderToolTip>
UseNativeSliderToolTip(C::Slider const &slider, Journal &journal) {
  journal.Save(slider, C::Slider::IsThumbToolTipEnabledProperty());
  slider.IsThumbToolTipEnabled(true);
  auto state = std::make_shared<NativeSliderToolTip>(slider);
  auto weak = std::weak_ptr(state);
  state->loaded = slider.Loaded(winrt::auto_revoke, [weak](auto &&, auto &&) {
    try {
      if (auto state = weak.lock())
        state->Refresh();
    } catch (...) {
      Wh_Log(L"Native slider tooltip: %08X", winrt::to_hresult());
    }
  });
  state->layout = slider.LayoutUpdated(winrt::auto_revoke, [weak](auto &&, auto &&) {
    try {
      if (auto state = weak.lock())
        state->CheckTemplate();
    } catch (...) {
      Wh_Log(L"Native slider tooltip template: %08X", winrt::to_hresult());
    }
  });
  slider.ApplyTemplate();
  state->Refresh();
  return state;
}

inline void ListenVolumeWheel(C::Slider const &slider, X::Input::PointerEventHandler const &callback,
                              std::vector<std::function<void()>> &revoke) {
  auto event = X::UIElement::PointerWheelChangedEvent();
  auto handler = winrt::box_value(callback);
  slider.AddHandler(event, handler, true);
  revoke.push_back([slider, event, handler] { slider.RemoveHandler(event, handler); });
}

// Thin slider look shared by the Sound page and Quick Settings:
// 1 DIP rail, 4 DIP value bar with rounded ends, thumb invisible until hover,
// drag or keyboard focus. The rail and the bar run from the thumb centre at 0
// to the thumb centre at 100, so the bar always ends under the (hidden) thumb
// and 100 fills the whole line; the caller widens the Slider by half a thumb
// on each side through the margin. Native template parts, states, Fill brushes
// and bindings are kept; everything is journaled.
struct SliderLook {
  Journal &journal;
  std::vector<std::function<void()>> &revoke;
  std::set<void *> &seen;
  bool onBase =
      true; // rail on the base acrylic (QS dark block, SV), not on the Sound content layer
  void Set(X::DependencyObject const &object, X::DependencyProperty const &property,
           IInspectable const &value) {
    journal.Save(object, property);
    object.SetValue(property, value);
  }
  template <class R> void Keep(R &&r) {
    auto revoker = std::make_shared<std::decay_t<R>>(std::forward<R>(r));
    revoke.push_back([revoker] { revoker->revoke(); });
  }
  // 32 DIP control with the rail centred: the native template is 44 DIP tall
  // with a 3 DIP top inset that otherwise offsets the rail from the icon.
  void Geometry(C::Slider const &slider) {
    Set(slider, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
    Set(slider, X::FrameworkElement::HeightProperty(), winrt::box_value(32.));
    Set(slider, C::Control::PaddingProperty(), winrt::box_value(X::Thickness{}));
    Set(slider, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
    slider.ApplyTemplate();
    if (auto track = Named(slider, L"HorizontalTemplate").try_as<C::Grid>()) {
      Set(track, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
      Set(track, X::FrameworkElement::HeightProperty(), winrt::box_value(32.));
      Set(track, C::Grid::PaddingProperty(), winrt::box_value(X::Thickness{}));
      if (track.RowDefinitions().Size() == 3)
        for (uint32_t i : {0u, 2u})
          Set(track.RowDefinitions().GetAt(i), C::RowDefinition::HeightProperty(),
              winrt::box_value(X::GridLengthHelper::FromValueAndType(1, X::GridUnitType::Star)));
    }
  }
  // The rail in the colour of the block dividers. The native rail stays
  // (transparent): its PointerOver/Pressed/Disabled states animate its Fill,
  // which would override a local Fill. A 1 DIP rectangle in the same template
  // cell takes its place, below the value bar.
  void Rail(X::Shapes::Rectangle const &rail, double half) {
    auto grid = Parent(rail).try_as<C::Panel>();
    if (!grid)
      return;
    X::Shapes::Rectangle mine{nullptr};
    for (auto const &child : grid.Children())
      if (auto r = child.try_as<X::Shapes::Rectangle>(); r && r.Name() == L"NativeSoundRail") {
        mine = r;
        break;
      }
    if (!mine) {
      mine = X::Shapes::Rectangle();
      mine.Name(L"NativeSoundRail");
      mine.IsHitTestVisible(false);
      mine.Height(1);
      mine.VerticalAlignment(X::VerticalAlignment::Center);
      mine.RadiusX(.5);
      mine.RadiusY(.5);
      C::Grid::SetRow(mine, C::Grid::GetRow(rail));
      C::Grid::SetRowSpan(mine, C::Grid::GetRowSpan(rail));
      C::Grid::SetColumn(mine, C::Grid::GetColumn(rail));
      C::Grid::SetColumnSpan(mine, C::Grid::GetColumnSpan(rail));
      uint32_t index = 0;
      if (grid.Children().IndexOf(rail, index))
        grid.Children().InsertAt(index + 1, mine);
      else
        grid.Children().Append(mine);
      auto weakGrid = winrt::make_weak(grid);
      journal.undo.push_back([weakGrid, mine] {
        if (auto g = weakGrid.get()) {
          uint32_t i = 0;
          if (g.Children().IndexOf(mine, i))
            g.Children().RemoveAt(i);
        }
      });
      Set(rail, X::UIElement::OpacityProperty(), winrt::box_value(0.));
      auto weakRail = winrt::make_weak(rail);
      Keep(mine.ActualThemeChanged(
          winrt::auto_revoke,
          [weakRail, onBase = onBase](X::FrameworkElement const &sender, auto &&) {
            if (auto r = weakRail.get())
              if (auto shape = sender.try_as<X::Shapes::Shape>())
                PaintDivider(shape, r, onBase);
          }));
    }
    mine.Margin({half, 0, half, 0});
    PaintDivider(mine, rail, onBase);
  }
  // margin(half) gives the Slider margin for half the thumb width.
  bool Thin(C::Slider const &slider, std::function<X::Thickness(double)> const &margin) {
    auto rail = Named(slider, L"HorizontalTrackRect").try_as<X::Shapes::Rectangle>();
    auto bar = Named(slider, L"HorizontalDecreaseRect").try_as<X::Shapes::Rectangle>();
    auto thumb = Named(slider, L"HorizontalThumb").try_as<P::Thumb>();
    if (!rail || !bar || !thumb)
      return false;
    double half =
        std::max(0., (std::isfinite(thumb.Width()) && thumb.Width() > 0 ? thumb.Width()
                                                                        : thumb.ActualWidth()) /
                         2);
    Set(rail, X::FrameworkElement::HeightProperty(), winrt::box_value(1.));
    Set(rail, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
    Set(rail, X::FrameworkElement::MarginProperty(),
        winrt::box_value(X::Thickness{half, 0, half, 0}));
    Set(rail, X::Shapes::Rectangle::RadiusXProperty(), winrt::box_value(.5));
    Set(rail, X::Shapes::Rectangle::RadiusYProperty(), winrt::box_value(.5));
    Set(bar, X::FrameworkElement::HeightProperty(), winrt::box_value(4.));
    Set(bar, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
    Set(bar, X::FrameworkElement::MarginProperty(),
        winrt::box_value(X::Thickness{half, 0, -half, 0}));
    Set(bar, X::Shapes::Rectangle::RadiusXProperty(), winrt::box_value(2.));
    Set(bar, X::Shapes::Rectangle::RadiusYProperty(), winrt::box_value(2.));
    Rail(rail, half);
    Set(slider, X::FrameworkElement::MarginProperty(), winrt::box_value(margin(half)));
    if (!seen.insert(winrt::get_abi(slider)).second)
      return true;
    Set(thumb, X::UIElement::OpacityProperty(), winrt::box_value(0.));
    auto previous = thumb.OpacityTransition();
    X::ScalarTransition fade;
    fade.Duration(std::chrono::milliseconds(83));
    thumb.OpacityTransition(fade);
    journal.undo.push_back([thumb, previous] { thumb.OpacityTransition(previous); });
    struct Visible {
      bool over = false, drag = false, focus = false;
    };
    auto state = std::make_shared<Visible>();
    auto weakThumb = winrt::make_weak(thumb);
    auto apply = [state, weakThumb] {
      if (auto t = weakThumb.get())
        t.Opacity(state->over || state->drag || state->focus ? 1. : 0.);
    };
    auto entered = winrt::box_value(X::Input::PointerEventHandler([state, apply](auto &&, auto &&) {
      state->over = true;
      apply();
    }));
    auto exited = winrt::box_value(X::Input::PointerEventHandler([state, apply](auto &&, auto &&) {
      state->over = false;
      apply();
    }));
    slider.AddHandler(X::UIElement::PointerEnteredEvent(), entered, true);
    slider.AddHandler(X::UIElement::PointerExitedEvent(), exited, true);
    revoke.push_back([slider, entered, exited] {
      slider.RemoveHandler(X::UIElement::PointerEnteredEvent(), entered);
      slider.RemoveHandler(X::UIElement::PointerExitedEvent(), exited);
    });
    Keep(thumb.DragStarted(winrt::auto_revoke, [state, apply](auto &&, auto &&) {
      state->drag = true;
      apply();
    }));
    Keep(thumb.DragCompleted(winrt::auto_revoke, [state, apply](auto &&, auto &&) {
      state->drag = false;
      apply();
    }));
    // Pressing the track moves the value without a thumb drag: show it while pressed.
    auto pressed = winrt::box_value(X::Input::PointerEventHandler([state, apply](auto &&, auto &&) {
      state->drag = true;
      apply();
    }));
    auto released =
        winrt::box_value(X::Input::PointerEventHandler([state, apply](auto &&, auto &&) {
          state->drag = false;
          apply();
        }));
    slider.AddHandler(X::UIElement::PointerPressedEvent(), pressed, true);
    for (auto ev : {X::UIElement::PointerReleasedEvent(), X::UIElement::PointerCaptureLostEvent(),
                    X::UIElement::PointerCanceledEvent()})
      slider.AddHandler(ev, released, true);
    revoke.push_back([slider, pressed, released] {
      slider.RemoveHandler(X::UIElement::PointerPressedEvent(), pressed);
      for (auto ev : {X::UIElement::PointerReleasedEvent(), X::UIElement::PointerCaptureLostEvent(),
                      X::UIElement::PointerCanceledEvent()})
        slider.RemoveHandler(ev, released);
    });
    Keep(slider.GotFocus(winrt::auto_revoke,
                         [state, apply, weak = winrt::make_weak(slider)](auto &&, auto &&) {
                           if (auto s = weak.get())
                             state->focus = s.FocusState() == X::FocusState::Keyboard;
                           apply();
                         }));
    Keep(slider.LostFocus(winrt::auto_revoke, [state, apply](auto &&, auto &&) {
      state->focus = false;
      apply();
    }));
    return true;
  }
};
} // namespace native



#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.System.h>
namespace native {
// A retired picker can keep its own parent alive through the list's inherited
// DataContext binding. Break the button -> flyout edge only. Reparenting the
// native list or changing its binding can change the selected audio device.
inline void DetachRetiredPicker(C::Button const &button, C::Flyout const &flyout) noexcept {
  try {
    if (button && flyout && button.Flyout() == flyout)
      button.Flyout(nullptr);
  } catch (...) {
    Wh_Log(L"Retired picker detach failed: %08X", winrt::to_hresult());
  }
}

// Hiding the page being left (Quick Settings on the way to Sound, Sound on the
// way back): opacity 1 -> 0 in 200 ms, decelerating; the shell's entrance of
// the new page stays as it is.
// The shell shows the leaving page as its own copy (IDuplicateVisual), which
// the mod cannot animate or move. So the button's command is wrapped: on
// Execute the page is rendered once (RenderTargetBitmap), the picture is laid
// over the panel, the page is made transparent (so the shell's copy shows
// nothing), the original command runs, and the picture fades in composition.
// The picture is bottom-aligned in RootGrid: the panel grows and shrinks from
// its bottom edge, so it stays where it was on screen while the panel's height
// changes. It hangs from a zero-height Canvas, so it never takes part in
// layout, and is clipped to RootGrid.
// The shell takes its copy from what XAML last rendered, so the page is made
// transparent in XAML and the command runs only after a frame with that state
// (and the picture) has been rendered. For Sound the copied element is L2Frame,
// the parent of the page; for Quick Settings it is L1Grid itself and the
// shell's fade starts the copy at full opacity, so for a panel its children
// are made transparent instead (Quick Settings restores them when shown).
inline void HideNow(X::UIElement const &e) {
  if (!e)
    return;
  if (auto panel = e.try_as<C::Panel>()) {
    for (auto const &child : panel.Children())
      child.Opacity(0);
    return;
  }
  e.Opacity(0);
}
// All deferred work is owned by the UI thread's lifecycle. No dispatcher
// queue closure or async Completed delegate may outlive that lifecycle.
namespace exit_work {
using Status = winrt::Windows::Foundation::AsyncStatus;
using Action = winrt::Windows::Foundation::IAsyncAction;
struct Operation;
struct Owner {
  winrt::weak_ref<X::FrameworkElement> element;
  uint64_t generation = 1;
  bool retired = false;
};
struct Thread {
  std::map<void *, Owner> owners;
  std::vector<std::shared_ptr<Operation>> operations;
};
inline std::mutex mutex;
// As with Runtime, unreachable UI work must not be destroyed on the loader's
// thread at process shutdown. StopExitWork releases reachable WinRT state on
// its owning UI thread and removes the corresponding thread record.
[[clang::no_destroy]] inline std::map<DWORD, Thread> threads;
// Scalar tombstones can be destroyed on the loader thread; WinRT-owning
// records are erased on their UI thread instead of retaining empty buffers.
inline std::set<DWORD> closedThreads;
inline void *Identity(X::FrameworkElement const &element) {
  return element ? element.as<::IUnknown>().get() : nullptr;
}
inline bool Allowed(DWORD thread, void *owner, uint64_t generation) {
  if (stopping)
    return false;
  std::lock_guard lock(mutex);
  if (closedThreads.contains(thread))
    return false;
  auto it = threads.find(thread);
  if (it == threads.end())
    return false;
  if (!owner)
    return true;
  auto found = it->second.owners.find(owner);
  return found != it->second.owners.end() && !found->second.retired &&
         found->second.generation == generation;
}
inline bool Accepts(X::FrameworkElement const &owner) {
  if (stopping)
    return false;
  auto id = Identity(owner);
  std::lock_guard lock(mutex);
  if (closedThreads.contains(GetCurrentThreadId()))
    return false;
  auto it = threads.find(GetCurrentThreadId());
  if (it == threads.end())
    return true;
  auto found = it->second.owners.find(id);
  return found == it->second.owners.end() || !found->second.retired ||
         !found->second.element.get();
}
inline void Forget(Operation *operation, DWORD thread) {
  std::lock_guard lock(mutex);
  auto it = threads.find(thread);
  if (it == threads.end())
    return;
  auto &pending = it->second.operations;
  std::erase_if(pending, [operation](auto const &value) { return value.get() == operation; });
}
struct Operation : std::enable_shared_from_this<Operation> {
  enum class Kind { Delay, Render, Async } kind;
  DWORD thread = GetCurrentThreadId();
  void *owner = nullptr;
  uint64_t generation = 0;
  winrt::weak_ref<X::FrameworkElement> element;
  bool done = false;
  int frames = 0;
  std::function<void(Status)> next;
  std::function<void()> onCancel;
  Action action{nullptr};
  winrt::Windows::System::DispatcherQueueTimer timer{nullptr};
  winrt::Windows::System::DispatcherQueueTimer::Tick_revoker tick;
  M::CompositionTarget::Rendering_revoker rendering;
  explicit Operation(Kind value) : kind(value) {}
  bool CanRun() {
    return Allowed(thread, owner, generation) && (!owner || element.get());
  }
  void ReleaseSources() noexcept {
    rendering.revoke();
    tick.revoke();
    if (timer) {
      try { timer.Stop(); } catch (...) {}
      timer = nullptr;
    }
    if (action) {
      try {
        if (action.Status() == Status::Started)
          action.Cancel();
      } catch (...) {}
      try { action.Close(); } catch (...) {}
      action = nullptr;
    }
  }
  void Cancel() {
    auto keep = shared_from_this();
    if (done)
      return;
    done = true;
    ReleaseSources();
    auto cleanup = std::move(onCancel);
    next = {};
    Forget(this, thread);
    if (cleanup)
      try { cleanup(); } catch (...) { Wh_Log(L"Deferred exit cleanup: %08X", winrt::to_hresult()); }
  }
  void Finish(Status status) {
    auto keep = shared_from_this();
    if (done)
      return;
    if (!CanRun()) {
      Cancel();
      return;
    }
    done = true;
    ReleaseSources();
    auto run = std::move(next);
    auto cleanup = std::move(onCancel);
    Forget(this, thread);
    if (CanRun()) {
      if (run)
        run(status);
    } else if (cleanup) {
      cleanup();
    }
  }
  void Poll() noexcept {
    try {
      if (done)
        return;
      if (!CanRun()) {
        Cancel();
        return;
      }
      if (kind == Kind::Async) {
        auto status = action.Status();
        if (status == Status::Started)
          return;
        Finish(status);
      } else {
        Finish(Status::Completed);
      }
    } catch (...) {
      try { Cancel(); } catch (...) {}
    }
  }
  void StartTimer(int milliseconds, bool repeating = false) {
    auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    if (!queue)
      throw winrt::hresult_error(E_FAIL);
    timer = queue.CreateTimer();
    timer.Interval(std::chrono::milliseconds(std::max(1, milliseconds)));
    timer.IsRepeating(repeating);
    auto weak = weak_from_this();
    tick = timer.Tick(winrt::auto_revoke, [weak](auto &&, auto &&) {
      if (auto work = weak.lock())
        work->Poll();
    });
    timer.Start();
  }
  void StartRender() {
    auto weak = weak_from_this();
    rendering = M::CompositionTarget::Rendering(winrt::auto_revoke,
        [weak](auto &&, auto &&) {
          if (auto work = weak.lock()) {
            try {
              if (!work->CanRun()) {
                work->Cancel();
              } else if (++work->frames == 2) {
                work->rendering.revoke();
                // A revocable timer runs outside Rendering without leaving a
                // DLL-owned TryEnqueue closure in the dispatcher queue.
                work->StartTimer(1);
              }
            } catch (...) {
              try { work->Finish(Status::Error); } catch (...) { work->Cancel(); }
            }
          }
        });
  }
  ~Operation() { ReleaseSources(); }
};
inline bool Track(std::shared_ptr<Operation> const &work, X::FrameworkElement const &owner) {
  work->owner = Identity(owner);
  work->element = winrt::make_weak(owner);
  std::lock_guard lock(mutex);
  if (stopping || closedThreads.contains(work->thread))
    return false;
  auto &thread = threads[work->thread];
  if (work->owner) {
    auto &entry = thread.owners[work->owner];
    if (!entry.element.get()) {
      entry.element = winrt::make_weak(owner);
      entry.retired = false;
      ++entry.generation;
    }
    if (entry.retired)
      return false;
    work->generation = entry.generation;
  }
  thread.operations.push_back(work);
  return true;
}
inline std::shared_ptr<Operation> Make(Operation::Kind kind,
                                      std::function<void(Status)> next,
                                      std::function<void()> onCancel = {}) {
  auto work = std::make_shared<Operation>(kind);
  work->next = std::move(next);
  work->onCancel = std::move(onCancel);
  return work;
}
inline size_t Pending() {
  std::lock_guard lock(mutex);
  auto it = threads.find(GetCurrentThreadId());
  return it == threads.end() ? 0 : it->second.operations.size();
}
} // namespace exit_work
inline void CancelExitWork(X::FrameworkElement const &owner) {
  if (!owner)
    return;
  auto id = exit_work::Identity(owner);
  std::vector<std::shared_ptr<exit_work::Operation>> pending;
  {
    std::lock_guard lock(exit_work::mutex);
    if (exit_work::closedThreads.contains(GetCurrentThreadId()))
      return;
    auto &thread = exit_work::threads[GetCurrentThreadId()];
    auto &entry = thread.owners[id];
    entry.element = winrt::make_weak(owner);
    entry.retired = true;
    for (auto const &work : thread.operations)
      if (work->owner == id)
        pending.push_back(work);
  }
  for (auto const &work : pending)
    work->Cancel();
}
inline void BeginExitWork(X::FrameworkElement const &owner) {
  if (!owner || stopping)
    return;
  CancelExitWork(owner);
  std::lock_guard lock(exit_work::mutex);
  if (exit_work::closedThreads.contains(GetCurrentThreadId()))
    return;
  auto &thread = exit_work::threads[GetCurrentThreadId()];
  // Keep the cancellation marker while the shell still holds the old page.
  // Once its weak reference expires no work can run against that instance.
  std::erase_if(thread.owners, [](auto const &item) {
    return item.second.retired && !item.second.element.get();
  });
  auto &entry = thread.owners[exit_work::Identity(owner)];
  ++entry.generation;
  entry.retired = false;
}
inline void StopExitWork() {
  std::vector<std::shared_ptr<exit_work::Operation>> pending;
  {
    std::lock_guard lock(exit_work::mutex);
    exit_work::closedThreads.insert(GetCurrentThreadId());
    auto &thread = exit_work::threads[GetCurrentThreadId()];
    pending.swap(thread.operations);
  }
  for (auto const &work : pending)
    work->Cancel();
  {
    std::lock_guard lock(exit_work::mutex);
    exit_work::threads.erase(GetCurrentThreadId());
  }
}
inline void AfterRender(std::function<void()> next, X::FrameworkElement const &owner = nullptr,
                        std::function<void()> onCancel = {}) {
  auto work = exit_work::Make(exit_work::Operation::Kind::Render,
      [next = std::move(next)](auto) { next(); }, std::move(onCancel));
  if (!exit_work::Track(work, owner)) {
    work->Cancel();
    return;
  }
  try { work->StartRender(); } catch (...) { work->Finish(exit_work::Status::Error); }
}
inline void AfterDelay(int ms, std::function<void()> next,
                       X::FrameworkElement const &owner = nullptr,
                       std::function<void()> onCancel = {}) {
  auto work = exit_work::Make(exit_work::Operation::Kind::Delay,
      [next = std::move(next)](auto) { next(); }, std::move(onCancel));
  if (!exit_work::Track(work, owner)) {
    work->Cancel();
    return;
  }
  try { work->StartTimer(ms); } catch (...) { work->Finish(exit_work::Status::Error); }
}
inline void AfterAsync(winrt::Windows::Foundation::IAsyncAction const &action,
                       std::function<void(winrt::Windows::Foundation::AsyncStatus)> next,
                       X::FrameworkElement const &owner = nullptr,
                       std::function<void()> onCancel = {}) {
  auto work = exit_work::Make(exit_work::Operation::Kind::Async,
                             std::move(next), std::move(onCancel));
  work->action = action;
  if (!exit_work::Track(work, owner)) {
    work->Cancel();
    return;
  }
  try { work->StartTimer(16, true); } catch (...) { work->Finish(exit_work::Status::Error); }
}
// Fades an element's visual to 0 (composition, independent of the UI thread);
// ShowAgain gives it its opacity back.
inline void FadeOutNow(X::UIElement const &e, int ms) {
  try {
    auto v = X::Hosting::ElementCompositionPreview::GetElementVisual(e);
    auto c = v.Compositor();
    auto a = c.CreateScalarKeyFrameAnimation();
    using winrt::Windows::Foundation::Numerics::float2;
    a.InsertKeyFrame(0, 1);
    a.InsertKeyFrame(1, 0, c.CreateCubicBezierEasingFunction(float2{0, 0}, float2{0, 1}));
    a.Duration(std::chrono::milliseconds(ms));
    v.StartAnimation(L"Opacity", a);
  } catch (...) {
  }
}
inline void ShowAgain(X::UIElement const &e) {
  if (!e)
    return;
  try {
    auto v = X::Hosting::ElementCompositionPreview::GetElementVisual(e);
    v.StopAnimation(L"Opacity");
    v.Opacity(1);
  } catch (...) {
  }
}
struct DelayedCommand : winrt::implements<DelayedCommand, X::Input::ICommand> {
  X::Input::ICommand original;
  std::function<void(IInspectable const &)> run;
  DelayedCommand(X::Input::ICommand o, std::function<void(IInspectable const &)> r)
      : original(std::move(o)), run(std::move(r)) {}
  bool CanExecute(IInspectable const &p) { return !stopping && original.CanExecute(p); }
  void Execute(IInspectable const &p) {
    if (!stopping)
      run(p);
  }
  winrt::event_token
  CanExecuteChanged(winrt::Windows::Foundation::EventHandler<IInspectable> const &h) {
    return original.CanExecuteChanged(h);
  }
  void CanExecuteChanged(winrt::event_token const &t) noexcept {
    try {
      original.CanExecuteChanged(t);
    } catch (...) {
    }
  }
};
constexpr int exitDuration = 200;
inline winrt::Windows::UI::Composition::CompositionEasingFunction
ExitEasing(winrt::Windows::UI::Composition::Compositor const &c) {
  using winrt::Windows::Foundation::Numerics::float2;
  return c.CreateCubicBezierEasingFunction(float2{0, 0}, float2{0, 1});
}
// snapshot: element rendered and laid over (L1Grid, L2Frame); hide: element
// made transparent before the shell takes its copy (L1Grid, the Sound page).
struct ExitSnapshot : std::enable_shared_from_this<ExitSnapshot> {
  winrt::weak_ref<X::FrameworkElement> snapshot, hide, owner;
  winrt::weak_ref<C::Grid> host;
  M::Imaging::RenderTargetBitmap natural{nullptr}, twice{nullptr};
  C::Grid box{nullptr};
  X::FrameworkElement::SizeChanged_revoker resized;
  Journal hidden;
  std::function<void()> proceed;
  bool active = true, navigated = false, fadeDone = false;
  void RemovePicture() noexcept {
    resized.revoke();
    if (box) {
      try {
        auto visual = X::Hosting::ElementCompositionPreview::GetElementVisual(box);
        visual.StopAnimation(L"Opacity");
      } catch (...) {}
      try {
        // The visual parent can still be null before the first layout pass.
        auto parent = host.get().try_as<C::Panel>();
        if (!parent)
          parent = Parent(box).try_as<C::Panel>();
        if (parent) {
          uint32_t index;
          if (parent.Children().IndexOf(box, index))
            parent.Children().RemoveAt(index);
        }
      } catch (...) {}
      box = nullptr;
    }
  }
  void Cancel() noexcept {
    if (!active)
      return;
    active = false;
    proceed = {};
    RemovePicture();
    hidden.Restore();
    natural = nullptr;
    twice = nullptr;
  }
  void CompleteHide() {
    if (navigated && fadeDone) {
      hidden.undo.clear();
      hidden.saved.clear();
    }
  }
  void Navigate() {
    if (!active || navigated)
      return;
    navigated = true;
    auto run = std::move(proceed);
    if (run)
      run();
    CompleteHide();
  }
  void FinishFade() {
    if (!active)
      return;
    fadeDone = true;
    RemovePicture();
    CompleteHide();
  }
  void Hide() {
    if (auto target = hide.get()) {
      if (auto panel = target.try_as<C::Panel>()) {
        for (auto const &child : panel.Children())
          hidden.Save(child, X::UIElement::OpacityProperty());
      } else {
        hidden.Save(target, X::UIElement::OpacityProperty());
      }
      HideNow(target);
    }
  }
  void Show(M::Imaging::RenderTargetBitmap const &bitmap, int pw, int ph,
            winrt::Windows::Foundation::AsyncStatus status) {
    if (!active)
      return;
    auto target = snapshot.get();
    auto parent = host.get();
    if (status != winrt::Windows::Foundation::AsyncStatus::Completed || !target || !parent) {
      Navigate();
      return;
    }
    try {
      auto at = target.TransformToVisual(parent).TransformPoint({0, 0});
      double width = target.ActualWidth(), height = target.ActualHeight();
      double bottom = parent.ActualHeight() - (at.Y + height);
      box = C::Grid();
      box.IsHitTestVisible(false);
      C::Canvas::SetZIndex(box, 1000);
      C::Grid::SetRowSpan(box, std::max(1u, parent.RowDefinitions().Size()));
      C::Grid::SetColumnSpan(box, std::max(1u, parent.ColumnDefinitions().Size()));
      auto root = target.XamlRoot();
      double scale = root ? root.RasterizationScale() : 1.;
      C::Image image;
      image.Source(bitmap);
      image.Stretch(M::Stretch::Fill);
      image.Width(pw > 0 ? pw / scale : width);
      image.Height(ph > 0 ? ph / scale : height);
      C::Canvas anchor;
      anchor.Height(0);
      anchor.VerticalAlignment(X::VerticalAlignment::Bottom);
      anchor.Margin({0, 0, 0, bottom});
      C::Canvas::SetLeft(image, at.X);
      C::Canvas::SetTop(image, -height);
      anchor.Children().Append(image);
      box.Children().Append(anchor);
      M::RectangleGeometry clip;
      clip.Rect({0, 0, float(parent.ActualWidth()), float(parent.ActualHeight())});
      box.Clip(clip);
      auto weakClip = winrt::make_weak(clip);
      resized = box.SizeChanged(winrt::auto_revoke, [weakClip](auto &&, X::SizeChangedEventArgs const &args) {
        if (auto value = weakClip.get())
          value.Rect({0, 0, args.NewSize().Width, args.NewSize().Height});
      });
      parent.Children().Append(box);
      Hide();
      auto self = shared_from_this();
      auto scope = owner.get();
      AfterRender([self] { self->Navigate(); }, scope, [self] { self->Cancel(); });
      if (!active)
        return;
      auto visual = X::Hosting::ElementCompositionPreview::GetElementVisual(box);
      auto compositor = visual.Compositor();
      auto fade = compositor.CreateScalarKeyFrameAnimation();
      fade.InsertKeyFrame(0, 1);
      fade.InsertKeyFrame(1, 0, ExitEasing(compositor));
      fade.Duration(std::chrono::milliseconds(exitDuration));
      visual.StartAnimation(L"Opacity", fade);
      AfterDelay(exitDuration, [self] { self->FinishFade(); }, scope, [self] { self->Cancel(); });
    } catch (...) {
      Wh_Log(L"ExitSnapshotError %08X", winrt::to_hresult());
      RemovePicture();
      Navigate();
    }
  }
  void NaturalRendered(winrt::Windows::Foundation::AsyncStatus status) {
    if (!active)
      return;
    if (status != winrt::Windows::Foundation::AsyncStatus::Completed) {
      Show(natural, 0, 0, status);
      return;
    }
    int pw = 0, ph = 0;
    try {
      pw = natural.PixelWidth();
      ph = natural.PixelHeight();
    } catch (...) {
      Show(natural, 0, 0, winrt::Windows::Foundation::AsyncStatus::Error);
      return;
    }
    auto target = snapshot.get();
    if (status != winrt::Windows::Foundation::AsyncStatus::Completed || !target || pw <= 0 || ph <= 0) {
      Show(natural, pw, ph, status);
      return;
    }
    try {
      twice = M::Imaging::RenderTargetBitmap();
      auto self = shared_from_this();
      AfterAsync(twice.RenderAsync(target, pw * 2, ph * 2),
          [self, pw, ph, status](auto second) {
            if (self->active && second == winrt::Windows::Foundation::AsyncStatus::Completed &&
                self->twice.PixelWidth() > pw)
              self->Show(self->twice, pw, ph, second);
            else if (self->active)
              self->Show(self->natural, pw, ph, status);
          }, owner.get(), [self] { self->Cancel(); });
    } catch (...) {
      Show(natural, pw, ph, status);
    }
  }
  ~ExitSnapshot() { Cancel(); }
};
inline void ExitWithSnapshot(X::FrameworkElement const &snapshot, X::FrameworkElement const &hide,
                             std::function<void()> proceed,
                             X::FrameworkElement const &owner = nullptr) {
  if (!exit_work::Accepts(owner ? owner : hide))
    return;
  auto host = Parent(snapshot).try_as<C::Grid>();
  if (!host || snapshot.ActualHeight() < 1 || snapshot.ActualWidth() < 1) {
    proceed();
    return;
  }
  auto state = std::make_shared<ExitSnapshot>();
  state->snapshot = winrt::make_weak(snapshot);
  state->hide = winrt::make_weak(hide);
  state->host = winrt::make_weak(host);
  state->owner = winrt::make_weak(owner ? owner : hide);
  state->proceed = std::move(proceed);
  state->natural = M::Imaging::RenderTargetBitmap();
  try {
    AfterAsync(state->natural.RenderAsync(snapshot),
        [state](auto status) { state->NaturalRendered(status); }, owner ? owner : hide,
        [state] { state->Cancel(); });
  } catch (...) {
    Wh_Log(L"ExitSnapshotError %08X", winrt::to_hresult());
    state->Navigate();
  }
}
// The wrapper's Execute; with animations off the command runs at once.
inline void Leave(X::FrameworkElement const &snapshot, X::FrameworkElement const &hide,
                  X::Input::ICommand const &original, IInspectable const &parameter,
                  X::FrameworkElement const &owner = nullptr) {
  if (!exit_work::Accepts(owner ? owner : hide))
    return;
  auto proceed = [original, parameter] {
    try {
      original.Execute(parameter);
    } catch (...) {
    }
  };
  if (winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled()) {
    ExitWithSnapshot(snapshot, hide, proceed, owner);
    return;
  }
  proceed();
}
} // namespace native

#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.Provider.h>
namespace native {
enum class MenuKind { Output, Input, Spatial };

struct Menu {
  MenuKind kind;
  C::Button button{nullptr};
  C::TextBlock label{nullptr};
  C::FontIcon leadingIcon{nullptr};
  C::Flyout flyout{nullptr};
  C::ListView list{nullptr};
  X::FrameworkElement arrow{nullptr};
  X::Media::Animation::Storyboard arrowStory{nullptr};
  bool open = false;
};
struct AppRow {
  winrt::weak_ref<C::Grid> root;
  winrt::weak_ref<C::Slider> slider;
  winrt::weak_ref<P::ToggleButton> toggle;
  C::TextBlock level{nullptr};
  C::Button levelButton{nullptr}, levelMute{nullptr};
  Journal badgeJournal;
  bool alternateMute = false;
  std::shared_ptr<AnimatedVolume> levelIcon;
  sound::WheelVolume wheel;
  double last = 50, before = 0;
  IInspectable model{nullptr};
  bool beforeValid = false;
  ULONGLONG unnamedSince = 0;
  std::wstring name;
  IInspectable nameModel{nullptr};
  double wheelTarget = NAN;
  ULONGLONG wheelAt = 0;
};
inline thread_local bool soundOpenedOnce = false;
inline bool OpenMixerExpanded() {
  return soundOpenedOnce && Wh_GetIntValue(L"nativeMixerExpanded", 1) != 0;
}
class SoundPage {
  X::FrameworkElement page_{nullptr}, frame_{nullptr};
  Journal journal_;
  // Commands contain DLL-owned COM objects and must be restored even when
  // retiring a page without restoring its native ListView/selection layout.
  Journal commandJournal_;
  // L2Frame outlives the page (it hosts every Sound page): its changes are kept
  // apart so an abandoned page still gives the frame its native height back.
  Journal frameJournal_;
  HWND host_ = nullptr;
  // The host owns the snapshot across page replacements on its UI thread.
  sound::Snapshot &lastAudio;
  std::shared_ptr<double> ownedHeight_ = std::make_shared<double>(NAN);
  double wantedHeight_ = 0;
  std::vector<std::shared_ptr<Menu>> menus_;
  std::vector<std::shared_ptr<AppRow>> rows_;
  std::vector<std::function<void()>> revoke_;
  C::ListView mixerList_{nullptr};
  C::Button mixerButton_{nullptr};
  X::FrameworkElement arrow_{nullptr};
  C::StackPanel inputBlock_{nullptr};
  C::Button mixerSettings_{nullptr}, soundSettings_{nullptr};
  C::Button outputSettings_{nullptr}, microphoneMute_{nullptr}, microphoneSettings_{nullptr};
  C::Button masterLevelButton_{nullptr}, microphoneLevelButton_{nullptr};
  C::Button headerBack_{nullptr};
  C::Canvas headerSettingsOverlay_{nullptr};
  C::Grid headerSettingsSlot_{nullptr}, microphoneRow_{nullptr};
  X::FrameworkElement spatialSection_{nullptr}, spatialHeading_{nullptr};
  C::Button spatialPicker_{nullptr};
  Journal spatialVisibilityJournal_;
  Journal gearJournal_;
  Journal pickerShapeJournal_;
  ModSettings settings_;
  std::shared_ptr<Menu> input_;
  C::Slider master_{nullptr};
  C::Slider microphone_{nullptr};
  C::Button masterIcon_{nullptr};
  C::Grid footer_{nullptr};
  C::StackPanel footerRows_{nullptr};
  C::Border footerBorder_{nullptr};
  X::Style pickerBase_{nullptr};
  std::shared_ptr<AnimatedVolume> masterAnimation_;
  sound::WheelVolume masterWheel_, microphoneWheel_;
  std::function<void()> volumeChanged_;
  bool preparing_ = false, prepared_ = false, rowsDirty_ = true;
  bool sizePending_ = false;
  std::vector<std::pair<winrt::weak_ref<C::TextBlock>, M::TranslateTransform>> textBaselines_;
  sound::Audio audio_;
  bool sync_ = false, expanded_ = true, restoring_ = false;
  bool microphoneSync_ = false;
  double fittedGlyphSize_ = 0;
  std::optional<bool> microphoneMuted_;
  std::wstring microphoneId_;
  unsigned long long microphonePending_ = 0;
  int glyph_ = -2;
  std::wstring inputSignature_;
  sound::Snapshot latest_;
  unsigned long long pending_ = 0;
  std::set<void *> appIds_;
  std::set<void *> styledContainers_;
  X::DispatcherTimer gate_{nullptr};
  winrt::event_token gateTick_{};
  ULONGLONG gateStarted_ = 0;
  int gateStable_ = 0; // Snapshot of the VM rows, shared with RenderAsync's completion handler.
  struct MixerSnapshot {
    std::mutex lock;
    M::Imaging::RenderTargetBitmap bitmap{nullptr};
    std::vector<void *> items;
    double height = 0;
    ULONGLONG at = 0;
    bool capturing = false;
  };
  std::shared_ptr<MixerSnapshot> snapshot_ = std::make_shared<MixerSnapshot>();
  M::ImageBrush snapshotBrush_{nullptr};
  X::UIElement itemsHost_{nullptr};
  IInspectable savedBackground_{nullptr};
  bool crossfade_ = false, holdAnimation_ = false;
  double stableListHeight_ = -1;
  bool hideUnnamed_ = false, holding_ = false, pendingRows_ = false;
  ULONGLONG holdStarted_ = 0;
  int holdStable_ = 0;
  std::wstring holdSignature_;
  std::vector<void *> rowItems_;
  X::DispatcherTimer holdTimer_{nullptr};
  winrt::event_token holdTick_{};
  X::DispatcherTimer rowsTimer_{nullptr};
  winrt::event_token rowsTick_{};
  ULONGLONG layoutWorkTick_ = 0;
  int layoutWorkCount_ = 0;
  std::wstring rowSignature_;
  bool fading_ = false;
  std::wstring gateLabels_;
  bool gating_ = false;
  double heldHeight_ = 0;
  int savedExpanded_ = -1, savedCollapsed_ = -1;
  Journal gateJournal_;
  X::DispatcherTimer animation_{nullptr};
  winrt::event_token animationTick_{};
  double start_ = 0;
  double from_ = 0, to_ = 0, arrowStart_ = 0;
  C::TextBlock pageTitle_{nullptr};
  // VM rows on opening: the new page first shows the previous session list, then
  // the shell replaces it; the rows are hidden until the list settles, then fade.
  bool openHold_ = false, openRebuilt_ = false;
  // Page title ("Sound"): its font family and foreground for volume numbers.
  // The header gear uses the back button's native template and hover plate.
  // Both positions can use the same system QA_All_Settings animation.
  void SettingsGear(C::Button const &button) {
    constexpr double gearSize = 16;
    try {
      gearJournal_.Restore();
      bool inHeader = headerSettingsSlot_ && settings_.sound.SettingsInHeader();
      button.ClearValue(C::Control::TemplateProperty());
      if (inHeader) {
        button.Style(headerBack_.Style());
        if (auto layout = headerBack_.Template())
          button.Template(layout);
        button.Padding(headerBack_.Padding());
        button.Width(headerSettingsSlot_.Width());
        button.Height(headerSettingsSlot_.Height());
        button.Margin({});
      } else {
        auto style = Resource(page_, L"FooterIconButtonStyle").try_as<X::Style>();
        button.Style(style ? style : Resource(page_, L"IconButtonStyle").try_as<X::Style>());
        button.Padding({});
        button.Width(style ? 36 : 32);
        button.Height(style ? 36 : 32);
        button.Margin(style ? X::Thickness{-2, -2, -2, -2} : X::Thickness{});
      }
      if (!settings_.altSoundGear) {
        button.Content(SymbolGlyph(page_, 0xe713, gearSize));
        return;
      }
      auto factory = NativeAnimatedFactory();
      IInspectable inner{nullptr};
      auto icon = factory.as<U::IAnimatedIconFactory>().CreateInstance(nullptr, inner);
      auto statics = factory.as<U::IAnimatedIconStatics>();
      icon.Source(NativeSource(L"ControlCenter.QA_All_Settings"));
      icon.Width(gearSize);
      icon.Height(gearSize);
      icon.IsHitTestVisible(false);
      button.Content(icon);
      auto watch = [&](X::DependencyProperty const &property) {
        auto token = button.RegisterPropertyChangedCallback(
            property, [statics, icon, inHeader](X::DependencyObject const &sender,
                                               X::DependencyProperty const &) {
              try {
                if (inHeader) {
                  auto control = sender.as<P::ButtonBase>();
                  statics.SetState(icon, control.IsPressed() ? L"Pressed" :
                                        control.IsPointerOver() ? L"PointerOver" : L"Normal");
                } else {
                  statics.SetState(icon, statics.GetState(sender));
                }
              } catch (...) {
              }
            });
        gearJournal_.undo.push_back([button, property, token] {
          button.UnregisterPropertyChangedCallback(property, token);
        });
      };
      if (inHeader) {
        // The back template leaves AnimatedIcon.State to the content owner.
        statics.SetState(icon, L"Normal");
        watch(P::ButtonBase::IsPressedProperty());
        watch(P::ButtonBase::IsPointerOverProperty());
      } else {
        watch(statics.StateProperty());
      }
    } catch (...) {
      Wh_Log(L"SoundGearIconError %08X", winrt::to_hresult());
      button.Content(SymbolGlyph(page_, 0xe713, gearSize));
    }
  }
  template <class R> void Keep(R &&r) {
    auto revoker = std::make_shared<std::decay_t<R>>(std::forward<R>(r));
    revoke_.push_back([revoker] { revoker->revoke(); });
  }
  static void Rotate(X::FrameworkElement const &glyph, X::Media::Animation::Storyboard &previous,
                     double target, int milliseconds) {
    namespace A = X::Media::Animation;
    auto rotation = glyph.RenderTransform().try_as<M::RotateTransform>();
    if (!rotation) {
      rotation = M::RotateTransform();
      glyph.RenderTransformOrigin({.5f, .5f});
      glyph.RenderTransform(rotation);
    }
    auto from = rotation.Angle();
    if (previous)
      previous.Stop();
    rotation.Angle(from);
    if (!winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled()) {
      rotation.Angle(target);
      return;
    }
    A::DoubleAnimationUsingKeyFrames turn;
    A::SplineDoubleKeyFrame key;
    key.Value(target);
    key.KeyTime(A::KeyTimeHelper::FromTimeSpan(std::chrono::milliseconds(milliseconds)));
    A::KeySpline spline;
    spline.ControlPoint1({.1f, .9f});
    spline.ControlPoint2({.2f, 1.f});
    key.KeySpline(spline);
    turn.KeyFrames().Append(key);
    A::Storyboard::SetTarget(turn, glyph);
    A::Storyboard::SetTargetProperty(turn, L"(UIElement.RenderTransform).(RotateTransform.Angle)");
    previous = A::Storyboard();
    previous.Children().Append(turn);
    previous.Begin();
  }
  static double PanelEase(double progress) {
    double low = 0, high = 1, t = progress;
    for (int i = 0; i < 20; i++) {
      t = (low + high) / 2;
      double x = 3 * (1 - t) * (1 - t) * t * .1 + 3 * (1 - t) * t * t * .2 + t * t * t;
      if (x < progress)
        low = t;
      else
        high = t;
    }
    return 3 * (1 - t) * (1 - t) * t * .9 + 3 * (1 - t) * t * t + t * t * t;
  }
  void Set(X::DependencyObject const &object, X::DependencyProperty const &property,
           IInspectable const &value) {
    journal_.Save(object, property);
    object.SetValue(property, value);
  }
  void TextLine(C::TextBlock const &text, double height) {
    Set(text, C::TextBlock::LineHeightProperty(), winrt::box_value(height));
    Set(text, C::TextBlock::LineStackingStrategyProperty(),
        winrt::box_value(X::LineStackingStrategy::BlockLineHeight));
    Set(text, C::TextBlock::TextLineBoundsProperty(), winrt::box_value(X::TextLineBounds::Full));
    Set(text, C::TextBlock::PaddingProperty(), winrt::box_value(X::Thickness{}));
    for (auto const &entry : textBaselines_)
      if (entry.first.get() == text)
        return;
    M::TransformGroup transforms;
    if (auto previous = text.RenderTransform())
      transforms.Children().Append(previous);
    M::TranslateTransform optical;
    transforms.Children().Append(optical);
    Set(text, X::UIElement::RenderTransformProperty(), transforms);
    textBaselines_.push_back({winrt::make_weak(text), optical});
  }
  void FitChangedGlyphs() {
    auto size = FittedGlyphSize(page_);
    if (fittedGlyphSize_ == size)
      return;
    fittedGlyphSize_ = size;
    for (auto const &menu : menus_)
      if (menu->leadingIcon)
        FitPickerRowGlyph(menu->leadingIcon);
    if (microphoneMute_)
      if (auto icon = microphoneMute_.Content().try_as<C::FontIcon>())
        FitPickerRowGlyph(icon);
    for (auto const &row : rows_) {
      if (auto toggle = row->toggle.get())
        FitMixerSystemGlyphs(toggle);
      if (row->levelIcon)
        row->levelIcon->SetSize(size);
      if (row->levelMute)
        if (auto icon = row->levelMute.Content().try_as<C::FontIcon>())
          FitPickerRowGlyph(icon);
    }
  }
  void AlignTextBaselines() {
    FitChangedGlyphs();
    auto root = page_.XamlRoot();
    double scale = root ? root.RasterizationScale() : 1.;
    // Keep the existing 15.2-DIP optical baseline for 14-DIP text, but round
    // its absolute position. Rounding only the delta leaves a half-pixel error
    // when a 19.6-DIP line box is centred at 125%.
    auto reference = root ? root.Content().try_as<X::UIElement>() : nullptr;
    if (!reference)
      reference = page_;
    for (auto const &entry : textBaselines_)
      if (auto text = entry.first.get(); text && text.IsLoaded() && text.ActualHeight() > 0) {
        double target = 15.2 * text.FontSize() / 14.;
        auto position = text.TransformToVisual(reference).TransformPoint({0, 0});
        double top = position.Y - entry.second.Y();
        double delta = sound::BaselineCorrection(top, text.BaselineOffset(), target, scale);
        if (std::abs(entry.second.Y() - delta) > .001)
          entry.second.Y(delta);
      }
  }
  double HeadingBottom() const {
    auto root = page_.XamlRoot();
    double scale = root ? root.RasterizationScale() : 1.;
    return 9 - (std::abs(scale - 1.25) < .001 ? 1 / scale : 0.);
  }
  void NormalizeGroup(X::FrameworkElement start) {
    for (auto p = Parent(start); p && p != page_; p = Parent(p))
      if (auto grid = p.try_as<C::GridView>()) {
        Set(grid, C::Control::PaddingProperty(), winrt::box_value(X::Thickness{}));
        break;
      }
  }
  void SliderGeometry(C::Slider const &slider) {
    SliderLook{journal_, revoke_, thinSliders_}.Geometry(slider);
    ThinSlider(slider);
  }
  std::set<void *> thinSliders_;
  // Thin look: SliderLook. VM rows keep the right edge on the badge column.
  void ThinSlider(C::Slider const &slider) {
    bool endpoint = slider == master_ || slider == microphone_;
    SliderLook{journal_, revoke_, thinSliders_, endpoint}.Thin(
        slider, [endpoint](double half) {
          return endpoint ? X::Thickness{12 - half, 0, 12 - half, 0}
                          : X::Thickness{12 - half, 0, -half, 0};
        });
  }
  void AlignRows() {
    auto root = page_.XamlRoot();
    double scale = root ? root.RasterizationScale() : 1.;
    unsigned visible = 0;
    for (uint32_t i = 0; i < mixerList_.Items().Size(); i++)
      if (auto container = mixerList_.ContainerFromIndex(i).try_as<C::ListViewItem>();
          container && container.Visibility() != X::Visibility::Collapsed) {
        // Quantize cumulative positions, not each 38 DIP row independently
        // (at 125% one step is 47.5 px: 47/48).
        double before = std::floor(visible * 38 * scale + 1e-6),
               after = std::floor((visible + 1) * 38 * scale + 1e-6);
        double height = (after - before) / scale;
        visible++;
        Set(container, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
        Set(container, X::FrameworkElement::HeightProperty(), winrt::box_value(height));
        Find(container, [&](auto const &e) {
          if (auto slider = e.template try_as<C::Slider>();
              slider && slider.Name() == L"AppVolumeLevel")
            if (auto row = Parent(slider).template try_as<C::Grid>())
              Set(row, X::FrameworkElement::HeightProperty(), winrt::box_value(height));
          return false;
        });
      }
  }
  void PickerRowText(C::TextBlock const &text) {
    Set(text, C::TextBlock::FontSizeProperty(), winrt::box_value(14.));
    Set(text, C::TextBlock::LineHeightProperty(), winrt::box_value(0.));
    Set(text, C::TextBlock::LineStackingStrategyProperty(),
        winrt::box_value(X::LineStackingStrategy::MaxHeight));
    Set(text, C::TextBlock::TextLineBoundsProperty(), winrt::box_value(X::TextLineBounds::Tight));
    Set(text, C::TextBlock::PaddingProperty(), winrt::box_value(X::Thickness{}));
    Set(text, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
  }
  void FitPickerRowGlyph(C::FontIcon const &glyph) {
    double size = FittedGlyphSize(page_);
    if (glyph.FontSize() != size)
      Set(glyph, C::FontIcon::FontSizeProperty(), winrt::box_value(size));
    if (glyph.Width() != size)
      Set(glyph, X::FrameworkElement::WidthProperty(), winrt::box_value(size));
    if (glyph.Height() != size)
      Set(glyph, X::FrameworkElement::HeightProperty(), winrt::box_value(size));
    auto margin = glyph.Margin();
    if (margin.Top != 0 || margin.Bottom != 0) {
      margin.Top = margin.Bottom = 0;
      Set(glyph, X::FrameworkElement::MarginProperty(), winrt::box_value(margin));
    }
    if (glyph.VerticalAlignment() != X::VerticalAlignment::Center)
      Set(glyph, X::FrameworkElement::VerticalAlignmentProperty(),
          winrt::box_value(X::VerticalAlignment::Center));
  }
  void CompactRealized(std::shared_ptr<Menu> const &menu) {
    auto list = menu->list;
    if (!list)
      return;
    for (uint32_t i = 0; i < list.Items().Size(); i++) {
      auto item = list.ContainerFromIndex(i).try_as<C::ListViewItem>();
      // Explicit input containers can be prepared before Flyout.Opened and the
      // first visible frame; native data-backed menus still use realized rows.
      if (!item && menu == input_)
        item = list.Items().GetAt(i).try_as<C::ListViewItem>();
      if (!item)
        continue;
      Set(item, X::FrameworkElement::HeightProperty(), winrt::box_value(32.));
      Set(item, X::FrameworkElement::MinHeightProperty(), winrt::box_value(32.));
      Set(item, X::FrameworkElement::MarginProperty(),
          winrt::box_value(X::Thickness{0, 0, 0, i + 1 < list.Items().Size() ? 4. : 0.}));
      // A 1 px border is snapped to one physical pixel at this XamlRoot scale.
      // Include that transparent border in the content inset, not in the native
      // presenter's background inset. Symmetric padding keeps the shared glyph
      // and cap-height text axis at the centre of the 32-DIP row.
      auto root = list.XamlRoot();
      if (!root)
        root = menu->button.XamlRoot();
      double border = 1. / (root ? root.RasterizationScale() : 1.);
      // 7 instead of 11 with the button 4 DIP narrower on each side (20 DIP from
      // the panel edges, like the SV mute/settings plates): glyph axes kept.
      X::Thickness inset{7 + border, 5 + border, 7 + border, 5 + border};
      Set(item, C::Control::PaddingProperty(), winrt::box_value(inset));
      Set(item, C::Control::HorizontalContentAlignmentProperty(),
          winrt::box_value(X::HorizontalAlignment::Stretch));
      Set(item, C::Control::VerticalContentAlignmentProperty(),
          winrt::box_value(X::VerticalAlignment::Stretch));
      item.ApplyTemplate();
      Find(item, [&](auto const &e) {
        if (auto presenter = e.template try_as<P::ListViewItemPresenter>()) {
          // Height on ListViewItem does not override a minimum on its presenter.
          // Normalize the actual template root as well, retaining its native states.
          Set(presenter, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
          Set(presenter, X::FrameworkElement::HeightProperty(), winrt::box_value(32.));
          Set(presenter, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
          Set(presenter, C::ContentPresenter::PaddingProperty(), winrt::box_value(X::Thickness{}));
          Set(presenter, C::ContentPresenter::BorderThicknessProperty(),
              winrt::box_value(X::Thickness{}));
          Set(presenter, C::ContentPresenter::HorizontalContentAlignmentProperty(),
              winrt::box_value(X::HorizontalAlignment::Stretch));
          Set(presenter, C::ContentPresenter::VerticalContentAlignmentProperty(),
              winrt::box_value(X::VerticalAlignment::Stretch));
          Set(presenter, P::ListViewItemPresenter::ContentMarginProperty(),
              winrt::box_value(inset));
          Set(presenter, P::ListViewItemPresenter::PointerOverBackgroundMarginProperty(),
              winrt::box_value(X::Thickness{}));
          Set(presenter, P::ListViewItemPresenter::SelectionIndicatorModeProperty(),
              winrt::box_value(P::ListViewItemPresenterSelectionIndicatorMode::Overlay));
          Set(presenter, P::ListViewItemPresenter::SelectionIndicatorVisualEnabledProperty(),
              winrt::box_value(true));
          // This shell template has separate Border margins, which survive the
          // presenter's PointerOverBackgroundMargin. Normalize those actual nodes.
          for (int childIndex = 0; childIndex < M::VisualTreeHelper::GetChildrenCount(presenter);
               childIndex++)
            if (auto border = M::VisualTreeHelper::GetChild(presenter, childIndex)
                                  .template try_as<C::Border>())
              Set(border, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
        }
        if (auto text = e.template try_as<C::TextBlock>()) {
          if (text.Name() == L"TitleText") {
            // Constrain the native DataTemplate root, rather than translating its
            // descendants. Keep all children, including the broadcast-audio command.
            if (auto content = Parent(text).template try_as<C::Grid>()) {
              Set(content, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
              Set(content, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
              Set(content, C::Grid::PaddingProperty(), winrt::box_value(X::Thickness{}));
              Set(content, X::FrameworkElement::VerticalAlignmentProperty(),
                  winrt::box_value(X::VerticalAlignment::Stretch));
            }
            PickerRowText(text);
            Set(text, C::TextBlock::TextTrimmingProperty(),
                winrt::box_value(X::TextTrimming::CharacterEllipsis));
            Set(text, C::TextBlock::TextWrappingProperty(),
                winrt::box_value(X::TextWrapping::NoWrap));
            Set(text, C::ToolTipService::ToolTipProperty(), nullptr);
            Set(text, X::FrameworkElement::MarginProperty(),
                winrt::box_value(X::Thickness{menu == input_ ? 8. : 0., 0, 0, 0}));
            Set(text, X::FrameworkElement::VerticalAlignmentProperty(),
                winrt::box_value(X::VerticalAlignment::Center));
           } else if (menu->kind != MenuKind::Input && text.Text().size() == 1 &&
                     text.Text()[0] >= 0xe000 && text.Text()[0] <= 0xf8ff &&
                     C::Grid::GetColumn(text) == 0 && Parent(text).template try_as<C::Grid>() &&
                     Parent(text).template as<C::Grid>().ColumnDefinitions().Size() == 3) {
            Set(text, X::FrameworkElement::WidthProperty(), winrt::box_value(16.));
            Set(text, X::FrameworkElement::HeightProperty(), winrt::box_value(16.));
            Set(text, X::FrameworkElement::MarginProperty(),
                winrt::box_value(X::Thickness{0, 0, 8, 0}));
            Set(text, X::FrameworkElement::VerticalAlignmentProperty(),
                winrt::box_value(X::VerticalAlignment::Center));
            // Keep the native endpoint font glyph and its original binding.
            // No Viewbox scaling or guessed device-type replacement.
            auto parent = Parent(text).template as<C::Grid>();
            Set(parent.ColumnDefinitions().GetAt(0), C::ColumnDefinition::WidthProperty(),
                winrt::box_value(X::GridLengthHelper::FromPixels(24)));
            if (!Named(parent, L"NativeSoundEndpointFontIcon")) {
              auto glyph = SymbolGlyph(page_, text.Text()[0], FittedGlyphSize(page_));
              glyph.Name(L"NativeSoundEndpointFontIcon");
              glyph.FontFamily(text.FontFamily());
              glyph.Margin({0, 0, 8, 0});
              D::Binding binding;
              binding.Source(text);
              binding.Path(X::PropertyPath(L"Text"));
              glyph.SetBinding(C::FontIcon::GlyphProperty(), binding);
              Add(parent, glyph);
              Set(text, X::UIElement::OpacityProperty(), winrt::box_value(0.));
            }
            if (menu->kind == MenuKind::Output && item.IsSelected() && menu->leadingIcon)
              menu->leadingIcon.Glyph(text.Text());
          }
        }
        return false;
      });
      auto content = item.ContentTemplateRoot().try_as<X::FrameworkElement>();
      if (!content)
        content = item.Content().try_as<X::FrameworkElement>();
      auto itemText = String(list.Items().GetAt(i));
      Find(content, [&](auto const &element) {
        if (auto glyph = element.template try_as<C::FontIcon>())
          FitPickerRowGlyph(glyph);
        if (auto text = element.template try_as<C::TextBlock>();
            text && !itemText.empty() && text.Text() == itemText)
          PickerRowText(text); // String-backed spatial providers need no TitleText name.
        return false;
      });
    }
  }
  void PreparePicker(std::shared_ptr<Menu> const &menu) noexcept {
    try {
      CompactRealized(menu);
    } catch (...) {
      auto error = winrt::to_hresult();
      Wh_Log(L"Picker preparation: %08X", error);
    }
  }
  IInspectable RowModel(C::Slider const &slider) {
    for (auto e = Parent(slider); e && e != mixerList_; e = Parent(e))
      if (auto container = e.try_as<C::ListViewItem>()) {
        if (auto item = mixerList_.ItemFromContainer(container);
            item && item != X::DependencyProperty::UnsetValue())
          return item;
        break;
      }
    return VolumeModel(slider);
  }
  IInspectable ReadModel(IInspectable const &object, PCWSTR name) {
    return ModelValue(object, name);
  }
  bool WriteVolume(C::Slider const &slider, IInspectable const &object, double number) {
    try {
      if (SetNumber(object, L"Volume", number))
        return true;
    } catch (...) {
      Wh_Log(L"Model setter: %08X", winrt::to_hresult());
    }
    try {
      if (SendBoundNumber(slider, object, number))
        return true;
    } catch (...) {
      Wh_Log(L"Binding relay: %08X", winrt::to_hresult());
    }
    return false;
  }
  X::FrameworkElement PagePart(PCWSTR name) const {
    if (auto part = page_.FindName(name).try_as<X::FrameworkElement>())
      return part;
    return Named(page_, name);
  }
  // Walk only the two controls' ancestor chains. A subtree search also
  // visits every device and app row during the first arrange.
  static bool ContainsControl(X::DependencyObject const &root, X::DependencyObject child) {
    for (; child; child = M::VisualTreeHelper::GetParent(child))
      if (root == child)
        return true;
    return false;
  }
  void ResizeNative() {
    if (!frame_ || !footerBorder_)
      return;
    // Loading can run before the first arrange. Measuring at 1 DIP publishes
    // a bogus height which the next layout then has to undo on screen.
    sizePending_ = true;
    auto width = float(page_.ActualWidth());
    if (width <= 1)
      return;
    auto viewport = PagePart(L"ListContent").try_as<C::ScrollViewer>();
    if (!viewport)
      return;
    auto body = viewport.Content().try_as<X::FrameworkElement>();
    auto header = PagePart(L"PageHeader");
    if (!body || !header || header.ActualHeight() <= 0)
      return;
    body.Measure({width, INFINITY});
    footerBorder_.Measure({width, INFINITY});
    auto xamlRoot = page_.XamlRoot();
    double scale = xamlRoot ? xamlRoot.RasterizationScale() : 1.;
    MONITORINFO monitor{sizeof(monitor)};
    double cap = GetMonitorInfoW(MonitorFromWindow(host_, MONITOR_DEFAULTTONEAREST), &monitor)
                     ? (monitor.rcWork.bottom - monitor.rcWork.top) / scale - 24
                     : (xamlRoot ? xamlRoot.Size().Height - 24 : page_.ActualHeight());
    double content =
        header.ActualHeight() + body.DesiredSize().Height + footerBorder_.DesiredSize().Height;
    wantedHeight_ = std::min(std::floor(cap * scale) / scale, std::ceil(content * scale) / scale);
    sizePending_ = false;
    auto target = TargetHeight();
    if (target > 0 &&
        (!std::isfinite(frame_.Height()) || std::abs(frame_.Height() - target) > .25)) {
      *ownedHeight_ = target;
      frame_.Height(target);
    }
  }
  void Add(C::Panel const &parent, X::UIElement const &child, uint32_t index = UINT_MAX) {
    parent.Children().InsertAt(std::min(index, parent.Children().Size()), child);
    journal_.undo.push_back([parent, child] {
      uint32_t i;
      if (parent.Children().IndexOf(child, i))
        parent.Children().RemoveAt(i);
    });
  }
  void Summary(std::shared_ptr<Menu> const &m) {
    auto selected = m->list.SelectedItem();
    std::wstring text;
    if (selected) {
      text = String(ModelValue(selected, L"EndpointFriendlyName"));
      if (text.empty())
        text = String(selected);
      if (text.empty())
        if (auto container = m->list.ContainerFromItem(selected).try_as<X::FrameworkElement>())
          if (auto title = Named(container, L"TitleText").try_as<C::TextBlock>())
            text = title.Text();
    }
    if (text.empty() && m->kind == MenuKind::Output)
      for (auto const &device : latest_.output)
        if (device.current) {
          text = device.name;
          break;
        }
    if (m->leadingIcon && m->kind == MenuKind::Output) {
      auto code = String(ModelValue(selected, L"EndpointIcon"));
      if (code.size() == 1)
        m->leadingIcon.Glyph(code);
      else if (auto item = m->list.ContainerFromItem(selected).try_as<X::DependencyObject>())
        Find(item, [&](auto const &e) {
          if (auto glyph = e.template try_as<C::TextBlock>();
              glyph && glyph.Text().size() == 1 && C::Grid::GetColumn(glyph) == 0 &&
              Parent(glyph).template try_as<C::Grid>() &&
              Parent(glyph).template as<C::Grid>().ColumnDefinitions().Size() == 3) {
            m->leadingIcon.Glyph(glyph.Text());
            return true;
          }
          return false;
        });
    } // The native list can briefly lose its selection while the shell refreshes
    // endpoints; keep the last shown name instead of flashing a placeholder.
    if (text.empty())
      text = std::wstring(m->label.Text());
    m->label.Text(text.empty() ? L"—" : text);
    m->button.IsEnabled(m->list.IsEnabled() && m->list.Items().Size() > 0);
  }
  void ApplyPickerShapes() {
    if (!settings_.pillSoundPickers) {
      pickerShapeJournal_.Restore();
      return;
    }
    for (auto const &menu : menus_) {
      auto button = menu->button;
      auto content = button.Content().try_as<C::Grid>();
      if (!content || content.ColumnDefinitions().Size() != 3)
        continue;
      double height = button.Height();
      if (!std::isfinite(height) || height <= 0)
        continue;
      double half = height / 2.;
      X::CornerRadius radius{half, half, half, half};
      if (button.CornerRadius() != radius) {
        pickerShapeJournal_.Save(button, C::Control::CornerRadiusProperty());
        button.CornerRadius(radius);
      }
      if (button.Padding() != X::Thickness{}) {
        pickerShapeJournal_.Save(button, C::Control::PaddingProperty());
        button.Padding({0, 0, 0, 0});
      }
      // Centre each end glyph on the outer cap's axis. The Button template
      // puts its border before Content, so account for that inset explicitly:
      // border.Left + leftColumn / 2 == height / 2 (and likewise on the right).
      auto border = button.BorderThickness();
      auto columns = content.ColumnDefinitions();
      for (auto index : {0u, 2u}) {
        double inset = index == 0 ? border.Left : border.Right;
        auto width = X::GridLengthHelper::FromValueAndType(
            std::max(0., height - 2 * inset), X::GridUnitType::Pixel);
        auto column = columns.GetAt(index);
        if (column.Width() != width) {
          pickerShapeJournal_.Save(column, C::ColumnDefinition::WidthProperty());
          column.Width(width);
        }
      }
    }
  }
  std::shared_ptr<Menu> Picker(X::FrameworkElement const &owner, MenuKind kind,
                               winrt::hstring const &nativeName = {}) {
    auto m = std::make_shared<Menu>();
    m->kind = kind;
    m->button = C::Button();
    m->button.Height(32);
    m->button.MinHeight(32);
    m->button.MinWidth(0);
    m->button.Padding({7, 0, 7, 0});
    m->button.Margin({20, 0, 20, 18});
    m->button.HorizontalAlignment(X::HorizontalAlignment::Stretch);
    m->button.HorizontalContentAlignment(X::HorizontalAlignment::Stretch);
    auto name = kind == MenuKind::Input ? sound::Text(L"Input device", L"Устройство ввода", L"Dispositivo de entrada", L"Eingabegerät", L"Dispositivo de entrada", L"输入设备")
              : kind == MenuKind::Spatial ? sound::Text(L"Spatial sound", L"Пространственный звук", L"Sonido espacial", L"Raumklang", L"Som espacial", L"空间音效")
                                          : sound::Text(L"Output device", L"Устройство вывода", L"Dispositivo de salida", L"Ausgabegerät", L"Dispositivo de saída", L"输出设备");
    X::Automation::AutomationProperties::SetName(m->button, nativeName.empty() ? name : nativeName.c_str());
    m->button.VerticalContentAlignment(X::VerticalAlignment::Center);
    auto g = Grid(L"17,*,12");
    g.VerticalAlignment(X::VerticalAlignment::Center);
    wchar_t glyph = kind == MenuKind::Input     ? 0xe720
                    : kind == MenuKind::Spatial ? 0xe7f6
                                                : 0xe7f5;
    m->leadingIcon = SymbolGlyph(owner, glyph, FittedGlyphSize(owner));
    m->leadingIcon.Margin({});
    g.Children().Append(m->leadingIcon);
    m->label = C::TextBlock();
    // Centre the font's cap-height/baseline area with the glyph and existing
    // chevron. No browser baseline correction or fixed 19.6-DIP line box:
    // those skew centred picker rows at fractional scales.
    PickerRowText(m->label);
    m->label.TextTrimming(X::TextTrimming::CharacterEllipsis);
    m->label.TextWrapping(X::TextWrapping::NoWrap);
    m->label.VerticalAlignment(X::VerticalAlignment::Center);
    m->label.Margin({8, 0, 8, 0});
    C::Grid::SetColumn(m->label, 1);
    g.Children().Append(m->label);
    m->arrow = SymbolGlyph(owner, 0xe70d, 12);
    C::Grid::SetColumn(m->arrow, 2);
    g.Children().Append(m->arrow);
    m->button.Content(g);
    m->flyout = C::Flyout();
    m->flyout.Placement(P::FlyoutPlacementMode::Bottom);
    m->button.Flyout(m->flyout);
    auto presenterStyle = X::Style(winrt::xaml_typename<C::FlyoutPresenter>());
    presenterStyle.Setters().Append(
        X::Setter(C::Control::PaddingProperty(), winrt::box_value(X::Thickness{4, 4, 4, 4})));
    presenterStyle.Setters().Append(
        X::Setter(X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.)));
    presenterStyle.Setters().Append(X::Setter(C::Control::CornerRadiusProperty(),
                                              winrt::box_value(X::CornerRadius{8, 8, 8, 8})));
    m->flyout.FlyoutPresenterStyle(presenterStyle);
    Keep(m->flyout.Opening(winrt::auto_revoke, [this, m](auto &&, auto &&) {
      m->open = true;
      if (m != input_)
        CaptureMixer();
      Rotate(m->arrow, m->arrowStory, 180, 220);
      for (auto const &other : menus_)
        if (other != m)
          other->flyout.Hide();
      if (m->list) {
        auto root = m->button.XamlRoot();
        double scale = root ? root.RasterizationScale() : 1.;
        m->list.Width(std::max(32., m->button.ActualWidth() - 8 - 2 / scale));
        m->list.MaxHeight(300);
        if (m == input_)
          PreparePicker(m);
      }
    }));
    Keep(m->flyout.Opened(winrt::auto_revoke, [this, m](auto &&, auto &&) { PreparePicker(m); }));
    Keep(m->flyout.Closed(winrt::auto_revoke, [m](auto &&, auto &&) {
      m->open = false;
      Rotate(m->arrow, m->arrowStory, 0, 220);
    }));
    menus_.push_back(m);
    ApplyPickerShapes();
    return m;
  }
  void Compact(C::ListView const &list) {
    journal_.Save(list, C::ItemsControl::ItemContainerStyleProperty());
    auto style = X::Style(winrt::xaml_typename<C::ListViewItem>());
    auto nativeStyle = Resource(page_, L"DefaultListViewItemStyle").try_as<X::Style>();
    style.BasedOn(pickerBase_   ? pickerBase_
                  : nativeStyle ? nativeStyle
                                : list.ItemContainerStyle());
    style.Setters().Append(
        X::Setter(X::FrameworkElement::MinHeightProperty(), winrt::box_value(32.)));
    style.Setters().Append(X::Setter(X::FrameworkElement::HeightProperty(), winrt::box_value(32.)));
    style.Setters().Append(
        X::Setter(C::Control::PaddingProperty(), winrt::box_value(X::Thickness{7, 0, 7, 0})));
    style.Setters().Append(X::Setter(C::Control::HorizontalContentAlignmentProperty(),
                                     winrt::box_value(X::HorizontalAlignment::Stretch)));
    style.Setters().Append(X::Setter(C::Control::VerticalContentAlignmentProperty(),
                                     winrt::box_value(X::VerticalAlignment::Center)));
    list.ItemContainerStyle(style);
    Set(list, C::Control::PaddingProperty(), winrt::box_value(X::Thickness{}));
    Set(list, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
    Set(list, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
    Set(list, C::ScrollViewer::HorizontalScrollModeProperty(),
        winrt::box_value(C::ScrollMode::Disabled));
    Set(list, C::ScrollViewer::HorizontalScrollBarVisibilityProperty(),
        winrt::box_value(C::ScrollBarVisibility::Disabled));
    Set(list, C::ScrollViewer::VerticalScrollModeProperty(),
        winrt::box_value(C::ScrollMode::Enabled));
    Set(list, C::ScrollViewer::VerticalScrollBarVisibilityProperty(),
        winrt::box_value(C::ScrollBarVisibility::Auto));
  }
  void ConvertList(C::ListView const &list, MenuKind kind, C::TextBlock const &heading) {
    auto parent = Parent(list).as<C::Panel>();
    uint32_t index = 0;
    if (!parent.Children().IndexOf(list, index))
      throw winrt::hresult_error(E_UNEXPECTED);
    auto m = Picker(parent, kind, heading.Text());
    m->list = list;
    auto context = X::FrameworkElement::DataContextProperty();
    if (list.ReadLocalValue(context) == X::DependencyProperty::UnsetValue()) {
      journal_.Save(list, context);
      D::Binding inherited;
      inherited.Mode(D::BindingMode::OneWay);
      inherited.Source(parent);
      inherited.Path(X::PropertyPath(L"DataContext"));
      list.SetBinding(context, inherited);
    }
    journal_.Save(list, X::FrameworkElement::WidthProperty());
    journal_.Save(list, X::FrameworkElement::MaxHeightProperty());
    Compact(list);
    parent.Children().RemoveAt(index);
    m->flyout.Content(list);
    journal_.undo.push_back([parent, list, index, m] {
      m->flyout.Hide();
      m->flyout.Content(nullptr);
      parent.Children().InsertAt(std::min(index, parent.Children().Size()), list);
    });
    Add(parent, m->button, index);
    Keep(list.SelectionChanged(winrt::auto_revoke, [this, m](auto &&, auto &&) {
      Summary(m);
      if (m->open)
        m->flyout.Hide();
    }));
    Summary(m);
  }
  void Input(C::Panel const &parent) {
    inputBlock_ = C::StackPanel();
    inputBlock_.BorderThickness({0, 1, 0, 0});
    PaintDivider(inputBlock_, parent);
    C::TextBlock heading;
    heading.Text(sound::Text(L"Input device", L"Устройство ввода", L"Dispositivo de entrada", L"Eingabegerät", L"Dispositivo de entrada", L"输入设备"));
    heading.FontWeight({600});
    TextLine(heading, 19.6);
    heading.Margin({20, 10, 20, HeadingBottom()});
    inputBlock_.Children().Append(heading);
    input_ = Picker(parent, MenuKind::Input);
    input_->list = C::ListView();
    input_->list.SelectionMode(C::ListViewSelectionMode::Single);
    input_->list.IsItemClickEnabled(true);
    input_->list.HorizontalAlignment(X::HorizontalAlignment::Stretch);
    C::ScrollViewer::SetHorizontalScrollBarVisibility(input_->list,
                                                      C::ScrollBarVisibility::Disabled);
    Compact(input_->list);
    input_->flyout.Content(input_->list);
    inputBlock_.Children().Append(input_->button);
    Add(parent, inputBlock_);
    // Keep the native flyout animation; newly created input rows must not run
    // independent entrance/reposition transitions inside that moving surface.
    input_->list.ItemContainerTransitions(X::Media::Animation::TransitionCollection());
    Keep(input_->list.ItemClick(
        winrt::auto_revoke,
        [this](auto &&, C::ItemClickEventArgs const &args) { ChooseInput(args); }));
  }
  void ChooseInput(C::ItemClickEventArgs const &args) noexcept {
    try {
      auto clicked = args.ClickedItem();
      std::wstring id;
      // With explicit ListViewItems, ClickedItem can be their content Grid.
      // Resolve only the clicked object/container, never the previous selection.
      if (auto element = clicked.try_as<X::FrameworkElement>()) {
        id = String(element.Tag());
        if (id.empty())
          if (auto container = input_->list.ContainerFromItem(clicked).try_as<C::ListViewItem>())
            id = String(container.Tag());
        for (auto node = element; id.empty() && node && node != input_->list; node = Parent(node))
          if (auto item = node.try_as<C::ListViewItem>())
            id = String(item.Tag());
      }
      if (id.empty())
        throw winrt::hresult_error(E_INVALIDARG, L"Clicked microphone has no endpoint ID");
      audio_.Send({sound::Action::Input, id});
      input_->flyout.Hide();
    } catch (...) {
      auto error = winrt::to_hresult();
      Wh_Log(L"Input selection: %08X", error);
    }
  }
  void SyncInput(sound::Snapshot const &state) {
    // Selection changes do not change the collection. Replacing explicit XAML
    // containers during ItemClick/closing can invalidate the routed input path.
    std::wstring signature;
    for (auto const &device : state.input)
      signature += std::to_wstring(device.id.size()) + L":" + device.id +
                   std::to_wstring(device.name.size()) + L":" + device.name;
    if (signature != inputSignature_ && !input_->open) {
      input_->list.Items().Clear();
      for (auto const &device : state.input) {
        C::ListViewItem item;
        item.Style(input_->list.ItemContainerStyle());
        item.Tag(winrt::box_value(device.id));
        item.ContentTransitions(X::Media::Animation::TransitionCollection());
        item.Transitions(X::Media::Animation::TransitionCollection());
        auto grid = Grid(L"16,*");
        grid.Tag(winrt::box_value(device.id));
        {
          auto mic = MicrophoneGlyph(page_);
          mic.Margin({});
          grid.Children().Append(mic);
        }
        C::TextBlock label;
        label.Name(L"TitleText");
        label.Text(device.name);
        label.TextTrimming(X::TextTrimming::CharacterEllipsis);
        label.TextWrapping(X::TextWrapping::NoWrap);
        label.VerticalAlignment(X::VerticalAlignment::Center);
        label.FontSize(14);
        PickerRowText(label);
        label.Margin({8, 0, 0, 0});
        C::Grid::SetColumn(label, 1);
        grid.Children().Append(label);
        item.Content(grid);
        input_->list.Items().Append(item);
      }
      CompactRealized(input_);
      inputSignature_ = signature;
    }
    C::ListViewItem selected{nullptr};
    winrt::hstring label = sound::Text(
        L"No input device selected", L"Устройство ввода не выбрано",
        L"Ningún dispositivo de entrada seleccionado", L"Kein Eingabegerät ausgewählt",
        L"Nenhum dispositivo de entrada selecionado", L"未选择输入设备");
    for (auto const &device : state.input)
      if (device.current) {
        label = winrt::hstring(device.name);
        for (auto const &entry : input_->list.Items())
          if (auto item = entry.try_as<C::ListViewItem>();
              item && String(item.Tag()) == device.id) {
            selected = item;
            break;
          }
        break;
      }
    if (input_->label.Text() != label)
      input_->label.Text(label);
    if (input_->list.SelectedItem() != selected)
      input_->list.SelectedItem(selected);
    input_->button.IsEnabled(!state.input.empty());
  }
  void Mixer(C::TextBlock const &title) {
    auto header = Parent(title).as<C::Panel>();
    uint32_t index;
    if (!header.Children().IndexOf(title, index))
      throw winrt::hresult_error(E_UNEXPECTED);
    if (auto block = Parent(header).try_as<C::StackPanel>())
      Set(block, C::StackPanel::PaddingProperty(), winrt::box_value(X::Thickness{0, 0, 0, 11}));
    // IconButtonStyle supplies a symbol font. Freeze the native text typography
    // while the heading is still in its original parent, before reparenting it.
    auto titleFont = title.FontFamily();
    auto titleSize = title.FontSize();
    Set(title, C::TextBlock::FontFamilyProperty(), titleFont);
    Set(title, C::TextBlock::FontSizeProperty(), winrt::box_value(titleSize));
    TextLine(title, 19.6);
    mixerButton_ = C::Button();
    mixerButton_.MinWidth(0);
    mixerButton_.MinHeight(32);
    mixerButton_.Height(32);
    mixerButton_.Padding({8, 0, 8, 0});
    mixerButton_.Margin({12, 11, 52, 11});
    mixerButton_.HorizontalAlignment(X::HorizontalAlignment::Left);
    mixerButton_.HorizontalContentAlignment(X::HorizontalAlignment::Stretch);
    if (auto style = Resource(page_, L"IconButtonStyle").try_as<X::Style>())
      mixerButton_.Style(style);
    mixerButton_.FontFamily(titleFont);
    mixerButton_.FontSize(titleSize);
    mixerButton_.Width(NAN);
    mixerButton_.Height(32);
    mixerButton_.MinHeight(32);
    mixerButton_.MinWidth(0);
    mixerButton_.Padding({8, 0, 8, 0});
    mixerButton_.Margin({12, 11, 52, 0});
    mixerButton_.VerticalContentAlignment(X::VerticalAlignment::Center);
    mixerButton_.HorizontalContentAlignment(X::HorizontalAlignment::Stretch);
    journal_.Save(title, X::FrameworkElement::MarginProperty());
    title.Margin({0, 0, 8, 0}); // the chevron 8 DIP after the title; the plate hugs both
    auto g = Grid(L"Auto,12");
    header.Children().RemoveAt(index);
    g.Children().Append(title);
    arrow_ = SymbolGlyph(page_, 0xe70d, 12);
    C::Grid::SetColumn(arrow_, 1);
    g.Children().Append(arrow_);
    mixerButton_.Content(g);
    journal_.undo.push_back([header, title, index, g] {
      uint32_t i;
      if (g.Children().IndexOf(title, i))
        g.Children().RemoveAt(i);
      header.Children().InsertAt(std::min(index, header.Children().Size()), title);
    });
    Add(header, mixerButton_, index);
    if (auto settings = Find(header, [](auto const &e) {
                          auto button = e.template try_as<C::Button>();
                          return button &&
                                 String(button.CommandParameter()) == L"ms-settings:apps-volume";
                        }).try_as<C::Button>()) {
      journal_.Save(settings, X::FrameworkElement::StyleProperty());
      if (auto iconStyle = Resource(page_, L"IconButtonStyle").try_as<X::Style>())
        settings.Style(iconStyle);
      for (auto const &property :
           {X::FrameworkElement::WidthProperty(), X::FrameworkElement::HeightProperty(),
            X::FrameworkElement::MinWidthProperty(), X::FrameworkElement::MinHeightProperty(),
            X::FrameworkElement::MarginProperty(), C::Control::PaddingProperty(),
            C::ContentControl::ContentProperty()})
        journal_.Save(settings, property);
      settings.Width(32);
      settings.Height(32);
      settings.MinWidth(0);
      settings.MinHeight(0);
      settings.Padding({0, 0, 0, 0});
      settings.Margin({0, 11, 20, 0});
      auto name = winrt::box_value(sound::Text(L"Volume", L"Громкость", L"Volumen",
                                               L"Lautstärke", L"Volume", L"音量"));
      Set(settings, X::Automation::AutomationProperties::NameProperty(), name);
      Set(settings, C::ToolTipService::ToolTipProperty(), name);
      mixerSettings_ = settings;
      MixerSettingsIcon();
    }
    journal_.Save(mixerList_, X::UIElement::VisibilityProperty());
    journal_.Save(mixerList_, X::FrameworkElement::HeightProperty());
    journal_.Save(mixerList_, X::UIElement::OpacityProperty());
    // The VM's 220ms expand/collapse animation owns the whole list. Individual
    // entrance/reposition transitions would continue after the preflight pass.
    Set(mixerList_, C::ItemsControl::ItemContainerTransitionsProperty(),
        X::Media::Animation::TransitionCollection());
    // The shell loads mixer rows asynchronously. Start collapsed on the first
    // opening per UI thread and honor the saved state on subsequent openings.
    expanded_ = OpenMixerExpanded();
    soundOpenedOnce = true;
    ApplyExpanded(false);
    auto pressed = P::ButtonBase::IsPressedProperty();
    auto token = mixerButton_.RegisterPropertyChangedCallback(
        pressed, [this](auto &&, auto &&) { PrepareMixerPress(); });
    revoke_.push_back([button = mixerButton_, pressed, token] {
      button.UnregisterPropertyChangedCallback(pressed, token);
    });
    Keep(mixerButton_.Click(winrt::auto_revoke, [this](auto &&, auto &&) {
      expanded_ = !expanded_;
      if (expanded_)
        rowsDirty_ = true;
      Wh_SetIntValue(L"nativeMixerExpanded", expanded_);
      ApplyExpanded(true);
    }));
    journal_.Save(mixerList_, C::ItemsControl::ItemContainerStyleProperty());
    auto itemStyle = X::Style(winrt::xaml_typename<C::ListViewItem>());
    itemStyle.BasedOn(mixerList_.ItemContainerStyle());
    itemStyle.Setters().Append(
        X::Setter(C::Control::PaddingProperty(), winrt::box_value(X::Thickness{})));
    itemStyle.Setters().Append(
        X::Setter(X::FrameworkElement::MinHeightProperty(), winrt::box_value(38.)));
    itemStyle.Setters().Append(
        X::Setter(X::FrameworkElement::HeightProperty(), winrt::box_value(38.)));
    itemStyle.Setters().Append(X::Setter(C::Control::HorizontalContentAlignmentProperty(),
                                         winrt::box_value(X::HorizontalAlignment::Stretch)));
    mixerList_.ItemContainerStyle(itemStyle);
    Set(mixerList_, C::Control::PaddingProperty(), winrt::box_value(X::Thickness{}));
    Set(mixerList_, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
  }
  void MixerSettingsIcon() {
    if (!mixerSettings_)
      return;
    if (settings_.altSoundMixer)
      mixerSettings_.Content(Icon(L"sliders-horizontal"));
    else
      // SystemSettings_Audio_MixerLink uses the Segoe Fluent Volume3 glyph.
      mixerSettings_.Content(SymbolGlyph(page_, 0xe995));
  }
  float MixerWidth() const {
    // A list deferred from the first measure has no ActualWidth yet.
    const double width = mixerList_.ActualWidth();
    return float(width > 0 ? width : std::max(1., page_.ActualWidth()));
  }
  Journal mixerPress_;
  void PrepareMixerPress() noexcept {
    mixerPress_.Restore();
    try {
      if (restoring_ || !prepared_ || expanded_ || !mixerButton_.IsPressed() ||
          mixerList_.Visibility() != X::Visibility::Collapsed ||
          !mixerList_.Items().Size() || mixerList_.ContainerFromIndex(0))
        return;
      // Allow XAML to realize the list during the press, without allocating
      // space for it. A release or cancellation restores the collapsed state.
      mixerPress_.Save(mixerList_, X::UIElement::VisibilityProperty());
      mixerPress_.Save(mixerList_, X::FrameworkElement::HeightProperty());
      mixerPress_.Save(mixerList_, X::FrameworkElement::MarginProperty());
      mixerPress_.Save(mixerList_, X::UIElement::OpacityProperty());
      mixerPress_.Save(mixerList_, X::UIElement::IsHitTestVisibleProperty());
      mixerList_.IsHitTestVisible(false);
      mixerList_.Opacity(0);
      // The virtualizing panel needs a nonempty viewport. Compensate its
      // height in the zero-margin stack so the visible footer stays put.
      double height = std::min(PanelCap(), 38. * mixerList_.Items().Size());
      mixerList_.Margin({0, 0, 0, -height});
      mixerList_.Height(height);
      mixerList_.Visibility(X::Visibility::Visible);
    } catch (...) {
      mixerPress_.Restore();
    }
  }
  void ApplyExpanded(bool animate) {
    mixerPress_.Restore();
    if (holding_) {
      holding_ = false;
      openHold_ = openRebuilt_ = false;
      if (holdTimer_)
        holdTimer_.Stop();
    }
    holdAnimation_ = false;
    ClearSnapshot();
    if (animation_)
      animation_.Stop();
    auto rotation = arrow_.RenderTransform().try_as<M::RotateTransform>();
    if (!rotation) {
      rotation = M::RotateTransform();
      arrow_.RenderTransformOrigin({.5f, .5f});
      arrow_.RenderTransform(rotation);
    }
    arrowStart_ = rotation.Angle();
    X::Automation::AutomationProperties::SetHelpText(
        mixerButton_, expanded_
                          ? sound::Text(L"Expanded", L"Развернут", L"Expandido", L"Erweitert",
                                        L"Expandido", L"已展开")
                          : sound::Text(L"Collapsed", L"Свернут", L"Contraído", L"Eingeklappt",
                                        L"Recolhido", L"已折叠"));
    if (!animate || !winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled()) {
      hideUnnamed_ = false;
      rotation.Angle(expanded_ ? 180 : 0);
      mixerList_.Height(NAN);
      mixerList_.Opacity(1);
      mixerList_.Visibility(expanded_ ? X::Visibility::Visible : X::Visibility::Collapsed);
      return;
    }
    hideUnnamed_ = expanded_;
    from_ = mixerList_.Visibility() == X::Visibility::Visible ? mixerList_.ActualHeight() : 0;
    mixerList_.Visibility(X::Visibility::Visible);
    mixerList_.Height(NAN);
    const float width = MixerWidth();
    mixerList_.Measure({width, INFINITY});
    // Rows realized by this measure (first expansion after a collapsed opening)
    // get hidden apps and 38 DIP heights before the target height is taken.
    if (expanded_)
      try {
        PrepareMixerRows();
        AlignTextBaselines();
        mixerList_.Measure({width, INFINITY});
      } catch (...) {
        Wh_Log(L"ExpandPrepareError %08X", winrt::to_hresult());
      }
    to_ = expanded_ ? mixerList_.DesiredSize().Height : 0;
    mixerList_.Height(from_);
    start_ = NowMs();
    EnsureAnimation();
    animation_.Start();
    StartAnimationLoop();
  }
  static double NowMs() {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return double(c.QuadPart) * 1000. / double(f.QuadPart);
  }
  std::function<void()> animationFrame_;
  bool renderingOn_ = false;
  winrt::event_token renderingToken_{};
  void StartAnimationLoop() {
    if (renderingOn_)
      return;
    renderingOn_ = true;
    renderingToken_ = M::CompositionTarget::Rendering([this](auto &&, auto &&) {
      try {
        if (!animation_ || !animation_.IsEnabled()) {
          StopAnimationLoop();
          return;
        }
        if (animationFrame_)
          animationFrame_();
      } catch (...) {
        Wh_Log(L"AnimationFrameError %08X", winrt::to_hresult());
      }
    });
  }
  void StopAnimationLoop() {
    if (!renderingOn_)
      return;
    renderingOn_ = false;
    try {
      M::CompositionTarget::Rendering(renderingToken_);
    } catch (...) {
    }
  }
  void EnsureAnimation() {
    if (animation_)
      return;
    // The timer only marks the animation as running; frames come from
    // CompositionTarget.Rendering (one per rendered frame instead of a 16 ms
    // DispatcherTimer beating against vsync), time from QPC (GetTickCount64
    // moves in ~16 ms steps). The panel height and the list's natural height are
    // measured every frame: the first natural height is measured before the rows
    // are re-styled, so a height derived once overshoots.
    animation_ = X::DispatcherTimer();
    animation_.Interval(std::chrono::hours(1));
    animationTick_ = animation_.Tick([](auto &&, auto &&) {});
    animationFrame_ = [this] {
      auto t = std::min(1., (NowMs() - start_) / 220.);
      auto eased = PanelEase(t);
      // The shell may still add/reorder sessions while the list expands:
      // prepare new rows and re-measure the natural target on every tick.
      // A rebuild seen by the timer before LayoutUpdated must still be held.
      if (holdAnimation_ && expanded_ && t < 1)
        try {
          if (IsRebuild(rowItems_, RowItems())) {
            StartHold();
            return;
          }
        } catch (...) {
        }
      // When an already sized mixer appears, only opacity changes. Repeated
      // Height(NAN) / Measure / Height(value) invalidates the entire page.
      bool fadeOnly = holdAnimation_ && !crossfade_ && !rowsDirty_ && !sizePending_ &&
                      std::abs(to_ - from_) < .25 && std::abs(arrowStart_ - 180.) < .25;
      if (expanded_ && t < 1 && !fadeOnly)
        try {
          if (rowsDirty_ || RowSignature() != rowSignature_) {
            PrepareMixerRows();
            AlignTextBaselines();
          }
          mixerList_.Height(NAN);
          mixerList_.Measure({float(std::max(1., mixerList_.ActualWidth())), INFINITY});
          to_ = mixerList_.DesiredSize().Height;
        } catch (...) {
        }
      if (!fadeOnly) {
        mixerList_.Height(from_ + (to_ - from_) * eased);
        arrow_.RenderTransform().as<M::RotateTransform>().Angle(
            arrowStart_ + ((expanded_ ? 180. : 0.) - arrowStart_) * eased);
      }
      if (crossfade_) {
        auto f = std::min(1., t * 220 / 160);
        mixerList_.Opacity(1);
        if (itemsHost_)
          itemsHost_.Opacity(f);
        if (snapshotBrush_)
          snapshotBrush_.Opacity(1 - f);
      } else
        mixerList_.Opacity(expanded_ ? std::min(1., t * 220 / 160)
                                     : std::max(0., 1 - t * 220 / 160));
      if (fadeOnly && t * 220 < 160)
        return;
      if (t >= 1 || fadeOnly) {
        animation_.Stop();
        hideUnnamed_ = false;
        holdAnimation_ = false;
        ClearSnapshot();
        ScheduleRowsRecheck();
        mixerList_.Height(NAN);
        mixerList_.Opacity(1);
        mixerList_.Visibility(expanded_ ? X::Visibility::Visible : X::Visibility::Collapsed);
      }
      ResizeNative();
    };
  }
  void FitMixerSystemGlyphs(P::ToggleButton const &toggle) {
    double size = FittedGlyphSize(page_);
    // Preserve native glyph bindings and application images. Only font glyphs
    // (System Sounds and the native application fallback) use our symbol size.
    Find(toggle, [&](auto const &element) {
      if (auto glyph = element.template try_as<C::FontIcon>()) {
        if (glyph.FontSize() != size)
          Set(glyph, C::FontIcon::FontSizeProperty(), winrt::box_value(size));
        if (glyph.Width() != size)
          Set(glyph, X::FrameworkElement::WidthProperty(), winrt::box_value(size));
        if (glyph.Height() != size)
          Set(glyph, X::FrameworkElement::HeightProperty(), winrt::box_value(size));
        if (glyph.Margin() != X::Thickness{})
          Set(glyph, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
        if (glyph.HorizontalAlignment() != X::HorizontalAlignment::Center)
          Set(glyph, X::FrameworkElement::HorizontalAlignmentProperty(),
              winrt::box_value(X::HorizontalAlignment::Center));
        if (glyph.VerticalAlignment() != X::VerticalAlignment::Center)
          Set(glyph, X::FrameworkElement::VerticalAlignmentProperty(),
              winrt::box_value(X::VerticalAlignment::Center));
      }
      return false;
    });
  }
  void PrepareMixerRows() {
    SliderGeometry(master_);
    SliderGeometry(microphone_);
    if (!expanded_ && mixerList_.Visibility() == X::Visibility::Collapsed) {
      AlignRows();
      rowsDirty_ = pendingRows_ = false;
      return;
    }
    auto style = Resource(page_, L"HeaderIconSliderStyle").try_as<X::Style>();
    std::vector<C::Slider> found;
    Find(mixerList_, [&](auto const &e) {
      if (auto s = e.template try_as<C::Slider>(); s && s.Name() == L"AppVolumeLevel")
        found.push_back(s);
      return false;
    });
    for (auto const &s : found)
      App(s, style);
    bool pending = false;
    for (auto const &row : rows_)
      if (auto root = row->root.get()) {
        if (auto toggle = row->toggle.get())
          FitMixerSystemGlyphs(toggle);
        auto slider = row->slider.get();
        if (slider && RowModel(slider) != row->model) {
          row->model = RowModel(slider);
          row->last = slider.Value() > 0 ? slider.Value() : 50;
          row->beforeValid = false;
          row->unnamedSince = 0;
        }
        // AppName once per row model (it was read on every pass, dozens of times per
        // opening). Re-read only while the binding has not resolved it yet.
        std::wstring name;
        if (row->nameModel == row->model && !row->name.empty())
          name = row->name;
        else {
          name = String(ReadModel(row->model, L"AppName"));
          row->name = name;
          row->nameModel = row->model;
        }
        if (name.empty())
          name = root.Name();
        // A new row whose binding has not resolved yet cannot be matched against
        // the hidden-app list; keep it transparent for at most 500 ms.
        bool unnamed = name.empty();
        if (unnamed) {
          auto now = GetTickCount64();
          if (!row->unnamedSince)
            row->unnamedSince = now;
          if (now - row->unnamedSince < 500)
            pending = true;
          else
            unnamed = false;
        } else
          row->unnamedSince = 0;
        X::FrameworkElement container = root;
        for (auto p = Parent(root); p && p != mixerList_; p = Parent(p))
          if (p.try_as<C::ListViewItem>()) {
            container = p;
            break;
          }
        if (auto item = container.try_as<C::ListViewItem>();
            item && styledContainers_.insert(winrt::get_abi(item)).second) {
          Set(item, X::UIElement::TransitionsProperty(),
              X::Media::Animation::TransitionCollection());
          Set(item, C::ContentControl::ContentTransitionsProperty(),
              X::Media::Animation::TransitionCollection());
        }
        journal_.Save(container, X::UIElement::VisibilityProperty());
        container.Visibility(sound::Hidden(settings_.hidden, name, L"") ? X::Visibility::Collapsed
                                                              : X::Visibility::Visible);
        journal_.Save(container, X::UIElement::OpacityProperty());
        container.Opacity(unnamed && hideUnnamed_ ? 0 : 1);
      }
    AlignRows();
    rowsDirty_ = false;
    rowSignature_ = RowSignature();
    rowItems_ = RowItems();
    pendingRows_ = pending;
    // Unresolved rows are re-checked by a timer on the next frame. Keeping
    // rowsDirty_ set made every LayoutUpdated re-layout: XAML layout cycle,
    // ShellHost 0xc000027b in Windows.UI.Xaml.dll when Spatial sound changed.
    if (pending)
      ScheduleRowsRecheck();
  }
  double PanelCap() const {
    auto root = page_.XamlRoot();
    double scale = root ? root.RasterizationScale() : 1.;
    MONITORINFO monitor{sizeof(monitor)};
    double cap = GetMonitorInfoW(MonitorFromWindow(host_, MONITOR_DEFAULTTONEAREST), &monitor)
                     ? (monitor.rcWork.bottom - monitor.rcWork.top) / scale - 24
                     : (root ? root.Size().Height - 24 : page_.ActualHeight());
    return std::floor(cap * scale) / scale;
  }
  void SetPanelHeight(double value) {
    if (frame_ && value > 0) {
      *ownedHeight_ = value;
      frame_.Height(value);
    }
  }
  static void OpenDeviceProperties(std::wstring const &id) {
    auto uri = sound::AudioDevicePropertiesUri(id);
    if (!uri.empty())
      ShellExecuteW(nullptr, L"open", uri.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
  }
  C::Slider EndpointSlider(C::Grid const &row, X::Style const &style, PCWSTR name) {
    C::Slider slider;
    slider.Style(style);
    slider.MinWidth(0);
    slider.MinHeight(0);
    slider.Height(32);
    slider.Margin({12, 0, 12, 0});
    slider.Maximum(100);
    slider.StepFrequency(1);
    X::Automation::AutomationProperties::SetName(slider, name);
    C::Grid::SetColumn(slider, 1);
    row.Children().Append(slider);
    return slider;
  }
  C::Button VolumeLevelButton() {
    auto button = Button(page_, sound::Text(
        L"Set volume to 100", L"Установить громкость на 100 %", L"Establecer el volumen al 100 %",
        L"Lautstärke auf 100 % einstellen", L"Definir o volume como 100%", L"将音量设为 100%"));
    button.VerticalAlignment(X::VerticalAlignment::Center);
    C::TextBlock text;
    text.FontSize(12);
    text.TextAlignment(X::TextAlignment::Center);
    text.HorizontalAlignment(X::HorizontalAlignment::Center);
    text.VerticalAlignment(X::VerticalAlignment::Center);
    // Keep the title's font and theme color even when the button is disabled at 100.
    if (pageTitle_) {
      text.FontFamily(pageTitle_.FontFamily());
      D::Binding binding;
      binding.Source(pageTitle_);
      binding.Path(X::PropertyPath(L"Foreground"));
      text.SetBinding(C::TextBlock::ForegroundProperty(), binding);
    } else if (auto font = Resource(page_, L"ContentControlThemeFontFamily").try_as<M::FontFamily>()) {
      text.FontFamily(font);
    }
    button.Content(text);
    return button;
  }
  static void UpdateEndpointLevelButton(C::Button const &button, double value) {
    auto text = button.Content().as<C::TextBlock>();
    auto label = std::isfinite(value) ? std::to_wstring(std::lround(value)) : L"\u2014";
    if (text.Text() != label)
      text.Text(label);
    auto enabled = sound::CanResetVolume(value);
    if (button.IsEnabled() != enabled)
      button.IsEnabled(enabled);
  }
  C::Button EndpointLevelButton(C::Grid const &row, C::Slider const &slider,
                                sound::WheelVolume &wheel, PCWSTR automationId) {
    auto button = VolumeLevelButton();
    button.HorizontalAlignment(X::HorizontalAlignment::Center);
    UpdateEndpointLevelButton(button, NAN);
    X::Automation::AutomationProperties::SetAutomationId(button, automationId);
    C::Grid::SetColumn(button, 2);
    row.Children().Append(button);
    Keep(button.Click(winrt::auto_revoke, [slider, &wheel](auto &&, auto &&) {
      if (slider.IsEnabled() && sound::CanResetVolume(slider.Value())) {
        wheel = {};
        slider.Value(100);
      }
    }));
    return button;
  }
  void WatchEndpointSlider(C::Slider const &slider, sound::WheelVolume &wheel) {
    revoke_.push_back([tip = UseNativeSliderToolTip(slider, journal_)] { tip->Stop(); });
    ListenVolumeWheel(
        slider, [this, slider, &wheel](auto &&, X::Input::PointerRoutedEventArgs const &args) {
          try {
            if (!slider.IsEnabled())
              return;
            auto properties = args.GetCurrentPoint(slider).Properties();
            int delta = properties.MouseWheelDelta();
            if (properties.IsHorizontalMouseWheel() || !delta)
              return;
            if (!args.Handled()) {
              args.Handled(true);
              slider.Value(wheel.Next(slider.Value(), slider.Minimum(), slider.Maximum(),
                                      delta, settings_.volumeWheelStep));
            }
          } catch (...) {
            Wh_Log(L"Endpoint volume wheel: %08X", winrt::to_hresult());
          }
        }, revoke_);
  }
  static X::FrameworkElement DeviceSettingsIcon() {
    return Icon(L"device-settings", 16, 2);
  }
  void MicrophoneRow(X::Style const &sliderStyle) {
    microphoneRow_ = Grid(L"32,*,32");
    microphoneRow_.Visibility(X::Visibility::Collapsed);
    footerRows_.Children().Append(microphoneRow_);
    microphoneMute_ = Button(page_, L"");
    X::Automation::AutomationProperties::SetAutomationId(microphoneMute_, L"NativeSoundInputMute");
    microphoneRow_.Children().Append(microphoneMute_);
    microphone_ = EndpointSlider(microphoneRow_, sliderStyle, sound::Text(
        L"Microphone volume", L"Громкость микрофона", L"Volumen del micrófono",
        L"Mikrofonlautstärke", L"Volume do microfone", L"麦克风音量"));
    X::Automation::AutomationProperties::SetAutomationId(microphone_, L"NativeSoundInputVolume");
    microphoneSettings_ = Button(page_, sound::Text(
        L"Input device settings", L"Параметры устройства ввода", L"Configuración del dispositivo de entrada",
        L"Einstellungen des Eingabegeräts", L"Configurações do dispositivo de entrada", L"输入设备设置"));
    X::Automation::AutomationProperties::SetAutomationId(microphoneSettings_, L"NativeSoundInputProperties");
    microphoneSettings_.Content(DeviceSettingsIcon());
    C::Grid::SetColumn(microphoneSettings_, 2);
    microphoneRow_.Children().Append(microphoneSettings_);
    microphoneLevelButton_ = EndpointLevelButton(microphoneRow_, microphone_, microphoneWheel_,
                                                 L"NativeSoundInputPercentage");
    PositionMicrophoneSettings();
    Keep(microphoneSettings_.Click(winrt::auto_revoke, [this](auto &&, auto &&) {
      auto state = audio_.Get();
      if (sound::ShowMicrophoneRow(settings_.sound, state))
        OpenDeviceProperties(state.inputId);
    }));
    Keep(microphoneMute_.Click(winrt::auto_revoke, [this](auto &&, auto &&) {
      if (settings_.sound.microphoneAuto && !microphoneId_.empty())
        microphonePending_ = audio_.Send({sound::Action::InputMute, microphoneId_});
    }));
    Keep(microphone_.ValueChanged(winrt::auto_revoke, [this](auto &&, auto const &args) {
      UpdateEndpointLevelButton(microphoneLevelButton_, args.NewValue());
      if (!microphoneSync_ && settings_.sound.microphoneAuto && !microphoneId_.empty())
        microphonePending_ = audio_.Send(
            {sound::Action::InputVolume, microphoneId_, float(args.NewValue() / 100)});
    }));
    WatchEndpointSlider(microphone_, microphoneWheel_);
  }
  void PositionMicrophoneSettings() {
    if (!microphoneSettings_)
      return;
    bool device = settings_.sound.microphoneDeviceSettings;
    microphoneSettings_.Visibility(device ? X::Visibility::Visible : X::Visibility::Collapsed);
    microphoneLevelButton_.Visibility(device ? X::Visibility::Collapsed : X::Visibility::Visible);
  }
  void ApplyMicrophone(sound::Snapshot const &state) {
    if (!microphone_)
      return;
    auto visible = sound::ShowMicrophoneRow(settings_.sound, state);
    auto visibility = visible ? X::Visibility::Visible : X::Visibility::Collapsed;
    if (microphoneRow_.Visibility() != visibility) {
      microphoneRow_.Visibility(visibility);
      sizePending_ = true;
    }
    // A cached snapshot reserves the row during the first audio query. Never
    // send a command to a device until the new worker confirms its identity.
    bool live = visible && state.revision != 0;
    if (microphone_.IsEnabled() != live)
      microphone_.IsEnabled(live);
    auto id = live ? state.inputId : std::wstring{};
    if (id != microphoneId_) {
      microphoneId_ = std::move(id);
      microphonePending_ = 0;
      microphoneWheel_ = {};
    }
    if (!visible || state.applied < microphonePending_)
      return;
    auto value = sound::EndpointVolumePercent(state.inputVolume, state.inputMuted);
    if (microphone_.Value() != value) {
      microphoneSync_ = true;
      microphone_.Value(value);
      microphoneSync_ = false;
    }
    UpdateEndpointLevelButton(microphoneLevelButton_, microphone_.Value());
    if (microphoneMute_.IsEnabled() != (live && state.inputMuteAvailable))
      microphoneMute_.IsEnabled(live && state.inputMuteAvailable);
    if (microphoneMuted_ != state.inputMuted) {
      microphoneMuted_ = state.inputMuted;
      microphoneMute_.Content(MicrophoneGlyph(page_, state.inputMuted));
      auto name = state.inputMuted
          ? sound::Text(L"Unmute microphone", L"Включить звук микрофона", L"Activar el sonido del micrófono",
                        L"Mikrofonstummschaltung aufheben", L"Reativar o som do microfone", L"取消麦克风静音")
          : sound::Text(L"Mute microphone", L"Выключить звук микрофона", L"Silenciar el micrófono",
                        L"Mikrofon stummschalten", L"Silenciar microfone", L"将麦克风静音");
      X::Automation::AutomationProperties::SetName(microphoneMute_, name);
      C::ToolTipService::SetToolTip(microphoneMute_, winrt::box_value(name));
    }
  }
  void Master(X::Style const &sliderStyle) {
    // Keep the actual Footer and its native group/border visible. The shell uses
    // that slot when measuring the advanced page; a sibling is not equivalent.
    // The SV/VM divider in the colour of the Quick Settings block divider.
    {
      journal_.Save(footerBorder_, C::Border::BorderBrushProperty());
      journal_.Save(footerBorder_, C::Border::BorderThicknessProperty());
      // 1 DIP like the other dividers (one pixel at 125%).
      footerBorder_.BorderThickness({0, 1, 0, 0});
      FooterLine();
      Keep(footerBorder_.ActualThemeChanged(winrt::auto_revoke, [this](auto &&, auto &&) {
        try {
          if (footerBorder_)
            FooterLine();
          if (inputBlock_)
            PaintDivider(inputBlock_, page_);
        } catch (...) {
        }
      }));
    }
    auto original = footerBorder_.Child();
    footerRows_ = C::StackPanel();
    MicrophoneRow(sliderStyle);
    footer_ = Grid(L"32,*,32");
    footer_.Name(L"NativeSoundMasterRow");
    footerRows_.Children().Append(footer_);
    FooterMargins();
    masterIcon_ = Button(page_, sound::Text(L"Turn sound on or off", L"Включить или выключить звук",
                          L"Activar o desactivar el sonido", L"Ton ein- oder ausschalten",
                          L"Ativar ou desativar o som", L"打开或关闭声音"));
    masterIcon_.Content(VolumeGlyph(page_, 3));
    if (settings_.altSoundVolume)
      try {
        masterAnimation_ = std::make_shared<AnimatedVolume>();
        masterIcon_.Content(masterAnimation_->Isolated());
      } catch (...) {
        Wh_Log(L"MasterAnimationError %08X", winrt::to_hresult());
      }
    footer_.Children().Append(masterIcon_);
    master_ = EndpointSlider(footer_, sliderStyle, sound::Text(
        L"System volume", L"Общая громкость", L"Volumen del sistema", L"Systemlautstärke",
        L"Volume do sistema", L"系统音量"));
    auto settings = Button(page_, sound::Text(L"Sound settings", L"Параметры звука",
                           L"Configuración de sonido", L"Soundeinstellungen",
                           L"Configurações de som", L"声音设置"));
    soundSettings_ = settings;
    X::Automation::AutomationProperties::SetAutomationId(settings, L"NativeSoundSettings");
    C::Grid::SetColumn(settings, 2);
    footer_.Children().Append(settings);
    auto nativeBorder = footerBorder_;
    outputSettings_ = Button(page_, sound::Text(
        L"Output device settings", L"Параметры устройства вывода", L"Configuración del dispositivo de salida",
        L"Einstellungen des Ausgabegeräts", L"Configurações do dispositivo de saída", L"输出设备设置"));
    X::Automation::AutomationProperties::SetAutomationId(outputSettings_, L"NativeSoundOutputProperties");
    outputSettings_.Content(DeviceSettingsIcon());
    outputSettings_.Visibility(X::Visibility::Collapsed);
    outputSettings_.IsEnabled(false);
    C::Grid::SetColumn(outputSettings_, 2);
    footer_.Children().Append(outputSettings_);
    masterLevelButton_ = EndpointLevelButton(footer_, master_, masterWheel_, L"NativeSoundMasterPercentage");
    masterLevelButton_.Visibility(X::Visibility::Collapsed);
    Keep(outputSettings_.Click(winrt::auto_revoke, [this](auto &&, auto &&) {
      OpenDeviceProperties(audio_.Get().outputId);
    }));
    nativeBorder.Child(footerRows_);
    journal_.undo.push_back([nativeBorder, original] { nativeBorder.Child(original); });
    Keep(settings.Click(winrt::auto_revoke, [](auto &&, auto &&) {
      ShellExecuteW(nullptr, L"open", L"ms-settings:sound", nullptr, nullptr, SW_SHOWNORMAL);
    }));
    Keep(master_.ValueChanged(winrt::auto_revoke, [this](auto &&, auto const &args) {
      UpdateEndpointLevelButton(masterLevelButton_, master_.IsEnabled() ? args.NewValue() : NAN);
      if (!sync_) {
        userChangeAt_ = GetTickCount64();
        auto value = float(args.NewValue() / 100);
        pending_ = audio_.Send({sound::Action::MasterVolume, L"", value});
        MasterGlyph(value, value <= 0);
      }
    }));
    WatchEndpointSlider(master_, masterWheel_);
    Keep(masterIcon_.Click(winrt::auto_revoke, [this](auto &&, auto &&) {
      pending_ = audio_.Send({sound::Action::MasterMute});
    }));
  }
  void AlignSettingsHeader() {
    if (!settings_.sound.SettingsInHeader() || !headerSettingsOverlay_.IsLoaded() ||
        !headerBack_.IsLoaded() || headerBack_.ActualWidth() <= 0 ||
        page_.ActualWidth() <= 0)
      return;
    auto back = headerBack_.TransformToVisual(page_).TransformPoint(
        {float(headerBack_.ActualWidth()), 0});
    auto leftInPage = page_.ActualWidth() - back.X;
    auto position = page_.TransformToVisual(headerSettingsOverlay_).TransformPoint(
        {float(leftInPage), back.Y});
    auto previousLeft = C::Canvas::GetLeft(headerSettingsSlot_);
    auto previousTop = C::Canvas::GetTop(headerSettingsSlot_);
    if (!std::isfinite(previousLeft) || std::abs(previousLeft - position.X) > .01)
      C::Canvas::SetLeft(headerSettingsSlot_, position.X);
    if (!std::isfinite(previousTop) || std::abs(previousTop - position.Y) > .01)
      C::Canvas::SetTop(headerSettingsSlot_, position.Y);
    if (headerSettingsSlot_.Visibility() != X::Visibility::Visible)
      headerSettingsSlot_.Visibility(X::Visibility::Visible);
  }
  void PrepareSettingsHeader() {
    // The header's native container can be narrow. Host the overlay in a
    // common grid so its coordinates cover both the header and the footer.
    C::Grid grid{nullptr};
    for (auto ancestor = Parent(footerBorder_); ancestor; ancestor = Parent(ancestor)) {
      if (auto candidate = ancestor.try_as<C::Grid>();
          candidate && ContainsControl(candidate, headerBack_)) {
        grid = candidate;
        break;
      }
      if (ancestor == page_)
        break;
    }
    if (!grid)
      return;
    headerSettingsOverlay_ = C::Canvas();
    C::Grid::SetColumnSpan(headerSettingsOverlay_, std::max(1u, grid.ColumnDefinitions().Size()));
    C::Grid::SetRowSpan(headerSettingsOverlay_, std::max(1u, grid.RowDefinitions().Size()));
    headerSettingsSlot_ = C::Grid();
    headerSettingsSlot_.Width(headerBack_.Width());
    headerSettingsSlot_.Height(headerBack_.Height());
    headerSettingsSlot_.Visibility(X::Visibility::Collapsed);
    headerSettingsOverlay_.Children().Append(headerSettingsSlot_);
    Add(grid, headerSettingsOverlay_);
    Keep(page_.LayoutUpdated(winrt::auto_revoke, [this](auto &&, auto &&) {
      try {
        AlignSettingsHeader();
      } catch (winrt::hresult_error const &) {
        // Layout can fire while the shell is detaching the page.
      }
    }));
  }
  void PositionSoundSettings() {
    if (!soundSettings_)
      return;
    bool inHeader = settings_.sound.SettingsInHeader();
    if (!headerSettingsSlot_) {
      if (inHeader)
        Wh_Log(L"Sound header layout unavailable; keeping the settings button beside volume");
      SettingsGear(soundSettings_);
      return;
    }
    auto target = inHeader ? headerSettingsSlot_ : footer_;
    auto previous = inHeader ? footer_ : headerSettingsSlot_;
    uint32_t index;
    if (previous.Children().IndexOf(soundSettings_, index)) {
      previous.Children().RemoveAt(index);
      C::Grid::SetColumn(soundSettings_, inHeader ? 0 : 2);
      target.Children().Append(soundSettings_);
    }
    using Right = sound::SystemVolumeRight;
    auto right = settings_.sound.systemVolumeRight;
    outputSettings_.Visibility(right == Right::DeviceSettings ? X::Visibility::Visible : X::Visibility::Collapsed);
    masterLevelButton_.Visibility(right == Right::Percentage ? X::Visibility::Visible : X::Visibility::Collapsed);
    if (!inHeader)
      headerSettingsSlot_.Visibility(X::Visibility::Collapsed);
    SettingsGear(soundSettings_);
  }
  void ApplySpatialVisibility() {
    if (settings_.sound.spatialSound) {
      spatialVisibilityJournal_.Restore();
      return;
    }
    if (auto menu = MenuFor(MenuKind::Spatial); menu && menu->open)
      menu->flyout.Hide();
    auto collapse = [&](X::FrameworkElement const &element) {
      spatialVisibilityJournal_.Save(element, X::UIElement::VisibilityProperty());
      element.Visibility(X::Visibility::Collapsed);
    };
    if (spatialSection_)
      collapse(spatialSection_);
    else if (spatialPicker_) {
      collapse(spatialHeading_);
      collapse(spatialPicker_);
    }
  }

public:
  explicit SoundPage(X::FrameworkElement const &page, HWND host, sound::Snapshot &cache,
                     std::function<void()> volumeChanged)
      : page_(page), host_(host), lastAudio(cache), settings_(SettingsSnapshot()),
        volumeChanged_(std::move(volumeChanged)) {
    BeginExitWork(page_);
  }
  void MasterGlyph(float value, bool muted) {
    if (masterAnimation_)
      try {
        masterAnimation_->Update(value, muted, page_);
        return;
      } catch (...) {
        Wh_Log(L"MasterAnimationError %08X", winrt::to_hresult());
        masterAnimation_.reset();
        glyph_ = -2;
      }
    int glyph = sound::VolumeIcon(value, muted);
    if (glyph != glyph_) {
      glyph_ = glyph;
      masterIcon_.Content(VolumeGlyph(page_, glyph));
    }
  }
  void RefreshMasterNow() {
    if (master_ && page_.IsLoaded()) {
      auto state = State();
      ApplyMaster(state);
      ApplyMicrophone(state);
    }
  }
  void ApplySettings(ModSettings const &next) {
    auto previous = std::exchange(settings_, next);
    if (previous.sound.microphoneAuto != next.sound.microphoneAuto) {
      audio_.EnableInputVolume(next.sound.microphoneAuto);
      ApplyMicrophone(audio_.Get());
    }
    if (previous.sound.microphoneDeviceSettings != next.sound.microphoneDeviceSettings)
      PositionMicrophoneSettings();
    if (previous.sound.spatialSound != next.sound.spatialSound)
      ApplySpatialVisibility();
    if (previous.sound.systemVolumeRight != next.sound.systemVolumeRight)
      PositionSoundSettings();
    if (previous.pillSoundPickers != next.pillSoundPickers)
      ApplyPickerShapes();
    if (previous.altSoundMixer != next.altSoundMixer)
      MixerSettingsIcon();
    if (soundSettings_ && previous.altSoundGear != next.altSoundGear)
      SettingsGear(soundSettings_);
    if (masterIcon_ && previous.altSoundVolume != next.altSoundVolume) {
      masterAnimation_.reset();
      glyph_ = -2;
      if (next.altSoundVolume)
        try {
          masterAnimation_ = std::make_shared<AnimatedVolume>();
          masterIcon_.Content(masterAnimation_->Isolated());
        } catch (...) {
          Wh_Log(L"MasterAnimationError %08X", winrt::to_hresult());
        }
      auto state = State();
      MasterGlyph(state.master, state.muted);
    }
    if (previous.altAppUnmute != next.altAppUnmute)
      for (auto const &row : rows_)
        if (auto slider = row->slider.get()) {
          SetAppMuteIcon(*row, slider);
          ShowLevel(*row, slider.Value());
        }
    if (previous.hidden != next.hidden)
      rowsDirty_ = true;
  }
  sound::Snapshot State() {
    auto s = audio_.Get();
    if (s.revision) {
      lastAudio = s;
      return s;
    }
    if (lastAudio.revision) {
      auto c = lastAudio;
      c.applied = s.applied;
      c.revision = 0;
      return c;
    }
    return s;
  }
  void ApplyMaster(sound::Snapshot const &state) {
    if (outputSettings_ && outputSettings_.IsEnabled() != !state.outputId.empty())
      outputSettings_.IsEnabled(!state.outputId.empty());
    if (!master_ || state.applied < pending_)
      return;
    // While the user moves SV, the echo of an earlier value from Core Audio is
    // not written back into the slider (it pulled the thumb back between drag
    // steps).
    bool dragging = GetTickCount64() - userChangeAt_ < 400;
    sync_ = true;
    master_.IsEnabled(state.masterAvailable);
    masterIcon_.IsEnabled(state.masterAvailable);
    if (!dragging)
      master_.Value(sound::EndpointVolumePercent(state.master, state.muted));
    UpdateEndpointLevelButton(masterLevelButton_, state.masterAvailable ? master_.Value() : NAN);
    sync_ = false;
    if (!dragging)
      MasterGlyph(state.master, state.muted);
  }
  X::FrameworkElement Page() const { return page_; }
  bool Loaded() const {
    // Headings live in a virtualized list and may unload while the footer
    // and other controls are still active.
    return page_ && page_.IsLoaded();
  }
  bool Apply() {
    for (auto e = Parent(page_); e; e = Parent(e))
      if (e.Name() == L"L2Frame") {
        frame_ = e;
        break;
      }
    if (!frame_)
      return false;
    auto outputTitle = PagePart(L"OutputGroupTitle");
    auto output = PagePart(L"ListWithOutputGroupTitle").try_as<C::ListView>();
    auto spatialTitle = PagePart(L"SpatialGroupTitle");
    auto mixer = PagePart(L"MixerGroupTitle");
    auto oldFooter = PagePart(L"Footer").try_as<C::ItemsControl>();
    auto style = Resource(page_, L"HeaderIconSliderStyle").try_as<X::Style>();
    if (!outputTitle || !output || !spatialTitle || !mixer || !oldFooter || !style)
      return false;
    auto spatial = Find(Parent(spatialTitle), [](auto const &e) {
                     return bool(e.template try_as<C::ListView>());
                   }).try_as<C::ListView>();
    auto mixerRoot = Parent(Parent(mixer));
    mixerList_ = Find(mixerRoot, [](auto const &e) {
                   return bool(e.template try_as<C::ListView>());
                 }).try_as<C::ListView>();
    footerBorder_ = Find(oldFooter, [](auto const &e) {
      auto border = e.template try_as<C::Border>();
      return border && border.BorderThickness().Top > 0;
    }).try_as<C::Border>();
    if (!spatial || !mixerList_ || !Parent(output).try_as<C::StackPanel>() || !footerBorder_)
      return false;
    // Overlap endpoint discovery with construction of the XAML controls.
    audio_.Start(volumeChanged_, settings_.sound.microphoneAuto);
    if (auto original = output.ItemContainerStyle())
      pickerBase_ = original.BasedOn();
    for (auto heading : {outputTitle, spatialTitle, mixer})
      NormalizeGroup(heading);
    auto titleText = PagePart(L"PageTitleText").try_as<C::TextBlock>();
    auto title = PagePart(L"PageTitle").try_as<C::TextBlock>();
    pageTitle_ = titleText ? titleText : title;
    for (auto heading : {outputTitle, spatialTitle}) {
      journal_.Save(heading, X::FrameworkElement::MarginProperty());
      heading.Margin({20, 10, 20, HeadingBottom()});
      TextLine(heading.as<C::TextBlock>(), 19.6);
    }
    ConvertList(output, MenuKind::Output, outputTitle.as<C::TextBlock>());
    Input(Parent(outputTitle).as<C::Panel>());
    ConvertList(spatial, MenuKind::Spatial, spatialTitle.as<C::TextBlock>());
    spatialHeading_ = spatialTitle;
    spatialPicker_ = MenuFor(MenuKind::Spatial)->button;
    // Hide the dedicated group along with its margins and separator.
    for (auto group = Parent(spatialTitle); group && group != page_; group = Parent(group)) {
      if (ContainsControl(group, outputTitle) || ContainsControl(group, mixer) ||
          ContainsControl(group, inputBlock_))
        break;
      if (ContainsControl(group, spatialPicker_))
        spatialSection_ = group;
    }
    ApplySpatialVisibility();
    Mixer(mixer.as<C::TextBlock>());
    Master(style);
    if (auto back = PagePart(L"BackButton").try_as<C::Button>()) {
      headerBack_ = back;
      Set(back, X::FrameworkElement::WidthProperty(), winrt::box_value(32.));
      Set(back, X::FrameworkElement::HeightProperty(), winrt::box_value(32.));
      Set(back, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
      Set(back, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
      Set(back, X::FrameworkElement::MarginProperty(),
          winrt::box_value(X::Thickness{16, 0, 12, 0}));
      // The separate journal removes our COM command on both Restore and
      // Abandon without moving controls or reevaluating output selection.
      if (auto original = back.Command()) {
        auto weakPage = winrt::make_weak(page_);
        commandJournal_.Save(back, P::ButtonBase::CommandProperty());
        back.Command(winrt::make<DelayedCommand>(original, [weakPage, original](IInspectable const &p) {
              auto page = weakPage.get();
              X::FrameworkElement frame{nullptr};
              if (page)
                for (auto e = Parent(page); e; e = Parent(e))
                  if (e.Name() == L"L2Frame") {
                    frame = e;
                    break;
                  }
              if (!page || !frame) {
                original.Execute(p);
                return;
              }
              Leave(frame, page, original, p);
            }));
      } else {
        // BackButton has no Command (FullScreenPage.xaml: the shell handles Click
        // in code), and its handler runs before any added one, so the page would be
        // gone before a snapshot. A clone with the same style and glyph takes the
        // clicks; the original stays in place (transparent, no hit testing, not a
        // tab stop) and is clicked through UI Automation once the snapshot is laid
        // over the panel.
        if (auto parent = Parent(back).try_as<C::Panel>()) {
          C::Button clone;
          clone.Style(back.Style());
          clone.Width(back.Width());
          clone.Height(back.Height());
          clone.MinWidth(0);
          clone.MinHeight(0);
          clone.Margin(back.Margin());
          clone.Padding(back.Padding());
          clone.HorizontalAlignment(back.HorizontalAlignment());
          clone.VerticalAlignment(back.VerticalAlignment());
          C::Grid::SetColumn(clone, C::Grid::GetColumn(back));
          C::Grid::SetRow(clone, C::Grid::GetRow(back));
          if (auto icon = back.Content().try_as<C::FontIcon>()) {
            C::FontIcon copy;
            copy.Glyph(icon.Glyph());
            copy.FontSize(icon.FontSize());
            copy.FontFamily(icon.FontFamily());
            copy.MirroredWhenRightToLeft(icon.MirroredWhenRightToLeft());
            clone.Content(copy);
          }
          auto name = X::Automation::AutomationProperties::GetName(back);
          X::Automation::AutomationProperties::SetName(clone, name);
          if (auto tip = C::ToolTipService::GetToolTip(back))
            C::ToolTipService::SetToolTip(clone, tip);
          Set(back, X::UIElement::OpacityProperty(), winrt::box_value(0.));
          Set(back, X::UIElement::IsHitTestVisibleProperty(), winrt::box_value(false));
          Set(back, C::Control::IsTabStopProperty(), winrt::box_value(false));
          uint32_t index = 0;
          parent.Children().IndexOf(back, index);
          Add(parent, clone, index + 1);
          headerBack_ = clone;
          auto weakBack = winrt::make_weak(back);
          auto weakPage = winrt::make_weak(page_);
          Keep(clone.Click(winrt::auto_revoke, [weakBack, weakPage](auto &&, auto &&) {
            auto press = [weakBack] {
              try {
                if (auto b = weakBack.get())
                  if (auto peer = X::Automation::Peers::FrameworkElementAutomationPeer::
                          CreatePeerForElement(b))
                    if (auto invoke =
                            peer.GetPattern(X::Automation::Peers::PatternInterface::Invoke)
                                .try_as<X::Automation::Provider::IInvokeProvider>())
                      invoke.Invoke();
              } catch (...) {
                Wh_Log(L"BackInvokeError %08X", winrt::to_hresult());
              }
            };
            // L2Frame is looked up at click time: Apply finds frame_ only after this
            // handler is created.
            auto page = weakPage.get();
            X::FrameworkElement frame{nullptr};
            if (page)
              for (auto e = Parent(page); e; e = Parent(e))
                if (e.Name() == L"L2Frame") {
                  frame = e;
                  break;
                }
            if (page && frame &&
                winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled()) {
              ExitWithSnapshot(frame, page, press);
              return;
            }
            press();
          }));
        }
      }
    }
    if (headerBack_)
      PrepareSettingsHeader();
    PositionSoundSettings();
    for (auto const &t : {titleText, title})
      if (t) {
        journal_.Save(t, C::TextBlock::TextProperty());
        t.Text(sound::Text(L"Sound", L"Звук", L"Sonido", L"Sound", L"Som", L"声音"));
        TextLine(t, 19.6);
      }
    journal_.Save(page_, X::FrameworkElement::HeightProperty());
    page_.Height(NAN);
    {
      frameJournal_.Save(frame_, X::FrameworkElement::MinHeightProperty());
      frame_.MinHeight(0);
      auto property = X::FrameworkElement::HeightProperty();
      auto original = frame_.ReadLocalValue(property);
      D::BindingBase binding{nullptr};
      if (auto expression = frame_.GetBindingExpression(property))
        binding = expression.ParentBinding();
      auto frame = frame_;
      auto owned = ownedHeight_;
      frameJournal_.undo.push_back([frame, owned, original, property, binding] {
        if (std::isfinite(*owned) && std::abs(frame.Height() - *owned) < .25) {
          if (binding)
            D::BindingOperations::SetBinding(frame, property, binding);
          else if (original == X::DependencyProperty::UnsetValue())
            frame.ClearValue(property);
          else
            frame.SetValue(property, original);
        }
      });
    }
    return true;
  }
  void PrepareInitialLayout() {
    if (preparing_ || !frame_)
      return;
    preparing_ = true;
    try {
      // The VM list keeps its saved Visibility during preparation: collapsing and
      // re-expanding it here forces extra layout passes and shows native rows with
      // zero volume/mute and no app icons. The other VM state is measured by
      // ApplyExpanded only when the user toggles it. No forced
      // page_.UpdateLayout() here: it costs hundreds of milliseconds. Rows,
      // baselines and Frame height are applied in the first LayoutUpdated, after
      // the shell's own layout pass and before that frame is rendered.
      ApplyExpanded(false);
      auto state = State();
      latest_ = state;
      SyncInput(state);
      ApplyMaster(state);
      ApplyMicrophone(state);
      for (auto const &menu : menus_)
        if (menu != input_)
          Summary(menu);
      rowsDirty_ = true;
      prepared_ = true;
      preparing_ = false;
      if (!DataReady(false))
        StartGate();
      RememberHeight();
      StartOpenHold();
      FooterMargins();
    } catch (...) {
      preparing_ = false;
      throw;
    }
  }
  // First opening in a shell session: the native view models load asynchronously
  // ("No output devices found", empty Spatial/VM, then the panel grows). Keep the
  // page content transparent until the data and VM rows are present, max 300 ms.
  std::shared_ptr<Menu> MenuFor(MenuKind kind) {
    for (auto const &m : menus_)
      if (m->kind == kind)
        return m;
    return nullptr;
  }
  bool DataReady(bool rows) {
    auto out = MenuFor(MenuKind::Output), spatial = MenuFor(MenuKind::Spatial);
    if (!out || !out->list.Items().Size() || !out->list.SelectedItem())
      return false;
    // The shell first selects a provisional endpoint (seen: Steam Streaming
    // Microphone with Spatial "Off"); wait until it is Core Audio's default.
    auto state = State();
    std::wstring current;
    for (auto const &d : state.output)
      if (d.current) {
        current = d.name;
        break;
      }
    if (current.empty())
      return false;
    if (auto name = String(ModelValue(out->list.SelectedItem(), L"EndpointFriendlyName"));
        !name.empty() && name != current)
      return false;
    if (settings_.sound.spatialSound && spatial && !spatial->list.Items().Size())
      return false;
    if (!expanded_)
      return true;
    auto n = mixerList_.Items().Size();
    if (!n)
      return false;
    return !rows || (!rowsDirty_ && mixerList_.ContainerFromIndex(n - 1));
  }
  // While the content is hidden the empty surface keeps one height: the last
  // shown height for this VM state (persisted), instead of following the data.
  PCWSTR HeightKey() const {
    return expanded_ ? L"nativeLastHeightExpanded" : L"nativeLastHeightCollapsed";
  }
  double TargetHeight() const {
    return (gating_ || openHold_) && heldHeight_ > 0 ? heldHeight_ : wantedHeight_;
  }
  void RememberHeight() {
    if (gating_ || openHold_ || wantedHeight_ <= 0 || (animation_ && animation_.IsEnabled()))
      return;
    int value = int(std::lround(wantedHeight_ * 100));
    int &saved = expanded_ ? savedExpanded_ : savedCollapsed_;
    if (saved != value) {
      saved = value;
      Wh_SetIntValue(HeightKey(), value);
    }
  }
  void ReserveOpeningHeight() {
    heldHeight_ = Wh_GetIntValue(HeightKey(), 0) / 100.;
    if (heldHeight_ > 0) {
      heldHeight_ = std::min(heldHeight_, PanelCap());
      SetPanelHeight(heldHeight_);
    }
  }
  void StartGate() {
    ReserveOpeningHeight();
    gating_ = heldHeight_ > 0;
    gateJournal_.Save(page_, X::UIElement::OpacityProperty());
    page_.Opacity(0);
    gateStarted_ = GetTickCount64();
    gateStable_ = 0;
    gateLabels_.clear();
    if (!gate_) {
      gate_ = X::DispatcherTimer();
      gate_.Interval(std::chrono::milliseconds(16));
      gateTick_ = gate_.Tick([this](auto &&, auto &&) { GateTick(); });
    }
    gate_.Start();
  }
  void GateTick() {
    if (fading_) {
      auto f = std::min(1., (GetTickCount64() - gateStarted_) / 150.);
      try {
        page_.Opacity(PanelEase(f));
      } catch (...) {
        f = 1;
      }
      if (f >= 1) {
        fading_ = false;
        gate_.Stop();
        gateJournal_.Restore();
      }
      return;
    }
    try {
      if (rowsDirty_) {
        PrepareMixerRows();
        AlignTextBaselines();
        ResizeNative();
      }
      for (auto const &menu : menus_)
        if (menu != input_)
          Summary(menu);
      std::wstring labels;
      for (auto const &menu : menus_)
        labels += std::wstring(menu->label.Text()) + L"|";
      bool ready = DataReady(true);
      gateStable_ = ready && labels == gateLabels_ ? gateStable_ + 1 : ready ? 1 : 0;
      gateLabels_ = labels;
      // Three ticks (~48 ms) with the same labels: provisional selections and new
      // VM row bindings settle before the content is shown.
      if (gateStable_ >= 3 || GetTickCount64() - gateStarted_ >= 400)
        EndGate();
    } catch (...) {
      Wh_Log(L"OpenGateError %08X", winrt::to_hresult());
      EndGate();
    }
  }
  void EndGate() {
    if (gate_)
      gate_.Stop();
    gating_ = false;
    try {
      for (auto const &menu : menus_)
        if (menu != input_)
          Summary(menu);
      ResizeNative();
      RememberHeight();
    } catch (...) {
    }
    if (winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled() && gate_) {
      // 150 ms fade of the page content with the VM easing; the gate timer drives
      // it, the journal restores the native Opacity when it ends.
      fading_ = true;
      gateStarted_ = GetTickCount64();
      gate_.Start();
    } else
      gateJournal_.Restore();
  }
  // Containers and items of the VM list, in order. The shell keeps adding and
  // reordering sessions while the list first expands; the visual tree callback
  // for new rows arrives frames later, so compare on every layout instead.
  std::wstring RowSignature() {
    std::wstring s;
    auto items = mixerList_.Items();
    auto n = items.Size();
    for (uint32_t i = 0; i < n; i++) {
      s += std::to_wstring(
               reinterpret_cast<uintptr_t>(winrt::get_abi(mixerList_.ContainerFromIndex(i)))) +
           L":" + std::to_wstring(reinterpret_cast<uintptr_t>(winrt::get_abi(items.GetAt(i)))) +
           L";";
    }
    return s;
  }
  std::vector<void *> RowItems() {
    std::vector<void *> v;
    auto items = mixerList_.Items();
    for (uint32_t i = 0; i < items.Size(); i++)
      v.push_back(winrt::get_abi(items.GetAt(i)));
    return v;
  }
  // Spatial sound / output changes make the shell replace the whole session
  // collection in steps (seen: 2 unbound rows at 0 with mute, then 5, then
  // values). Hold the VM height, keep the list transparent until the new rows
  // are named and stable (max 500 ms), then fade/resize with the VM animation.
  // A single app starting or closing keeps most items and is not a rebuild.
  static bool IsRebuild(std::vector<void *> const &before, std::vector<void *> const &now) {
    if (before.empty())
      return false;
    size_t kept = 0;
    for (auto p : before)
      if (std::find(now.begin(), now.end(), p) != now.end())
        kept++;
    return kept * 2 < before.size();
  }
  void StartHold() {
    // A second rebuild can follow within ~100 ms (FxSound restores its output
    // after a selection): stop the crossfade and show the rows as before again.
    if (animation_ && animation_.IsEnabled() && holdAnimation_) {
      animation_.Stop();
      holdAnimation_ = false;
    }
    holding_ = true;
    holdStarted_ = GetTickCount64();
    holdStable_ = 0;
    holdSignature_.clear();
    // LayoutUpdated already reports the first intermediate arrangement; hold the
    // height of the last stable one (seen: the panel grew for the empty phase).
    auto held = std::max(0., stableListHeight_ > 0 ? stableListHeight_ : mixerList_.ActualHeight());
    mixerList_.Height(held);
    // Show the rows as they were (snapshot from the OD/SS flyout opening or the
    // maintenance pass) instead of an empty area; crossfade to the new rows.
    if (crossfade_ && snapshotBrush_ && itemsHost_) {
      itemsHost_.Opacity(0);
      snapshotBrush_.Opacity(1);
      mixerList_.Opacity(1);
    } else {
      M::Imaging::RenderTargetBitmap bitmap{nullptr};
      {
        std::lock_guard guard(snapshot_->lock);
        if (snapshot_->bitmap &&
            (snapshot_->items == rowItems_ || GetTickCount64() - snapshot_->at < 3000) &&
            std::abs(snapshot_->height - held) < 1)
          bitmap = snapshot_->bitmap;
      }
      if (!(bitmap && ShowSnapshot(bitmap)))
        mixerList_.Opacity(0);
    }
    if (!holdTimer_) {
      holdTimer_ = X::DispatcherTimer();
      holdTimer_.Interval(std::chrono::milliseconds(16));
      holdTick_ = holdTimer_.Tick([this](auto &&, auto &&) { HoldTick(); });
    }
    holdTimer_.Start();
  }
  void CaptureMixer() {
    if (!expanded_ || holding_ || !mixerList_ ||
        mixerList_.Visibility() != X::Visibility::Visible ||
        (animation_ && animation_.IsEnabled()) || mixerList_.ActualHeight() < 1)
      return;
    auto shared = snapshot_;
    {
      std::lock_guard guard(shared->lock);
      if (shared->capturing)
        return;
      shared->capturing = true;
    }
    try {
      M::Imaging::RenderTargetBitmap bitmap;
      auto items = rowItems_;
      auto height = mixerList_.ActualHeight();
      AfterAsync(bitmap.RenderAsync(mixerList_),
          [shared, bitmap, items, height](winrt::Windows::Foundation::AsyncStatus status) {
            std::lock_guard guard(shared->lock);
            shared->capturing = false;
            if (status == winrt::Windows::Foundation::AsyncStatus::Completed) {
              shared->bitmap = bitmap;
              shared->items = items;
              shared->height = height;
              shared->at = GetTickCount64();
            }
          }, page_, [shared] {
            std::lock_guard guard(shared->lock);
            shared->capturing = false;
          });
    } catch (...) {
      std::lock_guard guard(shared->lock);
      shared->capturing = false;
      Wh_Log(L"SnapshotError %08X", winrt::to_hresult());
    }
  }
  bool ShowSnapshot(M::Imaging::RenderTargetBitmap const &bitmap) {
    try {
      itemsHost_ = Find(mixerList_,
                        [](auto const &e) { return bool(e.template try_as<C::ItemsPresenter>()); });
      if (!itemsHost_)
        return false;
      savedBackground_ = mixerList_.ReadLocalValue(C::Control::BackgroundProperty());
      snapshotBrush_ = M::ImageBrush();
      snapshotBrush_.ImageSource(bitmap);
      snapshotBrush_.Stretch(M::Stretch::Fill);
      mixerList_.Background(snapshotBrush_);
      itemsHost_.Opacity(0);
      mixerList_.Opacity(1);
      crossfade_ = true;
      return true;
    } catch (...) {
      Wh_Log(L"SnapshotError %08X", winrt::to_hresult());
      ClearSnapshot();
      return false;
    }
  }
  void ClearSnapshot() {
    if (!crossfade_ && !snapshotBrush_)
      return;
    crossfade_ = false;
    try {
      if (itemsHost_)
        itemsHost_.ClearValue(X::UIElement::OpacityProperty());
    } catch (...) {
    }
    try {
      if (!savedBackground_ || savedBackground_ == X::DependencyProperty::UnsetValue())
        mixerList_.ClearValue(C::Control::BackgroundProperty());
      else
        mixerList_.SetValue(C::Control::BackgroundProperty(), savedBackground_);
    } catch (...) {
    }
    snapshotBrush_ = nullptr;
    itemsHost_ = nullptr;
    savedBackground_ = nullptr;
  }
  void HoldTick() {
    try {
      if (rowsDirty_ || RowSignature() != rowSignature_) {
        PrepareMixerRows();
        AlignTextBaselines();
      }
      auto n = mixerList_.Items().Size();
      bool ready = n && !pendingRows_ && mixerList_.ContainerFromIndex(n - 1);
      auto sig = RowSignature();
      holdStable_ = ready && sig == holdSignature_ ? holdStable_ + 1 : ready ? 1 : 0;
      holdSignature_ = sig;
      // The shell adds sessions with pauses of more than 48 ms: ~100 ms of quiet.
      auto waited = GetTickCount64() - holdStarted_;
      // A fully bound, unchanged list need not wait for the slow refill
      // timeout. Keep the longer path for missing data and changed sessions.
      bool sameSize = openHold_ && heldHeight_ > 0 && !sizePending_ &&
                      std::abs(wantedHeight_ - heldHeight_) < .25;
      bool settled = holdStable_ >= (openHold_ && !openRebuilt_ ? 12 : 6) ||
                     (sameSize && holdStable_ >= 3 && DataReady(true));
      if (settled || waited >= 600)
        EndHold();
    } catch (...) {
      Wh_Log(L"RebuildHoldError %08X", winrt::to_hresult());
      EndHold();
    }
  }
  void EndHold() {
    if (!holding_)
      return;
    holding_ = false;
    if (holdTimer_)
      holdTimer_.Stop();
    bool opening = openHold_;
    if (opening) {
      openHold_ = false;
      openRebuilt_ = false;
    }
    if (!expanded_ || !winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled()) {
      ClearSnapshot();
      mixerList_.Height(NAN);
      mixerList_.Opacity(1);
      ResizeNative();
      return;
    }
    if (auto rotation = arrow_.RenderTransform().try_as<M::RotateTransform>())
      arrowStart_ = rotation.Angle();
    from_ = mixerList_.ActualHeight();
    // The shell can rebuild the list in several steps after idle. If the
    // final count changed, animate from the reserved panel height once.
    if (opening && !gating_ && heldHeight_ > 0 && wantedHeight_ > 0)
      from_ = std::max(0., from_ + heldHeight_ - wantedHeight_);
    mixerList_.Height(NAN);
    mixerList_.Measure({float(std::max(1., mixerList_.ActualWidth())), INFINITY});
    to_ = mixerList_.DesiredSize().Height;
    mixerList_.Height(from_);
    if (opening && !gating_ && heldHeight_ > 0 && std::abs(to_ - from_) >= .25)
      ResizeNative();
    start_ = NowMs();
    EnsureAnimation();
    holdAnimation_ = true;
    animation_.Start();
    StartAnimationLoop();
  }
  void ScheduleRowsRecheck() {
    if (!rowsTimer_) {
      rowsTimer_ = X::DispatcherTimer();
      rowsTimer_.Interval(std::chrono::milliseconds(16));
      rowsTick_ = rowsTimer_.Tick([this](auto &&, auto &&) {
        rowsTimer_.Stop();
        try {
          if (page_) {
            PrepareMixerRows();
            AlignTextBaselines();
            if (!animation_ || !animation_.IsEnabled())
              ResizeNative();
          }
        } catch (...) {
          Wh_Log(L"RowsRecheckError %08X", winrt::to_hresult());
        }
      });
    }
    if (!rowsTimer_.IsEnabled())
      rowsTimer_.Start();
  }
  // Divider -> SV rail and SV rail -> panel edge: one StepPx each. The divider
  // is a 1 DIP border (one pixel), the SV control 32 DIP (centre at 16).
  void FooterMargins() {
    if (!footerRows_)
      return;
    auto root = page_.XamlRoot();
    double s = root ? root.RasterizationScale() : 1.;
    double step = StepPx(s), half = std::round(16 * s), border = std::max(1., std::round(s));
    footerRows_.Margin({20, (step - border - half) / s, 20, (step - half) / s});
    microphoneRow_.Margin({0, 0, 0, (step - half * 2) / s});
  }
  // The SV divider lies on the footer's base acrylic, the line above All
  // settings on the tiles' layer (#09FFFFFF, = the Sound content's
  // LayerOnAcrylicFillColorDefault overlay). White over white composes:
  // 1-(1-0.035)(1-0.082) = 0.114 -> #1DFFFFFF gives the same pixel as layer +
  // line on any wallpaper.
  void FooterLine() {
    if (DarkTheme(page_))
      footerBorder_.BorderBrush(DarkBaseDivider());
    else
      PaintDivider(footerBorder_, page_);
  }
  void StartOpenHold() {
    if (!expanded_ || holding_ || !mixerList_ ||
        mixerList_.Visibility() != X::Visibility::Visible ||
        !winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled())
      return;
    if (!gating_)
      ReserveOpeningHeight();
    openHold_ = true;
    openRebuilt_ = false;
    holding_ = true;
    holdStarted_ = GetTickCount64();
    holdStable_ = 0;
    holdSignature_.clear();
    mixerList_.Opacity(0);
    if (!holdTimer_) {
      holdTimer_ = X::DispatcherTimer();
      holdTimer_.Interval(std::chrono::milliseconds(16));
      holdTick_ = holdTimer_.Tick([this](auto &&, auto &&) { HoldTick(); });
    }
    holdTimer_.Start();
  }
  ULONGLONG userChangeAt_ = 0;
  void BeforeRender() {
    if (!prepared_ || preparing_)
      return;
    // Every slider step re-lays out its template and raises this pass; the VM
    // row checks (signatures over all containers) are skipped while the SV
    // slider is being moved.
    if (GetTickCount64() - userChangeAt_ < 150 && !rowsDirty_ &&
        !(animation_ && animation_.IsEnabled()))
      return;
    // Safety valve: if our layout work repeats within one timer quantum, the
    // layout manager is iterating; stop contributing instead of risking a cycle.
    {
      auto now = GetTickCount64();
      if (now != layoutWorkTick_) {
        layoutWorkTick_ = now;
        layoutWorkCount_ = 0;
      }
      if (++layoutWorkCount_ > 8) {
        return;
      }
    }
    // Reconcile after the theme template resolves its border thickness.
    // Equal-value guards keep this from contributing another layout pass.
    if (settings_.pillSoundPickers)
      ApplyPickerShapes();
    if ((!holding_ || openHold_) && expanded_ &&
        mixerList_.Visibility() == X::Visibility::Visible &&
        (!(animation_ && animation_.IsEnabled()) || holdAnimation_)) {
      auto items = RowItems();
      bool animating = animation_ && animation_.IsEnabled();
      if (items == rowItems_ && !rowsDirty_) {
        if (!animating && !openRebuilt_)
          stableListHeight_ = mixerList_.ActualHeight();
      } else if (IsRebuild(rowItems_, items)) {
        // Opening: the rows are hidden already; keep the list height of the
        // previous rows while the shell refills it, then wait for it to settle.
        if (openHold_) {
          if (!openRebuilt_) {
            openRebuilt_ = true;
            holdStable_ = 0;
            if (stableListHeight_ > 0)
              mixerList_.Height(stableListHeight_);
          }
        } else
          StartHold();
      }
    }
    if (!rowsDirty_ && mixerList_.Visibility() == X::Visibility::Visible &&
        RowSignature() != rowSignature_)
      rowsDirty_ = true;
    if (rowsDirty_ && expanded_ && animation_ && animation_.IsEnabled()) {
      // Rows changed during the expand animation: prepare them and retarget it.
      PrepareMixerRows();
      AlignTextBaselines();
      auto h = mixerList_.Height();
      mixerList_.Height(NAN);
      mixerList_.Measure({float(std::max(1., mixerList_.ActualWidth())), INFINITY});
      to_ = mixerList_.DesiredSize().Height;
      mixerList_.Height(h);
    }
    if (rowsDirty_) {
      PrepareMixerRows();
      AlignTextBaselines();
      sizePending_ = true;
    }
    if (sizePending_)
      ResizeNative();
    // A shell write of the stock L2 height must not survive until the 200ms
    // maintenance pass. Correct it in layout, while this sound page owns it.
    if (auto target = TargetHeight();
        frame_ && target > 0 &&
        (!std::isfinite(frame_.Height()) || std::abs(frame_.Height() - target) > .25)) {
      SetPanelHeight(target);
    }
  }
  // Level column: the number, or the mute glyph at 0.
  static void ShowLevel(AppRow &row, double value) {
    long n = std::lround(value);
    bool showMute = n <= 0 && row.alternateMute;
    if (row.level)
      row.level.Text(std::to_wstring(n));
    if (row.levelButton) {
      row.levelButton.Visibility(showMute ? X::Visibility::Collapsed : X::Visibility::Visible);
      // At 100 the button is disabled rather than taken out of hit testing: a
      // hit-test change under the pointer leaves the button's pointer-over state
      // set, and its hover plate came back on the next visual state update.
      bool enabled = sound::CanResetVolume(n, row.alternateMute);
      if (row.levelButton.IsEnabled() != enabled)
        row.levelButton.IsEnabled(enabled);
    }
    if (row.levelMute)
      row.levelMute.Visibility(showMute ? X::Visibility::Visible : X::Visibility::Collapsed);
  }
  void SetAppMuteIcon(AppRow &row, C::Slider const &slider) {
    row.alternateMute = settings_.altAppUnmute;
    row.badgeJournal.Restore();
    if (!row.alternateMute)
      return;
    if (!row.levelIcon && row.levelMute)
      try {
        row.levelIcon = std::make_shared<AnimatedVolume>(FittedGlyphSize(page_));
        row.levelIcon->Update(0, true);
        row.levelMute.Content(row.levelIcon->Isolated());
      } catch (...) {
        row.levelIcon.reset();
        Wh_Log(L"AppMuteIconError %08X", winrt::to_hresult());
      }
    auto root = row.root.get();
    auto toggle = row.toggle.get();
    if (!root || !toggle)
      return;
    for (auto const &child : root.Children())
      if (auto e = child.try_as<X::FrameworkElement>();
          e && e != toggle && e != slider && e != row.levelButton &&
          e != row.levelMute && C::Grid::GetColumn(e) == 0) {
        row.badgeJournal.Save(e, X::UIElement::VisibilityProperty());
        e.Visibility(X::Visibility::Collapsed);
      }
  }
  void App(C::Slider const &slider, X::Style const &style) {
    if (appIds_.contains(winrt::get_abi(slider)))
      return;
    auto root = Parent(slider).try_as<C::Grid>();
    if (!root)
      return;
    auto toggle = Find(root, [](auto const &e) {
                    return bool(e.template try_as<P::ToggleButton>());
                  }).try_as<P::ToggleButton>();
    if (!toggle)
      return;
    appIds_.insert(winrt::get_abi(slider));
    auto row = std::make_shared<AppRow>();
    row->root = winrt::make_weak(root);
    row->slider = winrt::make_weak(slider);
    row->model = RowModel(slider);
    if (slider.Value() > 0)
      row->last = slider.Value();
    rows_.push_back(row);
    journal_.Save(slider, X::FrameworkElement::StyleProperty());
    slider.Style(style);
    journal_.Save(slider, X::FrameworkElement::MinWidthProperty());
    slider.MinWidth(0);
    journal_.Save(slider, X::FrameworkElement::MarginProperty());
    slider.Margin({12, 0, 0, 0});
    journal_.Save(root, X::FrameworkElement::MarginProperty());
    root.Margin({20, 0, 64, 0});
    Set(root, X::FrameworkElement::HeightProperty(), winrt::box_value(38.));
    SliderGeometry(slider);
    for (auto prop : {X::FrameworkElement::WidthProperty(), X::FrameworkElement::HeightProperty()})
      journal_.Save(toggle, prop);
    toggle.Width(32);
    toggle.Height(32);
    row->toggle = winrt::make_weak(toggle);
    Set(toggle, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
    Set(toggle, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
    Set(toggle, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
    Set(toggle, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
    Set(toggle, C::Control::PaddingProperty(), winrt::box_value(X::Thickness{}));
    Set(toggle, C::Control::HorizontalContentAlignmentProperty(),
        winrt::box_value(X::HorizontalAlignment::Center));
    Set(toggle, C::Control::VerticalContentAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
    // The app's volume is shown as a number in the column under the SV settings
    // button: 32 DIP wide, 12 DIP after the slider, i.e. inside the row's 64 DIP
    // right margin (negative margin; a Grid does not clip).
    // The number sits in a 32 DIP button with the same hover plate as the mute
    // button: pressing it below 100 sets the app's volume to 100, written to
    // the session's model like the mouse wheel. At 0 the alternate mute icon
    // can replace the number and restore the previous level instead.
    row->levelButton = VolumeLevelButton();
    row->levelButton.HorizontalAlignment(X::HorizontalAlignment::Right);
    row->levelButton.Margin({0, 0, -44, 0});
    row->level = row->levelButton.Content().as<C::TextBlock>();
    row->level.Text(std::to_wstring(std::lround(slider.Value())));
    C::Grid::SetColumnSpan(row->levelButton, std::max(1u, root.ColumnDefinitions().Size()));
    C::Grid::SetRowSpan(row->levelButton, std::max(1u, root.RowDefinitions().Size()));
    Add(root, row->levelButton);
    Keep(row->levelButton.Click(winrt::auto_revoke, [this, row](auto &&, auto &&) {
      try {
        auto s = row->slider.get();
        if (!s)
          return;
        auto value = std::lround(s.Value());
        if (!sound::CanResetVolume(value, row->alternateMute))
          return;
        if (RowModel(s) != row->model)
          row->model = RowModel(s);
        row->wheelTarget = NAN;
        if (!WriteVolume(s, row->model, 100))
          s.Value(100);
      } catch (...) {
        Wh_Log(L"Mixer level button: %08X", winrt::to_hresult());
      }
    }));
    // In alternate icon mode a 32 DIP mute button replaces the number at 0.
    // It runs the app icon's native toggle and the mod's restore through UI Automation.
    {
      auto unmute = sound::Text(L"Unmute", L"Включить звук", L"Activar sonido", L"Stummschaltung aufheben",
                              L"Ativar som", L"取消静音");
      row->levelMute = Button(page_, unmute);
      row->levelMute.HorizontalAlignment(X::HorizontalAlignment::Right);
      row->levelMute.VerticalAlignment(X::VerticalAlignment::Center);
      row->levelMute.Margin({0, 0, -44, 0});
      row->levelMute.Content(VolumeGlyph(page_, -1, FittedGlyphSize(page_)));
      auto weakToggle = winrt::make_weak(toggle);
      Keep(row->levelMute.Click(winrt::auto_revoke, [weakToggle](auto &&, auto &&) {
        try {
          if (auto t = weakToggle.get())
            if (auto peer =
                    X::Automation::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(t))
              if (auto provider = peer.GetPattern(X::Automation::Peers::PatternInterface::Toggle)
                                      .try_as<X::Automation::Provider::IToggleProvider>())
                provider.Toggle();
        } catch (...) {
          Wh_Log(L"MixerUnmuteError %08X", winrt::to_hresult());
        }
      }));
      C::Grid::SetColumnSpan(row->levelMute, std::max(1u, root.ColumnDefinitions().Size()));
      C::Grid::SetRowSpan(row->levelMute, std::max(1u, root.RowDefinitions().Size()));
      Add(root, row->levelMute);
    }
    SetAppMuteIcon(*row, slider);
    ShowLevel(*row, slider.Value());
    // Application images remain shell-owned; native font glyphs keep their
    // bindings and are fitted by PrepareMixerRows when templates are realized.
    // ButtonBase can mark routed input handled before instance subscribers run.
    // Capture the old value even for handled input, before the native Click.
    auto capture = [this, row] {
      if (auto s = row->slider.get()) {
        if (RowModel(s) != row->model) {
          row->model = RowModel(s);
          row->last = s.Value() > 0 ? s.Value() : 50;
        }
        row->before = s.Value();
        row->beforeValid = true;
      }
    };
    auto pressed =
        winrt::box_value(X::Input::PointerEventHandler([capture](auto &&, auto &&) { capture(); }));
    toggle.AddHandler(X::UIElement::PointerPressedEvent(), pressed, true);
    revoke_.push_back(
        [toggle, pressed] { toggle.RemoveHandler(X::UIElement::PointerPressedEvent(), pressed); });
    auto key = winrt::box_value(
        X::Input::KeyEventHandler([capture](auto &&, X::Input::KeyRoutedEventArgs const &args) {
          using K = winrt::Windows::System::VirtualKey;
          if (args.Key() == K::Space || args.Key() == K::Enter)
            capture();
        }));
    toggle.AddHandler(X::UIElement::PreviewKeyDownEvent(), key, true);
    revoke_.push_back(
        [toggle, key] { toggle.RemoveHandler(X::UIElement::PreviewKeyDownEvent(), key); });
    Keep(toggle.Click(winrt::auto_revoke, [this, row](auto &&, auto &&) {
      try {
        if (auto slider = row->slider.get()) {
          if (RowModel(slider) != row->model) {
            row->model = RowModel(slider);
            row->beforeValid = false;
            row->last = slider.Value() > 0 ? slider.Value() : 50;
          }
          auto before = row->beforeValid ? row->before : slider.Value();
          row->beforeValid = false;
          if (before > 0)
            row->last = before;
          auto next = before > 0 ? 0 : row->last;
          WriteVolume(slider, row->model, next);
        }
      } catch (...) {
        Wh_Log(L"Native mute model: %08X", winrt::to_hresult());
      }
    }));
    // Mouse wheel as on SV. Written to the session's model like mute/restore;
    // quick notches add up on the last requested value instead of a slider that
    // has not caught up yet.
    revoke_.push_back([tip = UseNativeSliderToolTip(slider, journal_)] { tip->Stop(); });
    ListenVolumeWheel(
        slider, [this, row](auto &&, X::Input::PointerRoutedEventArgs const &args) {
          try {
            auto s = row->slider.get();
            if (!s || !s.IsEnabled())
              return;
            auto point = args.GetCurrentPoint(s);
            if (point.Properties().IsHorizontalMouseWheel())
              return;
            int delta = point.Properties().MouseWheelDelta();
            if (!delta)
              return;
            if (args.Handled()) {
              return;
            }
            args.Handled(true);
            if (RowModel(s) != row->model) {
              row->model = RowModel(s);
              row->wheelTarget = NAN;
              row->wheel = {};
            }
            auto now = GetTickCount64();
            double base = now - row->wheelAt < 400 && std::isfinite(row->wheelTarget)
                              ? row->wheelTarget
                              : s.Value();
            double next = row->wheel.Next(base, s.Minimum(), s.Maximum(), delta,
                                         settings_.volumeWheelStep);
            if (next != base) {
              row->wheelTarget = next;
              row->wheelAt = now;
              if (!WriteVolume(s, row->model, next))
                s.Value(next);
            }
          } catch (...) {
            Wh_Log(L"MixerWheelError %08X", winrt::to_hresult());
          }
        }, revoke_);
    Keep(slider.ValueChanged(winrt::auto_revoke, [row](auto &&, auto const &args) {
      if (args.NewValue() > 0)
        row->last = args.NewValue();
      ShowLevel(*row, args.NewValue());
    }));
  }
  void Refresh() {
    latest_ = State();
    for (auto const &menu : menus_)
      if (menu != input_)
        Summary(menu);
    auto const &state = latest_;
    ApplyMaster(state);
    ApplyMicrophone(state);
    SyncInput(state);
    for (auto const &menu : menus_)
      if (menu->open)
        CompactRealized(menu);
    PrepareMixerRows();
    AlignTextBaselines();
    AlignRows();
    ResizeNative();
    RememberHeight();
    {
      bool stale;
      {
        std::lock_guard guard(snapshot_->lock);
        stale = !snapshot_->bitmap || snapshot_->items != rowItems_ ||
                GetTickCount64() - snapshot_->at > 2000;
      }
      if (stale)
        CaptureMixer();
    }
  }
  void Restore() {
    if (restoring_)
      return;
    restoring_ = true;
    commandJournal_.Restore();
    CancelExitWork(page_);
    if (gate_) {
      gate_.Stop();
      gate_.Tick(gateTick_);
      gate_ = nullptr;
    }
    if (rowsTimer_) {
      rowsTimer_.Stop();
      rowsTimer_.Tick(rowsTick_);
      rowsTimer_ = nullptr;
    }
    if (holdTimer_) {
      holdTimer_.Stop();
      holdTimer_.Tick(holdTick_);
      holdTimer_ = nullptr;
    }
    holding_ = false;
    openHold_ = false;
    ClearSnapshot();
    fading_ = false;
    gateJournal_.Restore();
    audio_.Stop();
    StopAnimationLoop();
    if (animation_) {
      animation_.Stop();
      animation_.Tick(animationTick_);
      animation_ = nullptr;
    }
    pickerShapeJournal_.Restore();
    gearJournal_.Restore();
    spatialVisibilityJournal_.Restore();
    for (auto const &menu : menus_) {
      menu->flyout.Hide();
      if (menu->arrowStory)
        menu->arrowStory.Stop();
    }
    for (auto &r : revoke_)
      try {
        r();
      } catch (...) {
      }
    revoke_.clear();
    mixerPress_.Restore();
    journal_.Restore();
    frameJournal_.Restore();
    rows_.clear();
    menus_.clear();
    page_ = nullptr;
  }
  // A page Windows has replaced: stop timers, audio and handlers but leave its
  // controls as they are. Restoring it moves the old Output ListView out of its
  // flyout back into the dead page; its selection is then re-evaluated and the
  // shell can switch the default output, and sound stops.
  void Abandon() {
    if (restoring_)
      return;
    restoring_ = true;
    mixerPress_.Restore();
    commandJournal_.Restore();
    CancelExitWork(page_);
    if (gate_) {
      gate_.Stop();
      gate_.Tick(gateTick_);
      gate_ = nullptr;
    }
    if (rowsTimer_) {
      rowsTimer_.Stop();
      rowsTimer_.Tick(rowsTick_);
      rowsTimer_ = nullptr;
    }
    if (holdTimer_) {
      holdTimer_.Stop();
      holdTimer_.Tick(holdTick_);
      holdTimer_ = nullptr;
    }
    holding_ = false;
    openHold_ = false;
    ClearSnapshot();
    fading_ = false;
    gateJournal_.undo.clear();
    gateJournal_.saved.clear();
    audio_.Stop();
    StopAnimationLoop();
    if (animation_) {
      animation_.Stop();
      animation_.Tick(animationTick_);
      animation_ = nullptr;
    }
    pickerShapeJournal_.Restore();
    gearJournal_.Restore();
    spatialVisibilityJournal_.undo.clear();
    spatialVisibilityJournal_.saved.clear();
    for (auto const &menu : menus_) {
      menu->flyout.Hide();
      if (menu->arrowStory)
        menu->arrowStory.Stop();
    }
    for (auto &r : revoke_)
      try {
        r();
      } catch (...) {
      }
    revoke_.clear();
    for (auto const &menu : menus_)
      DetachRetiredPicker(menu->button, menu->flyout);
    journal_.undo.clear();
    journal_.saved.clear();
    frameJournal_.Restore();
    rows_.clear();
    menus_.clear();
    page_ = nullptr;
  }
  ~SoundPage() { Restore(); }
};
} // namespace native









namespace native {
// The Quick Settings slider writes directly to the default render endpoint.
// Windows handles the original mute button. Dragging the slider to zero also mutes.
// Changes made elsewhere arrive through the endpoint's volume callback (the
// values come with it, no re-read); a default-device change re-opens the
// endpoint. Core Audio callbacks store plain values and post an integer window
// message. The UI thread consumes them; no mod delegate enters a Windows queue.
class QuickVolume {
  friend struct QuickVolumeTestAccess;
  struct State {
    std::mutex m;
    bool alive = true;
    std::shared_ptr<VolumePulse> pulse;
    bool pendingVolume = false, pendingReopen = false;
    float value = 0;
    bool muted = false;
  };
  static void NotifyVolume(std::shared_ptr<State> const &state, float value, bool muted) {
    std::lock_guard lock(state->m);
    if (!state->alive)
      return;
    state->value = value;
    state->muted = muted;
    state->pendingVolume = true;
    if (state->pulse)
      state->pulse->Post();
  }
  static void NotifyReopen(std::shared_ptr<State> const &state) {
    std::lock_guard lock(state->m);
    if (!state->alive)
      return;
    state->pendingReopen = true;
    if (state->pulse)
      state->pulse->Post();
  }
  struct VolumeNotify : winrt::implements<VolumeNotify, IAudioEndpointVolumeCallback> {
    std::shared_ptr<State> state;
    explicit VolumeNotify(std::shared_ptr<State> s) : state(std::move(s)) {}
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) noexcept override {
      if (!data)
        return E_POINTER;
      float value = data->fMasterVolume;
      bool muted = data->bMuted;
      try {
        NotifyVolume(state, value, muted);
      } catch (...) {
      }
      return S_OK;
    }
  };
  struct DeviceNotify : winrt::implements<DeviceNotify, IMMNotificationClient> {
    std::shared_ptr<State> state;
    explicit DeviceNotify(std::shared_ptr<State> s) : state(std::move(s)) {}
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role,
                                                     LPCWSTR) noexcept override {
      if (flow == eRender && role == eMultimedia)
        try {
          NotifyReopen(state);
        } catch (...) {
        }
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) noexcept override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) noexcept override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) noexcept override {
      return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) noexcept override {
      return S_OK;
    }
  };
  std::shared_ptr<State> state_ = std::make_shared<State>();
  std::function<void(float, bool)> changed_;
  std::function<void()> reopened_;
  winrt::com_ptr<IMMDeviceEnumerator> enumerator_;
  winrt::com_ptr<IAudioEndpointVolume> volume_;
  winrt::com_ptr<VolumeNotify> volumeNotify_;
  winrt::com_ptr<DeviceNotify> deviceNotify_;
  bool deviceRegistered_ = false;
  int mutedSet_ = -1;
  void CloseEndpoint() {
    if (volume_ && volumeNotify_)
      volume_->UnregisterControlChangeNotify(volumeNotify_.get());
    volume_ = nullptr;
    mutedSet_ = -1;
  }
  void OpenEndpoint() {
    CloseEndpoint();
    if (!enumerator_)
      return;
    winrt::com_ptr<IMMDevice> device;
    if (FAILED(enumerator_->GetDefaultAudioEndpoint(eRender, eMultimedia, device.put())))
      return;
    if (FAILED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_INPROC_SERVER, nullptr,
                                volume_.put_void()))) {
      volume_ = nullptr;
      return;
    }
    if (volumeNotify_)
      volume_->RegisterControlChangeNotify(volumeNotify_.get());
  }

public:
  QuickVolume() = default;
  QuickVolume(QuickVolume const &) = delete;
  QuickVolume &operator=(QuickVolume const &) = delete;
  // On the UI thread. `changed(value,muted)` runs there after any change of the
  // endpoint's level or mute; `reopened` after the default device changed.
  void Open(std::shared_ptr<VolumePulse> pulse, std::function<void(float, bool)> changed,
            std::function<void()> reopened) {
    SetPulse(std::move(pulse));
    changed_ = std::move(changed);
    reopened_ = std::move(reopened);
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                __uuidof(IMMDeviceEnumerator), enumerator_.put_void())))
      return;
    volumeNotify_ = winrt::make_self<VolumeNotify>(state_);
    deviceNotify_ = winrt::make_self<DeviceNotify>(state_);
    deviceRegistered_ =
        SUCCEEDED(enumerator_->RegisterEndpointNotificationCallback(deviceNotify_.get()));
    OpenEndpoint();
  }
  // Called on the UI thread after Runtime has installed its window subclass.
  void SetPulse(std::shared_ptr<VolumePulse> pulse) {
    std::lock_guard lock(state_->m);
    if (!state_->alive)
      return;
    state_->pulse = std::move(pulse);
    if (state_->pulse && (state_->pendingVolume || state_->pendingReopen))
      state_->pulse->Post();
  }
  void ProcessPending() {
    bool volume, reopen, muted;
    float value;
    {
      std::lock_guard lock(state_->m);
      if (!state_->alive)
        return;
      volume = std::exchange(state_->pendingVolume, false);
      reopen = std::exchange(state_->pendingReopen, false);
      value = state_->value;
      muted = state_->muted;
    }
    // A queued value can belong to the previous endpoint. Reopening reads the
    // new device instead of applying that stale notification to the slider.
    if (reopen) {
      OpenEndpoint();
      if (reopened_)
        reopened_();
    } else if (volume) {
      mutedSet_ = muted ? 1 : 0;
      if (changed_)
        changed_(value, muted);
    }
  }
  void Close() {
    {
      std::lock_guard lock(state_->m);
      state_->alive = false;
      state_->pulse.reset();
      state_->pendingVolume = state_->pendingReopen = false;
    }
    changed_ = {};
    reopened_ = {};
    try {
      CloseEndpoint();
    } catch (...) {
    }
    try {
      if (enumerator_ && deviceNotify_ && deviceRegistered_)
        enumerator_->UnregisterEndpointNotificationCallback(deviceNotify_.get());
    } catch (...) {
    }
    deviceRegistered_ = false;
    enumerator_ = nullptr;
  }
  ~QuickVolume() { Close(); }
  bool Read(float &value, bool &muted) {
    if (!volume_)
      return false;
    BOOL m = FALSE;
    if (FAILED(volume_->GetMasterVolumeLevelScalar(&value)) || FAILED(volume_->GetMute(&m)))
      return false;
    muted = m;
    mutedSet_ = m ? 1 : 0;
    return true;
  }
  // As SV (sound::Audio::Execute): level from the slider, muted exactly at 0. The
  // mute is written only when it changes, so a drag costs one call per step.
  void SetValue(float value) {
    if (!volume_)
      return;
    value = sound::Clamp(value);
    volume_->SetMasterVolumeLevelScalar(value, nullptr);
    int muted = value <= 0 ? 1 : 0;
    if (muted != mutedSet_) {
      volume_->SetMute(muted, nullptr);
      mutedSet_ = muted;
    }
  }
};
} // namespace native



namespace native {
// The native media widget lives above ControlCenterView. Watch only its
// visibility, so starting a new session doesn't require a tree-wide listener.
class MediaWidgetVisibility {
  X::FrameworkElement widget_{nullptr};
  Journal journal_;

public:
  bool Attached() const { return widget_ && widget_.IsLoaded(); }

  void Restore() {
    journal_.Restore();
    widget_ = nullptr;
  }

  void Hide(X::FrameworkElement const &widget) {
    if (widget == widget_)
      return;
    Restore();
    if (!widget)
      return;
    auto property = X::UIElement::VisibilityProperty();
    journal_.Save(widget, property);
    auto token = widget.RegisterPropertyChangedCallback(
        property, [](X::DependencyObject const &sender, auto const &) {
          try {
            if (auto item = sender.try_as<X::UIElement>();
                !stopping && item && item.Visibility() != X::Visibility::Collapsed)
              item.Visibility(X::Visibility::Collapsed);
          } catch (...) {
            Wh_Log(L"Media widget visibility: %08X", winrt::to_hresult());
          }
        });
    // The journal runs backwards. Remove the listener before restoring the
    // shell's binding or clearing our local value.
    journal_.undo.push_back([widget, property, token] {
      widget.UnregisterPropertyChangedCallback(property, token);
    });
    widget.Visibility(X::Visibility::Collapsed);
    widget_ = widget;
  }
};
} // namespace native





namespace native::hdr {
// Windows' SDR-content-brightness slider spans 80..480 nits. DisplayConfig
// expresses this as thousandths of 80 nits, not as the panel's backlight level.
// https://learn.microsoft.com/windows/win32/api/wingdi/ns-wingdi-displayconfig_sdr_white_level
constexpr ULONG WhiteLevel(int percent) {
  return 1000 + 50 * std::clamp(percent, 0, 100);
}
constexpr int Percentage(ULONG white) {
  return white <= 1000 ? 0 : white >= 6000 ? 100 : int((white - 1000 + 25) / 50);
}
constexpr bool IsHdrMode(UINT32 activeColorMode) {
  // DISPLAYCONFIG_ADVANCED_COLOR_MODE_HDR. WCG/ACM (1) is not HDR.
  return activeColorMode == 2;
}
struct Target {
  LUID adapter{};
  UINT32 id = 0;
};
struct State {
  Target target;
  bool enabled = false;
  LONG error = ERROR_SUCCESS;
};
template <class T>
void Header(T &info, DISPLAYCONFIG_DEVICE_INFO_TYPE type, Target target) {
  info.header.type = type;
  info.header.size = sizeof(info);
  info.header.adapterId = target.adapter;
  info.header.id = target.id;
}
inline LONG Enabled(Target target, bool &enabled) {
  // The newer SDK declaration is hidden behind NTDDI_WIN11_GA in MinGW.
  // Keep the ABI local so the mod still builds with Windhawk's existing target.
  // https://github.com/microsoft/win32metadata/blob/main/generation/WinSDK/RecompiledIdlHeaders/um/wingdi.h
  struct ColorInfo2 {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    UINT32 flags;
    DISPLAYCONFIG_COLOR_ENCODING encoding;
    UINT32 bitsPerChannel;
    UINT32 activeColorMode;
  } info2{};
  static_assert(sizeof(ColorInfo2) == 36);
  Header(info2, static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(15), target);
  LONG error = DisplayConfigGetDeviceInfo(&info2.header);
  if (error == ERROR_SUCCESS) {
    enabled = IsHdrMode(info2.activeColorMode);
    return error;
  }
  if (error != ERROR_INVALID_PARAMETER && error != ERROR_NOT_SUPPORTED)
    return error;
  DISPLAYCONFIG_GET_ADVANCED_COLOR_INFO info{};
  Header(info, DISPLAYCONFIG_DEVICE_INFO_GET_ADVANCED_COLOR_INFO, target);
  error = DisplayConfigGetDeviceInfo(&info.header);
  if (error == ERROR_SUCCESS) {
    // The mod targets Windows 11 24H2+, where INFO_2 normally succeeds.
    // Legacy Advanced Color enabled can mean either HDR or SDR with ACM.
    // Fail closed rather than change the wrong control on an ambiguous driver.
    if (info.advancedColorEnabled)
      return ERROR_NOT_SUPPORTED;
    enabled = false;
  }
  return error;
}
inline State Probe(HMONITOR monitor) {
  State result;
  MONITORINFOEXW monitorInfo{};
  monitorInfo.cbSize = sizeof(monitorInfo);
  if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
    result.error = ERROR_INVALID_MONITOR_HANDLE;
    return result;
  }
  // Topology can change between the size query and the actual enumeration.
  for (int attempt = 0; attempt < 3; ++attempt) {
    UINT32 pathCount = 0, modeCount = 0;
    result.error = GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount);
    if (result.error != ERROR_SUCCESS)
      return result;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathCount);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(modeCount);
    result.error = QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(),
                                     &modeCount, modes.data(), nullptr);
    if (result.error == ERROR_INSUFFICIENT_BUFFER)
      continue;
    if (result.error != ERROR_SUCCESS)
      return result;
    unsigned matches = 0;
    LONG colorError = ERROR_SUCCESS;
    for (UINT32 i = 0; i < pathCount; ++i) {
      auto const &path = paths[i];
      DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
      Header(source, DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,
             {path.sourceInfo.adapterId, path.sourceInfo.id});
      if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
          _wcsicmp(source.viewGdiDeviceName, monitorInfo.szDevice) != 0)
        continue;
      ++matches;
      Target target{path.targetInfo.adapterId, path.targetInfo.id};
      bool enabled = false;
      LONG error = Enabled(target, enabled);
      if (error != ERROR_SUCCESS)
        colorError = error;
      if (enabled) {
        result.enabled = true;
        result.target = target;
      }
    }
    // A cloned GDI source may identify several physical targets. A single
    // slider must not silently change a different target or all cloned panels.
    result.error = !matches ? ERROR_NOT_FOUND
                   : result.enabled && matches != 1 ? ERROR_NOT_SUPPORTED
                                                    : colorError;
    return result;
  }
  return result;
}
inline LONG Read(Target target, int &percent) {
  DISPLAYCONFIG_SDR_WHITE_LEVEL info{};
  Header(info, DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL, target);
  LONG error = DisplayConfigGetDeviceInfo(&info.header);
  if (error == ERROR_SUCCESS) {
    if (!info.SDRWhiteLevel)
      return ERROR_INVALID_DATA;
    percent = Percentage(info.SDRWhiteLevel);
  }
  return error;
}
inline LONG Write(Target target, int percent) {
  // There is no documented setter for the system SDR white level. Windows'
  // private DisplayConfig request -18 is also used by HDRTray/Luma:
  // https://github.com/res2k/HDRTray/blob/main/common/HDR.cpp
  // https://github.com/Filoppi/Luma-Framework/blob/main/Source/Core/utils/display.inl
  // Always return its real status; a working getter does not prove this private
  // request is supported on a particular Windows build/driver.
  struct SetWhite {
    DISPLAYCONFIG_DEVICE_INFO_HEADER header;
    ULONG whiteLevel;
    BYTE finalValue;
  } info{};
  static_assert(sizeof(SetWhite) == 28);
  Header(info, static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(-18), target);
  info.whiteLevel = WhiteLevel(percent);
  info.finalValue = TRUE;
  return DisplayConfigSetDeviceInfo(&info.header);
}
} // namespace native::hdr

// Monitor brightness over DDC/CI (dxva2, loaded at run time) for displays
// without a native brightness slider. All monitor I/O runs on one worker
// thread: a DDC/CI request takes tens of milliseconds and must not block the
// shell's UI thread. Writes are coalesced to the latest value and spaced at
// least 50 ms apart, which monitors tolerate.
namespace native {
struct PhysicalMonitor {
  HANDLE handle;
  WCHAR description[128];
};
class Ddc {
public:
  enum class Backend { None, Ddc, HdrSdrWhiteLevel };
  struct Result {
    HMONITOR monitor = nullptr;
    bool supported = false;
    int value = -1;
    unsigned revision = 0;
    int error = 0;
    Backend backend = Backend::None;
  };

private:
  using CountFn = BOOL(WINAPI *)(HMONITOR, DWORD *);
  using GetFn = BOOL(WINAPI *)(HMONITOR, DWORD, PhysicalMonitor *);
  using DestroyFn = BOOL(WINAPI *)(DWORD, PhysicalMonitor *);
  using ReadFn = BOOL(WINAPI *)(HANDLE, DWORD *, DWORD *, DWORD *);
  using WriteFn = BOOL(WINAPI *)(HANDLE, DWORD);
  struct Api {
    CountFn count = nullptr;
    GetFn get = nullptr;
    DestroyFn destroy = nullptr;
    ReadFn read = nullptr;
    WriteFn write = nullptr;
    bool ok = false;
  };
  static Api const &Functions() {
    static Api api = [] {
      Api a;
      auto dll = LoadLibraryExW(L"dxva2.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
      if (!dll)
        return a;
      a.count =
          reinterpret_cast<CountFn>(GetProcAddress(dll, "GetNumberOfPhysicalMonitorsFromHMONITOR"));
      a.get = reinterpret_cast<GetFn>(GetProcAddress(dll, "GetPhysicalMonitorsFromHMONITOR"));
      a.destroy = reinterpret_cast<DestroyFn>(GetProcAddress(dll, "DestroyPhysicalMonitors"));
      a.read = reinterpret_cast<ReadFn>(GetProcAddress(dll, "GetMonitorBrightness"));
      a.write = reinterpret_cast<WriteFn>(GetProcAddress(dll, "SetMonitorBrightness"));
      a.ok = a.count && a.get && a.destroy && a.read && a.write;
      return a;
    }();
    return api;
  }
  struct Range {
    DWORD low = 0, high = 100;
    bool known = false;
  };
  std::mutex lock_;
  std::function<void()> notify_;
  std::condition_variable wake_;
  std::thread worker_;
  bool stop_ = false;
  HMONITOR readMonitor_ = nullptr, writeMonitor_ = nullptr;
  Backend writeBackend_ = Backend::Ddc;
  int want_ = -1;
  std::map<HMONITOR, Range> ranges_;
  Result result_;
  template <class F> static bool Each(HMONITOR monitor, LONG &error, F &&f) {
    auto &api = Functions();
    if (!api.ok || !monitor) {
      error = ERROR_NOT_SUPPORTED;
      return false;
    }
    DWORD n = 0;
    if (!api.count(monitor, &n)) {
      error = LONG(GetLastError());
      return false;
    }
    if (!n) {
      error = ERROR_NOT_SUPPORTED;
      return false;
    }
    std::vector<PhysicalMonitor> list(n);
    if (!api.get(monitor, n, list.data())) {
      error = LONG(GetLastError());
      return false;
    }
    bool any = false;
    for (auto &m : list)
      any |= f(m.handle);
    // Preserve the I/O error before handle cleanup can overwrite LastError.
    if (!any && !error)
      error = ERROR_NOT_SUPPORTED;
    api.destroy(n, list.data());
    return any;
  }
  bool ReadDdc(HMONITOR monitor, Range &range, int &current, LONG &error) {
    return Each(monitor, error, [&](HANDLE h) {
      DWORD lo = 0, cur = 0, hi = 0;
      if (!Functions().read(h, &lo, &cur, &hi)) {
        error = LONG(GetLastError());
        return false;
      }
      if (hi <= lo || cur < lo || cur > hi) {
        error = ERROR_INVALID_DATA;
        return false;
      }
      if (current < 0) {
        range = {lo, hi, true};
        current = int(std::lround((cur - lo) * 100. / (hi - lo)));
      }
      return true;
    });
  }
  Result Current(HMONITOR monitor) {
    Result result;
    result.monitor = monitor;
    auto state = hdr::Probe(monitor);
    LONG error = ERROR_SUCCESS;
    if (state.error && !state.enabled) {
      // Unknown topology/color state is not evidence that HDR is off.
      result.error = int(state.error);
      ranges_.erase(monitor);
      return result;
    }
    if (state.enabled) {
      result.backend = Backend::HdrSdrWhiteLevel;
      error = state.error;
      if (!error)
        error = hdr::Read(state.target, result.value);
      result.supported = error == ERROR_SUCCESS;
      // Discard hardware ranges on HDR transitions/hotplug.
      ranges_.erase(monitor);
    } else {
      result.backend = Backend::Ddc;
      Range range;
      result.supported = ReadDdc(monitor, range, result.value, error);
      if (result.supported) {
        ranges_[monitor] = range;
        error = ERROR_SUCCESS;
      } else {
        ranges_.erase(monitor);
      }
    }
    result.error = int(error);
    return result;
  }
  void Publish(Result result, LONG writeError = ERROR_SUCCESS) {
    std::function<void()> notify;
    {
      std::lock_guard guard(lock_);
      result.revision = result_.revision + 1;
      if (writeError)
        result.error = int(writeError);
      result_ = result;
      notify = notify_;
    }
    if (notify)
      notify();
  }
  LONG Apply(HMONITOR monitor, int value, Backend expected) {
    auto state = hdr::Probe(monitor);
    if (state.error)
      return state.error;
    Backend current = state.enabled ? Backend::HdrSdrWhiteLevel : Backend::Ddc;
    // A queued SDR-white value must not become a backlight write (or vice
    // versa) if HDR changes while the worker is servicing another request.
    if (current != expected)
      return ERROR_RETRY;
    if (state.enabled)
      return state.error ? state.error : hdr::Write(state.target, value);
    LONG error = ERROR_SUCCESS;
    Range range = ranges_[monitor];
    if (!range.known) {
      int ignored = -1;
      if (!ReadDdc(monitor, range, ignored, error))
        return error;
    }
    bool ok = Each(monitor, error, [&](HANDLE h) {
      if (Functions().write(
              h, range.low + DWORD(std::lround(value * (range.high - range.low) / 100.))))
        return true;
      error = LONG(GetLastError());
      return false;
    });
    return ok ? ERROR_SUCCESS : error;
  }
  void Run() {
    for (;;) {
      HMONITOR read = nullptr, write = nullptr;
      Backend backend = Backend::Ddc;
      int value = -1;
      {
        std::unique_lock guard(lock_);
        wake_.wait(guard, [&] { return stop_ || readMonitor_ || want_ >= 0; });
        if (stop_)
          return;
        read = readMonitor_;
        readMonitor_ = nullptr;
        write = writeMonitor_;
        backend = writeBackend_;
        value = want_;
        want_ = -1;
      }
      if (write && value >= 0) {
        LONG error = Apply(write, value, backend);
        // Even a rejected write reports the real level. The UI can restore its
        // optimistic thumb and log the returned error once rather than leaving
        // a slider which moves without changing the display.
        Publish(Current(write), error);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        if (read == write)
          read = nullptr;
      }
      if (read)
        Publish(Current(read));
    }
  }

public:
  Ddc() {
    worker_ = std::thread([this] { Run(); });
  }
  Ddc(Ddc const &) = delete;
  Ddc &operator=(Ddc const &) = delete;
  ~Ddc() {
    {
      std::lock_guard guard(lock_);
      stop_ = true;
    }
    wake_.notify_all();
    if (worker_.joinable())
      worker_.join();
  }
  void SetNotify(std::function<void()> notify) {
    std::lock_guard guard(lock_);
    notify_ = std::move(notify);
  }
  void Read(HMONITOR monitor) {
    {
      std::lock_guard guard(lock_);
      readMonitor_ = monitor;
    }
    wake_.notify_all();
  }
  void Write(HMONITOR monitor, int value, Backend expected) {
    {
      std::lock_guard guard(lock_);
      writeMonitor_ = monitor;
      writeBackend_ = expected;
      want_ = std::clamp(value, 0, 100);
    }
    wake_.notify_all();
  }
  Result Latest() {
    std::lock_guard guard(lock_);
    return result_;
  }
};
} // namespace native



#include <cstring>
#include <span>

namespace native::quick_rows {

struct Layout {
  uint32_t setter;
  uint32_t extent;
  uint32_t countOffset;
  uint32_t vtable;
  uint8_t interfaceOffset;
};

// Resolve accepts AMD64 images only. RUNTIME_FUNCTION follows the compiler's
// target architecture, so use the fixed AMD64 .pdata format when reading them.
struct Amd64RuntimeFunction {
  uint32_t BeginAddress;
  uint32_t EndAddress;
  uint32_t UnwindInfoAddress;
};
static_assert(sizeof(Amd64RuntimeFunction) == 12);

class Image {
  std::span<const uint8_t> bytes_;

public:
  explicit Image(std::span<const uint8_t> bytes) : bytes_(bytes) {}

  std::span<const uint8_t> At(size_t rva, size_t length) const {
    if (rva > bytes_.size() || length > bytes_.size() - rva)
      return {};
    return bytes_.subspan(rva, length);
  }

  template <typename T>
  std::optional<T> Read(size_t rva) const {
    auto data = At(rva, sizeof(T));
    if (data.empty())
      return {};
    T value;
    std::memcpy(&value, data.data(), sizeof(value));
    return value;
  }
};

struct Section {
  uint32_t rva = 0;
  uint32_t size = 0;

  bool Contains(uint64_t start, size_t length) const {
    return size && start >= rva && start - rva <= size && length <= size - (start - rva);
  }
};

// An instruction pattern with "??" for a displacement. The known layouts
// share the opcode sequence, but the executable sections move between builds.
inline bool Matches(std::span<const uint8_t> bytes, std::string_view pattern) {
  auto nibble = [](char digit) {
    return digit >= 'a' ? digit - 'a' + 10 : digit - '0';
  };
  for (auto b : bytes) {
    if (pattern.size() < 2 || (pattern[0] != '?' &&
        b != (nibble(pattern[0]) * 16 + nibble(pattern[1]))))
      return false;
    pattern.remove_prefix(2);
    if (!pattern.empty() && pattern.front() == ' ')
      pattern.remove_prefix(1);
  }
  return pattern.empty();
}

inline constexpr std::string_view setterPattern =
    "40 53 48 83 ec 20 48 8b d9 39 91 ?? ?? ?? ?? 74 5a 89 91 ?? ?? ?? ??"
    " 48 8d 15 ?? ?? ?? ?? 48 8d 4c 24 30 e8 ?? ?? ?? ?? 48 8b d0 48 8b cb e8 ?? ?? ?? ??"
    " 48 8d 15 ?? ?? ?? ?? 48 8d 4c 24 30 e8 ?? ?? ?? ?? 48 8b d0 48 8b cb e8 ?? ?? ?? ??"
    " 48 8d 15 ?? ?? ?? ?? 48 8d 4c 24 30 e8 ?? ?? ?? ?? 48 8b d0 48 8b cb e8 ?? ?? ?? ??"
    " 48 83 c4 20 5b c3";

inline constexpr std::string_view extentPattern =
    "40 53 48 83 ec 40 48 8d 99 d8 00 00 00 0f 29 74 24 30 48 83 3b 00 0f 29 7c 24 20 74 40"
    " 66 0f 6e b1 ?? ?? ?? ?? f3 0f e6 f6 f2 0f 59 35 ?? ?? ?? ?? e8 ?? ?? ?? ??"
    " 48 8b cb 66 0f 6e f8 f3 0f e6 ff f2 0f 59 fe e8 ?? ?? ?? ??"
    " 66 0f 2e f8 7a 02 74 0b 0f 28 cf 48 8b cb e8 ?? ?? ?? ??"
    " 0f 28 74 24 30 0f 28 7c 24 20 48 83 c4 40 5b c3";

// Some layouts call a page-height helper instead of multiplying the row count inline.
inline constexpr std::string_view extentUsingPageHeightPattern =
    "48 89 5c 24 08 57 48 83 ec 40 48 8d 99 ?? ?? ?? ?? 0f 29 74 24 30 48 83 3b 00"
    " 48 8b f9 0f 29 7c 24 20 74 37 e8 ?? ?? ?? ?? 48 8b cf 66 0f 6e f0 f3 0f e6 f6"
    " e8 ?? ?? ?? ?? 48 8b cb 0f 28 f8 f2 0f 59 fe e8 ?? ?? ?? ??"
    " 66 0f 2e f8 7a 02 74 0b 0f 28 cf 48 8b cb e8 ?? ?? ?? ??"
    " 48 8b 5c 24 50 0f 28 74 24 30 0f 28 7c 24 20 48 83 c4 40 5f c3";

inline constexpr std::string_view pageHeightPattern =
    "48 8b c4 48 89 58 18 48 89 70 20 57 48 83 ec 20 48 8b d9 33 ff 89 78 08"
    " 40 38 b9 ?? ?? ?? ?? 74 34 48 81 c1 ?? ?? ?? ?? 48 39 39 74 28 48 8d 50 10"
    " e8 ?? ?? ?? ?? 90 bf 01 00 00 00 89 7c 24 30 48 8b c8 e8 ?? ?? ?? ??"
    " 3b 83 ?? ?? ?? ?? 77 05 40 8a f7 eb 03 40 32 f6 40 f6 c7 01 74 0a 48 8d 4c 24 38"
    " e8 ?? ?? ?? ?? 40 84 f6 74 0a f2 0f 10 83 ?? ?? ?? ?? eb 14"
    " 66 0f 6e 83 ?? ?? ?? ?? f3 0f e6 c0 f2 0f 59 83 ?? ?? ?? ??"
    " 48 8b 5c 24 40 48 8b 74 24 48 48 83 c4 20 5f c3";

inline constexpr size_t PatternLength(std::string_view pattern) {
  return (pattern.size() + 1) / 3;
}

inline int64_t RipTarget(const Image& image, uint32_t displacementAt) {
  auto displacement = image.Read<int32_t>(displacementAt);
  return displacement ? int64_t(displacementAt) + 4 + *displacement : -1;
}

inline std::optional<uint32_t> ExtentRowCountOffset(const Image& image, Section text,
                                                     uint32_t start, size_t length) {
  auto body = image.At(start, length);
  if (length == PatternLength(extentPattern) && Matches(body, extentPattern))
    return image.Read<uint32_t>(start + 33);
  if (length != PatternLength(extentUsingPageHeightPattern) ||
      !Matches(body, extentUsingPageHeightPattern))
    return {};

  auto helper = RipTarget(image, start + 53);
  if (helper < 0 || !text.Contains(helper, PatternLength(pageHeightPattern)) ||
      !Matches(image.At(helper, PatternLength(pageHeightPattern)), pageHeightPattern))
    return {};
  auto count = *image.Read<uint32_t>(helper + 123);
  // Check the column count, tile-height and repeater fields against the row field.
  if (count < 0x10 || count > 1024 || image.Read<uint32_t>(helper + 74) != count - 0x10 ||
      image.Read<uint32_t>(helper + 113) != count - 8 ||
      image.Read<uint32_t>(helper + 135) != count - 8 ||
      image.Read<uint32_t>(start + 13) != count + 0x30)
    return {};
  return count;
}

inline bool RefersTo(const Image& image, Section readOnly, uint32_t displacementAt,
                     std::wstring_view text) {
  auto target = RipTarget(image, displacementAt);
  size_t length = (text.size() + 1) * sizeof(wchar_t);
  if (target < 0 || !readOnly.Contains(target, length))
    return false;
  auto bytes = image.At(target, length);
  return bytes.size() == length && bytes[length - 1] == 0 && bytes[length - 2] == 0 &&
         std::memcmp(bytes.data(), text.data(), text.size() * sizeof(wchar_t)) == 0;
}

inline std::optional<std::pair<uint32_t, uint8_t>> FindGridTable(
    const Image& image, uintptr_t loadAddress, Section text, Section readOnly,
    IMAGE_DATA_DIRECTORY exceptions, uint32_t countOffset) {
  // Find the constructor that stores the implementation vtable and initializes
  // the same row count field. The class name distinguishes this table from
  // those of nearby WinRT interfaces. The thunk exposes the interface offset.
  constexpr auto storeVtable = std::string_view("48 8d 05 ?? ?? ?? ?? 48 89 03");
  constexpr auto initRows = std::string_view("48 c7 83 ?? ?? ?? ?? 02 00 00 00");
  constexpr auto initColumnsHeightAndRows = std::string_view(
      "c7 83 ?? ?? ?? ?? 03 00 00 00 48 b8 ?? ?? ?? ?? ?? ?? ?? ??"
      " 48 89 83 ?? ?? ?? ?? c7 83 ?? ?? ?? ?? 02 00 00 00");
  constexpr auto interfaceThunk = std::string_view("48 8d 51 ?? 48 f7 d9 48 1b c0 48 23 c2 c3");
  constexpr auto classNameEntry = std::string_view("40 53 48 83 ec 30 48 8b da 48 8d 15");
  auto textEntry = [&](size_t slot, size_t length) -> std::optional<uint32_t> {
    auto address = image.Read<uintptr_t>(slot);
    if (!address || *address < loadAddress || !text.Contains(*address - loadAddress, length))
      return {};
    return uint32_t(*address - loadAddress);
  };

  std::optional<std::pair<uint32_t, uint8_t>> result;
  auto end = uint64_t(exceptions.VirtualAddress) + exceptions.Size;
  for (size_t i = exceptions.VirtualAddress; i < end; i += sizeof(Amd64RuntimeFunction)) {
    auto entry = image.Read<Amd64RuntimeFunction>(i);
    if (!entry || entry->BeginAddress >= entry->EndAddress || entry->EndAddress - entry->BeginAddress < 21 ||
        !text.Contains(entry->BeginAddress, entry->EndAddress - entry->BeginAddress))
      continue;
    for (auto ip = entry->BeginAddress; ip <= entry->EndAddress - 21; ++ip) {
      auto first = image.Read<uint8_t>(ip);
      if (first != 0x48 || !Matches(image.At(ip, PatternLength(storeVtable)), storeVtable))
        continue;
      auto init = ip + PatternLength(storeVtable);
      bool rowsInitialized = Matches(image.At(init, PatternLength(initRows)), initRows) &&
                             image.Read<uint32_t>(init + 3) == countOffset;
      if (!rowsInitialized && countOffset >= 0x10 &&
          entry->EndAddress - init >= PatternLength(initColumnsHeightAndRows)) {
        rowsInitialized = Matches(image.At(init, PatternLength(initColumnsHeightAndRows)),
                                  initColumnsHeightAndRows) &&
                          image.Read<uint32_t>(init + 2) == countOffset - 0x10 &&
                          image.Read<uint32_t>(init + 23) == countOffset - 8 &&
                          image.Read<uint32_t>(init + 29) == countOffset;
      }
      if (!rowsInitialized)
        continue;
      auto table = RipTarget(image, ip + 3);
      if (table < 0 || !readOnly.Contains(table, 6 * sizeof(void*)) || table % alignof(void*))
        continue;
      auto slot0 = textEntry(table, 6);
      auto adjuster = textEntry(table + 3 * sizeof(void*), PatternLength(interfaceThunk));
      auto runtimeName = textEntry(table + 5 * sizeof(void*), PatternLength(classNameEntry) + 4);
      if (!slot0 || !adjuster || !runtimeName ||
          !Matches(image.At(*slot0, 6), "b8 02 40 00 80 c3") ||
          !Matches(image.At(*adjuster, PatternLength(interfaceThunk)), interfaceThunk) ||
          !Matches(image.At(*runtimeName, PatternLength(classNameEntry)), classNameEntry) ||
          !RefersTo(image, readOnly, *runtimeName + 12, L"ControlCenter.PaginatedGridView"))
        continue;
      auto delta = *image.Read<uint8_t>(*adjuster + 3);
      if (!delta || delta > 0x40 || delta % alignof(void*))
        continue;
      auto candidate = std::pair(uint32_t(table), delta);
      if (result && *result != candidate)
        return {};
      result = candidate;
    }
  }
  return result;
}

inline std::optional<Layout> Resolve(std::span<const uint8_t> mappedImage, uintptr_t loadAddress) {
  Image image(mappedImage);
  auto dos = image.Read<IMAGE_DOS_HEADER>(0);
  if (!dos || dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0)
    return {};
  size_t peOffset = dos->e_lfanew;
  auto pe = image.Read<IMAGE_NT_HEADERS64>(peOffset);
  if (!pe || pe->Signature != IMAGE_NT_SIGNATURE ||
      pe->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
      pe->FileHeader.SizeOfOptionalHeader != sizeof(IMAGE_OPTIONAL_HEADER64) ||
      pe->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
      pe->OptionalHeader.SizeOfImage != mappedImage.size() ||
      pe->OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_EXCEPTION)
    return {};

  Section text, readOnly, unwind;
  auto sectionOffset = peOffset + sizeof(IMAGE_NT_HEADERS64);
  for (unsigned i = 0; i < pe->FileHeader.NumberOfSections; ++i) {
    auto header = image.Read<IMAGE_SECTION_HEADER>(sectionOffset + i * sizeof(IMAGE_SECTION_HEADER));
    if (!header)
      return {};
    Section section{header->VirtualAddress, header->Misc.VirtualSize};
    if (image.At(section.rva, section.size).size() != section.size)
      return {};
    if (std::memcmp(header->Name, ".text", sizeof(".text")) == 0 &&
        (header->Characteristics & IMAGE_SCN_MEM_EXECUTE) &&
        (header->Characteristics & IMAGE_SCN_MEM_READ))
      text = section;
    if (std::memcmp(header->Name, ".rdata", sizeof(".rdata")) == 0 &&
        (header->Characteristics & IMAGE_SCN_MEM_READ) &&
        !(header->Characteristics & IMAGE_SCN_MEM_WRITE))
      readOnly = section;
    if (std::memcmp(header->Name, ".pdata", sizeof(".pdata")) == 0 &&
        (header->Characteristics & IMAGE_SCN_MEM_READ))
      unwind = section;
  }
  auto exceptions = pe->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
  if (!text.size || !readOnly.size || !exceptions.Size ||
      exceptions.Size % sizeof(Amd64RuntimeFunction) ||
      !unwind.Contains(exceptions.VirtualAddress, exceptions.Size))
    return {};

  Layout result{};
  uint32_t extentCountOffset = 0;
  auto end = uint64_t(exceptions.VirtualAddress) + exceptions.Size;
  for (size_t i = exceptions.VirtualAddress; i < end; i += sizeof(Amd64RuntimeFunction)) {
    auto entry = image.Read<Amd64RuntimeFunction>(i);
    if (!entry || entry->BeginAddress >= entry->EndAddress)
      continue;
    uint32_t start = entry->BeginAddress;
    size_t length = entry->EndAddress - start;
    if (!text.Contains(start, length))
      continue;
    if (length == PatternLength(setterPattern) && Matches(image.At(start, length), setterPattern)) {
      auto offset = *image.Read<uint32_t>(start + 11);
      if (offset < sizeof(void*) || offset > 1024 || offset % alignof(int32_t) ||
          image.Read<uint32_t>(start + 19) != offset ||
          !RefersTo(image, readOnly, start + 26, L"PageHeight") ||
          !RefersTo(image, readOnly, start + 54, L"NumberOfPages") ||
          !RefersTo(image, readOnly, start + 82, L"QuickActionsPagerVisibility"))
        continue;
      if (result.setter)
        return {};
      result.setter = start;
      result.countOffset = offset;
    }
    if (auto offset = ExtentRowCountOffset(image, text, start, length)) {
      if (result.extent)
        return {};
      result.extent = start;
      extentCountOffset = *offset;
    }
  }
  if (!result.setter || !result.extent || result.countOffset != extentCountOffset)
    return {};
  auto table = FindGridTable(image, loadAddress, text, readOnly, exceptions, result.countOffset);
  if (!table)
    return {};
  result.vtable = table->first;
  result.interfaceOffset = table->second;
  return result;
}

}  // namespace native::quick_rows


namespace native::quick_rows {

inline bool Readable(uintptr_t address, size_t length) {
  MEMORY_BASIC_INFORMATION region{};
  if (!VirtualQuery(reinterpret_cast<const void*>(address), &region, sizeof(region)) ||
      region.State != MEM_COMMIT || (region.Protect & PAGE_GUARD))
    return false;
  auto protection = region.Protect & 0xFF;
  if (protection != PAGE_READONLY && protection != PAGE_READWRITE &&
      protection != PAGE_WRITECOPY && protection != PAGE_EXECUTE_READ &&
      protection != PAGE_EXECUTE_READWRITE && protection != PAGE_EXECUTE_WRITECOPY)
    return false;
  auto base = reinterpret_cast<uintptr_t>(region.BaseAddress);
  return address >= base && address - base <= region.RegionSize &&
         length <= region.RegionSize - (address - base);
}

struct GridBinding {
  winrt::com_ptr<::IUnknown> pin;
  void* instance;
  int rows;
};

inline std::optional<GridBinding> CheckInterface(winrt::com_ptr<::IUnknown> candidate,
                                                 uintptr_t loadAddress, Layout const &layout) {
  auto address = reinterpret_cast<uintptr_t>(candidate.get());
  if (address < layout.interfaceOffset)
    return {};
  auto base = address - layout.interfaceOffset;
  if (base % alignof(void*) || !Readable(base, layout.countOffset + sizeof(int32_t)))
    return {};
  uintptr_t vtable;
  std::memcpy(&vtable, reinterpret_cast<const void*>(base), sizeof(vtable));
  if (vtable != loadAddress + layout.vtable)
    return {};
  int32_t rows;
  std::memcpy(&rows, reinterpret_cast<const void*>(base + layout.countOffset), sizeof(rows));
  if (rows != 1 && rows != 2)
    return {};
  return GridBinding{std::move(candidate), reinterpret_cast<void*>(base), rows};
}

inline std::optional<GridBinding> BindGrid(winrt::Windows::Foundation::IInspectable const &grid,
                                           uintptr_t loadAddress, Layout const &layout) {
  if (!grid || winrt::get_class_name(grid) != L"ControlCenter.PaginatedGridView")
    return {};
  auto root = reinterpret_cast<winrt::impl::inspectable_abi*>(winrt::get_abi(grid));
  // A successful QueryInterface pins the real object while an override is active.
  constexpr winrt::guid knownInterface{0xad3ad37e, 0x5360, 0x5f2c, {0x86, 0x50, 0x6d, 0xd9, 0x61, 0x6e, 0x1d, 0x71}};
  auto query = [&](winrt::guid const& iid) -> std::optional<GridBinding> {
    winrt::com_ptr<::IUnknown> candidate;
    if (FAILED(root->QueryInterface(iid, candidate.put_void())))
      return {};
    return CheckInterface(std::move(candidate), loadAddress, layout);
  };
  if (auto known = query(knownInterface))
    return known;

  uint32_t count = 0;
  winrt::guid* raw = nullptr;
  if (FAILED(root->GetIids(&count, &raw)))
    return {};
  struct FreeIids {
    void operator()(winrt::guid* p) const { CoTaskMemFree(p); }
  };
  std::unique_ptr<winrt::guid, FreeIids> iids(raw);
  if (!iids || count > 128)
    return {};
  for (auto const& iid : std::span(iids.get(), count))
    if (auto match = query(iid))
      return match;
  return {};
}

}  // namespace native::quick_rows



namespace native {
// Poll a kernel event, not the registry value. No worker or DLL callback is
// retained by Windows; closing the key cancels its pending notification.
class RegistryChangeWatch {
  std::wstring path_;
  HKEY key_ = nullptr;
  HANDLE event_ = nullptr;
  bool initialized_ = false, armed_ = false;
  ULONGLONG retryAt_ = 0;
public:
  explicit RegistryChangeWatch(std::wstring path) : path_(std::move(path)) {}
  RegistryChangeWatch(RegistryChangeWatch const &) = delete;
  RegistryChangeWatch &operator=(RegistryChangeWatch const &) = delete;
  ~RegistryChangeWatch() {
    if (key_)
      RegCloseKey(key_);
    if (event_)
      CloseHandle(event_);
  }
  bool Changed() {
    auto now = GetTickCount64();
    bool signaled = event_ && WaitForSingleObject(event_, 0) == WAIT_OBJECT_0;
    if (initialized_ && !signaled && (armed_ || now < retryAt_))
      return false;
    initialized_ = true;
    retryAt_ = now + 2000;
    if (!event_)
      event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!key_) {
      HKEY opened = nullptr;
      if (RegOpenKeyExW(HKEY_CURRENT_USER, path_.c_str(), 0, KEY_NOTIFY, &opened) == ERROR_SUCCESS)
        key_ = opened;
    }
    // Rearm before the caller reads the value so a concurrent write is not lost.
    auto result = key_ && event_
                      ? RegNotifyChangeKeyValue(key_, FALSE,
                            REG_NOTIFY_CHANGE_LAST_SET | REG_NOTIFY_THREAD_AGNOSTIC, event_, TRUE)
                      : ERROR_INVALID_HANDLE;
    armed_ = result == ERROR_SUCCESS;
    if (result == ERROR_KEY_DELETED) {
      RegCloseKey(key_);
      key_ = nullptr;
    }
    // Missing keys or notification failures fall back to a bounded retry.
    return true;
  }
};
}

#include <psapi.h>
#include <winrt/Windows.UI.Text.h>
namespace native {
// Keep the native PaginatedGridView in charge of page height, count and offsets.
using SetQuickRows = void(WINAPI *)(void *, int);
using UpdateQuickExtent = void(WINAPI *)(void *);
inline SetQuickRows originalSetQuickRows = nullptr;
inline UpdateQuickExtent updateQuickExtent = nullptr;
inline std::optional<quick_rows::Layout> quickRowsLayout;
inline uintptr_t quickRowsImage = 0;
struct QuickRowsOverride {
  int nativeRows;
  int configuredRows;
};
inline std::mutex quickRowsMutex;
inline std::map<void *, QuickRowsOverride> quickRowsOverrides;
inline bool TrackQuickRows(void *self, int nativeRows, int configuredRows) {
  std::lock_guard lock(quickRowsMutex);
  return quickRowsOverrides.try_emplace(self, QuickRowsOverride{nativeRows, configuredRows}).second;
}
inline void RestoreQuickRows(void *self) {
  int nativeRows;
  {
    std::lock_guard lock(quickRowsMutex);
    auto saved = quickRowsOverrides.extract(self);
    if (!saved)
      return;
    nativeRows = saved.mapped().nativeRows;
  }
  originalSetQuickRows(self, nativeRows);
  updateQuickExtent(self);
}
inline void WINAPI KeepQuickRows(void *self, int rows) {
  int effectiveRows = rows;
  bool overrideRows = false;
  {
    std::lock_guard lock(quickRowsMutex);
    if (auto it = quickRowsOverrides.find(self); it != quickRowsOverrides.end()) {
      it->second.nativeRows = rows;
      overrideRows = !stopping;
      if (overrideRows)
        effectiveRows = it->second.configuredRows;
    }
  }
  originalSetQuickRows(self, effectiveRows);
  if (overrideRows)
    updateQuickExtent(self);
}
inline void HookQuickRows(HMODULE dll) {
  MODULEINFO module{};
  if (!K32GetModuleInformation(GetCurrentProcess(), dll, &module, sizeof(module)))
    return;
  auto base = reinterpret_cast<uintptr_t>(module.lpBaseOfDll);
  auto layout = quick_rows::Resolve(
      {static_cast<const uint8_t*>(module.lpBaseOfDll), module.SizeOfImage}, base);
  if (!layout) {
    Wh_Log(L"Quick Settings row override unavailable for this ControlCenter layout");
    return;
  }
  auto setter = reinterpret_cast<SetQuickRows>(base + layout->setter);
  if (!WindhawkUtils::SetFunctionHook(setter, KeepQuickRows, &originalSetQuickRows)) {
    originalSetQuickRows = nullptr;
    return;
  }
  updateQuickExtent = reinterpret_cast<UpdateQuickExtent>(base + layout->extent);
  quickRowsImage = base;
  quickRowsLayout = layout;
}
// Quick Settings main page (ControlCenter.ControlCenterView). L1Grid holds a
// light Border spanning TogglesGroup + SlidersGroup, then FooterGrid
// (LeftFooter: battery on laptops; RightFooter: the native All settings
// button). Changes:
// - the light Border covers the tiles only; sliders sit in the dark block;
// - Settings text on the left, Display settings and Night light on the right;
// - dark block rows one 38 DIP step apart (StepPx): Settings,
//   [brightness], volume; 32 DIP buttons, 20 DIP side insets, thin sliders;
// - the native battery footer moves into the Settings row;
// - the volume L2 button shows the mixer glyph without the chevron and still
//   runs the native LaunchAdvancedPageCommand;
// - the pager keeps its native place, without arrows, with plain dots.
// Native controls are restored on unload.
class QuickPage {
  X::FrameworkElement view_{nullptr};
  Journal journal_;
  Journal tileShapeJournal_;
  Journal batteryJournal_;
  Journal footerVisibilityJournal_;
  MediaWidgetVisibility mediaWidget_;
  ULONGLONG nextMediaSearch_ = 0;
  std::set<std::pair<void *, int>> batteryDone_;
  winrt::weak_ref<X::FrameworkElement> movedBatteryFooter_;
  bool changingBattery_ = false;
  bool shapingTiles_ = false;
  std::vector<std::function<void()>> revoke_;
  std::set<void *> thinSliders_;
  std::set<std::pair<void *, int>> done_;
  ULONGLONG lastEnsure_ = 0;
  bool dirty_ = true, restoring_ = false, arranging_ = false;
  bool pendingVolume_ = false, pendingBrightness_ = false;
  ULONGLONG openingLayoutUntil_ = 0;
  Journal openingHeight_;
  bool checkedOpeningHeight_ = false;
  int savedQuickHeight_ = 0;
  unsigned layoutRetries_ = 0;
  int pagerTheme_ = -1;
  double fittedGlyphSize_ = 0;
  X::Style normalPip_{nullptr}, selectedPip_{nullptr};
  winrt::weak_ref<X::FrameworkElement> tiledView_;
  C::Grid settingsRow_{nullptr};
  C::StackPanel shortcuts_{nullptr};
  std::vector<sound::QuickShortcut> visibleShortcuts_;
  std::map<sound::QuickShortcut, C::Button> shortcutButtons_;
  C::Button title_{nullptr};
  winrt::weak_ref<C::Button> nativeSettings_;
  HWND host_ = nullptr;
  std::unique_ptr<Ddc> ddc_;
  C::StackPanel header_{nullptr};
  C::Grid brightRow_{nullptr};
  Journal unavailableBrightness_;
  // The Windows and DDC controls stay separate: only the native control moves.
  C::Slider nativeBright_{nullptr};
  winrt::weak_ref<X::FrameworkElement> nativeBrightRow_;
  winrt::weak_ref<C::Panel> nativeBrightParent_;
  Journal nativeBrightnessJournal_;
  std::vector<std::function<void()>> nativeBrightnessRevoke_;
  C::Slider watchedBrightnessTip_{nullptr};
  std::shared_ptr<NativeSliderToolTip> brightnessTip_;
  Journal brightnessTipJournal_;
  std::set<void *> nativeBrightnessSeen_;
  bool placingBrightness_ = false;
  int ddcBrightness_ = -1;
  Ddc::Backend brightnessBackend_ = Ddc::Backend::None;
  int brightnessError_ = 0;
  winrt::weak_ref<X::FrameworkElement> hiddenBrightnessRow_;
  winrt::weak_ref<X::FrameworkElement> missingBrightnessSlider_;
  ULONGLONG missingBrightnessSince_ = 0;
  bool nativeBrightnessAvailable_ = false;
  C::Button night_{nullptr}, display_{nullptr};
  C::Slider bright_{nullptr};
  U::AnimatedIcon nightIcon_{nullptr};
  U::IAnimatedIconStatics statics_{nullptr};
  bool reapplying_ = false;
  std::wstring nightState_, nightTip_;
  int nightRegistry_ = -1;
  static constexpr auto nightRegistryPath =
      L"Software\\Microsoft\\Windows\\CurrentVersion\\CloudStore\\Store\\DefaultAccount\\Current"
      L"\\default$windows.data.bluelightreduction.bluelightreductionstate\\windows.data."
      L"bluelightreduction.bluelightreductionstate";
  RegistryChangeWatch nightRegistryWatch_{nightRegistryPath};
  U::PipsPager nightPager_{nullptr};
  int nightStartPage_ = 0;
  int nightSearchPage_ = 0;
  ULONGLONG nightSearchAfter_ = 0;
  HMONITOR monitor_ = nullptr, requestedMonitor_ = nullptr;
  unsigned seenRevision_ = 0;
  ULONGLONG lastRead_ = 0, lastUser_ = 0;
  bool sync_ = false, visible_ = false;
  struct CachedBrightness {
    int value;
    Ddc::Backend backend;
  };
  static inline std::map<HMONITOR, CachedBrightness> brightCache;
  template <class R> void Keep(R &&r) {
    auto revoker = std::make_shared<std::decay_t<R>>(std::forward<R>(r));
    revoke_.push_back([revoker] { revoker->revoke(); });
  }
  void Set(X::DependencyObject const &object, X::DependencyProperty const &property,
           IInspectable const &value) {
    journal_.Save(object, property);
    object.SetValue(property, value);
  }
  bool First(IInspectable const &object, int tag) {
    return done_.insert({winrt::get_abi(object), tag}).second;
  }
  SliderLook Look() { return {journal_, revoke_, thinSliders_}; }
  // The custom slider shares the Windows mute button.
  std::unique_ptr<QuickVolume> quickVolume_;
  std::shared_ptr<VolumePulse> volumePulse_;
  ModSettings settings_;
  C::Slider quickSlider_{nullptr};
  P::ButtonBase quickMute_{nullptr};
  C::Button quickMixerButton_{nullptr};
  IInspectable originalMixerIcon_{nullptr};
  std::unique_ptr<AnimatedVolume> quickIcon_;
  sound::WheelVolume volumeWheel_;
  int quickGlyph_ = -2;
  bool quickSync_ = false, quickAvailable_ = false;
  ULONGLONG quickUserAt_ = 0;
  // As ApplyMaster on the Sound page: while the slider is being moved (400 ms
  // after the last own step) the echo of our own writes does not move it back.
  void ApplyVolume(float value, bool muted, bool available, bool presenting = false) {
    if (!quickSlider_)
      return;
    quickAvailable_ = available;
    bool dragging = GetTickCount64() - quickUserAt_ < 400;
    if (available && !dragging) {
      quickSync_ = true;
      try {
        quickSlider_.Value(muted ? 0 : std::round(value * 100));
      } catch (...) {
      }
      quickSync_ = false;
    }
    if (quickSlider_.IsEnabled() != available)
      quickSlider_.IsEnabled(available);
    if (dragging) {
      value = float(quickSlider_.Value() / 100);
      muted = value <= 0;
    }
    QuickGlyph(value, muted, presenting);
  }
  void QuickGlyph(float value, bool muted, bool presenting = false) {
    if (quickIcon_) {
      try {
        auto visual = quickIcon_->Isolated();
        if (quickMute_ && quickMute_.Content() != visual) {
          quickMute_.Content(visual);
          presenting = true;
        }
        quickIcon_->Update(value, muted || !quickAvailable_, view_, presenting);
        return;
      } catch (...) {
        Wh_Log(L"Quick volume animation: %08X", winrt::to_hresult());
        quickIcon_.reset();
        quickGlyph_ = -2;
      }
    }
    if (int glyph = sound::VolumeIcon(value, muted); quickMute_ && glyph != quickGlyph_) {
      quickMute_.Content(VolumeGlyph(view_, glyph));
      quickGlyph_ = glyph;
    }
  }
  void RefreshVolume(bool presenting = false) {
    if (!quickSlider_)
      return;
    float value = 0;
    bool muted = false;
    bool ok = quickVolume_ && quickVolume_->Read(value, muted);
    ApplyVolume(value, muted, ok, presenting);
  }
  // The media widget above Quick Settings: the shell hides it a few frames
  // after the Sound command runs, and the panel window's visible area follows
  // the content, so anything above the new top edge is cut. The widget fades in
  // 90 ms while RootContent (media + ControlCenterRegion) keeps its height,
  // then the height is released. A longer fade would need the command to wait.
  static void HoldMedia(X::FrameworkElement const &media, int ms,
                        X::FrameworkElement const &owner) {
    auto content = Parent(media);
    if (!content || content.ActualHeight() < 1)
      return;
    auto local = content.ReadLocalValue(X::FrameworkElement::MinHeightProperty());
    content.MinHeight(content.ActualHeight());
    auto weakContent = winrt::make_weak(content);
    auto restore = [weakContent, local] {
      if (auto c = weakContent.get())
        try {
          if (local == X::DependencyProperty::UnsetValue())
            c.ClearValue(X::FrameworkElement::MinHeightProperty());
          else
            c.SetValue(X::FrameworkElement::MinHeightProperty(), local);
        } catch (...) {
        }
    };
    AfterDelay(ms, restore, owner, restore);
  }
  static X::FrameworkElement FindMedia(X::FrameworkElement const &from) {
    if (!from)
      return nullptr;
    X::FrameworkElement top = from;
    for (auto e = Parent(from); e; e = Parent(e))
      top = e;
    return Named(top, L"MediaTransportControls");
  }
  void HideMediaWidget(bool opening) {
    if (!settings_.hideMediaWidget || mediaWidget_.Attached())
      return;
    auto now = GetTickCount64();
    if (!opening && now < nextMediaSearch_)
      return;
    nextMediaSearch_ = now + 500;
    mediaWidget_.Hide(FindMedia(view_));
  }
  // Brightness -> volume rail and volume rail -> panel edge are one StepPx each
  // at every scale. The native slider items have their own rounding, so the
  // steps are measured after layout and the brightness row height and the
  // grid's bottom margin corrected, at most 4 times per scale.
  C::GridView grid_{nullptr};
  C::Slider volume_{nullptr};
  double rowHeight_ = 39.2, bottomMargin_ = 11.4, alignedScale_ = 0;
  int alignPasses_ = 0;
  void AlignSteps() {
    // Measured only while Quick Settings itself is shown and the view is exactly
    // its height (on the Sound page the view is as tall as Sound). Corrections
    // are limited to +-6 DIP. Cheap exit first: this runs on every layout pass.
    if (alignPasses_ >= 4 && view_ && view_.XamlRoot() &&
        view_.XamlRoot().RasterizationScale() == alignedScale_)
      return;
    if (!grid_ || !volume_ || !view_ || !volume_.IsLoaded() || volume_.ActualHeight() < 1 ||
        !PanelVisible())
      return;
    auto l1 = Named(view_, L"L1Grid");
    if (!l1 || l1.Visibility() != X::Visibility::Visible ||
        std::abs(l1.ActualHeight() - view_.ActualHeight()) > 1)
      return;
    if (auto frame = Named(view_, L"L2Frame");
        frame && frame.Visibility() == X::Visibility::Visible)
      return;
    auto root = view_.XamlRoot();
    if (!root)
      return;
    double s = root.RasterizationScale();
    if (s != alignedScale_) {
      alignedScale_ = s;
      alignPasses_ = 0;
    }
    if (alignPasses_ >= 4)
      return;
    // The pixel row of the drawn 1 DIP rail (SliderLook), not the slider's
    // centre: at 125% the centre falls on half pixels.
    auto centre = [&](X::FrameworkElement const &e) {
      X::FrameworkElement rail = Named(e, L"NativeSoundRail");
      X::FrameworkElement target = rail ? rail : e;
      double y = target.TransformToVisual(view_).TransformPoint({0, 0}).Y;
      if (!rail)
        y += e.ActualHeight() / 2;
      return std::floor(y * s + .5);
    };
    double step = StepPx(s), edge = std::round(view_.ActualHeight() * s), vol = centre(volume_);
    bool changed = false;
    if (std::abs(edge - vol - step) >= 1) {
      bottomMargin_ = std::clamp(bottomMargin_ - (edge - vol - step) / s, 11.4 - 6, 11.4 + 6);
      auto m = grid_.Margin();
      m.Bottom = bottomMargin_;
      grid_.Margin(m);
      changed = true;
    }
    auto brightness = nativeBright_ ? nativeBright_ : bright_;
    if (brightness && brightRow_ && brightRow_.Visibility() == X::Visibility::Visible &&
        brightness.ActualHeight() > 0) {
      double b = centre(brightness);
      if (std::abs(vol - b - step) >= 1) {
        rowHeight_ = std::clamp(rowHeight_ + (step - (vol - b)) / s, 39.2 - 6, 39.2 + 6);
        brightRow_.Height(rowHeight_);
        changed = true;
      }
    }
    alignPasses_ = changed ? alignPasses_ + 1 : 4;
  }
  void OpenSettings() {
    try {
      if (auto b = nativeSettings_.get())
        if (auto command = b.Command()) {
          auto parameter = b.CommandParameter();
          if (!parameter)
            parameter = b.DataContext();
          if (command.CanExecute(parameter)) {
            command.Execute(parameter);
            return;
          }
        }
    } catch (...) {
      Wh_Log(L"QuickSettingsCommandError %08X", winrt::to_hresult());
    }
    ShellExecuteW(nullptr, L"open", L"ms-settings:", nullptr, nullptr, SW_SHOWNORMAL);
  }
  void SmallButton(C::Control const &button) {
    Set(button, X::FrameworkElement::WidthProperty(), winrt::box_value(32.));
    Set(button, X::FrameworkElement::HeightProperty(), winrt::box_value(32.));
    Set(button, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
    Set(button, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
    Set(button, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{4, 0, 4, 0}));
    Set(button, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
  }
  C::Grid SettingsRow() {
    // 38 DIP steps: 5.6 + 38.4 lands on whole pixels at 125% (7 + 48 px).
    auto row = Grid(L"Auto,*,Auto");
    row.UseLayoutRounding(true);
    row.Height(38.4);
    row.Margin({0, 5.6, 0, 0});
    auto name = sound::Text(L"Settings", L"Настройки", L"Configuración", L"Einstellungen", L"Configurações", L"设置");
    // The hover frame hugs the text.
    title_ = C::Button();
    if (auto style = Resource(view_, L"IconButtonStyle").try_as<X::Style>())
      title_.Style(style);
    title_.Width(NAN);
    title_.Height(32);
    title_.MinWidth(0);
    title_.MinHeight(32);
    title_.Padding({8, 0, 8, 0});
    title_.Margin({-4, 0, 8, 0});
    title_.HorizontalAlignment(X::HorizontalAlignment::Left);
    title_.HorizontalContentAlignment(X::HorizontalAlignment::Left);
    title_.VerticalContentAlignment(X::VerticalAlignment::Center);
    // IconButtonStyle supplies a symbol font: take the text font from a native tile label.
    C::TextBlock text;
    text.Text(name);
    text.FontSize(14);
    text.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    text.TextTrimming(X::TextTrimming::CharacterEllipsis);
    if (auto label = Named(view_, L"TitleText").try_as<C::TextBlock>())
      text.FontFamily(label.FontFamily());
    else if (auto font = Resource(view_, L"ContentControlThemeFontFamily").try_as<M::FontFamily>())
      text.FontFamily(font);
    title_.Content(text);
    X::Automation::AutomationProperties::SetName(title_, name);
    C::Grid::SetColumn(title_, 0);
    row.Children().Append(title_);
    Keep(title_.Click(winrt::auto_revoke, [this](auto &&, auto &&) { OpenSettings(); }));
    shortcuts_ = C::StackPanel();
    shortcuts_.Orientation(C::Orientation::Horizontal);
    // 9 physical pixels at the 125% design scale, between 32-DIP plates.
    shortcuts_.Spacing(7.2);
    C::Grid::SetColumn(shortcuts_, 2);
    row.Children().Append(shortcuts_);
    display_ = ShortcutButton(sound::QuickShortcut::Display);
    NightButton();
    shortcutButtons_.clear();
    visibleShortcuts_.clear();
    settingsRow_ = row;
    return row;
  }
  U::AnimatedIcon NativeIcon(PCWSTR source) {
    auto factory = NativeAnimatedFactory();
    IInspectable inner{nullptr};
    auto icon = factory.as<U::IAnimatedIconFactory>().CreateInstance(nullptr, inner);
    if (!statics_)
      statics_ = factory.as<U::IAnimatedIconStatics>();
    icon.Source(NativeSource(source));
    icon.Width(16);
    icon.Height(16);
    icon.MirroredWhenRightToLeft(false);
    icon.IsHitTestVisible(false);
    icon.HorizontalAlignment(X::HorizontalAlignment::Center);
    icon.VerticalAlignment(X::VerticalAlignment::Center);
    return icon;
  }
  void FitShortcutGlyphs() {
    double size = FittedGlyphSize(view_);
    if (fittedGlyphSize_ == size)
      return;
    fittedGlyphSize_ = size;
    auto fit = [size](C::Button const &button) {
      if (button)
        if (auto icon = button.Content().try_as<C::FontIcon>()) {
          icon.FontSize(size);
          icon.Width(size);
          icon.Height(size);
        }
    };
    fit(display_);
    for (auto const &[action, button] : shortcutButtons_)
      fit(button);
  }
  // Same 32 DIP hover plate as the mute and Sound buttons.
  C::Button IconButton(std::wstring const &name) {
    C::Button b;
    if (auto style = Resource(view_, L"IconButtonStyle").try_as<X::Style>())
      b.Style(style);
    b.Width(32);
    b.Height(32);
    b.MinWidth(0);
    b.MinHeight(0);
    b.Padding({0, 0, 0, 0});
    b.HorizontalAlignment(X::HorizontalAlignment::Center);
    b.VerticalAlignment(X::VerticalAlignment::Center);
    X::Automation::AutomationProperties::SetName(b, name);
    C::ToolTipService::SetToolTip(b, winrt::box_value(name));
    return b;
  }
  C::Button ShortcutButton(sound::QuickShortcut action) {
    using S = sound::QuickShortcut;
    PCWSTR name = nullptr, uri = nullptr;
    wchar_t glyph = 0;
    switch (action) {
    case S::Display:
      name = sound::Text(L"Display settings", L"Параметры дисплея", L"Configuración de pantalla",
                         L"Anzeigeeinstellungen", L"Configurações de exibição", L"显示设置");
      uri = L"ms-settings:display";
      glyph = 0xe7f4;
      break;
    case S::Network:
      name = sound::Text(L"Network & internet", L"Сеть и Интернет", L"Red e Internet",
                         L"Netzwerk und Internet", L"Rede e Internet", L"网络和 Internet");
      uri = L"ms-settings:network-status";
      glyph = 0xe968;
      break;
    case S::Bluetooth:
      name = sound::Text(L"Bluetooth & devices", L"Bluetooth и устройства", L"Bluetooth y dispositivos",
                         L"Bluetooth und Geräte", L"Bluetooth e dispositivos", L"蓝牙和设备");
      uri = L"ms-settings:bluetooth";
      glyph = 0xe702;
      break;
    case S::Apps:
      name = sound::Text(L"Installed apps", L"Установленные приложения", L"Aplicaciones instaladas",
                         L"Installierte Apps", L"Aplicativos instalados", L"已安装的应用");
      uri = L"ms-settings:appsfeatures";
      glyph = 0xe71d;
      break;
    case S::Notifications:
      name = sound::Text(L"Notifications", L"Уведомления", L"Notificaciones",
                         L"Benachrichtigungen", L"Notificações", L"通知");
      uri = L"ms-settings:notifications";
      glyph = 0xea8f;
      break;
    case S::Graphics:
      name = sound::Text(L"Graphics", L"Графика", L"Gráficos", L"Grafik",
                         L"Elementos gráficos", L"图形");
      uri = L"ms-settings:display-advancedgraphics";
      glyph = 0xe950; // Component
      break;
    case S::NetworkSettings:
      name = sound::Text(L"Advanced network settings", L"Сетевые параметры",
                         L"Configuración de red avanzada", L"Erweiterte Netzwerkeinstellungen",
                         L"Configurações avançadas de rede", L"高级网络设置");
      uri = L"ms-settings:network-advancedsettings";
      glyph = 0xe839;
      break;
    case S::Power:
      name = sound::Text(L"Power", L"Питание", L"Energía", L"Strom",
                         L"Energia", L"电源");
      uri = L"ms-settings:powersleep";
      glyph = 0xe7e8;
      break;
    case S::Update:
      name = sound::Text(L"Windows Update", L"Центр обновления", L"Windows Update",
                         L"Windows Update", L"Windows Update", L"Windows 更新");
      uri = L"ms-settings:windowsupdate";
      glyph = 0xe777;
      break;
    default:
      return nullptr;
    }
    auto button = IconButton(name);
    button.Margin({4, 0, 4, 0});
    button.Content(SymbolGlyph(view_, glyph, FittedGlyphSize(view_)));
    Keep(button.Click(winrt::auto_revoke, [uri](auto &&, auto &&) {
      ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
    }));
    return button;
  }
  void NightButton() {
    night_ = IconButton(sound::Text(L"Night light", L"Ночной свет", L"Luz nocturna", L"Nachtmodus", L"Luz noturna", L"夜间模式"));
    night_.Margin({4, 0, 4, 0});
    try {
      nightIcon_ = NativeIcon(L"ControlCenter.QA_Nightlight");
      night_.Content(nightIcon_);
    } catch (...) {
      Wh_Log(L"QuickNightIconError %08X", winrt::to_hresult());
      night_.Content(SymbolGlyph(view_, 0xe708));
    }
    // Status only: QA_Nightlight's PointerOver/Pressed frames show the other
    // status, so the icon stays on NormalOn/NormalOff; the button's own hover
    // plate shows the pointer. The button template still writes
    // PointerOver/Normal into the icon through its parents (as with QA_Volume,
    // see AnimatedVolume::Reapply), so a foreign state is replaced at once.
    if (nightIcon_ && statics_) {
      auto icon = nightIcon_;
      auto statics = statics_;
      auto token = nightIcon_.RegisterPropertyChangedCallback(
          statics.StateProperty(),
          [this](X::DependencyObject const &, X::DependencyProperty const &) {
            if (reapplying_ || nightState_.empty())
              return;
            try {
              auto now = std::wstring(statics_.GetState(nightIcon_));
              if (now == nightState_)
                return;
              reapplying_ = true;
              statics_.SetState(nightIcon_, nightState_);
              reapplying_ = false;
            } catch (...) {
              reapplying_ = false;
            }
          });
      revoke_.push_back([icon, statics, token] {
        icon.UnregisterPropertyChangedCallback(statics.StateProperty(), token);
      });
      // Every opening reloads the icon and its player can start on the default
      // frame while State keeps its value (no change, no callback): jump to the
      // current status ("" first, so no Off->On transition plays).
      Keep(nightIcon_.Loaded(winrt::auto_revoke, [this](auto &&, auto &&) {
        if (nightState_.empty() || !statics_ || !nightIcon_)
          return;
        reapplying_ = true;
        try {
          statics_.SetState(nightIcon_, L"");
          statics_.SetState(nightIcon_, nightState_);
        } catch (...) {
        }
        reapplying_ = false;
      }));
    }
    Keep(night_.Click(winrt::auto_revoke, [this](auto &&, auto &&) { ToggleNight(); }));
    nightRegistry_ = RegistryNight();
    NightState();
  }
  C::Grid BrightnessRow() {
    auto row = Grid(L"40,*,40");
    row.Height(39.2);
    row.Visibility(X::Visibility::Collapsed);
    bright_ = C::Slider();
    if (auto style = Resource(view_, L"HeaderIconSliderStyle").try_as<X::Style>())
      bright_.Style(style);
    bright_.MinWidth(0);
    bright_.Minimum(0);
    bright_.Maximum(100);
    bright_.StepFrequency(1);
    bright_.SmallChange(2);
    bright_.LargeChange(10);
    // Use the system thumb tooltip, as on native Windows sliders.
    X::Automation::AutomationProperties::SetName(bright_, sound::Text(L"Brightness", L"Яркость", L"Brillo", L"Helligkeit", L"Brilho", L"亮度"));
    C::Grid::SetColumn(bright_, 1);
    row.Children().Append(bright_);
    revoke_.push_back([tip = UseNativeSliderToolTip(bright_, journal_)] { tip->Stop(); });
    Keep(bright_.ValueChanged(winrt::auto_revoke, [this](auto &&, auto const &args) {
      if (sync_ || !ddc_)
        return;
      int value = int(std::lround(args.NewValue()));
      lastUser_ = GetTickCount64();
      brightCache[monitor_] = {value, brightnessBackend_};
      ddc_->Write(monitor_, value, brightnessBackend_);
    }));
    Keep(bright_.PointerWheelChanged(
        winrt::auto_revoke, [this](auto &&, X::Input::PointerRoutedEventArgs const &args) {
          try {
            if (args.Handled())
              return;
            auto point = args.GetCurrentPoint(bright_);
            if (point.Properties().IsHorizontalMouseWheel())
              return;
            double delta = point.Properties().MouseWheelDelta() / 120.;
            if (!delta)
              return;
            bright_.Value(std::clamp(bright_.Value() + delta * bright_.SmallChange(),
                                     bright_.Minimum(), bright_.Maximum()));
            args.Handled(true);
          } catch (...) {
          }
        }));
    brightRow_ = row;
    return row;
  }
  // Night light status, read (never written) from the shell's CloudStore state
  // (byte 18: 0x15 on, 0x13 off).
  int RegistryNight() {
    if (!nightRegistryWatch_.Changed())
      return nightRegistry_;
    BYTE data[256];
    DWORD size = sizeof(data);
    if (RegGetValueW(HKEY_CURRENT_USER, nightRegistryPath, L"Data", RRF_RT_REG_BINARY, nullptr, data, &size) !=
            ERROR_SUCCESS ||
        size < 19)
      return -1;
    return data[18] == 0x15 ? 1 : data[18] == 0x13 ? 0 : -1;
  }
  bool NightOn() { return nightRegistry_ == 1; }
  void NightState() {
    if (!night_)
      return;
    bool on = NightOn();
    auto state = std::wstring(on ? L"NormalOn" : L"NormalOff");
    if (nightIcon_ && statics_ && state != nightState_) {
      nightState_ = state;
      reapplying_ = true;
      try {
        statics_.SetState(nightIcon_, state);
      } catch (...) {
      }
      reapplying_ = false;
    }
    std::wstring name = nightRegistry_ < 0 ? sound::Text(L"Night light", L"Ночной свет", L"Luz nocturna", L"Nachtmodus", L"Luz noturna", L"夜间模式")
                    : on ? sound::Text(L"Night light: on", L"Ночной свет включен", L"Luz nocturna activada", L"Nachtmodus ein", L"Luz noturna ativada", L"夜间模式已打开")
                         : sound::Text(L"Night light: off", L"Ночной свет выключен", L"Luz nocturna desactivada", L"Nachtmodus aus", L"Luz noturna desativada", L"夜间模式已关闭");
    if (name != nightTip_) {
      nightTip_ = name;
      C::ToolTipService::SetToolTip(night_, winrt::box_value(name));
      X::Automation::AutomationProperties::SetName(night_, name);
    }
  }
  void PollNight() {
    int night = RegistryNight();
    if (night != nightRegistry_) {
      nightRegistry_ = night;
      NightState();
    }
  }
  static void *Identity(IInspectable const &o) {
    return o ? winrt::get_abi(o.as<winrt::Windows::Foundation::IUnknown>()) : nullptr;
  }
  // Tile containers are recycled as the pager changes pages.
  X::FrameworkElement NightTileNow() {
    void *mine = nightIcon_ ? Identity(nightIcon_) : nullptr;
    X::FrameworkElement found{nullptr};
    std::function<void(X::DependencyObject const &)> walk = [&](X::DependencyObject const &o) {
      if (found)
        return;
      if (auto a = o.try_as<U::AnimatedIcon>())
        if (Identity(a) != mine && Class(a.Source()) == L"ControlCenter.QA_Nightlight") {
          found = a.as<X::FrameworkElement>();
          return;
        }
      for (int i = 0; i < M::VisualTreeHelper::GetChildrenCount(o); i++)
        walk(M::VisualTreeHelper::GetChild(o, i));
    };
    walk(view_);
    if (!found)
      return nullptr;
    for (auto p = Parent(found); p && p != view_; p = Parent(p)) {
      // PaginatedToggleButton is a shell Control, not necessarily a XAML
      // ToggleButton. Its own automation peer implements Toggle/Invoke.
      if (Class(p) == L"ControlCenter.PaginatedToggleButton") {
        auto control = p.try_as<C::Control>();
        return control && control.IsEnabled() ? p : nullptr;
      }
      if (auto toggle = p.try_as<P::ToggleButton>())
        return toggle.IsEnabled() ? p : nullptr;
    }
    return nullptr;
  }
  bool ToggleNightTile() {
    try {
      if (auto tile = NightTileNow())
        if (auto peer =
                X::Automation::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(tile)) {
          if (auto toggle = peer.GetPattern(X::Automation::Peers::PatternInterface::Toggle)
                                .try_as<X::Automation::Provider::IToggleProvider>()) {
            toggle.Toggle();
            return true;
          }
          if (auto invoke = peer.GetPattern(X::Automation::Peers::PatternInterface::Invoke)
                                .try_as<X::Automation::Provider::IInvokeProvider>()) {
            invoke.Invoke();
            return true;
          }
        }
    } catch (...) {
      Wh_Log(L"QuickNightToggleError %08X", winrt::to_hresult());
    }
    return false;
  }
  static void OpenNightSettings() {
    ShellExecuteW(nullptr, L"open", L"ms-settings:nightlight", nullptr, nullptr, SW_SHOWNORMAL);
  }
  void FinishNightSearch() {
    auto pager = std::exchange(nightPager_, nullptr);
    if (pager && pager.SelectedPageIndex() == nightSearchPage_)
      pager.SelectedPageIndex(nightStartPage_);
  }
  void NextNightPage() {
    nightSearchPage_ = (nightSearchPage_ + 1) % nightPager_.NumberOfPages();
    nightPager_.SelectedPageIndex(nightSearchPage_);
    // Let the shell realize the next page before looking for its tile.
    nightSearchAfter_ = GetTickCount64() + 200;
  }
  void ToggleNight() {
    if (nightPager_ || ToggleNightTile())
      return;
    try {
      auto pager = Named(view_, L"QuickActionsPager").try_as<U::PipsPager>();
      if (pager && pager.NumberOfPages() > 1 && pager.SelectedPageIndex() >= 0) {
        nightStartPage_ = nightSearchPage_ = pager.SelectedPageIndex();
        nightPager_ = pager;
        NextNightPage();
        return;
      }
    } catch (...) {
      nightPager_ = nullptr;
      Wh_Log(L"QuickNightPagerError %08X", winrt::to_hresult());
    }
    OpenNightSettings();
  }
  void ContinueNightSearch() {
    if (!nightPager_)
      return;
    if (!visible_ || nightPager_.SelectedPageIndex() != nightSearchPage_) {
      FinishNightSearch();
      return;
    }
    if (GetTickCount64() < nightSearchAfter_)
      return;
    if (ToggleNightTile()) {
      FinishNightSearch();
      return;
    }
    int pages = nightPager_.NumberOfPages();
    if (pages > 1 && (nightSearchPage_ + 1) % pages != nightStartPage_) {
      NextNightPage();
      return;
    }
    FinishNightSearch();
    OpenNightSettings();
  }
  X::FrameworkElement NativeBrightnessRow(X::FrameworkElement const &group) {
    auto icon = Named(group, L"BrightnessPlayer");
    if (!icon)
      return nullptr;
    for (auto parent = Parent(icon); parent && parent != group; parent = Parent(parent))
      if (parent.try_as<C::GridViewItem>())
        return parent;
    return nullptr;
  }
  C::Slider NativeBrightnessSlider(X::FrameworkElement const &row) {
    auto current = Find(row, [](auto const &element) {
      return !!element.template try_as<C::Slider>();
    }).try_as<C::Slider>();
    if (current)
      return current;
    return row && row == nativeBrightRow_.get() ? nativeBright_ : nullptr;
  }
  bool NativeBrightnessUsable(X::FrameworkElement const &row, C::Slider const &slider) {
    if (!row || !slider || !slider.IsEnabled() || slider.Maximum() <= slider.Minimum() ||
        slider.Visibility() != X::Visibility::Visible)
      return false;
    // The source branch decides availability. Hiding L1 while showing Sound
    // must not detach/rebind the control; neither may our zero-height wrapper.
    auto parent = slider == nativeBright_ ? nativeBrightParent_.get() : Parent(slider);
    for (auto element = parent; element; element = Parent(element)) {
      if (element.Visibility() != X::Visibility::Visible)
        return false;
      if (auto control = element.try_as<C::Control>(); control && !control.IsEnabled())
        return false;
      if (element == row)
        return true;
    }
    return false;
  }
  void WatchNativeBrightnessTip(C::Slider const &slider) {
    if (watchedBrightnessTip_ == slider)
      return;
    brightnessTip_.reset();
    brightnessTipJournal_.Restore();
    watchedBrightnessTip_ = slider;
    if (slider)
      brightnessTip_ = UseNativeSliderToolTip(slider, brightnessTipJournal_);
  }
  void RestoreNativeBrightness() {
    for (auto &revoke : nativeBrightnessRevoke_)
      try {
        revoke();
      } catch (...) {
        Wh_Log(L"Native brightness handler cleanup: %08X", winrt::to_hresult());
      }
    nativeBrightnessRevoke_.clear();
    nativeBrightnessJournal_.Restore();
    nativeBrightnessSeen_.clear();
    nativeBright_ = nullptr;
    nativeBrightRow_ = nullptr;
    nativeBrightParent_ = nullptr;
    alignPasses_ = 0;
  }
  bool MoveNativeBrightness(X::FrameworkElement const &row, C::Slider const &slider) {
    if (nativeBright_ == slider && nativeBrightRow_.get() == row && Parent(slider) == brightRow_)
      return true;
    RestoreNativeBrightness();
    auto parent = Parent(slider).try_as<C::Panel>();
    uint32_t index = 0;
    if (!brightRow_ || !parent || parent.IsItemsHost() ||
        !parent.Children().IndexOf(slider, index))
      return false;
    auto binding = slider.GetBindingExpression(P::RangeBase::ValueProperty());
    auto model = VolumeModel(slider);
    try {
      auto set = [&](auto const &property, auto const &value) {
        nativeBrightnessJournal_.Save(slider, property);
        slider.SetValue(property, winrt::box_value(value));
      };
      // Keep inherited DataContext live, including future replacements in the
      // source template. Value/Min/Max/IsEnabled bindings and handlers stay native.
      if (slider.ReadLocalValue(X::FrameworkElement::DataContextProperty()) ==
          X::DependencyProperty::UnsetValue()) {
        nativeBrightnessJournal_.Save(slider, X::FrameworkElement::DataContextProperty());
        D::Binding context;
        context.Source(parent);
        context.Path(X::PropertyPath(L"DataContext"));
        context.Mode(D::BindingMode::OneWay);
        slider.SetBinding(X::FrameworkElement::DataContextProperty(), context);
      }
      set(C::Grid::ColumnProperty(), 1);
      set(C::Grid::RowProperty(), 0);
      set(C::Grid::ColumnSpanProperty(), 1);
      set(C::Grid::RowSpanProperty(), 1);
      set(X::FrameworkElement::WidthProperty(), static_cast<double>(NAN));
      set(X::FrameworkElement::MinWidthProperty(), 0.);
      set(X::FrameworkElement::MaxWidthProperty(), static_cast<double>(INFINITY));
      set(X::FrameworkElement::MarginProperty(), X::Thickness{});
      set(X::FrameworkElement::HorizontalAlignmentProperty(), X::HorizontalAlignment::Stretch);
      auto source = winrt::make_weak(parent);
      auto destination = winrt::make_weak(brightRow_);
      nativeBrightnessJournal_.undo.push_back([source, destination, slider, index] {
        if (auto dest = destination.get()) {
          uint32_t current;
          if (dest.Children().IndexOf(slider, current))
            dest.Children().RemoveAt(current);
        }
        // Do not take the control back if Windows has already reparented it.
        if (auto original = source.get(); original && !Parent(slider)) {
          uint32_t current;
          if (!original.Children().IndexOf(slider, current))
            original.Children().InsertAt(std::min(index, original.Children().Size()), slider);
        }
      });
      nativeBright_ = slider;
      nativeBrightRow_ = winrt::make_weak(row);
      nativeBrightParent_ = source;
      parent.Children().RemoveAt(index);
      brightRow_.Children().Append(slider);
      // An unexpected ElementName/RelativeSource binding must fall back to the
      // untouched Windows row rather than silently control a different model.
      if (slider.GetBindingExpression(P::RangeBase::ValueProperty()) != binding ||
          VolumeModel(slider) != model)
        throw winrt::hresult_error(E_FAIL, L"Native brightness binding source changed");
      Wh_Log(L"Native brightness slider moved into the custom row; binding preserved");
      return true;
    } catch (...) {
      Wh_Log(L"Native brightness move: %08X", winrt::to_hresult());
      RestoreNativeBrightness();
      return false;
    }
  }
  void HideUnavailableBrightness(X::FrameworkElement const &row, bool hide) {
    auto hidden = hiddenBrightnessRow_.get();
    if (hidden && row == hidden && hide)
      return;
    unavailableBrightness_.Restore();
    hiddenBrightnessRow_ = nullptr;
    if (!hide)
      return;
    // Keep the native visibility binding and slider state live so a monitor
    // change can bring the native row back while Quick Settings is open.
    unavailableBrightness_.Save(row, X::FrameworkElement::MinHeightProperty());
    unavailableBrightness_.Save(row, X::FrameworkElement::MaxHeightProperty());
    unavailableBrightness_.Save(row, X::UIElement::IsHitTestVisibleProperty());
    unavailableBrightness_.Save(row, X::FrameworkElement::MarginProperty());
    unavailableBrightness_.Save(row, X::UIElement::OpacityProperty());
    hiddenBrightnessRow_ = winrt::make_weak(row);
    row.MinHeight(0);
    row.MaxHeight(0);
    row.Margin({0, 0, 0, 0});
    row.Opacity(0);
    row.IsHitTestVisible(false);
  }
  bool BrightnessTemplateMissing(X::FrameworkElement const &row, C::Slider const &slider) {
    if (!row || slider || row.Visibility() != X::Visibility::Visible) {
      missingBrightnessSlider_ = nullptr;
      return false;
    }
    if (hiddenBrightnessRow_.get() == row)
      return true;
    if (!PanelVisible()) {
      missingBrightnessSlider_ = nullptr;
      return false;
    }
    // The shell can load the icon before the slider. Leave this row alone for
    // one layout interval, then hide it unless the real control has arrived.
    auto now = GetTickCount64();
    if (missingBrightnessSlider_.get() != row) {
      missingBrightnessSlider_ = winrt::make_weak(row);
      missingBrightnessSince_ = now;
    }
    return now - missingBrightnessSince_ >= 250;
  }
  void PlaceDisplayActions(X::FrameworkElement const &group, bool opening) {
    if (!settingsRow_ || !night_ || !display_ || std::exchange(placingBrightness_, true))
      return;
    struct Reset {
      bool &flag;
      ~Reset() { flag = false; }
    } reset{placingBrightness_};
    auto nativeRow = NativeBrightnessRow(group);
    if (!settings_.brightnessEnabled && nativeRow && First(nativeRow, 76))
      Set(nativeRow, X::UIElement::VisibilityProperty(), winrt::box_value(X::Visibility::Collapsed));
    auto nativeSlider = NativeBrightnessSlider(nativeRow);
    WatchNativeBrightnessTip(nativeSlider);
    bool nativeVisible = settings_.brightnessEnabled && NativeBrightnessUsable(nativeRow, nativeSlider);
    // Resolve the cache and any completed monitor read before deciding which
    // row owns the buttons. Never lay them out in both rows on the first pass.
    Brightness(opening, nativeVisible);
    if (nativeBright_ && (!nativeVisible || nativeBright_ != nativeSlider ||
                         nativeBrightRow_.get() != nativeRow))
      RestoreNativeBrightness();
    bool moved = nativeVisible && MoveNativeBrightness(nativeRow, nativeSlider);
    bool missingSlider = settings_.brightnessEnabled &&
                         BrightnessTemplateMissing(nativeRow, nativeSlider);
    HideUnavailableBrightness(nativeRow, settings_.brightnessEnabled && nativeRow &&
                                            nativeRow.Visibility() == X::Visibility::Visible &&
                                            (moved || (!nativeVisible && (nativeSlider || missingSlider))));
    bool show = settings_.brightnessEnabled && (moved || (!nativeVisible && ddcBrightness_ >= 0));
    if (brightRow_) {
      auto visibility = show ? X::Visibility::Visible : X::Visibility::Collapsed;
      if (brightRow_.Visibility() != visibility) {
        brightRow_.Visibility(visibility);
        alignPasses_ = 0;
      }
      bright_.Visibility(moved ? X::Visibility::Collapsed : X::Visibility::Visible);
      // DDC can finish between two layout passes. Style the row as soon as
      // it becomes visible, including the native control on a laptop.
      pendingBrightness_ = show && !StyleBrightness();
    }
    // A native row kept in place can already provide its own Display button.
    bool nativeDisplay = !moved && nativeVisible && Find(nativeRow, [](auto const &e) {
      auto button = e.template try_as<C::Button>();
      return button && button.Visibility() == X::Visibility::Visible &&
             String(button.CommandParameter()) == L"ms-settings:display";
    });
    auto shortcuts = sound::QuickShortcuts(settings_.quickShortcuts, show || nativeDisplay);
    bool changed = shortcuts != visibleShortcuts_;
    if (changed) {
      shortcuts_.Children().Clear();
      shortcuts_.Margin(shortcuts.empty() ? X::Thickness{} : X::Thickness{4, 0, 4, 0});
    }
    if (brightRow_) {
      auto place = [&](C::Button const &button, int column) {
        uint32_t index = 0;
        bool attached = brightRow_.Children().IndexOf(button, index);
        if (show && !attached) {
          button.Margin({4, 0, 4, 0});
          C::Grid::SetColumn(button, column);
          brightRow_.Children().Append(button);
        } else if (!show && attached) {
          brightRow_.Children().RemoveAt(index);
        }
      };
      place(display_, 2);
      place(night_, 0);
    }
    if (changed) {
      for (auto action : shortcuts) {
        auto it = shortcutButtons_.find(action);
        if (it == shortcutButtons_.end())
          it = shortcutButtons_.emplace(action, ShortcutButton(action)).first;
        if (it->second) {
          it->second.Margin({0, 0, 0, 0});
          shortcuts_.Children().Append(it->second);
        }
      }
      visibleShortcuts_ = std::move(shortcuts);
    }
  }
  void BrightnessName() {
    if (!bright_)
      return;
    auto name = brightnessBackend_ == Ddc::Backend::HdrSdrWhiteLevel
                    ? sound::Text(L"SDR content brightness (HDR)", L"Яркость SDR-содержимого (HDR)",
                                  L"Brillo del contenido SDR (HDR)", L"SDR-Inhaltshelligkeit (HDR)",
                                  L"Brilho do conteúdo SDR (HDR)", L"SDR 内容亮度（HDR）")
                    : sound::Text(L"Brightness", L"Яркость", L"Brillo", L"Helligkeit", L"Brilho", L"亮度");
    if (X::Automation::AutomationProperties::GetName(bright_) != name)
      X::Automation::AutomationProperties::SetName(bright_, name);
  }
  bool PanelVisible() { return WindowShown(host_); }
  void ApplyBright(int value) {
    ddcBrightness_ = value;
    if (!bright_)
      return;
    if (value >= 0 && std::lround(bright_.Value()) != value) {
      sync_ = true;
      bright_.Value(value);
      sync_ = false;
    }
  }
  // Panel monitor: cached value at once, a DDC/CI read on opening and every 3 s
  // while open (not while the user is changing it).
  void Brightness(bool opening, bool nativeAvailable) {
    if (!brightRow_ || !settings_.brightnessEnabled)
      return;
    auto now = GetTickCount64();
    auto monitor = MonitorFromWindow(host_, MONITOR_DEFAULTTONEAREST);
    bool availabilityChanged = nativeBrightnessAvailable_ != nativeAvailable;
    nativeBrightnessAvailable_ = nativeAvailable;
    if (monitor != monitor_ || availabilityChanged) {
      monitor_ = monitor;
      if (monitor != requestedMonitor_ || availabilityChanged)
        lastRead_ = 0;
      auto cached = brightCache.find(monitor);
      brightnessBackend_ = cached != brightCache.end() ? cached->second.backend : Ddc::Backend::None;
      BrightnessName();
      ApplyBright(cached != brightCache.end() ? cached->second.value : -1);
    }
    if (!ddc_)
      return;
    if (!nativeAvailable && (!lastRead_ || now - lastRead_ > (opening ? 250 : 3000)) &&
        now - lastUser_ > 1500 &&
        (opening || visible_)) {
      lastRead_ = now;
      requestedMonitor_ = monitor_;
      ddc_->Read(monitor_);
    }
    auto r = ddc_->Latest();
    if (r.revision != seenRevision_) {
      seenRevision_ = r.revision;
      if (r.monitor == monitor_) {
        bool modeChanged = brightnessBackend_ != r.backend;
        brightnessBackend_ = r.backend;
        BrightnessName();
        int value = r.supported ? r.value : -1;
        brightCache[monitor_] = {value, r.backend};
        if (r.error && r.error != brightnessError_)
          Wh_Log(L"Monitor brightness backend %d: error %d", int(r.backend), r.error);
        brightnessError_ = r.error;
        if (now - lastUser_ > 1500 || !r.supported || r.error || modeChanged)
          ApplyBright(value);
      }
    }
  }

  double BatteryTrailingMargin() const {
    // Native plate inset (2) + this margin (1.2) + shortcut inset (4)
    // gives a 7.2-DIP gap: 9 physical pixels at 125%.
    return visibleShortcuts_.empty() ? 6. : 1.2;
  }
  bool BatteryFirst(IInspectable const &object, int tag) {
    return batteryDone_.insert({winrt::get_abi(object), tag}).second;
  }
  void BatterySet(X::DependencyObject const &object, X::DependencyProperty const &property,
                  IInspectable const &value) {
    batteryJournal_.Save(object, property);
    object.SetValue(property, value);
  }
  bool BatteryFooterOnly(X::FrameworkElement const &left) {
    bool battery = false, foreign = false;
    Find(left, [&](auto const &element) {
      auto button = element.template try_as<P::ButtonBase>();
      if (!button || element.Visibility() == X::Visibility::Collapsed)
        return false;
      auto id = String(ModelValue(button.DataContext(), L"Id"));
      auto command = String(button.CommandParameter());
      bool batteryIcon = bool(Find(button, [](auto const &part) {
        auto icon = part.template try_as<U::AnimatedIcon>();
        return icon && Class(icon.Source()) == L"ControlCenter.QA_PowerBattery";
      }));
      if (sound::BatteryFooterAction(id, command, batteryIcon))
        battery = true;
      else
        foreign = true;
      return false;
    });
    return battery && !foreign;
  }
  void RestoreBatteryFooter() {
    if (changingBattery_)
      return;
    changingBattery_ = true;
    movedBatteryFooter_ = {};
    batteryJournal_.Restore();
    batteryDone_.clear();
    changingBattery_ = false;
  }
  void WatchBatteryFooter(X::FrameworkElement const &left) {
    auto validate = [this] {
      if (restoring_ || changingBattery_)
        return;
      if (auto moved = movedBatteryFooter_.get(); moved && !BatteryFooterOnly(moved)) {
        RestoreBatteryFooter();
        dirty_ = true;
      }
    };
    Find(left, [&](auto const &element) {
      auto token = element.RegisterPropertyChangedCallback(
          X::FrameworkElement::DataContextProperty(), [validate](auto &&, auto &&) { validate(); });
      batteryJournal_.undo.push_back([element, token] {
        element.UnregisterPropertyChangedCallback(X::FrameworkElement::DataContextProperty(), token);
      });
      if (auto items = element.template try_as<C::ItemsControl>()) {
        auto collection = items.Items();
        auto changed = collection.VectorChanged([validate](auto &&, auto &&) { validate(); });
        batteryJournal_.undo.push_back([collection, changed] { collection.VectorChanged(changed); });
      }
      return false;
    });
  }
  // Move the shell's actual footer ItemsControl, not a copy of its battery icon.
  // Keep its item templates, commands, bindings and future collection changes.
  bool MoveBatteryFooter(X::FrameworkElement const &left, X::FrameworkElement const &footer) {
    if (!left || !settingsRow_ || !BatteryFooterOnly(left)) {
      if (settingsRow_ && First(view_, 72))
        Wh_Log(L"Quick battery: LeftFooter was not found");
      return false;
    }
    // A template root can be owned by a ContentPresenter rather than directly
    // by a Panel. Move its enclosing slot; never remove generated ItemsPanel
    // children, whose collection is controlled by the ItemsControl.
    for (auto node = left; node; node = Parent(node))
      if (node == settingsRow_)
        return true;
    auto moving = left;
    C::Panel parent{nullptr};
    uint32_t index = 0;
    for (auto node = left; node && node != footer; node = Parent(node)) {
      auto candidate = Parent(node).try_as<C::Panel>();
      if (candidate && !candidate.IsItemsHost() && candidate.Children().IndexOf(node, index)) {
        moving = node;
        parent = candidate;
        break;
      }
    }
    if (!parent) {
      if (First(left, 73))
        Wh_Log(L"Quick battery: no detachable slot, left=%s parent=%s footer=%s",
               Class(left).c_str(), Class(Parent(left)).c_str(), Class(footer).c_str());
      return false;
    }
    auto element = moving;
    // Preserve the former inheritance source, including subsequent DataContext
    // replacements. Never overwrite an explicit native DataContext/binding.
    if (element.ReadLocalValue(X::FrameworkElement::DataContextProperty()) ==
        X::DependencyProperty::UnsetValue()) {
      batteryJournal_.Save(element, X::FrameworkElement::DataContextProperty());
      D::Binding binding;
      binding.Source(parent);
      binding.Path(X::PropertyPath(L"DataContext"));
      binding.Mode(D::BindingMode::OneWay);
      element.SetBinding(X::FrameworkElement::DataContextProperty(), binding);
    }
    BatterySet(element, C::Grid::ColumnProperty(), winrt::box_value(1));
    BatterySet(element, C::Grid::RowProperty(), winrt::box_value(0));
    BatterySet(element, C::Grid::ColumnSpanProperty(), winrt::box_value(1));
    BatterySet(element, C::Grid::RowSpanProperty(), winrt::box_value(1));
    BatterySet(element, X::FrameworkElement::WidthProperty(), winrt::box_value(static_cast<double>(NAN)));
    BatterySet(element, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
    BatterySet(element, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
    BatterySet(element, X::FrameworkElement::MarginProperty(),
        winrt::box_value(X::Thickness{0, 0, BatteryTrailingMargin(), 0}));
    BatterySet(element, X::FrameworkElement::HorizontalAlignmentProperty(),
        winrt::box_value(X::HorizontalAlignment::Right));
    BatterySet(element, X::FrameworkElement::VerticalAlignmentProperty(),
        winrt::box_value(X::VerticalAlignment::Center));
    auto oldParent = winrt::make_weak(parent);
    auto newParent = winrt::make_weak(settingsRow_);
    // Registered before the mutation, so a failed Append is reversible as well.
    batteryJournal_.undo.push_back([oldParent, newParent, element, index] {
      if (auto dest = newParent.get()) {
        uint32_t current = 0;
        if (dest.Children().IndexOf(element, current))
          dest.Children().RemoveAt(current);
      }
      if (auto source = oldParent.get(); source && !Parent(element)) {
        uint32_t current = 0;
        if (!source.Children().IndexOf(element, current))
          source.Children().InsertAt(std::min(index, source.Children().Size()), element);
      }
    });
    parent.Children().RemoveAt(index);
    settingsRow_.Children().Append(element);
    movedBatteryFooter_ = winrt::make_weak(left);
    WatchBatteryFooter(left);
    Wh_Log(L"Quick battery: moved %s from %s into All settings",
           Class(element).c_str(), Class(parent).c_str());
    return true;
  }
  void PositionBattery(X::FrameworkElement const &left) {
    if (!settingsRow_ || !left || !left.IsLoaded() ||
        settingsRow_.ColumnDefinitions().Size() != 3)
      return;
    auto slot = left;
    for (auto parent = Parent(slot); parent && parent != settingsRow_; parent = Parent(slot))
      slot = parent;
    if (Parent(slot) != settingsRow_)
      return;
    double wanted = 0;
    Find(left, [&](auto const &node) {
      if (auto button = node.template try_as<C::Button>(); button && button.IsLoaded())
        wanted = std::max(wanted, double(button.DesiredSize().Width));
      return false;
    });
    if (wanted <= 0)
      return;
    auto root = settingsRow_.XamlRoot();
    double scale = root ? root.RasterizationScale() : 1.;
    double available = std::round(settingsRow_.ColumnDefinitions().GetAt(1).ActualWidth() * scale) -
                       std::round(BatteryTrailingMargin() * scale);
    // Enlarge the battery's layout slot into the free space on its left.
    // The native content, symmetric padding and Settings geometry stay intact.
    double shift = std::max(0., std::ceil(wanted * scale - 1e-6) - available) / scale;
    X::Thickness margin{-shift, 0, BatteryTrailingMargin(), 0};
    if (slot.Margin() != margin)
      BatterySet(slot, X::FrameworkElement::MarginProperty(), winrt::box_value(margin));
  }
  void CompactBattery(X::FrameworkElement const &left) {
    // Match the gear: 36-DIP button, with a 2-DIP template inset on every
    // side, giving both native hover plates the same 32-DIP height.
    Find(left, [&](auto const &element) {
      if (auto button = element.template try_as<C::Button>()) {
        if (BatteryFirst(button, 70)) {
          BatterySet(button, X::FrameworkElement::HeightProperty(), winrt::box_value(36.));
          BatterySet(button, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
          BatterySet(button, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
          BatterySet(button, X::FrameworkElement::WidthProperty(), winrt::box_value(static_cast<double>(NAN)));
          BatterySet(button, X::FrameworkElement::MaxWidthProperty(), winrt::box_value(static_cast<double>(INFINITY)));
          BatterySet(button, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{}));
          BatterySet(button, C::Control::PaddingProperty(), winrt::box_value(X::Thickness{8, 0, 8, 0}));
          BatterySet(button, C::Control::HorizontalContentAlignmentProperty(),
              winrt::box_value(X::HorizontalAlignment::Center));
          BatterySet(button, C::Control::VerticalContentAlignmentProperty(),
              winrt::box_value(X::VerticalAlignment::Center));
          BatterySet(button, X::FrameworkElement::VerticalAlignmentProperty(),
              winrt::box_value(X::VerticalAlignment::Center));
        }
        // Normalize native footer slots; measure the gap from the hover
        // plate, including its 2-DIP inset, to the next button plate.
        for (auto slot = Parent(button); slot && slot != settingsRow_; slot = Parent(slot)) {
          bool outer = Parent(slot) == settingsRow_;
          if (BatteryFirst(slot, 75)) {
            BatterySet(slot, X::FrameworkElement::MarginProperty(),
                winrt::box_value(X::Thickness{0, 0, outer ? BatteryTrailingMargin() : 0., 0}));
            BatterySet(slot, X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.));
            BatterySet(slot, X::FrameworkElement::WidthProperty(), winrt::box_value(static_cast<double>(NAN)));
            BatterySet(slot, X::FrameworkElement::MinWidthProperty(), winrt::box_value(0.));
            BatterySet(slot, X::FrameworkElement::MaxWidthProperty(), winrt::box_value(static_cast<double>(INFINITY)));
            BatterySet(slot, X::FrameworkElement::VerticalAlignmentProperty(),
                winrt::box_value(X::VerticalAlignment::Center));
          }
          if (outer && std::abs(slot.Margin().Right - BatteryTrailingMargin()) > .001)
            BatterySet(slot, X::FrameworkElement::MarginProperty(),
                winrt::box_value(X::Thickness{0, 0, BatteryTrailingMargin(), 0}));
        }
        if (auto presenter = Named(button, L"ContentPresenter"); presenter && BatteryFirst(presenter, 71))
          BatterySet(presenter, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{2, 2, 2, 2}));
        // Keep the native icon/font/bindings, but centre both icon branches and
        // the percentage on the gear axis (the new percentage has a -1 top inset).
        if (auto content = button.Content().template try_as<X::FrameworkElement>()) {
          if (BatteryFirst(content, 76))
            BatterySet(content, X::FrameworkElement::VerticalAlignmentProperty(),
                winrt::box_value(X::VerticalAlignment::Center));
          Find(content, [&](auto const &part) {
            if (part.template try_as<C::TextBlock>() && BatteryFirst(part, 77)) {
              auto margin = part.Margin();
              margin.Top = margin.Bottom = 0;
              BatterySet(part, X::FrameworkElement::MarginProperty(), winrt::box_value(margin));
              BatterySet(part, X::FrameworkElement::VerticalAlignmentProperty(),
                  winrt::box_value(X::VerticalAlignment::Center));
            }
            return false;
          });
        }
      }
      return false; // Visit all native buttons without stopping the traversal.
    });
    PositionBattery(left);
  }
  void Footer(X::FrameworkElement const &l1) {
    if (!l1)
      return;
    if (l1.Visibility() != X::Visibility::Visible) {
      auto frame = Named(view_, L"L2Frame").try_as<C::ContentControl>();
      auto page = frame ? frame.Content().try_as<X::FrameworkElement>() : nullptr;
      // Sound owns its own footer. Restoring the shared QS footer underneath
      // it adds 48 DIP to the first QS return measurement, then removes them
      // on the next layout. Keep the compact layout during Sound/transitions.
      // Named parts can be virtualized, so also consult the page's namescope.
      if (!page || !page.IsLoaded() || page.FindName(L"OutputGroupTitle") ||
          Named(page, L"OutputGroupTitle"))
        return;
      // Other native L2 pages (for example Wi-Fi) still use their footer actions.
      RestoreBatteryFooter();
      footerVisibilityJournal_.Restore();
      return;
    }
    // FooterGrid can be a sibling of L1Grid, rather than its descendant.
    // Exclude L2 owners explicitly instead of assuming the parent hierarchy.
    auto footer = Find(view_, [this](auto const &element) {
      if (element.Name() != L"FooterGrid")
        return false;
      for (auto owner = Parent(element); owner && owner != view_; owner = Parent(owner))
        if (owner.Name() == L"L2Frame" ||
            Class(owner).find(L"ControlCenter.FullScreenPage") != std::wstring::npos)
          return false;
      return true;
    });
    if (!footer) {
      if (First(view_, 74)) Wh_Log(L"Quick battery: FooterGrid was not found");
      return;
    }
    if (!nativeSettings_.get()) {
      auto right = Named(footer, L"RightFooter");
      if (auto icon = Find(right ? right : footer, [](auto const &e) {
            auto a = e.template try_as<U::AnimatedIcon>();
            return a && Class(a.Source()) == L"ControlCenter.QA_All_Settings";
          }))
        for (auto p = Parent(icon); p && p != footer; p = Parent(p))
          if (auto button = p.try_as<C::Button>()) {
            nativeSettings_ = winrt::make_weak(button);
            break;
          }
    }
    auto left = movedBatteryFooter_.get();
    if (left && !BatteryFooterOnly(left)) {
      RestoreBatteryFooter();
      left = nullptr;
    }
    if (!left)
      left = Named(footer, L"LeftFooter");
    bool moved = MoveBatteryFooter(left, footer);
    if (moved)
      CompactBattery(left);
    // A group ItemsControl can contain another empty ItemsControl. Its item
    // count is not evidence of a visible action, and used to leave a spare
    // gear/footer on battery-less desktops after the stricter battery filter.
    if (left && !left.IsLoaded()) {
      RetryLayout();
      return;
    }
    bool used = left && Find(left, [](auto const &element) {
      return element.template try_as<P::ButtonBase>() &&
             element.Visibility() == X::Visibility::Visible;
    });
    // Our Settings title has a working URI fallback even if the native gear
    // template is unfamiliar. Only actual, unmoved left-side actions need space.
    auto want = !moved && used ? X::Visibility::Visible : X::Visibility::Collapsed;
    if (footer.Visibility() != want) {
      footerVisibilityJournal_.Save(footer, X::UIElement::VisibilityProperty());
      footer.Visibility(want);
    }
  }
  // The light Border spans the tiles and the sliders rows: end it above the sliders.
  void DarkBlock(C::Grid const &l1, X::FrameworkElement const &sliders) {
    if (!sliders)
      return;
    int row = C::Grid::GetRow(sliders);
    for (auto const &child : l1.Children())
      if (auto border = child.try_as<C::Border>(); border && border.Name().empty()) {
        int top = C::Grid::GetRow(border), span = C::Grid::GetRowSpan(border);
        if (top < row && top + span > row)
          Set(border, C::Grid::RowSpanProperty(), winrt::box_value(row - top));
        // Its edge divides the tiles from the dark block: the divider colour for
        // the slider rails and the Sound page's SV/VM divider.
        if (top < row) {
          quickDivider = winrt::make_weak(border);
        }
      }
  }
  void Pager() {
    auto pager = Named(view_, L"QuickActionsPager").try_as<U::PipsPager>();
    if (!pager)
      return;
    if (First(pager, 1)) {
      normalPip_ = pager.NormalPipStyle();
      selectedPip_ = pager.SelectedPipStyle();
      Set(pager, U::PipsPager::PreviousButtonVisibilityProperty(),
          winrt::box_value(U::PipsPagerButtonVisibility::Collapsed));
      Set(pager, U::PipsPager::NextButtonVisibilityProperty(),
          winrt::box_value(U::PipsPagerButtonVisibility::Collapsed));
    }
    double pipScale = pager.XamlRoot() ? pager.XamlRoot().RasterizationScale() : 1.;
    int theme = (pager.ActualTheme() == X::ElementTheme::Light ? 1 : 0) |
                (int(std::lround(pipScale * 100)) << 1);
    if (theme == pagerTheme_)
      return;
    pagerTheme_ = theme;
    theme &= 1;
    // Dots in the text colour, inactive at 35%, 10 DIP apart. Position stays
    // native: centred between the tiles and the panel edge.
    winrt::Windows::UI::Color color = theme ? winrt::Windows::UI::Color{0xE4, 0, 0, 0}
                                            : winrt::Windows::UI::Color{0xFF, 0xF6, 0xF6, 0xF6};
    auto pip = [&](X::Style const &base, double opacity, double size) {
      X::Style style(winrt::xaml_typename<C::Button>());
      if (base)
        style.BasedOn(base);
      M::SolidColorBrush brush(color);
      brush.Opacity(opacity);
      style.Setters().Append(X::Setter(C::Control::ForegroundProperty(), brush));
      style.Setters().Append(
          X::Setter(X::FrameworkElement::HeightProperty(), winrt::box_value(10.)));
      style.Setters().Append(
          X::Setter(X::FrameworkElement::MinHeightProperty(), winrt::box_value(0.)));
      style.Setters().Append(X::Setter(C::Control::FontSizeProperty(), winrt::box_value(size)));
      return style;
    };
    // Both dots on one vertical axis: their pixel sizes must have the same
    // parity (at 100%, 4 and 5 px cannot be centred together; 4 and 6 can).
    double normalPx = std::max(2., std::round(4 * pipScale)), selectedPx = std::round(5 * pipScale);
    if (int(selectedPx - normalPx) % 2)
      selectedPx += 1;
    Set(pager, U::PipsPager::NormalPipStyleProperty(), pip(normalPip_, .35, normalPx / pipScale));
    Set(pager, U::PipsPager::SelectedPipStyleProperty(),
        pip(selectedPip_, 1., selectedPx / pipScale));
  }
  void TileShape(C::Grid const &l1) {
    if (shapingTiles_)
      return;
    if (!settings_.pillQuickTiles) {
      tileShapeJournal_.Restore();
      return;
    }
    shapingTiles_ = true;
    struct Reset {
      bool &flag;
      ~Reset() { flag = false; }
    } reset{shapingTiles_};
    auto toggles = Named(l1, L"TogglesGroup");
    if (!toggles)
      return;
    std::vector<C::GridViewItem> tiles;
    Find(toggles, [&](auto const &element) {
      if (auto tile = element.template try_as<C::GridViewItem>())
        tiles.push_back(tile);
      return false;
    });
    auto set = [&](X::DependencyObject const &object, X::DependencyProperty const &property,
                   X::CornerRadius const &radius) {
      if (winrt::unbox_value<X::CornerRadius>(object.GetValue(property)) == radius)
        return;
      tileShapeJournal_.Save(object, property);
      object.SetValue(property, winrt::box_value(radius));
    };
    for (auto const &tile : tiles) {
      struct Plate {
        C::Control control;
        winrt::Windows::Foundation::Rect bounds;
      };
      std::vector<Plate> plates;
      // These are the actual shell tile controls. A custom PaginatedToggleButton
      // need not expose ButtonBase; its template can also start with zero radii.
      Find(tile, [&](auto const &element) {
        auto type = Class(element);
        if (type != L"ControlCenter.PaginatedToggleButton" &&
            type != L"QuickActions.AccessibleToggleButton" &&
            element.Name() != L"ToggleButton" && element.Name() != L"SplitL2Button")
          return false;
        auto control = element.template try_as<C::Control>();
        if (!control || control.ActualHeight() < 16 || control.ActualWidth() < 16)
          return false;
        auto bounds = control.TransformToVisual(tile).TransformBounds(
            {0, 0, float(control.ActualWidth()), float(control.ActualHeight())});
        if (std::isfinite(bounds.X) && std::isfinite(bounds.Y) &&
            std::isfinite(bounds.Width) && std::isfinite(bounds.Height))
          plates.push_back({control, bounds});
        return false;
      });
      if (plates.empty())
        continue;
      float left = INFINITY, right = -INFINITY;
      for (auto const &plate : plates) {
        left = std::min(left, plate.bounds.X);
        right = std::max(right, plate.bounds.X + plate.bounds.Width);
      }
      for (auto const &plate : plates) {
        auto const &bounds = plate.bounds;
        double half = bounds.Height / 2.;
        bool outerLeft = std::abs(bounds.X - left) <= 1.,
             outerRight = std::abs(bounds.X + bounds.Width - right) <= 1.;
        X::CornerRadius radius{outerLeft ? half : 0., outerRight ? half : 0.,
                               outerRight ? half : 0., outerLeft ? half : 0.};
        set(plate.control, C::Control::CornerRadiusProperty(), radius);
        // The shell paints state backgrounds on ContentPresenter, including
        // templates which do not bind its radius to Control.CornerRadius.
        Find(plate.control, [&](auto const &element) {
          if (element == plate.control || element.ActualHeight() < bounds.Height - 2 ||
              element.ActualWidth() < bounds.Width - 2)
            return false;
          if (auto presenter = element.template try_as<C::ContentPresenter>())
            set(presenter, C::ContentPresenter::CornerRadiusProperty(), radius);
          else if (auto border = element.template try_as<C::Border>())
            set(border, C::Border::CornerRadiusProperty(), radius);
          else if (auto grid = element.template try_as<C::Grid>())
            set(grid, C::Grid::CornerRadiusProperty(), radius);
          return false;
        });
      }
    }
  }
  void TileRows(C::Grid const &l1) {
    if (!originalSetQuickRows || !quickRowsLayout)
      return;
    auto paginated = Find(Named(l1, L"TogglesGroup"), [](auto const &e) {
      return Class(e) == L"ControlCenter.PaginatedGridView";
    });
    if (!paginated || paginated == tiledView_.get())
      return;
    auto binding = quick_rows::BindGrid(paginated, quickRowsImage, *quickRowsLayout);
    if (!binding)
      return;
    auto self = binding->instance;
    int rows = binding->rows;
    auto grid = Named(paginated, L"RootGridView").try_as<C::GridView>();
    if (!grid)
      return;
    // Until this grid is tracked, native calls leave the row count untouched.
    if (!TrackQuickRows(self, rows, settings_.quickActionRows))
      return;
    try {
      journal_.undo.push_back([binding = std::move(*binding)] {
        RestoreQuickRows(binding.instance);
      });
    } catch (...) {
      RestoreQuickRows(self);
      throw;
    }
    tiledView_ = winrt::make_weak(paginated);
    if (auto pager = Named(view_, L"QuickActionsPager").try_as<U::PipsPager>();
        pager && rows != settings_.quickActionRows && pager.SelectedPageIndex() > 0)
      pager.SelectedPageIndex(0);
    // The mod's own write must bypass KeepQuickRows.
    originalSetQuickRows(self, settings_.quickActionRows);
    updateQuickExtent(self);
    Wh_Log(L"Quick Settings pagination set to %d rows, %u tiles", settings_.quickActionRows,
           grid.Items().Size());
  }
  // Keep the Windows mute command. The transparent native slider preserves
  // the row's layout while QuickVolume drives our slider and speaker icon.
  void VolumeIcon(C::Button const &l2) {
    auto row = Parent(l2).try_as<C::Panel>();
    if (!row)
      return;
    P::ToggleButton mute{nullptr};
    C::Slider slider{nullptr};
    for (auto const &child : row.Children()) {
      if (auto t = child.try_as<P::ToggleButton>())
        mute = t;
      if (auto v = child.try_as<C::Slider>(); v && v != quickSlider_)
        slider = v;
    }
    if (!mute || !slider || !First(mute, 5))
      return;
    if (settings_.altQuickVolume)
      try {
        quickIcon_ = std::make_unique<AnimatedVolume>();
      } catch (...) {
        Wh_Log(L"QuickVolumeIconError %08X", winrt::to_hresult());
      }
    auto hide = [this](X::UIElement const &e) {
      Set(e, X::UIElement::OpacityProperty(), winrt::box_value(0.));
      Set(e, X::UIElement::IsHitTestVisibleProperty(), winrt::box_value(false));
      Set(e, C::Control::IsTabStopProperty(), winrt::box_value(false));
      Set(e, X::Automation::AutomationProperties::AccessibilityViewProperty(),
          winrt::box_value(X::Automation::Peers::AccessibilityView::Raw));
    };
    auto insertAfter = [this, row](X::UIElement const &native, X::UIElement const &own) {
      uint32_t index = 0;
      row.Children().IndexOf(native, index);
      row.Children().InsertAt(index + 1, own);
      auto weakRow = winrt::make_weak(row);
      journal_.undo.push_back([weakRow, own] {
        if (auto r = weakRow.get()) {
          uint32_t i = 0;
          if (r.Children().IndexOf(own, i))
            r.Children().RemoveAt(i);
        }
      });
    };
    // Both glyphs share the Windows toggle and its original command.
    journal_.Save(mute, C::ContentControl::ContentProperty());
    quickMute_ = mute;
    quickGlyph_ = -2;
    if (quickIcon_)
      mute.Content(quickIcon_->Isolated());
    Keep(mute.Loaded(winrt::auto_revoke, [this](auto &&, auto &&) {
      try {
        if (!restoring_ && quickIcon_)
          RefreshVolume(true);
      } catch (...) {
        Wh_Log(L"Quick volume reload: %08X", winrt::to_hresult());
      }
    }));
    // Slider: as master_ on the Sound page; geometry and thin look follow in Sliders().
    C::Slider mine;
    if (auto style = Resource(view_, L"HeaderIconSliderStyle").try_as<X::Style>())
      mine.Style(style);
    mine.Name(L"NativeQuickVolume");
    mine.MinWidth(0);
    mine.MinHeight(0);
    mine.Height(32);
    mine.Minimum(0);
    mine.Maximum(100);
    mine.StepFrequency(1);
    mine.SmallChange(slider.SmallChange() > 0 ? slider.SmallChange() : 2);
    mine.LargeChange(10);
    mine.Margin(slider.Margin());
    mine.HorizontalAlignment(X::HorizontalAlignment::Stretch);
    mine.VerticalAlignment(X::VerticalAlignment::Center);
    C::Grid::SetColumn(mine, C::Grid::GetColumn(slider));
    C::Grid::SetRow(mine, C::Grid::GetRow(slider));
    C::Grid::SetColumnSpan(mine, C::Grid::GetColumnSpan(slider));
    {
      auto n = std::wstring(X::Automation::AutomationProperties::GetName(slider));
      X::Automation::AutomationProperties::SetName(
          mine, n.empty() ? sound::Text(L"Volume", L"Громкость", L"Volumen", L"Lautstärke", L"Volume", L"音量") : n.c_str());
    }
    mine.Value(slider.Value());
    hide(slider);
    insertAfter(slider, mine);
    quickSlider_ = mine;
    volume_ = mine;
    // Core Audio.
    quickVolume_ = std::make_unique<QuickVolume>();
    try {
      quickVolume_->Open(volumePulse_,
                         [this](float value, bool muted) { ApplyVolume(value, muted, true); },
                         [this] { RefreshVolume(); });
    } catch (...) {
    }
    RefreshVolume();
    Keep(mine.ValueChanged(winrt::auto_revoke,
                           [this](auto &&, P::RangeBaseValueChangedEventArgs const &args) {
                             if (quickSync_ || !quickVolume_)
                               return;
                             quickUserAt_ = GetTickCount64();
                             auto value = float(args.NewValue() / 100);
                             try {
                               quickVolume_->SetValue(value);
                             } catch (...) {
                               Wh_Log(L"QuickVolumeSetError %08X", winrt::to_hresult());
                             }
                             QuickGlyph(value, value <= 0);
                           }));
    revoke_.push_back([tip = UseNativeSliderToolTip(mine, journal_)] { tip->Stop(); });
    ListenVolumeWheel(
        mine, [this](auto &&, X::Input::PointerRoutedEventArgs const &args) {
          try {
            auto s = quickSlider_;
            if (!s || !s.IsEnabled())
              return;
            auto point = args.GetCurrentPoint(s);
            if (point.Properties().IsHorizontalMouseWheel())
              return;
            int delta = point.Properties().MouseWheelDelta();
            if (!delta)
              return;
            if (args.Handled()) {
              return;
            }
            args.Handled(true);
            s.Value(volumeWheel_.Next(s.Value(), s.Minimum(), s.Maximum(), delta,
                                      settings_.volumeWheelStep));
          } catch (...) {
            Wh_Log(L"QuickVolumeWheelError %08X", winrt::to_hresult());
          }
        }, revoke_);
    Keep(mute.Click(winrt::auto_revoke, [this](auto &&, auto &&) {
      quickUserAt_ = 0;
    }));
  }
  bool StyleSlider(C::Slider const &slider, SliderLook look) {
    if (!slider)
      return false;
    if (look.seen.count(winrt::get_abi(slider)))
      return true;
    // A control may exist before its template. Never invalidate layout in a
    // retry until the parts are available, or repeatedly resize a half-built rail.
    slider.ApplyTemplate();
    auto thumb = Named(slider, L"HorizontalThumb").try_as<P::Thumb>();
    if (!thumb || (!(thumb.Width() > 0) && !(thumb.ActualWidth() > 0)))
      return false;
    if (!look.Thin(slider, [](double half) { return X::Thickness{8 - half, 0, 8 - half, 0}; }))
      return false;
    look.Geometry(slider);
    alignPasses_ = 0;
    return true;
  }
  bool StyleBrightness() {
    if (nativeBright_)
      return StyleSlider(nativeBright_,
                         {nativeBrightnessJournal_, nativeBrightnessRevoke_, nativeBrightnessSeen_});
    return StyleSlider(bright_, Look());
  }
  void Sliders(X::FrameworkElement const &group) {
    if (!group)
      return;
    auto grid = Named(group, L"RootGridView").try_as<C::GridView>();
    if (!grid)
      return;
    if (First(grid, 2)) {
      // Top 2.4: the Settings plate 11.2 DIP below the divider, as the
      // Volume mixer heading on Sound. The bottom margin and the brightness row
      // height are corrected by AlignSteps for whole-pixel steps.
      Set(grid, X::FrameworkElement::MarginProperty(),
          winrt::box_value(X::Thickness{12, 2.4, 16, 11.4}));
      grid_ = grid;
      Set(grid, C::ListViewBase::HeaderTransitionsProperty(), M::Animation::TransitionCollection());
      // The grid starts at 12 DIP so the Settings plate (from 12) is not
      // clipped by it; header and native items move back by 4.
      header_ = C::StackPanel();
      header_.Margin({4, 0, 0, 0});
      header_.Children().Append(SettingsRow());
      if (settings_.brightnessEnabled)
        header_.Children().Append(BrightnessRow());
      Set(grid, C::ListViewBase::HeaderProperty(), header_);
    }
    // The header presenter left-aligns its content by default.
    if (header_ && header_.IsLoaded())
      for (auto p = Parent(header_); p && p != grid; p = Parent(p))
        if (auto presenter = p.try_as<C::ContentControl>()) {
          if (First(presenter, 3))
            Set(presenter, C::Control::HorizontalContentAlignmentProperty(),
                winrt::box_value(X::HorizontalAlignment::Stretch));
          break;
        }
    pendingVolume_ = !StyleVolumeRow(grid);
  }
  bool StyleVolumeRow(C::GridView const &grid) {
    // Changing ItemContainerStyle discards the shell's realized volume row
    // during a hot enable. Inset the actual containers and keep the template.
    auto count = grid.Items().Size();
    for (uint32_t i = 0; i < count; ++i) {
      auto item = grid.ContainerFromIndex(i).try_as<C::GridViewItem>();
      if (item && item != hiddenBrightnessRow_.get() && First(item, 10))
        Set(item, X::FrameworkElement::MarginProperty(), winrt::box_value(X::Thickness{4, -4, 0, -4}));
    }
    auto l2 = Named(grid, L"VolumeL2Button").try_as<C::Button>();
    if (!l2)
      return false;
    if (First(l2, 4)) {
      SmallButton(l2);
      quickMixerButton_ = l2;
      originalMixerIcon_ = l2.Content();
      journal_.Save(l2, C::ContentControl::ContentProperty());
      if (settings_.altQuickMixer)
        l2.Content(Icon(L"sliders-horizontal"));
      auto name = winrt::box_value(sound::Text(L"Sound", L"Звук", L"Sonido", L"Sound", L"Som", L"声音"));
      Set(l2, X::Automation::AutomationProperties::NameProperty(), name);
      Set(l2, C::ToolTipService::ToolTipProperty(), name);
      if (auto row = Parent(l2).try_as<C::Panel>())
        for (auto const &child : row.Children())
          if (auto toggle = child.try_as<P::ToggleButton>())
            SmallButton(toggle);
      // Hiding Quick Settings on the way to Sound (ExitWithSnapshot).
      if (auto original = l2.Command()) {
        auto weakView = winrt::make_weak(view_);
        Set(l2, P::ButtonBase::CommandProperty(),
            winrt::make<DelayedCommand>(original, [weakView, original](IInspectable const &p) {
              auto view = weakView.get();
              X::FrameworkElement l1{nullptr};
              if (view)
                l1 = Named(view, L"L1Grid");
              if (!l1) {
                original.Execute(p);
                return;
              }
              auto media = FindMedia(view);
              // The media widget above fades in parallel; see HoldMedia.
              bool fading = media && media.Visibility() == X::Visibility::Visible &&
                            media.ActualHeight() > 1 && media.Opacity() > 0 &&
                            winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled();
              if (fading) {
                FadeOutNow(media, 90);
                HoldMedia(media, 90, view);
              }
              revealAt = GetTickCount64();
              Leave(l1, l1, original, p, view);
            }));
      }
    }
    VolumeIcon(l2);
    // Track starts 12 DIP after the 32 DIP button, as on Sound: 40 DIP column + 8.
    auto row = Parent(l2).try_as<C::Panel>();
    if (!row)
      return false;
    bool ready = true;
    C::Slider visible{nullptr};
    for (auto const &child : row.Children())
      if (auto slider = child.try_as<C::Slider>()) {
        if (!visible || slider == quickSlider_)
          visible = slider;
        if (!StyleSlider(slider, Look()))
          ready = false;
      }
    volume_ = visible;
    return ready && visible;
  }
  void FinishSliderLayout() {
    // Unknown shell templates fall back to normal maintenance after startup.
    if ((!pendingVolume_ && !pendingBrightness_) || GetTickCount64() > openingLayoutUntil_)
      return;
    arranging_ = true;
    try {
      if (pendingBrightness_)
        pendingBrightness_ = !StyleBrightness();
      if (pendingVolume_ && grid_)
        pendingVolume_ = !StyleVolumeRow(grid_);
    } catch (...) {
      pendingBrightness_ = pendingVolume_ = false;
      Wh_Log(L"Quick slider layout: %08X", winrt::to_hresult());
    }
    arranging_ = false;
  }
  // The frame grows smoothly on the way to Sound without changing the shell's
  // timings, heights or animations: when ControlCenterRegion gets Sound's
  // height, its visual is clipped to the old height at the bottom and the
  // rounded clip opens upwards in 220 ms (composition, the VM curve). Only after
  // the Sound button was pressed (1.5 s), so VM expansion is unaffected. The
  // shrink back cannot be done this way: a clip cannot show more than the layout.
  static inline ULONGLONG revealAt = 0;
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry revealGeometry_{nullptr};
  unsigned revealGeneration_ = 0;
  winrt::Windows::UI::Composition::CompositionRectangleGeometry edgeGeometry_{nullptr};
  winrt::weak_ref<X::FrameworkElement> edgeOwner_, revealRegion_;
  void FrameReveal() {
    X::FrameworkElement region{nullptr};
    for (auto e = Parent(view_); e; e = Parent(e))
      if (e.Name() == L"ControlCenterRegion") {
        region = e;
        break;
      }
    if (!region || !First(region, 11))
      return;
    auto weak = winrt::make_weak(region);
    auto alive = std::make_shared<bool>(true);
    Keep(region.SizeChanged(winrt::auto_revoke, [this, weak,
                                                 alive](auto &&, X::SizeChangedEventArgs const &a) {
      try {
        auto r = weak.get();
        if (!r)
          return;
        double h0 = a.PreviousSize().Height, h1 = a.NewSize().Height;
        float w = a.NewSize().Width;
        namespace Comp = winrt::Windows::UI::Composition;
        using winrt::Windows::Foundation::Numerics::float2;
        auto v = X::Hosting::ElementCompositionPreview::GetElementVisual(r);
        auto c = v.Compositor();
        // The panel's ThemeShadow follows the layout bounds, not the clip. It stays,
        // and the parent of its owner gets a plain clip whose top edge follows the
        // frame's top edge (same curve), wide and deep enough for the shadow on the
        // sides and below, so only the shadow above the growing edge is cut.
        auto shadowParent = [&]() -> X::FrameworkElement {
          for (X::FrameworkElement e = r; e; e = Parent(e))
            if (e.Shadow())
              return Parent(e);
          return Parent(r);
        };
        auto regionTop = [&](X::FrameworkElement const &p) -> float {
          try {
            return float(r.TransformToVisual(p).TransformPoint({0, 0}).Y);
          } catch (...) {
            return 0.f;
          }
        };
        if (revealGeometry_) {
          // With VM collapsed the height changes twice (the shell's L2 minimum
          // first, then the mod's smaller height): any size change keeps the visible
          // bottom and retargets the reveal.
          revealGeometry_.StopAnimation(L"Offset");
          revealGeometry_.StopAnimation(L"Size");
          auto o = revealGeometry_.Offset();
          auto z = revealGeometry_.Size();
          float top = std::max(0.f, o.y + float(h1 - h0));
          revealGeometry_.Offset({0, top});
          revealGeometry_.Size({w, std::max(0.f, std::min(z.y, float(h1) - top))});
          if (edgeGeometry_)
            if (auto p = edgeOwner_.get()) {
              edgeGeometry_.StopAnimation(L"Offset");
              edgeGeometry_.Offset({-64.f, regionTop(p) + top});
            }
        } else {
          if (!revealAt || GetTickCount64() - revealAt > 1500 || h0 <= 0 || h1 - h0 < 1 ||
              !winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled())
            return;
          revealAt = 0;
          revealGeometry_ = c.CreateRoundedRectangleGeometry();
          float radius = 8;
          if (auto g = r.try_as<C::Grid>())
            if (g.CornerRadius().TopLeft > 0)
              radius = float(g.CornerRadius().TopLeft);
          revealGeometry_.CornerRadius({radius, radius});
          revealGeometry_.Offset({0, float(h1 - h0)});
          revealGeometry_.Size({w, float(h0)});
          v.Clip(c.CreateGeometricClip(revealGeometry_));
          if (auto p = shadowParent()) {
            auto pv = X::Hosting::ElementCompositionPreview::GetElementVisual(p);
            edgeGeometry_ = c.CreateRectangleGeometry();
            edgeGeometry_.Offset({-64.f, regionTop(p) + float(h1 - h0)});
            edgeGeometry_.Size({float(p.ActualWidth()) + 128.f, float(p.ActualHeight()) + 4000.f});
            pv.Clip(c.CreateGeometricClip(edgeGeometry_));
            edgeOwner_ = winrt::make_weak(p);
          }
        }
        auto ease = c.CreateCubicBezierEasingFunction(float2{.1f, .9f}, float2{.2f, 1.f});
        auto duration = std::chrono::milliseconds(220);
        auto offset = c.CreateVector2KeyFrameAnimation();
        offset.InsertKeyFrame(1, float2{0, 0}, ease);
        offset.Duration(duration);
        auto size = c.CreateVector2KeyFrameAnimation();
        size.InsertKeyFrame(1, float2{w, float(h1)}, ease);
        size.Duration(duration);
        revealGeometry_.StartAnimation(L"Offset", offset);
        revealGeometry_.StartAnimation(L"Size", size);
        if (edgeGeometry_)
          if (auto p = edgeOwner_.get()) {
            auto edge = c.CreateVector2KeyFrameAnimation();
            edge.InsertKeyFrame(1, float2{-64.f, regionTop(p)}, ease);
            edge.Duration(duration);
            edgeGeometry_.StartAnimation(L"Offset", edge);
          }
        auto geometry = revealGeometry_;
        auto generation = ++revealGeneration_;
        AfterDelay(int(duration.count()), [this, geometry, alive, generation] {
          if (!*alive || revealGeometry_ != geometry || revealGeneration_ != generation)
            return;
          EndReveal();
        }, view_);
      } catch (...) {
        Wh_Log(L"FrameRevealError %08X", winrt::to_hresult());
      }
    }));
    revealRegion_ = weak;
    revoke_.push_back([this, alive] {
      *alive = false;
      EndReveal();
    });
  }
  void EndReveal() {
    ++revealGeneration_;
    revealGeometry_ = nullptr;
    edgeGeometry_ = nullptr;
    if (auto r = revealRegion_.get())
      try {
        X::Hosting::ElementCompositionPreview::GetElementVisual(r).Clip(nullptr);
      } catch (...) {
      }
    if (auto p = edgeOwner_.get())
      try {
        X::Hosting::ElementCompositionPreview::GetElementVisual(p).Clip(nullptr);
      } catch (...) {
      }
    edgeOwner_ = nullptr;
  }
  // On a fresh ShellHost the L1 placeholder is laid out before either of the
  // two groups contains a GridView. Readiness is an edge, not a count of how
  // many layout notifications the empty placeholder happened to receive.
  bool TemplateArrived() {
    if (grid_ || GetTickCount64() > openingLayoutUntil_)
      return false;
    return !!Named(Named(view_, L"SlidersGroup"), L"RootGridView");
  }
  std::wstring QuickHeightKey() const {
    auto root = view_.XamlRoot();
    int scale = root ? int(std::lround(100 * root.RasterizationScale())) : 0;
    return L"nativeQuickHeight_" + std::to_wstring(settings_.quickActionRows) +
           (settings_.brightnessEnabled ? L"_B_" : L"_V_") + std::to_wstring(scale);
  }
  bool RowsReady() const {
    return header_ && header_.IsLoaded() && volume_ && volume_.IsLoaded() &&
           !pendingVolume_ && !pendingBrightness_ &&
           (!ddc_ || nativeBright_ || seenRevision_ || ddcBrightness_ >= 0);
  }
  void ReserveQuickHeight(C::Grid const &l1) {
    if (std::exchange(checkedOpeningHeight_, true) || grid_ ||
        l1.Visibility() != X::Visibility::Visible)
      return;
    // Let Windows choose the size on a first install, a display change or a
    // different tile configuration. Never include a media widget or L2 page.
    auto root = view_.XamlRoot();
    MONITORINFO info{sizeof(info)};
    if (!root || !GetMonitorInfoW(MonitorFromWindow(host_, MONITOR_DEFAULTTONEAREST), &info))
      return;
    double height = Wh_GetIntValue(QuickHeightKey().c_str(), 0) / 100.;
    double available = (info.rcWork.bottom - info.rcWork.top) / root.RasterizationScale() - 24;
    if (height <= l1.MinHeight() || height > std::min(available, l1.MaxHeight()))
      return;
    openingHeight_.Save(l1, X::FrameworkElement::MinHeightProperty());
    l1.MinHeight(height);
  }
  void RememberQuickHeight(C::Grid const &l1) {
    if (!visible_ || !openingHeight_.undo.empty() || alignPasses_ < 4 || !RowsReady())
      return;
    if (l1.Visibility() != X::Visibility::Visible ||
        std::abs(l1.ActualHeight() - view_.ActualHeight()) > 1)
      return;
    int height = int(std::lround(l1.ActualHeight() * 100));
    if (height > 0 && height != savedQuickHeight_) {
      savedQuickHeight_ = height;
      Wh_SetIntValue(QuickHeightKey().c_str(), height);
    }
  }
  void RetryLayout() {
    // Loading can precede realization. Retry on the next pre-render pass,
    // bounded so an unknown shell template cannot cause a layout loop.
    if (layoutRetries_ < 3) {
      ++layoutRetries_;
      dirty_ = true;
    }
  }
  void Ensure(bool opening) {
    if (restoring_ || !view_ || std::exchange(arranging_, true))
      return;
    // Updating the native page extent can synchronously raise LayoutUpdated.
    // Let this pass finish attaching both slider rows before measuring them.
    struct Reset {
      bool &flag;
      ~Reset() { flag = false; }
    } reset{arranging_};
    bool dirty = std::exchange(dirty_, false);
    lastEnsure_ = GetTickCount64();
    if (opening || !openingLayoutUntil_)
      openingLayoutUntil_ = lastEnsure_ + 1000;
    try {
      auto l1 = Named(view_, L"L1Grid").try_as<C::Grid>();
      if (!l1) {
        RetryLayout();
        return;
      }
      HideMediaWidget(opening);
      if (!dirty && header_ && l1.Visibility() != X::Visibility::Visible) {
        Footer(l1);
        return;
      }
      RefreshVolume(opening);
      // Reopening an intact view does not require traversing every tile,
      // creating geometry or reapplying styles. The normal maintenance pass
      // still handles recycled controls and changes while the panel is open.
      if (opening && !dirty && grid_ && grid_.IsLoaded() && header_ && header_.IsLoaded() &&
          grid_.Header() == header_ && quickMixerButton_ && quickMixerButton_.IsLoaded() &&
          fittedGlyphSize_ == FittedGlyphSize(view_)) {
        if (auto group = Named(l1, L"SlidersGroup"))
          PlaceDisplayActions(group, true);
        return;
      }
      // Back from Sound: L1Grid visible again; the transparency set for the
      // hiding picture (ExitWithSnapshot) and the mute glyph state are refreshed.
      if (First(l1, 9)) {
        auto weak = winrt::make_weak(l1);
        auto token = l1.RegisterPropertyChangedCallback(
            X::UIElement::VisibilityProperty(), [this, weak](auto &&, auto &&) {
              try {
                auto g = weak.get();
                if (!g || g.Visibility() != X::Visibility::Visible)
                  return;
                // The native entrance animation measures immediately. Settle
                // footer visibility before revealing QS, not on the 200-ms tick.
                Footer(g);
                RefreshVolume(true);
                if (g.Opacity() == 0)
                  g.Opacity(1);
                if (auto media = FindMedia(view_)) {
                  if (media.Opacity() == 0)
                    media.Opacity(1);
                  ShowAgain(media);
                }
                for (auto const &child : g.Children())
                  if (child.Opacity() == 0)
                    child.Opacity(1);
                ShowAgain(g);
              } catch (...) {
              }
            });
        revoke_.push_back([weak, token] {
          if (auto g = weak.get())
            try {
              g.UnregisterPropertyChangedCallback(X::UIElement::VisibilityProperty(), token);
            } catch (...) {
            }
        });
      }
      auto group = Named(l1, L"SlidersGroup");
      DarkBlock(l1, group);
      TileRows(l1);
      TileShape(l1);
      Pager();
      Sliders(group);
      ReserveQuickHeight(l1);
      if (group)
        PlaceDisplayActions(group, opening);
      FitShortcutGlyphs();
      Footer(l1);
      FrameReveal();
      RememberQuickHeight(l1);
      if (grid_ && (!header_ || !header_.IsLoaded() ||
                    (originalSetQuickRows && quickRowsLayout && !tiledView_.get())))
        RetryLayout();
      else if (!dirty_)
        layoutRetries_ = 0;
    } catch (...) {
      Wh_Log(L"Quick Settings layout: %08X", winrt::to_hresult());
    }
  }

public:
  QuickPage(X::FrameworkElement const &view, HWND host, std::shared_ptr<VolumePulse> pulse)
      : view_(view), host_(host), volumePulse_(std::move(pulse)), settings_(SettingsSnapshot()) {
    BeginExitWork(view_);
    if (settings_.brightnessEnabled) {
      try {
        ddc_ = std::make_unique<Ddc>();
        SetVolumePulse(volumePulse_);
        // Start monitor I/O alongside construction of the tiles and sliders.
        // A realized native brightness control takes precedence.
        auto row = NativeBrightnessRow(Named(view_, L"SlidersGroup"));
        if (!NativeBrightnessUsable(row, NativeBrightnessSlider(row)) && host_) {
          requestedMonitor_ = MonitorFromWindow(host_, MONITOR_DEFAULTTONEAREST);
          lastRead_ = GetTickCount64();
          ddc_->Read(requestedMonitor_);
        }
      } catch (...) {
        Wh_Log(L"QuickDdcError %08X", winrt::to_hresult());
      }
    }
    // Before the first frame of every opening: new templates appear while the
    // panel is laid out (Track marks the page dirty); LayoutUpdated precedes render.
    // Not applied here: the constructor runs inside the tree-change callback.
    // Opening: re-read the monitor brightness once the panel becomes visible.
    // New templates are not announced without tree reports: Ensure also runs
    // every 250 ms of layout activity (opening, paging, page changes).
    Keep(view_.LayoutUpdated(winrt::auto_revoke, [this](auto &&, auto &&) {
      if (restoring_ || arranging_ || placingBrightness_)
        return;
      bool shown = PanelVisible();
      bool opening = shown && !visible_;
      visible_ = shown;
      try {
        if (dirty_ || opening || GetTickCount64() - lastEnsure_ > 250 ||
            fittedGlyphSize_ != FittedGlyphSize(view_) || TemplateArrived())
          Ensure(opening);
        else if (shown)
          // Finish only the missing row on its first layout, before composition.
          FinishSliderLayout();
        if (openingHeight_.undo.empty()) {
          AlignSteps();
        } else if (RowsReady() || GetTickCount64() >= openingLayoutUntil_) {
          openingHeight_.Restore();
          alignPasses_ = 0;
        }
      } catch (...) {
      }
      if (opening) {
        try {
          PollNight();
        } catch (...) {
        }
      }
    }));
  }
  X::FrameworkElement View() const { return view_; }
  void Hidden() {
    visible_ = false;
    openingHeight_.Restore();
  }
  void SetVolumePulse(std::shared_ptr<VolumePulse> pulse) {
    volumePulse_ = std::move(pulse);
    if (volumePulse_)
      host_ = volumePulse_->window;
    if (ddc_)
      ddc_->SetNotify([pulse = volumePulse_] {
        if (pulse)
          pulse->Post();
      });
    if (quickVolume_)
      quickVolume_->SetPulse(volumePulse_);
  }
  void ProcessVolumeNotifications() {
    if (quickVolume_)
      quickVolume_->ProcessPending();
    if (!restoring_ && ddc_ && brightRow_ && ddc_->Latest().revision != seenRevision_)
      if (auto group = Named(view_, L"SlidersGroup"))
        PlaceDisplayActions(group, false);
  }
  void Dirty() { dirty_ = true; }
  bool ApplySettings(ModSettings const &next) {
    if (settings_.brightnessEnabled != next.brightnessEnabled ||
        settings_.quickActionRows != next.quickActionRows ||
        settings_.quickShortcuts != next.quickShortcuts)
      return false;
    auto previous = std::exchange(settings_, next);
    if (previous.hideMediaWidget != next.hideMediaWidget) {
      if (next.hideMediaWidget)
        HideMediaWidget(true);
      else
        mediaWidget_.Restore();
    }
    if (previous.pillQuickTiles != next.pillQuickTiles) {
      if (!next.pillQuickTiles)
        tileShapeJournal_.Restore();
      dirty_ = true;
      if (auto l1 = Named(view_, L"L1Grid").try_as<C::Grid>())
        TileShape(l1);
    }
    if (quickMixerButton_ && previous.altQuickMixer != next.altQuickMixer)
      quickMixerButton_.Content(next.altQuickMixer ? IInspectable(Icon(L"sliders-horizontal"))
                                                 : originalMixerIcon_);
    if (quickMute_ && previous.altQuickVolume != next.altQuickVolume) {
      quickIcon_.reset();
      quickGlyph_ = -2;
      if (next.altQuickVolume)
        try {
          quickIcon_ = std::make_unique<AnimatedVolume>();
          quickMute_.Content(quickIcon_->Isolated());
        } catch (...) {
          quickIcon_.reset();
          Wh_Log(L"QuickVolumeIconError %08X", winrt::to_hresult());
        }
      RefreshVolume();
    }
    return true;
  }
  void Refresh() {
    ProcessVolumeNotifications();
    bool opening = !visible_;
    visible_ = PanelVisible();
    if (dirty_ || visible_)
      Ensure(opening && visible_);
    try {
      if (!openingHeight_.undo.empty() && GetTickCount64() >= openingLayoutUntil_)
        openingHeight_.Restore();
      ContinueNightSearch();
      PollNight();
    } catch (...) {
    }
  }
  void Restore() {
    if (restoring_)
      return;
    restoring_ = true;
    CancelExitWork(view_);
    try {
      FinishNightSearch();
    } catch (...) {
      Wh_Log(L"QuickNightPagerRestoreError %08X", winrt::to_hresult());
    }
    quickVolume_.reset();
    quickSlider_ = nullptr;
    quickMute_ = nullptr;
    quickIcon_ = nullptr;
    ddc_.reset();
    for (auto &r : revoke_)
      try {
        r();
      } catch (...) {
      }
    revoke_.clear();
    WatchNativeBrightnessTip(nullptr);
    RestoreNativeBrightness();
    RestoreBatteryFooter();
    openingHeight_.Restore();
    mediaWidget_.Restore();
    footerVisibilityJournal_.Restore();
    tileShapeJournal_.Restore();
    unavailableBrightness_.Restore();
    journal_.Restore();
    view_ = nullptr;
  }
  ~QuickPage() { Restore(); }
};
} // namespace native



namespace native::tray {
// Stable IDs for Windhawk storage, independent of display names and locale.
// Keep the battery's position even on a taskbar where it is currently absent.
enum class TrayPart { None, Bluetooth, Network, Sound, Battery, Quick, Combined, Notifications, Overflow, Outside };
enum class PanelPage { Closed, Quick, Bluetooth, Network, Sound, Other };
enum class PanelAction { Open, Dismiss, SwitchToQuick, WaitForQuickHide };

// Several taskbars can share an Explorer UI thread. Only a pointer tap may
// disambiguate by position when the XAML root isn't available.
template <class Windows, class Local, class MatchesRoot, class UnderPointer>
auto TaskbarForIcon(Windows const &windows, Local local, MatchesRoot matches, UnderPointer hovered) {
  typename Windows::value_type only{}, underPointer{};
  bool multiple = false;
  for (auto window : windows) {
    if (!local(window))
      continue;
    if (matches(window))
      return window;
    if (hovered(window))
      underPointer = window;
    if (only)
      multiple = true;
    only = window;
  }
  return multiple ? underPointer : only;
}

inline PanelPage DevicePage(std::wstring_view innerType, std::wstring_view title) {
  // The same wrapper also hosts Cast and Project. Prefer its non-localized
  // template value, with the old title check for shells without metadata.
  if (!innerType.empty())
    return innerType == L"Bluetooth" ? PanelPage::Bluetooth : PanelPage::Other;
  return title == L"Bluetooth" || title == L"蓝牙" || title == L"藍牙"
             ? PanelPage::Bluetooth : PanelPage::Other;
}

// The shell opens Quick Settings asynchronously after dismissing an L2.
// A newer tray press can land in the gap between the two windows.
struct QuickReopen {
  uint64_t deadline = 0;
  bool superseded = false;

  bool Active(uint64_t now) const { return deadline && now < deadline; }
  void Start(uint64_t now) { deadline = now + 450; superseded = false; }
  bool Supersede(uint64_t now) { return superseded = Active(now); }
  bool Arrived(PanelPage page, uint64_t now) {
    if (page == PanelPage::Closed)
      return false;
    bool dismiss = page == PanelPage::Quick && superseded && Active(now);
    *this = {};
    return dismiss;
  }
};

// Resolve a pixel against the same rounded edges used by the taskbar island.
// Adjacent buttons share an edge even at fractional display scales.
inline bool InTrayButton(double x, double y, double left, double top,
                         double width, double height, double scale) {
  return scale > 0 && x >= std::round(left * scale) && x < std::round((left + width) * scale) &&
         y >= std::round(top * scale) && y < std::round((top + height) * scale);
}

// Coordinates relative to the owning taskbar. Publish one value, never a
// pointer or a partially updated rectangle across processes.
inline uint64_t SoundBounds(long left, long top, long right, long bottom) {
  if (left < 0 || top < 0 || right <= left || bottom <= top || right > 65535 || bottom > 65535)
    return 0;
  return uint64_t(left) | (uint64_t(top) << 16) | (uint64_t(right) << 32) | (uint64_t(bottom) << 48);
}
inline bool InSoundBounds(uint64_t bounds, long x, long y) {
  return x >= long(bounds & 0xffff) && x < long((bounds >> 32) & 0xffff) &&
         y >= long((bounds >> 16) & 0xffff) && y < long(bounds >> 48);
}

inline TrayPart ActiveButton(PanelPage page) {
  switch (page) {
  case PanelPage::Bluetooth: return TrayPart::Bluetooth;
  case PanelPage::Network: return TrayPart::Network;
  case PanelPage::Sound: return TrayPart::Sound;
  case PanelPage::Other:
  case PanelPage::Quick: return TrayPart::Quick;
  default: return TrayPart::None;
  }
}

inline PanelAction ActionFor(TrayPart part, PanelPage page, bool reopening = false) {
  if (reopening && part == TrayPart::Quick && page == PanelPage::Quick)
    return PanelAction::WaitForQuickHide;
  if (part == TrayPart::Quick && page != PanelPage::Closed && page != PanelPage::Quick)
    return PanelAction::SwitchToQuick;
  if (part != TrayPart::None && part == ActiveButton(page))
    return PanelAction::Dismiss;
  return PanelAction::Open;
}

// ShellHost can report the root or the outgoing page while opening a
// subpage. Filter only the checked visual, never the page used for taps.
struct TraySelection {
  TrayPart requested = TrayPart::None;
  uint64_t until = 0;

  // Return whether the outgoing checked visual should start fading now.
  // A repeat press keeps its current hover and dismissal behavior.
  bool Request(TrayPart part, uint64_t now, TrayPart checked = TrayPart::None) {
    requested = part == TrayPart::Battery ? TrayPart::None : part;
    until = now + 1200;
    return checked != TrayPart::None && part != checked;
  }
  bool Defer(PanelPage page, uint64_t now, bool hidden = true) {
    // A missing page during navigation isn't a dismissal. Keep ignoring
    // late pages until the Control Center window itself is hidden.
    if (requested == TrayPart::Outside && page == PanelPage::Closed) {
      if (!hidden && now < until)
        return true;
      requested = TrayPart::None;
    }
    if (requested == TrayPart::None || page == PanelPage::Closed)
      return false;
    if (now < until && ActiveButton(page) != requested)
      return true;
    requested = TrayPart::None;
    return false;
  }
};

// Closing an L2 flyout can briefly expose Quick Settings. Only the page
// selected when the press began can turn that press into a dismissal.
struct TrayPress {
  PanelPage dismiss = PanelPage::Closed;
  bool dismissed = false;
  bool directSound = false;
  bool reopening = false;

  void Begin(TrayPart button, PanelPage page, bool soundShortcut = false,
             PanelPage closing = PanelPage::Closed) {
    // The flyout can remain visible throughout the next pointer-down.
    // A close already in progress cannot consume another activation.
    bool repeat = ActionFor(button, page) == PanelAction::Dismiss;
    reopening = repeat && page == closing;
    dismiss = repeat && !reopening ? page : PanelPage::Closed;
    dismissed = false;
    directSound = button == TrayPart::Sound && soundShortcut;
  }
  bool ReleaseSound(bool drop, bool dragged, bool sameButton) const {
    return directSound && drop && !dragged && sameButton;
  }
  void Changed(PanelPage page) {
    if (dismiss != PanelPage::Closed && page != dismiss)
      dismissed = true;
  }
};

// A direct launch publishes the root before the mixer is ready. Track only
// a shortcut we actually sent. Never infer an opening from a hover or timer.
struct SoundLaunch {
  uint64_t openingUntil = 0, reopenUntil = 0;
  void Sent(uint64_t now) { openingUntil = now + 1200; }
  PanelPage Press(PanelPage page, uint64_t now) {
    bool opening = page == PanelPage::Quick && now < openingUntil;
    *this = {};
    return opening ? PanelPage::Sound : page;
  }
  void AfterHide(uint64_t now) { reopenUntil = now + 450; }
  bool Changed(PanelPage page, bool hidden, uint64_t now) {
    if (page == PanelPage::Sound || hidden)
      openingUntil = 0;
    bool reopen = hidden && page == PanelPage::Closed && now < reopenUntil;
    if (hidden || (page != PanelPage::Closed && page != PanelPage::Sound && page != PanelPage::Quick))
      reopenUntil = 0;
    return reopen;
  }
};

using ButtonOrder = std::array<TrayPart, 5>;
inline constexpr ButtonOrder defaultOrder{TrayPart::Sound, TrayPart::Bluetooth, TrayPart::Network,
                                         TrayPart::Battery, TrayPart::Quick};

inline int EncodeOrder(ButtonOrder const &order) {
  int value = 0;
  for (auto part : order)
    value = value * 10 + static_cast<int>(part);
  return value;
}
inline ButtonOrder DecodeOrder(int value) {
  ButtonOrder order{};
  for (auto it = order.rbegin(); it != order.rend(); ++it) {
    auto part = static_cast<TrayPart>(value % 10);
    if (part < TrayPart::Bluetooth || part > TrayPart::Quick ||
        std::find(order.begin(), order.end(), part) != order.end())
      return defaultOrder;
    *it = part;
    value /= 10;
  }
  return value == 0 ? order : defaultOrder;
}
inline ButtonOrder MoveButton(ButtonOrder order, TrayPart source, TrayPart target) {
  auto a = std::find(order.begin(), order.end(), source);
  auto b = std::find(order.begin(), order.end(), target);
  if (a != order.end() && b != order.end()) {
    if (a < b)
      std::rotate(a, a + 1, b + 1);
    else if (a > b)
      std::rotate(b, a, a + 1);
  }
  return order;
}

// Work in DIPs rather than fixed slots: the battery can include a percentage.
struct ButtonSlide {
  double position = 0, from = 0, target = 0, since = 0, duration = 0;

  void Reset(double at) { position = from = target = at; }
  bool Move(double now, double next, double ms) {
    if (ms <= 0) {
      Reset(next);
      return false;
    }
    if (position != target) {
      double t = std::clamp(1. - (now - since) / duration, 0., 1.);
      position = target + (from - target) * t * t * t;
    }
    if (target != next || duration != ms) {
      from = position;
      since = now;
      duration = ms;
      target = next;
    }
    return position != target;
  }
};

struct ButtonDrag {
  int source = -1, target = -1;
  double start = 0, offset = 0;
  bool active = false;
  void Move(double axis, int slot) {
    offset = axis - start;
    if (std::abs(offset) >= 4.)
      active = true;
    if (active)
      target = slot;
  }
  double Preview(int index, double origin, double width, double extent) const {
    if (!active)
      return origin;
    if (index == source)
      return std::clamp(origin + offset, 0., (std::max)(0., extent - width));
    if (index > source && index <= target)
      return origin - width;
    if (index < source && index >= target)
      return origin + width;
    return origin;
  }
};
} // namespace native::tray

// Public visual-tree discovery from ControlCenter.dll COM-interface hooks.
// No XAML Diagnostics connection, TAP, or diagnostic instance handles.
namespace native {
inline HWND ThreadWindow(DWORD id) {
  std::vector<HWND> found;
  EnumThreadWindows(
      id,
      [](HWND w, LPARAM p) -> BOOL {
        WCHAR name[96]{};
        GetClassNameW(w, name, 96);
        if (!_wcsicmp(name, L"ControlCenterWindow") ||
            !_wcsicmp(name, L"Windows.UI.Core.CoreWindow"))
          reinterpret_cast<std::vector<HWND> *>(p)->push_back(w);
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&found));
  for (auto handle : found) {
    WCHAR name[96]{};
    GetClassNameW(handle, name, ARRAYSIZE(name));
    if (!_wcsicmp(name, L"ControlCenterWindow"))
      return handle;
  }
  return found.empty() ? nullptr : found.front();
}
inline UINT dispatchMessage = RegisterWindowMessageW(L"Windhawk.SoundNative.Dispatch.2");
struct Job {
  std::function<void()> action;
  bool succeeded = false;
};
inline std::mutex jobsMutex;
inline std::map<UINT_PTR, Job *> jobs;
inline std::atomic<UINT_PTR> nextJob = 0;
inline LRESULT CALLBACK DispatchHook(int code, WPARAM w, LPARAM l) {
  if (code >= 0) {
    auto msg = reinterpret_cast<CWPSTRUCT *>(l);
    if (msg->message == dispatchMessage) {
      Job *job = nullptr;
      {
        std::lock_guard lock(jobsMutex);
        auto i = jobs.find(msg->wParam);
        if (i != jobs.end())
          job = i->second;
      }
      if (job)
        try {
          job->action();
          job->succeeded = true;
        } catch (...) {
          Wh_Log(L"UI dispatch: %08X", winrt::to_hresult());
        }
    }
  }
  return CallNextHookEx(nullptr, code, w, l);
}
inline bool Dispatch(HWND window, std::function<void()> action) {
  auto thread = GetWindowThreadProcessId(window, nullptr);
  if (!thread)
    return false;
  if (thread == GetCurrentThreadId()) {
    try {
      action();
      return true;
    } catch (...) {
      Wh_Log(L"UI dispatch: %08X", winrt::to_hresult());
      return false;
    }
  }
  auto hook = SetWindowsHookExW(WH_CALLWNDPROC, DispatchHook, module, thread);
  if (!hook)
    return false;
  Job job{std::move(action)};
  auto cookie = ++nextJob;
  {
    std::lock_guard lock(jobsMutex);
    jobs[cookie] = &job;
  }
  SendMessageW(window, dispatchMessage, cookie, 0);
  {
    std::lock_guard lock(jobsMutex);
    jobs.erase(cookie);
  }
  UnhookWindowsHookEx(hook);
  return job.succeeded;
}

struct Runtime;
using CenterDeactivated = void(WINAPI *)(void *);
using CenterInstance = void *(WINAPI *)();
inline CenterDeactivated originalCenterDeactivated = nullptr;
inline CenterInstance centerInstance = nullptr;
inline void CALLBACK PanelVisibilityChanged(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);
inline std::mutex runtimesMutex;
inline std::map<DWORD, Runtime *> runtimes;
struct Runtime {
  HWND window = nullptr, pulseWindow = nullptr;
  UINT_PTR soundDismissTimer = 0;
  bool soundReleaseSeen = false;
  bool deactivating = false;
  winrt::Windows::UI::Composition::Visual soundExit{nullptr};
  winrt::Windows::Foundation::Numerics::float3 soundExitOffset{};
  void EndSoundExit() noexcept {
    if (auto visual = std::exchange(soundExit, nullptr)) {
      try {
        visual.StopAnimation(L"Offset");
        visual.Offset(soundExitOffset);
      } catch (...) {
      }
    }
  }
  // Start the outgoing motion on press, without dismissing the shared HWND.
  // Composition keeps moving while the UI thread prepares the Sound page.
  void BeginSoundExit() noexcept {
    try {
      if (soundExit || quickPages.size() != 1 ||
          !winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled())
        return;
      auto view = quickPages.front()->View();
      if (!view || !view.IsLoaded())
        return;
      auto region = Parent(view);
      while (region && region.Name() != L"ControlCenterRegion")
        region = Parent(region);
      if (!region || region.ActualHeight() < 1)
        return;
      using winrt::Windows::Foundation::Numerics::float2;
      auto visual = X::Hosting::ElementCompositionPreview::GetElementVisual(region);
      auto compositor = visual.Compositor();
      auto motion = compositor.CreateVector3KeyFrameAnimation();
      auto target = soundExitOffset = visual.Offset();
      target.y += float(region.ActualHeight()) + 20;
      motion.InsertKeyFrame(1, target, compositor.CreateCubicBezierEasingFunction(
                                             float2{.55f, 0}, float2{1, 1}));
      motion.Duration(std::chrono::milliseconds(135));
      visual.StartAnimation(L"Offset", motion);
      soundExit = visual;
    } catch (...) {
      EndSoundExit();
    }
  }
  void CancelSoundDismiss() {
    if (soundDismissTimer && pulseWindow)
      KillTimer(pulseWindow, soundDismissTimer);
    soundDismissTimer = 0;
    soundReleaseSeen = false;
  }
  static bool PrimaryDown() {
    return (GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) & 0x8000) != 0;
  }
  bool OverSoundButton() const {
    POINT p{};
    if (!GetCursorPos(&p))
      return false;
    HWND bar = GetAncestor(WindowFromPoint(p), GA_ROOT);
    if (!bar)
      return false;
    auto bounds = reinterpret_cast<UINT_PTR>(GetPropW(bar, traySoundBounds));
    return bounds && MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) == presentedMonitor &&
           ScreenToClient(bar, &p) && tray::InSoundBounds(bounds, p.x, p.y);
  }
  bool KeepForSound() {
    if (!appliedSettings.separateTrayButtons || !appliedSettings.quickSoundAccess ||
        !window || window != pulseWindow || window != presentedPanel ||
        presentedPage == tray::PanelPage::Sound || !centerInstance ||
        !PrimaryDown() || !OverSoundButton())
      return false;
    // During a direct Sound launch the L2 content can already be attached
    // while the last published page is still the root. Do not retain that
    // window or animate it out a second time on a rapid repeat press.
    if (presentedPage == tray::PanelPage::Quick) {
      try {
        auto frame = l2frame.get().try_as<C::ContentControl>();
        if (frame && frame.Visibility() == X::Visibility::Visible && !pages.empty() &&
            frame.Content() == pages.back()->Page())
          return false;
      } catch (...) {
        return false;
      }
    }
    // The tap sends Win+Ctrl+V immediately. The timer only recovers a drag,
    // cancelled gesture or failed shortcut. Activation cancels it on success.
    if (!soundDismissTimer) {
      soundDismissTimer = SetTimer(window, reinterpret_cast<UINT_PTR>(&soundDismissTimer), 80, nullptr);
      if (soundDismissTimer)
        BeginSoundExit();
    }
    return soundDismissTimer != 0;
  }
  HWND presentedSound = nullptr, presentedPanel = nullptr;
  HMONITOR presentedMonitor = nullptr;
  tray::PanelPage presentedPage = tray::PanelPage::Closed;
  winrt::weak_ref<X::FrameworkElement> identifiedPage;
  tray::PanelPage identifiedKind = tray::PanelPage::Other;
  winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
  HWINEVENTHOOK showHook = nullptr, uncloakHook = nullptr, hideHook = nullptr, cloakHook = nullptr;
  X::DispatcherTimer timer{nullptr}, discoveryTimer{nullptr};
  winrt::event_token tick{}, discoveryTick{};
  std::vector<winrt::weak_ref<X::FrameworkElement>> discoveryCandidates;
  std::vector<X::FrameworkElement::Loading_revoker> loadingCandidates;
  unsigned discoveryAttempts = 0;
  bool busy = false, discovering = false;
  winrt::weak_ref<X::FrameworkElement> l2frame;
  int64_t frameToken = 0, frameVisibilityToken = 0;
  sound::Snapshot lastAudio;
  std::vector<std::unique_ptr<SoundPage>> pages;
  std::vector<std::unique_ptr<QuickPage>> quickPages;
  struct PageWatch {
    winrt::weak_ref<X::FrameworkElement> page;
    winrt::event_token loading{}, loaded{}, layout{};
    std::unique_ptr<Journal> firstFrame;
    std::unique_ptr<Journal> deferredMixer;
    ULONGLONG hiddenAt = 0;
    ULONGLONG deferredAt = 0;
  };
  std::vector<PageWatch> pageWatches;
  struct ViewWatch {
    winrt::weak_ref<X::FrameworkElement> view;
    winrt::event_token loaded{}, layout{};
  };
  std::vector<ViewWatch> viewWatches;
  std::shared_ptr<VolumePulse> volumePulse;
  ModSettings appliedSettings = SettingsSnapshot();
  bool volumeDuringRefresh = false;
  bool Hidden() const { return !WindowShown(window); }
  void ClearSoundPresentation() {
    if (presentedSound)
      RemovePropW(presentedSound, soundPageProperty);
    presentedSound = nullptr;
  }
  // Notify only on a real visibility, page or monitor change. Explorer reads
  // the latest state from the window even if several events arrived together.
  void PublishPanel(HWND next, HMONITOR monitor, tray::PanelPage page, bool hidden = false) {
    if (next == presentedPanel && monitor == presentedMonitor && page == presentedPage)
      return;
    auto old = presentedPanel;
    auto oldMonitor = presentedMonitor;
    if (next && !SetPropW(next, trayPageProperty, reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(page))))
      return;
    if (old && old != next)
      RemovePropW(old, trayPageProperty);
    presentedPanel = next;
    presentedMonitor = monitor;
    presentedPage = page;
    if (!next)
      identifiedPage = nullptr;
    if (!trayPageMessage)
      return;
    for (auto type : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
      for (HWND bar = nullptr; (bar = FindWindowExW(nullptr, bar, type, nullptr));) {
        auto target = MonitorFromWindow(bar, MONITOR_DEFAULTTONULL);
        if (target && (target == monitor || target == oldMonitor))
          PostMessageW(bar, trayPageMessage, reinterpret_cast<WPARAM>(next ? next : old), hidden);
      }
  }
  void ClearPresentation(bool hidden = false) {
    deactivating = false;
    EndSoundExit();
    CancelSoundDismiss();
    ClearSoundPresentation();
    PublishPanel(nullptr, nullptr, tray::PanelPage::Closed, hidden);
  }
  X::FrameworkElement VisibleSubpage() const {
    auto frame = l2frame.get().try_as<C::ContentControl>();
    auto page = frame ? frame.Content().try_as<X::FrameworkElement>() : nullptr;
    if (!page || !page.IsLoaded() || !page.XamlRoot())
      return nullptr;
    for (auto element = page; element; element = Parent(element))
      if (element.Visibility() != X::Visibility::Visible ||
          (element != page && element.Opacity() <= 0))
        return nullptr;
    return page;
  }
  tray::PanelPage IdentifyPage(X::FrameworkElement const &page, bool sound) {
    using Page = tray::PanelPage;
    if (!page)
      return Page::Quick;
    if (sound)
      return Page::Sound;
    if (identifiedPage.get() == page)
      return identifiedKind;
    // The title and list live inside the page template, outside its namescope.
    // Avoid walking the device list on each layout update.
    auto title = Named(page, L"PageTitle").try_as<C::TextBlock>();
    auto label = title ? title.Text() : winrt::hstring{};
    auto kind = Page::Other;
    if (label == L"Wi-Fi" || label == L"WLAN") {
      kind = Page::Network;
    } else {
      auto control = Find(page, [](auto const &e) {
        return e.Name() == L"WiFiNetworkListGrid" ||
               winrt::get_class_name(e) == L"ControlCenter.DevicesFlowWrapper";
      });
      if (control && control.Name() == L"WiFiNetworkListGrid")
        kind = Page::Network;
      else
        kind = tray::DevicePage(String(ModelValue(control, L"InnerControlType")), label);
    }
    if (kind != Page::Other || (!label.empty() && page.ActualWidth() > 0)) {
      identifiedPage = winrt::make_weak(page);
      identifiedKind = kind;
    }
    return kind;
  }
  void ReportPresentation(DWORD shownAt = 0) {
    auto page = VisibleSubpage();
    bool sound = page && Class(page).find(L"ControlCenter.FullScreenPage") != std::wstring::npos &&
                 (page.FindName(L"OutputGroupTitle") || Named(page, L"OutputGroupTitle"));
    bool split = appliedSettings.separateTrayButtons;
    auto monitor = (sound || split) && window ? MonitorFromWindow(window, MONITOR_DEFAULTTONULL) : nullptr;
    bool shown = monitor && !Hidden();
    if (split && shown)
      PublishPanel(window, monitor, IdentifyPage(page, sound));
    else if (presentedPanel)
      PublishPanel(nullptr, nullptr, tray::PanelPage::Closed, split && Hidden());
    if (presentedSound && (!sound || !shown || presentedSound != window))
      ClearSoundPresentation();
    if (!sound)
      return;
    if (shown && (GetPropW(window, soundPageProperty) == monitor ||
                  SetPropW(window, soundPageProperty, monitor)))
      presentedSound = window;
    if (!monitor || (!shown && !shownAt))
      return;
    // WinEvent callbacks can be queued behind a close. A show event for the
    // current Sound page is still evidence that the request activated it.
    for (auto type : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
      for (HWND taskbar = nullptr; (taskbar = FindWindowExW(nullptr, taskbar, type, nullptr));)
        if (auto token = reinterpret_cast<UINT_PTR>(GetPropW(taskbar, soundRequestProperty));
            token && MonitorFromWindow(taskbar, MONITOR_DEFAULTTONULL) == monitor &&
            (!shownAt || SoundEventMatchesRequest(token, shownAt)))
          PostMessageW(taskbar, soundShownMessage, token, reinterpret_cast<LPARAM>(monitor));
  }
  void Wake() {
    if (timer && !stopping) {
      timer.Interval(std::chrono::milliseconds(200));
      timer.Start();
    }
  }
  static LRESULT CALLBACK VolumeProc(HWND handle, UINT message, WPARAM w, LPARAM l,
                                     DWORD_PTR reference) {
    auto self = reinterpret_cast<Runtime *>(reference);
    if (soundDismissMessage && message == soundDismissMessage) {
      // A late launch can become visible after the next tray press already
      // took focus. It won't get a second WM_ACTIVATE on another click.
      // Never restart a running native exit or dismiss a different page.
      auto bar = reinterpret_cast<HWND>(w);
      if (!stopping && !self->deactivating && handle == self->presentedSound &&
          handle == self->window && WindowShown(handle) && bar && bar == GetForegroundWindow() &&
          MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) == self->presentedMonitor &&
          self->appliedSettings.separateTrayButtons && self->appliedSettings.quickSoundAccess &&
          centerInstance && originalCenterDeactivated) {
        self->deactivating = true;
        self->CancelSoundDismiss();
        self->EndSoundExit();
        originalCenterDeactivated(centerInstance());
      }
      return 0;
    }
    if (self->soundDismissTimer && handle == self->pulseWindow) {
      if (message == WM_ACTIVATE && LOWORD(w) != WA_INACTIVE && !self->soundExit)
        self->CancelSoundDismiss();
      if (message == WM_TIMER && w == self->soundDismissTimer) {
        // A release may be queued in Explorer. Give it one tick to reach
        // ShellHost, regardless of how long the user held the button down.
        if (!stopping && !self->soundReleaseSeen) {
          if (!PrimaryDown()) {
            self->soundReleaseSeen = true;
            return 0;
          }
          if (self->OverSoundButton() && !(GetAsyncKeyState(VK_ESCAPE) & 0x8000))
            return 0;
        }
        self->CancelSoundDismiss();
        self->EndSoundExit();
        if (!stopping && GetForegroundWindow() != handle && WindowShown(handle) &&
            centerInstance && originalCenterDeactivated)
          originalCenterDeactivated(centerInstance());
        return 0;
      }
    }
    if (message == volumePulseMessage) {
      if (self->volumePulse)
        self->volumePulse->queued = false;
      if (!stopping)
        try {
          if (self->busy)
            self->volumeDuringRefresh = true;
          else {
            for (auto const &quick : self->quickPages)
              quick->ProcessVolumeNotifications();
            for (auto const &page : self->pages)
              if (self->IsCurrentPage(page->Page()))
                page->RefreshMasterNow();
          }
        } catch (...) {
          Wh_Log(L"MasterPulseError %08X", winrt::to_hresult());
        }
      return 0;
    }
    if (message == WM_NCDESTROY) {
      if (self->presentedSound == handle || self->presentedPanel == handle)
        self->ClearPresentation();
      if (self->pulseWindow == handle) {
        self->CancelSoundDismiss();
        if (self->volumePulse)
          self->volumePulse->active = false;
        self->pulseWindow = nullptr;
      }
      if (self->window == handle)
        self->window = nullptr;
      WindhawkUtils::RemoveWindowSubclassFromAnyThread(handle, VolumeProc);
    }
    return DefSubclassProc(handle, message, w, l);
  }
  void EnsureVolumePulse() {
    HWND next = window && IsWindow(window) ? window : ThreadWindow(GetCurrentThreadId());
    if (!next || GetWindowThreadProcessId(next, nullptr) != GetCurrentThreadId())
      return;
    window = next;
    if (pulseWindow == next && IsWindow(pulseWindow))
      return;
    CancelSoundDismiss();
    if (volumePulse)
      volumePulse->active = false;
    if (pulseWindow && IsWindow(pulseWindow))
      WindhawkUtils::RemoveWindowSubclassFromAnyThread(pulseWindow, VolumeProc);
    pulseWindow = nullptr;
    auto fresh = std::make_shared<VolumePulse>(next);
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(next, VolumeProc,
                                                       reinterpret_cast<DWORD_PTR>(this))) {
      fresh->active = false;
      Wh_Log(L"Could not subclass the Control Center window");
      return;
    }
    pulseWindow = next;
    volumePulse = std::move(fresh);
    for (auto const &quick : quickPages)
      quick->SetVolumePulse(volumePulse);
  }
  explicit Runtime(X::FrameworkElement const &anchor)
      : window(ThreadWindow(GetCurrentThreadId())), dispatcher(anchor.Dispatcher()) {
    timer = X::DispatcherTimer();
    timer.Interval(std::chrono::milliseconds(200));
    tick = timer.Tick([this](auto &&, auto &&) { Refresh(); });
    discoveryTimer = X::DispatcherTimer();
    discoveryTimer.Interval(std::chrono::milliseconds(1));
    discoveryTick = discoveryTimer.Tick([this](auto &&, auto &&) { DiscoverPending(); });
    DWORD process = GetCurrentProcessId(), thread = GetCurrentThreadId();
    auto watch = [process, thread](DWORD event) {
      return SetWinEventHook(event, event, nullptr, PanelVisibilityChanged, process, thread,
                             WINEVENT_OUTOFCONTEXT);
    };
    showHook = watch(EVENT_OBJECT_SHOW);
    uncloakHook = watch(EVENT_OBJECT_UNCLOAKED);
    hideHook = watch(EVENT_OBJECT_HIDE);
    cloakHook = watch(EVENT_OBJECT_CLOAKED);
    std::lock_guard lock(runtimesMutex);
    runtimes[thread] = this;
  }
  void OnFrameContent(X::DependencyObject const &sender) {
    identifiedPage = nullptr;
    auto frame = sender.try_as<C::ContentControl>();
    if (!frame)
      return;
    auto page = frame.Content().try_as<X::FrameworkElement>();
    ReportPresentation();
    if (!page || Class(page).find(L"ControlCenter.FullScreenPage") == std::wstring::npos)
      return;
    WatchPage(page);
    Wake();
    BeforeDisplay(page, true);
  }
  void WatchFrame(X::FrameworkElement const &frame) {
    if (auto current = l2frame.get(); current && current == frame)
      return;
    UnwatchFrame();
    if (!frame.try_as<C::ContentControl>())
      return;
    l2frame = winrt::make_weak(frame);
    frameToken = frame.RegisterPropertyChangedCallback(
        C::ContentControl::ContentProperty(),
        [this](X::DependencyObject const &sender, X::DependencyProperty const &) {
          try {
            OnFrameContent(sender);
          } catch (...) {
          }
        });
    frameVisibilityToken = frame.RegisterPropertyChangedCallback(
        X::UIElement::VisibilityProperty(),
        [this](X::DependencyObject const &, X::DependencyProperty const &) {
          try {
            ReportPresentation();
          } catch (...) {
            Wh_Log(L"Sound page visibility: %08X", winrt::to_hresult());
          }
        });
    OnFrameContent(frame);
  }
  void UnwatchFrame() {
    ClearPresentation();
    if (auto frame = l2frame.get())
      for (auto const &[property, token] :
           {std::pair{C::ContentControl::ContentProperty(), frameToken},
            std::pair{X::UIElement::VisibilityProperty(), frameVisibilityToken}})
        if (token)
          try {
            frame.UnregisterPropertyChangedCallback(property, token);
          } catch (...) {
          }
    l2frame = nullptr;
    frameToken = frameVisibilityToken = 0;
  }
  bool IsCurrentPage(X::FrameworkElement const &page) const {
    auto frame = l2frame.get().try_as<C::ContentControl>();
    return !frame || frame.Content() == page;
  }
  // VolumeMixerList is a UserControl. Its inner ListView otherwise realizes
  // all audio session templates before the first LayoutUpdated, even when
  // our mixer will be collapsed. Leave the header and model intact.
  void DeferMixer(X::FrameworkElement const &mixer) {
    if (busy || discovering)
      return;
    auto page = Parent(mixer);
    while (page && Class(page) != L"ControlCenter.FullScreenPage")
      page = Parent(page);
    if (!page || !IsCurrentPage(page))
      return;
    for (auto const &item : pages)
      if (item->Page() == page)
        return;
    // Even an expanded list gets a different ItemContainerStyle in Apply.
    // Let that style land before XAML realizes the native app images.
    auto control = mixer.try_as<C::UserControl>();
    auto content = control ? control.Content() : nullptr;
    if (!content || !Named(content, L"MixerGroupTitle"))
      return;
    auto list = Find(content, [](auto const &item) {
      return bool(item.template try_as<C::ListView>());
    });
    if (!list || list.Visibility() != X::Visibility::Visible)
      return;
    // On the first opening after enabling the mod, focus discovery comes
    // later than measurement. Only watch a page already owned by L2Frame.
    if (!l2frame.get()) {
      auto frame = Parent(page);
      while (frame && frame.Name() != L"L2Frame")
        frame = Parent(frame);
      auto host = frame.try_as<C::ContentControl>();
      if (!host || host.Content() != page)
        return;
      WatchPage(page);
      Wake();
    }
    for (auto &watch : pageWatches)
      if (watch.page.get() == page && !watch.deferredAt) {
        watch.deferredAt = GetTickCount64();
        watch.deferredMixer = std::make_unique<Journal>();
        watch.deferredMixer->Save(list, X::UIElement::VisibilityProperty());
        list.Visibility(X::Visibility::Collapsed);
        break;
      }
  }
  void PreparePage(X::FrameworkElement const &page) {
    for (auto const &item : pages)
      if (item->Page() == page) {
        item->BeforeRender();
        return;
      }
    if (Retired(page) || (!page.IsLoaded() && !Parent(page)) ||
        (!page.FindName(L"OutputGroupTitle") && !Named(page, L"OutputGroupTitle")))
      return;
    RetireOthers(page);
    // Hand the original visibility/binding to SoundPage's normal journal.
    // Both changes occur in the same layout callback, before the next measure.
    for (auto &watch : pageWatches)
      if (watch.page.get() == page)
        watch.deferredMixer.reset();
    auto pulse = volumePulse;
    auto patch = std::make_unique<SoundPage>(page, window, lastAudio, [pulse] {
      if (pulse)
        pulse->Post();
    });
    if (patch->Apply()) {
      if (auto watch = std::find_if(pageWatches.begin(), pageWatches.end(),
                                   [&](auto const &item) { return item.page.get() == page; });
          watch != pageWatches.end())
        watch->firstFrame.reset();
      patch->PrepareInitialLayout();
      patch->BeforeRender();
      pages.push_back(std::move(patch));
      Wh_Log(L"Sound page attached through ControlCenter symbols");
    }
  }
  void BeforeDisplay(X::FrameworkElement const &page, bool opening) noexcept {
    if (stopping || busy)
      return;
    busy = true;
    try {
      if (IsCurrentPage(page)) {
        if (opening || pulseWindow != window || !pulseWindow)
          EnsureVolumePulse();
        // Content, visibility and show events also report presentation. Don't
        // enumerate taskbars on every layout pass of an already visible page.
        if (opening || !presentedSound)
          ReportPresentation();
        PreparePage(page);
        if (soundExit && page.IsLoaded() && GetForegroundWindow() == window) {
          EndSoundExit();
          CancelSoundDismiss();
        }
      }
    } catch (...) {
      Wh_Log(L"Initial native layout: %08X", winrt::to_hresult());
    }
    busy = false;
    if (volumeDuringRefresh) {
      volumeDuringRefresh = false;
      if (volumePulse)
        volumePulse->Post();
    }
  }
  // The shell can retain old page objects. Only a new current Sound page
  // retires them and stops their handlers.
  std::vector<winrt::weak_ref<X::FrameworkElement>> retired;
  bool Retired(X::FrameworkElement const &page) {
    for (auto it = retired.begin(); it != retired.end();) {
      auto p = it->get();
      if (!p) {
        it = retired.erase(it);
        continue;
      }
      if (p == page)
        return true;
      ++it;
    }
    return false;
  }
  void RetireOthers(X::FrameworkElement const &page) {
    for (auto it = pageWatches.begin(); it != pageWatches.end();) {
      auto existing = it->page.get();
      if (existing && existing == page) {
        ++it;
        continue;
      }
      if (existing) {
        existing.Loading(it->loading);
        existing.Loaded(it->loaded);
        existing.LayoutUpdated(it->layout);
        retired.push_back(it->page);
      }
      it = pageWatches.erase(it);
    }
    for (auto it = pages.begin(); it != pages.end();) {
      if ((*it)->Page() == page) {
        ++it;
        continue;
      }
      if (auto old = (*it)->Page())
        retired.push_back(winrt::make_weak(old));
      (*it)->Abandon();
      it = pages.erase(it);
    }
  }
  // Same for Quick Settings, in case the shell also rebuilds ControlCenterView.
  winrt::weak_ref<X::FrameworkElement> newestQuick;
  void RetireQuick() {
    auto view = newestQuick.get();
    if (!view)
      return;
    newestQuick = nullptr;
    for (auto it = quickPages.begin(); it != quickPages.end();) {
      if ((*it)->View() == view) {
        ++it;
        continue;
      }
      (*it)->Restore();
      it = quickPages.erase(it);
    }
  }
  void WatchPage(X::FrameworkElement const &page) {
    // Discovery also visits pages that the shell is building off-screen.
    if (!IsCurrentPage(page) || Retired(page))
      return;
    for (auto it = pageWatches.begin(); it != pageWatches.end();)
      if (auto existing = it->page.get()) {
        if (existing == page)
          return;
        ++it;
      } else
        it = pageWatches.erase(it);
    auto weak = winrt::make_weak(page);
    PageWatch watch;
    watch.page = weak;
    // Content can be assigned before Loaded, and its stock layout can be
    // rendered during the native entrance. Hold that content until Apply()
    // has rebuilt it. The native surface and its animation remain active.
    if (page.FindName(L"OutputGroupTitle") || Named(page, L"OutputGroupTitle")) {
      watch.firstFrame = std::make_unique<Journal>();
      watch.firstFrame->Save(page, X::UIElement::OpacityProperty());
      page.Opacity(0);
      watch.hiddenAt = GetTickCount64();
    }
    watch.loading = page.Loading([this, weak](auto &&, auto &&) {
      if (auto page = weak.get())
        BeforeDisplay(page, true);
    });
    watch.loaded = page.Loaded([this, weak](auto &&, auto &&) {
      if (auto page = weak.get())
        BeforeDisplay(page, true);
    });
    watch.layout = page.LayoutUpdated([this, weak](auto &&, auto &&) {
      if (auto page = weak.get())
        BeforeDisplay(page, false);
    });
    pageWatches.push_back(std::move(watch));
  }

  void WatchView(X::FrameworkElement const &view) {
    for (auto it = viewWatches.begin(); it != viewWatches.end();) {
      if (auto existing = it->view.get()) {
        if (existing == view)
          return;
        ++it;
      } else
        it = viewWatches.erase(it);
    }
    auto weak = winrt::make_weak(view);
    auto retry = [this, weak](auto &&, auto &&) {
      if (stopping || discovering || l2frame.get())
        return;
      if (auto view = weak.get())
        Discover(view);
    };
    ViewWatch watch{weak};
    watch.loaded = view.Loaded(retry);
    watch.layout = view.LayoutUpdated(retry);
    viewWatches.push_back(std::move(watch));
  }
  void Track(X::FrameworkElement const &element) {
    auto type = Class(element);
    if (type == L"ControlCenter.ControlCenterView") {
      WatchView(element);
      bool known = false;
      for (auto const &q : quickPages)
        if (q->View() == element) {
          q->Dirty();
          known = true;
          break;
        }
      if (!known) {
        quickPages.push_back(std::make_unique<QuickPage>(element, window, volumePulse));
        newestQuick = winrt::make_weak(element);
        Wh_Log(L"Control Center view discovered through symbols");
      }
    }
    if (element.Name() == L"L2Frame")
      WatchFrame(element);
    if (type.find(L"ControlCenter.FullScreenPage") != std::wstring::npos) {
      WatchPage(element);
      if (element.IsLoaded())
        BeforeDisplay(element, false);
    }
  }
  // Focus bubbles through both the page and the view. If the watched frame
  // still belongs to this view, its Content callback already tracks navigation.
  // A new view, a replaced frame or late attachment still needs full discovery.
  void OnFocus(X::FrameworkElement const &element) {
    if (stopping || discovering)
      return;
    if (auto frame = l2frame.get().try_as<C::ContentControl>();
        frame && frame.IsLoaded() && quickPages.size() == 1) {
      auto view = quickPages.front()->View();
      if (view && view.IsLoaded() && (element == view || element == frame.Content())) {
        for (auto parent = Parent(frame); parent; parent = Parent(parent))
          if (parent == view) {
            Wake();
            if (auto page = frame.Content().try_as<X::FrameworkElement>();
                page && Class(page).find(L"ControlCenter.FullScreenPage") != std::wstring::npos) {
              WatchPage(page);
              BeforeDisplay(page, false);
            }
            return;
          }
      }
    }
    Discover(element);
  }
  bool Discover(X::FrameworkElement const &element) {
    if (!element || stopping || discovering)
      return false;
    discovering = true;
    bool found = false;
    try {
      auto root = element;
      if (auto xaml = element.XamlRoot()) {
        if (auto content = xaml.Content().try_as<X::FrameworkElement>())
          root = content;
      } else {
        for (int depth = 0; depth < 64; ++depth) {
          auto parent = Parent(root);
          if (!parent)
            break;
          root = parent;
        }
      }
      std::vector<X::FrameworkElement> targets;
      Find(root, [&](auto const &item) {
        auto type = Class(item);
        if (type == L"ControlCenter.ControlCenterView" || item.Name() == L"L2Frame" ||
            type.find(L"ControlCenter.FullScreenPage") != std::wstring::npos)
          targets.push_back(item);
        return false;
      });
      // Tree traversal finishes before patching anything in that tree.
      EnsureVolumePulse();
      for (auto const &target : targets) {
        Track(target);
        found = true;
      }
      Wake();
      Refresh();
    } catch (...) {
      Wh_Log(L"Control Center discovery: %08X", winrt::to_hresult());
    }
    discovering = false;
    return found;
  }
  // The dispatcher timer can run after Windows has already started showing
  // the two-row template. Attach to the completed tree on Loading so the
  // first LayoutUpdated can set the row count before composition.
  void PrimeQuick(X::FrameworkElement const &child) noexcept {
    if (stopping || discovering || busy)
      return;
    discovering = true;
    try {
      for (auto view = child; view; view = Parent(view)) {
        if (Class(view) != L"ControlCenter.ControlCenterView")
          continue;
        loadingCandidates.clear();
        if (std::none_of(quickPages.begin(), quickPages.end(),
                         [&](auto const &q) { return q->View() == view; })) {
          EnsureVolumePulse();
          Track(view);
          Wake();
        }
        break;
      }
    } catch (...) {
      Wh_Log(L"Quick Settings loading: %08X", winrt::to_hresult());
    }
    discovering = false;
  }
  void QueueDiscovery(X::FrameworkElement const &child) {
    if (stopping)
      return;
    // Connect runs inside InitializeComponent: keep only a weak reference to
    // its completed child, and never query or retain the half-constructed view.
    if (discoveryCandidates.size() < 64) {
      discoveryCandidates.push_back(winrt::make_weak(child));
      loadingCandidates.push_back(child.Loading(winrt::auto_revoke,
          [this](X::FrameworkElement const &sender, auto &&) { PrimeQuick(sender); }));
    }
    if (!discoveryAttempts) {
      discoveryAttempts = 1;
      discoveryTimer.Interval(std::chrono::milliseconds(1));
      discoveryTimer.Start();
    }
  }
  void DiscoverPending() {
    discoveryTimer.Stop();
    if (stopping) {
      discoveryCandidates.clear();
      discoveryAttempts = 0;
      return;
    }
    auto candidates = std::move(discoveryCandidates);
    discoveryCandidates.clear();
    bool found = false;
    for (auto const &weak : candidates)
      if (auto child = weak.get())
        if (Discover(child)) {
          found = true;
          break;
        }
    if (found || discoveryAttempts++ >= 8) {
      loadingCandidates.clear();
      discoveryCandidates.clear();
      discoveryAttempts = 0;
    } else {
      for (auto &weak : candidates)
        if (discoveryCandidates.size() < 64)
          discoveryCandidates.push_back(std::move(weak));
      discoveryTimer.Interval(std::chrono::milliseconds(16));
      discoveryTimer.Start();
    }
  }
  void Refresh() {
    if (stopping || busy)
      return;
    busy = true;
    try {
      EnsureVolumePulse();
      ReportPresentation();
      RetireQuick();
      ApplySettings();
      for (auto &watch : pageWatches) {
        if (watch.firstFrame && GetTickCount64() - watch.hiddenAt >= 400)
          watch.firstFrame.reset();
        if (watch.deferredMixer && GetTickCount64() - watch.deferredAt >= 400)
          watch.deferredMixer.reset();
      }
      // Loading and layout events can temporarily detach the page or its
      // output heading while the frame still owns it. Preserve its controls
      // and handlers. RetireOthers handles replacement of the frame content.
      for (auto const &page : pages)
        if (page->Loaded() && IsCurrentPage(page->Page()))
          page->Refresh();
      for (auto const &q : quickPages)
        q->Refresh();
    } catch (...) {
      Wh_Log(L"Native layout: %08X", winrt::to_hresult());
    }
    if (timer) {
      if (Hidden() && showHook && uncloakHook)
        timer.Stop();
      else {
        auto interval = std::chrono::milliseconds(Hidden() ? 2000 : 200);
        if (timer.Interval() != winrt::Windows::Foundation::TimeSpan(interval))
          timer.Interval(interval);
      }
    }
    busy = false;
    if (volumeDuringRefresh) {
      volumeDuringRefresh = false;
      if (volumePulse)
        volumePulse->Post();
    }
  }
  void ApplySettings() {
    auto next = SettingsSnapshot();
    if (appliedSettings == next)
      return;
    for (auto const &page : pages)
      page->ApplySettings(next);
    for (auto &quick : quickPages)
      if (!quick->ApplySettings(next)) {
        auto view = quick->View();
        quick->Restore();
        quick = std::make_unique<QuickPage>(view, window, volumePulse);
      }
    appliedSettings = std::move(next);
    Wh_Log(L"Applied settings to %zu Quick Settings views and %zu Sound pages",
           quickPages.size(), pages.size());
  }
  void Stop() {
    EndSoundExit();
    CancelSoundDismiss();
    StopExitWork();
    if (timer) {
      timer.Stop();
      timer.Tick(tick);
    }
    if (discoveryTimer) {
      discoveryTimer.Stop();
      discoveryTimer.Tick(discoveryTick);
    }
    discoveryCandidates.clear();
    loadingCandidates.clear();
    for (auto hook : {showHook, uncloakHook, hideHook, cloakHook})
      if (hook)
        UnhookWinEvent(hook);
    showHook = uncloakHook = hideHook = cloakHook = nullptr;
    if (volumePulse)
      volumePulse->active = false;
    if (pulseWindow && IsWindow(pulseWindow))
      WindhawkUtils::RemoveWindowSubclassFromAnyThread(pulseWindow, VolumeProc);
    pulseWindow = nullptr;
    UnwatchFrame();
    for (auto const &watch : viewWatches)
      if (auto view = watch.view.get()) {
        view.Loaded(watch.loaded);
        view.LayoutUpdated(watch.layout);
      }
    viewWatches.clear();
    for (auto const &watch : pageWatches)
      if (auto page = watch.page.get()) {
        page.Loading(watch.loading);
        page.Loaded(watch.loaded);
        page.LayoutUpdated(watch.layout);
      }
    pageWatches.clear();
    for (auto &q : quickPages)
      q->Restore();
    quickPages.clear();
    for (auto &page : pages)
      page->Restore();
    pages.clear();
    modelMembers.reset();
    timer = nullptr;
    discoveryTimer = nullptr;
    std::lock_guard lock(runtimesMutex);
    if (auto it = runtimes.find(GetCurrentThreadId()); it != runtimes.end() && it->second == this)
      runtimes.erase(it);
  }
};
// UI-thread state is explicitly stopped on unload; no XAML destruction during
// process/thread termination after the other threads have already disappeared.
[[clang::no_destroy]] inline thread_local std::unique_ptr<Runtime> runtime;
inline void CALLBACK PanelVisibilityChanged(HWINEVENTHOOK, DWORD event, HWND handle, LONG object,
                                            LONG child, DWORD, DWORD shownAt) {
  if (stopping || object != OBJID_WINDOW || child != CHILDID_SELF || !runtime || !handle)
    return;
  WCHAR name[96]{};
  GetClassNameW(handle, name, ARRAYSIZE(name));
  if (_wcsicmp(name, L"ControlCenterWindow"))
    return;
  if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_CLOAKED) {
    if (runtime->window == handle)
      runtime->deactivating = false;
    if (runtime->window == handle && !runtime->busy && !runtime->discovering)
      for (auto const &quick : runtime->quickPages)
        quick->Hidden();
    if (runtime->presentedSound == handle || runtime->presentedPanel == handle)
      runtime->ClearPresentation(true);
    return;
  }
  // This is only the visibility handle. EnsureVolumePulse owns pulseWindow.
  runtime->window = handle;
  try {
    runtime->ReportPresentation(shownAt);
  } catch (...) {
    Wh_Log(L"Sound page presentation: %08X", winrt::to_hresult());
  }
  runtime->Wake();
}
inline void RefreshHostSettings() {
  std::vector<HWND> windows;
  {
    std::lock_guard lock(runtimesMutex);
    for (auto const &[thread, state] : runtimes)
      if (auto handle = ThreadWindow(thread))
        windows.push_back(handle);
  }
  for (auto window : windows)
    Dispatch(window, [] {
      if (runtime)
        runtime->Wake();
    });
}
inline void StopBridge() {
  std::vector<std::pair<DWORD, Runtime *>> copy;
  {
    std::lock_guard lock(runtimesMutex);
    for (auto pair : runtimes)
      copy.push_back(pair);
  }
  auto stop = [] {
    if (runtime) {
      runtime->Stop();
      runtime.reset();
    }
  };
  for (auto [thread, state] : copy) {
    auto threadHandle = OpenThread(SYNCHRONIZE, FALSE, thread);
    bool exited = threadHandle && WaitForSingleObject(threadHandle, 0) == WAIT_OBJECT_0;
    if (threadHandle)
      CloseHandle(threadHandle);
    if (exited) {
      // Its UI callbacks cannot run; do not release XAML references off-thread.
      Wh_Log(L"Control Center UI thread %u has exited; retaining its XAML state", thread);
      continue;
    }
    // pulseWindow is owned and replaced by the UI thread, including during
    // WM_NCDESTROY. Resolve a live dispatch window without reading its state.
    HWND handle = ThreadWindow(thread);
    if (handle && GetWindowThreadProcessId(handle, nullptr) == thread && Dispatch(handle, stop))
      continue;
    // A dispatcher shutting down can complete without invoking the delegate.
    // Keep unreachable thread-affine state, but never pin this mod's DLL.
    auto dispatcher = state->dispatcher;
    if (!DispatchCleanup(dispatcher, stop))
      Wh_Log(L"Control Center UI thread %u is shutting down; retaining its XAML state", thread);
  }
}
} // namespace native

namespace native {
// Discovery uses only COM produce<> entry points, never the implementation's
// partially constructed `this`. Pattern validated in ControlCenter.pdb.
using Focus = int(WINAPI *)(void *, void *);
using Connect = int(WINAPI *)(void *, int, void *);
using MeasureMixer = int(WINAPI *)(void *, winrt::Windows::Foundation::Size,
                                  winrt::Windows::Foundation::Size *);
inline MeasureMixer originalMeasureMixer = nullptr;
using PageIntro = void(WINAPI *)(void *, X::UIElement *, X::UIElement *, bool);
using PendingDeepLink = void(WINAPI *)(void *, bool);
inline PageIntro originalPageIntro = nullptr;
inline PendingDeepLink originalPendingDeepLink = nullptr;
inline thread_local void *launchingView = nullptr;
inline Focus originalViewFocus = nullptr, originalPageFocus = nullptr;
inline Connect originalViewConnect = nullptr;
inline std::atomic<int> discoveryState{0}; // 0 waiting, 1 installing, 2 ready, 3 failed
inline std::mutex discoveryMutex;
inline std::mutex discoveryInstallMutex;
inline thread_local bool insideDiscovery = false;
enum class Discovery { Focus, Connect, Mixer };
inline void Discovered(void *object, Discovery source) noexcept {
  if (!object || stopping || insideDiscovery)
    return;
  insideDiscovery = true;
  try {
    X::FrameworkElement element{nullptr};
    // The DLL can share a MeasureOverride implementation between controls.
    // Only the mixer's first layout needs to participate in discovery.
    if (SUCCEEDED(static_cast<::IUnknown *>(object)->QueryInterface(
            winrt::guid_of<X::FrameworkElement>(), winrt::put_abi(element))) &&
        element && (source != Discovery::Mixer ||
                    (!element.IsLoaded() && Class(element) == L"ControlCenter.VolumeMixerList"))) {
      {
        // Unload crosses this lock before taking the runtime snapshot. It is
        // never held while the engine waits for work on the UI thread.
        std::lock_guard lock(discoveryMutex);
        if (!stopping && !runtime)
          runtime = std::make_unique<Runtime>(element);
      }
      if (!stopping && runtime) {
        if (source == Discovery::Mixer)
          runtime->DeferMixer(element);
        else if (source == Discovery::Connect)
          runtime->QueueDiscovery(element);
        else
          runtime->OnFocus(element);
      }
    }
  } catch (...) {
    Wh_Log(L"ControlCenter symbol callback: %08X", winrt::to_hresult());
  }
  insideDiscovery = false;
}
inline int WINAPI ViewFocus(void *self, void *args) {
  auto result = originalViewFocus(self, args);
  Discovered(self, Discovery::Focus);
  return result;
}
inline int WINAPI PageFocus(void *self, void *args) {
  auto result = originalPageFocus(self, args);
  Discovered(self, Discovery::Focus);
  return result;
}
inline int WINAPI ViewConnect(void *self, int id, void *target) {
  auto result = originalViewConnect(self, id, target);
  Discovered(target, Discovery::Connect);
  return result;
}
inline int WINAPI MixerMeasure(void *self, winrt::Windows::Foundation::Size available,
                               winrt::Windows::Foundation::Size *desired) {
  Discovered(self, Discovery::Mixer);
  return originalMeasureMixer(self, available, desired);
}
inline void WINAPI CenterLosingFocus(void *self) {
  if (!stopping && runtime) {
    if (runtime->KeepForSound())
      return;
    runtime->deactivating = true;
  }
  originalCenterDeactivated(self);
}
// Control Center marks the view during a direct L2 launch, including keyboard
// activation. Match only that view on its own UI thread. The pointer is an
// identity, never dereferenced. In-panel navigation keeps both animations.
inline void WINAPI TrackDeepLink(void *self, bool pending) {
  if (pending && !stopping)
    launchingView = self;
  else if (launchingView == self)
    launchingView = nullptr;
  originalPendingDeepLink(self, pending);
}
inline void WINAPI PageIntroOnLaunch(void *self, X::UIElement *from, X::UIElement *to, bool forward) {
  if (stopping || !forward || launchingView != self || !from || !to) {
    originalPageIntro(self, from, to, forward);
    return;
  }
  launchingView = nullptr;
  // MS x64 passes these two non-trivial by-value UIElements indirectly.
  // The callee releases both temporaries even on the no-animation path.
  *from = nullptr;
  *to = nullptr;
}
inline bool HookControlCenter(HMODULE controlCenter, bool applyNow) {
  std::lock_guard installLock(discoveryInstallMutex);
  if (stopping)
    return false;
  int expected = 0;
  if (!discoveryState.compare_exchange_strong(expected, 1))
    return expected != 3;
  // Connect discovers newly created views before their first display. Focus
  // also discovers an existing view when the mod is enabled or reloaded after
  // InitializeComponent has already run. Keep both required: without Focus,
  // no Runtime exists to observe subsequent openings of that existing view.
  // The online symbol cache must contain all three entries; older cache files
  // fall back to the matching PDB rather than silently losing late discovery.
  WindhawkUtils::SYMBOL_HOOK controlCenterDllHooks[] = {
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
       &originalViewFocus,
       ViewFocus},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::ControlCenterView,struct winrt::Windows::UI::Xaml::Markup::IComponentConnector>::Connect(int,void *))"},
       &originalViewConnect,
       ViewConnect},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::FullScreenPage,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnGotFocus(void *))"},
       &originalPageFocus,
       PageFocus},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::ControlCenter::implementation::VolumeMixerList,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
       &originalMeasureMixer, MixerMeasure, true},
      {{L"private: void __cdecl winrt::ControlCenter::ControlCenterApplication::OnDeactivated(void)"},
       &originalCenterDeactivated, CenterLosingFocus, true},
      {{L"public: void __cdecl winrt::ControlCenter::implementation::ControlCenterView::IsPendingShowDeepLinkOnLaunch(bool)"},
       &originalPendingDeepLink, TrackDeepLink, true},
      {{LR"(private: void __cdecl winrt::ControlCenter::implementation::ControlCenterView::PlayIntroAnimation(struct winrt::Windows::UI::Xaml::UIElement,struct winrt::Windows::UI::Xaml::UIElement,bool))"},
       &originalPageIntro, PageIntroOnLaunch, true},
      {{L"public: static class winrt::ControlCenter::ControlCenterApplication & __cdecl winrt::ControlCenter::ControlCenterApplication::GetInstance(void)"},
       &centerInstance, nullptr, true},
  };
  bool ok = WindhawkUtils::HookSymbols(controlCenter, controlCenterDllHooks,
                                       ARRAYSIZE(controlCenterDllHooks)) &&
            originalViewFocus && originalViewConnect && originalPageFocus;
  if (ok)
    HookQuickRows(controlCenter);
  if (ok && applyNow)
    ok = Wh_ApplyHookOperations();
  discoveryState = ok ? 2 : 3;
  Wh_Log(L"ControlCenter.dll discovery hooks: %s", ok ? L"ready" : L"failed");
  return ok;
}
using HostLoad = decltype(&LoadLibraryExW);
inline HostLoad originalHostLoad = nullptr;
inline HMODULE WINAPI HostLoaded(LPCWSTR path, HANDLE file, DWORD flags) {
  auto result = originalHostLoad(path, file, flags);
  if (result && !stopping && discoveryState == 0 &&
      !(flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                 LOAD_LIBRARY_AS_IMAGE_RESOURCE)) &&
      result == GetModuleHandleW(L"ControlCenter.dll"))
    HookControlCenter(result, true);
  return result;
}
// AudioHandlers 10.0.26100.8875 keeps the HICON returned for every mixer
// row, even across page destruction. After enough opens the process runs
// out of GDI objects and all app images are empty. Only this verified call
// site borrows the first icon for a given system image list entry. Other
// callers (including future builds which may free their icons) own copies.
namespace mixer_icons {
inline HMODULE storage = nullptr;
inline decltype(&SHGetFileInfoW) original = nullptr;
inline std::mutex mutex;
inline std::map<std::pair<DWORD_PTR, int>, HICON> icons;

inline bool KnownMixerCaller(void *caller) {
  auto base = reinterpret_cast<const BYTE *>(GetModuleHandleW(L"AudioHandlers.dll"));
  if (!base || reinterpret_cast<uintptr_t>(caller) - reinterpret_cast<uintptr_t>(base) != 0x6209d)
    return false;
  auto dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(base);
  auto nt = reinterpret_cast<const IMAGE_NT_HEADERS *>(base + dos->e_lfanew);
  return nt->FileHeader.TimeDateStamp == 0xf5970813 &&
         nt->OptionalHeader.SizeOfImage == 0xd7000 && nt->OptionalHeader.CheckSum == 0xd9aae;
}

inline DWORD_PTR WINAPI FileInfo(LPCWSTR path, DWORD attributes, SHFILEINFOW *info,
                                 UINT size, UINT flags) {
  if (stopping || flags != SHGFI_ICON || attributes || size != sizeof(*info) || !info || !path ||
      !KnownMixerCaller(__builtin_return_address(0)))
    return original(path, attributes, info, size, flags);

  SHFILEINFOW index{};
  auto list = original(path, 0, &index, sizeof(index), SHGFI_SYSICONINDEX);
  if (!list || index.iIcon < 0)
    return original(path, attributes, info, size, flags);
  auto key = std::pair{list, index.iIcon};
  {
    std::lock_guard lock(mutex);
    auto it = icons.find(key);
    if (it != icons.end()) {
      *info = {};
      info->iIcon = index.iIcon;
      info->hIcon = it->second;
      return 1;
    }
  }
  // Don't hold a lock across shell calls. AudioHandlers keeps ownership of
  // the original handles, which can still be in use when the mod unloads.
  auto result = original(path, attributes, info, size, flags);
  if (result && info->hIcon && info->iIcon == index.iIcon)
    try {
      std::lock_guard lock(mutex);
      if (icons.size() < 128)
        icons.emplace(key, info->hIcon);
    } catch (...) {
      // The original result is usable even if we cannot remember it.
    }
  return result;
}
// On a fresh ShellHost the mod can start before Windows.Storage is mapped.
// AudioHandlers imports the shellfolders API set, bypassing the Shell32
// wrapper. Keep the actual target loaded until Windhawk removes the hook.
inline void Install() {
  storage = LoadLibraryExW(L"windows.storage.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!storage) {
    Wh_Log(L"Mixer icon cache unavailable: Windows.Storage error %u", GetLastError());
    return;
  }
  auto fileInfo = reinterpret_cast<decltype(&SHGetFileInfoW)>(
      GetProcAddress(storage, "SHGetFileInfoW"));
  if (!fileInfo || !WindhawkUtils::SetFunctionHook(fileInfo, FileInfo, &original))
    Wh_Log(L"Mixer icon cache unavailable: SHGetFileInfoW hook failed");
}
} // namespace mixer_icons

inline bool InitializeHost() {
  auto kernel = GetModuleHandleW(L"kernelbase.dll");
  auto load =
      kernel ? reinterpret_cast<HostLoad>(GetProcAddress(kernel, "LoadLibraryExW")) : nullptr;
  if (!load || !WindhawkUtils::SetFunctionHook(load, HostLoaded, &originalHostLoad))
    return false;
  if (auto controlCenter = GetModuleHandleW(L"ControlCenter.dll")) {
    if (!HookControlCenter(controlCenter, false))
      return false;
  } else {
    Wh_Log(L"Waiting for ControlCenter.dll to be loaded by the shell");
  }
  mixer_icons::Install();
  return true;
}
inline void AfterHostInit() {
  // Close the race where the DLL loaded before the load hook was armed.
  if (!stopping)
    if (auto controlCenter = GetModuleHandleW(L"ControlCenter.dll"))
      HookControlCenter(controlCenter, true);
}
inline void StopHost() {
  {
    std::lock_guard lock(discoveryMutex);
    // stopping is already set by Wh_ModUninit; wait only for runtime creation.
  }
  StopBridge();
  if (auto storage = std::exchange(mixer_icons::storage, nullptr))
    FreeLibrary(storage);
}
} // namespace native



namespace native {
inline ModSettings ReadPanelSettings(auto readInt, auto readString) {
  ModSettings settings;
  settings.quickSoundAccess = readInt(L"taskbar.openSoundFromVolumeIcon") != 0;
  settings.trayMiddleClickMute = readInt(L"taskbar.middleClickMute") != 0;
  settings.separateTrayButtons = readInt(L"taskbar.separateButtons") != 0;
  settings.volumeWheelStep = sound::VolumeWheelStep(readInt(L"sound.volumeWheelStep"));
  settings.brightnessEnabled = readString(L"quickSettings.brightnessMode") != L"disabled";
  settings.hideMediaWidget = readInt(L"quickSettings.hideMediaWidget") != 0;
  if (auto shape = readString(L"quickSettings.tileShape"); !shape.empty())
    settings.pillQuickTiles = shape == L"pills";
  if (auto shape = readString(L"sound.selectorShape"); !shape.empty())
    settings.pillSoundPickers = shape == L"pills";
  settings.sound = sound::ParseSoundOptions(readString(L"sound.microphoneVolumeMode"),
                                           readString(L"sound.microphoneVolumeRight"),
                                           readString(L"sound.systemVolumeRight"),
                                           readString(L"sound.spatialSoundMenu"));

  auto rows = readString(L"quickSettings.tileRows");
  if (rows.size() == 1 && rows.front() >= L'1' && rows.front() <= L'4')
    settings.quickActionRows = rows.front() - L'0';

  // Keep the existing keys for slots 2–5. The old first slot is now automatic.
  for (size_t i = 0; i < settings.quickShortcuts.size(); ++i) {
    auto key = L"quickSettings.additionalShortcuts.shortcut" + std::to_wstring(i + 2);
    settings.quickShortcuts[i] = sound::ParseQuickShortcut(readString(key.c_str()));
  }

  // Windhawk exposes individual slots without reporting the array length.
  for (int i = 0, blanks = 0; blanks < 32; ++i) {
    auto key = L"sound.hiddenApplications[" + std::to_wstring(i) + L"]";
    auto value = readString(key.c_str());
    if (value.empty()) {
      ++blanks;
      continue;
    }
    blanks = 0;
    sound::AddHiddenApp(settings.hidden, value);
  }
  ReadAlternativeIcons(settings, readInt);
  return settings;
}
} // namespace native



#include <ws2ipdef.h>
#include <iphlpapi.h>
namespace native::tray {
inline std::atomic<bool> moduleHooked{false};
inline std::mutex menuInstallMutex, trayInstallMutex;

// Globals that own threads, COM objects or XAML references are never destroyed
// by the C++ runtime: Shutdown releases them explicitly, and destructors run at
// process exit after other modules are gone.
[[clang::no_destroy]] inline std::optional<sound::Audio> audio; // emplaced in Initialize, reset in Shutdown
// Display on / resume: the volume icons are rebuilt (their Lottie picture can
// come back on its Mute frame), on each taskbar's own thread via the pulse.
[[clang::no_destroy]] inline std::optional<sound::PowerWake> powerWake;
inline std::atomic<unsigned> redrawGeneration{0}; // each record redraws once per wake
inline HINSTANCE moduleInstance = nullptr;
struct Job {
  std::function<void()> call;
};
inline std::mutex jobsMutex, recordsMutex;
inline std::map<UINT_PTR, std::shared_ptr<Job>> jobs;
inline std::atomic<UINT_PTR> nextJob{0};
inline UINT dispatchMessage = RegisterWindowMessageW(L"Windhawk.SoundPanel.ThreadDispatch.1");
inline LRESULT CALLBACK DispatchHook(int code, WPARAM w, LPARAM l) {
  auto message = reinterpret_cast<CWPSTRUCT *>(l);
  if (code >= 0 && message->message == dispatchMessage) {
    try {
      std::shared_ptr<Job> job;
      {
        std::lock_guard lock(jobsMutex);
        auto it = jobs.find(message->wParam);
        if (it != jobs.end())
          job = it->second;
      }
      if (job)
        job->call();
    } catch (winrt::hresult_error const &ex) {
      Wh_Log(L"Tray UI error 0x%08X", ex.code().value);
    } catch (...) {
      Wh_Log(L"Tray UI dispatch failed");
    }
  }
  return CallNextHookEx(nullptr, code, w, l);
}
inline void Dispatch(HWND target, std::function<void()> action) {
  DWORD thread = GetWindowThreadProcessId(target, nullptr);
  if (!thread)
    return;
  if (thread == GetCurrentThreadId()) {
    action();
    return;
  }
  auto hook = SetWindowsHookExW(WH_CALLWNDPROC, DispatchHook, moduleInstance, thread);
  if (!hook) {
    Wh_Log(L"Tray dispatch hook failed: %u", GetLastError());
    return;
  }
  auto job = std::make_shared<Job>();
  job->call = std::move(action);
  auto cookie = ++nextJob;
  {
    std::lock_guard lock(jobsMutex);
    jobs.emplace(cookie, job);
  }
  // Synchronous dispatch is deliberate: no DLL callback may outlive unload.
  SendMessageW(target, dispatchMessage, cookie, 0);
  {
    std::lock_guard lock(jobsMutex);
    jobs.erase(cookie);
  }
  UnhookWindowsHookEx(hook);
}
inline std::vector<HWND> Taskbars() {
  std::vector<HWND> result;
  EnumWindows(
      [](HWND window, LPARAM data) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(window, &pid);
        if (pid != GetCurrentProcessId())
          return TRUE;
        WCHAR name[64]{};
        GetClassNameW(window, name, 64);
        if (!_wcsicmp(name, L"Shell_TrayWnd") || !_wcsicmp(name, L"Shell_SecondaryTrayWnd"))
          reinterpret_cast<std::vector<HWND> *>(data)->push_back(window);
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&result));
  return result;
}
inline void *siteVtable = nullptr, *secondarySiteVtable = nullptr;
using GetHost = void *(WINAPI *)(void *, void **);
inline GetHost getHost = nullptr, getSecondaryHost = nullptr;
using Decref = void(WINAPI *)(void *);
inline Decref decref = nullptr;
inline void *frameHeight = nullptr;
inline bool Readable(void const *pointer, size_t bytes) {
  MEMORY_BASIC_INFORMATION info{};
  if (!pointer || !VirtualQuery(pointer, &info, sizeof(info)) || info.State != MEM_COMMIT ||
      info.Protect & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  auto address = reinterpret_cast<uintptr_t>(pointer),
       end = reinterpret_cast<uintptr_t>(info.BaseAddress) + info.RegionSize;
  return bytes <= end - address;
}
inline X::XamlRoot Root(HWND taskbar) {
  if (!decref || !frameHeight)
    return nullptr;
  WCHAR name[64]{};
  if (!GetClassNameW(taskbar, name, ARRAYSIZE(name)))
    return nullptr;
  bool secondary = !_wcsicmp(name, L"Shell_SecondaryTrayWnd");
  auto hostGetter = secondary ? getSecondaryHost : getHost;
  auto expectedSite = secondary ? secondarySiteVtable : siteVtable;
  if (!hostGetter || !expectedSite)
    return nullptr;
  // Secondary taskbars use CSecondaryTaskBand in WorkerW, not the primary
  // taskbar's TaskbandHWND/CTaskBand (taskbar-multirow root discovery).
  auto bandWindow = secondary ? FindWindowExW(taskbar, nullptr, L"WorkerW", nullptr)
                              : reinterpret_cast<HWND>(GetPropW(taskbar, L"TaskbandHWND"));
  if (!bandWindow)
    return nullptr;
  auto band = reinterpret_cast<void **>(GetWindowLongPtrW(bandWindow, 0));
  if (!band)
    return nullptr;
  void **site = nullptr;
  for (int i = 0; i < 20; i++) {
    if (!Readable(band + i, sizeof(void *)))
      break;
    if (band[i] == expectedSite) {
      site = band + i;
      break;
    }
  }
  if (!site)
    return nullptr;
  // Offset of the taskbar element's IUnknown inside TaskbarHost, read from
  // the start of TaskbarHost::FrameHeight (same patterns as taskbar-multirow).
  size_t offset = 0;
#if defined(_M_X64)
  // sub rsp, imm8 / add rcx, offset
  auto code = static_cast<BYTE const *>(frameHeight);
  if (Readable(code, 8) && code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xec &&
      code[4] == 0x48 && code[5] == 0x83 && code[6] == 0xc1 && code[7] <= 0x7f)
    offset = code[7];
#elif defined(_M_ARM64)
  // pacibsp / stp fp, lr, [sp, #-0x10]! / mov fp, sp / ldr x8, [x0, #offset]!
  auto code = static_cast<DWORD const *>(frameHeight);
  if (Readable(code, 4 * sizeof(DWORD)) && code[0] == 0xD503237F &&
      (code[1] & 0xFFC07FFF) == 0xA9807BFD && code[2] == 0x910003FD &&
      (code[3] & 0xFFF00FE0) == 0xF8400C00)
    offset = (code[3] >> 12) & 0xFF;
#endif
  if (!offset) {
    Wh_Log(L"Unsupported TaskbarHost layout; existing icons are styled when recreated");
    return nullptr;
  }
  void *shared[2]{};
  hostGetter(site, shared);
  X::XamlRoot root{nullptr};
  if (shared[0]) {
    auto address = reinterpret_cast<IUnknown **>(static_cast<BYTE *>(shared[0]) + offset);
    if (Readable(address, sizeof(void *)) && *address)
      try {
        X::FrameworkElement value{nullptr};
        (*address)->QueryInterface(winrt::guid_of<X::FrameworkElement>(), winrt::put_abi(value));
        if (value)
          root = value.XamlRoot();
      } catch (...) {
      }
  }
  if (shared[1])
    decref(shared[1]);
  return root;
}
struct SoundTap {
  HWND taskbar;
  HMONITOR monitor;
  UINT_PTR token;
  void *self;
  X::FrameworkElement icon;
  IInspectable sender;
  X::Input::TappedRoutedEventArgs args;
  bool handled;
  HWND foreground;
};
[[clang::no_destroy]] inline thread_local std::optional<SoundTap> soundTap;
inline std::atomic<UINT_PTR> nextSoundTap{0};
inline void CancelSoundTap() {
  if (!soundTap)
    return;
  KillTimer(soundTap->taskbar, soundTap->token);
  RemovePropW(soundTap->taskbar, soundRequestProperty);
  soundTap.reset();
}
struct Record {
  struct LeafWatch {
    winrt::weak_ref<X::FrameworkElement> node;
    std::vector<std::function<void()>> revoke;
  };
  DWORD thread = 0;
  HWND taskbar = nullptr;
  winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
  winrt::weak_ref<X::FrameworkElement> icon, native;
  winrt::weak_ref<C::Panel> parent;
  X::FrameworkElement visual{nullptr};
  X::DispatcherTimer timer{nullptr};
  winrt::event_token loaded{}, tick{}, layout{};
  IInspectable middleGesture{nullptr};
  bool suppressMiddleTap = false;
  ULONGLONG middleReleasedAt = 0;
  Journal glyphJournal;
  Journal networkFit;
  X::FrameworkElement fittedNetwork{nullptr};
  std::shared_ptr<AnimatedVolume> animated;
  unsigned redrawn = 0;
  std::vector<std::function<void()>> glyphRevoke;
  bool separateSpeaker = false;
  unsigned attempts = 0;
  unsigned ownerRetries = 0;
  bool attached = false, refreshing = false, glyphScanPending = true, leafWatchesFailed = false;
  std::map<void *, LeafWatch> watchedLeaves;
  int kind = 0, netState = 0; // kind: 1 volume, 2 network
};
[[clang::no_destroy]] inline std::optional<std::vector<std::shared_ptr<Record>>> recordStorage;
// Accessed under recordsMutex. Only live records survive shutdown when their
// UI thread cannot be reached; empty containers release their buffers explicitly.
inline auto &Records() {
  if (!recordStorage)
    recordStorage.emplace();
  return *recordStorage;
}
struct MenuEntry {
  DWORD thread;
  winrt::Windows::UI::Core::CoreDispatcher dispatcher;
  winrt::weak_ref<C::MenuFlyout> menu;
  winrt::weak_ref<C::MenuFlyoutItem> item;
  winrt::weak_ref<C::MenuFlyoutSeparator> separator;
  winrt::event_token click;
};
[[clang::no_destroy]] inline std::optional<std::vector<MenuEntry>> menuStorage;
inline auto &MenuEntries() {
  if (!menuStorage)
    menuStorage.emplace();
  return *menuStorage;
}
inline bool VolumeLeaf(X::DependencyObject const &node) {
  winrt::hstring value;
  if (auto text = node.try_as<C::TextBlock>())
    value = text.Text();
  else if (auto icon = node.try_as<C::FontIcon>())
    value = icon.Glyph();
  if (value.size() != 1)
    return false;
  switch (value[0]) {
  case 0xe74f:
  case 0xe992:
  case 0xe993:
  case 0xe994:
  case 0xe995:
  case 0xea85:
  case 0xebc5:
    return true;
  }
  return false;
}
// Wired network icon of the same ControlCenterButton group. Windows draws it
// with Segoe Fluent Icons E839 (connected) and F8CC (the same glyph with a
// cut-out corner for a badge); for no internet or no connection it shows the
// globe F384, for any network type. The mod shows Lucide ethernet-port with
// matching badges: the globe becomes ethernet-port with the cross badge only
// while a wired hardware adapter has its cable connected, otherwise it stays
// native. Wi-Fi and every other glyph stay native.
inline wchar_t LeafCode(X::DependencyObject const &node) {
  winrt::hstring value;
  if (auto text = node.try_as<C::TextBlock>())
    value = text.Text();
  else if (auto icon = node.try_as<C::FontIcon>())
    value = icon.Glyph();
  return value.size() == 1 ? value[0] : 0;
}
inline int NetworkLeaf(X::DependencyObject const &node) {
  switch (LeafCode(node)) {
  case 0xe839:
  case 0xf8cc:
    return 1;
  case 0xeb55:
    return 2;
  case 0xeb56:
    return 3;
  case 0xf384:
    return 4;
  }
  return 0;
}
// A wired hardware adapter with its medium connected (not Hyper-V/WSL/VPN virtual ones).
// Cached between network changes: NotifyIpInterfaceChange clears the cache,
// so the interface table is read only after a change, not on every tick.
inline std::atomic<int> wiredCache{-1};
inline HANDLE ipNotification = nullptr;
inline void VolumeChanged();
inline void CALLBACK IpInterfaceChanged(PVOID, PMIB_IPINTERFACE_ROW, MIB_NOTIFICATION_TYPE) {
  wiredCache = -1;
  VolumeChanged(); // Marshal network/globe eligibility updates to each tray UI thread.
}
inline bool ReadWiredConnected() {
  PMIB_IF_TABLE2 table = nullptr;
  if (GetIfTable2(&table) != NO_ERROR || !table)
    return false;
  bool found = false;
  for (ULONG i = 0; i < table->NumEntries && !found; i++) {
    auto const &row = table->Table[i];
    found = row.Type == IF_TYPE_ETHERNET_CSMACD &&
            row.InterfaceAndOperStatusFlags.HardwareInterface &&
            !row.InterfaceAndOperStatusFlags.FilterInterface &&
            row.MediaConnectState == MediaConnectStateConnected;
  }
  FreeMibTable(table);
  return found;
}
inline bool WiredConnected() {
  int cached = wiredCache;
  if (cached >= 0 && ipNotification)
    return cached == 1;
  bool value = ReadWiredConnected();
  wiredCache = value ? 1 : 0;
  return value;
}
inline M::Brush LeafBrush(X::FrameworkElement const &leaf) {
  if (auto text = leaf.try_as<C::TextBlock>())
    return text.Foreground();
  if (auto icon = leaf.try_as<C::IconElement>())
    return icon.Foreground();
  return nullptr;
}
inline double LeafSize(X::FrameworkElement const &leaf) {
  double size = 0;
  if (auto text = leaf.try_as<C::TextBlock>())
    size = text.FontSize();
  else if (auto icon = leaf.try_as<C::FontIcon>())
    size = icon.FontSize();
  return size > 0 && size < 64 ? size : 16;
}
inline X::FrameworkElement NetworkVisual(int state, double size) {
  PCWSTR outline = state == 2   ? sound::ethernetPortCutX
                   : state == 3 ? sound::ethernetPortCutWarn
                                : sound::ethernetPort;
  PCWSTR badge = state == 2   ? sound::ethernetBadgeX
                 : state == 3 ? sound::ethernetBadgeWarn
                              : nullptr;
  std::wstring markup =
      L"<Viewbox xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' Width='" +
      std::to_wstring(size) + L"' Height='" + std::to_wstring(size) +
      L"' HorizontalAlignment='Center' VerticalAlignment='Center' IsHitTestVisible='False'><Canvas "
      L"Width='24' Height='24'><Path StrokeThickness='1.5' StrokeStartLineCap='Round' "
      L"StrokeEndLineCap='Round' StrokeLineJoin='Round' Data='" +
      std::wstring(outline) + L"'/>";
  if (badge)
    markup += L"<Path Data='" + std::wstring(badge) + L"'/>";
  markup += L"</Canvas></Viewbox>";
  return X::Markup::XamlReader::Load(markup).as<X::FrameworkElement>();
}
// The glyph's own brush (theme, high contrast), copied on every pass.
inline void PaintNetwork(X::FrameworkElement const &visual, M::Brush const &brush) {
  auto box = visual.try_as<C::Viewbox>();
  if (!box || !brush)
    return;
  auto canvas = box.Child().try_as<C::Canvas>();
  if (!canvas)
    return;
  auto children = canvas.Children();
  if (children.Size() > 0)
    if (auto path = children.GetAt(0).try_as<X::Shapes::Path>(); path && path.Stroke() != brush)
      path.Stroke(brush);
  if (children.Size() > 1)
    if (auto path = children.GetAt(1).try_as<X::Shapes::Path>(); path && path.Fill() != brush)
      path.Fill(brush);
}
template <class F>
inline X::FrameworkElement Find(X::DependencyObject const &node, F const &predicate) {
  if (auto element = node.try_as<X::FrameworkElement>(); element && predicate(element))
    return element;
  for (int i = 0; i < M::VisualTreeHelper::GetChildrenCount(node); i++)
    if (auto match = Find(M::VisualTreeHelper::GetChild(node, i), predicate))
      return match;
  return nullptr;
}
inline void Refresh(std::shared_ptr<Record> const &record);
inline void WatchLeaves(std::shared_ptr<Record> const &record, X::FrameworkElement const &icon) {
  std::weak_ptr<Record> weak = record;
  std::set<void *> present;
  // Weak leaves do not keep discarded native templates alive. Drop expired
  // identities before discovery, so a recycled address can be watched afresh.
  std::erase_if(record->watchedLeaves, [](auto const &entry) { return !entry.second.node.get(); });
  Find(icon, [&](auto const &node) {
    auto text = node.template try_as<C::TextBlock>();
    auto font = node.template try_as<C::FontIcon>();
    if (!text && !font)
      return false;
    auto identity = winrt::get_abi(node);
    present.insert(identity);
    auto weakNode = winrt::make_weak(node);
    auto [entry, fresh] = record->watchedLeaves.try_emplace(identity, Record::LeafWatch{weakNode, {}});
    if (!fresh)
      return false;
    auto &revokers = entry->second.revoke;
    auto changed = [weak](auto &&, auto &&) {
      if (auto r = weak.lock(); r && !stopping) {
        try {
          Refresh(r);
        } catch (...) {
          Wh_Log(L"Tray glyph update: %08X", winrt::to_hresult());
        }
        // A native glyph change can precede realization of transition branches.
        r->glyphScanPending = true;
      }
    };
    auto watch = [&](X::DependencyProperty const &property) {
      auto token = node.RegisterPropertyChangedCallback(property, changed);
      try {
        revokers.push_back([weakNode, property, token] {
          if (auto leaf = weakNode.get())
            leaf.UnregisterPropertyChangedCallback(property, token);
        });
      } catch (...) {
        node.UnregisterPropertyChangedCallback(property, token);
        throw;
      }
    };
    try {
      watch(text ? C::TextBlock::TextProperty() : C::FontIcon::GlyphProperty());
      watch(text ? C::TextBlock::ForegroundProperty() : C::IconElement::ForegroundProperty());
      watch(text ? C::TextBlock::FontSizeProperty() : C::FontIcon::FontSizeProperty());
      auto unloaded = node.Unloaded([weak](auto &&, auto &&) {
        if (auto r = weak.lock())
          r->glyphScanPending = true;
      });
      try {
        revokers.push_back([weakNode, unloaded] {
          if (auto leaf = weakNode.get())
            leaf.Unloaded(unloaded);
        });
      } catch (...) {
        node.Unloaded(unloaded);
        throw;
      }
    } catch (...) {
      record->leafWatchesFailed = true; // Keep discovery polling as a fallback.
      Wh_Log(L"Tray glyph watch unavailable: %08X", winrt::to_hresult());
    }
    return false;
  });
  // An unloaded leaf can remain alive in Windows' template cache. Remove our
  // delegates while it is still reachable, then forget its weak bookkeeping.
  for (auto it = record->watchedLeaves.begin(); it != record->watchedLeaves.end();) {
    if (present.contains(it->first)) {
      ++it;
      continue;
    }
    for (auto &revoke : it->second.revoke)
      revoke();
    it = record->watchedLeaves.erase(it);
  }
}
} // namespace native::tray




namespace native::tray {
inline UINT trayButtonsMessage = RegisterWindowMessageW(L"Windhawk.Refined.TrayButtons.1");
inline constexpr PCWSTR buttonOrderKey = L"trayButtonOrder";
struct TrayPanel {
  HWND window = nullptr;
  PanelPage page = PanelPage::Closed;
};
inline TrayPanel CurrentPanel(HWND taskbar);
inline bool SoundShortcutAvailable();
inline void CancelPendingQuick();

// OmniButton resets to Normal when a flyout closes, even if the pointer
// hasn't moved. Only restore hover when the taskbar actually owns the hit.
inline bool TrayPointerOver(HWND bar, X::FrameworkElement const &button) {
  POINT pt{};
  if (!button.IsLoaded() || !GetCursorPos(&pt) ||
      GetAncestor(WindowFromPoint(pt), GA_ROOT) != bar || !ScreenToClient(bar, &pt))
    return false;
  auto root = button.XamlRoot();
  if (!root)
    return false;
  auto p = button.TransformToVisual(nullptr).TransformPoint({0, 0});
  return InTrayButton(pt.x, pt.y, p.X, p.Y, button.ActualWidth(), button.ActualHeight(),
                      root.RasterizationScale());
}

inline X::VisualStateGroup TrayStates(C::Control const &button) {
  if (M::VisualTreeHelper::GetChildrenCount(button))
    if (auto root = M::VisualTreeHelper::GetChild(button, 0).try_as<X::FrameworkElement>())
      for (auto const &group : X::VisualStateManager::GetVisualStateGroups(root))
        if (group.Name() == L"CommonStates")
          return group;
  return nullptr;
}

// Keep each live OmniButton in the same XAML tree throughout a drag. During
// preview only translations change. A successful drop updates the grid once.
class ButtonStrip : public std::enable_shared_from_this<ButtonStrip> {
  struct Cell {
    TrayPart part;
    C::ItemsControl button;
    M::TranslateTransform shift;
    ButtonSlide slide;
    double origin = 0, size = 0;
    X::VisualStateGroup states{nullptr};
  };
  C::Grid grid_;
  std::vector<Cell> cells_;
  ButtonOrder order_ = defaultOrder;
  ButtonDrag drag_;
  TrayPart lifted_ = TrayPart::None;
  HWND taskbar_ = nullptr;
  bool vertical_ = false, animate_ = true;
  double extent_ = 0;
  uint32_t pointer_ = 0;
  ULONGLONG suppressUntil_ = 0;
  ULONGLONG releasedAt_ = 0;
  TrayPress press_;
  PanelPage closing_ = PanelPage::Closed;
  SoundLaunch soundLaunch_;
  void LaunchSound();
  void ReleaseSoundClick(TrayPress const &press);
  bool restorePress_ = false;
  winrt::event_token frame_{};
  Journal handlers_;
  PanelPage page_ = PanelPage::Closed;
  TrayPart selected_ = TrayPart::None;
  TraySelection selection_;
  X::DispatcherTimer settle_;
  TrayPart languageHover_ = TrayPart::None;
  Journal stateHandlers_;

  // OmniButton already defines checked variants for normal, hover and press.
  // Keep the shell's pointer feedback while selecting just the active page.
  void SyncState(TrayPart part, C::ItemsControl const &button, X::VisualStateGroup const &group) {
    auto state = group.CurrentState();
    if (!state || stopping)
      return;
    auto name = state.Name();
    bool active = selected_ == part;
    bool nativeActive = active && (part == TrayPart::Sound || part == TrayPart::Network);
    PCWSTR target = nullptr;
    if (name == L"Normal" || name == L"Checked" || name == L"PointerOver" || name == L"CheckedPointerOver") {
      // InputSwitch may have supplied the hover without a corresponding
      // XAML PointerExited. Never turn a stale CheckedPointerOver into hover.
      bool over = !drag_.active && button.IsEnabled() &&
                  (languageHover_ == part || TrayPointerOver(taskbar_, button));
      // IconView resets to Normal on repeat presses. A nested state change
      // can be overwritten by the same transition. Finish it before rendering.
      if (nativeActive && name == L"Normal" && over && drag_.source >= 0 &&
          press_.dismiss == page_) {
        restorePress_ = true;
        return;
      }
      target = active ? (over ? L"CheckedPointerOver" : L"Checked")
                      : (over ? L"PointerOver" : L"Normal");
    } else if (name == L"Pressed" || name == L"CheckedPressed")
      target = active && !nativeActive ? L"CheckedPressed" : L"Pressed";
    if (target && name != target) {
      bool restore = nativeActive && name == L"Normal";
      X::VisualStateManager::GoToState(button, target, !restore);
    }
  }
  void Select(TrayPart part) {
    if (selected_ == part)
      return;
    auto old = std::exchange(selected_, part);
    for (auto const &cell : cells_)
      if (cell.states && (cell.part == old || cell.part == part))
        SyncState(cell.part, cell.button, cell.states);
  }
  void BindStates() {
    stateHandlers_.Restore();
    for (auto &cell : cells_) {
      auto button = cell.button;
      cell.states = TrayStates(button);
      if (auto group = cell.states) {
        auto token = group.CurrentStateChanged(
            [weak = weak_from_this(), part = cell.part](auto const &, auto const &) {
              try {
                if (auto self = weak.lock())
                  for (auto const &cell : self->cells_)
                    if (cell.part == part && cell.states)
                      self->SyncState(part, cell.button, cell.states);
              } catch (...) {
                Wh_Log(L"Tray button state: %08X", winrt::to_hresult());
              }
            });
        stateHandlers_.undo.push_back([group, token] { group.CurrentStateChanged(token); });
        SyncState(cell.part, button, group);
      }
    }
  }

  void Arrange(ButtonOrder order) {
    order_ = order;
    auto rank = [&](TrayPart p) { return std::find(order.begin(), order.end(), p); };
    std::sort(cells_.begin(), cells_.end(),
              [&](auto const &a, auto const &b) { return rank(a.part) < rank(b.part); });
    int index = 0;
    for (auto const &cell : cells_) {
      if (vertical_)
        C::Grid::SetRow(cell.button, index++);
      else
        C::Grid::SetColumn(cell.button, index++);
    }
  }

  bool Measure(bool reset) {
    extent_ = 0;
    for (auto &cell : cells_) {
      cell.origin = extent_;
      cell.size = vertical_ ? cell.button.ActualHeight() : cell.button.ActualWidth();
      if (!(cell.size > 0))
        return false;
      if (reset)
        cell.slide.Reset(extent_);
      extent_ += cell.size;
    }
    return true;
  }

  int Slot(double axis) const {
    for (size_t i = 0; i < cells_.size(); ++i)
      if (axis < cells_[i].origin + cells_[i].size)
        return static_cast<int>(i);
    return static_cast<int>(cells_.size()) - 1;
  }

  void StopFrames() noexcept {
    auto token = std::exchange(frame_, {});
    if (token.value)
      try {
        M::CompositionTarget::Rendering(token);
      } catch (...) {
      }
  }
  void Reset() noexcept {
    if (drag_.active || press_.directSound)
      suppressUntil_ = GetTickCount64() + 250;
    drag_ = {};
    press_ = {};
    closing_ = PanelPage::Closed;
    soundLaunch_ = {};
    restorePress_ = false;
    selection_ = {};
    lifted_ = TrayPart::None;
    StopFrames();
    for (auto &cell : cells_)
      try {
        cell.shift.X(0);
        cell.shift.Y(0);
        C::Canvas::SetZIndex(cell.button, 0);
      } catch (...) {
      }
  }

  void Paint() {
    // Match HaloBattery: short follow, slightly slower neighbors, then settle.
    const double now = std::chrono::duration<double, std::milli>(
                           std::chrono::steady_clock::now().time_since_epoch()).count();
    double width = drag_.active ? cells_[drag_.source].size : 0.;
    bool moving = false;
    for (int i = 0; i < static_cast<int>(cells_.size()); ++i) {
      auto &cell = cells_[i];
      bool lifted = lifted_ == cell.part;
      double ms = lifted ? (drag_.active ? 54. : 130.) : 165.;
      double to = drag_.Preview(i, cell.origin, width, extent_);
      moving |= cell.slide.Move(now, to, animate_ ? ms : 0.);
      double delta = cell.slide.position - cell.origin;
      if (vertical_)
        cell.shift.Y(delta);
      else
        cell.shift.X(delta);
    }
    if (!moving && drag_.source < 0) {
      for (auto &cell : cells_)
        if (cell.part == lifted_)
          C::Canvas::SetZIndex(cell.button, 0);
      lifted_ = TrayPart::None;
      StopFrames();
    }
  }

  void Finish(bool drop) {
    auto drag = std::exchange(drag_, {});
    bool pending = std::exchange(restorePress_, false);
    if (!drop || drag.active)
      selection_ = {};
    auto press = std::exchange(press_, {});
    if (drop && !drag.active && !press.dismissed &&
        (press.directSound || press.dismiss == PanelPage::Quick))
      closing_ = press.dismiss;
    if (press.directSound || (press.dismissed && drop))
      suppressUntil_ = GetTickCount64() + 250;
    if (pending && !drag.active && drag.source >= 0) {
      auto const &cell = cells_[drag.source];
      if (cell.states)
        SyncState(cell.part, cell.button, cell.states);
    }
    if (drag.active) {
      suppressUntil_ = GetTickCount64() + 250;
      if (drop && drag.source != drag.target) {
        auto order = MoveButton(order_, cells_[drag.source].part, cells_[drag.target].part);
        if (Wh_SetIntValue(buttonOrderKey, EncodeOrder(order))) {
          Arrange(order);
          Measure(false);
          for (HWND window : Taskbars())
            if (window != taskbar_)
              PostMessageW(window, trayButtonsMessage, 0, 0);
        } else {
          Wh_Log(L"Unable to save tray button order");
        }
      }
    }
    Paint();
  }

  void Render() {
    if (stopping || !grid_.IsLoaded()) {
      Reset();
      return;
    }
    if (drag_.source >= 0) {
      // Input state can change before XAML dispatches PointerReleased. Allow
      // the routed event to commit, even if a frame runs first. Only use
      // asynchronous button state to recover from a missing release.
      int key = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
      auto now = GetTickCount64();
      if (GetAsyncKeyState(key) < 0)
        releasedAt_ = 0;
      else if (!releasedAt_)
        releasedAt_ = now;
      if (GetAsyncKeyState(VK_ESCAPE) < 0 || (releasedAt_ && now - releasedAt_ >= 120)) {
        Finish(false);
        return;
      }
      if (std::exchange(restorePress_, false) && !releasedAt_ && !drag_.active) {
        auto const &cell = cells_[drag_.source];
        if (cell.part == selected_ && TrayPointerOver(taskbar_, cell.button))
          X::VisualStateManager::GoToState(cell.button, L"Pressed", false);
      }
    }
    Paint();
  }

  void Start(int slot, double axis, uint32_t pointer) {
    auto part = cells_[slot].part;
    // A newer press wins even if the old window hides before button-up.
    CancelPendingQuick();
    // XAML can turn the second tap into DoubleTapped. Use the paired mouse
    // events for Sound, and sample the real window before it loses focus.
    bool sound = part == TrayPart::Sound && SettingsSnapshot().quickSoundAccess &&
                 SoundShortcutAvailable();
    auto page = sound || part == TrayPart::Quick ? CurrentPanel(taskbar_).page : page_;
    if (sound)
      page = soundLaunch_.Press(page, GetTickCount64());
    press_.Begin(part, page, sound, std::exchange(closing_, PanelPage::Closed));
    // The old panel starts closing on down, before Tapped runs on up.
    Request(cells_[slot].part);
    drag_ = {slot, slot, axis};
    pointer_ = pointer;
    releasedAt_ = 0;
    animate_ = winrt::Windows::UI::ViewManagement::UISettings().AnimationsEnabled();
    if (!frame_.value)
      frame_ = M::CompositionTarget::Rendering([weak = weak_from_this()](auto &&, auto &&) {
        if (auto self = weak.lock())
          try {
            self->Render();
          } catch (...) {
            self->Reset();
          }
      });
  }

  void Pointer(X::RoutedEvent const &event, X::Input::PointerRoutedEventArgs const &args) {
    if (stopping || args.Pointer().PointerDeviceType() != winrt::Windows::Devices::Input::PointerDeviceType::Mouse)
      return;
    bool down = event == X::UIElement::PointerPressedEvent();
    if (!down && (drag_.source < 0 || args.Pointer().PointerId() != pointer_))
      return;
    auto point = args.GetCurrentPoint(grid_);
    auto pos = point.Position();
    double axis = vertical_ ? pos.Y : pos.X;
    double cross = vertical_ ? pos.X : pos.Y;
    if (down) {
      if (drag_.source >= 0)
        Finish(false);
      suppressUntil_ = 0;
      if (point.Properties().PointerUpdateKind() != winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed)
        return;
      if (Measure(!frame_.value) && axis >= 0 && axis < extent_)
        Start(Slot(axis), axis, args.Pointer().PointerId());
      return;
    }
    if (event == X::UIElement::PointerCanceledEvent() || GetAsyncKeyState(VK_ESCAPE) < 0 ||
        axis < 0 || axis >= extent_ || cross < 0 ||
        cross >= (vertical_ ? grid_.ActualWidth() : grid_.ActualHeight())) {
      Finish(false);
      return;
    }
    bool wasActive = drag_.active;
    drag_.Move(axis, Slot(axis));
    if (!wasActive && drag_.active) {
      lifted_ = cells_[drag_.source].part;
      for (auto &cell : cells_)
        C::Canvas::SetZIndex(cell.button, cell.part == lifted_ ? 1 : 0);
      // A child Button may already own capture. Its routed events bubble up
      // to us as well, so no takeover is required if this call returns false.
      if (point.Properties().IsLeftButtonPressed())
        grid_.CapturePointer(args.Pointer());
    }
    if (drag_.active)
      args.Handled(true);
    if (event == X::UIElement::PointerReleasedEvent()) {
      bool drop = !point.Properties().IsLeftButtonPressed();
      bool sound = press_.ReleaseSound(drop, drag_.active, Slot(axis) == drag_.source);
      auto press = press_;
      Finish(drop);
      if (sound) {
        args.Handled(true);
        ReleaseSoundClick(press);
      }
    } else if (drag_.active)
      Paint();
  }

public:
  ~ButtonStrip() { StopFrames(); }
  HWND Taskbar() const { return taskbar_; }
  TrayPart HitTest(POINT screen) const {
    auto root = grid_.XamlRoot();
    if (!root || !grid_.IsLoaded() || !ScreenToClient(taskbar_, &screen))
      return TrayPart::None;
    auto scale = root.RasterizationScale();
    for (auto const &cell : cells_) {
      auto const &button = cell.button;
      if (!button.IsEnabled() || button.Visibility() != X::Visibility::Visible)
        continue;
      auto pos = button.TransformToVisual(nullptr).TransformPoint({0, 0});
      if (InTrayButton(screen.x, screen.y, pos.X, pos.Y, button.ActualWidth(),
                       button.ActualHeight(), scale))
        return cell.part;
    }
    return TrayPart::None;
  }
  C::Control ControlFor(TrayPart part) const {
    for (auto const &cell : cells_)
      if (cell.part == part)
        return cell.button;
    return nullptr;
  }
  void Request(TrayPart part) {
    if (part != TrayPart::Sound)
      soundLaunch_ = {};
    // A timer started for an intermediate page belongs to the old request.
    bool settling = settle_.IsEnabled();
    bool release = selection_.Request(part, GetTickCount64(), selected_);
    if (!release && !settling && part != TrayPart::Outside)
      return;
    // Start the native fade on pointer-down. Keep page_ intact for tap
    // routing, and recover the real selection if the switch is cancelled.
    settle_.Stop();
    settle_.Interval(std::chrono::milliseconds(900));
    settle_.Start();
    if (part == TrayPart::Outside)
      SetLanguageHover(TrayPart::None);
    Select(TrayPart::None);
  }
  void SetActive(PanelPage page, bool hidden) {
    if (soundLaunch_.Changed(page, hidden, GetTickCount64()) &&
        GetForegroundWindow() == taskbar_ && GetAsyncKeyState(VK_ESCAPE) >= 0)
      LaunchSound();
    if (hidden || page != closing_)
      closing_ = PanelPage::Closed;
    if (page_ == page && selection_.requested != TrayPart::Outside)
      return;
    page_ = page;
    press_.Changed(page);
    if (selection_.Defer(page, GetTickCount64(), hidden)) {
      if (selection_.requested == TrayPart::Outside)
        return;
      settle_.Stop();
      settle_.Interval(std::chrono::milliseconds(160));
      Select(TrayPart::None);
      settle_.Start();
    } else {
      settle_.Stop();
      Select(ActiveButton(page));
    }
  }
  // The input switcher covers the taskbar, so XAML receives no PointerEntered
  // or PointerExited. Use the same OmniButton states as a real mouse hover.
  void SetLanguageHover(TrayPart part) {
    if (languageHover_ == part)
      return;
    auto old = std::exchange(languageHover_, part);
    for (auto const &cell : cells_) {
      if ((cell.part != old && cell.part != part) || !cell.states || !cell.button.IsEnabled())
        continue;
      bool over = cell.part == part;
      auto target = cell.part == selected_ ? (over ? L"CheckedPointerOver" : L"Checked")
                                           : (over ? L"PointerOver" : L"Normal");
      X::VisualStateManager::GoToState(cell.button, target, true);
    }
  }
  bool SuppressClick() const {
    return drag_.active || press_.directSound || press_.dismissed || GetTickCount64() < suppressUntil_;
  }
  bool ReopeningQuick() const { return press_.reopening && !press_.directSound; }
  C::Grid Grid() const { return grid_; }

  void Add(TrayPart part, C::ItemsControl const &button) {
    Cell cell{part, button, M::TranslateTransform{}, {}};
    cell.button.RenderTransform(cell.shift);
    cells_.push_back(std::move(cell));
  }

  void Reload() {
    auto order = DecodeOrder(Wh_GetIntValue(buttonOrderKey, 0));
    if (order != order_) {
      Reset();
      Arrange(order);
    }
  }

  void Attach(HWND taskbar, bool vertical) {
    taskbar_ = taskbar;
    vertical_ = vertical;
    // The requested page wins immediately. Reconcile a different page only
    // if it persists (e.g. the shell fell back to the main panel).
    auto settled = settle_.Tick([weak = weak_from_this()](auto const &, auto const &) {
      if (auto self = weak.lock())
        try {
          self->settle_.Stop();
          self->selection_ = {};
          if (!stopping)
            self->Select(ActiveButton(self->page_));
        } catch (...) {
          Wh_Log(L"Tray selection: %08X", winrt::to_hresult());
        }
    });
    handlers_.undo.push_back([timer = settle_, settled] {
      timer.Stop();
      timer.Tick(settled);
    });
    grid_.Name(L"RefinedTrayButtons");
    for (size_t i = 0; i < cells_.size(); ++i) {
      if (vertical) {
        C::RowDefinition row;
        row.Height(X::GridLengthHelper::Auto());
        grid_.RowDefinitions().Append(row);
      } else {
        C::ColumnDefinition column;
        column.Width(X::GridLengthHelper::Auto());
        grid_.ColumnDefinitions().Append(column);
      }
    }
    Arrange(DecodeOrder(Wh_GetIntValue(buttonOrderKey, 0)));
    for (auto const &cell : cells_)
      grid_.Children().Append(cell.button);

    auto loaded = grid_.Loaded([weak = weak_from_this()](auto const &, auto const &) {
      try {
        if (auto self = weak.lock(); self && !stopping)
          self->BindStates();
      } catch (...) {
        Wh_Log(L"Bind tray states: %08X", winrt::to_hresult());
      }
    });
    handlers_.undo.push_back([grid = grid_, loaded] { grid.Loaded(loaded); });

    // ShellHost loses activation before Explorer receives the press. Publish
    // the actual hovered button, including its current position after a drag.
    for (auto const &cell : cells_) {
      if (cell.part != TrayPart::Sound)
        continue;
      auto button = cell.button;
      auto enter = button.PointerEntered([taskbar](auto const &sender, auto const &args) {
        RemovePropW(taskbar, traySoundBounds);
        try {
          if (stopping || args.Pointer().PointerDeviceType() != winrt::Windows::Devices::Input::PointerDeviceType::Mouse)
            return;
          auto element = sender.template as<X::FrameworkElement>();
          auto pos = element.TransformToVisual(nullptr).TransformPoint({0, 0});
          auto scale = element.XamlRoot().RasterizationScale();
          auto bounds = SoundBounds(std::lround(pos.X * scale), std::lround(pos.Y * scale),
                                    std::lround((pos.X + element.ActualWidth()) * scale),
                                    std::lround((pos.Y + element.ActualHeight()) * scale));
          if (bounds)
            SetPropW(taskbar, traySoundBounds, reinterpret_cast<HANDLE>(bounds));
        } catch (...) {
          // A disappearing button uses the shell's regular dismissal.
        }
      });
      handlers_.undo.push_back([button, enter, taskbar] {
        RemovePropW(taskbar, traySoundBounds);
        button.PointerEntered(enter);
      });
      auto exit = button.PointerExited([taskbar](auto const &, auto const &) {
        RemovePropW(taskbar, traySoundBounds);
      });
      handlers_.undo.push_back([button, exit] { button.PointerExited(exit); });
    }

    for (auto event : {X::UIElement::PointerPressedEvent(), X::UIElement::PointerMovedEvent(),
                       X::UIElement::PointerReleasedEvent(), X::UIElement::PointerCanceledEvent()}) {
      auto handler = winrt::box_value(X::Input::PointerEventHandler(
          [weak = weak_from_this(), event](auto const &, auto const &args) {
            if (auto self = weak.lock())
              try {
                self->Pointer(event, args);
              } catch (...) {
                self->Reset();
                Wh_Log(L"Tray reorder: %08X", winrt::to_hresult());
              }
          }));
      handlers_.undo.push_back([grid = grid_, event, handler] { grid.RemoveHandler(event, handler); });
      grid_.AddHandler(event, handler, true);
    }
  }
};
} // namespace native::tray




namespace native::tray {
// An active Win32 tracking tip on the child widget is outside the XAML tree.
// Cold hovers and independent XAML hover sequences stay with the shell.
class TrayTipHandoff : public std::enable_shared_from_this<TrayTipHandoff> {
  static constexpr ULONGLONG handoffMs = 400;
  static constexpr ULONGLONG checkMs = 50;
  static constexpr ULONGLONG graceMs = 250;
  HWND bar_;
  X::DispatcherTimer timer_;
  winrt::event_token tick_{};
  winrt::weak_ref<X::FrameworkElement> anchor_;
  winrt::weak_ref<C::ToolTip> tip_;
  ULONGLONG due_ = 0, expires_ = 0, lastWarmTip_ = 0;
  bool opened_ = false, setTarget_ = false;

  HWND Widget() const {
    return FindWindowExW(bar_, nullptr, L"HaloBattery.OneRing", nullptr);
  }

  static bool HasWidgetTip(HWND widget) {
    DWORD thread = widget ? GetWindowThreadProcessId(widget, nullptr) : 0;
    if (!thread)
      return false;
    // HaloBattery can own its tracking tip via a hidden OneRing window
    // on the widget's UI thread, distinct from the visible child of the bar.
    bool found = false;
    EnumThreadWindows(thread, [](HWND tip, LPARAM param) -> BOOL {
      if (!IsWindowVisible(tip))
        return TRUE;
      wchar_t name[64]{};
      if (!GetClassNameW(tip, name, ARRAYSIZE(name)) || lstrcmpiW(name, L"tooltips_class32"))
        return TRUE;
      HWND owner = GetWindow(tip, GW_OWNER);
      if (!owner || GetWindowThreadProcessId(owner, nullptr) != GetWindowThreadProcessId(tip, nullptr) ||
          !GetClassNameW(owner, name, ARRAYSIZE(name)) || wcscmp(name, L"HaloBattery.OneRing"))
        return TRUE;
      BYTE alpha = 0;
      if (!GetLayeredWindowAttributes(tip, nullptr, &alpha, nullptr) || !alpha)
        return TRUE;
      *reinterpret_cast<bool *>(param) = true;
      return FALSE;
    }, reinterpret_cast<LPARAM>(&found));
    return found;
  }

  void Clear(bool returning = false) {
    timer_.Stop();
    auto tip = tip_.get();
    auto anchor = anchor_.get();
    bool close = opened_ || returning;
    bool reset = setTarget_;
    due_ = expires_ = 0;
    opened_ = setTarget_ = false;
    tip_ = {};
    anchor_ = {};
    if (tip && close && tip.IsOpen())
      tip.IsOpen(false);
    if (tip && reset && anchor && tip.PlacementTarget() == anchor)
      tip.ClearValue(C::ToolTip::PlacementTargetProperty());
  }

  void Schedule(ULONGLONG ms) {
    timer_.Stop();
    timer_.Interval(std::chrono::milliseconds(ms));
    timer_.Start();
  }

  void Check() {
    auto tip = tip_.get();
    auto anchor = anchor_.get();
    POINT pt{};
    auto now = GetTickCount64();
    if (stopping || !tip || !anchor || !anchor.IsLoaded() || !GetCursorPos(&pt) || now >= expires_ ||
        GetKeyState(VK_LBUTTON) < 0 || GetKeyState(VK_RBUTTON) < 0)
      return Clear();
    HWND hit = WindowFromPoint(pt);
    if (!TrayPointerOver(bar_, anchor))
      return Clear(hit && hit == Widget());
    // Do not quantize the first frame to the hover watchdog's polling period.
    if (due_) {
      if (now < due_)
        return Schedule(due_ - now);
      Schedule(checkMs);
    }
    if (tip.IsOpen()) {
      due_ = 0;
      // IsOpen(true) doesn't arm ToolTipService's short delay for the next
      // button. Keep this chain warm only while our tip is actually visible.
      if (opened_)
        lastWarmTip_ = now;
    } else if (opened_) {
      return Clear();
    } else if (due_ && now >= due_) {
      due_ = 0;
      HWND widget = Widget();
      if (widget && !HasWidgetTip(widget) && tip.Content()) {
        if (!tip.PlacementTarget()) {
          if (tip.ReadLocalValue(C::ToolTip::PlacementTargetProperty()) != X::DependencyProperty::UnsetValue())
            return Clear();
          tip.PlacementTarget(anchor);
          setTarget_ = true;
        }
        opened_ = true;
        tip.IsOpen(true);
        if (tip.IsOpen())
          lastWarmTip_ = now;
      }
    }
  }

  void Hover(X::Input::PointerRoutedEventArgs const &args) {
    if (stopping || args.Pointer().IsInContact() ||
        args.Pointer().PointerDeviceType() != winrt::Windows::Devices::Input::PointerDeviceType::Mouse)
      return Clear();
    auto node = args.OriginalSource().try_as<X::DependencyObject>();
    while (node) {
      if (auto anchor = node.try_as<X::FrameworkElement>()) {
        if (auto tip = C::ToolTipService::GetToolTip(anchor).try_as<C::ToolTip>()) {
          if (tip == tip_.get())
            return;
          Clear();
          HWND widget = Widget();
          if (!widget)
            return;
          auto now = GetTickCount64();
          if (HasWidgetTip(widget))
            lastWarmTip_ = now;
          if (lastWarmTip_ && now - lastWarmTip_ < graceMs)
            due_ = now + handoffMs;
          anchor_ = winrt::make_weak(anchor);
          tip_ = winrt::make_weak(tip);
          expires_ = now + 7000;
          Schedule(due_ ? handoffMs : checkMs);
          return;
        }
      }
      node = M::VisualTreeHelper::GetParent(node);
    }
    Clear();
  }

public:
  explicit TrayTipHandoff(HWND bar) : bar_(bar) {}
  static void Attach(HWND bar, C::StackPanel const &panel, Journal &changes) {
    auto self = std::make_shared<TrayTipHandoff>(bar);
    auto weak = self->weak_from_this();
    self->tick_ = self->timer_.Tick([weak](auto const &, auto const &) {
      if (auto p = weak.lock())
        try {
          p->Check();
        } catch (...) {
          Wh_Log(L"Tray tip check: %08X", winrt::to_hresult());
          try { p->Clear(); } catch (...) {}
        }
    });
    changes.undo.push_back([self] {
      self->timer_.Tick(self->tick_);
      self->Clear();
    });
    for (auto event : {X::UIElement::PointerMovedEvent(), X::UIElement::PointerPressedEvent(),
                       X::UIElement::PointerCanceledEvent()}) {
      auto handler = winrt::box_value(X::Input::PointerEventHandler(
          [weak, event](auto const &, X::Input::PointerRoutedEventArgs const &args) {
            if (auto p = weak.lock())
              try {
                if (event == X::UIElement::PointerMovedEvent())
                  p->Hover(args);
                else {
                  p->lastWarmTip_ = 0;
                  p->Clear();
                }
              } catch (...) {
                Wh_Log(L"Tray tip handoff: %08X", winrt::to_hresult());
              }
          }));
      changes.undo.push_back([panel, event, handler] { panel.RemoveHandler(event, handler); });
      panel.AddHandler(event, handler, true);
    }
  }
};
} // namespace native::tray

namespace native::tray {
inline bool EnsurePulse(HWND window);
inline void ReleaseSplitIcons(X::FrameworkElement const &button);
inline void WatchLanguagePanel(HWND taskbar, C::StackPanel const &panel, Journal &changes);
inline void DismissLanguageOnPress(HWND overlay);

inline TrayPart TrayPartOf(X::FrameworkElement const &icon) {
  for (auto node = icon; node; node = Parent(node)) {
    auto name = node.Name();
    if (name == L"ControlCenterButton")
      return TrayPart::Combined;
    if (name == L"RefinedTrayNetwork")
      return TrayPart::Network;
    if (name == L"RefinedTraySound")
      return TrayPart::Sound;
    if (name == L"RefinedTrayBattery")
      return TrayPart::Battery;
  }
  return TrayPart::None;
}

inline bool LaunchTrayUri(PCWSTR uri) {
  SHELLEXECUTEINFOW info{sizeof(info)};
  info.fMask = SEE_MASK_FLAG_NO_UI;
  info.lpVerb = L"open";
  info.lpFile = uri;
  info.nShow = SW_SHOWNORMAL;
  return ShellExecuteExW(&info);
}

// ShellExecute doesn't expose STARTF_FORCEOFFFEEDBACK. Only use the direct
// route when Windows registers ShellHost for ms-controlcenter. Never execute
// a command read from the registry.
inline bool OpenTrayFlyout(PCWSTR uri) {
  wchar_t directory[MAX_PATH];
  auto length = GetSystemDirectoryW(directory, ARRAYSIZE(directory));
  if (!length || length >= ARRAYSIZE(directory))
    return false;
  auto host = std::wstring(directory, length) + L"\\ShellHost.exe";
  wchar_t handler[MAX_PATH + 32];
  DWORD bytes = sizeof(handler);
  if (RegGetValueW(HKEY_CLASSES_ROOT, L"ms-controlcenter\\shell\\open\\command", nullptr,
                   RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, handler, &bytes) != ERROR_SUCCESS ||
      _wcsicmp(handler, (host + L" url=%1").c_str()) != 0)
    return false;

  auto command = L"\"" + host + L"\" url=" + uri;
  STARTUPINFOW startup{sizeof(startup)};
  startup.dwFlags = STARTF_FORCEOFFFEEDBACK;
  PROCESS_INFORMATION process{};
  if (!CreateProcessW(host.c_str(), command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr,
                      &startup, &process))
    return false;
  CloseHandle(process.hThread);
  CloseHandle(process.hProcess);
  return true;
}

inline bool ActivateTrayPart(TrayPart part) {
  if (stopping)
    return false;
  switch (part) {
  case TrayPart::Bluetooth:
    return OpenTrayFlyout(L"ms-controlcenter:bluetooth") ||
           LaunchTrayUri(L"ms-controlcenter:bluetooth") ||
           LaunchTrayUri(L"ms-actioncenter:controlcenter/bluetooth");
  case TrayPart::Network:
    return OpenTrayFlyout(L"ms-controlcenter:wifi") || LaunchTrayUri(L"ms-availablenetworks:");
  case TrayPart::Battery:
    return LaunchTrayUri(L"ms-settings:powersleep");
  case TrayPart::Quick:
    return OpenTrayFlyout(L"ms-controlcenter:") || LaunchTrayUri(L"ms-controlcenter:") ||
           LaunchTrayUri(L"ms-actioncenter:controlcenter");
  default:
    return false;
  }
}

inline TrayPanel CurrentPanel(HWND taskbar) {
  auto monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONULL);
  if (!monitor)
    return {};
  for (HWND window = nullptr;
       (window = FindWindowExW(nullptr, window, L"ControlCenterWindow", nullptr));) {
    auto kind = reinterpret_cast<UINT_PTR>(GetPropW(window, trayPageProperty));
    if (kind && kind <= static_cast<UINT_PTR>(PanelPage::Other) && WindowShown(window) &&
        MonitorFromWindow(window, MONITOR_DEFAULTTONULL) == monitor)
      return {window, static_cast<PanelPage>(kind)};
  }
  return {};
}

// The shell treats the root URI as a toggle even when an L2 page is open.
// In that case wait for the real hide event before requesting the root.
// A different tray action cancels the request. Never block the taskbar.
struct PendingQuick {
  HWND taskbar = nullptr, panel = nullptr;
  ULONGLONG until = 0;
  QuickReopen reopen;
};
inline thread_local PendingQuick pendingQuick;
inline void CancelPendingQuick() { pendingQuick = {}; }
inline void RequestTraySelection(HWND taskbar, TrayPart part);

inline bool ClickTrayPart(HWND taskbar, TrayPart part, bool reopening = false) {
  CancelPendingQuick();
  if (stopping)
    return false;
  auto current = CurrentPanel(taskbar);
  auto action = ActionFor(part, current.page, reopening);
  // Includes keyboard activation and presses forwarded from the input switcher.
  RequestTraySelection(taskbar, part);
  if (action == PanelAction::Open)
    return ActivateTrayPart(part);
  if (action == PanelAction::WaitForQuickHide) {
    // During a cold opening the outgoing root can outlive two full clicks.
    // Toggling it again before the hide event loses the last activation.
    pendingQuick = {taskbar, current.window, GetTickCount64() + 450, {}};
    return true;
  }
  if (action == PanelAction::SwitchToQuick)
    pendingQuick = {taskbar, current.window, GetTickCount64() + 1200, {}};
  if (ActivateTrayPart(TrayPart::Quick))
    return true;
  pendingQuick = {};
  return false;
}

// The shell already owns the live IconViewModels, including their tooltips,
// commands and layered glyphs. Feed each one through its own instance of the
// shell's data template. Never mutate the shell's collection or move its views.
struct TrayModels {
  IInspectable network{nullptr}, volume{nullptr}, battery{nullptr};
  C::ToolTip tooltip{nullptr};
  double glyph = 16;

  bool Read(C::ItemsControl const &group) {
    auto items = group.Items();
    if (items.Size() < 2 || items.Size() > 3 || !group.ItemTemplate() || !group.Style())
      return false;
    for (auto const &model : items) {
      auto icon = tray::Find(group, [&](auto const &element) {
        return element.DataContext() == model && Class(element) == L"SystemTray.IconView";
      });
      if (!icon)
        return false;
      if (!tooltip)
        tooltip = C::ToolTipService::GetToolTip(icon).try_as<C::ToolTip>();
      if (auto leaf = tray::Find(icon, VolumeLeaf)) {
        if (volume)
          return false;
        volume = model;
        double size = LeafSize(leaf);
        if (size >= 10 && size <= 32)
          glyph = size;
      } else if (tray::Find(icon, [](auto const &node) {
                   return Class(node) == L"SystemTray.BatteryIconContent";
                 })) {
        if (battery)
          return false;
        battery = model;
      } else if (tray::Find(icon, [](auto const &node) {
                   auto code = LeafCode(node);
                   return NetworkLeaf(node) || Class(node) == L"SystemTray.NetworkIconContent" ||
                          code == 0xe701 || (code >= 0xe870 && code <= 0xe874) ||
                          (code >= 0xec3c && code <= 0xec3f);
                 })) {
        if (network)
          return false;
        network = model;
      } else {
        return false;
      }
    }
    return network && volume;
  }
};

// TextIconContent and its ContainerGrid also anchor the native tooltip.
// Scale only the centered drawing layers so the anchor stays full height.
inline void FitTrayGlyphLayers(X::FrameworkElement const &glyph, double scale, Journal *undo = nullptr) {
  tray::Find(glyph, [&](X::FrameworkElement const &layer) {
    if (Class(layer) != L"SystemTray.AdaptiveTextBlock")
      return false;
    if (undo) {
      undo->Save(layer, X::UIElement::RenderTransformOriginProperty());
      undo->Save(layer, X::UIElement::RenderTransformProperty());
    }
    M::ScaleTransform fit;
    fit.ScaleX(scale);
    fit.ScaleY(scale);
    layer.RenderTransformOrigin({.5f, .5f});
    layer.RenderTransform(fit);
    return false;
  });
}

class SplitTray {
  C::ItemsControl original_{nullptr};
  C::StackPanel panel_{nullptr};
  C::ItemsPanelTemplate singleItem_{nullptr};
  std::shared_ptr<ButtonStrip> strip_ = std::make_shared<ButtonStrip>();
  Journal changes_;
  double slot_ = 32;
  bool vertical_ = false;
  double scale_ = 1.;
  winrt::weak_ref<C::Control> notificationButton_, overflowButton_, languageButton_;
  TrayPart nativeHover_ = TrayPart::None;
  Journal overflowHandlers_;
  winrt::weak_ref<X::FrameworkElement> overflowRoot_;
  struct HeldButton {
    HWND bar;
    HWND overlay;
    UINT_PTR timer;
    TrayPart part;
    C::Control button;
    Journal visual;
    bool firstFrame = true;

    ~HeldButton() {
      if (timer)
        KillTimer(bar, timer);
      visual.Restore();
      try {
        if (button && button.IsLoaded() && button.IsEnabled())
          X::VisualStateManager::GoToState(button, TrayPointerOver(bar, button) ? L"PointerOver" : L"Normal", true);
      } catch (...) {
      }
    }
  };
  std::unique_ptr<HeldButton> held_;
  std::shared_ptr<bool> changed_ = std::make_shared<bool>(false);

  C::ItemsControl Button(TrayPart part, PCWSTR name) {
    auto item = X::Markup::XamlReader::Load(
        LR"(<tray:OmniButton xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" xmlns:tray="using:SystemTray"/>)")
                    .as<C::ItemsControl>();
    item.Name(name);
    item.Style(original_.Style());
    item.Padding(original_.Padding());
    item.HorizontalContentAlignment(X::HorizontalAlignment::Stretch);
    item.VerticalContentAlignment(X::VerticalAlignment::Stretch);
    item.IsTabStop(false);
    if (vertical_)
      item.MinHeight(slot_);
    else
      item.MinWidth(slot_);
    item.ItemsPanel(singleItem_);
    strip_->Add(part, item);
    return item;
  }

  // Keep the native tap, context menu and tooltip on the full-size IconView.
  void Native(TrayPart part, PCWSTR name, IInspectable const &model) {
    auto button = Button(part, name);
    button.ItemTemplate(original_.ItemTemplate());
    button.Items().Append(model);
    if (part != TrayPart::Sound || sound::FittedGlyphSize(scale_) == 16.)
      return;
    auto token = button.Loaded([](IInspectable const &sender, auto const &) {
      try {
        auto host = sender.as<X::FrameworkElement>();
        auto glyph = tray::Find(host, [](auto const &e) {
          return Class(e) == L"SystemTray.TextIconContent";
        });
        if (glyph && !stopping)
          FitTrayGlyphLayers(glyph, FittedGlyphSize(host) / 16.);
      } catch (...) {
        Wh_Log(L"Tray glyph fit: %08X", winrt::to_hresult());
      }
    });
    changes_.undo.push_back([button, token] { button.Loaded(token); });
  }

  void ShortcutTip(C::Button const &button, PCWSTR label, C::ToolTip const &sample) {
    // Copy the taskbar's placement, never its live content or the IconView's
    // narrower bounds. Let ToolTipService handle hover timing and dismissal.
    C::ToolTip tip;
    tip.Content(winrt::box_value(label));
    if (sample) {
      tip.Placement(sample.Placement());
      tip.HorizontalOffset(sample.HorizontalOffset());
      tip.VerticalOffset(sample.VerticalOffset());
      if (auto style = sample.Style())
        tip.Style(style);
      tip.FontFamily(sample.FontFamily());
      tip.FontSize(sample.FontSize());
      tip.FontWeight(sample.FontWeight());
      tip.Padding(sample.Padding());
    } else if (vertical_) {
      tip.Placement(P::PlacementMode::Left);
      tip.HorizontalOffset(12);
    } else {
      tip.Placement(P::PlacementMode::Top);
      tip.VerticalOffset(12);
    }
    // Use the full hit target just like the native taskbar buttons.
    auto token = button.SizeChanged([tip](auto const &, X::SizeChangedEventArgs const &args) {
      try {
        auto size = args.NewSize();
        tip.PlacementRect(winrt::Windows::Foundation::Rect{0, 0, size.Width, size.Height});
      } catch (...) {
        Wh_Log(L"Tray tooltip bounds: %08X", winrt::to_hresult());
      }
    });
    changes_.undo.push_back([button, token] { button.SizeChanged(token); });
    C::ToolTipService::SetToolTip(button, tip);
  }

  void Shortcut(TrayPart part, PCWSTR name, PCWSTR label, X::FrameworkElement const &glyph,
                C::ToolTip const &sample) {
    auto host = Button(part, name);
    host.ItemTemplate(nullptr);
    host.ItemTemplateSelector(nullptr);
    // Use a real focusable button for keyboard and UI Automation. Only the
    // outer OmniButton draws the native hover and press visuals.
    C::Button button;
    button.Template(X::Markup::XamlReader::Load(
        LR"(<ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation" TargetType="Button"><Grid Background="Transparent"><ContentPresenter Content="{TemplateBinding Content}" HorizontalAlignment="Center" VerticalAlignment="Center"/></Grid></ControlTemplate>)")
                        .as<C::ControlTemplate>());
    button.MinHeight(0);
    button.MinWidth(0);
    button.Padding({});
    button.HorizontalAlignment(X::HorizontalAlignment::Stretch);
    button.VerticalAlignment(X::VerticalAlignment::Stretch);
    X::Automation::AutomationProperties::SetName(button, label);
    ShortcutTip(button, label, sample);
    glyph.IsHitTestVisible(false);
    button.Content(glyph);
    // The inner Button handles the press before OmniButton sees it.
    // Forward its state, including capture loss and keyboard activation.
    auto pressed = P::ButtonBase::IsPressedProperty();
    auto watch = button.RegisterPropertyChangedCallback(
        pressed, [weak = winrt::make_weak(host)](auto const &sender, auto const &) {
          try {
            if (auto outer = weak.get(); outer && !stopping) {
              auto inner = sender.template as<C::Button>();
              bool down = inner.IsPressed();
              // OmniButton shades the background. Native IconView separately
              // dims its content, which these two shortcuts supply themselves.
              inner.Opacity(down ? .81 : 1.);
              X::VisualStateManager::GoToState(outer, down ? L"Pressed" : L"Normal", true);
            }
          } catch (...) {
            Wh_Log(L"Tray shortcut press: %08X", winrt::to_hresult());
          }
        });
    changes_.undo.push_back([button, pressed, watch] { button.UnregisterPropertyChangedCallback(pressed, watch); });
    auto token = button.Click([part, weak = std::weak_ptr(strip_)](auto const &, auto const &) {
      try {
        auto strip = weak.lock();
        if (!strip || stopping || strip->SuppressClick())
          return;
        ClickTrayPart(strip->Taskbar(), part, strip->ReopeningQuick());
      } catch (...) {
        Wh_Log(L"Tray shortcut activation: %08X", winrt::to_hresult());
      }
    });
    changes_.undo.push_back([button, token] { button.Click(token); });
    host.Items().Append(button);
  }

public:
  // Release only the native checked background. Windows still owns the
  // open state, hover, capture, and the command on button-up.
  void ReleaseLanguageHighlight(bool confirmedOtherButton) {
    auto language = languageButton_.get();
    if (!language || !language.IsLoaded()) {
      if (auto stack = Named(panel_, L"NonActivatableStack")) {
        auto glyph = tray::Find(stack, [](auto const &e) {
          return Class(e) == L"SystemTray.LanguageTextIconContent";
        });
        for (auto e = glyph; e; e = Parent(e))
          if (Class(e) == L"SystemTray.IconView") {
            language = e.try_as<C::Control>();
            if (language)
              languageButton_ = winrt::make_weak(language);
            break;
          }
      }
    }
    if (language && language.IsLoaded() && language.IsEnabled() &&
        (confirmedOtherButton || !TrayPointerOver(strip_->Taskbar(), language)))
      X::VisualStateManager::GoToState(language, L"Normal", true);
  }
  void ReleaseNativeHighlights(TrayPart pressed = TrayPart::None) {
    auto release = [bar = strip_->Taskbar()](C::Control const &button) {
      if (button && button.IsLoaded() && button.IsEnabled() && !TrayPointerOver(bar, button))
        X::VisualStateManager::GoToState(button, L"Normal", true);
    };
    if (pressed != TrayPart::Notifications)
      release(notificationButton_.get());
    if (pressed != TrayPart::Overflow)
      release(overflowButton_.get());
    ReleaseLanguageHighlight(pressed != TrayPart::None);
  }
  void RequestSelection(TrayPart part) { strip_->Request(part); }
  void PageChanged(HWND panel = nullptr, bool hidden = false) {
    auto bar = strip_->Taskbar();
    auto current = CurrentPanel(bar);
    if (pendingQuick.taskbar == bar) {
      auto now = GetTickCount64();
      if (pendingQuick.reopen.deadline) {
        if (pendingQuick.reopen.Arrived(current.page, now)) {
          if (current.window == GetForegroundWindow())
            SetForegroundWindow(bar);
          else
            ActivateTrayPart(TrayPart::Quick);
        }
        if (!pendingQuick.reopen.Active(now))
          pendingQuick = {};
      } else if (pendingQuick.panel == panel && hidden) {
        if (current.page == PanelPage::Closed && now <= pendingQuick.until &&
            !(GetAsyncKeyState(VK_ESCAPE) & 0x8000) && ActivateTrayPart(TrayPart::Quick))
          pendingQuick.reopen.Start(now);
        else
          pendingQuick = {};
      }
    }
    strip_->SetActive(current.page, hidden && !WindowShown(panel));
  }
  void ReloadOrder() { strip_->Reload(); }
  // Explorer can rebuild the icon stack independently of the split buttons.
  // Only reserve a chevron for which the shell provides a native action.
  static auto OverflowAction(C::Control const &button) {
    auto peer = X::Automation::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(button);
    return peer.try_as<X::Automation::Provider::IInvokeProvider>();
  }
  static bool OverflowVisible(HWND bar, HWND only = nullptr) {
    for (HWND window = nullptr;
         (window = FindWindowExW(nullptr, window, L"TopLevelWindowForOverflowXamlIsland", nullptr));) {
      if (only && window != only)
        continue;
      DWORD pid = 0;
      GetWindowThreadProcessId(window, &pid);
      if (pid == GetCurrentProcessId() && WindowShown(window) &&
          MonitorFromWindow(window, MONITOR_DEFAULTTONULL) == MonitorFromWindow(bar, MONITOR_DEFAULTTONULL))
        return true;
    }
    return false;
  }
  // The chevron normally handles Tapped on the control. Observe its template
  // child before the event bubbles up, without replacing the shell's action.
  void WatchOverflow(C::Control const &button) {
    auto root = Named(button, L"ContainerGrid");
    if (!root || root == overflowRoot_.get())
      return;
    overflowHandlers_.Restore();
    auto bar = strip_->Taskbar();
    auto wasOpen = std::make_shared<bool>(false);
    auto down = root.PointerPressed([bar, wasOpen](auto const &, X::Input::PointerRoutedEventArgs const &args) {
      try {
        *wasOpen = args.Pointer().PointerDeviceType() == winrt::Windows::Devices::Input::PointerDeviceType::Mouse &&
                   args.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed() && OverflowVisible(bar);
      } catch (...) {
        *wasOpen = false;
      }
    });
    overflowHandlers_.undo.push_back([root, down] { root.PointerPressed(down); });
    auto tap = root.Tapped([bar, wasOpen](auto const &, X::Input::TappedRoutedEventArgs const &args) {
      try {
        if (std::exchange(*wasOpen, false) && !stopping &&
            args.PointerDeviceType() == winrt::Windows::Devices::Input::PointerDeviceType::Mouse &&
            !OverflowVisible(bar))
          args.Handled(true);
      } catch (...) {
        Wh_Log(L"Tray overflow tap: %08X", winrt::to_hresult());
      }
    });
    overflowHandlers_.undo.push_back([root, tap] { root.Tapped(tap); });
    overflowRoot_ = winrt::make_weak(root);
  }
  void PrepareOverflow() {
    overflowButton_ = nullptr;
    try {
      auto stack = Named(panel_, L"NotifyIconStack");
      if (!stack || !stack.IsLoaded() || stack.Visibility() != X::Visibility::Visible)
        return;
      auto element = tray::Find(stack, [](auto const &e) {
        return Class(e) == L"SystemTray.ChevronIconView";
      });
      if (auto button = element.try_as<C::Control>();
          button && button.IsLoaded() && button.IsEnabled() && button.IsHitTestVisible() &&
          OverflowAction(button)) {
        overflowButton_ = winrt::make_weak(button);
        WatchOverflow(button);
      }
    } catch (...) {
      // Leave native input untouched on taskbars without this provider.
    }
  }
  void OpenOverflow() const {
    auto button = overflowButton_.get();
    if (!button || !button.IsLoaded() || !button.IsEnabled() || OverflowVisible(strip_->Taskbar()))
      return;
    if (auto action = OverflowAction(button))
      action.Invoke();
  }
  // The input switcher's dismiss surface consumed the original press.
  // Keep the button pressed until release even as that surface closes.
  bool HoldLanguagePress(TrayPart part, HWND overlay) {
    held_.reset();
    auto button = part == TrayPart::Overflow ? overflowButton_.get() : strip_->ControlFor(part);
    if (!button || !button.IsEnabled() || !button.IsLoaded())
      return false;
    auto bar = strip_->Taskbar();
    auto held = std::unique_ptr<HeldButton>(new HeldButton{bar, overlay, 0, part, button, {}});
    auto id = SoundRequestToken(GetTickCount64(), ++nextSoundTap);
    if (!(held->timer = SetTimer(bar, id, 15, nullptr)))
      return false;
    if (part == TrayPart::Bluetooth || part == TrayPart::Quick)
      if (auto content = Named(button, L"ContentPresenter")) {
        held->visual.Save(content, X::UIElement::OpacityProperty());
        content.Opacity(.81);
      }
    X::VisualStateManager::GoToState(button, L"Pressed", true);
    held_ = std::move(held);
    return true;
  }
  bool Holding(UINT_PTR id) const { return held_ && held_->timer == id; }
  TrayPart PollLanguagePress() {
    auto held = std::move(held_);
    POINT pt{};
    if (stopping || !held || (GetAsyncKeyState(VK_ESCAPE) & 0x8000) ||
        !held->button.IsLoaded() || !held->button.IsEnabled() || !GetCursorPos(&pt) ||
        HitTest(pt) != held->part)
      return TrayPart::None;
    if (GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) < 0) {
      // InputSwitch dismissal can stall the taskbar dispatcher until the
      // overlay hides. Give XAML a frame to commit Normal and Pressed first.
      if (std::exchange(held->firstFrame, false))
        DismissLanguageOnPress(held->overlay);
      held_ = std::move(held);
      return TrayPart::None;
    }
    // The original dismiss surface can stay on top until the release is
    // processed. Never activate through a different window.
    auto target = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    return target == held->bar || target == held->overlay ? held->part : TrayPart::None;
  }
  TrayPart HitTest(POINT screen) const {
    auto part = strip_->HitTest(screen);
    if (part != TrayPart::None)
      return part;
    for (auto target : {TrayPart::Notifications, TrayPart::Overflow}) {
      RECT rect{};
      if (ScreenBounds(rect, target) && PtInRect(&rect, screen))
        return target;
    }
    return TrayPart::None;
  }
  bool ScreenBounds(RECT &rect, TrayPart target) const {
    X::FrameworkElement grid{nullptr};
    if (target == TrayPart::Overflow)
      grid = overflowButton_.get();
    else if (target == TrayPart::Notifications)
      grid = notificationButton_.get();
    else
      grid = strip_->Grid();
    if (!grid || !grid.IsLoaded() || grid.Visibility() != X::Visibility::Visible)
      return false;
    auto root = grid.XamlRoot();
    POINT origin{};
    if (!root || !ClientToScreen(strip_->Taskbar(), &origin))
      return false;
    auto p = grid.TransformToVisual(nullptr).TransformPoint({0, 0});
    auto scale = root.RasterizationScale();
    rect = {origin.x + std::lround(p.X * scale), origin.y + std::lround(p.Y * scale),
            origin.x + std::lround((p.X + grid.ActualWidth()) * scale),
            origin.y + std::lround((p.Y + grid.ActualHeight()) * scale)};
    return !IsRectEmpty(&rect);
  }
  void SetLanguageHover(TrayPart part) {
    bool native = part == TrayPart::Notifications || part == TrayPart::Overflow;
    strip_->SetLanguageHover(native ? TrayPart::None : part);
    auto next = native ? part : TrayPart::None;
    if (next == nativeHover_)
      return;
    auto prev = std::exchange(nativeHover_, next);
    for (auto target : {prev, next}) {
      if (target == TrayPart::None)
        continue;
      auto button = target == TrayPart::Overflow ? overflowButton_.get() : notificationButton_.get();
      if (button && button.IsLoaded() && button.IsEnabled())
        X::VisualStateManager::GoToState(button, target == next ? L"PointerOver" : L"Normal", true);
    }
  }
  bool Contains(X::FrameworkElement const &element) const {
    for (auto e = element; e; e = Parent(e))
      if (e == strip_->Grid())
        return true;
    return false;
  }
  bool SuppressClick(X::FrameworkElement const &icon) const {
    return strip_->SuppressClick() && Contains(icon);
  }

  bool Current() const {
    return original_ && !*changed_ && original_.IsLoaded() && Parent(original_) == panel_ &&
           original_.XamlRoot() && original_.XamlRoot().RasterizationScale() == scale_;
  }

  bool Attach(HWND taskbar, C::ItemsControl const &group) {
    if (!group || !group.IsLoaded() || group.Visibility() != X::Visibility::Visible)
      return false;
    auto panel = Parent(group).try_as<C::StackPanel>();
    if (!panel || panel.Name() != L"SystemTrayFrameGrid")
      return false;
    uint32_t index = 0;
    if (!panel.Children().IndexOf(group, index))
      return false;
    TrayModels models;
    if (!models.Read(group))
      return false;
    original_ = group;
    scale_ = group.XamlRoot().RasterizationScale();
    panel_ = panel;
    // Both the clock and the bell are children of the same native OmniButton.
    for (auto const &child : panel.Children())
      if (auto control = child.try_as<C::Control>(); control && control.Name() == L"NotificationCenterButton") {
        notificationButton_ = winrt::make_weak(control);
        if (auto group = TrayStates(control)) {
          auto token = group.CurrentStateChanged(
              [taskbar, weak = notificationButton_](auto const &, X::VisualStateChangedEventArgs const &args) {
                try {
                  auto state = args.NewState();
                  if (stopping || !state || state.Name() != L"Normal")
                    return;
                  if (auto button = weak.get(); button && button.IsEnabled() && TrayPointerOver(taskbar, button))
                    X::VisualStateManager::GoToState(button, L"PointerOver", true);
                } catch (...) {
                  Wh_Log(L"Notification hover: %08X", winrt::to_hresult());
                }
              });
          changes_.undo.push_back([group, token] { group.CurrentStateChanged(token); });
        }
        break;
      }
    vertical_ = panel.Orientation() == C::Orientation::Vertical;
    if (auto stack = Named(panel, L"NotifyIconStack")) {
      auto width = vertical_ ? stack.ActualHeight() : stack.ActualWidth();
      if (width >= 20 && width <= 48)
        slot_ = width;
    }
    // The shared group's StackPanel adds 4 DIP on either side. A one-item
    // Grid stretches the hit target to the entire native hover background.
    singleItem_ = X::Markup::XamlReader::Load(
        LR"(<ItemsPanelTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"><Grid Background="Transparent"/></ItemsPanelTemplate>)")
                      .as<C::ItemsPanelTemplate>();
    auto bluetooth = SymbolGlyph(group, 0xe702, (std::min)(FittedGlyphSize(group), models.glyph));
    // E702's left branch extends further than the right loops.
    M::TranslateTransform center;
    center.X(std::round(bluetooth.FontSize() * scale_ / 20.) / scale_);
    bluetooth.RenderTransform(center);
    Shortcut(TrayPart::Bluetooth, L"RefinedTrayBluetooth", L"Bluetooth", bluetooth, models.tooltip);
    Native(TrayPart::Network, L"RefinedTrayNetwork", models.network);
    Native(TrayPart::Sound, L"RefinedTraySound", models.volume);
    if (models.battery)
      Native(TrayPart::Battery, L"RefinedTrayBattery", models.battery);
    Shortcut(TrayPart::Quick, L"RefinedTrayQuick",
             sound::Text(L"Quick settings", L"Быстрые настройки", L"Configuración rápida",
                         L"Schnelleinstellungen", L"Configurações rápidas", L"快速设置"),
             Icon(L"quick-settings", models.glyph, 1.5), models.tooltip);
    strip_->Attach(taskbar, vertical_);
    panel.Children().InsertAt(index, strip_->Grid());
    PrepareOverflow();
    auto items = group.Items();
    auto token = items.VectorChanged([taskbar, changed = changed_](auto const &, auto const &) {
      if (!stopping && !*changed)
        *changed = PostMessageW(taskbar, trayButtonsMessage, 0, 0) != FALSE;
    });
    changes_.undo.push_back([items, token] { items.VectorChanged(token); });
    changes_.Save(group, X::UIElement::VisibilityProperty());
    group.Visibility(X::Visibility::Collapsed);
    WatchLanguagePanel(taskbar, panel, changes_);
    TrayTipHandoff::Attach(taskbar, panel, changes_);
    PageChanged();
    return true;
  }

  ~SplitTray() {
    held_.reset();
    overflowHandlers_.Restore();
    if (nativeHover_ != TrayPart::None)
      try { SetLanguageHover(TrayPart::None); } catch (...) {}
    if (pendingQuick.taskbar == strip_->Taskbar())
      pendingQuick = {};
    changes_.Restore();
    try {
      uint32_t i = 0;
      if (panel_ && panel_.Children().IndexOf(strip_->Grid(), i)) {
        ReleaseSplitIcons(strip_->Grid());
        panel_.Children().RemoveAt(i);
      }
    } catch (...) {
      Wh_Log(L"Remove separate tray buttons: %08X", winrt::to_hresult());
    }
  }
};

// XAML objects must be released by the taskbar thread that created them.
using SplitBars = std::map<HWND, std::unique_ptr<SplitTray>>;
[[clang::no_destroy]] inline thread_local std::optional<SplitBars> splitBars;
inline thread_local bool updatingButtons = false;

inline void RequestTraySelection(HWND taskbar, TrayPart part) {
  if (!splitBars || updatingButtons)
    return;
  if (auto it = splitBars->find(taskbar); it != splitBars->end())
    it->second->RequestSelection(part);
}

inline void SyncButtons(HWND taskbar, bool enabled) noexcept {
  if (stopping || updatingButtons || !taskbar)
    return;
  updatingButtons = true;
  try {
    if (splitBars) {
      auto current = splitBars->find(taskbar);
      if (current != splitBars->end()) {
        if (!enabled || !current->second->Current())
          splitBars->erase(current);
        else
          current->second->ReloadOrder();
      }
    }
    if (enabled && (!splitBars || !splitBars->contains(taskbar))) {
      auto root = Root(taskbar);
      auto group = root ? Named(root.Content(), L"ControlCenterButton").try_as<C::ItemsControl>()
                        : nullptr;
      if (group && EnsurePulse(taskbar)) {
        auto split = std::make_unique<SplitTray>();
        if (split->Attach(taskbar, group)) {
          if (!splitBars)
            splitBars.emplace();
          splitBars->emplace(taskbar, std::move(split));
        }
      }
    }
  } catch (...) {
    Wh_Log(L"Separate tray buttons unavailable: %08X", winrt::to_hresult());
  }
  updatingButtons = false;
}
} // namespace native::tray



#include <type_traits>

namespace native::tray {
inline bool OpenNativeSound();
inline bool IsControlCenterWindow(HWND window);
inline UINT languageClickMessage = RegisterWindowMessageW(L"Windhawk.Refined.LanguageClick.1");
inline UINT languageHoverMessage = RegisterWindowMessageW(L"Windhawk.Refined.LanguageHover.1");
inline UINT languageDismissMessage = RegisterWindowMessageW(L"Shell_InputSwitch_Dismiss");
inline UINT ringPressedMessage = RegisterWindowMessageW(L"HaloBattery.OneRing.Pressed.1");

// One Ring is a separate child window. Check the actual press and hit
// before treating it as a click outside the shell's tray flyouts.
inline void HandleRingPress(HWND bar, HWND ring) {
  POINT pt{};
  if (stopping || updatingButtons || !splitBars || !ring ||
      GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) >= 0 ||
      !GetCursorPos(&pt) || WindowFromPoint(pt) != ring ||
      FindWindowExW(bar, nullptr, L"HaloBattery.OneRing", nullptr) != ring)
    return;
  auto it = splitBars->find(bar);
  if (it == splitBars->end())
    return;
  it->second->ReleaseNativeHighlights(TrayPart::Outside);
  if (CurrentPanel(bar).window)
    it->second->RequestSelection(TrayPart::Outside);
  // The non-activating child can leave the overflow open behind its card.
  // Give focus back to its own bar like a normal tray press. Never invoke
  // the toggle here: the widget may already be dismissing it asynchronously.
  auto foreground = GetForegroundWindow();
  if (foreground && SplitTray::OverflowVisible(bar, foreground) && foreground == GetForegroundWindow())
    SetForegroundWindow(bar);
}

// The input switcher doesn't take focus from Control Center. Its full-screen
// dismiss surface also consumes the first press outside the language list.
// Let Windows process that press normally. Resolve only taskbar presses, on
// the taskbar thread, without replaying mouse input.
inline constexpr PCWSTR languageOverlayClass = L"Shell_InputSwitchDismissOverlay";
inline std::atomic<HWND> languageOverlay{nullptr};
struct LanguageClick {
  HWND taskbar = nullptr;
  HWND overlay = nullptr;
  POINT point{};
  ULONGLONG time = 0;
  UINT_PTR id = 0;
};
inline std::mutex languageMutex;
inline LanguageClick languageClick;
inline UINT_PTR languageSequence = 0;

// The dismiss surface and taskbar live on different Explorer threads. Keep
// at most one update in each taskbar queue and resolve the current button on
// its own XAML thread. No polling, and no mouse messages sent to other apps.
struct LanguageHover {
  bool inside = false, queued = false;
};
inline std::map<HWND, LanguageHover> languageHovers;

inline void QueueLanguageHover(HWND overlay = nullptr) {
  POINT point{};
  bool moving = overlay && GetCursorPos(&point);
  bool entering = false;
  {
    std::lock_guard lock(languageMutex);
    for (auto &[bar, state] : languageHovers) {
      RECT bounds{};
      bool inside = moving && GetWindowRect(bar, &bounds) && PtInRect(&bounds, point);
      if (!inside && !state.inside)
        continue;
      entering |= inside && !state.inside;
      state.inside = inside;
      if (!state.queued)
        state.queued = PostMessageW(bar, languageHoverMessage, 0, 0) != FALSE;
    }
  }
  if (entering) {
    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, overlay, 0};
    TrackMouseEvent(&track);
  }
}

inline void HandleLanguageHover(HWND bar) {
  bool inside;
  {
    std::lock_guard lock(languageMutex);
    auto it = languageHovers.find(bar);
    if (it == languageHovers.end() || !std::exchange(it->second.queued, false))
      return;
    inside = it->second.inside;
  }
  if (stopping || updatingButtons || !splitBars)
    return;
  auto it = splitBars->find(bar);
  if (it == splitBars->end())
    return;
  POINT point{};
  auto overlay = languageOverlay.load();
  auto part = TrayPart::None;
  if (inside && overlay && GetCursorPos(&point) &&
      GetAncestor(WindowFromPoint(point), GA_ROOT) == overlay)
    part = it->second->HitTest(point);
  it->second->SetLanguageHover(part);
}

inline void ActivateFromLanguage(HWND taskbar, SplitTray &tray, TrayPart part) {
  if (part == TrayPart::None)
    return;
  CancelSoundTap();
  if (part == TrayPart::Overflow) {
    pendingQuick = {};
    tray.OpenOverflow();
    return;
  }
  if (part == TrayPart::Notifications) {
    pendingQuick = {};
    LaunchTrayUri(L"ms-actioncenter:");
    return;
  }
  if (part == TrayPart::Sound && !SettingsSnapshot().quickSoundAccess)
    part = TrayPart::Quick;
  if (!ClickTrayPart(taskbar, part) && part == TrayPart::Sound && !OpenNativeSound())
    ActivateTrayPart(TrayPart::Quick);
}

// InputSwitch normally dismisses on button-up. Ask its own worker to start
// closing now, without sending a key or a second tap to the taskbar.
inline void DismissLanguageOnPress(HWND overlay) {
  if (!languageDismissMessage || !IsWindowVisible(overlay))
    return;
  for (HWND worker = nullptr;
       (worker = FindWindowExW(HWND_MESSAGE, worker, L"Input Switch Message Worker Window", nullptr));) {
    DWORD pid = 0;
    GetWindowThreadProcessId(worker, &pid);
    if (pid == GetCurrentProcessId()) {
      PostMessageW(worker, languageDismissMessage, 0, 0);
      return;
    }
  }
}

inline void HandleLanguageClick(HWND taskbar, UINT_PTR id) {
  LanguageClick click;
  {
    std::lock_guard lock(languageMutex);
    if (!id || languageClick.id != id || languageClick.taskbar != taskbar)
      return;
    click = std::exchange(languageClick, {});
  }
  if (stopping || updatingButtons || !splitBars || GetTickCount64() - click.time > 500)
    return;
  auto it = splitBars->find(taskbar);
  if (it == splitBars->end())
    return;
  auto part = it->second->HitTest(click.point);
  if (part == TrayPart::None)
    return;
  it->second->ReleaseNativeHighlights(part);
  if (part != TrayPart::Notifications &&
      GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) < 0) {
    CancelSoundTap();
    pendingQuick = {};
    if (!it->second->HoldLanguagePress(part, click.overlay))
      DismissLanguageOnPress(click.overlay);
    return;
  }
  ActivateFromLanguage(taskbar, *it->second, part);
}

inline LRESULT CALLBACK LanguageOverlayProc(HWND window, UINT msg, WPARAM w, LPARAM l, DWORD_PTR) {
  if (!stopping && window == languageOverlay) {
    if (msg == WM_MOUSEMOVE || msg == WM_POINTERUPDATE)
      QueueLanguageHover(window);
    else if (msg == WM_MOUSELEAVE || msg == WM_POINTERLEAVE || msg == WM_NCDESTROY ||
             (msg == WM_SHOWWINDOW && !w) ||
             (msg == WM_WINDOWPOSCHANGED && !IsWindowVisible(window)))
      QueueLanguageHover();
  }
  if (msg == WM_NCDESTROY) {
    auto expected = window;
    languageOverlay.compare_exchange_strong(expected, nullptr);
  }
  bool pointer = msg == WM_POINTERDOWN && IS_POINTER_FIRSTBUTTON_WPARAM(w);
  if (stopping || (!pointer && msg != WM_LBUTTONDOWN))
    return DefSubclassProc(window, msg, w, l);
  POINT point{static_cast<short>(LOWORD(l)), static_cast<short>(HIWORD(l))};
  if (!pointer && !ClientToScreen(window, &point))
    return DefSubclassProc(window, msg, w, l);
  // One dismiss per overlay, even if a pointer message is promoted to mouse.
  auto expected = window;
  if (!languageOverlay.compare_exchange_strong(expected, nullptr))
    return DefSubclassProc(window, msg, w, l);
  QueueLanguageHover();
  WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, LanguageOverlayProc);
  auto result = DefSubclassProc(window, msg, w, l);
  if (!stopping) {
    for (auto type : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
      for (HWND bar = nullptr; (bar = FindWindowExW(nullptr, bar, type, nullptr));) {
        DWORD pid = 0;
        RECT rect{};
        GetWindowThreadProcessId(bar, &pid);
        if (pid != GetCurrentProcessId() || !IsWindowVisible(bar) || !GetWindowRect(bar, &rect) ||
            !PtInRect(&rect, point))
          continue;
        std::lock_guard lock(languageMutex);
        languageClick = {bar, window, point, GetTickCount64(), ++languageSequence};
        if (!PostMessageW(bar, languageClickMessage, languageClick.id, 0))
          languageClick = {};
        return result;
      }
  }
  return result;
}

inline bool IsLanguageOverlay(HWND window) {
  DWORD pid = 0;
  GetWindowThreadProcessId(window, &pid);
  WCHAR name[64]{};
  return pid == GetCurrentProcessId() && GetClassNameW(window, name, ARRAYSIZE(name)) &&
         !wcscmp(name, languageOverlayClass);
}

inline void DetachLanguageOverlay() {
  if (auto window = languageOverlay.exchange(nullptr); window && IsLanguageOverlay(window))
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, LanguageOverlayProc);
  QueueLanguageHover();
  std::lock_guard lock(languageMutex);
  languageClick = {};
}

inline void CALLBACK LanguageShown(HWINEVENTHOOK, DWORD, HWND window, LONG object, LONG child,
                                   DWORD, DWORD) {
  if (stopping || !window || object != OBJID_WINDOW || child != CHILDID_SELF ||
      window == languageOverlay || !IsLanguageOverlay(window) || !IsWindowVisible(window))
    return;
  DetachLanguageOverlay();
  languageOverlay = window;
  if (!WindhawkUtils::SetWindowSubclassFromAnyThread(window, LanguageOverlayProc, 0))
    languageOverlay = nullptr;
}

using LanguageRegion = std::unique_ptr<std::remove_pointer_t<HRGN>, decltype(&DeleteObject)>;

// All state belongs to the primary taskbar's out-of-context WinEvent callback.
// The system takes ownership of a region only when SetWindowRgn succeeds.
inline thread_local HWND clippedOverlay = nullptr;
inline thread_local HRGN languageOriginal = nullptr;
inline void RestoreLanguageOverlay() {
  HWND window = std::exchange(clippedOverlay, nullptr);
  LanguageRegion original(std::exchange(languageOriginal, nullptr), DeleteObject);
  if (window && IsLanguageOverlay(window) && SetWindowRgn(window, original.get(), FALSE))
    original.release();
}

inline void ExcludeTaskbars(HWND window) {
  RECT bounds{};
  if (!GetWindowRect(window, &bounds) || IsRectEmpty(&bounds))
    return;
  LanguageRegion original(CreateRectRgn(0, 0, 0, 0), DeleteObject);
  LanguageRegion clipped(CreateRectRgn(0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top),
                         DeleteObject);
  LanguageRegion cut(CreateRectRgn(0, 0, 0, 0), DeleteObject);
  if (!original || !clipped || !cut)
    return;
  if (GetWindowRgn(window, original.get()) == ERROR)
    original.reset();
  else if (CombineRgn(clipped.get(), original.get(), nullptr, RGN_COPY) == ERROR)
    return;

  bool changed = false;
  for (auto type : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"})
    for (HWND bar = nullptr; (bar = FindWindowExW(nullptr, bar, type, nullptr));) {
      RECT rect{}, hit{};
      DWORD pid = 0;
      GetWindowThreadProcessId(bar, &pid);
      if (pid != GetCurrentProcessId() || !IsWindowVisible(bar) || !GetWindowRect(bar, &rect) ||
          !IntersectRect(&hit, &bounds, &rect))
        continue;
      OffsetRect(&hit, -bounds.left, -bounds.top);
      if (!SetRectRgn(cut.get(), hit.left, hit.top, hit.right, hit.bottom))
        return;
      // The shell can cancel the first XAML tap on these controls while
      // dismissing InputSwitch. All other taskbar elements retain native input.
      if (splitBars && !updatingButtons) {
        if (auto it = splitBars->find(bar); it != splitBars->end()) {
          it->second->PrepareOverflow();
          for (auto target : {TrayPart::Combined, TrayPart::Notifications, TrayPart::Overflow}) {
            RECT keep{};
            if (!it->second->ScreenBounds(keep, target))
              continue;
            OffsetRect(&keep, -bounds.left, -bounds.top);
            LanguageRegion strip(CreateRectRgnIndirect(&keep), DeleteObject);
            if (!strip || CombineRgn(cut.get(), cut.get(), strip.get(), RGN_DIFF) == ERROR)
              return;
          }
        }
      }
      if (CombineRgn(clipped.get(), clipped.get(), cut.get(), RGN_DIFF) <= NULLREGION)
        return;
      changed = true;
    }
  if (changed && SetWindowRgn(window, clipped.get(), FALSE)) {
    clipped.release();
    languageOriginal = original.release();
    clippedOverlay = window;
  }
}

inline void CALLBACK RegionVisibility(HWINEVENTHOOK, DWORD event, HWND window, LONG object,
                                        LONG child, DWORD, DWORD) {
  if (stopping || !window || object != OBJID_WINDOW || child != CHILDID_SELF)
    return;
  if (event == EVENT_OBJECT_HIDE) {
    if (window == clippedOverlay)
      RestoreLanguageOverlay();
  } else if (window != clippedOverlay && IsLanguageOverlay(window) && IsWindowVisible(window)) {
    RestoreLanguageOverlay();
    try {
      ExcludeTaskbars(window);
    } catch (...) {
      Wh_Log(L"Input switcher region: %08X", winrt::to_hresult());
    }
    LanguageShown(nullptr, event, window, object, child, 0, 0);
  }
}

// Notification Center is hosted outside ShellHost. Ignore the other CoreWindows
// (including toast banners) and look only on the taskbar's monitor.
inline HWND CurrentNotificationCenter(HWND bar) {
  auto monitor = MonitorFromWindow(bar, MONITOR_DEFAULTTONULL);
  MONITORINFO info{sizeof(info)};
  if (!monitor || !GetMonitorInfoW(monitor, &info))
    return nullptr;
  for (HWND window = nullptr;
       (window = FindWindowExW(nullptr, window, L"Windows.UI.Core.CoreWindow", nullptr));) {
    RECT rect{};
    if (!WindowShown(window) || MonitorFromWindow(window, MONITOR_DEFAULTTONULL) != monitor ||
        !GetWindowRect(window, &rect) ||
        rect.bottom - rect.top < (info.rcWork.bottom - info.rcWork.top) * 3 / 4 ||
        (rect.right < info.rcWork.right && rect.left > info.rcWork.left))
      continue;
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    auto process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
      continue;
    wchar_t path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool found = QueryFullProcessImageNameW(process, 0, path, &size) != FALSE;
    CloseHandle(process);
    auto name = found ? wcsrchr(path, L'\\') : nullptr;
    if (name && !_wcsicmp(name + 1, L"ShellExperienceHost.exe"))
      return window;
  }
  return nullptr;
}

struct LanguageTap : SoundTap {
  ULONGLONG deadline;
};
[[clang::no_destroy]] inline thread_local std::optional<LanguageTap> languageTap;
inline void CancelLanguageTap() {
  if (!languageTap)
    return;
  KillTimer(languageTap->taskbar, languageTap->token);
  languageTap.reset();
}
inline void FinishLanguageTap(HWND bar, HWND panel);
inline bool BeginLanguageTap(HWND bar, void *self, X::FrameworkElement const &icon,
                             IInspectable const &sender, X::Input::TappedRoutedEventArgs const &args) {
  if (!bar || !splitBars || !splitBars->contains(bar))
    return false;
  if (!pendingQuick.reopen.superseded)
    pendingQuick = {};
  auto panel = CurrentPanel(bar).window;
  auto foreground = GetForegroundWindow();
  if (!panel && IsControlCenterWindow(foreground) && WindowShown(foreground) &&
      MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL) == MonitorFromWindow(bar, MONITOR_DEFAULTTONULL))
    panel = foreground;
  bool notifications = !panel;
  if (notifications)
    panel = CurrentNotificationCenter(bar);
  if (!panel)
    return false;
  if (!notifications)
    RequestTraySelection(bar, TrayPart::Outside);
  // The language switcher uses WS_EX_NOACTIVATE. Settle focus on the taskbar
  // before the shell opens it, or a later focus change dismisses both panels.
  if (GetForegroundWindow() == panel)
    SetForegroundWindow(bar);
  // InputSwitch can open immediately once the taskbar has taken focus.
  // Sending the root URI as well would let that later activation steal
  // focus back during an in-flight transition to Sound.
  if (!WindowShown(panel) || (!notifications && GetForegroundWindow() == bar))
    return false;
  auto now = GetTickCount64();
  auto token = SoundRequestToken(now, ++nextSoundTap);
  languageTap.emplace(LanguageTap{{bar, MonitorFromWindow(bar, MONITOR_DEFAULTTONULL), token, self,
                                   icon, sender, args, args.Handled(), panel},
                                  now + 900});
  // A page-change message can arrive before DWM cloaks the window. Keep
  // the existing bounded visibility check alive until the actual hide.
  if (SetTimer(bar, token, 16, nullptr) &&
      (notifications ? LaunchTrayUri(L"ms-actioncenter:") : ActivateTrayPart(TrayPart::Quick)))
    return true;
  CancelLanguageTap();
  return false;
}

inline bool IsLanguageIcon(X::FrameworkElement const &icon) {
  return !!Find(icon, [](auto const &child) {
    return Class(child) == L"SystemTray.LanguageTextIconContent";
  });
}

inline void WatchLanguagePanel(HWND taskbar, C::StackPanel const &panel, Journal &changes) {
  // The language button doesn't take focus on press. Give focus to the
  // taskbar now, so Control Center hides while the mouse is still down.
  // The shell retains its own tap and opens InputSwitch on release.
  auto pressed = winrt::box_value(X::Input::PointerEventHandler(
      [taskbar](auto const &, X::Input::PointerRoutedEventArgs const &args) {
        try {
          if (stopping || updatingButtons ||
              args.Pointer().PointerDeviceType() != winrt::Windows::Devices::Input::PointerDeviceType::Mouse ||
              args.GetCurrentPoint(nullptr).Properties().PointerUpdateKind() !=
                  winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed)
            return;
          auto source = args.OriginalSource().try_as<X::FrameworkElement>();
          if (!source || !splitBars)
            return;
          CancelLanguageTap();
          auto it = splitBars->find(taskbar);
          if (it == splitBars->end())
            return;
          it->second->ReleaseNativeHighlights();
          if (it->second->Contains(source))
            return; // the split buttons handle their own press
          auto foreground = GetForegroundWindow();
          bool focused = IsControlCenterWindow(foreground) &&
                         MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL) ==
                             MonitorFromWindow(taskbar, MONITOR_DEFAULTTONULL);
          // During a fast switch the taskbar can already own focus while
          // the outgoing panel is still visible on the same monitor.
          bool reopening = pendingQuick.taskbar == taskbar && pendingQuick.reopen.Supersede(GetTickCount64());
          if (!reopening)
            pendingQuick = {};
          if (!focused && !reopening && !CurrentPanel(taskbar).window)
            return;
          for (auto node = source; node; node = Parent(node)) {
            auto type = Class(node);
            if (type != L"SystemTray.IconView" && type != L"SystemTray.ChevronIconView" &&
                type != L"SystemTray.OmniButton")
              continue;
            it->second->RequestSelection(TrayPart::Outside);
            if (focused && (reopening || (type == L"SystemTray.IconView" && IsLanguageIcon(node))))
              SetForegroundWindow(taskbar);
            break;
          }
        } catch (...) {
          Wh_Log(L"Input switcher press: %08X", winrt::to_hresult());
        }
      }));
  auto event = X::UIElement::PointerPressedEvent();
  changes.undo.push_back([panel, event, pressed] { panel.RemoveHandler(event, pressed); });
  panel.AddHandler(event, pressed, true);
  if (languageHoverMessage) {
    changes.undo.push_back([taskbar] {
      std::lock_guard lock(languageMutex);
      languageHovers.erase(taskbar);
    });
    std::lock_guard lock(languageMutex);
    languageHovers.try_emplace(taskbar);
  }
  // One process-local observer, owned and removed by the primary taskbar.
  if (!languageClickMessage || taskbar != FindWindowW(L"Shell_TrayWnd", nullptr))
    return;
  auto hook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr, RegionVisibility,
                              GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
  if (!hook)
    return;
  try {
    changes.undo.push_back([hook] {
      UnhookWinEvent(hook);
      DetachLanguageOverlay();
      RestoreLanguageOverlay();
    });
  } catch (...) {
    UnhookWinEvent(hook);
    throw;
  }
  if (auto window = FindWindowW(languageOverlayClass, nullptr))
    RegionVisibility(hook, EVENT_OBJECT_SHOW, window, OBJID_WINDOW, CHILDID_SELF, 0, 0);
}
} // namespace native::tray

namespace native::tray {
inline bool InControlCenter(X::FrameworkElement const &element) {
  return TrayPartOf(element) != TrayPart::None;
}
inline void AttachMiddleMute(std::shared_ptr<Record> const &record, X::FrameworkElement const &icon) {
  std::weak_ptr<Record> weak = record;
  auto handler = winrt::box_value(X::Input::PointerEventHandler(
      [weak](IInspectable const &sender, X::Input::PointerRoutedEventArgs const &args) {
        try {
          auto record = weak.lock();
          if (!record || stopping || !SettingsSnapshot().trayMiddleClickMute)
            return;
          auto element = sender.as<X::FrameworkElement>();
          auto point = args.GetCurrentPoint(element);
          using Kind = winrt::Windows::UI::Input::PointerUpdateKind;
          auto kind = point.Properties().PointerUpdateKind();
          if (kind == Kind::LeftButtonPressed || kind == Kind::RightButtonPressed) {
            record->suppressMiddleTap = false;
          } else if (kind == Kind::MiddleButtonPressed &&
                     Find(element, [](auto const &node) { return VolumeLeaf(node); })) {
            record->suppressMiddleTap = true;
            record->middleReleasedAt = 0;
            args.Handled(true);
            if (audio && audio->Get().masterAvailable)
              audio->Send({sound::Action::ToggleEndpointMute});
          } else if (kind == Kind::MiddleButtonReleased && record->suppressMiddleTap) {
            record->middleReleasedAt = GetTickCount64();
            args.Handled(true);
          }
        } catch (...) {
          Wh_Log(L"TrayMiddleMuteError %08X", winrt::to_hresult());
        }
      }));
  icon.AddHandler(X::UIElement::PointerPressedEvent(), handler, true);
  try {
    icon.AddHandler(X::UIElement::PointerReleasedEvent(), handler, true);
  } catch (...) {
    icon.RemoveHandler(X::UIElement::PointerPressedEvent(), handler);
    throw;
  }
  record->middleGesture = handler;
}
inline bool ConsumeMiddleTap(X::FrameworkElement const &icon) {
  std::lock_guard lock(recordsMutex);
  for (auto const &record : Records())
    if (record->thread == GetCurrentThreadId() && record->suppressMiddleTap &&
        record->icon.get() == icon) {
      record->suppressMiddleTap = false;
      // If XAML didn't emit a tap for the middle release, discard the old
      // gesture before a later activation (for example from the keyboard).
      return !record->middleReleasedAt || GetTickCount64() - record->middleReleasedAt < 500;
    }
  return false;
}
inline void AppendTrayMenuEntry(C::MenuFlyout const &menu, bool soundMenu) {
  PCWSTR name = soundMenu ? L"RefinedSoundControlPanel" : L"RefinedDeviceManager";
  auto items = menu.Items();
  for (auto const &entry : items)
    if (entry.Name() == name)
      return;
  C::MenuFlyoutItem item;
  item.Name(name);
  item.Text(soundMenu
                ? sound::Text(L"More sound settings", L"Дополнительные параметры звука",
                             L"Más opciones de configuración de sonido", L"Weitere Soundeinstellungen",
                             L"Mais configurações de som", L"更多声音设置")
                : sound::Text(L"Device Manager", L"Диспетчер устройств",
                             L"Administrador de dispositivos", L"Geräte-Manager",
                             L"Gerenciador de Dispositivos", L"设备管理器"));
  C::FontIcon icon;
  icon.FontFamily(M::FontFamily(L"Segoe Fluent Icons"));
  icon.Glyph(soundMenu ? L"\ue767" : L"\ue772");
  item.Icon(icon);
  C::MenuFlyoutSeparator separator{nullptr};
  if (items.Size() && !items.GetAt(items.Size() - 1).try_as<C::MenuFlyoutSeparator>())
    separator = C::MenuFlyoutSeparator();
  MenuEntry entry{GetCurrentThreadId(), item.Dispatcher(), winrt::make_weak(menu),
                  winrt::make_weak(item), winrt::make_weak(separator), {}};
  entry.click = item.Click([soundMenu](auto &&, auto &&) {
    ShellExecuteW(nullptr, L"open", soundMenu ? L"control.exe" : L"devmgmt.msc",
                  soundMenu ? L"mmsys.cpl" : nullptr, nullptr, SW_SHOWNORMAL);
  });
  try {
    std::lock_guard lock(recordsMutex);
    std::erase_if(MenuEntries(), [&](auto const &e) {
      return e.thread == entry.thread && !e.item.get() && !e.separator.get();
    });
    MenuEntries().push_back(entry);
  } catch (...) {
    item.Click(entry.click);
    throw;
  }
  try {
    if (separator)
      items.Append(separator);
    items.Append(item);
  } catch (...) {
    uint32_t index;
    if (separator && items.IndexOf(separator, index))
      items.RemoveAt(index);
    throw;
  }
}
inline std::wstring TrayString(PCWSTR key) {
  WCHAR file[MAX_PATH]{};
  auto module = GetModuleHandleW(L"SystemTray.dll");
  if (!module || !GetModuleFileNameW(module, file, ARRAYSIZE(file)) ||
      !PathRemoveFileSpecW(file))
    return {};
  auto uri = std::wstring(L"@{") + file +
             L"\\resources.pri?ms-resource://MicrosoftWindows.Client.Core/SystemTray/Resources/" +
             key + L"}";
  WCHAR value[256]{};
  if (FAILED(SHLoadIndirectString(uri.c_str(), value, ARRAYSIZE(value), nullptr)))
    return {};
  return value;
}
inline bool TrayMenuHas(C::MenuFlyout const &menu, PCWSTR key) {
  auto text = TrayString(key);
  if (!text.empty())
    for (auto const &entry : menu.Items())
      if (auto item = entry.try_as<C::MenuFlyoutItem>(); item && item.Text() == text)
        return true;
  return false;
}
inline void ExtendTrayMenu(void *self) {
  if (stopping)
    return;
  try {
    IInspectable flyout{nullptr};
    winrt::copy_from_abi(flyout, self);
    auto menu = flyout.try_as<C::MenuFlyout>();
    if (!menu || !menu.Items().Size())
      return;
    auto windows = Taskbars();
    if (std::none_of(windows.begin(), windows.end(), [](auto window) {
          return GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId();
        }))
      return;
    // ShowAt is shared by other tray flyouts. Match the native command labels.
    if (TrayMenuHas(menu, L"VolumeContextMenuVolumeMixer") &&
        TrayMenuHas(menu, L"VolumeContextMenuSoundSettings"))
      AppendTrayMenuEntry(menu, true);
    else if (TrayMenuHas(menu, L"NetworkContextMenuSettings") ||
             TrayMenuHas(menu, L"BatteryContextMenuPowerSettings"))
      AppendTrayMenuEntry(menu, false);
  } catch (...) {
    Wh_Log(L"TrayMenuError %08X", winrt::to_hresult());
  }
}
using ShowFlyout = HRESULT(WINAPI *)(void *, void *);
using ShowFlyoutWithOptions = HRESULT(WINAPI *)(void *, void *, void *);
inline ShowFlyout originalShowFlyout = nullptr;
inline ShowFlyoutWithOptions originalShowFlyoutWithOptions = nullptr;
inline std::atomic<bool> trayMenuHookStarted{false};
inline HRESULT WINAPI ShowTrayFlyout(void *self, void *target) {
  ExtendTrayMenu(self);
  return originalShowFlyout(self, target);
}
inline HRESULT WINAPI ShowTrayFlyoutWithOptions(void *self, void *target, void *options) {
  ExtendTrayMenu(self);
  return originalShowFlyoutWithOptions(self, target, options);
}
inline void HookTrayMenus() {
  if (stopping || trayMenuHookStarted.exchange(true))
    return;
  try {
    C::MenuFlyout flyout;
    auto base = flyout.as<P::IFlyoutBase>();
    auto withOptions = flyout.as<P::IFlyoutBase5>();
    // Slots from the stable Windows.UI.Xaml WinRT ABI (including IInspectable).
    auto table = *reinterpret_cast<void ***>(winrt::get_abi(base));
    auto table5 = *reinterpret_cast<void ***>(winrt::get_abi(withOptions));
    std::lock_guard installLock(menuInstallMutex);
    if (stopping)
      return;
    bool basic = WindhawkUtils::SetFunctionHook(reinterpret_cast<ShowFlyout>(table[14]),
                                               ShowTrayFlyout, &originalShowFlyout);
    bool options = WindhawkUtils::SetFunctionHook(
        reinterpret_cast<ShowFlyoutWithOptions>(table5[12]), ShowTrayFlyoutWithOptions,
        &originalShowFlyoutWithOptions);
    if (!(basic || options) || !Wh_ApplyHookOperations())
      Wh_Log(L"Tray menu hook unavailable");
  } catch (...) {
    // The taskbar window can exist before its thread is ready to create XAML.
    // Allow the next icon constructor to retry.
    trayMenuHookStarted = false;
    Wh_Log(L"TrayMenuHookError %08X", winrt::to_hresult());
  }
}
inline void RestoreGlyphs(std::shared_ptr<Record> const &record) {
  for (auto &revoke : record->glyphRevoke)
    try {
      revoke();
    } catch (...) {
      Wh_Log(L"Glyph callback removal: %08X", winrt::to_hresult());
    }
  record->glyphRevoke.clear();
  record->glyphJournal.Restore();
}
inline void RemoveVisual(std::shared_ptr<Record> const &record) {
  if (auto parent = record->parent.get(); parent && record->visual) {
    uint32_t index;
    if (parent.Children().IndexOf(record->visual, index))
      parent.Children().RemoveAt(index);
  }
  record->visual = nullptr;
}
// Restore native opacity on detach and suppress template writes while our glyph is visible.
inline void HideLeaves(std::shared_ptr<Record> const &record,
                       std::vector<X::FrameworkElement> const &leaves) {
  for (auto const &node : leaves) {
    auto property = X::UIElement::OpacityProperty();
    auto key = std::make_pair(winrt::get_abi(node), winrt::get_abi(property));
    bool fresh = !record->glyphJournal.saved.contains(key);
    record->glyphJournal.Save(node, property);
    if (node.Opacity() != 0)
      node.Opacity(0);
    if (fresh)
      try {
        auto guard = std::make_shared<bool>(false);
        auto weak = winrt::make_weak(node);
        auto token =
            node.RegisterPropertyChangedCallback(property, [weak, guard](auto &&, auto &&) {
              if (stopping || *guard)
                return;
              if (auto glyph = weak.get(); glyph && glyph.Opacity() != 0) {
                *guard = true;
                try {
                  glyph.Opacity(0);
                } catch (...) {
                }
                *guard = false;
              }
            });
        record->glyphRevoke.push_back(
            [node, property, token] { node.UnregisterPropertyChangedCallback(property, token); });
      } catch (...) {
        Wh_Log(L"Native glyph opacity watch unavailable; timer retained: %08X",
               winrt::to_hresult());
      }
  }
}
inline void RefreshNetwork(std::shared_ptr<Record> const &record, X::FrameworkElement const &icon) {
  auto parent = record->parent.get();
  if (!parent)
    return;
  std::vector<X::FrameworkElement> leaves;
  int state = 0;
  Find(icon, [&](auto const &node) {
    if (int s = NetworkLeaf(node)) {
      leaves.push_back(node);
      if (!state)
        state = s;
    }
    return false;
  });
  bool globeWithoutCable = state == 4 && !WiredConnected();
  if (!state || globeWithoutCable) {
    // The icon shows something else now (Wi-Fi, globe without cable): native
    // again; the next passes look for a supported glyph from scratch.
    RemoveVisual(record);
    RestoreGlyphs(record);
    record->attached = false;
    record->kind = 0;
    record->netState = 0;
    record->native = nullptr;
    record->parent = nullptr;
    record->attempts = 0;
    return;
  }
  auto brush = LeafBrush(leaves.front());
  if (state != record->netState || !record->visual) {
    // The new picture is attached before the old one goes and before any
    // native glyph is hidden: a failure leaves the native icon visible.
    auto visual = NetworkVisual(state == 4 ? 2 : state, LeafSize(leaves.front()));
    visual.Name(L"NativeSoundTrayNetwork");
    if (auto grid = parent.try_as<C::Grid>()) {
      C::Grid::SetColumnSpan(visual, std::max(1u, grid.ColumnDefinitions().Size()));
      C::Grid::SetRowSpan(visual, std::max(1u, grid.RowDefinitions().Size()));
    }
    PaintNetwork(visual, brush);
    parent.Children().Append(visual);
    RemoveVisual(record);
    record->visual = visual;
    record->netState = state;
  } else {
    double size = LeafSize(leaves.front());
    if (record->visual.Width() != size)
      record->visual.Width(size);
    if (record->visual.Height() != size)
      record->visual.Height(size);
    PaintNetwork(record->visual, brush);
  }
  HideLeaves(record, leaves);
}
// The same IconView can switch between Ethernet and Wi-Fi without reloading.
// Restore the native transform as soon as the wired glyph goes away.
inline void FitWiredGlyph(Record &record, X::FrameworkElement const &icon) {
  X::FrameworkElement glyph{nullptr};
  if (icon.IsLoaded() && FittedGlyphSize(icon) != 16. &&
      Find(icon, [](auto const &node) { return NetworkLeaf(node) != 0; }))
    glyph = Find(icon, [](auto const &node) { return Class(node) == L"SystemTray.TextIconContent"; });
  if (glyph == record.fittedNetwork)
    return;
  record.networkFit.Restore();
  record.fittedNetwork = nullptr;
  if (!glyph)
    return;
  FitTrayGlyphLayers(glyph, FittedGlyphSize(icon) / 16., &record.networkFit);
  record.fittedNetwork = glyph;
}

inline void Refresh(std::shared_ptr<Record> const &record) {
  if (stopping || std::exchange(record->refreshing, true))
    return;
  struct RefreshGuard {
    bool &flag;
    ~RefreshGuard() { flag = false; }
  } guard{record->refreshing};
  record->glyphScanPending = false;
  auto icon = record->icon.get();
  if (!icon) {
    if (record->timer)
      record->timer.Stop();
    return;
  }
  WatchLeaves(record, icon);
  auto part = TrayPartOf(icon);
  if (part == TrayPart::Network)
    FitWiredGlyph(*record, icon);
  if (record->timer) {
    if (record->watchedLeaves.empty() || record->leafWatchesFailed)
      record->timer.Start();
    else
      record->timer.Stop();
  }
  auto settings = SettingsSnapshot();
  if (!settings.trayMiddleClickMute)
    record->suppressMiddleTap = false;
  if (settings.trayMiddleClickMute && !record->middleGesture && part != TrayPart::None &&
      Find(icon, [](auto const &node) { return VolumeLeaf(node); }))
    try {
      AttachMiddleMute(record, icon);
    } catch (...) {
      Wh_Log(L"TrayVolumeActionsError %08X", winrt::to_hresult());
    }
  if (record->attached) {
    auto native = record->native.get();
    if (!native || !native.IsLoaded() ||
        (record->kind == 1 && !settings.altTrayVolume) ||
        (record->kind == 2 && !settings.altTrayEthernet)) {
      if (auto parent = record->parent.get(); parent && record->visual) {
        uint32_t index;
        if (parent.Children().IndexOf(record->visual, index))
          parent.Children().RemoveAt(index);
      }
      RestoreGlyphs(record);
      record->visual = nullptr;
      record->animated.reset();
      record->native = nullptr;
      record->parent = nullptr;
      record->attached = false;
      record->kind = 0;
      record->netState = 0;
    }
  }
  if (!record->attached) {
    if (part == TrayPart::None) {
      if (record->timer)
        record->timer.Stop();
      return;
    }
    // Use the outermost Grid within this IconView. The replacement must
    // remain outside every native glyph/template branch that we suppress.
    int kind = 1;
    X::FrameworkElement leaf{nullptr};
    if (settings.altTrayVolume)
      leaf = Find(icon, [](auto const &node) { return VolumeLeaf(node); });
    if (!leaf && settings.altTrayEthernet) {
      int wired = -1;
      leaf = Find(icon, [&wired](auto const &node) {
        int s = NetworkLeaf(node);
        if (s == 4) {
          if (wired < 0)
            wired = WiredConnected();
          return wired == 1;
        }
        return s != 0;
      });
      kind = 2;
    }
    X::FrameworkElement glyph{nullptr};
    C::Grid parent{nullptr};
    for (auto slot = leaf; slot && slot != icon;
         slot = M::VisualTreeHelper::GetParent(slot).try_as<X::FrameworkElement>()) {
      auto owner = M::VisualTreeHelper::GetParent(slot);
      if (auto grid = owner.try_as<C::Grid>()) {
        glyph = slot;
        parent = grid;
      }
    }
    if (!glyph) {
      // Icons without a supported glyph keep a slow poll (2 s): Windows
      // switches the same icon between Wi-Fi, the globe and Ethernet.
      ++record->attempts;
      if (record->attempts >= 8 && record->timer &&
          record->timer.Interval() != winrt::Windows::Foundation::TimeSpan(std::chrono::seconds(2)))
        record->timer.Interval(std::chrono::seconds(2));
      return;
    }
    record->native = winrt::make_weak(glyph);
    record->parent = winrt::make_weak(parent.as<C::Panel>());
    record->attached = true;
    record->kind = kind;
    // Audio/network pulses and Text/Glyph callbacks drive updates. Poll only
    // while a template has no observable glyph leaves yet.
    if (record->timer)
      record->timer.Interval(kind == 2 ? std::chrono::seconds(1) : std::chrono::seconds(2));
  }
  if (record->kind == 2) {
    RefreshNetwork(record, icon);
    return;
  }
  if (!audio)
    return;
  auto state = audio->Get();
  auto native = record->native.get();
  auto parent = record->parent.get();
  if (!native || !parent)
    return;
  if (!state.masterAvailable) {
    RestoreGlyphs(record);
    RemoveVisual(record);
    record->animated.reset();
    return;
  }
  if (!record->animated) {
    // Construct and attach the real system AnimatedIcon before suppressing
    // any native leaf. Failure leaves the original taskbar icon visible.
    auto animated = std::make_shared<AnimatedVolume>();
    auto replacement = animated->Isolated();
    replacement.Name(L"NativeSoundTrayGlyph");
    if (auto grid = parent.try_as<C::Grid>()) {
      C::Grid::SetColumnSpan(replacement, std::max(1u, grid.ColumnDefinitions().Size()));
      C::Grid::SetRowSpan(replacement, std::max(1u, grid.RowDefinitions().Size()));
    }
    parent.Children().Append(replacement);
    record->visual = replacement;
    record->animated = std::move(animated);
    record->separateSpeaker = part == TrayPart::Sound;
  }
  record->animated->Update(state.master, state.muted, record->separateSpeaker ? icon : nullptr);
  // Never hide the old image before its replacement is attached. No clipping
  // or layout changes: only glyph-leaf opacity, including transition copies.
  try {
    std::vector<X::FrameworkElement> leaves;
    Find(icon, [&](auto const &node) {
      if (VolumeLeaf(node))
        leaves.push_back(node);
      return false;
    });
    HideLeaves(record, leaves);
  } catch (...) {
    Wh_Log(L"TrayLastError %08X", winrt::to_hresult());
    RestoreGlyphs(record);
    RemoveVisual(record);
    record->animated.reset();
    throw;
  }
}
inline std::mutex pulsesMutex;
inline std::map<HWND, std::shared_ptr<VolumePulse>> pulses;
inline void RetrySoundTap();
inline LRESULT CALLBACK VolumeProc(HWND window, UINT message, WPARAM w, LPARAM l, DWORD_PTR) {
  if (ringPressedMessage && message == ringPressedMessage) {
    try {
      HandleRingPress(window, reinterpret_cast<HWND>(w));
    } catch (...) {
      Wh_Log(L"Tray widget press: %08X", winrt::to_hresult());
    }
    return 0;
  }
  if (message == WM_TIMER && !updatingButtons && splitBars) {
    auto it = splitBars->find(window);
    if (it != splitBars->end() && it->second->Holding(w)) {
      try {
        auto part = it->second->PollLanguagePress();
        if (!stopping && part != TrayPart::None)
          ActivateFromLanguage(window, *it->second, part);
      } catch (...) {
        Wh_Log(L"Tray button release: %08X", winrt::to_hresult());
      }
      return 0;
    }
  }
  if (languageHoverMessage && message == languageHoverMessage) {
    try {
      HandleLanguageHover(window);
    } catch (...) {
      Wh_Log(L"Input switcher hover: %08X", winrt::to_hresult());
    }
    return 0;
  }
  if (message == WM_TIMER && languageTap && languageTap->taskbar == window && languageTap->token == w) {
    if (!stopping && !updatingButtons && GetTickCount64() < languageTap->deadline &&
        !(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
      auto panel = languageTap->foreground;
      if (!WindowShown(panel))
        try {
          FinishLanguageTap(window, panel);
        } catch (...) {
          Wh_Log(L"Input switcher after dismissal: %08X", winrt::to_hresult());
        }
    } else {
      CancelLanguageTap();
    }
    return 0;
  }
  if (languageClickMessage && message == languageClickMessage) {
    try {
      HandleLanguageClick(window, w);
    } catch (...) {
      Wh_Log(L"Tray button from input switcher: %08X", winrt::to_hresult());
    }
    return 0;
  }
  if (trayPageMessage && message == trayPageMessage) {
    if (!stopping && !updatingButtons && splitBars)
      try {
        if (auto it = splitBars->find(window); it != splitBars->end())
          it->second->PageChanged(reinterpret_cast<HWND>(w), l != 0);
        if (l && languageTap)
          FinishLanguageTap(window, reinterpret_cast<HWND>(w));
      } catch (...) {
        Wh_Log(L"Tray panel selection: %08X", winrt::to_hresult());
      }
    return 0;
  }
  if (message == soundShownMessage) {
    if (soundTap && soundTap->taskbar == window && soundTap->token == w &&
        reinterpret_cast<LPARAM>(soundTap->monitor) == l)
      CancelSoundTap();
    return 0;
  }
  if (message == WM_TIMER && soundTap && soundTap->taskbar == window && soundTap->token == w) {
    try {
      RetrySoundTap();
    } catch (...) {
      Wh_Log(L"Native Sound fallback: %08X", winrt::to_hresult());
    }
    return 0;
  }
  if (message == WM_DPICHANGED && splitBars && splitBars->contains(window))
    PostMessageW(window, trayButtonsMessage, 0, 0);
  if (trayButtonsMessage && message == trayButtonsMessage) {
    SyncButtons(window, SettingsSnapshot().separateTrayButtons);
    return 0;
  }
  if (message == volumePulseMessage) {
    {
      std::lock_guard lock(pulsesMutex);
      if (auto it = pulses.find(window); it != pulses.end())
        it->second->queued = false;
    }
    if (!stopping) {
      std::vector<std::shared_ptr<Record>> local;
      {
        std::lock_guard lock(recordsMutex);
        for (auto const &record : Records())
          if (record->taskbar == window)
            local.push_back(record);
      }
      unsigned generation = redrawGeneration;
      for (auto const &record : local)
        try {
          if (record->redrawn != generation) {
            record->redrawn = generation;
            if (record->animated)
              record->animated->Redraw();
          }
          Refresh(record);
        } catch (...) {
          Wh_Log(L"TrayAnimationError %08X", winrt::to_hresult());
        }
    }
    return 0;
  }
  if (message == WM_NCDESTROY) {
    if (splitBars && !updatingButtons)
      splitBars->erase(window);
    if (soundTap && soundTap->taskbar == window)
      CancelSoundTap();
    if (languageTap && languageTap->taskbar == window)
      CancelLanguageTap();
    {
      std::lock_guard lock(pulsesMutex);
      if (auto it = pulses.find(window); it != pulses.end()) {
        it->second->active = false;
        pulses.erase(it);
      }
    }
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, VolumeProc);
  }
  return DefSubclassProc(window, message, w, l);
}
inline bool EnsurePulse(HWND window) {
  {
    std::lock_guard lock(pulsesMutex);
    if (pulses.contains(window))
      return true;
  }
  if (WindhawkUtils::SetWindowSubclassFromAnyThread(window, VolumeProc, 0)) {
    std::lock_guard lock(pulsesMutex);
    pulses.emplace(window, std::make_shared<VolumePulse>(window));
    return true;
  }
  return false;
}
inline void VolumeChanged() {
  std::vector<std::shared_ptr<VolumePulse>> copy;
  {
    std::lock_guard lock(pulsesMutex);
    for (auto const &[window, pulse] : pulses)
      copy.push_back(pulse);
  }
  for (auto const &pulse : copy)
    pulse->Post();
}
inline void RefreshSettings() {
  if (stopping)
    return;
  for (auto taskbar : Taskbars())
    Dispatch(taskbar, [taskbar] {
      SyncButtons(taskbar, SettingsSnapshot().separateTrayButtons);
      std::vector<std::shared_ptr<Record>> local;
      {
        std::lock_guard lock(recordsMutex);
        for (auto const &record : Records())
          if (record->taskbar == taskbar)
            local.push_back(record);
      }
      for (auto const &record : local)
        try {
          Refresh(record);
        } catch (...) {
          Wh_Log(L"Tray settings refresh: %08X", winrt::to_hresult());
        }
    });
}
inline HWND IconTaskbar(X::FrameworkElement const &icon, bool mouse) {
  auto root = icon.XamlRoot();
  POINT cursor{};
  bool haveCursor = mouse && GetCursorPos(&cursor);
  return TaskbarForIcon(
      Taskbars(),
      [](HWND bar) { return GetWindowThreadProcessId(bar, nullptr) == GetCurrentThreadId(); },
      [&](HWND bar) { return root && Root(bar) == root; },
      [&](HWND bar) {
        RECT bounds{};
        return haveCursor && GetWindowRect(bar, &bounds) && PtInRect(&bounds, cursor);
      });
}

// IconView's constructor runs before the icon belongs to a XAML tree. Resolve
// the owner on every load, including when Explorer moves an icon to a new root.
inline void BindTaskbar(std::shared_ptr<Record> const &record, X::FrameworkElement const &icon) {
  auto bar = IconTaskbar(icon, false);
  if (bar && !EnsurePulse(bar))
    bar = nullptr;
  {
    std::lock_guard lock(recordsMutex);
    record->taskbar = bar;
  }
  if (bar && !updatingButtons && TrayPartOf(icon) == TrayPart::Combined &&
      SettingsSnapshot().separateTrayButtons)
    PostMessageW(bar, trayButtonsMessage, 0, 0);
}
inline void Observe(X::FrameworkElement const &element, HWND taskbar) {
  if (!element || stopping)
    return;
  if (taskbar)
    EnsurePulse(taskbar);
  {
    std::lock_guard lock(recordsMutex);
    for (auto const &r : Records())
      if (r->thread == GetCurrentThreadId() && r->icon.get() == element) {
        if (taskbar)
          r->taskbar = taskbar;
        return;
      }
  }
  auto record = std::make_shared<Record>();
  record->thread = GetCurrentThreadId();
  record->taskbar = taskbar;
  record->dispatcher = element.Dispatcher();
  record->icon = winrt::make_weak(element);
  std::weak_ptr<Record> weak = record;
  record->loaded = element.Loaded([weak](auto &&, auto &&) {
    if (auto r = weak.lock(); r && !stopping)
      try {
        auto icon = r->icon.get();
        if (!icon)
          return;
        r->attempts = 0;
        BindTaskbar(r, icon);
        // A newly connected display's taskbar host may still be initializing.
        r->ownerRetries = r->taskbar ? 0 : 3;
        Refresh(r);
        if ((!r->taskbar || r->watchedLeaves.empty() || r->leafWatchesFailed) &&
            (r->attached || InControlCenter(icon)))
          r->timer.Start();
      } catch (...) {
        Wh_Log(L"Volume icon attach failed");
      }
  });
  record->layout = element.LayoutUpdated([weak](auto &&, auto &&) {
    if (auto r = weak.lock(); r && !stopping && r->glyphScanPending)
      try {
        Refresh(r);
      } catch (...) {
        Wh_Log(L"Tray template update: %08X", winrt::to_hresult());
      }
  });
  record->timer = X::DispatcherTimer();
  record->timer.Interval(std::chrono::milliseconds(300));
  record->tick = record->timer.Tick([weak](auto &&, auto &&) {
    if (auto r = weak.lock(); r && !stopping)
      try {
        if (!r->taskbar && r->ownerRetries) {
          --r->ownerRetries;
          if (auto icon = r->icon.get(); icon && icon.IsLoaded())
            BindTaskbar(r, icon);
          else
            r->ownerRetries = 0;
        }
        Refresh(r);
        if (!r->taskbar && r->ownerRetries)
          r->timer.Start();
      } catch (...) {
        Wh_Log(L"TrayAnimationError %08X", winrt::to_hresult());
        r->timer.Stop();
        Wh_Log(L"Volume icon refresh failed");
      }
  });
  {
    std::lock_guard lock(recordsMutex);
    Records().push_back(record);
  }
  if (!taskbar)
    return;
  Refresh(record);
  if ((record->watchedLeaves.empty() || record->leafWatchesFailed) &&
      (record->attached || InControlCenter(element)))
    record->timer.Start();
}
inline void Walk(X::DependencyObject const &node, HWND taskbar) {
  if (auto element = node.try_as<X::FrameworkElement>())
    if (VolumeLeaf(element) || NetworkLeaf(element)) {
      auto icon = element;
      for (auto ancestor = element; ancestor;
           ancestor = M::VisualTreeHelper::GetParent(ancestor).try_as<X::FrameworkElement>()) {
        if (std::wstring_view(winrt::get_class_name(ancestor)).find(L"SystemTray.IconView") !=
            std::wstring_view::npos) {
          icon = ancestor;
          break;
        }
      }
      if (InControlCenter(icon))
        Observe(icon, taskbar);
      return;
    }
  for (int i = 0; i < M::VisualTreeHelper::GetChildrenCount(node); i++)
    Walk(M::VisualTreeHelper::GetChild(node, i), taskbar);
}
using Construct = void *(WINAPI *)(void *);
inline Construct originalConstructor = nullptr;
inline void *WINAPI Constructed(void *self) {
  auto result = originalConstructor(self);
  if (stopping)
    return result;
  // Explorer can create the tray after Wh_ModAfterInit has already run.
  HookTrayMenus();
  // C++/WinRT implementation's projected interface occupies the second slot.
  try {
    auto address = reinterpret_cast<IUnknown **>(self) + 1;
    if (Readable(address, sizeof(void *)) && *address) {
      X::FrameworkElement element{nullptr};
      (*address)->QueryInterface(winrt::guid_of<X::FrameworkElement>(), winrt::put_abi(element));
      if (element) {
        auto bars = Taskbars();
        if (std::any_of(bars.begin(), bars.end(), [](HWND bar) {
              return GetWindowThreadProcessId(bar, nullptr) == GetCurrentThreadId();
            }))
          Observe(element, nullptr);
      }
    }
  } catch (...) {
    Wh_Log(L"New tray icon observation failed");
  }
  return result;
}
inline bool SoundShortcutAvailable() {
  // The shell registers Win+Ctrl+V, including the absence of Alt and Shift.
  // Let the original tap run if the user's keys would change that chord.
  return GetAsyncKeyState(VK_MENU) >= 0 && GetAsyncKeyState(VK_SHIFT) >= 0 && GetAsyncKeyState('V') >= 0;
}
inline bool OpenNativeSound() {
  if (!SoundShortcutAvailable())
    return false;
  auto down = [](int code) { return (GetAsyncKeyState(code) & 0x8000) != 0; };
  INPUT input[6]{};
  UINT count = 0;
  bool winHeld = down(VK_LWIN) || down(VK_RWIN), ctrlHeld = down(VK_CONTROL);
  auto key = [&](WORD code, bool up) {
    input[count].type = INPUT_KEYBOARD;
    input[count].ki.wVk = code;
    input[count++].ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
  };
  if (!winHeld)
    key(VK_LWIN, false);
  if (!ctrlHeld)
    key(VK_CONTROL, false);
  key('V', false);
  key('V', true);
  if (!ctrlHeld)
    key(VK_CONTROL, true);
  if (!winHeld)
    key(VK_LWIN, true);
  auto sent = SendInput(count, input, sizeof(INPUT));
  Wh_Log(L"Native Sound shortcut: %u/%u events", sent, count);
  return sent == count;
}
inline void ButtonStrip::LaunchSound() {
  if (!stopping && OpenNativeSound())
    soundLaunch_.Sent(GetTickCount64());
}
inline void ButtonStrip::ReleaseSoundClick(TrayPress const &press) {
  if (stopping)
    return;
  CancelLanguageTap();
  CancelSoundTap();
  pendingQuick = {};
  auto current = CurrentPanel(taskbar_);
  if (press.reopening && current.page == PanelPage::Sound) {
    // A very short click can finish before the outgoing HWND is cloaked.
    // Deliver it on the hide event, unless another press supersedes it.
    soundLaunch_.AfterHide(GetTickCount64());
    return;
  }
  if (press.dismiss == PanelPage::Sound || current.page == PanelPage::Sound) {
    // A repeat press normally deactivates the flyout on pointer-down. Never
    // toggle the root URI here: it can reopen QS after the flyout hides.
    if (current.page == PanelPage::Sound)
      closing_ = PanelPage::Sound;
    if (current.window && current.window == GetForegroundWindow())
      SetForegroundWindow(taskbar_);
    if (soundDismissMessage && current.window && GetForegroundWindow() == taskbar_)
      PostMessageW(current.window, soundDismissMessage, reinterpret_cast<WPARAM>(taskbar_), 0);
    return;
  }
  LaunchSound();
}
// The native handler takes TappedRoutedEventArgs by value. In the MSVC ABI the
// caller passes the address of a temporary and the callee destroys it; the
// mod's compiler would treat a by-value parameter differently, so the hook takes
// that address and the native handler (or this hook, when it handles the tap)
// releases the object.
using NativeTapped = void(WINAPI *)(void *, IInspectable const &, void *);
inline NativeTapped originalTapped = nullptr;
inline bool SoundPageShown(HMONITOR monitor) {
  for (HWND window = nullptr; (window = FindWindowExW(nullptr, window, nullptr, nullptr));)
    if (GetPropW(window, soundPageProperty) == monitor && WindowShown(window) &&
        MonitorFromWindow(window, MONITOR_DEFAULTTONULL) == monitor)
      return true;
  return false;
}
inline bool AwaitSoundPage(SoundTap tap) {
  if (!soundShownMessage || !EnsurePulse(tap.taskbar) ||
      !SetPropW(tap.taskbar, soundRequestProperty, reinterpret_cast<HANDLE>(tap.token)))
    return false;
  soundTap.emplace(std::move(tap));
  if (!SetTimer(soundTap->taskbar, soundTap->token, 1200, nullptr)) {
    CancelSoundTap();
    return false;
  }
  return true;
}
inline bool IsControlCenterWindow(HWND window) {
  WCHAR name[48]{};
  return GetClassNameW(window, name, ARRAYSIZE(name)) && !_wcsicmp(name, L"ControlCenterWindow");
}
inline void RetrySoundTap() {
  auto tap = std::move(*soundTap);
  CancelSoundTap();
  auto foreground = GetForegroundWindow();
  if (stopping || !SettingsSnapshot().quickSoundAccess || !tap.icon.IsLoaded() ||
      MonitorFromWindow(tap.taskbar, MONITOR_DEFAULTTONULL) != tap.monitor ||
      SoundPageShown(tap.monitor) ||
      (foreground != tap.foreground && foreground != tap.taskbar &&
       !IsControlCenterWindow(foreground)))
    return;
  tap.args.Handled(tap.handled);
  // The projected icon keeps the native object alive until the replay. The
  // original callee releases the reference in this ABI argument slot.
  auto slot = winrt::detach_abi(tap.args);
  Wh_Log(L"No Sound page confirmed on the target monitor; replaying the tray tap");
  originalTapped(tap.self, tap.sender, &slot);
}
inline void WINAPI Tapped(void *self, IInspectable const &sender, void *argsSlot) {
  auto &args = *static_cast<X::Input::TappedRoutedEventArgs *>(argsSlot);
  CancelLanguageTap();
  CancelSoundTap();
  try {
    auto settings = SettingsSnapshot();
    if (!stopping && (settings.quickSoundAccess || settings.trayMiddleClickMute ||
                      settings.separateTrayButtons)) {
      // Intercept the shell's own handler, before it activates Quick Settings.
      // A later UIElement.Tapped subscription cannot cancel an action already
      // performed by this handler.
      auto address = reinterpret_cast<IUnknown **>(self) + 1;
      if (Readable(address, sizeof(void *)) && *address) {
        X::FrameworkElement icon{nullptr};
        (*address)->QueryInterface(winrt::guid_of<X::FrameworkElement>(), winrt::put_abi(icon));
        if (icon && settings.separateTrayButtons) {
          if (splitBars && args.PointerDeviceType() == winrt::Windows::Devices::Input::PointerDeviceType::Mouse)
            for (auto const &[window, bar] : *splitBars)
              if (bar->SuppressClick(icon)) {
                args.Handled(true);
                args = nullptr;
                return;
              }
          auto part = TrayPartOf(icon);
          if (part == TrayPart::None && IsLanguageIcon(icon) &&
              BeginLanguageTap(IconTaskbar(icon, args.PointerDeviceType() ==
                                         winrt::Windows::Devices::Input::PointerDeviceType::Mouse),
                                      self, icon, sender, args)) {
            args.Handled(true);
            args = nullptr;
            return;
          }
          if ((part == TrayPart::Network || part == TrayPart::Battery) &&
              ClickTrayPart(IconTaskbar(icon, args.PointerDeviceType() ==
                                         winrt::Windows::Devices::Input::PointerDeviceType::Mouse), part)) {
            args.Handled(true);
            args = nullptr;
            return;
          }
        }
        if (icon && InControlCenter(icon) &&
            Find(icon, [](auto const &child) { return VolumeLeaf(child); })) {
          bool mouse =
              args.PointerDeviceType() == winrt::Windows::Devices::Input::PointerDeviceType::Mouse;
          // Tapped is independent of the handled flag on the pointer events.
          if (settings.trayMiddleClickMute && mouse && ConsumeMiddleTap(icon)) {
            args.Handled(true);
            Wh_Log(L"Tray middle click: suppressed the panel tap");
            args = nullptr; // the callee's share of the by-value argument
            return;
          }
          if (settings.quickSoundAccess)
            if (auto taskbar = IconTaskbar(icon, mouse)) {
              if (settings.separateTrayButtons && ClickTrayPart(taskbar, TrayPart::Sound)) {
                args.Handled(true);
                args = nullptr;
                return;
              }
              auto monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONULL);
              auto token = SoundRequestToken(GetTickCount64(), ++nextSoundTap);
              if (monitor && (SoundPageShown(monitor) ||
                              AwaitSoundPage({taskbar, monitor, token, self, icon, sender,
                                              args, args.Handled(), GetForegroundWindow()})) &&
                  OpenNativeSound()) {
                args.Handled(true);
                args = nullptr; // the callee's share of the by-value argument
                try {
                  Observe(icon, taskbar);
                } catch (...) {
                  Wh_Log(L"Lazy volume icon styling failed; click was still handled");
                }
                return;
              }
            }
        }
      }
    }
  } catch (winrt::hresult_error const &error) {
    Wh_Log(L"Native volume handler: 0x%08X", error.code().value);
  } catch (...) {
    Wh_Log(L"Tray tap failed, using the native handler");
  }
  CancelSoundTap();
  originalTapped(self, sender, argsSlot);
}
inline void FinishLanguageTap(HWND bar, HWND panel) {
  if (!languageTap || languageTap->taskbar != bar || languageTap->foreground != panel)
    return;
  if (WindowShown(panel))
    return;
  auto tap = std::move(*languageTap);
  languageTap.reset();
  KillTimer(bar, tap.token);
  if (stopping || !tap.icon.IsLoaded() || CurrentPanel(bar).window || GetAsyncKeyState(VK_ESCAPE) < 0 ||
      !SettingsSnapshot().separateTrayButtons)
    return;
  tap.args.Handled(tap.handled);
  auto slot = winrt::detach_abi(tap.args);
  originalTapped(tap.self, tap.sender, &slot);
}
inline bool HookTray(HMODULE module) {
  // Undecorated names verified against the same RVAs in both cached SystemTray PDBs.
  // SystemTray.dll
  WindhawkUtils::SYMBOL_HOOK hooks[] = {
      {{L"public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void)"},
       &originalConstructor,
       Constructed},
      {{L"private: void __cdecl winrt::SystemTray::implementation::IconView::OnTappedHandler("
        L"struct winrt::Windows::Foundation::IInspectable const &,"
        L"struct winrt::Windows::UI::Xaml::Input::TappedRoutedEventArgs)"},
       &originalTapped,
       Tapped}};
  auto result = WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
  return result;
}
using Load = decltype(&LoadLibraryExW);
inline Load originalLoad = nullptr;
inline HMODULE WINAPI Loaded(LPCWSTR path, HANDLE file, DWORD flags) {
  auto module = originalLoad(path, file, flags);
  if (module && !stopping && module == GetModuleHandleW(L"SystemTray.dll") &&
      !moduleHooked.exchange(true)) {
    std::lock_guard installLock(trayInstallMutex);
    if (!stopping && HookTray(module))
      Wh_ApplyHookOperations();
  }
  return module;
}
inline bool Initialize(HINSTANCE instance) {
  moduleInstance = instance;
  audio.emplace();
  powerWake.emplace([] {
    ++redrawGeneration;
    VolumeChanged();
  });
  wiredCache = -1;
  if (NotifyIpInterfaceChange(AF_UNSPEC, IpInterfaceChanged, nullptr, FALSE, &ipNotification) !=
      NO_ERROR)
    ipNotification = nullptr;
  auto taskbar = GetModuleHandleW(L"Taskbar.dll");
  if (!taskbar)
    taskbar = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!taskbar) {
    Wh_Log(L"Taskbar.dll unavailable: %u", GetLastError());
    return false;
  }
  // Taskbar.dll
  WindhawkUtils::SYMBOL_HOOK roots[] = {
      {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &siteVtable},
      {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
       &getHost},
      {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &secondarySiteVtable, nullptr, true},
      {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
       &getSecondaryHost, nullptr, true},
      {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &frameHeight},
      {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &decref}};
  if (!WindhawkUtils::HookSymbols(taskbar, roots, ARRAYSIZE(roots)))
    Wh_Log(L"Taskbar root symbols unavailable; constructor/tap discovery retained");
  if (auto module = GetModuleHandleW(L"SystemTray.dll")) {
    moduleHooked = true;
    auto result = HookTray(module);
    if (result)
      audio->Start(VolumeChanged);
    return result;
  }
  auto load =
      reinterpret_cast<Load>(GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
  auto result = WindhawkUtils::SetFunctionHook(load, Loaded, &originalLoad);
  if (result)
    audio->Start(VolumeChanged);
  return result;
}
inline void AttachExisting() {
  for (auto taskbar : Taskbars())
    Dispatch(taskbar, [taskbar] {
      HookTrayMenus();
      EnsurePulse(taskbar);
      if (auto root = Root(taskbar))
        Walk(root.Content(), taskbar);
      SyncButtons(taskbar, SettingsSnapshot().separateTrayButtons);
    });
  size_t attached = 0;
  {
    std::lock_guard lock(recordsMutex);
    for (auto const &r : Records())
      if (r->attached)
        attached++;
  }
  Wh_Log(L"Sound panel: attached %zu volume icons", attached);
}
inline void ReleaseRecord(std::shared_ptr<Record> const &record) {
  try {
    if (record->timer) {
      record->timer.Stop();
      record->timer.Tick(record->tick);
      record->timer = nullptr;
    }
    if (auto icon = record->icon.get()) {
      if (record->layout.value) {
        icon.LayoutUpdated(record->layout);
        record->layout = {};
      }
      if (record->loaded.value) {
        icon.Loaded(record->loaded);
        record->loaded = {};
      }
      if (record->middleGesture) {
        icon.RemoveHandler(X::UIElement::PointerPressedEvent(), record->middleGesture);
        icon.RemoveHandler(X::UIElement::PointerReleasedEvent(), record->middleGesture);
      }
    }
    record->middleGesture = nullptr;
    for (auto &[identity, watch] : record->watchedLeaves)
      for (auto &revoke : watch.revoke)
        revoke();
    record->watchedLeaves.clear();
    record->networkFit.Restore();
    record->fittedNetwork = nullptr;
    RestoreGlyphs(record);
    RemoveVisual(record);
    record->animated.reset();
    std::lock_guard lock(recordsMutex);
    auto it = std::find(Records().begin(), Records().end(), record);
    if (it != Records().end())
      Records().erase(it);
  } catch (...) {
    Wh_Log(L"Tray record cleanup on UI thread %u: %08X",
           GetCurrentThreadId(), winrt::to_hresult());
  }
}
inline void ReleaseSplitIcons(X::FrameworkElement const &button) {
  std::vector<std::shared_ptr<Record>> local;
  {
    std::lock_guard lock(recordsMutex);
    for (auto const &record : Records())
      if (record->thread == GetCurrentThreadId())
        local.push_back(record);
  }
  for (auto const &record : local)
    for (auto e = record->icon.get(); e; e = Parent(e))
      if (e == button) {
        ReleaseRecord(record);
        break;
      }
}
// All XAML cleanup and the final Record destruction stay on the owner thread.
// Leave a record in the no_destroy vector if cleanup fails partway through.
inline void CleanupThreadRecords() {
  CancelLanguageTap();
  CancelSoundTap();
  splitBars.reset();
  std::vector<std::shared_ptr<Record>> local;
  std::vector<MenuEntry> menus;
  {
    std::lock_guard lock(recordsMutex);
    for (auto const &record : Records())
      if (record->thread == GetCurrentThreadId())
        local.push_back(record);
    for (auto const &entry : MenuEntries()) {
      if (entry.thread != GetCurrentThreadId())
        continue;
      menus.push_back(entry);
    }
  }
  for (auto const &entry : menus)
    try {
      auto item = entry.item.get();
      if (item)
        item.Click(entry.click);
      if (auto menu = entry.menu.get()) {
        uint32_t index;
        auto items = menu.Items();
        if (item && items.IndexOf(item, index))
          items.RemoveAt(index);
        if (auto separator = entry.separator.get(); separator && items.IndexOf(separator, index))
          items.RemoveAt(index);
      }
      std::lock_guard lock(recordsMutex);
      std::erase_if(MenuEntries(), [&](auto const &stored) {
        return stored.thread == entry.thread && stored.click.value == entry.click.value &&
               stored.menu.get() == entry.menu.get() && stored.item.get() == item;
      });
    } catch (...) {
      Wh_Log(L"Tray menu cleanup on UI thread %u: %08X", entry.thread, winrt::to_hresult());
    }
  for (auto const &record : local)
    ReleaseRecord(record);
}
inline void Shutdown() {
  stopping = true;
  powerWake.reset();
  if (ipNotification) {
    CancelMibChangeNotify2(ipNotification); // waits for a running callback
    ipNotification = nullptr;
  }
  std::vector<HWND> windows = Taskbars();
  auto rememberWindow = [&](HWND window) {
    if (window && std::find(windows.begin(), windows.end(), window) == windows.end())
      windows.push_back(window);
  };
  {
    std::lock_guard lock(pulsesMutex);
    for (auto const &[window, pulse] : pulses) {
      pulse->active = false;
      rememberWindow(window);
    }
  }
  if (audio)
    audio->Stop();
  {
    std::lock_guard lock(recordsMutex);
    for (auto const &record : Records())
      rememberWindow(record->taskbar);
  }
  for (auto window : windows) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == GetCurrentProcessId()) {
      // The subclass has its own synchronous removal message, independent
      // of whether our window-dispatch hook can be installed.
      WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, VolumeProc);
      Dispatch(window, CleanupThreadRecords);
    }
  }
  std::map<DWORD, winrt::Windows::UI::Core::CoreDispatcher> remaining;
  {
    std::lock_guard lock(recordsMutex);
    for (auto const &record : Records())
      remaining.try_emplace(record->thread, record->dispatcher);
    for (auto const &entry : MenuEntries())
      remaining.try_emplace(entry.thread, entry.dispatcher);
  }
  for (auto const &[thread, dispatcher] : remaining) {
    auto threadHandle = OpenThread(SYNCHRONIZE, FALSE, thread);
    bool exited = threadHandle && WaitForSingleObject(threadHandle, 0) == WAIT_OBJECT_0;
    if (threadHandle)
      CloseHandle(threadHandle);
    if (exited) {
      Wh_Log(L"Tray UI thread %u has exited; retaining its XAML records", thread);
      continue;
    }
    if (DispatchCleanup(dispatcher, CleanupThreadRecords))
      Wh_Log(L"Tray shutdown: dispatcher cleanup ran on UI thread %u", thread);
    else
      Wh_Log(L"Tray UI thread %u is shutting down; retaining its XAML records", thread);
  }
  {
    std::lock_guard lock(pulsesMutex);
    pulses.clear();
  }
  {
    std::lock_guard lock(recordsMutex);
    if (recordStorage && recordStorage->empty())
      recordStorage.reset();
    else if (recordStorage)
      Wh_Log(L"Retaining %zu tray records on unreachable UI threads", recordStorage->size());
    if (menuStorage && menuStorage->empty())
      menuStorage.reset();
    else if (menuStorage)
      Wh_Log(L"Retaining %zu tray menu entries on unreachable UI threads", menuStorage->size());
  }
  audio.reset();
}
} // namespace native::tray

namespace native {
inline bool explorer = false;
inline ModSettings ReadSettings() {
  auto readString = [](PCWSTR key) {
    auto value = WindhawkUtils::StringSetting::make(key);
    return std::wstring(value.get());
  };
  return ReadPanelSettings(Wh_GetIntSetting, readString);
}
} // namespace native
BOOL Wh_ModInit() {
  using namespace native;
  GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                         GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                     reinterpret_cast<LPCWSTR>(&Wh_ModInit), &module);
  WCHAR path[32768]{};
  GetModuleFileNameW(nullptr, path, 32768);
  explorer = !_wcsicmp(PathFindFileNameW(path), L"explorer.exe");
  stopping = false;
  modSettings = ReadSettings();
  if (explorer) {
    if (!tray::Initialize(module)) {
      tray::Shutdown();
      return FALSE;
    }
    return TRUE;
  }
  return InitializeHost();
}
void Wh_ModAfterInit() {
  if (native::explorer) {
    native::tray::AttachExisting();
  } else
    native::AfterHostInit();
}
void Wh_ModBeforeUninit() {
  native::stopping = true;
  // Windhawk removes hooks after this callback. Drain late installers here,
  // while hook registration and Wh_ApplyHookOperations are still valid.
  if (native::explorer) {
    std::scoped_lock lock(native::tray::trayInstallMutex, native::tray::menuInstallMutex);
  } else {
    std::scoped_lock lock(native::discoveryInstallMutex, native::slider_tooltip::installMutex);
  }
}
void Wh_ModUninit() {
  native::stopping = true;
  if (native::explorer) {
    native::tray::Shutdown();
  } else
    native::StopHost();
}
void Wh_ModSettingsChanged() {
  using namespace native;
  auto next = ReadSettings();
  {
    std::lock_guard lock(settingsMutex);
    if (next == modSettings)
      return;
    modSettings = std::move(next);
  }
  if (explorer)
    tray::RefreshSettings();
  else
    RefreshHostSettings();
}

/* Lucide license:
ISC License

Copyright (c) 2026 Lucide Icons and Contributors

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

---

The following Lucide icons are derived from the Feather project:

airplay, alert-circle, alert-octagon, alert-triangle, aperture, arrow-down-circle, arrow-down-left, arrow-down-right, arrow-down, arrow-left-circle, arrow-left, arrow-right-circle, arrow-right, arrow-up-circle, arrow-up-left, arrow-up-right, arrow-up, at-sign, calendar, cast, check, chevron-down, chevron-left, chevron-right, chevron-up, chevrons-down, chevrons-left, chevrons-right, chevrons-up, circle, clipboard, clock, code, columns, command, compass, corner-down-left, corner-down-right, corner-left-down, corner-left-up, corner-right-down, corner-right-up, corner-up-left, corner-up-right, crosshair, database, divide-circle, divide-square, dollar-sign, download, external-link, feather, frown, hash, headphones, help-circle, info, italic, key, layout, life-buoy, link-2, link, loader, lock, log-in, log-out, maximize, meh, minimize, minimize-2, minus-circle, minus-square, minus, monitor, moon, more-horizontal, more-vertical, move, music, navigation-2, navigation, octagon, pause-circle, percent, plus-circle, plus-square, plus, power, radio, rss, search, server, share, shopping-bag, sidebar, smartphone, smile, square, table-2, tablet, target, terminal, trash-2, trash, triangle, tv, type, upload, x-circle, x-octagon, x-square, x, zoom-in, zoom-out

The MIT License (MIT) (for the icons listed above)

Copyright (c) 2013-present Cole Bemis

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
